# RobZ Realism: canister and buckshot study (2026-11-29)

Status: read-only study and design proposal. No mod data or tool code was changed. Nothing here was
run in the game. Tags: [V] read in a file or in the engine source, [I] inferred, [T] needs a game run.

Owner's words: "Not sure how to add canister to mowas2 without tanking performance. Although hortens
mod had it working good in gates of hell. Would also add the effect to the shotgun, 45 Russian and 76
Russian scaled appropriately. Think about if it's translate able."

## Summary (one screen, updated 2026-11-29 after the owner's follow-up)

- Horten's canister translates (sections 1-2): the engine parts exist in AS2 and the mod already runs
  them in MP (flamethrower). But it spawns 16-36 physics entities per shot, and balls can pass through
  soldiers between ticks.
- NEWEST, recommended over everything below (section 12, after the owner asked for a combined
  system): "C", one invisible carrier per shot.
  - The shell stays a real bullet. It kills the one man it strikes, pierces sheet metal and keeps
    the kill credit.
  - A carrier flies down the bore line at 100 m/s and passes through men. It stops at walls, trees,
    sandbags and vehicles.
  - Every few metres it fires a chance ring sized to the real pattern at that range, 8-10 rings per
    shot. The pattern widens and thins with range by itself, and the man before the target is
    covered.
  - The visible balls are a plain particle effect, with no game cost.
  - Engine finds: the mod's ball entity today can never touch a soldier, and a fixed fan of real
    balls cannot be built from one generator (12.1) [V]. These rule out the few-real-balls mixes A
    and B.
- Better way, first recommendation (section 8): a "grid" with no ball entities.
  - The canister shell bursts at the first soldier it hits, or at the ground.
  - Its own `damage blastwave` layers have a tiny, constant energy, so the blast hurts nothing. It is
    only the engine's way to list every soldier in reach, and walls and gun shields still block it.
  - Each layer has its own energy value, so human.inc `blast_hit` knows which layer it is in and rolls
    that layer's hit chance. The chances come from the real ball density.
  - Cost: one blast per shot instead of 16-36 entities.
  - The rolls use the shared random inside the tick, so MP stays in sync.
  - Kill credit: [T].
- Shotgun: the real 00 buck pattern is smaller than a man out to about 30 m, so one bullet is already
  the right model. Tune it only; no balls, no grid.
- Penetration (section 9): the balls perforate truck bodies, planks and, near the muzzle, helmets. They
  do not perforate gun shields, half-track sides (6-14.5 mm) or tanks. The game values follow from
  that, and the canister shell must lose the AP pierce it inherits today.
- Scope and loads (section 10): only the US 37 mm M2, the Soviet 45 mm Shch-240 and the Soviet 76 mm
  Shch-350, on the guns that fired them.
  - Base Gates of Hell has no canister at all, so it cannot date them.
  - No source found gives the canister share of any vehicle or gun load. The proposed counts are marked.
- Tag trap: the German 37mm_pak35 fills "bullet37 us" today [V]. Any US canister the US 37 mm guns can
  load, the PaK can load too, unless its filling is changed to "bullet37 ger" (section 10.1).


## 1. How Horten's Frontline does it (GoH workshop 3359417100, resource/gamelogic.pak + entity/entity.pak)

### 1.1 The parts

| part                 | file (inside the paks)                                   | what it does                                        |
|----------------------|----------------------------------------------------------|-----------------------------------------------------|
| ammo pattern         | set/stuff/shell/can.pattern                              | tag "can canister_shot"                             |
| shells               | set/stuff/shell/bulletusa_37.can.ammo, bulletrus_45.can.ammo, bulletrus_76.can.ammo, bulletusa_105.can.ammo | one bullet each, `{view "canist_drob_d[_small]" {tail "canister_shot_18[_small]" "drob"}}`, detonationThickness 1 |
| gun parameters       | set/stuff/gun/.presets:2490-2512 (define canister_shot_18, _small) | `{parameters "can" {spreading 1} {gravity 0} {range 100 100} {speed 0.5 x 60} {DisableRicochet}}` |
| guns that use it     | 37mm_m3, 45mm_20k (small); 76mm_f22, f32, f34, l10, kt26, k00, m1902, m1902_30_40, m1913, m1927, 105mm_m2a1, m4 | ("canister_shot_18[_small]") in the gun file |
| ball fx (the trick)  | entity/fx/weapon/canister_shot_18.def, _small.def        | a particleview with an `entitygenerator`            |
| ball entity          | entity/service/_canist/canist_drob_d/canist_drob_d[_small].def, drob_view.mdl | game_entity, mass 0.2, contact volume, sphere 1 |
| ball script          | set/interaction_entity/shells-HF.inc                     | on contact with a human: health_damage_count 450; blastwave; delete |
| entity cap           | set/entitymanager.set:9-16                               | group "canister" limit 500, remove instant          |
| AI ammo choice       | set/target/ammo.set (16 rules)                           | {"can canister" {disable}} for vehicle targets      |

The 76 mm generator (canister_shot_18.def): totalparticles 50, particlesinblock 50, timetolive 0.4,
emissionarea radius 12, theta 0 4, psi 0 12, particleinit speed 52, lifetime 0.4, ownerspeed,
autoturn, mover gravity 0.6. The small one (37 and 45 mm): 30 balls, speed 50, lifetime 0.3.

Ball script (shells-HF.inc): on spawn enables the contact volume, hides after 2.5 s, tags
"canister_shell". On contact with a human: `health_damage_count 450` with die effects, then a
blastwave `c4 0.5 r0 2 r1 2` (single player) or `r0 12 r1 12` (multiplayer), a hit dust fx, delete.
On ground hit: small blastwave r 2, dust, delete.

### 1.2 In five lines
1. The canister shell is one normal bullet: range 100, no gravity, no ricochet, half speed.
2. The bullet's flight view carries a "tail" particle view whose generator is an entitygenerator.
3. In the first tick it throws 30 (37/45 mm) or 50 (76 mm) small game entities, the balls, in a flat
   fan (about +-12 deg sideways, +-4 deg up and down) at about 50 m/s, each living 0.3-0.4 s.
4. Each ball has a contact volume; a script kills the soldier it touches (450) and adds a small blast.
5. An entity manager cap (500 balls) is the safety net; AI is told not to use it on vehicles.

### 1.3 Shotgun
Horten does not touch the shotgun. Base Gates of Hell shotgun and m12_shotgun are one bullet per
shot (set/stuff/rifle/shotgun, m12_shotgun, shotgun.ammo in the base gamelogic.pak) [V].

### 1.4 Other mods and base Gates of Hell
- Base Gates of Hell: no canister or buckshot round in set/stuff [V, file names and text search].
- Project Realism (3659617668): the same mechanism, its own tuning in entity/fx/weapon/canister_shot_18.def:
  10 balls of "canist_drob_d", radius 15, theta 0 5, psi 0 15, speed 50, lifetime 1, ownerspeed [V].
  It is a second user of the same idea, not a different idea.
- MACE (2905667604): only special/gas_canister (a gas item), no canister shot [V, pak listing].
- Valour (2537987794): nothing named canister or buckshot [V, pak listing].
- The ball model drob_view.mdl says "Exported ... 2012, mushket.max": it was made for the old Men of
  War engine generation, so the idea is older than Gates of Hell [V file header, I origin].


## 2. What exists in Assault Squad 2 / AS64 (engine source C:\dev\as64\src)

| need                          | AS2 / AS64                                                           | cite                                        |
|-------------------------------|----------------------------------------------------------------------|---------------------------------------------|
| projectiles per shot          | ONE. eBulletShooter makes one eBullet per FireShot; no count key     | game/entity/eWeaponShooterBullet.cpp:156, keyword list :65-95 [V] |
| shots per tick                | at most one FireShot per shooter update (per quant)                  | game/entity/eWeaponShooterBullet.cpp:91-96 [V] |
| bullet object                 | pooled eBullet, not a game entity; synced by position, velocity, distance | game/entity/eBullet.cpp:956, :356-360 [V] |
| ammo `{view "x" {tail "fx" "bone"}}` | YES, same syntax                                              | game/entity/eStuffBullet.cpp:27-46 [V]      |
| tail started at launch        | YES: tracer entity made, tail views copied and shown                | game/entity/eBullet.cpp:332-347 [V]         |
| gun-side view per ammo        | `bullet_view` in weapon params beats the ammo view                  | eStuffWeaponBullet.cpp:94, eBullet.cpp:332 [V] |
| Spreading, DisableRicochet, Range, Speed, gravity in params | YES                                    | eStuffWeaponBullet.cpp:69,92; eBullet.cpp:308 [V] |
| EntityGenerator               | YES; makes real game entities with an impulse, and a delete timer = lifetime | gem/render/eParticleGeneratorEntity.cpp:60-134 (:90 CreateGameEntity, :108-112 delete timer, :127 impulse) [V] |
| generator keys Horten uses    | TotalParticles, TimeToLive, ParticlesInBlock, EmissionArea, Radius, Alpha0/1, Psi, Theta, ParticleInit, Speed, Lifetime, AutoTurn, AxisZ, OwnerSpeed all read | gem/render/eParticleGenerator.cpp:28-45 [V] |
| spread of the balls           | Theta and Psi jitter the emit axis per ball; axis = bone x (flight direction) | eParticleGenerator.cpp:319-340, called per ball at eParticleGeneratorEntity.cpp:67 [V] |
| OwnerSpeed for entities       | read but NOT used by the entity generator: balls get only their own speed | eParticleGeneratorEntity.cpp:113-127 [V] |
| lockstep safety               | particle views tick in the game quant, draw the shared random, and are in the desync CRC | gem/render/eParticleView.cpp:29-41, :152-157; modweb/net/rng.md:4; modweb/engine/mplock.md:7,11 [V] |
| kill credit                   | the ball gets an inflictor only when the generator's owner is an actor | eParticleGeneratorEntity.cpp:96-103 [V]; owner here = the bullet's tracer entity, so likely NO kill credit [I] |
| contact event and damage      | `{on contact}` and `health_damage_count` exist                       | game/interaction/eInteraction.cpp:44; game/interaction/eIA_Actor.cpp:778 [V] |
| entitymanager (Horten's cap)  | GoH ONLY (eentitymanager.cpp); AS2 has no such file                  | `q.js -g entitymanager` [V]; the AS2 cap is the per-ball delete timer instead |
| contact resolution            | per-quant overlap test (GetPenetration), no sweep found              | modweb/movement/collision.md:2,5 [V]; fast balls can pass through [I] |
| AI ammo rules                 | set/target/ammo.set exists in AS2 too                                | modweb/keys/data-sets.md:9 [V]              |
| quant length                  | MP 20-65 ms; SP 1-100 ms                                             | limits ENG-10, NET-12, ENG-08 [V]           |

`q.js -k canister`, `-k buckshot`, `-k "bullets per shot"` and `q.js gohweb -k canister`: no rows.

The mod already uses this exact mechanism in Assault Squad 2:
- flamethrower: entity/fx/weapon/flamer_fire.def:299-313, live entitygenerator, 75 "fx_piece_flame"
  game entities per 2 s burst, speed 33.5, lifetime 1 [V]. This runs in every MP match today.
- AP mine: entity/fx/detonation/ex_mine_ap.def:1040-1074, two generators of 25 "canister" entities,
  speed 40, both written `{##+ particleview` = DISABLED (modweb/sdl/strings-tags.md:13) [V].
- the "canister" ball: entity/service/slicer/canister.def (contact volume) + its script
  set/interaction_entity/dummy.inc:418-438 + the human side set/interaction_entity/human.inc:161
  `else effector "canister" {health_damage_count 500 ...}` [V]. Base AS2 has none of these three;
  they are the mod's own (not in the base gamelogic.pak) [V].
- debris pieces in most ex_*.def explosions are entitygenerator game entities too [V].


## 3. What the mod has today

| item                     | file                                              | state                                          |
|--------------------------|---------------------------------------------------|------------------------------------------------|
| US 37 mm canister ammo   | set/stuff/shell/bullet37.canister.ammo            | plain `{bullet}`, tags bullet37 canister + "ammo small stackable shell_minimum", entity shell_canister_37, no view, no pellets [V] |
| gun blocks               | set/stuff/gun/37mm_m3:19, 37mm_l40:18             | `{parameters "canister" {range 100 100}}` only [V] |
| who loads it             | nobody: 37mm_m3/m5/m6 fill "bullet37 us"; the canister file has no "us" tag; no vehicle or gun inventory lists it (search of entity/-vehicle) [V] |
| Soviet 45 / 76 canister  | none (shell/bullet45.*, bullet76*.ammo list) [V]  |                                                |
| shotgun                  | set/stuff/rifle/m12_shotgun (mod) + base set/stuff/ammo/shotgun.ammo (no mod copy) | one bullet per shot: range 45 60, spreading 0.15, speed 500, healthDamage 200, ProjectileDamage 8, burst long 6, recoveryTime 1; the base ammo adds `{damage blastwave {energy 0.25} {area 0.5 1.5}}` as a fake pattern [V] |
| shotgun users            | set/breed/mp/usa/shotgun.set (rounds 90), usa_marine_shotgun.set [V] |                             |
| burst tricks             | quad guns (20mm_flak38_x4, maxim_quad) = one weapon, fast rate, BurstAccuracy; no multi-projectile shot anywhere [V] |  |
| human health             | properties/human.ext: max 100; contact kill scripts use 500 (die effects) [V] |                    |


## 4. Options

Cost basis: rate = balls per shot / reload. Reloads from the mod: 37mm_m3 3.5 s, 37mm_m6 4.5 s,
45mm_m42 4 s, 45mm_20k 5 s, 76mm_zis3 7 s, 76mm_f34 8 s, m12 about 1 s per shot in a burst [V].
"Busy match" = 8 players, 16 canister guns and 12 shotgunners all firing canister at once (worst
case; canister is only used on infantry under 100 m, so a real match is far lower) [I].
Network: lockstep sends only commands (modweb/engine/mplock.md:2), so no option costs bandwidth or
replay size; the cost is CPU on every machine and desync risk.

| option | what the player sees | cost | MP safety | scales |
|--------|----------------------|------|-----------|--------|
| (a) real N projectiles per shot | a true pattern | not possible: one eBullet per shot, no key (eWeaponShooterBullet.cpp:156) | - | - |
| (b) burst of N bullets per pull | a stream, not a cloud: at most one shot per quant, 9 pellets take 180-585 ms in MP (ENG-10) | cheap (bullets are pooled) | safe | bad: the delay grows with N; 37 mm with 16 shots is a machine gun |
| (c) cone of blasts (blastwave layers or a chain along the bore) | a puff at the impact, round, not a cone; hits through the blast-shield rules, hurts friends beside the target | one blastwave = a query of all entities in the radius; a chain of 5 per shot is 5 queries | safe | poor: blasts are round, a cone needs many; no in-flight script on a bullet to lay a chain |
| (d) hybrid: shell bullet + a few balls + small blast | aimed hit plus a short cone | balls as (e) plus 1 blast | safe | good |
| (e) Horten's way: entitygenerator balls from the bullet tail | a real cone of balls, each can kill | N game entities per shot, each with physics and a contact test for its lifetime | safe in code (quant tick, shared random, in the CRC); same as the flamethrower | good: N, cone and reach are data |

Live balls in the busy match with the design in section 5: guns 16 x about 4.7 balls/s x 1.6 s life
= about 120; shotguns 12 x 8 balls/s x 0.75 s = about 72; total about 190 live, peak burst about
16 x 36 = 576 if every gun fired in the same tick. One flamethrower is about 37 live entities, so the
busy case is about five flamers burning at once; a normal case (2-4 guns, 2 shotgunners) is 20-40 [I].

### Recommendation: (d) built on (e)
Keep the shell as one real bullet (it carries the aimed long reach and the gun's existing range,
penetration of 0 and AI), and hang a Horten-style ball cone on it through the ammo `{view {tail}}`.
Reasons: every engine part exists and is read by AS2 [V]; the mod already runs the same
entitygenerator + contact + `effector "canister"` chain for flamers in MP [V]; it is lockstep-safe by
construction [V]; and the cost is set per weapon by one number (balls per shot) and one life time.
Drop Horten's per-ball blastwaves (they cost a query per ball and Horten needs a 12 m MP blast to
cover misses, shells-HF.inc), and do not port entitymanager (GoH only); the delete timer per ball
(eParticleGeneratorEntity.cpp:108-112) is the AS2 cap.


## 5. Design (recommended option)

### 5.1 Real data

| round                        | balls | ball                         | projectile      | velocity        | effective range           | source |
|------------------------------|-------|------------------------------|-----------------|-----------------|---------------------------|--------|
| US 37 mm Canister M2         | 122   | steel, about 3/8 in (9.5 mm) in resin | 0.88 kg  | 762 m/s (M3, M6), 752 (M5) | 75 yd (1932 manual, older round) to 250 yd (collector); use about 200 m | en.wikipedia.org/wiki/37mm_Gun_M3; bulletpicker.com M2 page; TR 1350-37A (1932) [V web] |
| Soviet 45 mm Shch-240 (round UShch-243) | 137 | lead-antimony, 1.48 kg filler, so about 10.8 g each (12.7 mm) | 1.57 kg | not found | "short range" only; use about 200-300 m [I] | ww2data.blogspot.com 2015/07 37mm and 45mm [V web]; designation Shch-240 vs Shch-243 disputed (bocn.co.uk thread) |
| Soviet 76 mm Shch-350 (round UShch-354) | 549 | lead-antimony, 12.7 mm, 10.8 g | 6.23 kg (5.93 kg filler) | not found | not over 300 m | ww2data.blogspot.com 2015/08 76mm [V web] |
| 12 gauge 00 buck             | 9     | lead, 8.4 mm, about 3.5 g     | -               | about 400 m/s   | about 40 m                | common data [I] |

76 mm family: the canister is Shch-350 in the UShch-354 round, used by the M1927 regimental gun,
M1902/30, F-22, USV, ZiS-3, L-11, F-32, F-34, ZiS-5 and SU-76. Sh-354 is the SHRAPNEL shell (about 260
balls with a time fuze, an air burst), not canister; it is a different mechanism and not part of this.

Spread: no primary figure found. Canister cones are usually given as about 8-12 deg full angle; buckshot
from a cylinder bore about 1 in per yard (1.6 deg full) [I]. The game uses wider cones because a ball
is a lethal zone, not a pellet.

### 5.2 Per weapon

Game ball = one entity standing for 6-15 real balls. Reach = ball speed x life. Ball speed is kept low
on purpose so a ball does not step over a soldier between two ticks (section 6). Gravity 0 on the ball
by its spawn script, as fx_piece_flame does with `{gravity 10}` (dummy.inc) [T].

| weapon (ammo)          | real balls | game balls | cone (Psi / Theta half angles) | ball speed, life, reach | damage per ball | shell bullet | fx |
|------------------------|------------|------------|--------------------------------|-------------------------|-----------------|--------------|----|
| US 37 mm M2 canister   | 122        | 16         | psi 0 5, theta 0 2  (10 x 4 deg) | 60 m/s, 1.6 s, about 100 m | 500 (kill)    | keep, range 100, DisableRicochet, gravity 0 | short muzzle dust; ball hit uses spheredust_small_short (dummy.inc) |
| Soviet 45 mm Shch-240  | 137        | 18         | psi 0 6, theta 0 2  (12 x 4 deg) | 60 m/s, 1.6 s, about 100 m | 500           | same         | same |
| Soviet 76 mm Shch-350  | 549        | 36         | psi 0 7, theta 0 2.5 (14 x 5 deg) | 60 m/s, 2.0 s, about 120 m | 500          | same, range 120 | same, a bigger muzzle dust |
| 12 ga 00 buck (m12)    | 9          | 8 + the bullet = 9 | psi 0 2, theta 0 1 (4 x 2 deg) | 60 m/s, 0.75 s, about 45 m | 250 (two hits kill) | keep the m12 bullet as pellet 1 | no new fx |

Numbers per shot and per second (one weapon): 37 mm 16 per 3.5-4.5 s = 3.6-4.6/s; 45 mm 18 per 4-5 s =
3.6-4.5/s; 76 mm 36 per 7-8 s = 4.5-5.1/s; shotgun 8 per about 1 s = 8/s while it fires.

Keys to write (all new files or added lines; no identifier renamed):

| what                     | file                                                     | content |
|--------------------------|----------------------------------------------------------|---------|
| US 37 canister shell     | set/stuff/shell/bullet37.canister.ammo (existing)        | add "us" to the tag line so "bullet37 us" fillings take it; add `{view "<small model>" {tail "canister_37"}}` |
| Soviet 45 canister       | set/stuff/shell/bullet45.rus.canister.ammo (new)         | `{bullet {tag "ammo small stackable shell_minimum"} ... {view ... {tail "canister_45"}}}`, inventory entity: reuse shell_fg_45 look |
| Soviet 76 canister       | set/stuff/shell/bullet76.rus.canister.ammo (new)         | same with tail "canister_76"; "bullet76 rus" fillings take it (76mm_1909 fills "bullet76_rus" and would not) |
| gun blocks               | 37mm_m3, 37mm_m5, 37mm_m6, 45mm_20k(_at,_vet), 45mm_m42(_vet), 76mm_zis3*, f32, f34*, l11, m43, zis5_vet | `{parameters "canister" {range 100 100} {gravity 0} {DisableRicochet} {spreading 1}}` (120 for 76 mm) |
| ball fx                  | entity/fx/weapon/canister_37.def, canister_45.def, canister_76.def, buckshot_00.def (new) | one particleview with an entitygenerator: totalparticles N, particlesinblock N, timetolive 0.05, emissionarea radius 0.5, psi/theta as the table, particleinit speed 60 + life, entity as below |
| ball entities            | entity/service/slicer/canister_ball.def (+ _buck) (new)  | copy of slicer/canister.def with a small contact sphere (about 0.3-0.5 m) and props naming the effector |
| ball script              | set/interaction_entity/dummy.inc                         | a "canister_ball" block like "canister": enable contact after 0.02 s, `{gravity 0}`, delete on contact or ground hit |
| human side               | set/interaction_entity/human.inc:161 area                | `else effector "canister_ball" {health_damage_count 500 ...}`, `else effector "buckshot" {health_damage_count 250 ...}` |
| shotgun ammo             | set/stuff/ammo/shotgun.ammo (new mod copy of base)       | base text + `{view "<small model>" {tail "buckshot_00"}}`; remove the `{damage blastwave {energy 0.25} {area 0.5 1.5}}` fake pattern |
| AI                       | set/target/ammo.set                                      | `{"canister" {disable}}` in every vehicle and building class, enabled only for infantry within the canister range |
| loads                    | vehicle and gun inventories, resupply tables             | add "ammo bullet37 us canister", "ammo bullet45 rus canister", "ammo bullet76 rus canister" |

Shotgun now: one bullet, healthDamage 200, spreading 0.15, plus a 0.25-energy blast of 0.5-1.5 m at the
impact. After: the same bullet as the aimed pellet, eight 250-damage balls in a 4 x 2 deg cone out to
about 45 m, no blast.

Units and rounds (load share is a proposal, not sourced) [I]:

| unit                                        | gun                    | canister rounds                      |
|---------------------------------------------|------------------------|--------------------------------------|
| US M3 37 mm AT gun                          | 37mm_m3                | 10                                   |
| M3/M5 Stuart, M8 Greyhound, M2A4            | 37mm_m5, 37mm_m6       | 10 of about 80-100 (Pacific use was heavy) |
| T-26, BT-5/7, T-70, BA-10, 45 mm 53-K       | 45mm_20k*              | 6-8                                  |
| 45 mm M-42                                  | 45mm_m42*              | 8                                    |
| ZiS-3, F-22, USV, regimental M1927/43, SU-76 | 76mm_zis3*, 76mm_m43   | 6                                    |
| T-34/76, KV-1, T-28 (late)                  | 76mm_f32, f34*, l11, zis5_vet | 4                             |
| US shotgun squads                           | m12_shotgun            | 90 shells (unchanged)                |


## 6. Risks and the in-game test list

Risks:
- Tunnelling: contacts are found per quant (modweb/movement/collision.md:2,5). At 60 m/s a ball moves
  1.2 m in a 20 ms tick and 3.9 m in a 65 ms MP tick; a soldier is about 0.4 m. Some balls will pass
  through. A bigger contact sphere helps; a lower speed with a longer life also helps [T]. This is the
  main thing to test, and the likely reason Horten uses a 12 m blast in MP.
- Kill credit and veterancy: the ball's inflictor is set only when the generator's owner is an actor
  (eParticleGeneratorEntity.cpp:96-103); on a bullet tracer it is not, so kills may not count for the
  gunner and the AI may not react as to fire [I/T].
- Balls hit friends: a contact does not know sides. Same as Horten [I].
- The ball generator ignores OwnerSpeed in AS2 (balls start at the muzzle at their own speed) [V].
- Desync: by the code the generator is lockstep-safe; still prove it with two machines on different
  graphics settings (any particle quality setting that cut entity generators would desync) [T].
- The entity cap: AS2 has no entitymanager; a mass volley spawns up to about 576 entities in one tick
  in the worst case; frame time must be measured [T].
- A new ammo tag can widen fillings: adding "us" to bullet37.canister.ammo also reaches 37mm_pak35,
  which fills "bullet37 us" too [V]; check that this is wanted.

Test list (single player first, then 2 PCs):
1. Load: no log errors for the new ammo, fx, ball def, human.inc branch (game.log, unexpected token).
2. Range test map: 37 mm canister at a line of 10 soldiers at 25, 50, 75, 100 m; count kills per shot.
3. Same with the 45 mm and 76 mm; and the shotgun at 10, 25, 45 m against 3 soldiers.
4. Tunnelling: same test at game speed 1 and in MP (long ticks); compare kills.
5. Kill credit: does the gunner get the kill and experience; does the target squad go to ground.
6. Friendly balls: own soldier 5 m to the side of the line of fire.
7. AI: a gun crew picks canister against infantry only, never against a tank.
8. Cost: 8 guns firing canister for 60 s; frame time and log; then 2 PCs, 10 min, no "Desync detected".
9. Replay of that match plays to the same result.


## 7. Open questions for the owner (first round; answered or replaced by section 11)
1. Ball reach: 100 m (37/45 mm) and 120 m (76 mm) game metres; is that the right scale next to AP 180?
2. Should canister kill crews of open guns and open-topped vehicles (contact hits humans anywhere)?
3. Shotgun: eight balls at 250 each plus the aimed bullet, and drop the old blast; agreed?
4. 105 mm US canister: answered, NO (owner 2026-11-29: only the listed guns).
5. Loads per unit: answered, historical loads only (section 10).
6. 37mm_pak35 sharing the US canister: answered, NO (section 10.1).


## 8. Follow-up: a better way with no ball entities ("grid")

Owner, 2026-11-29: "Would there be a better way to do the canister? Maybe a fake system with a grid?
Check their penetration. Only those guns should have it based on historical loads."

### 8.1 What the engine can enumerate per shot

| tool                                   | lists targets in an area?                 | cite |
|----------------------------------------|-------------------------------------------|------|
| blastwave (ammo `damage blastwave` or script `{blastwave ...}`) | YES: every entity in the sphere r1, one ray per `able blast` volume; walls, hills, vehicles and gun shields absorb along the ray | modweb/damage/blast-model.md:2,11-13; edamageblastwave.cpp:290-300 [V] |
| blast_hit event                        | once per target entity per layer; value = energy at the volume; source = weapon, else ammo | edamageblastwave.cpp:314-330 [V]; DMG-14 (once per layer) |
| chance roll in a script                | `{if rand p}`, shared random, safe inside the tick | modweb/interaction/conditions.md:10; modweb/net/rng.md:4,8-9 [V] |
| energy band in a script                | `min_energy N` (strictly greater)          | modweb/damage/blast-model.md:22 [V] |
| fixed damage from a script             | `health_damage_count`; it applies the friendly-fire rule CanHarm | eIA_Actor.cpp:779-791, :183 [V] |
| burst the shell on a soldier           | `{bullet_detonate}` in human.inc `on bullet_hit` (the mod already does it for "shell fg") | human.inc on bullet_hit [V]; bullet_hit source = ammo, modweb/interaction/events.md [V] |
| burst on the ground                    | with DisableRicochet a ground or wall strike detonates | eBullet.cpp:567-571 [V] |
| burst at a set range in the air        | NO: past its max distance a bullet vanishes without detonating | eBullet.cpp:542-545 [V] |
| gun-side script per shot               | the `fire "weapon"` event fires per shot, but has no ammo in its context (value = weapon calibre) | eWeaponShooterBullet.cpp:543-556 [V] |
| zone or area selection in scripts      | none per shot: `area` actions are AI zones, mission triggers are not per shot | modweb/interaction/act-entity.md:11 [V] |
| invisible volume entity swept along    | only contact or overlap; contact has the pass-through problem; no `overlap` script event exists | modweb/movement/collision.md:2-5; modweb/interaction/events.md [V] |

Conclusion: the blastwave is the only per-shot way to list soldiers in an area, and it is cheap. It
keeps line of sight and cover: walls and gun shields block it, and a soldier in cover counts as
farther away (shield factors 1.15-2.0, blast-model.md:9).

Two traps, both [V]:
- Source: the blast's `source` is the GUN when the bullet has one (edamageblastwave.cpp:317 with
  eBullet.cpp:438-446). So `{if stuff "canister"}` cannot tell a canister blast from an HE blast of
  the same gun.
  Fix: tell them apart by energy instead. Give each canister layer a constant energy (r0 = r1, so
  there is no falloff) with its own value, for example 0.00101, 0.00102 and 0.00103. The script
  matches each value with a narrow band.
  An HE blast also passes through that energy, at the edge of its own falloff, but only in a ring
  about 0.1 mm thick, so in practice never [I].
- Air burst: a bullet cannot burst at a set range. The canister bursts at the first soldier, wall or
  ground it reaches.

### 8.2 The systems weighed

Cost basis: the first design (section 5) puts 16-36 rigid bodies with contact tests in the world for
1.6-2 s per shot.

| system | what the player sees | game cost per shot | accuracy against the real pattern | what fails |
|--------|----------------------|--------------------|-----------------------------------|------------|
| G1 burst-point grid (RECOMMENDED) | the shell's tracer, a muzzle flash, a dust spray where it bursts (a plain particle fx, no game cost) | 1 bullet + 1 blast of 3 layers, radius 7-10 m: one entity search and a ray per volume in reach; 1-3 rolls per soldier | good where the gun aims; the hit chance is set by distance from the burst point, from the real density (8.3) | soldiers between the gun and the burst point are not rolled (only the shell's own line hits them); no air burst at range |
| G2 G1 + 2-3 near-band nodes | as G1, plus dust near the gun | + 2-3 tiny entities from the tail generator, each one script blast | also covers the first 30 m of the cone | the nodes' blasts carry no weapon or ammo, so kill credit is unlikely [I] |
| G3 fixed-direction balls | as section 5 | 10-12 entities: one particleview per ball with a fixed `psi a 0` and `theta b 0` | even coverage with half the balls | still physics entities that can pass through soldiers; every PC is already identical with random balls, so a fixed pattern adds nothing for sync |
| first design (section 5) | true flying balls | 16-36 entities | random cone | passes through soldiers, cost, kill credit |

A pre-computed table of hit chance by range and offset is what G1's layers are. The blast knows only
the distance from the burst point, not the range from the gun. So the table is set for one mid range
per gun: 60 m for 37 and 45 mm, 80 m for 76 mm. Shorter shots then hit a little less than they really
would, and longer shots a little more [I].

Recommendation: G1 for the three cannons. Add G2 only if tests show crews close to the gun being
missed.
- No entities, so nothing can pass through a soldier between ticks.
- It keeps cover and walls (blast rays).
- It is MP-safe: one blast and shared-random rolls inside the tick.
- Its numbers come straight from the real ball density.
- The cost is one blast per shot.

Shotgun: no system needed. The 00 pattern (about 1 in per yd, 1.6 deg full) is 0.56 m wide at 20 m
and 1.1 m at 40 m, inside a standing man's outline out to about 30 m, so all 9 pellets land where one
bullet lands [I]. Keep one bullet; damage and spread tuning is in 9.3.

### 8.3 G1 layers and chances (standing target, open ground)

How the chances were built: expected hits on a man = real balls x 0.5 m2 / pattern area at the mid
range. The 37 mm at 60 m: a 10.5 x 4.2 m cone gives 1.4 hits, P(at least one) about 0.75. Then centre
weighted: 0.9 / 0.7 / 0.4 from the inside out. Per-layer chances p chain as
1 - (1-p1)(1-p2)(1-p3) for a man inside all three layers [I].

| shell  | layer radii (m) | energy (constant) | p per layer (inner, mid, outer) | P at the centre / mid / edge |
|--------|-----------------|-------------------|---------------------------------|------------------------------|
| 37 mm  | 2 / 4 / 7       | 0.00101 / 0.00102 / 0.00103 | 0.67 / 0.50 / 0.40   | 0.90 / 0.70 / 0.40           |
| 45 mm  | 2 / 4.5 / 8     | 0.00111 / 0.00112 / 0.00113 | 0.67 / 0.50 / 0.40   | 0.90 / 0.70 / 0.40           |
| 76 mm  | 3 / 6 / 10      | 0.00121 / 0.00122 / 0.00123 | 0.80 / 0.63 / 0.60   | 0.97 / 0.85 / 0.60           |

- Effect of the tiny energy itself: the AI infantry damage is 200E = 0.2 HP of 100, and armour sees 5E
  = 0.005, i.e. nothing (blast-model.md:18-19).
- Damage on a hit: `health_damage_count 500` with the die effects, the value the mod already uses for
  `effector "canister"` (human.inc:161).
- Prone or in cover: only the engine shield factor lowers the odds (it moves the soldier outward in
  distance). There is no separate prone chance [I]. If prone must count more, that needs a stance
  condition in human.inc [T].
- Friendly fire follows the game rule, through CanHarm (eIA_Actor.cpp:183) [V].
- Kill credit: eHealthDamage::Execute takes the current damage source (eIA_Actor.cpp:149-150). Whether
  a blast_hit sets it to the gunner was not traced [T]. The engine's own blast path does pass the
  attacker (edamageblastwave.cpp:337).


## 9. Penetration

### 9.1 Real figures
No test report on canister or buckshot ball penetration was found: searches of bulletpicker, DTIC and
forum sources gave none. The 1932 37 mm manual TR 1350-37A mentions wood, earth and brick, but the
figures were not readable. So the figures below are estimates from ball mass, velocity and drag,
checked against known small-arms benchmarks. All are [I].

The estimates assume a sphere with drag coefficient 0.47 in air. Speed falls as e^(-k x), with k =
0.0057 per m for the 9.5 mm steel ball and 0.0033 per m for the 12.7 mm lead ball. The Soviet canister
muzzle speed is not documented; 550 m/s is assumed.

| ball                         | v at 0 / 50 / 100 m (m/s) | energy at 0 / 100 m | mild steel at 0 / 50 / 100 m | helmet (about 1 mm hard steel) | wood | sandbag | truck body (1-2 mm sheet, planks) | gun shield (4-12 mm) | half-track side (6-14.5 mm) |
|------------------------------|---------------------------|---------------------|------------------------------|--------------------------------|------|---------|-----------------------------------|----------------------|-----------------------------|
| 37 mm M2, 3/8 in steel, 3.5 g | 762 / 570 / 430          | 1000 / 320 J        | about 3-4 / 2 / 1 mm         | perforated to about 50 m       | 25 mm plank to 100 m | stopped | perforated to 100 m       | stopped              | stopped                     |
| 45 / 76 mm, 12.7 mm lead, 10.8 g | 550 (assumed) / 465 / 395 | 1630 / 850 J     | about 2-3 / 2 / 1 mm (lead flattens) | dents, perforates only point blank | 25 mm plank to 100 m | stopped | perforated to 100 m | stopped           | stopped                     |
| 00 buck, 8.4 mm lead, 3.5 g  | 400 / 250 / 160           | 280 / 45 J          | about 1 / <1 / 0 mm          | stopped                        | thin boards near | stopped | sheet only to about 20 m | stopped        | stopped                     |

Benchmarks [I]: the M1 helmet stops .45 ACP (15 g, 260 m/s, about 500 J). The 6-8 mm plate of
half-tracks and armoured cars stops rifle ball at range, and rifle ball carries 3-4 times the energy
of these balls per unit of area.

### 9.2 What each system does to vehicles and guns in the game

| target                  | section 5 balls (mod `effector "canister"`) | G1 grid | Horten (GoH) | wanted (real) |
|-------------------------|---------------------------------------------|---------|--------------|---------------|
| infantry in the open    | 500 on contact                              | roll, 500 | 450 on contact | hurt |
| soft-skin truck         | nothing: only human.inc names the effector [V grep of interaction_entity] | nothing (5E = 0.005 on armour) | contact blast c4 0.5, r 12 m in MP: damage near every ball [V shells-HF.inc] | body holed, crew in the cab hurt |
| gun shield and its crew | a ball may touch the crew around the shield | shield volume blocks the ray: crew behind is safe, crew beside it is rolled | the 12 m MP blast reaches the crew | crew behind the shield safe |
| open-topped vehicle crew | crew exposed to a ball contact             | rolled if a ray reaches them past the hull volumes [I/T] | blast | hurt if exposed |
| half-track, armoured car, light tank | nothing                        | nothing | contact blast (small vs armour) | safe |

Project Realism's ball script was not read (its entity.pak is too large to unpack within this study).

### 9.3 Proposed game values
- Canister shell bullet, in each gun's `{parameters "canister"}`. Today it inherits the gun's AP pierce:
  37mm_m3 has projectileDamage 82 and a damage_170 table, and the block only sets the range [V]. So set
  `{projectileDamage 4}` and `{projectileDamageTable {0 4} {50 2} {100 1}}`. The 45 and 76 mm get the
  same, starting at 3. That pierces truck sheet and planks to 100 m, and never a shield, a half-track
  or a tank [I].
- Shell `{detonationThickness 1}` (as Horten), so it bursts at the first sheet or wall it strikes.
- G1 blast as 8.3. Vehicle and shield volumes shield the crews behind them by themselves.
- Shotgun (m12 + base shotgun.ammo): keep one bullet.
  - Damage: healthDamage stays 200; ProjectileDamage 8 with table {15 8} {100 0} stays. That already
    pierces only sheet near the muzzle.
  - Spreading 0.15 stays.
  - The base 0.25-energy blast (area 0.5-1.5 m) gives AI infantry 50 HP per hit: a second pellet. Keep
    it as the stand-in for the outer pellets, or remove it in a mod copy of shotgun.ammo. Owner's call.


## 10. Only the guns that had it, with historical loads

### 10.1 Tags: who can load what
- 37mm_m3, 37mm_m5 and 37mm_m6 fill "bullet37 us" [V]. The German 37mm_pak35 ALSO fills "bullet37 us"
  [V gun/37mm_pak35]; it is mounted on np_sdkfz250_10 and np_sdkfz251_10 [V].
- So a US canister that carries the tags "bullet37 us" reaches the PaK too.
  Fix: set 37mm_pak35's filling to "bullet37 ger". The German 37 mm AP, APCR, FG and HEAT files exist
  (bullet37.ger.*) [V]. This is a one-line data change in the next wave, with a test that the
  half-tracks still load.
- The Japanese ("bullet37 jap"), Italian ("bullet37_ita"), Finnish ("bullet37_fin") and German ("bullet37
  ger") 37 mm guns cannot match a file tagged bullet37 us canister [V fillings].
- The British Staghound (37mm_m6) would match. It is not US, so it gets no canister in its inventory or
  resupply; the tag alone does not stop it [V def].
- 45 mm: every 45 mm gun fills "bullet45 rus" [V], all Soviet. Tags: bullet45 rus canister.
- 76 mm: the Soviet guns fill "bullet76 rus" [V]. 76mm_zis3_2 fills "bullet76 rus art", which still
  matches, and so does 76mm_m43_2 with "bullet76 rus fg". Tagging the file bullet76.rus.canister.ammo
  keeps out the US ("bullet76 us*"), British ("bullet76 eng*") and Finnish ("bullet76_rus") 76 mm guns.
  Captured Soviet guns (the German t34_2_ger, the Romanian tacam_r2 and tacam_t60) WOULD match. They get
  no canister in their inventories.

### 10.2 Which real guns fired them
- Base Gates of Hell has no canister round at all [V set/stuff search], so the owner's first reference
  gives no dates.
- US Canister M2, 37 mm (M3 towed; M5 and M6 tank guns): in issue by 1941 (a 1941-dated round, ima-usa
  listing). Used by Marine 37 mm AT guns against Japanese attacks (en.wikipedia 37mm Gun M3).
- Soviet Shch-240 (round UShch-243), 45 mm: fired by the M1932 (19-K), M1937 (53-K) and M1942 (M-42) AT
  guns and the M1932 and M1934 tank guns (20-K) (ww2data 2015/07) [V web]. Pre-war issue [I].
- Soviet Shch-350 (round UShch-354), 76 mm: fired by the M1927 regimental gun, M1902/30, F-22, USV,
  ZiS-3, the tank guns M1927/32 (KT-28), L-11, F-32, F-34 and ZiS-5, and the SU-76 (ww2data 2015/08)
  [V web].
  - The M1943 regimental gun (OB-25) is NOT in that list. It fired the M1927 rounds, but that is not
    proven for canister [I], so it gets none until a source shows it.

### 10.3 Stowage
- No source found gives the canister share of any load, for any vehicle or gun.
  - US: forum anecdotes only (Stuarts in the hedgerows, the Pacific).
  - Soviet: the T-34 1941 load text names AP, HE and shrapnel, not canister (History of War, via
    pressreader).
- Totals are documented: T-34 77 rounds (1941), 100 (1942-43) (edu.tatar.ru T-34 reference); M5A1 147,
  M5 123 (afvdatabase); M8 80 (the mod's 40 + 40 [V]).
- Proposal: canister rounds come out of the HE count, so each unit keeps its total. Two rules:
  - towed guns and US 37 mm vehicles: about 10 % of the load [I];
  - Soviet tanks: a token 2-4 rounds [I].
- Every count below is [I] and waits for the owner.

| unit (mod def)                                  | gun            | year sets in the mod            | total stowage in the mod              | canister proposed (out of HE) | source of the gun's canister |
|-------------------------------------------------|----------------|----------------------------------|---------------------------------------|-------------------------------|------------------------------|
| m3cannon                                        | 37mm_m3        | one                              | in an include, not read               | 10 % of the load              | 37mm Gun M3 (wiki) |
| m5a1, m5a1_eng                                  | 37mm_m6        | one                              | in an include, not read (real 147)    | 14                            | same |
| m8grayhound                                     | 37mm_m6        | one                              | 80 (40 AP, 40 FG) [V]                 | 8                             | same |
| m3grant                                         | 37mm_m5        | one                              | 37 mm load not in the def (75 mm 77)  | 10 % of the 37 mm load        | same |
| dodgewc55 (M6 GMC)                              | 37mm_m6        | one                              | not in the def                        | 10 % of the load              | same |
| m37 (53-K), m42, m42_guard                      | 45mm_20k_at, 45mm_m42(_vet) | 1937 / 1942 by gun  | 15 (5 AP, 5 FG, 5 APCR) [V]           | 2 (FG 5 to 3)                 | ww2data 2015/07 |
| t26, bt5, bt7_35, bt7_35k, bt7_37_0, bt7_37_1, t70, t70_guard, ba11, kv8_41 | 45mm_20k(_vet) | 1935-1942 sets as named | 77-187 where listed (bt7_37 187, ba11 77) [V]; t26 and t70 in includes | 3                | same |
| zis3, zis3_41, zis3_42, zis3_guard, su76, su76_guard | 76mm_zis3*  | 1941 / 1942 sets               | in includes, not read                 | 3 per gun                     | ww2data 2015/08 |
| t34_0, kv1_40                                   | 76mm_l11       | 1940                             | 76 / 110 [V]                          | 2                             | same |
| kv1_41                                          | 76mm_f32       | 1941                             | 110 [V]                               | 2                             | same |
| t34_41, t34_42, t34_42m, t34_2, t34_2_guard, ot34_2 | 76mm_f34*  | 1941 / 1942 / 1943 sets          | 76-99 [V]                             | 2 (1941), 4 (1942+)           | same |
| kv1, kv1_42, kv1_guard, kv1s, kv1s_42, kv1s_guard | 76mm_zis5*   | 1941-42 sets                     | 113 [V]                               | 4                             | same |
| bt7a                                            | 76mm_kt26 (KT-28) | one                           | 75 FG [V]                             | 4                             | same (M1927/32 tank gun) |
| m43 (OB-25)                                     | 76mm_m43       | 1943                             | 11 [V]                                | 0: not proven                 | none found |
| tacam_r2, tacam_t60, t34_2_ger, 76mm_m1909_fin, staghound, np_sdkfz250_10, np_sdkfz251_10 | - | - | - | 0: not Soviet or US      | owner's scope |

Count: US 37 mm 6 units; Soviet 45 mm 13; Soviet 76 mm 20, plus bt7a; m43 none. Per-unit details come
from loads.js in the scratch folder (E:\arsenal-tmp\wave1\canister\loads.js), which reads the -vehicle defs.

### 10.4 What stays unknown
- The canister share of any stowage: no source found.
- Muzzle velocity of Shch-240 and Shch-350.
- Ball penetration tests: none found; 9.1 is estimated.
- Whether OB-25 had canister.
- Real cone angles.
- Kill credit through a blast_hit script.
- Whether `min_energy` bands with `not` work as written [T].


## 11. Open questions for the owner (second round)
1. G1 grid for the three cannons (one blast per shot, no balls): go ahead?
2. Shotgun: keep one bullet; keep or remove the base 0.25-energy blast?
3. Fix 37mm_pak35 to fill "bullet37 ger" so it cannot take US canister (also its own correct ammo)?
4. Loads: accept "about 10 % for US 37 mm and towed guns, 2-4 rounds for Soviet tanks" while no
   document gives the share, or no canister on tanks until one is found?
5. OB-25 (m43): none until a source shows Shch-350 in its load?


## 12. A combined system ("best of both worlds")

Owner, 2026-11-29: "What about a combined system of the canister for best of both worlds?"
The model behind the numbers is the scratch script E:\arsenal-tmp\wave1\canister\combined.js [I].

### 12.1 What a ball entity can really do (engine and mod read)

| step the mix needs | what the code says | cite |
|--------------------|--------------------|------|
| the ball touches a soldier | NO, today. slicer/canister.def names `{collider "canister"}`, and colliders.set has no such profile. The engine warns and uses the first profile, "nothing", which has `noContactsAtAll` and no `collideWith`. The "human" profile is `noContactsAtAll` as well, and collides only with "bush" and "mine.ap". So the mod's balls only ever strike the ground (dust) | canister.def:7; eGameEntitySerialize.cpp:375-381; colliders.set:22-25, 45-49 [V] |
| a fast ball does not pass through things | plain bodies have no sweep. At 450-760 m/s a ball moves 9-49 m per MP tick (ticks of 20-65 ms, ENG-10). Only `{simulatorId "grenade"}` traces a ray over each tick's move, and it stops the body just off the first object its profile `CollidesWith` | eBodySimulator.cpp:249-279; eGameEntity.h:439 [V] |
| fixed fan directions | NOT from one generator: the azimuth psi is always random. Only the cone angle can be fixed (alpha0 = alpha1), which puts the balls on a ring at random azimuths. A fixed fan needs one generator per ball on its own angled bone, i.e. a new bullet model | eParticleGeneratorEntity.cpp:83, :113-115 [V] |
| a timer on a spawned entity | yes: `{on spawn {delay t ...}}` and `{delete}` work (the mod uses them on the ball), and the generator's `lifetime` sets a "delete" timer | dummy.inc:418-440; eParticleGeneratorEntity.cpp:104-108 [V] |
| a per-entity state | yes: `{set "flag"}` and `{if "flag"}` | modweb/interaction/act-flow.md:5 [V] |
| a blast from a script | yes: `{blastwave c4 E r0 A r1 B}` at the entity. Its source is the current damage source, else the fire, else THE ENTITY ITSELF. So no gunner gets credit for a script blast on a carrier | eIA_GameEntity.cpp:316-346 [V]; credit [I] |
| no gravity | yes: `{gravity 0}` sets the body's own gravity | eIA_GameEntity.cpp:281-294 [V] |
| pass men, stop at walls | collider "stuff" collides with vehicles, guns, construction, sandbag and tree, not human | colliders.set:83-86 [V]; with the grenade sweep [I] |
| real penetration from a ball | NO: a ball entity is not a bullet. It has no pierce, and `effector "canister"` is named only in human.inc. Pierce against soft-skins can only come from the shell bullet (9.3) | human.inc:161 [V] |
| the cost of one blast | one search for entities in the sphere r1, one ray per volume that can be blasted, and a wave front that grows at 15 m/s (a 10 m ring takes 0.7 s) | blast-model.md:2,11-13 [V] |

### 12.2 The three combined designs

- A: G1 plus a few balls. The shell bursts at the first contact with G1's rings, and 4-8 balls cover
  the path and the flanks with direct hits only.
  - Gain over G1: almost none. Even if the balls are given a working collider and the grenade sweep,
    6 balls put 6 x 0.5 / A(d) hits on a man: 0.39 at 25 m for the 37 mm, against a real 12.
  - The visible balls can be had for free from a plain particle effect.
  - G1's fixed size and the dead zone before the burst point stay.
- B: each of K few balls carries its own chance ring.
  - Good: the expected hits are K x p x pi r^2 / A(d), so the pattern thins as 1/d^2 by itself.
  - Bad: a ring covers only about 2r of depth. A ring at the ball's end point (contact, ground or
    lifetime end) misses men at other ranges, so each ball needs a chain of timed rings.
  - That costs K x 8-10 rings, i.e. 50-80 small blasts per shot for K = 6-8.
  - The fan comes out at random azimuths (12.1).
  - B with K = 1 is cheaper and covers the same.
- C (RECOMMENDED): B with one carrier on the bore line plus a real shell. The rings grow with range,
  and the shell keeps the direct hit, the pierce and the credit.

| design | entities per shot | blasts per shot | how long it lives | men before the burst | fixed range | shape | pass-through | kill credit | mass volley of 10 guns |
|--------|-------------------|-----------------|-------------------|----------------------|-------------|-------|--------------|-------------|------------------------|
| 16-36 balls (section 5) | 16-36 | 0 | 1.6-2 s | yes, if contact worked | real | random cone | yes, and no contact with men at all today | none [I] | 160-360 bodies |
| G1 (section 8) | 0 | 1 (3 layers) | 0.7 s | NO | NO (one size) | ring | none | the gun as source [T] | 10 blasts |
| A | 4-8 | 1 | 2 s | barely (0.4 vs 12) | NO | ring + a few | the balls tunnel | G1 part [T] | 40-80 bodies + 10 blasts |
| B, K = 6-8 | 6-8 | 50-80 | 1.2 s | yes | yes | random ring | none (sweep) | none [I] | 60-80 bodies + 500-800 blasts |
| C | 1 | 8-10 rings x 2 layers | 1.0-1.25 s, plus up to 1.3 s of wave | yes | yes | spheres along the line | none (sweep; passes men by its collider) | the shell's one direct hit only; ring kills none [I] | 10 bodies + 160-200 small blasts |

MP: all three run in the game tick. The generator, the delays and the `rand` rolls all use the shared
random (net/rng.md; eIA_GameEntity.cpp:325 TraceSharedRandom) [V], so every PC gets the same pattern.
A ring fires on the first tick after its delay, so its point moves by up to one tick's travel: 2 m at
a 20 ms tick and 6.5 m at 65 ms for a carrier at 100 m/s. It moves the same way on every PC [I].

### 12.3 C in data terms (proposal, not written)

1. Canister ammo (one per gun), in the shell's view:
   - a tail with an EntityGenerator: 1 entity "canister_carrier", alpha0 = alpha1 = 0, speed 100 m/s,
     lifetime as in the tables below, rate -1 (all at once);
   - a plain particle fx of 20-40 balls with no game cost.
   Engine: eStuffBullet.cpp:27-46; eParticleGeneratorEntity.cpp:60-134 [V].
2. The shell stays a bullet:
   - healthDamage 500 on the one man it strikes;
   - the pierce from 9.3;
   - no `bullet_detonate` and no G1 rings.
3. canister_carrier.def:
   - `{collider "stuff"}`, `{simulatorId "grenade"}`, `{simulation {able 1}}`;
   - a small sphere volume with contact and contact_ground;
   - no props a human script reacts to.
4. The carrier's script:
   - on spawn: `{gravity 0}`, then one `{delay t_k {blastwave ...}{blastwave ...}}` per ring;
   - `on contact` and `on ground_hit`: `{delete}`;
   - each ring is two constant-energy layers (r0 = r1) with their own tiny energies, as in 8.1;
   - human.inc `blast_hit` rolls the chance of the matching energy band and applies
     health_damage_count 500.
5. Walls, gun shields and hulls between a ring and a man block that ring's rays as in G1 (8.1).

Rings per gun (t = time after the shot; R inner / outer = layer radius; p = chance of that layer):

| gun | ring at m (t s) -> inner R m, p / outer R m, p |
|-----|---------------------------------------------------|
| 37 mm, 10 rings, life 1.05 s | 15 (0.15) 1.2, .95 / 2.1, .90; 18.6 1.5, .95 / 2.6, .90; 23 1.8, .95 / 3.2, .90; 28.5 2.2, .95 / 4.0, .90; 35.2 2.8, .95 / 4.9, .87; 43.6 3.4, .93 / 6.1, .73; 54 4.3, .82 / 7.6, .57; 66.9 5.3, .67 / 9.4, .43; 82.8 6.5, .52 / 11.6, .30; 102.5 8.1, .38 / 14.4, .21 |
| 45 mm, 10 rings, life 1.25 s | 15 1.3, .95 / 2.3, .90; 18.9 1.6, .95 / 2.9, .90; 23.9 2.1, .95 / 3.7, .90; 30.2 2.6, .95 / 4.7, .90; 38.1 3.3, .95 / 5.9, .79; 48.1 4.2, .86 / 7.4, .63; 60.7 5.3, .71 / 9.4, .46; 76.7 6.7, .54 / 11.8, .32; 96.8 8.4, .39 / 14.9, .22; 122.2 10.6, .26 / 18.9, .14 |
| 76 mm, 8 rings, life 1.05 s | 15 1.6, .95 / 2.8, .90; 19.7 2.1, .95 / 3.7, .90; 26 2.7, .95 / 4.8, .90; 34.1 3.6, .95 / 6.3, .90; 44.9 4.7, .95 / 8.3, .90; 59.1 6.2, .95 / 11.0, .84; 77.7 8.1, .88 / 14.4, .65; 102.3 10.7, .70 / 19.0, .46 |

The ring point d is the time t x 100 m/s. Radii: inner = 0.9 w, outer = 1.6 w, where w is the real
half-width of the pattern at d. The points sit about 1 + 2.7 w/d apart.

### 12.4 Matching the real density (standing man 0.5 m2; c = centre of the pattern, e = edge at 0.8 w)

Real expected hits = balls x 0.5 / pattern area at that range, centre 1.5x and edge 0.5x the mean [I].
P = the chance of at least one hit; one hit is a kill at 500.

| gun | range m | real expected hits c / e | real P c / e | G1 P c / e | C P c / e | C centre, min-max within +-10 % of range |
|-----|---------|--------------------------|--------------|------------|-----------|------------------------------------------|
| 37  | 25      | 11.95 / 3.98             | 1.00 / 0.98  | 0.90 / 0.90 | 0.99 / 0.99 | 0.90-1.00 |
| 37  | 50      | 2.99 / 1.00              | 0.95 / 0.63  | 0.90 / 0.70 | 0.92 / 0.57 | 0.89-0.99 |
| 37  | 100     | 0.75 / 0.25              | 0.53 / 0.22  | 0.90 / 0.40 | 0.51 / 0.51 | 0.45-0.51 |
| 45  | 25      | 11.03 / 3.68             | 1.00 / 0.97  | 0.90 / 0.90 | 0.99 / 0.90 | 0.99-1.00 |
| 45  | 50      | 2.76 / 0.92              | 0.94 / 0.60  | 0.90 / 0.70 | 0.95 / 0.63 | 0.80-0.97 |
| 45  | 100     | 0.69 / 0.23              | 0.50 / 0.21  | 0.90 / 0.40 | 0.52 / 0.52 | 0.33-0.59 |
| 76  | 25      | 30.6 / 10.2              | 1.00 / 1.00  | 0.97 / 0.97 | 0.99 / 0.99 | 0.99 |
| 76  | 50      | 7.65 / 2.55              | 1.00 / 0.92  | 0.97 / 0.85 | 0.98 / 0.98 | 0.98-1.00 |
| 76  | 100     | 1.91 / 0.64              | 0.85 / 0.47  | 0.97 / 0.60 | 0.84 / 0.84 | 0.81-0.94 |

A man at 1.5 w, outside the real pattern, at 25 / 50 / 100 m:
- G1 still kills him at 0.70 / 0.40 / 0.00 (76 mm: 0.85 / 0.60 / 0.00).
- C: 0.00 / 0.00 / 0.21 (76 mm: 0.90 / 0.00 / 0.46).

How C compares:
- Its centre follows the real figures within about 0.05 at every range.
- At about 100 m the edge is too high (0.51 against a real 0.22), because the inner layer there is
  wider than 0.8 w. Shrinking the far inner radii to 0.7 w is the first tweak [I].
- G1 is too strong at 100 m (0.90 against 0.53) and too wide at short range.

### 12.5 Recommendation and the deciding test
- Recommendation: C.
  - It fixes all three G1 gaps: the men before the burst point, the one size at every range, and
    the shape, which is now spheres along the line instead of one ball of rings.
  - It fixes the ball design's gaps: no tunnelling (the sweep), and 1 body per shot instead of 16-36
    under a volley.
  - It keeps the real pierce and the direct hit on the shell.
  - What it loses against G1: ring kills credit nobody [I]. G1 credits the gun [T].
  - Fall back to G1 if the carrier will not fly straight or will not stop at walls in the test.
- What stays [T]:
  - the generator speed is in m/s after GetQuantSpeedScale;
  - `gravity 0` keeps it level for 1.25 s;
  - the grenade sweep with collider "stuff" stops it at walls and sandbags and lets it pass men;
  - the min_energy bands select one layer each;
  - kill credit;
  - the cost of 200 small blasts in a 10-gun volley;
  - the wave delay that players see (up to 1.3 s at 100 m).
- Smallest deciding test on `E:\RobZ Realism\robz blast test range\`, in a copy of the mission, not
  the mod:
  1. Put one US 37 mm M3 50 m south of the S3 post (AI plain soldiers at 2-30 m to the east of the
     post) and aim it at the post.
  2. Fire 10 canister shots of C and 10 of G1, restarting between shots. Count deaths at each
     soldier's offset.
  3. Repeat at 25 m and 100 m.
  4. Then put the gun behind the row W brick wall, with soldiers beyond it.
  5. Give the carrier a visible fx for the test only, to see its flight.
  6. C wins if the deaths follow the 12.4 table within about 0.15 and nobody behind the wall dies.
     G1 wins if the carrier sinks, stops on men, or flies through the wall.
  7. Read game.log after each run, for "collider profile ... not found" and script errors.

## Built 2026-11-29: what was written, where, what differs from 12.3 and why

Design C as in 12.3, written into the loose tree `robz realism mod 1.31.0`. Not run in the game: every behaviour is [T]
until the canister lanes of `robz blast test range` (README "Canister lanes") pass. Records for BALANCE / CHANGES:
`E:\arsenal-tmp\wave1\canister.records.md`. Ring numbers: `E:\arsenal-tmp\wave1\canister\ringcalc.js` (out: ringcalc.out.txt).

### What was written
| file (resource/...)                                   | what |
|-------------------------------------------------------|------|
| entity/service/slicer/canister_carrier_{37,45,76}.def | the carrier: piece.ext, collider "stuff", simulatorId "grenade", sphere 0.1, no props |
| entity/fx/weapon/canister_tail_{37,45,76}.def         | the tail: one entitygenerator, alpha 0, speed 100, lifetime = carrier life |
| set/interaction_entity/dummy.inc                      | {"canister_carrier_NN"}: gravity 0, one {delay t} with two blastwaves per ring, delete at the end, on contact and on ground_hit |
| set/interaction_entity/human.inc                      | blast_hit dispatcher; old handler renamed "blast_hit_main"; "canister_ring" (19 bands), "canister_kill" (500) |
| set/stuff/shell/bullet37.canister.ammo                | + tag us, + detonationThickness 1 |
| set/stuff/shell/bullet45.rus.canister.ammo, bullet76.rus.canister.ammo | new |
| set/stuff/gun/37mm_m3, 37mm_m5, 45mm_20k, 45mm_m42, 76mm_zis3, 76mm_f32, 76mm_l11, 76mm_f34 | {parameters "canister"}: scale_canister, speed, healthDamage 500, pierce 9.3, bullet_view tail |
| 40 unit defs (records file)                           | canister item, HE count lowered by the same number |
| properties/resupply_generic.inc                       | 12 rows (US 37 in 5 tables, Soviet 45 in 5, 76 in 2) |
| properties/robz/range_scale.rules.inc (+ tools seed), range_scale.inc | group "canister" ({ammo "canister"}), macro scale_canister |
| localization/desc/mod/ammo/usa/shell.inc, rus/shell.inc | three names |

### What differs from 12.3 and why
1. Range-scaled rings. 12.3 put the rings at real distances out to 102-122 m. The owner asked for a range-scale rule:
   game range = 45 + real effective range / 6 (the small-arms line), so 78.3 / 86.7 / 95 m. Every ring point is the
   real distance x k (0.3917 / 0.3467 / 0.3167) and the rings end at the game range; the pattern half-width w keeps the
   real cone angle (w = kw x game m), and the chances are fitted to the real density at the matching real distance.
2. More, closer rings. 12.3 spaced the points 1 + 2.7 w/d apart (0.85 of the outer width). That left gaps on the line
   (37 mm at real 100 m: 0.20 against a real 0.53). Spacing 0.5 fixes it; cost 38 / 36 / 32 blasts per shot (12.3: 20).
3. Chances by a fit, not by hand, and the inner radius shrinks from 0.9 w to 0.7 w along the shot (the 12.4 edge fix).
   Remaining misses: 37 mm at real 50 m edge 0.84 (real 0.63); 45 mm at real 100 m centre 0.66 (real 0.50); a man at 1.5 w
   (outside the real pattern) still dies at 0.45 / 0.30 / 0.10 (37 mm), because the outer layer is 1.6 w.
4. Energy codes 0.0001 x (1 + p), not 8.1's 0.001xx. The rings have no source, so `stuff ""` (true for any blast with a
   source, eTags.cpp:29-32, eIA_If.cpp:332-345) sends every shell, grenade and mine blast to the old handler unchanged,
   whatever its energy. Only sourceless blasts of 0.0001-0.0002 roll a canister kill [I]. Side effect: a scripted
   sourceless blast whose falloff passes that band can roll one too (a ring 0.1 mm thick, in practice never) [I].
5. Tail name: the fx is canister_tail_NN, not canister_carrier, because the fx and the carrier entity cannot share a name.
6. 37mm_m3's old {parameters "canister" {range 100 100}} block was replaced. slicer/canister.def and the dummy.inc
   "canister" ball block are left as they were (no ammo uses them; its collider "canister" is not a profile in colliders.set).
7. Kill credit: none for ring kills (no bullet inflictor on the tracer or the generator, eBullet.cpp:338,
   eParticleGeneratorEntity.cpp:96-103). G1 would credit the gun (eBullet.cpp:436-446, edamageblastwave.cpp:236-239) [I, T].
   Kept C, as the brief allowed; the gap needs engine work.
8. Collider: reused "stuff" (colliders.set:83-86). Budget: 27 colliderId names + 2 names used only in collideWith /
   noContactWith (vehicle, ammo) = 29 of 32 (eTaggedFlags<32,int8>, eColliders.h:34). Nothing added.
9. 76 mm ZiS-5 (KV-1): no mod copy; the base file is {from "76mm_f34"}, so the f34 block covers it and 76mm_zis5_vet.

### Open points
- 76mm_m43 (m43.def) and 76mm_kt26 (bt7a) have the filling "bullet76 rus" but no canister block: resupply can hand
  them canister rounds that fly with the gun's own values and no rings. A block (or a filling change) needs an owner call.
- 45 / 76 mm speeds 550 m/s are assumed (MV not documented).
- Cost: up to 38 small blasts per shot; a volley of 10 guns = 380 blasts in about 1 s [T].
- Cosmetic side effects of the rings [T]: windows break (windows.inc blast_hit has no energy test; kept, a real
  canister breaks glass). The others were guarded in the review below.

### Review 2026-11-29 (E:\arsenal-tmp\wave2\redteam.md R3, R14, R15, R20, cost line): known limits and guards
- R3 (holds). blast_safety.inc's {on blast_hit} sets the blasted_* locks before its first energy test, so every
  ring that reached a tank area locked it and real HE in the lock time did not count. fortify.inc "trench" does the
  same with its "blasted" tag. Fix: one guard at the entry of each, `{if min_energy 0.0002` around the whole handler
  (rings are 0.000105-0.000195; min_energy is strictly greater, eIA_If.cpp:392-397). No new flag name. The other
  vehicle, gun and structure handlers test energy (0.1 and up) before any lock or count; checked one by one
  (E:\arsenal-tmp\wave1\canister\handlers.out.txt). Left on purpose: the tank commander duck (tank.inc com_mode,
  rand 0.8 on any blast hit: a canister hit makes him duck) and windows.
- Same guard where a ring did work for nothing: cannon.inc longtom_script blast_hit (two delays), dummy.inc
  "flesh part" blast (volumes off 3 s, five blood rolls), "small part" / "medium part" blast_hit (an impulse per ring),
  flora.inc tree crown blast (crown sound per ring) and "cabbage" blast_hit (an impulse per ring). Not guarded (no
  effect below their own test): dummy.inc "stuff" -> blast_physics (min_energy 0.3), every min_energy 0.1+ handler.
- R15 (claim wrong in part). The script blastwave takes g_damageSource, else the fire, else the carrier
  (eIA_GameEntity.cpp:335-345), but eInflictor::Set(entity) keeps only an item's stuff or an actor: the carrier is
  neither, so the record is cleared, entity = null, player = none (eInflictor.cpp:38-48, :50-70). The static_cast at
  edamageblastwave.cpp:191, :337 is of a null pointer, and CanHarm(null) reads no player (eScenePlayer.cpp:125-139):
  no invalid read, no crash risk [V code]. Weapon and ammo stay null, so the hit command has no stuff and
  `stuff ""` is false (edamageblastwave.cpp:317-319, eIA_If.cpp:332-339): the dispatcher's premise holds [V code].
  Consequence: a sourceless ring harms every side, friendly fire off or on (CanHarm: side >= PLAYER_COUNT -> true).
  Own men inside a ring sphere (15 m and on, near the bore line) die like enemies [T: README friendly-fire test].
  Data cannot give the carrier a player: an entity's record comes from its stuff's inflictor or from an actor.
- No kill credit for ring kills (item 7 above; the record is empty, so the stats event and the kill list name nobody) [I].
- R14 (holds, accepted). Rays stop when the energy is used up (edamageblastwave.cpp:174-195), so a man between the
  carrier point and another man shields him from that ring's rays through him. A ring's sphere has full energy inside
  r0 (GetDamageAt, :262-270), so the shield is any body closer to the carrier on the same ray. The shot then hits the
  men behind less often than the fitted chance; in a file of men on the bore line the second and third man get only
  the rays that miss the first. The cheap fix (a second layer 0.3 m higher) doubles the blast count: not done.
- R20 (holds as one roll). "canister_ring" is one if / else-if chain: only the first band whose min_energy holds is
  taken and it rolls rand once (eIA_If.cpp:350-357); blast_hit is called once per entity per blast
  (edamageblastwave.cpp:325-329). So one roll per man per ring layer, at most 38 / 36 / 32 per shot for a man near
  the line. Nothing changed. The engine's debug stop in rand (seed 0xab8e3a58, eIA_If.cpp:352-354) is in every rand
  of every script, vanilla included: engine work, out of data reach.

### Wave 3 2026-11-29: owner decisions, targeting, the AS64 engine change
Owner, 2026-11-29: "No canister should do Ll those things you list under guards" (answering "canister rings will no
longer make tank commanders duck or break windows off the line of fire"). Decision: rings duck tank commanders
(tank.inc com_mode, rand 0.8) and break windows (construction/windows.inc blast_hit) on purpose; no guard there.
The eight guards above stay.

How a gun picks a shell (engine read [V code], not run):
- set/target/ammo.set holds one rule list per target class (human, human in_bush, human in_cover, car, cannon,
  airborne, armoredcar, light_tank, tank). A rule matches when the ammo's tags hold the rule's words; options:
  ground, volume, disable, enable_for_ai / _user / _human_user, check_grenade, ready_for_shot, charging. Nothing
  else: no range, no count, no distance cap (eTargetSelectAmmo.cpp:137-168).
- Priority = how many rules stand below it in its block; the engine adds a catch-all with -1 = never
  (eTargetSelectAmmo.cpp:174-182). Per ammo, the first matching rule counts; in_bush / in_cover blocks are tried
  before the plain human block and fall through to it (eTargetSelectAmmo.cpp:44-110).
- Guns and vehicles (eVehicleBrain::PickWeapon, eVehicleBrain.cpp:375-428): for each gun and each of up to 4 ammo
  types in reach, keep the highest priority >= 0, then load it (eVehicleBrain.cpp:218-224; attack order:
  eOrderItem.cpp:740-750). There is no per-ammo range test here; only the attack order checks the gun's current
  maxRange (mode 1, eVehicleBrain.cpp:388-393). Out of range, the brain asks to drive closer (eVehicleBrain.cpp:228-231):
  a towed gun cannot, so it waits. Infantry weapons do test the ammo's own range (eWeaponSelector.cpp:161-166).
- ready_for_shot / charging hold only when that ammo type is already in the gun (eTargetSelectAmmo.cpp:30-37).

Before: no rule named canister, so a canister round had priority -1 for every target. A gun never chose it and,
once the player loaded it by hand, swapped back to HE on the next man it saw. After (ammo.set, plain human block,
two rules after {"shell fg" {charging}}): {"canister" {ready_for_shot}} = 75 and {"canister" {charging}} = 74.
- Men in the open or in a bush: 75 / 74 beat HE not loaded (71), so a gun that has canister in keeps firing it.
- Men in cover: HE in the in_cover block (79) wins, so the gun swaps to HE.
- Vehicles, guns, planes, structures: no canister rule, -1, so the gun loads AP / HE (structures have no target class).
- A gun never loads canister by itself (no plain rule): the player loads it with the ammo button, bots never do.
Why no plain rule: with no per-ammo range test, a plain rule would load canister for men far beyond 78-95 m and the
gun would wait there instead of firing HE. Cannot be said in data: range per ammo, "not on a single man" (no count
or group field), "men in the open" beyond the cover state. Left as is: 37mm_l40's {parameters "canister" {range 100}}
(no round with the tags "bullet37_ita canister" exists, so it never applies) and the shotgun (its ammo "ammo shotgun",
tags "bullet stackable pierce", has no canister word; human weapons pick ammo in eWeaponSelector).
Known gap [T]: with canister loaded and only men beyond canister range in view, the gun waits (study test, README).

AS64 engine work needed (asked for, not done by this part):
1. eVehicleBrain::PickWeapon: skip an ammo type whose own aim range (eStuffWeapon::GetAimRangeWith) is shorter than
   the distance to the contact, as eWeaponSelector.cpp:161-166 already does for infantry. Then a plain
   {"canister"} rule can be added and guns pick canister by themselves inside its range only.
2. Optional: an ammo-rule field for a minimum number of men near the target (e.g. {min_targets N R}), so a gun does
   not spend canister on one man. Not in the engine today.
3. Part canister-engine (E:\arsenal-tmp\wave3\canister-engine\DATA-CONTRACT.md): a blast from an entity spawned by a
   bullet's tail carries the firing gun's actor. On AS64: friendly fire follows the lobby rule and ring kills credit
   the gun crew. The original MoW:AS2 exe keeps today's behaviour: rings harm every side and credit nobody. The
   dispatcher still needs weapon and ammo of the ring's source to stay null on both engines.

### 2026-11-29 (late): AS64 engine changes dropped

Owner: "Also drop the as64 engine changes. Only describe them broadly for jow" (for now).
- The ring-owner change (point 3 above) is not in the engine: it was taken out of the engine tree again; the diff is
  kept at E:\arsenal-tmp\wave3\canister-engine\ring-owner.patch.
- On AS64, as on the original game, the rings are sourceless: they harm every side and credit nobody.
- Guns fire canister only when it is loaded by hand (points 1 and 2 above are not written).
- Both ideas are described broadly in robz-as64-engine-ideas.md (ideas 1 and 2).

## 13. Grid variant (design D), 2026-11-29

Owner's idea: a grid of dummy carriers that change shape to stand for the spread over distance and delete themselves
when they hit something; the carriers that meet nothing fly on. Built in the blast test range only, 37 mm only, as a
test round "cgrid" beside C's "canister". Not run in the game. Generator: E:\arsenal-tmp\wave10\grid\gridgen.js
(model in gridcalc.js; tables in gridgen.out.txt). Rerun `node gridgen.js --write` after post.js, canister_test.js
or fuze_test.js (those rebuild 0.mi and drop the grid lanes).

### 13.1 Engine facts ([V] = read in the AS64 source; behaviour in the game is still [T])

1. Fixed directions [V]. Each particleview has its own generator. `{psi a}` turns the emit axis about the WORLD
   vertical from the shell's flight line (azimuth + a; `{theta b}` adds to the polar angle). There is no roll term,
   so "left" stays left. Angles are degrees; a deviation of 0 draws no random.
   eParticleGenerator.cpp:239-249, :319-339, :59-66; the tracer is turned to its velocity at eBullet.cpp:529.
   1b. The cell is created with a position only: its own frame is the world default, not the flight line
   (eParticleGeneratorEntity.cpp:88-90) [V].
   1c. The emission radius defaults to 1 m: without `{radius 0}` each entity starts 1 m off the line at a random
   angle round it (eParticleGenerator.h:35, eParticleGeneratorEntity.cpp:81-83) [V]. C's tails have no radius.
2. Same tick, shared random [V]. All views restart together with spawn delay ZERO, so all 5 cells leave on the same
   first tick (eParticleGenerator.cpp:86-96, eTime.h:124, eParticleGeneratorEntity.cpp:64-65). Each cell takes
   2 draws (entity pick, start angle) from the shared sim random, in the same order on every machine
   (eParticleGeneratorEntity.cpp:69, :83; eRandom.h:45).
3. Per-cell delete, no cell-cell hits [V]. contact and ground_hit are per entity (eGameEntityPhysics.cpp:643-665).
   Collision is one-way on the profile's collideWith and a pair forms if either side collides
   (eGameEntityPhysics.cpp:125-145, :181-184). Profile "stuff" does not list "stuff" (colliders.set:83-86): cells
   never hit each other. Thrown grenades (profile "grenade" lists stuff) can hit a cell.
   3b. The grenade simulator sweeps one centre ray per tick (eBodySimulator.cpp:249-279); ground_hit fires only above
   2.5 x the speed unit (:470-475); a fast ground touch keeps 15% of the speed (:218-241) [V].
4. Entity caps [I]. entitymanager.set has no group for these names; no global entity cap was found in the engine.
5. `{speed 0}` in emissionarea [I]. Rate 0: after the first entity the next delay is FloatToInt(1000 / 0)
   (eParticleGeneratorEntity.cpp:128-131). +inf through FloatToInt is a shift by 105 bits (undefined; x86 masks it
   to 9, which gives 0, eFloatToInt.h), so the delay may never grow and the loop (:64-65) may emit without end. The
   default (-1) stops after one. Only the 20 canister tails use 0; 290 other generators in the mod use the default.

No fact kills the design. D's tail uses `{radius 0}` and no `{speed}`. C's tails keep both points (open point).

### 13.2 Reshaping: set_skeleton and scale (owner: "change the shapes with a skeleton set command")

The earlier line "no script action can reshape a model" is withdrawn.
- set_skeleton (eIA_Skeleton.cpp:312-342) calls Entity::SetSkeleton(target, original name + suffix, sync). It loads
  the entity def `<name><suffix>` and swaps the model; the volumes are copied and rebuilt, then the zones, obstacle
  area and stationary flag are updated (eEntityAPI.cpp:89-152, :126-139) [V].
- The word `sync` means "keep the pose" (copy the bone state), not network sync (eEntityAPI.cpp:98-100) [V]. It draws
  no random and runs inside the sim tick, so it is the same on every machine [V by code; MP [T]].
- Suffixes always add to the ORIGINAL name (SetModel changes the model name, not the resource id,
  eEntity.cpp:201-215): `_g1`, `_g2`, `_g3` each name a def of their own [V]. A failed load logs
  "SetSkeleton() failed: entity '...'" (eEntityAPI.cpp:93) [V].
- Text-only variants work: a def may hold `{box x y z}` (full sizes) and spheres with no 3D file
  (eGameEntityVolumeGeneric.cpp:88-93, eTraceVolume.cpp:666-668) [V]. Real use: the mod's fortify.inc:86
  `{set_skeleton "_x"}`.
- scale (eAction_Scale, eIA_Skeleton.cpp:592-642) runs on interaction timers in the sim tick, in steps (40, or one
  per 0.1 s). SetScale sets a scale bone matrix, clamped 0.1-10 (eEntity.cpp:250-270, :51-52) [V]. Volumes take
  their frame from the bone (eGameEntityVolume.cpp:193-201), so collision may scale as well, but that is [I]. D uses
  set_skeleton, which rebuilds the volumes for certain.
- What the growing shape buys: a cell's catch box widens with the pattern (lane width 0.4 w at mid band: 0.79 m,
  1.40 m, 2.24 m from 15, 30 and 50 m), so a wall corner or hull that covers part of a lane stops that cell, not only
  one that meets its centre ray.
- What it does not buy: kills. Men use profile noContactsAtAll and "stuff" lacks the human group, so no contact or
  overlap pair forms with a man (overlap event eGameEntityVolume.cpp:151-159 needs a pair) [V]. Kills stay as chance
  discs (blastwave c4 into the human.inc canister_ring dispatcher, unchanged).
- The box keeps the world frame (fact 1b), not the flight line; it is square across (W x W x 1.2 m) so the turn
  matters less. At 100 m/s a body moves 5 m per tick: a thin side obstacle is caught only where a tick ends in it [I].

### 13.3 Design numbers (37 mm, test only)

- Layout fan5b: 5 cells on a level fan at 0, +-0.4 w, +-0.8 w (w = 0.0875 x game m); psi 0, +-2.005, +-4.004 deg.
  A ring of 7 (bore + 6 at 0.6) was tried and dropped: its low cells meet the ground near 22 m and its high ones
  pass over heads.
- 22 discs per cell from 8 m to 78.3 m (geometric), radius 0.8 w at each disc. Chances per class (c / inner / outer)
  fitted to the real pattern with a robust term (one side's cells dead: the open-side men keep the real chance).
  Fit error (weighted mean square): C 0.0137, D 0.0042.
- Growth: set_skeleton `_g1` at 0.150 s, `_g2` at 0.300 s, `_g3` at 0.500 s; end and delete at 0.833 s.
- Energy code as C: E = 0.0001 x (1 + p), bands of 0.05 up to 0.95.

### 13.4 Chance table (one standing man; real / C / D; game m, real m in brackets)

| range      | centre             | 0.8 w              | 1.5 w           |
|------------|--------------------|--------------------|-----------------|
| 9.8 (25)   | 1.00 / 1.00 / 1.00 | 0.98 / 0.64 / 0.95 | 0 / 0.45 / 0    |
| 19.6 (50)  | 0.95 / 0.84 / 0.83 | 0.63 / 0.84 / 0.30 | 0 / 0.30 / 0    |
| 39.2 (100) | 0.53 / 0.46 / 0.32 | 0.22 / 0.23 / 0.15 | 0 / 0.10 / 0.10 |
| 58.8 (150) | 0.28 / 0.28 / 0.35 | 0.10 / 0.10 / 0.10 | -               |
| 78.3 (200) | 0.17 / 0.19 / 0.05 | 0.06 / 0.05 / 0.10 | -               |

Behind cover (2D ray model; test lanes dhouse and dhull):

| case                              | man                   | real | C    | D    |
|-----------------------------------|-----------------------|------|------|------|
| house corner, l1/l2 dead at 20 m  | 40 m, +2.8 (behind)   | 0    | 0.23 | 0.00 |
| house corner                      | 40 m, on the line     | 0.51 | 0.46 | 0.29 |
| house corner                      | 40 m, -2.8 (open)     | 0.21 | 0.23 | 0.15 |
| house corner                      | 60 m, +4.2 (behind)   | 0    | 0.05 | 0    |
| hull, c dead 15.1 m, l1/l2 13.9 m | 30 m, +2 (behind)     | 0    | 0.32 | 0    |
| hull                              | 30 m, on the line     | 0.72 | 0.73 | 0.30 |
| hull                              | 30 m, -2 (open)       | 0.37 | 0.32 | 0.30 |

45 mm and 76 mm (not built): 45 mm D 73 blasts against C 34 (error C 0.0099, D 0.0032); 76 mm D 77 against C 32
(error C 0.0169, D 0.0047).

### 13.5 Cost

- Per shot: D 5 bodies + 76 disc blasts + 15 set_skeleton; C 1 body + 38 blasts. D = 2.0 x C in blasts (aim: 3 x).
- 10-gun volley: D 50 bodies + 760 blasts + 150 set_skeleton; C 10 bodies + 380 blasts. Frame cost [T].

### 13.6 Risks and open points

- C's tails: `{speed 0}` (fact 5) and no `{radius 0}` (fact 1c: the carrier starts up to 1 m off the line, maybe 1 m
  low at a 1 m line height) [I]. Not changed in this job; owner to decide. Test: one C shot, watch for a stall or
  many carriers.
- The tracer may fly one tick before the cells emit: the cells start a few m downrange [T].
- The test trail fx may vanish at the first set_skeleton (the model swap hides views) [T].
- A grazing ground touch may not fire ground_hit (speed threshold) and slows the cell to 15%: its later discs would
  bunch [T]. Mass and speed after the volume rebuild [I].
- Left/right sign of psi [I]: check on lane dhouse which side the l cells take.
- The grid lanes give each gun 10 canister + 10 cgrid; inventory capacity [T].
- No kill credit, harms every side: as C. Men do not shadow each other (study R14): as C.
- Rising ground cannot be built on the flat range: proxy = attack ground short of the men; a slope map is open.

### 13.7 D against C

Better: zero behind cover where C gives 0.23-0.32; a sharper pattern edge (0 at 1.5 w where C gives 0.30-0.45 close
in); a lower mean fit error; each lane dies on its own.
Worse: 2 x the blasts, 5 bodies and 15 model swaps per shot; under-kill on the open side next to cover and on the
line behind a hull (a dead cell takes its lane's chance with it); dips (39 m centre 0.32 against 0.53, 78 m centre
0.05 against 0.17); more parts that are [T].
Deciding test: robz-shrapnel-fuze-test.md section 8.

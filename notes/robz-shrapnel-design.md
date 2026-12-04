# RobZ Realism: shrapnel shell design and the missing rounds (2026-11-29)

Status: DESIGN ONLY. No game file, tool or other note was changed. Nothing here was run in the game.
Owner's words (2026-11-29): "Also start designing the shrapnel shells based on the canister rounds and figure
out which ones we are missing".
Tags: [V] read in data or code (path:line), [I] inferred, [T] needs a game run, [R] read in a source today
(title or URL), [K] recalled from memory (work and confidence).
Mod root below = `robz realism mod 1.31.0/resource/`. Engine paths are under the as64 source tree.
Scratch (models and listings): `E:\arsenal-tmp\wave5\shrapnel\`: census.js / census.out.txt (gun files and
the units that mount them), zone.js / zone.out.txt (ring model), goh\ (unpacked base Gates of Hell
gamelogic.pak, read only).


## 1. What a shrapnel shell is

1. A thin steel case full of lead balls over a small black-powder charge and a time fuze in the nose.
   Soviet 76 mm Sh-354: 260 balls of 12.7 mm, 11 g each, 85 g of powder [R ww2data.blogspot.com 2015/08,
   "76mm Artillery and Tank Gun Projectiles"].
2. The gunner sets the fuze so the shell bursts in the air a little short of the target and above it.
3. The charge blows the balls out of the nose. They go on FORWARD in a cone at the shell's speed plus about
   150 ft/s [R en.wikipedia "Shrapnel shell"] and beat a long, narrow strip of ground.
4. Balls stay lethal about 300 yards past the burst for field guns, over 400 yards for heavy guns [R same].
5. Canister is the same idea with no fuze: the case breaks at the muzzle and the cone starts at the gun.
   Shrapnel with the fuze set to zero ("on canister") serves as canister in close defence [K Soviet gun
   manuals, medium confidence].
6. HE throws fragments all round from the point of burst, mostly on impact; shrapnel throws them forward only.
7. Shrapnel is good against men standing or moving in the open, poor against men in trenches, behind walls or
   under roofs: the balls come in at a shallow angle and the charge has no blast.
8. Set "on impact" the shell is a weak AP stand-in: the Soviets fired it so at tanks in 1941 when AP was short.
   Base Gates of Hell does exactly this for the KT-28 (section 5.1) [V].
9. Most armies replaced it with time-fuzed HE between the wars. In WWII the Soviet Union, Japan and Italy still
   issued it; the US and Britain kept old stocks; Germany had dropped it for its field guns [K, medium].
10. The game has no time or proximity fuze. Owner: "no timed or proximity air burst yet exists so it's by
    chance".


## 2. What the mod has today

No shrapnel at all. Details:

| item looked for                       | where                          | found                                       |
|---------------------------------------|--------------------------------|---------------------------------------------|
| round file named shrapnel             | set/stuff/shell (297 entries)  | none [V file list]                          |
| the word shrapnel anywhere            | set/stuff, properties, locale  | none [V grep]                               |
| shell kinds (by file suffix)          | set/stuff/shell                | no shrapnel kind [V]; list below            |
| forward-cone system                   | canister design C              | the only one; built, not run in the game    |
| "zenite" rounds                       | bullet20..40 *zenite*          | small AA rounds, impact fuzed [V]           |
| "cu" rounds                           | bullet47_ita.cu, bullet75_ita  | Italian EP hollow charge [V header]         |
| the open owner question               | robz-open-items.md:60 Q-23     | "BT-7A shrapnel round" [V]                  |

Shell kinds in the mod [V `ls | uniq -c`]: fg 99, ap 32, heat 22, apcr 20, apcbc 18, aphe 14, sm 9, apc 7,
wp 6, art 6, aphebc 6, zenite 5, hvap 4, heatc 4, heatb 4, apds 4, canister 3, heata 2, cu 2.
Canister parts (all [V]):
- rounds set/stuff/shell/bullet37.canister, bullet45.rus.canister, bullet76.rus.canister .ammo;
- carriers entity/service/slicer/canister_carrier_{37,45,76}.def;
- tails entity/fx/weapon/canister_tail_{37,45,76}.def;
- carrier script set/interaction_entity/dummy.inc:649-720 (76 mm); dispatcher human.inc:712-755.

Where Q-23 came from: the short Soviet 76 mm pass (BALANCE.md section 0zn, line 562) moved 76mm_kt26 (BT-7A)
and 76mm_m43 (OB-25) to their own regimental rounds "bullet76 rusreg" (fg and heat only). Base Gates of Hell
gives the KT-28 a third round labelled as the shrapnel shell (5.1). BALANCE.md:665 "No shrapnel round for the
BT-7A (owner has not decided)", :674 "BT-7A: a shrapnel round for the KT-28?" [V].


## 3. What the game can do without engine changes

### 3.1 Engine facts that decide it (all [V])

| fact                                                                  | cite                                |
|-----------------------------------------------------------------------|-------------------------------------|
| a shell past its max distance vanishes; it does not burst             | game/entity/eBullet.cpp:542-545     |
| bullet-tagged rounds get maxDistance (3.2 - r^2) x aim range          | eBullet.cpp:324-329                 |
| a shell bursts only on a hit (ground, wall, sheet, script detonate)   | canister study 8.1                  |
| the burst spawns the ammo damage effects at the hit, along the flight | eBullet.cpp:436-457                 |
| tail views are copied onto the tracer, which rides the real arc       | eBullet.cpp:332-347, 518-531        |
| no drag: drop = 1/2 g t^2, g = g_gravity x the weapon's gravity       | eBullet.cpp:303-311, 491-523        |
| view `Delay` counts down only for sprite views of an FX entity        | game/entity/eEntityFX.cpp:62-73     |
| entity generator: first entity on the first tick, cannot be held     | eParticleGeneratorEntity.cpp:60-134 |
| back; each emission picks a random entity kind                        | (same)                              |
| particleview `Offset` moves the emit point in WORLD axes (z up)       | eParticleView.cpp:136-140           |
| `Psi` / `Theta` with no spread tilt the emit axis by a fixed angle    | eParticleGenerator.cpp:319-339      |
| the particle generator reads a `Color` key                            | eParticleGenerator.cpp:44           |
| script blastwave takes `offset x y z`, world axes with no bone        | eIA_GameEntity.cpp:315-347          |
| a spawned entity can run `{delay t ...}`, `{gravity}`, `{delete}`     | dummy.inc:649-720; act-entity.md:13 |
| ring blasts have no source: they hurt every side and credit nobody    | canister study, Review R15          |
| the vehicle brain weighs at most 4 ammo types per gun row             | eVehicleBrain.cpp:375-428 (`i < 4`) |

So no data path gives a burst that depends on the distance to the target. What data CAN do: start the rings
at a FIXED time (so a fixed distance) after the shot, on a carrier that leaves the muzzle with the shell.

### 3.2 The options

Cost basis: canister design C = 1 carrier entity + 32-38 small sourceless blasts per shot [V study, Built].
MP: every option below that uses a carrier syncs as canister does (generator, delays and rand run in the game
tick on shared random) [V study 12.2].

| #  | option                         | per shot          | verdict                                          |
|----|--------------------------------|-------------------|--------------------------------------------------|
| O1 | fixed-fuze line carrier        | 1 + 34-38 blasts  | RECOMMENDED for direct-fire guns                 |
| O2 | O1 with 2-3 fuze settings      | as O1             | costs items and AI slots; later if needed        |
| O3 | fuze zero ("on canister")      | as O1             | FALLBACK; canister with the shrapnel numbers     |
| O4 | cone thrown from first contact | 1 + rings         | rejected: cone starts at the target, into ground |
| O5 | arc carrier (rides the shell)  | 1 + rings         | second step, howitzers (S4)                      |
| O6 | timed tail on the true arc     | -                 | not possible [V 3.1]                             |
| O7 | chance burst on obstacles      | 0                 | that is today's "by chance": HE-like, no cone    |

O1 fixed-fuze line carrier. How: canister parts as built; the carrier script holds its rings until
t_b = d_b / 100 s, then fires a forward cone of rings from d_b on, raised by `offset 0 0 h`.
Limits: one burst distance d_b per round, whatever the target range; men nearer than d_b get only the shell's
own hit; the carrier flies the launch line (gravity 0), not the arc: fine for direct fire (drop under 1 m at
180 m game [I]), wrong for howitzer arcs. Player sees: tracer to the aim point, an air puff at d_b (3.3).

O2 several settings. Two or three round files per gun ("short", "long"). One inventory item and one ammo
button each; the brain sees only 4 ammo types per gun [V]; resupply rows double. The player picks the setting
by the round's name.

O3 fuze zero. O1 with d_b = 10-20 m: in effect canister with the shrapnel cone and ball count. No reach beyond
the canister range; duplicates canister on guns that have it.

O4 first contact. The shell's burst effect carries an fx whose entity generator throws a carrier forward from
the hit point. The cone starts AT the target and goes past it; from a ground hit it points into the ground and
contact_ground deletes the carrier at once. Real percussion shrapnel was weak for the same reason.

O5 arc carrier. The tail emits the carrier at the shell's own game speed; the carrier script sets the shell's
gravity (g x the weapon gravity factor), so with no drag on either it flies the same parabola [I]. Still a
fixed time, so on a howitzer the burst lands somewhere else for every elevation. Ring points quantise by one
tick of travel: 170 m/s x 65 ms = 11 m. The carrier speed after the engine's speed scaling is [T].

O6 timed tail. Not possible: `Delay` is sprite-and-FX-entity only, and a generator's first emission cannot be
held back [V 3.1].

O7 chance burst. The shell bursts where it strikes trees or roofs (detonationThickness) as any shell does: the
owner's "by chance". It gives an HE-like burst, not a forward cone.

Recommendation: O1, one fuze setting per round (d_b fixed for that gun and named on the round), direct-fire
guns only. Fallback: O3 (fuze zero) if the delayed carrier does not hold its line or timing in the test; it is
the canister system with other numbers and the same test. O5 for howitzers is a second step (S4).

### 3.3 What the player sees
- The tracer flies to the aim point as any shell; the head strikes the man or ground it reaches.
- At t_b a white puff in the air: a second, plain particle view in the tail whose one particle flies at
  100 m/s and stays transparent until t_b by its `Color` key, then shows [I, T]. Render only, no game cost.
- No dust per ball; the ring hits play the soldier's own hit effects.


## 4. The design (O1)

### 4.1 Parts

| part              | reused as is                                         | new                                     |
|-------------------|------------------------------------------------------|-----------------------------------------|
| dispatcher        | human.inc:712-723: sourceless 0.0001-0.0002 blasts   | nothing                                 |
|                   | go to "canister_ring"                                |                                         |
| bands             | human.inc: 19 codes E = 0.0001 x (1 + p), p .05-.95  | nothing                                 |
| kill              | "canister_kill": health_damage_count 500             | nothing                                 |
| carrier .def      | canister_carrier_76.def body: piece.ext, collider    | entity/service/slicer/                  |
|                   | "stuff", simulatorId "grenade", sphere 0.1           | shrapnel_carrier_NN.def                 |
| tail fx           | canister_tail pattern: 1 entity, alpha 0, 100 m/s,   | entity/fx/weapon/shrapnel_tail_NN.def   |
|                   | timetolive 0.05                                      | + the puff view (3.3)                   |
| carrier script    | canister block shape: gravity 0, timed delays, two   | {"shrapnel_carrier_NN"} in dummy.inc;   |
|                   | blastwaves per ring, delete on contact / ground hit  | first ring at t_b, `offset 0 0 20`      |
| round file        | the canister .ammo shape                             | set/stuff/shell/bullet76.rus.shrapnel   |
|                   |                                                      | .ammo etc. (tags below)                 |
| gun block         | the {parameters "canister"} shape                    | {parameters "shrapnel"} in each ADD     |
|                   |                                                      | gun's direct file                       |
| targeting         | set/target/ammo.set:421-430 canister rules           | two "shrapnel" rules (4.6)              |
| range             | none: the round keeps the gun's own HE range         | a "shrapnel" group in                   |
|                   | (no range is raised)                                 | range_scale.rules.inc, zone rule (S5)   |

Tags: item "bullet76 rus shrapnel" with "ammo small stackable shell_minimum", as the canister round. It must
NOT hold the words "canister", "fg" or "art": then the canister rules and range group do not take it, and the
barrage `_2` files (filling "... art" / "... fg") cannot load it [V fillings in census.out.txt].
Own files for the other fillings: "bullet76 rusreg shrapnel" (76mm_kt26, 76mm_m43), "bullet76_rus shrapnel"
(76mm_1909, np_76mm_f22), "bullet75_ita shrapnel" (75/27), "bullet75 jap shrapnel" (Type 90).
No flag name (the scripts set none; 127 of 128 stays). No collider name (reuses "stuff"; 29 of 32 stays).
Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns at
126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.

### 4.2 Geometry and the range scale
- Zone depth from the real lethal depth D past the burst, on the canister's small-arms line:
  game zone Z = 45 + D / 6, k = Z / D game m per real m (range_scale.rules.inc, group "canister") [V].
  Field guns D = 275 m (300 yd): Z = 90.8 m, k 0.330. Heavy guns D = 365 m (400 yd): Z = 105.8 m, k 0.290 [R].
- Burst point d_b = R - Z, R = the gun's own HE (fg) game range: the zone then ends at the gun's HE reach, so
  nothing reaches beyond a range the gun already has. ZiS-3 and 75/27: R 180 [V gun files, {parameters "fg"}].
- Cone half angle 8 deg (76 / 75 mm), 9 deg (122 mm) [K Soviet and French gunnery texts, low; no source found
  today]; kept in game metres as the canister keeps its cone: half width w(x) = 0.5 + tan(a) x, x = game m
  past the burst.
- Chances: real mean hits on a standing man (0.5 m2) at real X = x / k: m = N x 0.5 / (pi (X tan a)^2), centre
  1.5 m, edge 0.5 m; P = 1 - exp(-hits). Layers inner 0.8 w, outer 1.6 w; rings every 0.6 x the outer radius
  (canister 0.5); rings end where the real centre chance falls under 0.10 [I, model zone.js].
- Burst height: rings raised 1 m over the carrier line (`offset 0 0 20`), about 2-2.5 m over the ground for a
  towed gun [I]. The blastwave offset is in engine units of 1/20 m (eIA_GameEntity.cpp:362-365): the first
  build wrote `offset 0 0 1` (5 cm) and `0 0 0.5` (2.5 cm); fixed to 20 and 10 on 2026-11-29.
  Higher rays reach men in trenches more than real balls did; lower rays stop on parapets [T].
- Carrier speed 100 m/s as the canister: one MP tick (20-65 ms) moves a ring 2-6.5 m, the same on every PC
  [V study].

### 4.3 Worked numbers (zone.out.txt) [I]

| round                  | balls                   | R   | d_b, t_b         | rings | P centre >= .5 | last ring, life |
|------------------------|-------------------------|-----|------------------|-------|----------------|-----------------|
| 76 mm Sh-354, ZiS-3    | 260 x 11 g [R ww2data]  | 180 | 89.2 m, 0.892 s  | 19/38 | 89-111 m       | 139.8 m, 1.45 s |
| 75 mm 75/27 a pallette | 260 x 12 g [R difesa]   | 180 | 89.2 m, 0.892 s  | 19/38 | 89-111 m       | 139.8 m, 1.45 s |
| 122 mm Sh-460          | 478, 8.75 kg [R ww2data]| 230 | 124.2 m, 1.242 s | 18/36 | 124-149 m      | 178.2 m, 1.83 s |

rings = rings / blasts. The 122 mm R 230 is a direct-lay illustration only (S4). The 75/27 sheet also gives
360 x 9 g; the model uses 260 for both. Life = last ring time + 0.05 s.

76 mm rings (game m from the gun; inner radius m / p; outer radius m / p):

| ring | at m  | inner     | outer      | ring | at m  | inner     | outer      |
|------|-------|-----------|------------|------|-------|-----------|------------|
| 1    | 91.2  | 0.62 .95  | 1.25 .95   | 11   | 105.3 | 2.22 .35  | 4.43 .10   |
| 2    | 91.9  | 0.71 .95  | 1.42 .95   | 12   | 108.0 | 2.51 .25  | 5.03 .10   |
| 3    | 92.8  | 0.80 .95  | 1.61 .90   | 13   | 111.0 | 2.85 .20  | 5.71 .05   |
| 4    | 93.7  | 0.91 .95  | 1.83 .80   | 14   | 114.4 | 3.24 .15  | 6.48 .05   |
| 5    | 94.8  | 1.04 .95  | 2.07 .65   | 15   | 118.3 | 3.68 .10  | 7.35 .05   |
| 6    | 96.1  | 1.18 .90  | 2.35 .50   | 16   | 122.7 | 4.17 .10  | 8.34 .05   |
| 7    | 97.5  | 1.34 .80  | 2.67 .40   | 17   | 127.7 | 4.73 .05  | 9.47 .05   |
| 8    | 99.1  | 1.52 .65  | 3.03 .30   | 18   | 133.4 | 5.37 .05  | 10.75 .05  |
| 9    | 100.9 | 1.72 .55  | 3.44 .20   | 19   | 139.8 | 6.10 .05  | 12.20 .05  |
| 10   | 103.0 | 1.95 .45  | 3.90 .15   |      |       |           |            |

Ring times t = d / 100 s from the carrier's spawn; energy codes from the existing bands (p .95 = 0.000195).
The 122 mm table is in zone.out.txt.
Plainly: the lethal part is short in game terms (about 20-25 m past the burst) and the tail is thin, as the
cone model gives; a real beaten zone is deeper. The tail rings (p .05) cost blasts for little: cut to 14 rings
/ 28 blasts if the cost test (7.2) shows strain.

### 4.4 Cover, vehicles, guns
- Open ground, standing or moving: rolled by every ring whose sphere holds the man (one roll per layer, R20)
  [V study].
- Prone: only the blast's own shield factors; no separate prone chance (as canister) [I] (S3).
- Trench: the fortify.inc trench guard skips rings (min_energy 0.0002, Review R3) [V study]; a man is reached
  only by rays that clear the parapet; raised rings reach a little in, as real balls did [I, T].
- Behind a wall, sandbag, gun shield or hull: rays stop at the volume [V study 8.1]. The carrier itself stops
  at walls, sandbags, trees, guns and vehicles (collider "stuff") and fires no later rings [I, T].
- Under a roof: roof volumes block the rays [I, T]; real shrapnel did not go through roofs either.
- Open-topped vehicles: a crewman is rolled only if a ray reaches him past the hull volumes [I, T]. The planned
  open-top overpressure system (wave 3) is separate; shrapnel does not depend on it.
- Vehicles and guns: ring energy 0.0002 at most = nothing on armour (5E) [V study 8.3].
- The shell head may pierce sheet: give {parameters "shrapnel"} a pierce of 0.77 x the gun's own AP values.
  0.77 is the ratio of base GoH's shrapnel row to its BR-350A row on the same gun (76mm_kt26: a(27) against
  a(35), both in GoH's own scale) [V goh set/stuff/gun/76mm_kt26:21-25]. Ratio only, no value copied.
  healthDamage 500 on the man the head strikes.
- No blastwave on the round (the 85 g charge only opens the case) [I].
- Inherited from the rings (owner ruling): windows break, tank commanders duck, no owner, no credit, every side
  is hurt (own men inside the zone die).

### 4.5 One shot, step by step
1. The gun fires the shrapnel round: a bullet at the gun's HE speed and range (ZiS-3 680 m/s; Sh-354 "up to
   680" [R en.wikipedia "76 mm divisional gun M1942 (ZiS-3)"]).
2. The tail spawns shrapnel_carrier_76 at the muzzle, 100 m/s down the launch line, gravity 0.
3. Up to t_b: nothing; the carrier passes men and is deleted if it meets a wall or the ground.
4. At t_b: the puff shows; ring 1 fires; then ring k at its time, two blastwaves each, 1 m above the line.
5. Each man inside a layer: dispatcher -> canister_ring -> one roll -> canister_kill (500).
6. After the last ring: `{delete}`; an alert timer as the canister has (7.3).

### 4.6 AI and the player
- set/target/ammo.set, plain human block, after the canister rules: `{"shrapnel" {ready_for_shot}}` and
  `{"shrapnel" {charging}}`. Same reading as canister [V ammo.set:421-430; study Wave 3]: a gun never loads it
  by itself; once loaded by hand it keeps firing it at men in the open and in bushes, swaps to HE for men in
  cover, and to AP / HE for vehicles, guns and planes.
- No plain rule: the brain has no per-ammo distance test, so it would fire it at men nearer than d_b, where
  only the head can hit (S2).
- The player loads it with the ammo button and aims at men moving in the open beyond d_b. The round's name
  says the fuze, e.g. "Sh-354 shrapnel (bursts at 90 m)", in localization/desc/mod/ammo/<side>/shell.inc.
- Guns with 6 ammo types (ZiS-3: fg, br350b, apbc, apcr, heat, canister) get a seventh. Harmless while
  shrapnel is manual only, but which 4 types the brain weighs is [T].


## 5. Which rounds are missing

### 5.1 Base Gates of Hell, read today [V]
- Base GoH (gamelogic.pak, about 312 shell entries) has NO shrapnel round and no canister round: no file name
  and no text match for shrapnel in set/ shells or guns. Its shell kinds are he, ap, apcr, heat, aphe and so on.
  The only file named shrapnel is a mine, set/stuff/explosive/ap_shrapnel_mk1.mine.
- The one trace: `set/stuff/gun/76mm_kt26` (BT-7A, T-28) fires the shared "aphebc" round (BR-350A file) as
  "SH-353 ... Pen data for shrapnel shell" (lines 21-25); the real BR-350A line is commented out "not issued
  to T-28".
- Loads: BT-7A 19 aphebc + 30 he (-vehicle/ussr/tank_light/bt7a/bt7a.def:54-55); T-28 25 + 44; T-28 1938
  34 + 35. BT-7A is in the early, mid and late unit lists, the T-28 in early and mid
  (set/multiplayer/units/*/units_rus.set). GoH gives periods, no calendar years.
- So the GoH-by-year rule cannot date shrapnel for any gun but the KT-28 (S1).

### 5.2 Table per gun family
Units = .def files under entity/-vehicle naming the gun file (census.out.txt; units given the gun by an include
are not counted, e.g. kv1, kv1s). Src = source of the real-round column. GoH = base GoH gives the gun a
shrapnel round. Mod = the mod has one today (none does). Verdict: ADD (historical, missing), ALREADY THERE,
NOT HISTORICAL, UNSURE.

| #  | nat | gun file(s) in set/stuff/gun               | u  | real shrapnel round               | src | GoH | verdict |
|----|-----|--------------------------------------------|----|-----------------------------------|-----|-----|---------|
| 1  | SU  | 76mm_zis3, _vet                            | 8  | Sh-354 / -T / -G, 260 x 11 g      | R   | no  | ADD     |
| 2  | SU  | 76mm_f34, _vet, 76mm_zis5_vet              | 9  | USh-353D / USh-354G (F-34, ZiS-5) | R   | no  | ADD     |
| 3  | SU  | 76mm_f32 (kv1_41)                          | 1  | USh-353D (F-32)                   | R   | no  | ADD     |
| 4  | SU  | 76mm_l11 (kv1_40, t34_0)                   | 2  | USh-353D (L-11)                   | R   | no  | ADD     |
| 5  | SU  | 76mm_kt26 (bt7a; KT-28 = M1927/32)         | 1  | USh-353D (M1927/32)               | R   | yes | ADD     |
| 6  | SU  | 76mm_m43 (OB-25)                           | 1  | USh-344 (regimental M1943)        | R   | no  | ADD     |
| 7  | SU  | np_76mm_f22                                | 0  | USh-353D (F-22)                   | R   | no  | ADD *   |
| 8  | SU  | 45mm_20k, _at, _vet, 45mm_m42, _vet        | 18+| none (frag and canister only)     | K   | no  | NOT H.  |
| 9  | SU  | 57mm_zis2, _vet, 57mm_zis4                 | 4  | none (AT gun)                     | K   | no  | NOT H.  |
| 10 | SU  | 85mm_zis53 family, 85mm_d5s / d5t_vet      | 12 | none in tank loads                | K   | no  | NOT H.  |
| 11 | SU  | 85mm_52k, _vet (AA gun, ground use)        | 3  | not found                         | K   | no  | UNSURE  |
| 12 | SU  | 100mm_d10c, _vet                           | 4  | none                              | K   | no  | NOT H.  |
| 13 | SU  | 122mm_m30 (towed M-30)                     | 2  | Sh-460 listed, M-30 not shown     | R   | no  | UNSURE  |
| 14 | SU  | 122mm_m30s (SU-122)                        | 1  | as row 13                         | R   | no  | UNSURE  |
| 15 | SU  | 122mm_a19s, 122mm_d25 families             | 10 | none in tank / SPG loads          | K   | no  | NOT H.  |
| 16 | SU  | 152mm_ml20*, 152mm_d1*, 152mm_m10t         | 7  | not found                         | K   | no  | UNSURE  |
| 17 | SU  | 37mm_61-k                                  | -  | none (AA)                         | K   | no  | NOT H.  |
| 18 | FIN | 76mm_1909 (76mm_m1909_fin)                 | 1  | USh-352 (mountain gun M1909)      | R   | no  | ADD     |
| 19 | FIN | qf45 (BT-42, British 4.5-in howitzer)      | 1  | UK used it in WWII; FIN unknown   | R/K | no  | UNSURE  |
| 20 | US  | 75mm_m1897a4                               | 0  | Shrapnel Mk I, fuze M1907M        | R   | no  | ADD *   |
| 21 | US  | 75mm_m3 (Sherman, Lee)                     | 11 | no source puts Mk I in tank loads | K   | no  | UNSURE  |
| 22 | US  | 75mm_m2, _m2a (pack howitzer, M8, LVT(A)4) | 3  | not confirmed                     | K   | no  | UNSURE  |
| 23 | US  | 37 / 57 / 76 / 90 / 105 / 155 mm others    | many | none issued in WWII             | K   | no  | NOT H.  |
| 24 | UK  | 88mm_oqfmk2 (25-pdr)                       | 2  | none (HE, smoke, AP, star)        | K   | no  | NOT H.  |
| 25 | UK  | 76mm_qf3 / qf13 (3-in howitzer), 95mm_oqf  | 4  | none                              | K   | no  | NOT H.  |
| 26 | UK  | 152mm_bl6 (BL 6-in 26 cwt)                 | 1  | WWI shrapnel; WWII use not found  | K   | no  | UNSURE  |
| 27 | UK  | 2-, 6-, 17-pdr, 77 mm, 4.5-in, 7.2-in, 93  | many | none                            | K   | no  | NOT H.  |
| 28 | GER | every German gun                           | many | dropped between the wars        | K   | no  | NOT H.  |
| 29 | GER | skoda_75mm_gebirgskanone (Skoda M15)       | 1  | WWI shrapnel; WWII use not found  | K   | no  | UNSURE  |
| 30 | ITA | 75mm_m75_27 (cannone7527)                  | 1  | 260 x 12 g or 360 x 9 g           | R   | no  | ADD     |
| 31 | ITA | 75mm_m75_18 (75/18 howitzer)               | 1  | not found                         | K   | no  | UNSURE  |
| 32 | ITA | 75mm_m75_32 / _34, 47mm_m47_*, 90mm_m90_53 | 6  | none (AT / tank / AA)             | K   | no  | NOT H.  |
| 33 | ITA | m149_40                                    | 0  | not found                         | K   | no  | UNSURE  |
| 34 | HUN | 75mm_41m / 43m, 105mm_40_43m, 40 mm        | 7  | none                              | K   | no  | NOT H.  |
| 35 | ROM | 75mm_dt (Resita)                           | 2  | none                              | K   | no  | NOT H.  |
| 36 | FRA | 155mm_c17s (155 C Mle 1917)                | 1  | not found                         | K   | no  | UNSURE  |
| 37 | JAP | 75mm_type90 (t90_75m, ho-ni1)              | 2  | listed for the Model 90 75 mm gun | R   | no  | ADD     |
| 38 | JAP | 75mm_type41 (mountain / regimental gun)    | 1  | not in the chapter read           | K   | no  | UNSURE  |
| 39 | JAP | 75mm_type3 (Chi-Nu, Ho-Ni III)             | 2  | tank loads not found              | K   | no  | UNSURE  |
| 40 | JAP | 75mm_type99 / type5*, 47mm, 57mm, 105_type6| 13 | none (tank / AT)                  | K   | no  | NOT H.  |
| 41 | JAP | 105mm_type91 (t91_105m, ho-ni2)            | 2  | listed: Model 91 105 mm howitzer  | R   | no  | ADD **  |
| 42 | JAP | 150mm_type96 (type96_150mm)                | 1  | listed: Model 96 150 mm howitzer  | R   | no  | ADD **  |
| 43 | JAP | 150mm_type_89 (type_89)                    | 1  | listed: Model 89 150 mm gun       | R   | no  | ADD **  |
| 44 | JAP | 150mm_type38 (Ho-Ro)                       | 1  | not listed (the Model 4 how. is)  | R   | no  | UNSURE  |
| 45 | JAP | 120mm_type97 (Chi-Ha 120)                  | 1  | not found                         | K   | no  | UNSURE  |

u = units. NOT H. = NOT HISTORICAL. * no unit carries the gun. ** howitzer or heavy gun: second step (S4).
Row 5 GoH "yes": the aphebc slot labelled SH-353, impact use only (5.1). Row 1 units: zis3, zis3_41,
zis3_42, su76, tacam_r2, tacam_t60, zis3_guard, su76_guard. Row 2: the T-34 family, t34_2_guard, kv1_guard,
kv1s_guard. Years: Soviet rows by the gun's own service years (ZiS-3 1942-45, F-34 1940-45, L-11 1938-41,
F-32 1939-41, M1943 1943-45); issue dates of each round were not found [K for the years].

Sources of the [R] rows:
- ww2data.blogspot.com 2015/08 "76mm Artillery and Tank Gun Projectiles": USh-344 (M1943), USh-352 (M1909),
  USh-353D fired by the M1927, M1902/30, F-22, USV, ZiS-3, M1927/32 (KT-28), L-11, F-32, F-34, ZiS-5, SU-76;
  USh-354G. No burst distance given.
- en.wikipedia "76 mm divisional gun M1942 (ZiS-3)": Sh-354 6.5 kg, -T 6.66, -G 6.58, Sh-361 6.61, 85 g.
- en.wikipedia "Shrapnel shell": lethal depth, burst speed added, British 18-pdr and 4.5-in early WWII.
- ww2data 122 mm page (via a search summary): VSh-462, Sh-460, 478 balls, 8.75 kg, M1910/30 and M1909/37.
- difesa.it 75/27 Mod 1911 sheet (via a search summary): 360 x 9 g or 260 x 12 g.
- lonesentry.com, TM-E 30-480 (Sept 1944), field artillery chapter: shrapnel for the Model 94, 38 improved,
  90 and 95 75 mm guns, the Model 91 105 mm and Model 4 and 96 150 mm howitzers, the Model 89 150 mm gun;
  not for the Model 38 or the Model 92 105 mm gun.
- TR 1355-75A and a firing-table record (via search summaries): Shrapnel Mk I authorized for the 75 mm gun,
  21-sec fuze M1907M. bulletpicker.com refused a direct fetch (HTTP 403); not worked around.

Counts: 45 families covering every gun file of 37 mm and up in the mod. ADD 14 (rows 1-7, 18, 20, 30, 37,
41-43; 2 of them have no unit, 3 are second step), ALREADY THERE 0, NOT HISTORICAL 15, UNSURE 16.
By nation: Germany had dropped shrapnel (row 28); the US and Britain kept it only for old guns (rows 20, 26);
Hungary and Romania field no gun in the mod that fired it; the Soviet Union, Japan, Italy and Finland did.

### 5.3 Second list: guns that really had canister and lack it
Canister today: 37mm_m3 / m5 / m6, 45mm_20k / m42, 76mm_zis3 / f32 / l11 / f34 [V study section 10, Built].

| gun file      | unit           | real canister                               | src                 | note            |
|---------------|----------------|---------------------------------------------|---------------------|-----------------|
| 76mm_kt26     | bt7a           | Shch-350 fired by the M1927/32 tank gun     | V web, study 10.2   | Q-20; rusreg    |
| np_76mm_f22   | none           | Shch-350 listed for the F-22                | V web, study 10.2   | no unit         |
| 76mm_m43      | m43 (OB-25)    | not shown                                   | study 10.2          | stays none      |
| 76mm_1909     | 76mm_m1909_fin | not found for the mountain gun              | K                   | UNSURE          |
| _vet files    | guard units    | as their parents                            | V census            | see below       |

The _vet files (76mm_zis3_vet, 76mm_f34_vet, 76mm_zis5_vet, 45 mm vets) take {from} the parent but list their
own parameter blocks without "canister" (census.out.txt) [V]. Whether the parent's canister block is inherited
is [I, T]; if not, the guard units lack canister and need the block added.


## 6. Per-unit loads (proposal only, all [I])

Rule as the canister pass: shrapnel comes out of the HE count, so each unit keeps its total. Less shrapnel in
later years (Soviet stocks were pre-war; HE replaced it) [K]. Direct-fire units of the ADD rows only; counts
from the canister loads list (E:\arsenal-tmp\wave1\canister\loads.out.txt) or the def.

| unit (def)                           | year    | HE now (after canister) | shrapnel | HE after     |
|--------------------------------------|---------|-------------------------|----------|--------------|
| zis3_41                              | 1941    | 3                       | 2        | 1            |
| zis3, zis3_42, zis3_guard            | 1942-43 | 3 / 6 / 3               | 1        | 2 / 5 / 2    |
| su76, su76_guard                     | 1942-43 | 22                      | 3        | 19           |
| t34_0, t34_41                        | 1940-41 | 55                      | 4        | 51           |
| t34_42, t34_42m                      | 1942    | 71                      | 2        | 69           |
| t34_2, t34_2_guard, ot34_2           | 1943    | 61 (guard: read def)    | 1        | 60           |
| kv1_40, kv1_41                       | 1940-41 | 78                      | 4        | 74           |
| kv1, kv1_42, kv1s (+ guards)         | 1941-42 | 77                      | 2        | 75           |
| bt7a                                 | one     | 75 rusreg fg            | 10       | 65           |
| m43                                  | 1943    | 6 rusreg fg             | 2        | 4            |
| 76mm_m1909_fin                       | one     | load not in the def     | 2        | -            |
| cannone7527                          | one     | in the gun's include    | 2        | -            |
| t90_75m                              | one     | not read                | 2        | -            |
| ho-ni1                               | one     | 25                      | 3        | 22           |
| tacam_r2, tacam_t60, t34_2_ger       | -       | -                       | 0        | captured     |

Captured units get none, as with canister. Resupply: one row per new item under the matching HE row in
properties/resupply_generic.inc (Soviet 76 rus, rusreg, Finnish 76_rus, Italian 75, Japanese 75), as the
canister pass did.


## 7. Risks, tests, alerts, engine ideas

### 7.1 Risks
- Fixed burst distance: men nearer than d_b are hit only by the head; men beyond the zone not at all.
- The carrier flies the launch line: on a slope or a downhill shot it can meet the ground before t_b and fire
  nothing [I, T]; uphill it passes over the target.
- Cost: 34-38 small blasts per shot; a volley of 10 guns = 380 blasts in about 1.5 s, as canister [T].
- Friendly fire: own men inside the zone die (no owner) [V study R15].
- Raised rings reach trench men more than real balls [I, T]; a man in front shields the man behind (R14).
- The vehicle brain's 4-type cap with 6-7 ammo kinds on one gun [T].
- The puff is render only; it may look different per PC, nothing synced depends on it [I].

### 7.2 Test list for a game run (a copy of the blast test range mission, not the mod)
1. ZiS-3 with men at 85-145 m: 10 shrapnel shots; deaths by distance against 4.3 (P centre >= .5 from 89 to
   111 m), within 0.15.
2. Men at 30-80 m: only the head's hits expected.
3. The puff appears at 89 m, 0.9 s after the shot.
4. A wall row at 60 m: the carrier stops there, no rings beyond; men behind the wall live.
5. Men in a trench at 95 m: fewer deaths than in the open (record the rate for S3).
6. Downhill and uphill shots: where the carrier ends (a debug fx on the carrier, test copy only).
7. A volley of 10 guns: frame time and game.log.
8. MP: two PCs, 20 shots, no desync.
9. AI: a gun loaded by hand with shrapnel keeps it on men in the open, swaps to HE in cover, AP on a tank.
10. game.log after each run: "collider profile ... not found", script errors, every ROBZ-ALERT line.
11. The _vet guns: does a guard ZiS-3 show the canister and shrapnel buttons (5.3)?

### 7.3 Alerts the scripts would need (names only; robz-script-alerts.md not edited)
- ALERT-TODO robz_shrapnel_carrier_not_deleted: a shrapnel carrier is still alive 0.5 s past its last ring
  time; dummy.inc shrapnel_carrier_NN, one timer per shot as the canister alert.
- ALERT-TODO robz_shrapnel_carrier_stopped_before_burst: the carrier met a wall or the ground before t_b, so
  the shot fired no ring; one `{con}` in on contact / on ground_hit before `{delete}`, guarded by a tag
  "shr_burst" that the first ring sets (a tag, not a flag).
- ALERT-TODO robz_shrapnel_ring_with_source: a sourced low blast from a shrapnel carrier reached the
  dispatcher; covered if the existing robz_canister_ring_with_source test in human.inc:712-723 is widened from
  stuff "canister" to "canister" or "shrapnel".
- ALERT-TODO robz_shrapnel_round_without_block: a shrapnel round is in the filling of a gun with no
  {parameters "shrapnel"} block (no carrier, head only); a static check of fillings against blocks, no script.

### 7.4 Engine ideas (not planned)
- A bullet time fuze: burst in the air at the aim range minus a set distance; the carrier then starts at the
  true burst point and the fuze follows the target.
- A per-ammo minimum and maximum range in the vehicle brain, so the AI fires shrapnel only between d_b and
  the zone end.


## 8. Open questions for the owner

S1. Base Gates of Hell has no shrapnel round for any gun (only the KT-28 fires its shrapnel as an AP stand-in),
    so the GoH-by-year rule cannot date them: follow real history by year, as for canister? Recommend yes.
S2. One fixed fuze per round, set so the zone ends at the gun's HE range (76 / 75 mm bursts at about 90 m),
    with no second "on canister" round for now? Recommend yes.
S3. Prone men: keep only the blast's shield factor, as canister does? Recommend yes, keep.
S4. Leave the howitzers (Japanese Type 91, Type 96, Type 89; Soviet M-30 if confirmed) for a second step with
    the arc carrier (O5)? Recommend yes, second step.
S5. Add a "shrapnel" group to range_scale.rules.inc (and the tools seed) that holds the zone rule 45 + D / 6
    for the check tool, with no range of its own? Recommend yes.
S6. BT-7A (Q-23): 10 shrapnel of its 75 rounds, plus the KT-28 canister of Q-20 from the same rusreg files?
    Recommend yes.
S7. Skip the rounds for guns no unit carries (np_76mm_f22, 75mm_m1897a4) until a unit uses them? Recommend
    skip.
S8. Use 0.77 x the gun's own AP pierce for the shrapnel head, from base GoH's own ratio? Recommend yes.

## 9. Historical fuze settings (owner S2: "note historical settings")

The build gives each round one fixed fuze time (section 10). What the real crews had, per shell, as far as a source
says it. "not documented" = no source read today gives it; nothing is filled in from memory.

Per shell:
- Sh-354, -T, -G, 76 mm (ZiS-3, F-22, USV, F-32, F-34, L-11, ZiS-5, SU-76): fuzes 22-sec, 22P, 22PG, T-6, D [R 1].
  Running time: the 22-sec fuze up to 22 s by its name; the setting table is not documented. T-6: set for time,
  impact, or "on canister" (bursts at the muzzle) [R 2]. How the crew set it: not documented. Typical burst height
  and distance short of the target in Soviet practice: not documented.
- Sh-354 in the USh-352 round (mountain gun M1909): the round only [R 1]; fuze, setting and burst not documented.
- Regimental 76 mm (M1927/32 = KT-28, M1943): rounds USh-353D and USh-344 [R 1]; fuze, setting and burst not
  documented.
- 75/27 granata a pallette (Italy): fuze, setting and burst not documented.
- Japanese 75 mm shrapnel (Model 90 gun): listed as issued [R 4]; fuze, setting and burst not documented.

General practice (any army, the only figures found) [R 3]:
- Burst height: about 30 ft (9 m) over the target in a 1917 account.
- Lethal depth past the burst: about 300 yd (275 m) for field guns, 400 yd and more (365 m) for heavy guns; the
  build's zone depth comes from these (section 4.2).
- The burst adds about 150 ft/s (46 m/s) to the balls' speed.
- British 18-pdr fuzes of 1914 could not be set under 1,000 yd; shrapnel worked best at 1,800-2,400 yd.
- British crews set the running time with a fuze indicator at each gun, from the range ordered.

What the build does with it: one fixed time per round (burst 89 m game, zone to 180 m), the T-6 "on canister"
setting is not built (O3, the canister rounds cover that use), and no second setting (O2). Real settings would
follow the range; the build's fixed time is the S2 simplification.

Sources:
1. ww2data.blogspot.com, 2015/08, "76mm Artillery and Tank Gun Projectiles": Sh-354 6.5 kg, about 260 balls of
   12.7 mm, 11 g, 85 g charge; fuzes 22-sec, 22P, 22PG, T-6, D; rounds USh-344, USh-352, USh-353D, USh-354G
   (complete round 9.05 kg). No running times or settings.
2. metis.fenixinsight.com, "T-6 PTT TSQ fuze" (via a web search summary): powder-train time and super-quick fuze,
   set to act at the muzzle (canister effect), on time, or on impact; for spin-stabilised shells 76-152 mm incl.
   shrapnel. No running time given.
3. en.wikipedia.org "Shrapnel shell": burst height, lethal depths, the added speed, the 18-pdr limits, fuze
   indicators.
4. lonesentry.com, TM-E 30-480 (Sept 1944): shrapnel listed for the Model 90 75 mm gun (section 5.2).
Not read: the Soviet manual "Boepripasy artillerii" (1947, bulletpicker.com PDF, found by search; bulletpicker
refused a direct fetch earlier, HTTP 403, not worked around), which may give the 22-sec and T-6 tables.


## 10. As built (2026-11-29, stage 1; not run in the game)

- Rounds (set/stuff/shell): bullet76.rus.shrapnel, bullet76.rusreg.shrapnel, bullet76_rus.shrapnel,
  bullet75_ita.shrapnel, bullet75.jap.shrapnel (.ammo). Mass = the filling's HE round; no "canister", "fg", "art".
- Change from design O1: the carrier is not level (gravity 0). Each carrier flies the shell's own arc (O5 for all):
  100 m/s, script gravity G = 9.81 x HE gravity x (100 / HE speed)^2. Seven carriers, one per launch speed:
  shrapnel_carrier_76 (680 m/s, G 2.1215: ZiS-3, F-32, F-34, ZiS-5, vets), _76l11 (615, 2.5937), _76reg (KT-28 370,
  7.1658), _76reg43 (M1943 262, 14.2911), _76mtn (M1909 385 at gravity 1, 0.6618), _75ita (502, 3.8928), _75jap
  (680, 2.1215). Ring raise: 1 m, 0.5 m for _76reg, none for _76reg43 (the high arc is already over the line) [I].
- Rings: 19 x 2 blastwaves, burst 89.17 m game (0.892 s), last ring 139.8 m (1.398 s), delete at 1.45 s; zone to
  180 m = the HE range of every stage-1 gun. Scripts in set/interaction_entity/dummy.inc after canister_carrier_76.
- Gun blocks {parameters "shrapnel"} at the end of 76mm_zis3, _zis3_vet, _f32, _f34, _f34_vet, _zis5_vet, _l11,
  _kt26, _m43, _1909, 75mm_m75_27, _type90: range = HE range (180; vets 190), HE speed and gravity, pierce 3 mm
  {0 3} {16 2} {32 1} (owner S8, the 76 mm canister ball; the 75 mm rounds take the same, no 75 mm canister).
- Loads per section 6 (25 unit defs); t34_2.def and t34_2_guard.def held (other jobs' edits open).
- Resupply rows (Soviet rus and rusreg, Italian, Japanese art trucks and boxes); no Finnish rows (none exist for
  bullet76_rus). Texts in localization/desc/mod/ammo rus, ita, jap. Targeting: two "shrapnel" rules in ammo.set.
- Range rules: group "shrapnel" {aim zone} in properties/robz/range_scale.rules.inc and the tools seed.
- Alerts: robz_shrapnel_carrier_not_deleted, robz_shrapnel_carrier_stopped_before_burst (dummy.inc, per
  carrier), robz_shrapnel_ring_with_source (human.inc blast_hit), static robz_shrapnel_round_without_block
  (E:\arsenal-tmp\wave7\shrapnel\check.js: 75mm_m75_18, _m75_32, _m75_34, 75mm_type3, np_76mm_f22 load a round
  with no block, head only).
- Stage 2 (howitzers): not built. The barrage files fly fitted 45-degree arcs over 360-670 m game; one fixed fuze
  time bursts on the arc only for aims in roughly the last tenth of the range (150mm_type96: a burst set for 400 m
  lands the carrier before the fuze time at any aim under about 355 m). 105mm_type91's barrage filling holds "fg",
  so a loadable round would need the word fg. The direct-fire 105mm_type91_2 could take the stage-1 build: owner
  question in the hand-back.

### 10.1 Follow-up 2026-11-29 (owner answers A-F; not run in the game)

- Shrapnel gravity: every shrapnel block had {gravity 10}, a build error. It is now the gun's HE gravity (1.5, or 4
  for the light howitzer preset), and each carrier's script gravity follows (G = 9.81 x g x (100 / v)^2). KT-28:
  GoH speeds he 390, heat 290, shrapnel 370 (real m/s), gravity scaled so the 45 degree range stays at 3489 m.
- 105mm_type91_2 (owner D "yes"): stage-1 round bullet105.jap.shrapnel.ammo, carrier and tail _105jap (546 m/s,
  gravity 4, G 1.3163, raised 0.5 m), the stage-1 ring set (burst 89.17 m, zone to 180 m, inside the HE range 190).
  Loads: ho-ni2 30 HE -> 27 + 3 shrapnel, t91_105m 8 -> 6 + 2. Ball count not found: 260 assumed [I].
- Regimental canister (owner A): bullet76.rusreg.canister.ammo and {parameters "canister"} in 76mm_kt26 (390 m/s)
  and 76mm_m43 (262 m/s), range 95, pierce 3 / 2 / 1 mm, tail canister_tail_76. Speed = each gun's HE speed [I].

### 10.2 Stage 2: pseudo time fuze by tracing back the flight vector (owner E, F): finding, not built

Can data do it? Every step exists in the engine at the code level; two steps have no safe data form yet.

1. The carrier flies the shell's own arc (as stage 1).
2. On ground_hit the carrier's velocity is still the one before the impact. eBodyImpact::Finish runs at
   eBodySimulator.cpp:125, before the contacts at :126-141; the grenade simulator damps velocity only in
   AddContact (:219-241) [V code]. The ground_hit command carries no position (value and volume only).
3. {spawn "<pointer>" dir_velocity} turns the spawned entity's X axis along that velocity
   (eIA_Generic.cpp:302-307); actions nested in the spawn run on the spawned entity (:313-318) [V code].
4. From the pointer, a nested {spawn ... local_offset -d 0 0} lands at m_localOffset x the pointer transform
   (eIA_Generic.cpp:264) = L - d u, the traced-back burst point B. A {blastwave ... bone "basis" offset -d 0 0}
   is placed in the bone frame the same way (eIA_GameEntity.cpp:323-331); both offsets are in engine units,
   d m = 20 d (eLightView.cpp:399-404, eIA_GameEntity.cpp:362-365) [V code; that the transform holds the
   rotation at once is I; the behaviour is T].
5. The pierce entity: {stuff_detonate} (eIA_Actor.cpp:1150-1158) calls eStuffExtender::Detonate
   (eEntityStuff.cpp:106-120). Each {damage} effect of the entity's stuff fires at the entity position, along the
   entity velocity when it is simulated; an entity at rest fires along the command direction or straight up.
   The only effect that makes a bullet is "cumulative" (eDamageCumulative.cpp:32-57): one bullet of the stuff
   tagged "cumulative_charge", with the params of the stuff tagged "cumulative_launcher" (aimRange = distance,
   projectileDamage = damage), launched at 50 x the direction.

What is missing or unsafe:

- a. No action makes an entity at B that already moves along u. A spawn gives a position, or a bone and its
  orientation, but no speed. A nested dir_velocity reads the pointer's velocity, which is zero
  (eIA_Generic.cpp:303). Workaround: spawn the pierce entity at L along u, set gravity 0 and
  {impulse forward -V com}. After d / V, apply {impulse forward 2V com} and then {stuff_detonate}. Two impulses
  and a flight back up the line: [I, T].
- b. One cumulative effect is one bullet along the axis B -> L. It strikes only what lies on that line, which is
  what the shell itself strikes at L. An 8 degree ball cone needs N entities in a cone (an entitygenerator at B,
  alpha 0 to 8 deg), each with its own detonate: N extra entities per shot.
- c. The jet bullet's owner is the stuff's inflictor (eDamageCumulative.cpp:41). A script-spawned entity has none
  (only the entitygenerator sets it, eParticleGeneratorEntity.cpp:96-103). The result is a bullet with no owner,
  which no AS2 data uses [I, crash risk].
- d. Neither "cumulative_launcher" nor "cumulative_charge" exists in the mod or in the AS2 data. GetStuff returns
  null and eDamageCumulative.cpp:37-39 dereferences it: a crash unless both stuffs are defined. Defining them adds
  two stuff types that AS64 data has never used. Spawn returns no value (the C4716 note at :29-31); Detonate drops
  it (eEntityStuff.cpp:118), so that part is harmless.

Nearest workable form: steps 1-4 only. The human rings sit on the ground footprint around L, an ellipse of about
d tan 8 deg / sin(fall) along by d tan 8 deg across, and there is no armour pierce (stage 1 has none past the head
either). This is a weaker form than the brief asks for, so it is not built. It waits for an in-game probe of steps 3,
4 and 5 (one test carrier, one pointer, one pierce entity with the two stuffs) and an owner answer.

Stage 1 pierce entity (owner F): it is the same mechanism and simpler. At the 89 m burst the carrier is still
flying, so {stuff_detonate} on a carrier that carries the pierce stuff fires the jet along its own velocity with no
trace back. The carrier comes from the tail entitygenerator, so its inflictor is set (c does not apply) [V code].
Steps b and d still apply: one jet only, and two new stuff types with a crash if they fail to load. Not safe
before a probe, so it is not built.

Historical burst settings for the trace-back distance [I: the common gunnery rule from memory, not fetched]: field
shrapnel burst about 50 m (real) short of the target, at a height of about 3 thousandths of the range. Howitzer
shrapnel bursts with a shorter interval because the fall is steeper. Trace-back d (real) = interval / cos(fall
angle); in game metres, times k = 0.33 (zone 90.83 game m / 275 real m). Per-round values wait for the build.

## 11. Plan 2: a burst that follows the landing point, flat and lobbed fire (2026-11-30, plan only)

Owner 2026-11-30, after firing the ZiS-3 on the range: "The shrapnel is not setup properly for both artillery and
indirect. Plan this." Nothing of this section is built.

### 11.1 What is wrong with stage 1 (section 10)

- The burst sits at a fixed 89 m from the gun, whatever the aim. Aim nearer than about 95 m: the carrier meets the
  ground first and fires nothing (alert robz_shrapnel_carrier_stopped_before_burst, seen in the owner's log). Aim
  farther: the balls still fall on 91 to 140 m.
- Lobbed fire: RobZ ranges run up to a 45 degree shot. The carrier leaves along the barrel, and a flying body in
  this engine has air drag (time constant 2 s) while a shell has none. The carrier falls far short of the shell
  and its rings land where nobody aimed, or in the sky.
- So stage 1 is right only for a flat shot at about 95 to 140 m.

### 11.2 Engine facts read for this plan (Claude, in the code) [V code]

| fact                                                                         | cite                               |
|------------------------------------------------------------------------------|------------------------------------|
| air drag of a flying body is a fixed 2 s constant, no data key               | eRigidBody.cpp:25-26, CRigidBody   |
|                                                                              | .cpp:920-941 (ApplyDamping)        |
| a shell's burst fires its damage effects along the flight, but the effect    | eBullet.cpp:436-457; game/damage   |
| kinds are blastwave, cumulative, fire, flash: none makes an entity           | (4 effect files)                   |
| the terrain burst script gets the hit point and the bullet; a spawn there    | eIA_Generic.cpp:284-307            |
| can face the surface normal or the gun's speed, never the shell's flight     |                                    |
| a spawn on a bone takes the bone's POSITION too, so "at the hit, facing as   | eEntitySpawn.cpp:153-171           |
| the barrel" is not possible                                                  |                                    |
| the shell's tracer is moved onto the true arc and turned along the true      | eBullet.cpp:521-531                |
| velocity every step; tail views ride it                                      |                                    |
| a tail entity generator emits again and again while its count is under the   | eParticleGeneratorEntity.cpp:60-65 |
| total, spaced by its rate, each time from the emit matrix of that moment     | , 128-131                          |
| spawn ... dir_velocity turns the new entity's X axis along the velocity of   | eIA_Generic.cpp:302-307            |
| the entity that runs the script                                              |                                    |
| blastwave ... bone "basis" offset x y z is placed in that bone's frame       | eIA_GameEntity.cpp:323-331         |

So: the shell itself can tell a script where it landed but not from which direction, and a helper that flies
with the shell from the muzzle drifts off on any long or high arc. What does know the flight line at every step
is the shell's tail.

### 11.3 The design: probe stream and trace back (one way for every gun and every arc)

1. The shell flies its real arc, as today. It harms only what it strikes itself.
2. The tail of the shrapnel shell emits one small invisible probe entity per game step, where the shell is, along
   the shell's flight, at the shell's speed. A probe lives about one and a half steps, then deletes itself. At any
   moment one or two probes fly beside the shell. Drag does not matter over 0.1 s.
3. When the shell lands, the probe of that step meets the ground (or the wall, vehicle, gun) with it. Its script
   (on ground_hit, on contact) spawns a pointer at that point, turned along the probe's velocity: the fall line.
4. The pointer fires the ball cone at once, as spheres of constant energy (the canister ring codes) strung along
   its own axis: from the burst point B, d metres back up the fall line, forward through the landing point L and
   on to the end of the ball zone. Sphere radius = distance from B x tan(cone half-angle).
5. The spheres ARE the cone. Where they cut the ground is where men die, so the fall angle sorts itself out:
   - flat shot (2 to 5 degrees): B is 16 m short and under a metre up. A strip that starts a few metres short
     of L and runs far past it, widening. Spheres past L sit just under the ground and still reach the surface.
   - lobbed shot (30 to 45 degrees): B is high above and behind. A small ellipse around L; spheres past L are
     deep underground and reach nobody. This is what a steep shrapnel burst did.
6. The kill roll is the canister one (human.inc canister_ring / canister_kill): no new handler.
7. The look: a puff at B (an fx spawned from the pointer with a local offset); the ball cloud of the canister
   carriers can be thrown from B along the line later.

What goes away: the eight fixed-fuze carriers of stage 1 and their ring lines. What comes: per round family one
probe, one pointer, one sphere list (generated by a build script from the cone, as canister_v2.js does).

### 11.4 Numbers per round (to set at the build) [I]

- d, burst short of the landing point: 50 m real x 0.33 = 16.5 game m for field guns; shorter for howitzers.
- cone half-angle 8 degrees; ball zone from B: 275 real m = 90.8 game m (as stage 1).
- chance along the axis: from the ball count and the cone area at that distance (as the canister pattern),
  falling with the square of the distance from B.
- footprint check: flat shot at 2 degrees, B 0.6 m up, strip up to 25 m wide at its far end; 45 degree shot,
  B 11.7 m up, ellipse about 5 m by 7 m around L. A steep burst is small on purpose (the cone is narrow); if
  the owner wants more from lobbed shrapnel, d grows for high fall angles by a second, longer sphere list.
- {range} of the round: the gun's real shrapnel range in the range scale, no longer 180 fixed.

### 11.5 Not known until fired on the range [T]

- P1 the tail generator keeps emitting in flight at one probe per step (a counter print per probe landing).
- P2 exactly one probe lands per shot, or two (then two bursts: tune the probe life, or halve the chances).
- P3 the pointer faces along the fall line (a visible marker spawned at B by local offset).
- P4 a blast at a bone offset sits where the marker is.
- P5 a blast whose centre is under the ground still reaches men on the surface.
- P6 single-player step length against the 50 ms multiplayer step (probe life).
- P7 the probe speed unit (generator speed taken as m/s, as the canister carriers).
- P8 a shell that strikes a tank, a wall or a tree: burst traced back from there; nothing if the probe is gone.
The fuze test rounds of 2026-11-29 (trace, steep) cover P3 and P4 in part; they were never fired.

### 11.6 Steps

1. Probe test on the range, sub-mod only: one test round on the ZiS-3 (probe, pointer, marker at B, prints for
   P1 to P7). The owner fires flat at 40, 100 and 170 m and one lobbed shot. Claude reads the log.
2. Sphere list from the cone (build script), kill prints by lane row. The owner fires on the 76 mm lane.
3. On the owner's go: the eight shrapnel rounds of the main mod change over, stage 1 carriers are removed, the
   round ranges are set, alerts named in robz-script-alerts.md. New pack.

### 11.7 Not in this plan

- Balls against light armour (owner 23.3, the pierce entity): needs two stuff types the game data never used,
  crash risk; after step 2.
- A real time fuze set by the range to the target: engine work, entry 16 of robz-as64-engine-ideas.md.
- Shrapnel for the howitzers that have none today (only the Japanese 105 mm direct mount carries it).

### 11.8 Build record: steps 1 and 2 on the test range (2026-11-30, not run [T])

Owner 2026-11-30: "build the shrapnel plan". Built by build/shrapnel_v2.js of the blast test range sub-mod (run
after canister_v2.js; safe to run twice). The main mod is not touched. Copied to the game 16:17; the running
editor has not loaded it (restart asked as 73.1).

What differs from 11.3, and why (engine code read at the build):

- Probe spacing: the tail has {speed 0.4} in its emission area. The engine reads that key x 0.05 and emits one
  entity per 1 / rate ms (eParticleGenerator.cpp:251-256, eParticleGeneratorEntity.cpp:128-131): one probe per
  50 ms, in single player too (there the game step follows the frame time).
- Probe speed: at most 170 m/s, with gravity scaled by (probe speed / shell speed)^2 so the arc stays the same.
  Ground contact of a body is found after the move (eBodySimulator.cpp:95-150), so a probe at the shell's 680
  m/s would be found up to 34 m past the landing point; at 170 m/s it is 8.5 m.
- Probe life covers the arming stretch plus two steps of shell flight (air drag counted): 0.61 s for the ZiS-3
  round, 0.24 s for the lob round. Two or three probes reach the landing point; never none.
- Arming: a probe younger than 0.1 s fires nothing. A probe that touches the own gun at the muzzle, or ground
  right ahead of it, cannot burst on the crew. Shots landing nearer than about 17 m get no burst.
- The cone is not fired from bone offsets of the pointer (a bone matrix can be stale right after a spawn) but
  from node entities placed along the pointer's X axis (spawn ... no_position local_offset), one blast each.
- An own roll handler "shrapnel_ring" in human.inc (11.3 item 6 said none): a man rolls once per burst, so
  overlapping spheres and a second landed probe do not roll again. Own energy band 0.00005 to 0.0001, under the
  canister band, so the two never mix. The kill is still "canister_kill".

Numbers:

| item                         | value                                                                        |
|------------------------------|------------------------------------------------------------------------------|
| ZiS-3 round                  | shell 680 m/s, gravity 1.5; probe 170 m/s, gravity 0.9197 m/s2, life 0.61 s  |
| lob test round               | shell 100 m/s, gravity 10; probe 100 m/s, gravity 98.1 m/s2, life 0.24 s     |
| burst point B                | 16.5 m back up the fall line (50 real m x 0.33)                              |
| cone                         | half-angle 8 degrees; 29 spheres from 2.0 m to 79.5 m from B, each 1.14 x    |
|                              | farther than the one before; radius 0.28 m to 11.17 m                        |
| chance per sphere            | 1 - exp(-260 x 0.5 / cross-section area), in real m, steps of 0.05, at most  |
|                              | 0.90: 0.90 out to 9.7 m from B, 0.50 at the landing point, 0.25 at 11 m past |
|                              | it, 0.10 at 25 to 30 m past, 0.05 from 37 m to 63 m past                     |
| energy code                  | 0.00005 x (1 + p): 0.0000525 to 0.000095                                     |

Files (all in the sub-mod): entity/fx/weapon/shrapnel2_tail_76.def, shrapnel2_tail_lob.def;
entity/service/robz_test/shrapnel2_probe_76.def, shrapnel2_probe_lob.def, shrapnel2_pointer.def,
shrapnel2_node.def; set/interaction_entity/robz_shrapnel2.inc (new), entity.set and human.inc (patched);
set/stuff/gun/76mm_zis3 (shrapnel block: new tail; new block "robz_shr_lob");
set/stuff/shell/bullet76.rus.robz_shr_lob.ammo; the mission 0.mi (20 lob rounds for the lane ZiS-3).

Test: open items T-66. Limits: L-20, L-21. Alerts and prints: robz-script-alerts.md, last paragraphs.

### 11.9 Build record: 76 mm and 122 mm, direct and indirect (2026-11-30, not run [T])

Owner, 2026-11-30: "Deploy the sharpnel test with the 122 and 76 indirect and direct". On the rounds: "use
whatever the historical large shrapnel rounds were that we added and or discussed prior". So the 122 mm round
is the Sh-460 of 4.3 (named as the historical round, test range only) and the Japanese 105 mm shrapnel round
added at stage 1 is a fifth case. Built by build/shrapnel_v3.js of the blast test range, run after
shrapnel_v2.js. Full order: post.js, canister_test.js, fuze_test.js, canister_v2.js, lane76.js, shrapnel_v2.js,
shrapnel_v3.js. The order from canister_v2.js on was run twice; the second run left all 275 files of the
sub-mod byte for byte the same.

Fix first. The owner fired 11.8: two probe_spawn lines, two probe_not_deleted alerts at 0.91 s, no landing.
Cause, read in the engine code [V code]:
- The tail {lifetime} is a timer that calls the probe script effect named "delete"
  (eParticleGeneratorEntity.cpp:108-112, eInteractionEntity.cpp:81-93, 145-147). The probe script had no
  {on "delete"}, so the timer did nothing and only the 0.91 s alert deleted the probes.
- {on ground_hit} is raised only over 2.5 m/s into the ground (eBodySimulator.cpp:470-476). A flat probe
  grazes in under that, and the grenade simulator cuts its speed to 15 per cent at the first touch
  (:219-231), so it never came. {on grounded on} is raised at the first touch at any speed (:477-480).
- Two probes only: the shell flew 50 to 100 ms before it hit something [I].
Fix, for every probe, the 76 mm flat one included (shared text now in build/shrapnel_lib.js): {on "delete"}
with a test print robz_shrapnel2_probe_expired; the burst moved to {on grounded on}; a tag robz_shr2_done
and the alert robz_shrapnel2_probe_second_burst stop a second burst from one probe.

Cases (rows: 5 men across, 3 m apart, facing the gun; distance east of the gun origin):

| case | gun, tag              | mode to fire          | item                        | rows (m)          |
|------|-----------------------|-----------------------|-----------------------------|-------------------|
| 76d  | ZiS-3, rb_g_l76b      | gun mode (first)      | bullet76 rus shrapnel       | T-34 lane, 20-185 |
| 76i  | ZiS-3, rb_g_s3_76i    | arty mode (switch)    | bullet76 rus robz_sh354 art | 120-345 every 25  |
| 122i | M-30, rb_g_s3_122i    | howitzer mode (first) | bullet122 rus robz_sh460    | 150-375 every 25  |
| 122d | M-30, rb_g_s3_122d    | direct mode (switch)  | bullet122 rus robz_sh460    | 20-185 every 15   |
| 105d | Type 91, rb_g_s3_105d | direct mode (switch)  | bullet105 jap shrapnel      | 20-185 every 15   |

Where (game m): 76i gun x -165 y -155, men y -161 to -149; 122i gun x -200 y 70, men y 64 to 76; 122d gun
x -200 y 20, men y 14 to 26; 105d gun x -150 y -70, men y -76 to -64. Each lane sits in a strip with no other
units within 4 m; a far sphere (radius up to 14.5 m) can still reach a man of a next lane [I]. Row tags
rb_s3_<case>_r01 and up; a ball kill prints robz_ring_kill_row with lane, row and distance. Rounds added by
the start trigger: 30 (76i), 20 each (122i, 122d, 105d); whether the boxes hold them all is [T].

Numbers per case (L-20 per case in the last two columns):

| case | shell m/s | gravity | probe m/s | probe g m/s2 | life s | cone                      | no burst  | found past |
|------|-----------|---------|-----------|--------------|--------|---------------------------|-----------|------------|
| 76d  | 680       | 1.5     | 170       | 0.9197       | 0.61   | 260 balls, 8 deg, 29 sph. | < 16.6 m  | 8.5 m      |
| 76i  | 224.4     | 11.66   | 170       | 65.6477      | 0.28   | 260 balls, 8 deg, 29 sph. | < 16.6 m  | 8.5 m      |
| 122i | 169.95    | 7.54165 | 169.95    | 73.9836      | 0.24   | 478 balls, 9 deg, 27 sph. | < 16.6 m  | 8.5 m      |
| 122d | 515       | 4       | 170       | 4.2758       | 0.48   | 478 balls, 9 deg, 27 sph. | < 16.6 m  | 8.5 m      |
| 105d | 546       | 4       | 170       | 3.804        | 0.50   | 260 balls, 8 deg, 29 sph. | < 16.6 m  | 8.5 m      |

122 mm cone: 478 balls [H1 ww2data, 4.3], ball about 18.3 g (8.75 kg / 478) [I]; half-angle 9 degrees [K];
zone end 120.45 m from B (365 real m x 0.33) [I]; B 16.5 m back as the 76 mm [I]; spheres 2.0 m to 91.5 m
from B, radius 0.32 m to 14.48 m; p 0.90 out to 11.7 m from B, 0.70 at the landing point, 0.30 at 12 m past,
0.10 at 34 to 42 m past, 0.05 from 52 m to 75 m past. 105 mm: the 76 mm cone, as stage 1 did [I].

Files (all in the sub-mod): new entity/fx/weapon/shrapnel2_tail_76i, _122i, _122d, _105.def;
entity/service/robz_test/shrapnel2_probe_76i, _122i, _122d, _105.def; set/interaction_entity/robz_shrapnel3.inc;
set/stuff/shell/bullet76.rus.robz_sh354.art.ammo, bullet122.rus.robz_sh460.ammo; gun copies (main-mod file plus
a test block, rebuilt each run) set/stuff/gun/76mm_zis3_2 (block robz_sh354), 122mm_m30 and 122mm_m30_2 (block
robz_sh460), 105mm_type91_2 (tail of block shrapnel). Patched: 76mm_zis3 (block robz_sh354 = the flat Sh-354,
for the arty item fired in gun mode), entity.set, human.inc (row prints only), 0.mi (4 guns, 15 crew, 220 men,
rounds). Changed by v3 in v2 and its outputs: shrapnel_lib.js split out, robz_shrapnel2.inc probe scripts fixed.

What differs from 11.8 and why:
- The probe script fixes above (11.8 could not land or expire).
- Each mode has its own probe numbers, from that mode's speed and gravity: a block's {speed} and {gravity}
  set the shell arc, and the probe must follow the same arc.
- A new item for the ZiS-3 arty mode: its filling "bullet76 rus art" cannot take "bullet76 rus shrapnel".
- The 122 mm cone is wider (9 degrees) and longer (365 real m) than the 76 mm one: a heavier ball keeps its
  killing speed longer, and a slow howitzer shell opens a wider cone [I]. Both are owner decisions.
- The lob round of 11.8 is kept (a fixed slow arc that shows the steep case at 50 to 90 m); it can go once 76i
  and 122i have been fired.

[I] in this build: the 122 mm half-angle, zone and d; the 105 mm ball count; that the probes, slowed by air
drag, land at most a little short of the shell; that the boxes hold the added rounds; that the ZiS-3 arty mode
and the M-30 reach the elevation the far rows need (76i 26 degrees at 345 m, 122i 37 degrees at 375 m).
Test: open items T-66. Limits: L-20, L-21. Alerts and prints: robz-script-alerts.md, last paragraphs.

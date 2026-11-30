# RobZ shell burst and shell speed audit

Date:    2026-11-30
Trigger: owner, 2026-11-30: "some he shells like the Japanese mountain gun detonate multiple times and [shells]
         seemed really fast in old versions"
Scope:   current mod `robz realism mod 1.31.0` vs the published 1.30.10 (mods folder and Workshop 610304528).
         List-only. No game file changed. Not run in the game.
Tags:    [V] read in data or engine code, [I] inferred, [T] needs a game test.
Scratch: E:\arsenal-tmp\wave12\shells\ (sweep.js, speed.js, burst.js, wavpeaks.js, out\*.tsv, patch-shells.js,
         changes.tsv, copy\, orig\). Engine paths are relative to C:\dev\as64\src.

## 1. Short answer

| symptom                           | in 1.31.0 | in short                                                         |
|-----------------------------------|-----------|------------------------------------------------------------------|
| one HE shell bursts several times | partly    | Type 41 HE does ONE damage burst; several bangs come from other  |
|                                   |           | paths (bouncing non-fg rounds, AP steel-hit blasts, arty bursts) |
| shells fly really fast            | yes       | direct fire uses 1.0 x real muzzle velocity on maps scaled about |
|                                   |           | 1/15 to 1/40; one mountain gun got faster in 1.31.0 (Skoda arty) |

## 2. Part 1: several bursts from one shell

### 2.1 The Japanese mountain gun, one HE shot from firing to burst

| step        | what                                                                                     | tag |
|-------------|------------------------------------------------------------------------------------------|-----|
| unit        | entity/-vehicle/cannon/type41_mountaingun/type41_mountaingun.def                         | [V] |
| weapons     | 75mm_type41 (direct, def line 59, filling "ammo bullet75 japs fg") and 75mm_type41_2      | [V] |
|             | (arty mode: filling "bullet75 japs" 6, {burst {min 6} {noaiming}}, recoveryTime 8)        |     |
| ammo        | set/stuff/shell/bullet75.japs.fg.ammo: from "pattern fg", tag size_small, fg_minimum 3.5  | [V] |
| pattern     | shell/fg.pattern: tag "ammo shell fg itemin2hands", detonationThickness 2                | [V] |
| blast macro | fg_minimum (properties/robz/weapon.inc:33-48): 3 layers 4.025 @0.1-0.2, 1.2 @4.25-7.65,   | [V] |
|             | 0.1 @9.35. Same numbers in 1.30.10 (then in shell/.presets:72)                            |     |
| flight      | game/entity/eBullet.cpp: ground hit with tag fg -> Detonate() at once, no ricochet       | [V] |
|             | (737-741); water hit with fg -> Detonate() (723-729)                                     |     |
| man hit     | set/interaction_entity/human.inc:180 "shell fg" -> {bullet_detonate}                      | [V] |
| armour hit  | generic.inc:77 "shell size_small fg" -> fx metal_hit_fg_small only, no extra blast        | [V] |
| burst       | eBullet.cpp Detonate() (~440-457): every damage block once, then ONE terrain effect       | [V] |
| terrain fx  | interaction_terrain/effects/ground.inc: one if/else chain -> ex_fg_small + crater         | [V] |
|             | (eInteractionTerrain.cpp:29-62 runs one named block). Same logic in 1.30.10              |     |
| blast       | game/damage/edamageblastwave.cpp:304-331: each layer is its own wave; blast_hit fires     | [V] |
|             | once per entity per layer. So a man gets at most 3 blast_hit events from one Type 41 HE   |     |

Result: the Type 41 HE does one damage burst per shell, in 1.31.0 and in 1.30.10 (weapon, ammo and pattern files
are the same apart from macro argument names). [V read] [T]

What can run more than once on this gun:

- Arty mode fires 6 shells per order ({burst {min 6}}, filling 6). Six impacts in the same area read as "it went off
  several times". Same in 1.30.10. 31 weapons use {burst {min N}} (6 for the light field and mountain guns). The gap
  between shots inside a burst is not read in the engine [I]; with recoveryTime 8 they should be about 8 s apart [I].
- The fx ex_fg_small.def grew from 19959 bytes (20 views, 31 timers) to 41676 bytes (40 views, 58 timers) in 1.31.0
  (already in the 1.31.0 start commit 23f780551). Layered "explosion" views with 0.05 / 0.1 s delays can read as a
  double flash [I, T]. One sound per burst in both versions; the sound files have one onset each (wavpeaks.js, 20 ms
  windows) [V coarse]. ex_fg_medium, ex_fg_big_mortar and ex_fg_medium_mortar grew the same way.
- A man inside the blast gets one blast_hit per layer (3 here). Each runs blast_hit_main, so a man can flinch or fall
  up to 3 times from one shell; that looks like several hits, but it is one shell [I, T].

### 2.2 What truly runs more than once (all rounds)

"Bangs" = sound and fx seen. "Damage" = blast events (blast_hit per layer per man).

| round(s)             | gun(s)              | patt.  | damage    | bangs | cause file:line                  | tag    |
|----------------------|---------------------|--------|-----------|-------|----------------------------------|--------|
| bullet75.japs.fg     | 75mm_type41, _2     | fg     | 1         | 1     | eBullet.cpp:737-741              | [V][T] |
| (Type 41 HE)         |                     |        |           |       |                                  |        |
| 170 other fg rounds  | HE guns, mortars    | fg     | 1         | 1     | eBullet.cpp:737-741              | [V]    |
| mortar120.rus.hefg   | pm38                | no fg  | 1         | 1-3   | ammo line 2 (no fg);             | [V][T] |
|                      |                     |        |           |       | eBullet.cpp:748 bang per bounce, |        |
|                      |                     |        |           |       | 560-632 max 2 ricochets          |        |
| mortar120.rus.inc    | pm38, nebel(42)     | none   | 1 + fire  | 1-3   | ammo line 2; eBullet.cpp:748     | [V][T] |
| nebel.incendiary     | nebel, nebel42,     | none   | 1 + fire  | 1-3   | ammo line 2; eBullet.cpp:748     | [V][T] |
|                      | swg41, wurfrahmen40 |        |           |       |                                  |        |
| bazooka.wp, m18rr.wp | bazookas,           | none   | 1 small   | 1-3   | no fg / no_ricochet;             | [V]    |
| garand_grenade.wp,   | garand_grenade,     |        |           |       | eBullet.cpp:748                  |        |
| k98_grenade.ap2/3    | k98_gewehrgranat    |        |           |       |                                  |        |
| 108 AP/APHE/APCR     | all AT, tank guns   | ap ... | 1 per     | 1-4   | generic.inc:95-116 script        | [V][T] |
| (jap.aphe2: type3,   |                     |        | steel hit |       | blastwave c4 1 on EVERY          |        |
| type90; japl.aphe2/3 |                     |        | (to 3) +  |       | bullet_hit on steel, also        |        |
| : 75mm_type5)        |                     |        | own 1     |       | hits before a ricochet           |        |
| 10 shrapnel/canister | type90, type3,      | carr.  | up to 38  | many  | dummy.inc:462-1574               | [V]    |
| (new in 1.31.0)      | 105mm_type91_2,     |        | (design)  |       | 19 rings x 2 blastwaves          |        |
|                      | 76mm, 37/45mm       |        |           |       |                                  |        |
| arty-mode orders     | 31 weapons          | any    | 1/shell   | N     | gun/<name>_2 {burst {min N}}     | [V][I] |
| mortar launch        | every "mortar"      | -      | 1 muzzle  | 1     | cannon.inc:776 blastwave c4      | [V]    |
|                      |                     |        |           |       | 0.6 r0 3 r1 5 (also 1.30.10)     |        |

Notes on the table:

- Bounce path [V read]: ground hit without fg / no_ricochet and without disableRicochet on the gun -> terrain detonate
  fx at the bounce point (eBullet.cpp:748) -> MOVE_RICOCHET; the next update rolls the material ricochet chance
  (set/material.set ground: 0:1 3:.7 5:.5 7:.3 10:.15 30:.13 45:.1 60:.05 90:0). If it fails, or after 2 ricochets,
  Detonate() runs: the blast plus the terrain fx again. So damage happens once; bangs up to 3 at up to 3 places.
  pm38 has no disableRicochet (only gun/600mm_gun has it). A steep mortar fall bounces rarely (5 % at 60 deg) [I].
- AP steel path [V read]: generic.inc gives each AP class a script blastwave on every bullet_hit on steel (lines 95,
  98, 101, 104, 107, 110, 113, 116; line 110 shell_big_no_filler is new 2026-11-29, otherwise same as 1.30.10). An AP
  shell that bounces off armour and strikes steel again gets another blast: up to 3 damage events near the tank.
- Sweep [V data, I resolution]: sweep.js resolves 495 current / 478 old ammo. HE-capable 287 now (fg 171), 280 old
  (fg 164). Rounds with a blast that can bounce: 120 now, 121 old (108 / 107 AP-type). No duplicated layer in any
  round. 1.30.10 also had bullet600.60cm_heavy without fg (fixed since). The sweep matches ammo to weapons by tags
  only and does not read disableRicochet [I].

### 2.3 Blast events a man can get from one shot

The blast rolls a kill once per blast_hit per layer (human.inc blast_hit_main, kill rolls of the 2026-11-29 build).

| round                          | layers | blast events per man per shot             | tag    |
|--------------------------------|--------|-------------------------------------------|--------|
| Type 41 HE bullet75.japs.fg    | 3      | 3 (1 kill layer 1.2 @4.25-7.65)           | [V]    |
| fg rounds, 1 / 2 / 3 / 4 / 5   | 1-5    | = layers: 13 / 27 / 65 / 43 / 14 rounds   | [V]    |
| mortar120.rus.hefg             | 4      | 4 (bounces add no damage)                 | [V][T] |
| mortar120.rus.inc, nebel.inc   | 1      | 1 + fire                                  | [V]    |
| AP medium/big on steel         | 1 each | 1 per steel hit, up to 3                  | [V][T] |
| APHE (jap.aphe2 etc.) on steel | 2 + 1  | up to 3 steel-hit blasts + 2 own layers=5 | [V][T] |
| shrapnel / canister carrier    | 38     | up to 38 rolls (the rings that hold him)  | [V]    |

## 3. Part 2: shell speed

### 3.1 What sets the speed

- Weapon key {speed v} in m/s; the engine scales it by g_speedFromUser (game/entity/eStuffWeaponBullet.cpp:391) [V].
  A {parameters "tags" ...} block wins for ammo whose tags hold all its tags (eStuffWeapon.cpp:266-275) [V].
- Macros: gun/.presets `speed` = {speed (* 1.0 %s)} (full value), `speed_lowarc` = {speed (* 0.33 %mps)} (line 9);
  range_scale.inc scale_<group> = range S x real, speed K x mps, gravity fit45 [V].
- Owner rule: max range = real max range x scale at 45 deg; only gravity is fitted; ranges never go up. Gravity
  fit45: range = v^2 / (9.82 x gravity) [V].
- 20 game units = 1 m; map ranges are 1/15 to 1/40 of real, speed is often 1.0 x real.

How fast it looks: flight time is about range / speed for a flat shot. Type 41 direct HE: 180 m / 435 m/s = 0.41 s.
A real 75 mm shell needs 2-3 s to reach 1 km. Because the map is shrunk and the speed is not, every direct shot
crosses the screen 15-40 times quicker than its range suggests [I]. Arty mode: 300 m at 143.55 m/s, gravity 7 at
45 deg -> 2 x 143.55 x 0.707 / (9.82 x 7) = about 3 s in flight, which reads slow.

### 3.2 Per gun family (speed.tsv: 516 weapon x HE/AP rows, 370 with a real MV in the notes)

| family                       | example                  | old       | now      | real MV  | now/real  | tag    |
|------------------------------|--------------------------|-----------|----------|----------|-----------|--------|
| Type 41 mountain gun, direct | 75mm_type41              | 435       | 435      | 435      | 1.00      | [V]    |
| Type 41, arty mode           | 75mm_type41_2            | 143.55    | 143.55   | 435      | 0.33      | [V]    |
| Skoda mountain gun, direct   | skoda_75mm_gebirgskanone | 380       | 380      | 349      | 1.09      | [V]    |
| Skoda mountain gun, arty     | skoda_..._2 (grav 49.6)  | 210 *     | 349      | 349      | 1.00      | [V]    |
| Type 90 field gun, direct    | 75mm_type90              | 680       | 680      | 683      | 1.00      | [V]    |
| light arty modes (lowarc)    | 76mm_zis3_2, type90_2    | 224.4     | 224.4    | 680      | 0.33      | [V]    |
| infantry guns, arty mode     | 75mm_leig18_2, sig33_2   | 210, 240  | same     | 210, 240 | 1.00      | [V]    |
| howitzers (field, heavy)     | 105mm_l31 ... 203mm_m115 | 450       | 141-305  | 429-925  | 0.33      | [V]    |
| rockets                      | katusha, nebel41, bm31   | 100       | 47.9-117 | -        | -         | [V]    |
| AT / tank guns, AP rows      | 76mm_zis3, 85mm_52k      | 950, 1030 | same     | 700, 792 | 1.30-1.45 | [V][I] |
| direct HE over MV            | 75mm_leig18 direct       | 380       | 380      | 221      | 1.72      | [V]    |
|                              | 75mm_kwk37, stuk37       | 570       | 570      | 420      | 1.36      | [V]    |
|                              | qf45                     | 370       | 370      | 308      | 1.20      | [V]    |

\* 1.30.10 Skoda arty mode was adaptive aim; its speed 210 was not used for the arc (notes/robz-barrage-real.tsv) [I].

Spread of now / real (rows with a real MV): 0.9-1.2: 234, >= 1.2: 25, 0.6-0.9: 42, 0.4-0.6: 3, 0.25-0.4: 66.
78 rows changed since 1.30.10: all howitzers and rockets went DOWN (to 0.33 x MV); 20 mm AA 780 -> 800/830,
76mm_kt26 370 -> 390, and skoda_75mm_gebirgskanone_2 went UP 210 -> 349.

Outliers:

- skoda_75mm_gebirgskanone_2: turned from adaptive to direct on 2026-11-28 (group infantry_gun, speed 1 x MV) with
  gravity 49.6. Flight time at 45 deg about 1 s, three times quicker than other arty modes. The one mountain gun
  that is faster now than in 1.30.10 [V data, T look].
- 75mm_leig18 direct HE 1.72 x real MV, kwk37/stuk37 1.36 x, qf45 1.2 x: older hand values, same as 1.30.10 [V].
- AP rows at 1.3-1.45 x MV: the row may be the APCR params block (the sweep groups apcr with ap) [I].

"Really fast" is still true for direct fire (Type 41 direct HE still 435 m/s = 1.0 x MV, same as 1.30.10) [V].
It is not true for arty modes and howitzers, which are slower now [V].

## 4. Fix choices (what the player would see)

| # | choice                                         | player sees                                 | tag |
|---|------------------------------------------------|---------------------------------------------|-----|
| A | tag fg on mortar120.rus.hefg; no_ricochet on   | 120 mm HE and fire rounds burst where they  | [T] |
|   | mortar120.rus.inc, nebel.incendiary (patch)    | land, no bounce bangs; hefg gets fg fx      |     |
|   |                                                | and bursts on a man it hits (human.inc:180) |     |
| B | AP steel blast only on the first steel hit or  | one spall bang per tank hit, not up to 3;   | [T] |
|   | only on penetration (generic.inc:93-116)       | fewer men lost beside tanks hit by AP       |     |
| C | trim the delayed explosion views of ex_fg_*,   | one clear flash per HE burst                | [T] |
|   | or put the 1.30.10 fx back                     |                                             |     |
| D | arty bursts {burst {min 1}} or fewer per order | one shell per click; slower barrage         | [T] |
| E | speed: keep 1.0 x MV                           | no change; direct shots look fast           | -   |
| F | speed: direct HE of infantry/mountain guns to  | higher arc, about 0.4 -> 1 s at 180 m,      | [T] |
|   | speed scale 0.5, gravity fit45 (range kept)    | harder to hit moving targets                |     |
| G | clamp outliers to 1.0 x MV (leig18 direct,     | those shells slower, range kept; Skoda      | [T] |
|   | kwk37, stuk37, qf45); skoda_..._2 back to      | arty like other arty modes (about 3 s)      |     |
|   | speed_lowarc 0.33 x MV with gravity fit45      |                                             |     |

Patch (choice A only, plain text-side defects):

- E:\arsenal-tmp\wave12\shells\patch-shells.js: latin1 in and out, CRLF kept, each replacement must occur once,
  originals copied to orig\, refuses any path outside E:\arsenal-tmp. Each changed line carries
  `; 2026-11-30 owner: "some he shells ... detonate multiple times"`.
- Run only on the scratch copy E:\arsenal-tmp\wave12\shells\copy\: 3 files changed, line 2 each; second run
  changes nothing. changes.tsv lists file, line, was, becomes, why. NOT run on the mod.

## 5. Open points

- [T] every "bangs" count and the fx look (C), the bounce rate of steep mortar bombs, the AP steel blast count.
- [I] gap between shots inside {burst {min 6}} (engine not read); layered fx read as double flash; per-layer man
  reaction looks like several hits; AP rows that are really APCR; sweep tag matching of ammo to weapons.
- Not done: no game run; no engine read of the burst shot gap; real MV for 146 rows missing in the notes TSVs.

## 6. Written 2026-11-30 (owner Set 54)

Owner: "54.1 default / 54.2 drop this question / 54.3 as suggested / 54.4 b". 54.2 dropped: no change to the
six-shell orders or the explosion fx. Not run in the game. No commit.

Patch: E:\arsenal-tmp\wave12\shells\patch54.js (latin1, CRLF kept, each old line checked at its line number,
originals in orig\). 23 places in 11 files, listed in changes54.tsv; held items in held54.tsv. Every changed game
line carries `; 2026-11-30 owner: "54.x ..."`. git ls-files --eol: all 11 files w/crlf. A second run changes nothing.

### 6.1 Fix A (54.1): 3 ammo files, line 2 each

| file                    | change          | ground fx after (first matching branch, every terrain file) | tag |
|-------------------------|-----------------|-------------------------------------------------------------|-----|
| mortar120.rus.hefg.ammo | tag fg added    | still "mortar_fg_medium" (ex_fg_medium_mortar + shellhole)  | [V] |
| mortar120.rus.inc.ammo  | tag no_ricochet | unchanged (incendiary_med branch)                           | [V] |
| nebel.incendiary.ammo   | tag no_ricochet | unchanged (nebel incendiary branch)                         | [V] |

- The bang on the ground does not change: the terrain chains test mortar_fg_medium before any fg branch [V read].
- Side effects of fg on hefg [V read, T look]: a hit on steel now takes the "shell fg" branch (metal_hit_fg, no AP
  spall blast; before metal_hit_br_max + 6-9 m blast); a man hit gives bullet_detonate (human.inc:180); a water
  hit bursts (eBullet.cpp:723-729). Its own blast layers are unchanged. Nothing added to keep the old steel fx.
- Sweep after: HE rows with a blast and neither fg nor no_ricochet 78 -> 75; the three rounds are gone from it.

### 6.2 Fix G (54.3): speed outliers to 1.0 x real MV, gravity x (new / old)^2, 45 deg range kept

| weapon (rows reached)                 | round | speed old -> new | gravity old -> new | range 45 m old -> new |
|---------------------------------------|-------|------------------|--------------------|-----------------------|
| 47mm_m47_32                           | AP    | 900 -> 630       | 1 -> 0.49          | 82484.73 -> 82484.73  |
| 75mm_kwk37, kwk37_2, stuk37           | HE    | 570 -> 420       | 10 -> 5.429362     | 3308.55 -> 3308.55    |
| 75mm_kwk37, kwk37_2, stuk37 (wp blk)  | wp    | 570 -> 420       | 4 -> 2.171745      | 8271.38 -> 8271.39    |
| 75mm_leig18                           | HE    | 380 -> 221       | 10 -> 3.382340     | 1470.47 -> 1470.47    |
| 75mm_leig18 (wp block)                | wp    | 380 -> 221       | 4 -> 1.352936      | 3676.17 -> 3676.17    |
| qf45                                  | HE    | 370 -> 308       | 10 -> 6.929437     | 1394.09 -> 1394.09    |
| skoda_75mm_gebirgskanone_2 (all)      | all   | 349 -> 115.17    | 49.6134 -> 5.40290 | 250.00 -> 250.00      |

- Gravity rounded down, so no range goes down (sim.js, engine block rules eStuffWeapon.cpp:182-275) [V read].
- What else the speed lines reach, kept as before by extra lines: 47mm_m47_32 HE and wp pinned at 900 (gravity
  10), cu 450 / 1, APBC block 630 / 0.49 (same range); child 47mm_m47_40 pinned at ap / apbc gravity 1 (946 m/s,
  no change); skoda_75mm_gebirgskanone (from kwk37) pinned at fg 10 / wp 4 (380 m/s, no change). HEAT, AP and
  smoke rows of every gun unchanged. The 47mm_m47_32 default block (no round uses it) is now 630 / 1 [I].
- skoda_75mm_gebirgskanone_2 keeps {aimtype direct} from 2026-11-28; at 115 m/s it needs up to 45 deg and about
  3 s to 250 m. Whether direct aim takes that arc is [T]. The rules file still lists it in group infantry_gun
  (range_scale.rules.inc:113,119): not in the write list, held.
- Held: APCR rows (45 / 57 / 76 / 85 mm) at their own APCR MV or with no real APCR MV; curved-group mortars
  (5cm_grw36, 60mm_m2, 8cm_sgrw34, _vet, brixia45) by the group rule; 47/32 HE and qf45 HEAT (real MV unknown).
- Outlier list after (outl.js): only the 5 held mortar rows remain.

### 6.3 Fix B (54.4 b): AP spall blast on steel only on penetration

- Events a script sees for a shell on a vehicle [V read eBullet.cpp:789-917, eInteraction.cpp:20-91]: bullet_hit
  (every hit of an entity, before penetration is worked out), pierce (the round went fully through a plate on the
  entering face: pierced and passed, eGameEntityArmor.cpp:150-153), break_armor (the plate broke). A ricochet has
  no event of its own; the engine makes a new bullet that sends its own bullet_hit (eBullet.cpp:607-613).
- A first hit cannot be told apart: no condition reads the ricochet count or the hit order (eIA_If.cpp). So
  "first hit only" is held. Choices: an engine change (not allowed now); keep the blast on every hit (old);
  pierce only (written).
- Written: the 8 blastwave lines of {on bullet_hit} steel (95-116) are commented out; a new {on pierce} block in
  "generic" (after line 239) repeats the steel class chain with the same blasts and empty branches for classes
  with no blast. No new flag or tag. ialint before and after: same 6 findings, none in generic.inc.
- Effect: one spall blast per plate gone through; none for a hit that bounces or stops in the plate. A hit that
  only breaks the plate by damage (pierced, not passed) gives no blast [V read, T].
- Alert robz_ap_steel_blast_smoke_round (smoke rounds reaching the 6-9 m catch-all); row in robz-script-alerts.md.
- The generic pierce handler runs beside the other levels; only tank.inc:4749 overloads pierce [I].

### 6.4 To test in the game [T]

- 120 mm HE and fire bombs, nebel fire rockets: one bang where they land, none bouncing.
- kwk37 / stuk37 / leig18 / qf45 HE: slower flight, same max range; Skoda arty mode reaches 250 m.
- AP on tanks: a spall blast only when the round goes through; a bounce gives none. Watch game.log for ROBZ-ALERT.

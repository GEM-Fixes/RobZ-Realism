# RobZ Realism: gun big hit and permanent gun loss (job gunrocket, part 1)

Written 2026-12-05. Loose tree `robz realism mod 1.31.0` only. Nothing here has run in the game: every result is
[T] until a game run shows it. Tags: [V] read in a file or the engine source, [I] inferred, [E] estimate,
[T] needs a game run. Open item N-240, BALANCE.md 0zzzzzn.

Owner 2026-12-05, word for word:

    "Guns hit directly by comparably very large blasts or AP shells should create a tag that can cause a chance
    for the gun to be destroyed permanetly"

## 1. What changed

- A gun is repairable after a normal hit. Only a gun that took a hit from a round much larger than itself gets the
  unit tag `robz_gun_bighit` (it stays). From then on, that hit and every later gun hit roll the permanent loss
  chance (component "gun" destroyed, no repair), then the old break chance.
- Before: every pierce of the barrel, mantlet or towed barrel rolled the destroy chance, whatever the round.
- Where: tank barrel (volume "gun"), tank mantlet ("mantlet", "mantlet1" without "gun"), towed gun barrel ("gun").
- Files: set/interaction_entity/robz_gun_bighit.inc (new, defines, all figures in one labelled header),
  robz_gun_bighit_hits.inc (new, blocks: class tags at spawn, direct hit test), entity.set (2 includes),
  tank/general_scripts_defines.inc gun_hit, tank.inc mantlet and mantlet1 branches of the pierce rows,
  cannon.inc gun branch of damage_cannon_process_pierce. Each old roll line kept in a dated comment.

## 2. What the scripts can read, and the measure used

| need                          | what the engine gives                            | used                              |
|-------------------------------|--------------------------------------------------|-----------------------------------|
| size of the hitting round     | `stuff "word"`: the tags of the round [V]        | shell class words, see table 3    |
| size of the struck gun        | unit props and tags only, no calibre reading [V] | weight class props, given as a    |
|                               |                                                  | tag at spawn (rgs_s0 to rgs_s5)   |
| direct hit                    | bullet_hit on a volume (before penetration) [V]  | bullet_hit on gun / mantlet       |
| went through                  | pierce rows (the old branches)                   | the old branch rolls, same chance |
| blast energy on the gun       | min_energy only, no round size for script blasts | not used: blasts wear the gun     |
|                               |                                                  | through the wear pools already    |

Measure: size class of the round against size class of the gun. Big = round class 2 or more above the gun class.

## 3. Classes and the size line

Round class R (first match from the top):

| R | stuff words                                                                     | rounds                    |
|---|---------------------------------------------------------------------------------|---------------------------|
| 6 | shell_maximum size_maximum                                                      | 149 mm and up, big rockets|
| 5 | shell_verybig heat_big size_big                                                 | 114-128 mm, big HEAT      |
| 4 | shell_big shell_big_apcr shell_big_no_filler heat_medium size_medium            | 85-105 mm                 |
|   | cumulative_big                                                                  |                           |
| 3 | shell_medium shell_medium_apcr shell_medium_no_filler heat_small size_small     | 75-77 mm AP, 75-94 mm HE  |
|   | cumulative                                                                      |                           |
| 2 | shell_small shell_small_apcr shell_small_no_filler cumulative_small             | 50-57 mm                  |
| 1 | shell_minimum size_minimum cumulative_tiny                                      | 20-47 mm                  |
| 0 | anything else (bullets, AT rifles, 20 mm)                                       | never big                 |

Gun class S (tag given at spawn by robz_gun_bighit_hits.inc):

| S | tag    | units (props)                                          |
|---|--------|--------------------------------------------------------|
| 0 | rgs_s0 | towed robz_gun_g0 (MG mounts, mortars, light launchers)|
| 1 | rgs_s1 | armored_car, light tank, towed robz_gun_g1             |
| 3 | rgs_s3 | medium tank, towed robz_gun_g2, robz_gun_fixed         |
| 4 | rgs_s4 | heavy tank, towed robz_gun_g3                          |
| 5 | rgs_s5 | towed robz_gun_g4 (never tagged: nothing is 2 above)   |

Size line (TAG = big hit, the tag is set; break = old break chance only):

| round R \ gun S | 0     | 1     | 3     | 4     | 5     |
|-----------------|-------|-------|-------|-------|-------|
| 0               | break | break | break | break | break |
| 1               | break | break | break | break | break |
| 2               | TAG   | break | break | break | break |
| 3               | TAG   | TAG   | break | break | break |
| 4               | TAG   | TAG   | break | break | break |
| 5               | TAG   | TAG   | TAG   | break | break |
| 6               | TAG   | TAG   | TAG   | TAG   | break |

## 4. Chances of a tagged gun [E]

| where          | shell went through (pierce row)                 | burst on the gun, no pierce |
|----------------|-------------------------------------------------|-----------------------------|
| tank barrel    | pierce_gun_main row x 0.2 (the old figure)      | 0.2                         |
| tank mantlet   | pierce_mantlet__gun_destroy row x 0.1 (old)     | 0.1                         |
| towed barrel   | pierce_turret__gun_brake row x 0.5 (old)        | 0.15                        |

The burst roll runs one tick after a big direct hit, only when no pierce rolled in the same tick (the pierce takes
the mark), so one hit rolls once. A rifle bullet on a tagged barrel never takes the burst roll; it can still take
the pierce roll if its pierce row reaches the gun_hit branch (the row value is 0 for bullets in the stock tables).

Worked examples:

| hit                                              | R | S | result                                         |
|--------------------------------------------------|---|---|------------------------------------------------|
| 75 mm AP on a 37 mm light tank gun               | 3 | 1 | TAG; burst 0.2 or pierce row x 0.2             |
| 88 mm AP on a 75 mm medium tank gun              | 4 | 3 | break only                                     |
| 122 mm HE on a medium tank mantlet               | 5 | 3 | TAG; 0.1 now, every later mantlet hit rolls    |
| 20 mm on a heavy tank barrel                     | 0 | 4 | break only                                     |
| 150 mm HE on a Pak 40 barrel (towed g2)          | 6 | 3 | TAG; 0.15 burst, later pierces row x 0.5       |
| 57 mm AP on an MG mount (towed g0)               | 2 | 0 | TAG                                            |
| M-13 rocket (shell_maximum) on a Tiger barrel    | 6 | 4 | TAG                                            |

## 5. Left alone (other permanent loss paths, listed only)

| path                                    | where                                                     |
|-----------------------------------------|-----------------------------------------------------------|
| tank wear pool band d, gun module roll  | tank/safeties/safety_modules.inc:127 (robz_mod_gun :71)   |
| firing with a broken breech             | tank/general_scripts_defines.inc:1452-1454 (on fire gun), |
|                                         | 1517-1520 (gun_breech_fire: 0.3 destroy after 0.75 break) |
| towed gun blast wear pool               | robz_gun_wear.inc, cannon.inc robz_gun_g0..g4 blocks      |
| crash                                   | robz_crash.inc                                            |
| Karl                                    | robz_karl.inc (own rules)                                 |

## 6. Alerts

| alert                 | where                                  | means                                         |
|-----------------------|----------------------------------------|-----------------------------------------------|
| robz_rgb_no_class     | robz_gun_bighit.inc robz_rgb_size,     | a gun was hit but the unit has no rgs_ tag:   |
|                       | final else                             | no big-hit test, it only breaks               |
| robz_rgb_pend_stuck   | robz_gun_bighit.inc robz_rgb_mark      | an old one-tick mark was still set (the late  |
|                       |                                        | roll did not run); dropped, this hit rolls    |

## 7. Game checks [T]

1. Spawn a light tank (T-26 or Pz 38t). Hit the barrel with a 75 mm AP gun until the gun breaks. Console:
   no ROBZ-ALERT; the gun repairs if the tag was not set by a burst roll; after repair the next gun hit can
   destroy it (no repair button).
2. Spawn a medium tank. Hit its barrel with 88 mm AP many times: the gun only breaks, always repairable.
3. Hit a medium tank mantlet with 122 mm or 150 mm HE: in about 1 of 10 hits the gun is destroyed at once.
4. Towed Pak 40 under 150 mm fire with direct hits on the barrel: about 1 in 7 direct hits destroys it.
5. Small arms on any barrel: never destroyed by them alone.
6. game.log: no robz_rgb_no_class on tanks, armoured cars or towed guns; if it shows, note the unit name.

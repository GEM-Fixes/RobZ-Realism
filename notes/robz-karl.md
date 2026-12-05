# RobZ Realism: the Karl-Geraet 040 (karlthor) - hard to kill, easy to disable

Written 2026-12-05 (wave 23, job karlrule). Loose tree `robz realism mod 1.31.0` only. Nothing here has run in the
game: every result below is [T]. Tags: [V] read in a file or the engine source, [I] inferred, [E] estimate.

Owner 2026-12-05: "Karl is a massive vehicle that should be hard to kill, but easy to disable. Suggest how to
change that." Answer to the suggestion: "Batch".

Files: `resource/set/interaction_entity/robz_karl.inc` (new, one block `{"karlthor tank"}`), `entity.set` (one
include line after cannon.inc), `resource/entity/-vehicle/cannon/karlthor/karlthor.def` (props line, 3 repair
lines). No other unit is touched: the block is named by the entity. Open item N-238; BALANCE.md 0zzzzzj.

## 1. What reached the Karl before this job (step 0, read from the files)

| rule set          | how it reached the Karl                                    | result                              |
|-------------------|------------------------------------------------------------|-------------------------------------|
| tank wear pool    | def props tank + medium -> {"tank"} safety_pool.inc        | 10 steps per half, rung by class    |
|                   | no sgf_ / sgr_ tag, not in safetygen list                  | fallback medium sgf_50 / sgr_30     |
| gun wear pool     | props robz_gun_fixed -> cannon.inc robz_gun_fixed block    | g1 table, 5 steps, then explosion   |
| crash (struck)    | robz_crash_medium AND robz_crash_gun_fixed                 | heavy tank at 3.33 km/h disabled it |
| crash (striker)   | tank rows first                                            | strikes as a medium tank            |
| cannon death rule | no cannon prop                                             | does not reach it                   |
| knock-outs        | pool, pierce rows, fire, burn: all end in mp_destroy       | wreck (body destroy)                |
| explosions        | pierce explosive rows, burn end, airborne contact, scuttle | wreck by explosion                  |
| crew exposure     | no op_top tag                                              | crew treated as enclosed            |
| engine, tracks    | stock tank_medium.inc pierce rows                          | as any medium tank                  |

## 2. The rule as built

Correction 2026-12-05 (job gunrocket part 3), owner: "rockets should be counted in their correct filler groups":
the big hit no longer keys on the word "bomb" (set on some rockets whatever their filler). Direct hit:
shell_maximum only; blast line (E over 10): shell_maximum. The M-13 Katusha stays a big hit (now
shell_maximum, 4.9 kg); the 15 cm Wgr 41 (now shell_big) is not one.
robz_karl.inc lines 372 and 386; notes/robz-rocket-launchers.md section 4.

### Hard to kill

| # | owner point                                   | built                                                          |
|---|-----------------------------------------------|----------------------------------------------------------------|
| 1 | no gun wear pool, tank pool only              | `{props "robz_gun_fixed"}` commented out in the def. Crash:    |
|   |                                               | struck as a medium tank only (tracks break from 13.33 closing, |
|   |                                               | stall from 26.67, never a wreck)                               |
| 2 | end of the tank pool is a quiet death         | mp_destroy overload: robz_karl_quiet, then the stock death     |
|   |                                               | script (stock mp_destroy), once                                |
| 3 | wreck only from own ammunition or a big hit   | mp_destroy and explosion pass on only for a wreck cause        |
| 4 | no armour raised; fuel never burns; no        | no armour line changed; fuel_leak, fuel_fire, fuel_fire_2 and  |
|   | explosion from contact                        | robz_fire_engine do nothing; the airborne contact explosion is |
|   |                                               | held by the explosion gate                                     |

The quiet death (owner 2026-12-05: "it should still run the death script like everything so kills are attributed"):
every mp_destroy on the Karl runs robz_karl_quiet once (tag robz_karl_hulk; destroyed; "Knocked Out"; orders
dropped; not selectable, not repairable; tracks, engine and gun destroyed; gun off; notify_break; crew put out
at 0 and 2 s), then {inherited}: the stock mp_destroy (general_scripts_defines.inc) body break, stat_break, body
destroy. No explosion, blast or turret toss (those are only in the explosion path). It counts as lost, the kill
is credited, the AI stops on it. Was (first build): a hulk kept alive (abandoned, flag broken, player -1 at
10 s, body kept), which blocked stat_break and the stock death, so the kill and loss did not count.

Explosion causes (any other explosion request is held; mp_destroy always gives the quiet death):

| cause                                   | test                                                         |
|-----------------------------------------|--------------------------------------------------------------|
| big hit (below)                         | tag robz_karl_wreck                                          |
| a detonation already under way          | able exploded                                                |
| ammunition fire (safety_fire.inc)       | tags af_roll, fr_ammo, af_burn                               |
| cook-off load roll                      | tags instant_explosion, ammo_overload, ammo_normal_load      |
| ammunition cooked                       | flag ammo_cooked                                             |
| crew scuttle (leave_unit)               | tag abandoned without robz_karl_hulk (explosion only)        |

Big hit [E]: on any volume but the two tracks, a direct hit (bullet_hit) by a round tagged shell_maximum (149 mm
and up, big rockets, Goliath, the 600 mm Karl rounds) or bomb, or a blast tagged bomb over energy 10. On a live
Karl: notify_break at once (the big hit shooter gets the kill), crew out at 0, 2, 4 s, the quiet death and stock
body destroy at 5 s. On a Karl already dead: report only (it is already a destroyed body).
Closed 2026-12-05 (job answers193), owner: "191 quiet": a 150 mm and larger direct hit (big hit, shell_maximum)
stays the quiet death, no explosion. N-238. Note [I]: robz_karl_wreck still lets a later explosion request pass
(for example an ammunition fire roll that starts after the big hit); the big hit itself never calls one.

A blast that wears the 15 mm body plate through (break_armor / break_armor_again, name blast, volume body) no
longer calls mp_destroy; each of the five open seats rolls 0.5 to die, as the stock row.

### Easy to disable

| # | owner point                                   | built                                                          |
|---|-----------------------------------------------|----------------------------------------------------------------|
| 5 | tracks from HE near miss 75 mm+ and any pierce| pierce on trackleft / trackright breaks it; blast rows below   |
| 6 | engine (15 mm) stops from HMG fire            | not changed: tank_medium.inc HMG and HMG incendiary engine      |
|   |                                               | pierce brake chance 0.30 [V read]; does 12.7 mm pierce 15 mm?  |
|   |                                               | [T]                                                            |
| 7 | rungs: step 2 track, 4 loading gear, 6 engine | robz_karl_rungs after each bullet_hit and blast_hit            |
| 8 | crew in the open                              | tag op_top on spawn (safety_open.inc state E4, pressure and    |
|   |                                               | fragments 1.0); the seat pick uses the five Karl seats         |
| 9 | track and loading gear repair 3 x a tank      | def: tracks 190 s, gun 265 s                                   |

Track blast rows [E] (blast_hit on a track volume, the blast carries a size tag of 75 mm and up: size_small,
size_medium, size_big, size_maximum, shell_maximum, shell_verybig, big, bomb):

| energy at the track | result                              |
|---------------------|-------------------------------------|
| over 3.0            | the track breaks                    |
| over 1.0            | the track breaks at chance 0.5      |
| size_minimum        | never (20-57 mm)                    |

Rough reach from the fg presets (set/stuff/shell/.presets) [I]: 75 mm core over 3 to about 0.5 m, its 3.6 layer
to 1.5-2 m, its 1.2 layer to about 0.5 x (%0 + 5) m; 105 mm 3.6 to 2.5-3 m; 150 mm core to 2 m.

Wear rungs (highest step of either pool half; each result once per Karl):

| step | result                                                       | tag   |
|------|--------------------------------------------------------------|-------|
| 2    | one track breaks (random side; the other if it is broken)    | rk_w2 |
| 4    | loading gear: component gun breaks, the gun cannot fire      | rk_w4 |
| 6    | engine breaks, the vehicle stops                             | rk_w6 |
| 10   | the pool knock-out, then the quiet death                     |       |

Repair (def `{component ... {RepairTime}}` after the armour macro; a later component line updates the part,
eActorSerialize.cpp:266-283 [V], precedent m16.def):

| part                 | before (armor_heavy repair 3) | medium tank (repair 2.5) | now (3 x medium) |
|----------------------|-------------------------------|--------------------------|------------------|
| trackleft, trackright| 75 s                          | 62.5 s                   | 190 s            |
| gun (loading gear)   | 105 s                         | 87.5 s                   | 265 s            |

### Wear rung: the real plates (owner, 2026-12-05)

Question 1 of N-238 closed. Owner: "wear by its real plates". karlthor.def now carries `{tag "sgf_16 sgr_16"}`:
the rung nearest the real 15 mm plates (safetygen rounds to the nearest rung by ratio: 15 / 16 beats 15 / 13).
Was: no rung tag, so the pool used the class fallback medium sgf_50 front / sgr_30 rear. Nothing else changed.

Near misses that reach each step, before (50 / 30) and now (16 / 16) [E, reasoned from the fg presets and the
rung table, one counted layer per burst on one part]. A blast counts only above energy 3.6 (ring guard), so only
the core of a shell counts: 75 mm (fg_minimum 3.5) core 4.0 within 0.1-0.2 m (a near miss beyond that never
counts); 105 mm (fg_medium about 6.5) core 7.5 within 0.8-1.0 m; 150 mm (fg_heavy 10.7-18, 14 typical) core 14
within 2 m. d = 3 steps, h = 2 steps, l1 = 0.5 chance of one step (ceiling 9).

| shell, where        | band before front / rear| band now | step 2       | step 4       | step 6       | step 10      |
|                     |                         |          | before / now | before / now | before / now | before / now |
|---------------------|-------------------------|----------|--------------|--------------|--------------|--------------|
| 75 mm, 0.2 m and out| none / none             | none     | never / never| never / never| never / never| never / never|
| 75 mm, within 0.2 m | l1 / h                  | d        | ~4, 1 / 1    | ~8, 2 / 2    | ~12, 3 / 2   | never, 5 / 4 |
| 105 mm, within 1 m  | h / d                   | d        | 1, 1 / 1     | 2, 2 / 2     | 3, 2 / 2     | 5, 4 / 4     |
| 150 mm, within 2 m  | d / d                   | d        | 1 / 1        | 2 / 2        | 2 / 2        | 4 / 4        |

"before" gives front, rear where the halves differ. Direct HE hits follow the same pattern (sg_hit: 75 mm was l1
front / h rear, now d; 105 mm was h front / d rear, now d); a 150 mm direct hit is a big hit and wrecks it.
So: the front of the Karl now wears like its rear, and 75 mm contact bursts count fully. The 75 mm near miss
still breaks a track by the track rows (section 2), not by the pool.

## 3. Not built, and why

- Kill credit (closed in files, owner "it should still run the death script like everything so kills are attributed"):
  stat_notify break takes the engine damage source of the moment (eIA_GameEntity.cpp:830-848), set only while a
  round or blast hits (eBullet.cpp:701-707, edamageblastwave.cpp:236-239); with none, the stats take the last
  enemy hitter of the Karl (eSceneStats.cpp:200-202, 382-401, TakeInflictor / OnHit) [V engine read].
  Pool step 10 and big hit: notify_break inside bullet_hit / blast_hit, so the shooter [V files]. Stock pierce
  knock-out rows: mp_destroy inside the hit, so the shooter [V files]. Fire, burn and other delayed calls: the
  last enemy hitter [V code]. Crew killed alone: no vehicle death. A held explosion: no death, nothing counted.
  Who the game shows as killer: [T]. Twice never: tag robz_karl_hulk stops a second quiet death; the stock
  body_destroyed tag guards mp_destroy; flag notified_broken guards notify_break, stat_break and
  stat_body_break (general_scripts_defines.inc:225, vehicle.inc:1525) [V files]. kick_entity_manager left out:
  a no-op in this engine (limits INT-15).
- Wear rung tag: done after the owner answer, see section 2 "Wear rung: the real plates".
- No new ammunition path: the Karl rounds in the inventory volume do not detonate on a hit there (no stock row
  does that today); ammunition fire comes only from the existing safety_fire.inc and cook-off paths.
- The model has no gun_breech volume: the def line `{volume "gun_breech" {thickness 50}}` is dead (not touched).
- robz_crash.inc:215 comment still names karlthor among the tracked guns with gun props (other job file, a
  comment only).

## 4. Alerts (notes/robz-script-alerts.md)

robz_karl_explosion_held, robz_karl_track_blast_untagged, robz_karl_fuel_held (robz_karl_hulk_crew_left gone
with the hulk, 2026-12-05),
robz_karl_op_top_preset.

## 5. Game checks [T]

1. Spawn a Karl, hit it with 75 mm HE near the hull until the pool rises: a track breaks at step 2, "Loading
   Gear Damaged" at step 4, "Engine Damaged" at step 6; at step 10 "Knocked Out", the crew leaves, wreck model,
   no explosion, no thrown turret; the score shows the kill for the shooter and a loss for the owner [T].
2. 75 mm HE 1 m from a track: the track breaks; 37 mm HE: never.
3. AP pierce of a track: it breaks at once.
4. 152 mm HE direct hit on the hull: "Wrecked By A Heavy Hit", crew out, wreck at 5 s, kill to that gun. On a
   dead Karl: no second kill or loss.
5. Bomb burst next to the Karl: wreck; a 105 mm burst: no wreck.
6. HMG on the engine deck: the engine may stop; no fire ever starts.
7. A Panther at 20 km/h into the Karl: tracks may break, never disabled outright, never a wreck.
8. A near 105 mm burst wounds the open crew (driver, chargers, gunners) and stuns the vehicle 2-3 s.
9. Track repair about 190 s, gun about 265 s.
10. game.log: no robz_karl_ alert in a normal match except robz_karl_explosion_held after hull pierces.

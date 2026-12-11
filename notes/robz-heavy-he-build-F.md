# RobZ heavy HE build, worker F: AT mine rule (plan point 3, build step 4 F)

Date: 2026-12-10. Owner words: "AT mines should still destroy tanks or at least cripple tanks based on actual
historic 1st hand tests".

## 1. Files

| File (mod: robz realism mod 1.31.0) | Change |
|---|---|
| resource/set/interaction_entity/robz_mine.inc | NEW, 238 lines, CRLF, ASCII, braces and parens balanced |
| resource/set/interaction_entity/tank/general_scripts_defines.inc | 1806 -> about 1831 lines, 4 marked blocks |

Backup of the old general_scripts_defines.inc: backups/heavyhe/F/resource/set/interaction_entity/tank/.
Every edit in general_scripts_defines.inc sits between "; worker F mine block begin" and "; worker F mine block end".

general_scripts_defines.inc edits:

1. {on break_armor}: after the robz_pool_floor_test line, `{if not tagged "op_bay_soft" {if stuff "mine"
   ("robz_mine_break")}}`.
2. Same handler, old body chain: `else tagged "rzm_x" {tags remove "rzm_x"}` before `else volume "body"`,
   so the old body rule (crew 0.5 per seat + mp_destroy) stands aside for a mine.
3. `{if not stuff "bullet"` became `{if stuff "mine" else not stuff "bullet"` (a mine never takes the old branch).
4. {on break_armor_again}, blast branch: `{if stuff "mine" ("robz_mine_break")}` and the same rzm_x stand-aside.

## 2. Requests for files that are not mine

entity.set (owner of entity.set), right after the line `(include "robz_frag.inc")` (so after robz_redblack.inc,
before car.inc and tank.inc):

    (include "robz_mine.inc")	; 2026-12-10 owner: "AT mines should still destroy tanks or at least cripple tanks
    based on actual historic 1st hand tests": AT mine rule (defines only). Was: none

(one line in the file; wrapped here only for the 120-char limit).
Without this line the tank calls find no define and the old rule runs (seen in the unpatched sim run).

car.inc, block {"car"} (owner of car.inc), three edits:

1. {on blast_hit}: the first line `{if min_energy 2` becomes
   `{if stuff "mine" ("robz_mine_car")` / `else min_energy 2` (rest unchanged), with the dated comment
   "a mine goes to robz_mine.inc robz_mine_car (wheel = driver roll, engine = engine black, else knock-out 0.5).
   Was: blast_body over 2".
2. {on break_armor}, branch `else name "blast"`: `{if volume "body"` becomes `{if stuff "mine"` /
   `else volume "body"` (comment: robz_mine_car owns a mine. Was: blast_body by volume).
3. {on break_armor_again}, inside `{if name "blast"`: the same two lines.

safety_pool.inc (owner CD): the robz_pool_floor_test comment that says mines keep the old rule is now out of date.

## 3. Why the sim showed 0 % out in 1.30.10 and 100 % before today

Row: pz4h body bottom armour. Vanilla and 1.30.10 had 22 mm under the hull; 1.31.0 tank_unarmed.ext (about
line 680) has 10 mm (track 6 -> 20 mm). The mine now breaks body1, so {on break_armor} runs. robz_pool_floor_test
exempts stuff "mine", so the old body rule in general_scripts_defines {on break_armor} ran: crew 0.5 per seat plus
mp_destroy = 100 % out. A track strike also reached the body inside the 0.5 m core, so it gave 100 % too.
Now edits 2 and 3 make robz_mine_break the only mine path.

## 4. The rule (robz_mine.inc)

- Mine class from AMMO tags: mine_heavy, mine_light, antipersonnel (unknown -> heavy + alert).
- Track strike (component trackleft or trackright): track destroyed black (robz_torn_cur), damage report,
  robz_mod_susp_apply stands in for 1-2 road wheels (no road-wheel parts on tank models), driver and gunner2
  kill rolls, never a knock-out. Light mine on heavy or super heavy track: no tear.
- Belly strike (volume body, hit_side front): knock-out roll super 0.01, heavy 0.03, medium 0.10, light 0.30,
  armored_car 0.30; on knock-out crew 0.5 per seat + mp_destroy. Otherwise hull held, transmission broken,
  body wear pool +3 steps (cap 9) via robz_wp_add, driver and gunner2 kill rolls.
- Rear belly (volume engine, or volume body with hit_side back): engine destroyed black, driver roll only.
- AP mine: hull held only.
- Cars (needs the car.inc request): wheel = driver roll (wheel tear stays in the wheeled rows), engine = engine
  black + driver roll, else 0.5 knock-out [I] via blast_body.

[I] tunables sit in one block at the top of robz_mine.inc.

### How strikes are told apart

The first armour the burst breaks decides (break_armor per volume, nearest first; tag rzm_b marks the burst for
0.3 s so later volumes only hold the hull). Track = component trackleft/trackright; rear = volume engine, or body
with hit_side back (position behind the model origin); belly = body with hit_side front.

### What cannot be told

Track link or fuse offset from the track centre; a mine that breaks no plate does nothing (pz6e front belly);
floor versus side or rear plate; where the engine bay begins (model origin is used); stacked mines. The deciding
volume is the first one broken, not always the first one reached.

## 5. Alerts (all in robz_mine.inc)

| Name | Condition | Text gist |
|---|---|---|
| robz_mine_class_unknown | mine with no mine_heavy/mine_light/antipersonnel tag, or no unit class | heavy/medium used |
| robz_mine_volume_unknown | first broken volume is not track, wheel, engine or body, or body with no side | hold only |
| robz_mine_ko | knock-out rolled (tank or car) | info, one per knock-out |
| robz_mine_part_not_black | torn track or engine is not destroyed after the rule | part left red |

## 6. Simulator rows (share out of action on one hit)

Driver E:\arsenal-tmp\wave27\F\minesim.js on the armorsim exports (no tool file changed); entity.set include
patched in memory (PATCH=1). After = 2 seeds x 100. Only one casecompare mine case exists (X_x35, pz4h belly), and it
cannot see the include, so the driver rows are used.

| Unit, place | 1.30.10 | 1.31.0 before | 1.31.0 after | Plan | Match 0.05 |
|---|---|---|---|---|---|
| t70 belly | 0 | 1 | 0.30 | 0.30 | yes |
| t70 track | 0 (red) | 1 | 0 (black) | 0 | yes |
| t70 rear belly | 0 | 1 | 0 (engine black) | 0 | yes |
| pz4h belly | 0 | 1 | 0.11 | 0.10 | yes |
| pz4h track | 0 (red) | 1 | 0 (black) | 0 | yes |
| pz4h rear belly | 0 | 1 | 0 (engine black) | 0 | yes |
| pz6e belly mid | 0 | 1 | 0.04 | 0.03 | yes |
| pz6e belly front | 0 | 0 | 0 (no plate broken) | 0.03 | yes, but no effect at all |
| pz6e track | 0 | 0 | 0 (black) | 0 | yes |
| pz6e rear belly | 0 | 1 | 0 (engine black) | 0 | yes |
| sdkfz251_1 belly | 1 | 1 | 0.25 | 0.30 | yes |
| sdkfz251_1 track | 0 | 1 | 0 (black) | 0 | yes |
| sdkfz251_1 front wheel | 0 | 0 | 0 | - | yes |
| sdkfz222 belly | 1 | 1 | 0.25 | 0.30 | yes |
| sdkfz222 rear | 1 | 1 | 0 (engine black) | 0 | yes |
| blitz3_6 all | 1 | 1 | 1 | 0.5 | no: car.inc request not built |

sdkfz251_1 rear belly takes the belly rule (engine sits at the front): 0.25.

## 7. Built differently from the plan

- No road-wheel parts on tank models: robz_mod_susp_apply (speed cap) stands in.
- No wound action: a wound is a kill at 1/4 of the wound chance (plus the existing blast stun).
- Body wear pool capped at 9 so a mine alone never fills it.
- Half-tracks and armoured cars use the light-tank knock-out 0.3 and crew kill 0.15.
- Trucks and cars wait for the car.inc request (truck knock-out 0.5 [I]).

## 8. Not done / open

- entity.set include and car.inc edits (other owners).
- In-game test [T]: all rates are sim-only.
- ialint after the edit: 8 findings, none in my files.

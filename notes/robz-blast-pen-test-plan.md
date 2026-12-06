# RobZ Realism: test plan for the blast and penetration systems (editor scenario, text-only observer)

| item     | value                                                                                         |
|----------|-----------------------------------------------------------------------------------------------|
| job      | testplan, 2026-12-06 (planning only: no game file, engine source, tool or branch was changed) |
| owner    | "Plan out a testing editor scenario so you can confirm all the blast and penetration systems  |
|          | are working as intended." "you can deploy. I want to see the plan before permission to build  |
|          | or launch"                                                                                    |
| mod      | RobZ Realism 1.31.0, loose tree E:\RobZ Realism\robz realism mod 1.31.0 (git root E:\RobZ     |
|          | Realism); companion sub-mod E:\RobZ Realism\robz shrapnel canister                            |
| observer | the Claude main session: no live screen; every result must come back as text (game.log, a    |
|          | report file, report.json); screenshots only as a backup                                       |
| tags     | [V] read in a file or the engine source   [I] inferred   [T] to be tested in the game         |
| status   | PLAN. Nothing below has run. No launch and no engine build is allowed until the owner says so |

Words: "game m" = map metres (20 map units = 1 m); "real m" = historical metres. Engine paths are under
C:\dev\as64\src (the source copy the codemap reads); line numbers are from that copy and will shift a little in the
build commit (section 5). "N-123", "T-12" = rows of notes/robz-open-items.md.

----------------------------------------------------------------------------------------------------------------------

## 0. Summary

- 33 blast and penetration systems (section 1), each with a file, a source note and an expected value from a tool.
- Instrument, in order: (a) data and console only first (mission marker lines, dbg_blast, dbg_health, the ROBZ-ALERT
  lines, the 168 blast spawners already in the mod); (b) the existing debug switches; (c) ONE small engine
  instrument on a local branch for what (a) and (b) cannot see: a per-impact HIT line and a fuller BLAST line,
  behind a console variable that is off by default. Recommended: (a) + (b) for the pilot, (c) for the full run,
  because the penetration verdict of a single shot (plate, angle, effective thickness, result) is not written
  anywhere today.
- Scenario: a new test sub-mod "robz pen blast test" beside the mod (never the old "robz blast test range": its
  copies of human.inc and other scripts would shadow RobZ 1.31.0), one flat map, missions written by a generator,
  run with no clicks by the editor build in mission mode (as64_ed.exe -game, the route tools/edrun already uses),
  console commands sent over the control pipe, results read from game.log and compared by a new tool.
- About 190 cases, about 2,300 shots and bursts, about 4 hours of unattended run in 4 batches (section 4).

----------------------------------------------------------------------------------------------------------------------

## 1. Goal and what "working as intended" means

Goal: every system below behaves in the game as its note says, within a stated tolerance, and no ROBZ-ALERT line
appears. "As intended" = the note's rule, not realism: the test does not judge whether a rule is good. Owner rule kept:
shell blast scaling is not changed by anything in this plan; the test only measures it.

### 1.1 Systems, where they live, and the note that says how they should work

| id  | system                          | implemented in (mod paths under resource\) | note (notes\)                   |
|-----|---------------------------------|--------------------------------------------|---------------------------------|
| S01 | AP penetration by shell type    | set/stuff/shell/*.ammo pen tables,         | robz-weapon-scales.md,          |
|     | and range (tables in game m,    | gun*.pattern,                              | robz-direct-gravity.md          |
|     | range scale)                    | properties/robz/range_scale*.inc,          |                                 |
|     |                                 | weapon.inc                                 |                                 |
| S02 | slope and overmatch (effective  | engine eGameEntityArmor.cpp:280-288;       | robz-slope-and-ricochet.md s1,  |
|     | thickness)                      | OvermatchDamping in gun*.pattern           | s4                              |
|     |                                 | (unchanged, "leave the slope alone")       |                                 |
| S03 | ricochet: chance, exit angle,   | set/material.set (steel, ground...),       | robz-slope-and-ricochet.md s3   |
|     | kept pen                        | gun*.pattern RicochetEnergyDamping +       | (N-182)                         |
|     |                                 | apcr/hvap/apds blocks                      |                                 |
| S04 | APCR / HVAP / APDS (kept pen    | shell ammo files, gun*.pattern "apcr"      | same, s3 and s4                 |
|     | 0.5 block)                      | blocks                                     |                                 |
| S05 | shell shatter (uncapped AP,     | set/interaction_entity/tank.inc            | open items T-41                 |
|     | main plates)                    | robz_shatter_roll, damage_process_pierce   |                                 |
| S06 | HEAT shells, rockets (no        | ammo tag no_ricochet; engine               | robz-slope-and-ricochet.md s2;  |
|     | ricochet, jet)                  | eDamageCumulative.cpp:32-52; human.inc     | spawners g03                    |
|     |                                 | "bazooka" branch                           |                                 |
| S07 | HE against armour (burst vs     | tank/safeties/safety_pool.inc,             | robz-damage-system-overview.md  |
|     | plate, hidden wear pool, bands  | safety_rungs.inc, safety_modules.inc,      | s2, s3                          |
|     | from r 0.15)                    | tank.inc blast_damage_contusion            |                                 |
| S08 | spaced plates, skirts, layered  | unit .def volumes (skirts 5 mm), mantlet   | open items T-11, T-27, T-47;    |
|     | mantlets                        | plates (T-27)                              | armour-split notes              |
| S09 | armour figures per plate (split | unit defs and .vol (T-11 to T-26, T-32,    | robz-armour-split-outlines.md,  |
|     | tanks)                          | T-37, T-43..T-48)                          | armorview                       |
|     |                                 | properties/robz/armor.inc, volumes.inc     |                                 |
| S10 | spall gate, crew kills behind   | tank.inc damage_process_pierce /           | overview s2 "Spall"; T-01, T-02 |
|     | armour                          | _bullet_hit, robz_spall_watch,             |                                 |
|     |                                 | properties/robz/crew.inc                   |                                 |
| S11 | gun hit, barrel, permanent gun  | robz_gun_bighit.inc,                       | robz-gun-permanent-loss.md s7   |
|     | loss                            | robz_gun_bighit_hits.inc, tank.inc mantlet | (N-240)                         |
|     |                                 | rows, cannon.inc gun rows                  |                                 |
| S12 | towed gun death and gun blast   | cannon.inc, robz_gun_wear.inc              | robz-gun-damage-volumes.md s6;  |
|     | wear pool                       |                                            | N-232, N-235                    |
| S13 | tracks, wheels, tyres, piece    | car.inc (tyres), robz_tear.inc, tank       | N-166; alerts "Tyre script"     |
|     | tear                            | volumes                                    |                                 |
| S14 | soldier bullet damage           | human.inc process_bullet_hit,              | N-197; robz-rifle-fire-         |
|     | randomizer                      | rand_damage(2), health_damage_pierce       | rates.md (classes)              |
|     |                                 | table, properties interaction.inc          |                                 |
| S15 | helmets (armoured head volume)  | human.inc head branch :342-366 (chance per | robz-gear-and-helmets.md (setup |
|     | body armour: no branch found    | class)                                     | only)                           |
|     | [I]                             |                                            |                                 |
| S16 | bleeding from hits (major,      | human.inc body_bleed, bleed_minor,         | N-186, N-224;                   |
|     | minor >10)                      | frag_wound                                 | robz-plan-bleeding-heal         |
| S17 | blast on men: steps             | human.inc blast_hit (dispatcher) ->        | robz-blast-units.md,            |
|     | 0.59/0.79/0.99,                 | blast_hit_main, frag_roll (player men      | robz-blast-redesign-spec        |
|     | health_damage_blast table, frag | only)                                      |                                 |
|     | zones                           |                                            |                                 |
| S18 | blast radius and energy by      | stuff layers {damage blastwave}, fg_*      | robz-blast-structure.md;        |
|     | calibre (scaling: measured,     | macros in properties/robz/weapon.inc       | spawner note g01                |
|     | never changed)                  |                                            |                                 |
| S19 | fragments as extra blast layers | stuff layers; dummy.inc carriers           | robz-shrapnel-design.md,        |
|     | / rings                         |                                            | robz-fragment-inputs.md         |
| S20 | canister (carrier, ring         | robz shrapnel canister sub-mod rounds,     | robz-canister-study.md (T-04,   |
|     | chances)                        | dummy.inc, human.inc canister_ring         | T-05)                           |
| S21 | fuzes: impact, APHE burster     | engine eBullet.cpp:879 (detonation         | robz-blast-redesign-spec.md s7; |
|     | after detonation thickness,     | thickness); stuff tags; shrapnel carriers; | robz-shrapnel-fuze-test.md      |
|     | shrapnel time fuze, air bursts  | tree bursts (decision 9)                   |                                 |
|     | in trees by chance only         |                                            |                                 |
| S22 | HE against soft vehicles and    | car.inc blast_hit,                         | robz-blast-units.md;            |
|     | open tops                       | tank/safeties/safety_open.inc, open-top    | N-141..N-150, T-51              |
|     |                                 | hole volumes                               |                                 |
| S23 | buildings, walls,               | construction/*.inc, fortify.inc, flora.inc | robz-blast-world.md; N-305,     |
|     | fortifications, trees           |                                            | N-308                           |
| S24 | mines (AP, AT)                  | explosive.inc, set/stuff/explosive         | spawners g10                    |
| S25 | hand grenades, AT grenades,     | grenade.inc, set/stuff/grenade             | robz-filler-audit-grenades.md;  |
|     | bundles                         |                                            | g07, g08                        |
| S26 | rifle grenades                  | set/stuff (rifle grenade ammo)             | g09; N-402, N-440               |
| S27 | bazooka, Panzerfaust, rocket    | set/stuff/bazooka,                         | robz-rocket-launchers.md s6     |
|     | launchers (tube walls, launcher | robz_rocket_launchers.inc                  | (N-241, N-242)                  |
|     | cook-off)                       |                                            |                                 |
| S28 | flame and molotov               | set/stuff/flame, human.inc _burn, tank.inc | g04, g07                        |
|     |                                 | flamer_tank                                |                                 |
| S29 | ammunition fire by hit place    | tank/safeties/safety_fire.inc              | robz-vehicle-load-gates.md;     |
|     | and load (no stowage-type       | robz_af_start, robz_loadgate.inc,          | robz-ammo-load-counts.md;       |
|     | factor), load gate, slow        | robz_cookoff.inc, _gen.inc, vehicle.inc    | N-219, N-178                    |
|     | cook-off, vehicle death blasts  | robz_nx_*                                  |                                 |
| S30 | fuel tank hits never start a    | car.inc block "car", pierce on volume fuel | N-157                           |
|     | fire (engine fires allowed)     | (rows out)                                 |                                 |
| S31 | small arms against armour and   | robz_sa_class.inc, tank.inc                | robz-small-arms-vs-armour.md    |
|     | soft vehicles (bullet branch,   | damage_process_bullet_hit, car.inc; 42     | s11                             |
|     | wear)                           | bullet pen tables (N-152)                  |                                 |
| S32 | collision and crush             | robz_crash.inc, moto.inc, crush rows       | N-111, N-120, N-134             |
|     |                                 | (N-134)                                    |                                 |
| S33 | named script alerts             | about 286 {con "ROBZ-ALERT ...} lines in   | robz-script-alerts.md s6        |
|     | (cross-cutting)                 | 22 .inc files (+138 in                     |                                 |
|     |                                 | robz_test_blast.inc)                       |                                 |

Karl (robz_karl.inc), auto smoke (robz_asv.inc) and smoke launchers are not blast or penetration systems; Karl gets
one smoke case in S07 only because its wear uses the real plates (N-238).

### 1.2 Measurable outcome and where the expected value comes from

| id  | measurable outcome                              | expected value source                           | kind       |
|-----|-------------------------------------------------|-------------------------------------------------|------------|
| S01 | pen value at the flown distance per shot (mm)   | armorsim `pen.penetrationAt` (mod tables)       | exact      |
| S02 | effective thickness and pass / fail per shot    | armorsim shot (mirror of ePenetration)          | exact      |
| S03 | bounce share of failed shots; pen kept after    | material.set table at the grazing angle;        | binomial   |
|     | bounce                                          | RicochetEnergyDamping row (slope note s3)       |            |
| S04 | as S01-S03 for the apcr blocks                  | same                                            | exact/bin. |
| S05 | shatter share of pierces on main plates, none   | shell_shatter value of the ammo; T-41           | binomial   |
|     | on small                                        |                                                 |            |
| S06 | HEAT: pass on line-of-sight thickness, never    | armorsim; ammo tags                             | exact      |
|     | bounces                                         |                                                 |            |
| S07 | wear steps, module breaks, kill after N HE hits | safetygen plan (bands per unit), rung table     | count      |
| S08 | skirt hit: no spall, shell goes on reduced      | armorsim plate order; spall gate rule           | exact      |
| S09 | thickness the engine used per plate (mm)        | armorsim table / armorview json per unit        | exact      |
| S10 | crew deaths per pierce / non-pierce by volume   | spall roll chances in tank.inc; T-01 list       | binomial   |
| S11 | gun broken / destroyed share after big hits     | robz-gun-permanent-loss.md s4 [E] chances       | binomial   |
| S12 | towed gun dead after k blasts of a class        | robz_gun_wear.inc steps (N-235), N-232 rule     | count      |
| S13 | track / wheel broken, tear events               | tear chances (N-166) [E]                        | binomial   |
| S14 | health loss per bullet hit (histogram)          | rand_damage rows of the round's class           | histogram  |
| S15 | head hit with helmet: death share by class      | human.inc :345-364 (e.g. rifle 0.95, pistol     | binomial   |
|     |                                                 | 0.7)                                            |            |
| S16 | bleeding start share per hit / per burst        | body_bleed chances, frag 0.45/0.37/0.30 x 0.22  | binomial   |
| S17 | kill share per distance ring around a burst     | blastscale calc (r_k, rings), blast-units s6    | binomial   |
| S18 | energy per target at distance (BLAST line)      | blastscale calc layers; engine linear ramp      | exact      |
|     |                                                 | GetDamageAt (edamageblastwave.cpp:262-270)      |            |
| S19 | ring kill share per distance                    | ringcalc / shrapnel design tables               | binomial   |
| S20 | deaths c / e / o per lane, none behind a wall   | test range README canister table (design C)     | binomial   |
| S21 | burst point vs plate (inside after thickness /  | ammo detonation thickness; armorsim events      | exact      |
|     | on it)                                          |                                                 |            |
| S22 | truck / halftrack / open-top crew outcome by    | blast-units cross-check table                   | exact/bin. |
|     | distance                                        |                                                 |            |
| S23 | world object break distance                     | blast-world distance table (s8)                 | exact      |
| S24 | mine kills the man / breaks the track           | stuff layers; blastscale                        | exact      |
| S25 | grenade kill rings; AT grenade vs top / rear    | blastscale; armorsim blast.js                   | bin./exact |
|     | plates                                          |                                                 |            |
| S26 | as S25 for rifle grenades                       | same                                            | bin./exact |
| S27 | launcher HEAT pass; tube break; tube cook-off   | armorsim; rocket-launchers note s2 [E]          | exact/bin. |
|     | if loaded                                       |                                                 |            |
| S28 | burn kills, fire start on open-top / engine     | flame stuff; flamer_tank_chance                 | binomial   |
| S29 | fire / explosion / burn-out share per rack hit  | load-gate table per def; safety_fire chance     | binomial   |
| S30 | zero fires started by fuel volume hits          | N-157 rule                                      | zero       |
| S31 | bullet pierce / no pierce on soft and light     | armorsim with the bullet tables (N-152)         | exact      |
|     | plates                                          |                                                 |            |
| S32 | part break / crush by speed and weight          | robz_crash.inc ladder (N-111 targets)           | exact/bin. |
| S33 | count of ROBZ-ALERT lines                       | must be 0 except listed trace alerts            | zero       |

"exact" = the engine path has no dice (penetration test, blast energy): one shot decides, the value must match to 1 %.
"binomial" = a script `rand`: pass if the observed share lies inside the 95 % band of the expected chance for N
(section 3.6). "count" = a step counter: pass if the step at which the state changes matches.

### 1.3 Open [T] rows of robz-open-items.md that become test cases

Read 2026-12-06; the generator re-reads the file at build time (any row added later joins its system).

| system      | rows                                                                                         |
|-------------|----------------------------------------------------------------------------------------------|
| S01-S04     | N-182 (ricochet build), N-148/N-152 (small-arms tables), T-36                                |
| S05         | T-41                                                                                         |
| S07         | T-07, T-08 (shell_maximum direct hits), N-238 (Karl, real plates)                            |
| S08, S09    | T-10 to T-27, T-30, T-32, T-37, T-43 to T-48, N-305/N-308 (wreck plates), N-311 (thin barrels)|
| S10         | T-01, T-02                                                                                   |
| S11, S12    | N-232, N-235, N-240, N-243                                                                   |
| S13         | N-166                                                                                        |
| S14-S16     | N-186, N-197, N-224                                                                          |
| S17-S19     | T-34, T-38, T-42, N-57, N-236 (spawners, their 10 game checks)                               |
| S20         | T-04, T-05, T-49, N-60, N-69                                                                 |
| S22         | N-141 to N-150, N-154, T-51                                                                  |
| S27         | T-08, N-241, N-242                                                                           |
| S28         | T-09 (AZh ampoule)                                                                           |
| S29         | N-158, N-161, N-162, N-176, N-178, N-219                                                     |
| S30         | N-157                                                                                        |
| S31         | T-50, N-152, N-154                                                                           |
| S32         | N-111, N-120, N-134                                                                          |
| S33         | T-03, T-06                                                                                   |

----------------------------------------------------------------------------------------------------------------------

## 2. Observation: what is reported today and what is missing

### 2.1 What the game writes today (as64 / as64_ed) [V, engine read by the subagent of this job]

| source                         | what reaches game.log                    | where (engine)                           |
|--------------------------------|------------------------------------------|------------------------------------------|
| `{con "..."}` in a script      | the fixed text only (no entity, no       | eIA_Generic.cpp:223-234                  |
|                                | value); always logged                    |                                          |
| mission action "con"           | the fixed text; a mission can say which  | game/helper/eCmd_con.cpp:7               |
|                                | case and target                          |                                          |
| `dbg_blast 1`                  | per blast: description; per target       | game/damage/edamageblastwave.cpp:72-75, |
|                                | volume: `BLAST[charge/inner-outer m]:    | 138-140, 354-365                         |
|                                | <entity>/<volume> (<energy>)             |                                          |
|                                | <thickness>-><remaining>`                |                                          |
| `dbg_health 1`                 | `HEALTH <name> : -<dmg> [<remaining>]`   | game/interaction/eIA_Actor.cpp:54,      |
|                                | per health loss                          | 194-197                                  |
| `dbg_interactionEvent 1` +     | `EVENT: <name>` and the command (bullet  | eInteractionEntityInfo.cpp:22-23,        |
| `dbg_interactionEventInfo 1`   | tags, volume, part, sender, data) - ONLY | 125-131, 331-361;                        |
|                                | for the inspected entity (editor         | eInteractionInfo.cpp:99-131              |
|                                | selection, else the player's selection)  |                                          |
| control pipe (`-control`)      | `control> <cmd>` per command; events     | gem/core/ControlPipe.cpp                 |
|                                | loaded, game_over...                     |                                          |
| ROBZ-ALERT lines               | one fixed line per unexpected branch     | mod scripts                              |
|                                | (S33)                                    |                                          |
| blast spawners (main mod)      | `ROBZ-TEST robz_test_blast_<name> fires: | robz_test_blast.inc                      |
|                                | <what>`                                  |                                          |
| `damage_report`                | on screen only, never in game.log        | eIA_Actor.cpp:970-992                    |
| `v_bulletPath`, armour and     | on screen only                           | eBullet.cpp:119; ui_*                    |
| health bars, dbg_componentView |                                          |                                          |
| `dbg_piercing`, `log_damage`   | NOTHING: registered, never written       | eGameEntityArmor.cpp:31;                 |
|                                |                                          | gem/core/eLogs.cpp:62                    |

Penetration (eBullet::HitVolume, eBullet.cpp:789-917; ePenetration, eGameEntityArmor.cpp:58-288) and ricochet
(eBullet::Update, eBullet.cpp:560-632) log nothing. Fragments are not simulated as bodies: "frag" is only extra
blastwave layers, and the mod's rings are dummy carriers (modweb damage/blast-model).

### 2.2 What a text-only observer is missing

| missing                                                         | systems hurt         |
|-----------------------------------------------------------------|----------------------|
| per shot: which plate was hit, angle, raw and effective         | S01-S06, S08, S09,   |
| thickness, pen at that distance, verdict (pass / no pass /      | S21, S27, S31        |
| ricochet / shatter), pen left after the plate                   |                      |
| a ricochet roll and its outcome                                 | S03, S04             |
| on a man: the volume hit (head / body / feet) with the damage   | S14, S15, S16        |
| blast: centre, distance to each target, energy before cover     | S17-S19, S22, S23    |
| (dbg_blast gives the energy after cover, no position, no        |                      |
| distance)                                                       |                      |
| who is who: dbg lines name the entity by its def / name, not by | all                  |
| the case; two equal targets in one mission are not told apart   |                      |
| script branch taken where no alert or con line exists           | S05, S10, S11, S29   |
| (shatter, spall seat, ammunition fire roll)                     |                      |
| part states without a death (broken / destroyed)                | S07, S11-S13         |

### 2.3 Instrument options, in order of preference

(a) DATA AND CONSOLE ONLY (no engine change). Test sub-mod holds only missions and a map; it overrides NO RobZ
script (the old range's copies of human.inc are why it cannot be reused for this test).
- Mission markers: each case writes `RZT <case> start`, `RZT <case> shot <k>`, `RZT <case> <target> dead` (a
  trigger per target on the `dead` state), `RZT <case> <target> part <name> broken|destroyed` (advanced selector,
  limits MIS-53/MIS-56), `RZT <case> end`. Sent with the mission "con" action.
- Pipe at start: `dbg_blast 1; dbg_health 1; con_file 1`.
- The 168 blast spawners of the main mod (robz-blast-test-spawners.md) set off real items with no gun: blasts at a
  known point and time, each with a `fires` line.
- Spawn cost: none. Engine cost: none. Can be run as soon as launch is allowed.
- Cannot see: anything in 2.2 row 1-3 (single-shot penetration, ricochet, hit volume on a man), blast distance
  (only by the known placement), a branch without a con line. Penetration can only be graded as "killed / part
  broken after N shots", which hides compensating errors.

(b) EXISTING DEBUG SWITCHES (no engine change). As (a), plus:
- `dbg_interactionEvent 1` + `dbg_interactionEventInfo 1`: full event list with bullet tags, volume, part and data
  value, but only for the inspected entity. In `-game` mode there is no editor selection [I]; the hand route of
  tools/armorsim/ingame (owner selects the target in the editor and fires by hand, `shot_N` markers, then
  `shottable.js compare`) works, but needs a person at the screen. Useful for a short manual spot check only.
- `g_component break|destroy|restore <part>` over the pipe (acts on the selected actors) to set up part states.
- Cannot see: the same as (a) in unattended runs; the event data carries no thickness, angle or pen value.

(c) NEW ENGINE INSTRUMENT on a local branch (test exe only, section 5). Recommended for the full run. One console
variable `dbg_hitReport` (int, default 0: off; 1: lines to the report file; 2: also to game.log). Lines go to a
separate file `<user dir>/log/hitreport.log` (opened by a plain IO stream like eLogFile, eConsoleWriter.cpp:178-186,
because eLog / DEFINE_LOG do not exist in the editor build: eLogCore.cpp:39-346 is #ifndef AS2_EDITOR). Each line
starts with the game time and a running number; one key=value list, so the compare tool needs no guessing.

| line    | emitted in                                   | fields (all in scope there [V])                        |
|---------|----------------------------------------------|--------------------------------------------------------|
| HIT     | eBullet::HitVolume, eBullet.cpp:789-917,     | shooter entity id + name (m_owner), weapon (m_weapon), |
|         | right after `penetration.Apply()` (:876);    | ammo tags (m_stuff), distance flown (m_distance),      |
|         | pen value saved before Apply (Apply          | launch point and hit point (game m), target id + name, |
|         | overwrites shot.energy, :143-169)            | volume tags, part, side, obliquity (ACos(cosine)),     |
|         |                                              | raw thickness (GetThickness), effective thickness      |
|         |                                              | (GetEffectiveThickness), pen at range, result          |
|         |                                              | (pierced / passed / broken / stopped), armorDamage,    |
|         |                                              | detonation (energy >= detonationThickness, :879)       |
| RICO    | eBullet::Update, eBullet.cpp:560-632 (the    | bullet id, surface (material), grazing angle, chance,  |
|         | material roll, :567-571)                     | roll result, speed and pen kept                        |
| BLAST2  | eEffectBlastwave::Start :134-212 (one line)  | centre (game m), charge, r0, r1, source stuff tags,    |
|         | and HitTarget :304-366 (one per volume),     | source player; per target: id, name, volume, part,     |
|         | next to the dbg_blast line                   | distance, energy before cover (power, computed in the  |
|         |                                              | Start loop :176-178), shield factor, energy after,     |
|         |                                              | thickness -> remaining                                 |
| HEALTH2 | eHealthDamage::Execute, eIA_Actor.cpp:133-230| entity id, name, damage, remaining, cover factor,      |
|         | (beside dbg_health)                          | the command's volume and stuff tags                    |

Size: one new file pair (game/debug/eHitReport.h/.cpp: cvar, file open, line writer, about 120 lines) and 4 call
sites (eBullet.cpp 2, edamageblastwave.cpp 2, eIA_Actor.cpp 1), about 60 lines; total about 180-220 lines in 5
files plus one line in as2.vcxproj [I]. It only reads values and writes text: no state change, no random draw, so
lockstep is untouched; off by default, and the exe never leaves the test folder.
Cannot see even with (c): a script `rand` roll itself (only its result: a death, a tag effect, a con line), and
tags set by scripts (shatter, spall marks) unless a branch has a con line. Those systems are graded by share.

Recommendation: start with (a) + (b) as the pilot (it needs no build and proves the scenario, the driver and the
markers); then (c) for the full run. Without (c), S01-S06, S08, S09, S14-S16, S21, S27 and S31 can only be graded
by end states, which the owner asked to go beyond ("see all the reports").

----------------------------------------------------------------------------------------------------------------------

## 3. The scenario

### 3.1 Where the files live

| what                     | path                                         | note                                       |
|--------------------------|----------------------------------------------|--------------------------------------------|
| test sub-mod (source)    | E:\RobZ Realism\robz pen blast test\ (NEW)   | mod.info Require RobZ and robz shrapnel    |
|                          | mod.info, resource/map/multi/robz_pbt/ (map  | canister; no set/ or properties/           |
|                          | + missions), cases/ (case list), README.md   |                                            |
| generator + compare tool | C:\dev\as64\src\tools\pbtest\ (NEW, own      | section 3.7                                |
|                          | test/run.sh)                                 |                                            |
| run output               | E:\arsenal-tmp\pbtest\<run id>\ (logs,       | scratch on the big drive                   |
|                          | report.json, tables)                         |                                            |
| results for the owner    | E:\RobZ                                      | written after a run                        |
|                          | Realism\notes\robz-blast-pen-test-results.md |                                            |

The engine loads mods only from `<game>\mods\`, Workshop folders and as64+ (gem/core/eMod.cpp:728-748) [V]; there is
no outside-mods overlay switch. So the run stages a COPY of the sub-mod into a test folder `mods\robz_pbt` (as
tools/edrun stages mods\edrun_test, edrun.js:68, 1285-1286) and removes it after; with the mirror route of section 5
that folder is in the mirror, not in the Steam install. It loads after the packed RobZ paks and the canister sub-mod
by the mod list of a separate profile (`-instance 2`, own options.set, game.log and port; eEngine.cpp:313-317), so
the owner's own profile and mod list are never touched.

### 3.2 Map

- One flat map, `multi/robz_pbt`, at least 1,200 x 1,200 game m, ground material "ground" (so ground ricochet uses the
  one table), no trees except one tree lane, made with the map tools (mow_map_clone of the edrun test map, or a flat
  height image) [I]. The old range map (single/robz_blast_test, about 400 x 330 game m in use) is too short for the
  penetration ranges; its layout (layout.tsv, rows V, W, X, soldier ladders, canister lanes) is copied as the plan
  for the blast area, not its files.
- Mission mode `combat`, fog off, every side its own player, sides enemies only in pairs (edrun isolation:
  `{Players {count 17} {diplomacy}}`), so nothing fires at a neighbour.

### 3.3 Lanes and placement

```
 north  +---------------------------------------------------------------------------------+
        |  BLAST AREA (y +300..+550)                                                      |
        |    B1..B6  burst points (spawner post or charge), each with a ring of targets:  |
        |            men standing and prone at 1, 2, 3, 4, 6, 8, 10, 12, 15, 20, 25, 30 m |
        |            on 4 rays (N, E, S, W); vehicles and world objects on their own rays |
        |            at the break distances of the notes, +-20 %                          |
        |    C1..C3  canister / shrapnel lanes (east, 0-150 m), wall lane                 |
        |---------------------------------------------------------------------------------|
        |  PEN AREA (y -550..+250): 8 lanes, 140 m apart                                  |
        |    shooter (gun or tank, held, hold fire until its order) at x = -500           |
        |    target (empty tank, AI side, crew held) at x = -500 + d, heading set so the  |
        |    named face looks at the shooter; side faces turned 90 deg; angle cases turn  |
        |    the target by 0 / 30 / 45 / 60 deg                                           |
        |    d = the ammo's table points in game m (read by the generator), capped by the |
        |    weapon's max aim range (edrun preflight checks it)                           |
 south  +---------------------------------------------------------------------------------+
```

- Every target and shooter has a unique mission name `c<case>_<role><n>` so that marker lines and report lines name
  the case. Vehicles start empty (limits MIS-39); a crew is boarded only where the case needs one (S10, S29).
- Soldiers: AI plain and player plain where a rule differs by side (frag zones are player men only: human.inc
  blast_hit_main `user_control`).

### 3.4 How one case runs

1. Start mark: mission `con "RZT <case> start"`, then `delay` 2 s (targets settle).
2. Fire: (pen) `actor_fire {attack enemies}` on the target, `once` or `reorder` per edrun keys; ammo box cut to the
   case's round (edrun `ammo` + `ammoBox`); (blast) the spawner post or a charge is placed and fires 5 s after start,
   or the gun fires `attack position` at the burst post.
3. Wait: a fixed time per shot (reload + flight + 2 s), then `con "RZT <case> shot <k>"`.
4. Record: triggers write `dead` and part lines as they happen; HIT / BLAST2 / HEALTH2 lines come from (c).
5. Fresh target: penetration cases that break the target use one target per shot (a row of 8-10 identical empty
   tanks on one lane, `once:true`), so every shot meets a whole plate; wear cases (S07, S12) keep one target.
6. End: `con "RZT <case> end"`; the whole mission ends by `game_over` after the last case (pipe event game_over).

### 3.5 Driving without a human

- Exe: the editor build `as64_ed.exe -game multi/robz_pbt:combat -instance 2 -control -nosound` loads and runs the
  mission straight away, no editor UI (eDP_Start.cpp:342-344) [V]; this is the edrun route, measured 15-25 s load.
- Pipe: `pipe_events all`, then `dbg_blast 1; dbg_health 1; dbg_hitReport 1` (the last only with exe (c)).
- Speed: mission `game_speed very_fast` (about 3.2x, limits TST-39) for blast and soldier cases; penetration and
  ricochet cases at normal speed, because `{Quant {speed 1/N}}` makes a longer physics step (TST-45) [T: one control
  batch at 1x and 3.2x must give the same per-shot verdicts before 3.2x is used for them].
- No clicks, no mow_game_drive (as64 has no click routes; it is driven by the pipe).
- Launch only through the MCP launch tools or tools/edrun with ARSENAL_ALLOW_LAUNCH=1 set by the owner
  (tools/mcp/lib/ctx.js:210-213). Never worked around.

### 3.6 Randomness and tolerance

- Exact systems (no dice): N = 3 shots per cell (to catch aim spread onto another plate); each shot is graded on its
  own HIT line against armorsim for the plate actually hit. Pass: effective thickness and pen within 1 %, verdict same.
- Binomial systems: N = 10 per cell by default; pass if the observed count k lies in the 95 % band of Binomial(N, p)
  for the expected p. A cell outside the band is rerun once with N = 30 before it is called a fail (one batch more).
- Ring kill shares (S17, S19, S20): N = 5 bursts x 4 rays = 20 men per ring per cell.
- A run is void (not failed) if a control case fails: Tiger II on T-34 at 300 game m (edrun control pair) and one
  he_075 spawner with men at 2 / 4 / 8 m.

### 3.7 From report file to pass / fail: tools/pbtest (new)

| command                                   | does                                                                |
|-------------------------------------------|---------------------------------------------------------------------|
| `pbtest plan --mod <RobZ> --cases <json>` | reads the case list, asks armorsim / blastscale / safetygen for the |
|  `--out <dir>`                            | expected values, writes expect.json and the case table (md)         |
| `pbtest build --out <dir>`                | writes the missions (combat0..N.mi) and the sub-mod files into the  |
|                                           | NEW sub-mod folder only (write: true needed)                        |
| `pbtest compare <dir> --log game.log`     | parses RZT, BLAST, HEALTH, HIT, RICO, BLAST2, HEALTH2, ROBZ-ALERT   |
|  `[--report hitreport.log]`               | lines; pass / fail per case and per system; results.md + json      |
| test/run.sh                               | seeded log fixtures (one per line kind, a wrong verdict, a missing  |
|                                           | marker, an alert) -> expected table; no game needed                 |

It reuses tools/edrun (staging, pipe, mission writer, preflight), tools/armorsim (pen.js, shot, blast.js),
tools/armorsim/ingame/shottable.js (prediction rows), tools/blastscale (calc) and tools/safetygen (plan). Per the
repo rules it gets an MCP entry and a line in the mow-robz skill when built.

### 3.8 Run time

Load 20 s per mission, 8 to 16 pairs per mission (edrun --per-game), about 3-5 game minutes per mission.
Estimate: pen area about 40 missions at 1x (about 2 h 20 min), blast area and the rest about 30 missions at 3.2x
(about 1 h 15 min), reruns of borderline cells about 25 min: about 4 h, split in 4 batches of about 1 h so a crash
loses at most one batch [I, first pilot measures it].

----------------------------------------------------------------------------------------------------------------------

## 4. Test matrix

### 4.1 How the sample is chosen

- Guns and rounds: one representative per calibre band and ammo kind that the mod has (AP/APC/APCBC, APCR/HVAP,
  HEAT, HE), taken from the slope note's check plates first (they already have hand-worked expected values), then
  the gun the spawner note names for the band. Widening later: the case list is data; `pbtest plan --widen <band>`
  adds every round of a band (same layers per band, so a band is a cheap step).
- Targets: the split-armour tanks (T-11 to T-26), because their plates were changed and are listed [T]; one light,
  one medium, one heavy per nation group, one open-top, one halftrack, one truck, one towed gun.
- Distances: each round at its first, middle and last pen-table point (game m), capped by aim range.

### 4.2 Cases

| sys   | cases (cells)                                                                 | N     | shots / bursts |
|-------|-------------------------------------------------------------------------------|-------|----------------|
| S01,  | the 19 check plates of robz-slope-and-ricochet.md s4 (T-34, Panther, Sherman, | 3     | 19 x 3 dist x 3|
| S02,  | Pz IV H, Tiger, KV-1 front / turret / side with 50 Pak 38, 57 ZiS-2, 75 KwK   |       | = 171          |
| S04   | 40, 75 M3, 76 M1, 76 F-34, 85 D-5T, 90 M3; APC and APCR rows) x 3 distances   |       |                |
| S02   | angle sweep: 75 Pak 40 APCBC on a 80 mm plate (Panther glacis) turned 0, 30,  | 3     | 15             |
|       | 45, 55, 60 deg (T/D about 1); overmatch: 122 D-25 on a 45 mm plate at 60 deg  |       |                |
| S03   | failed shots at grazing 30 / 35 / 45 deg (T-34 glacis vs 50 APC, Panther      | 30    | 120            |
|       | glacis vs 76 APCBC, vs 85 APCR, KV-1 vs 50 APC): bounce share 0.75 / 0.55 /   |       |                |
|       | 0.55 / 0.05; kept pen of the bounced shell on a second plate behind           |       |                |
| S03   | ground: shots into "ground" at fall angles 5 / 10 / 15 deg (bounce 0.8 / 0.45 | 30    | 90             |
|       | / 0.15)                                                                       |       |                |
| S05   | uncapped AP on body vs on a shield / skirt / track volume (2 units)           | 10    | 40             |
| S06   | 75 HEAT shell, bazooka M1, Panzerfaust 60, PIAT on 2 plates (flat, 55 deg)    | 3     | 24             |
| S07   | 75 HE on Panther front (r 0.3), 105 HE on Tiger II front (r 0.2), 150 HE on   | 1 tgt | 6 x 12 = 72    |
|       | Pz IV top, 203 HE (shell_maximum) on light tank, rocket shell_maximum, Karl:  | 12 hit|                |
|       | hits until dead; step of each module break and the kill                       |       |                |
| S08   | skirts (Panther G 5 mm) with 75 APCBC side; layered mantlet (Tiger) front     | 3     | 12             |
| S09   | each split tank (17 units of T-11..T-26): one shot per main plate at short    | 1-3   | about 200      |
|       | range with a gun that just pierces / just fails (thickness check of HIT line) |       |                |
| S10   | pierce on body / turret / engine / mantlet vs gun / track / wheel / skirt;    | 10    | 80             |
|       | crew aboard; crew deaths per hit                                              |       |                |
| S11   | AP and 150 HE direct hits on a towed gun's gun volume and a tank mantlet; gun | 10    | 40             |
|       | broken / destroyed share (R >= S + 2 rule)                                    |       |                |
| S12   | rep_he075 / rep_he105 spawners (g16) next to a towed gun class g0..g4; the    | 1 tgt | 5 x 8 = 40     |
|       | burst number at which it dies; AP on wheel does nothing                       |       |                |
| S13   | tracks / wheels / tyres: 37 AP and 12.7 mm on a track, a truck tyre; tear     | 10    | 40             |
| S14   | rifle 7.92, SMG, pistol, MG 7.62, HMG on men at 50 game m: health loss per hit| 50 hit| 250            |
| S15   | same weapons: head hits with helmet; death share by class                     | from  | (inside S14)   |
|       |                                                                               | S14   |                |
| S16   | bleeding: from S14 body hits, and frag zones (player men at 0.1-0.59 energy)  | -     | (inside)       |
| S17,  | spawners he_037, he_050, he_075, he_088, he_105, he_122, he_150, he_203,      | 5     | 12 x 5 = 60    |
| S18   | mortar 81 and 120, M24 grenade, F1 grenade; men on 4 rays, standing and prone |       |                |
| S19   | 2 rings rounds with fragment layers (75, 105) at the ring distances           | 5     | 10             |
| S20   | canister 37 / 45 / 76 (lanes c25, c50, c100, wall) and 2 shrapnel carriers    | 10    | 70             |
| S21   | APHE (75 Pzgr 39) into a 30 mm and an 80 mm plate: burst inside vs on plate;  | 3     | 18             |
|       | shrapnel time fuze burst point; 150 HE into a tree lane: burst in trees share | 20    | (tree: 20)     |
| S22   | 75 / 105 / 150 HE at 1, 3, 6 m from a truck, a Sd.Kfz. 251, a Universal       | 2     | 3 x 4 x 3 x 2  |
|       | Carrier, an open-top SPG with crew                                            |       | = 72           |
| S23   | he_075, he_105, he_150, he_203, satchel next to the world row (fence, sandbag,| 1     | 5 x 2 = 10     |
|       | brick, concrete, house, trench, hedgehog, barrels) at 2 distances (break      |       |                |
|       | distance +-20 %)                                                              |       |                |
| S24   | AP mine (S-mine) with a man walking over; AT mine under a truck and a tank    | 5     | 15             |
|       | driven over; spawner g10 for the blast alone                                  |       |                |
| S25   | g07 (7 hand grenades, molotov) with men; g08 (6 AT grenades) on top / rear    | 3     | 39             |
|       | plates of a light and a medium tank                                           |       |                |
| S26   | g09 rifle grenades (3 nations) with men and a light car                       | 3     | 9              |
| S27   | bazooka / Panzerfaust / Panzerschreck on tank and on a loaded rocket launcher | 5     | 30             |
|       | tube (tube break, cook-off if loaded)                                         |       |                |
| S28   | flamethrower man on men and an open-top; flame tank; molotov on a tank deck   | 5     | 20             |
| S29   | AP pierce on the ammunition rack zone of Pz IV H, T-34/85, Sherman, KV-2 (one | 20    | 80             |
|       | fresh tank per shot); 4 load levels of one tank; vehicle death blasts g14     | +1    | (+9 spawners)  |
| S30   | 12.7 mm, 20 mm and 37 AP on the fuel volume of a truck, a halftrack, a        | 20    | 60             |
|       | car; count fires started by fuel (expect 0), engine fires allowed             |       |                |
| S31   | rifle, AP rifle, HMG, AT rifle on soft / light plates (truck, 251, 222) at    | 10    | 120            |
|       | 3 ranges (game 46.7, 95, 160 m; 0 mm from 165)                                |       |                |
| S32   | tank over a car, a fence, a hedgehog; car into a wall at 20 / 40 / 60 km/h;   | 3     | 30             |
|       | motorcycles head-on (edrun move rung)                                         |       |                |
| S33   | every run: count ROBZ-ALERT lines; spawner alerts robz_test_*                 | -     | -              |

Total: about 190 cells, about 2,300 shots, bursts and moves. Widening to all rounds of a band adds about 60 % [I].

----------------------------------------------------------------------------------------------------------------------

## 5. Engine branch plan (option c; NOT allowed yet, described for the owner's decision)

### 5.1 Where the code is

- C:\dev\as64\src is the tools and docs repo with a source copy; it has no project and is NOT branched for this
  (its working tree on gui-range-scale holds many uncommitted tool changes; nothing here touches it).
- The buildable engine is the upstream clone C:\dev\as64\run\upstream\as2 (as2.sln, as2.vcxproj, build.py; partial
  clone with no checked-out files) [V by the subagent; modweb porting/build-as64.md].
- The installed as64 / as64_ed are commit 58826db6, older than the source copy; a test exe must be built from that
  commit plus the instrument patch, or the data and save formats may not match (build-as64.md) [V].

### 5.2 Branch and worktree (when allowed)

| step | command (shown, not run)                                                                              |
|------|-------------------------------------------------------------------------------------------------------|
| 1    | `git -C C:\dev\as64\run\upstream\as2 worktree add E:\as64-test\as2 -b robz-test-instruments 58826db6` |
| 2    | write the patch (section 2.3 c) in E:\as64-test\as2 only; commit locally on robz-test-instruments     |
| 3    | `MSBuild as2.vcxproj /p:Configuration=EditorRelease /p:Platform=x64 /p:AS2Dev=true`                   |
|      | (as64_ed.exe; GameRelease the same way only if an MP-side check is wanted later)                      |
| 4    | output: E:\as64-test\as2\build\msbuild\x64\EditorRelease\as64_ed.exe (+ .pdb)                         |

- The partial clone fetches the blobs of 58826db6 on checkout (network) [I]; the first vcpkg build clones and stops,
  the second installs boost, fmt, simdutf (build-as64.md) [V]. Time: not measured; estimate 30-60 min for the first
  build, a few minutes for a rebuild after the patch [I].
- Upstream warning: its worktrees junction bin\ and artifacts\; remove the junctions before `git worktree remove`,
  or the targets are emptied [V upstream CLAUDE.md].
- Never pushed; branch and worktree stay local.

### 5.3 Keeping the test exe apart from the owner's game

Preferred (mirror): E:\as64-test\game\ = a folder of directory junctions to the install's data folders and paks
(read only, nothing copied or changed in the install), its own empty `mods\` holding copies of the packed RobZ paks,
the canister sub-mod and robz_pbt, and the test exe renamed `as64_ed_pbt.exe` (edrun runs any renamed exe as as64).
`-instance 2` gives it its own user dir, profile and game.log. [T: that the exe starts from a mirror folder, Steam
start needs, steam_appid.txt; tested once with the INSTALLED as64_ed.exe copied in before the test exe is used.]
Fallback (only with the owner's yes): the renamed test exe beside the installed ones, removed after the run. The
installed as64.exe / as64_ed.exe are never replaced.

### 5.4 Multiplayer and what is NOT changed

- The instrument reads and writes text only; no random draw, no state change; `dbg_hitReport` is 0 by default, so
  even a build with it plays like the original; the test exe is never given to players and never put in a release.
- Not changed: penetration, ricochet, blast or damage maths, any console default, any data format, the mod, the
  RobZ rule "no AS64 engine changes for gameplay". The branch is for test instruments only.

----------------------------------------------------------------------------------------------------------------------

## 6. Steps in order

| # | step                                       | needs from the owner                       | out                    |
|---|--------------------------------------------|--------------------------------------------|------------------------|
| 1 | owner reads this plan, answers section 7   | the answers                                | -                      |
| 2 | tools job: tools/pbtest (plan, build,      | none beyond "go" (tools repo only, no game | tool + expected tables |
|   | compare, own test), case list,             | file, no launch)                           |                        |
|   | expect.json; sub-mod "robz pen blast test" |                                            |                        |
|   | written by pbtest build into E:\RobZ       |                                            |                        |
|   | Realism (new folder only)                  |                                            |                        |
| 3 | coordinator packs the current loose tree   | allowed ("you can deploy")                 | game copy = HEAD       |
|   | into the game copy (packer --package, 7    |                                            |                        |
|   | role paks; game copy = HEAD of the repo)   |                                            |                        |
| 4 | stage robz_pbt and set the instance-2 mod  | launch permission: ARSENAL_ALLOW_LAUNCH=1  | pilot report           |
|   | list (RobZ, canister sub-mod, robz_pbt);   |                                            |                        |
|   | PILOT with the INSTALLED as64_ed -game,    |                                            |                        |
|   | option (a)+(b): 2 control missions + 1     |                                            |                        |
|   | batch of blast cases                       |                                            |                        |
| 5 | engine worktree, patch, build (section 5)  | "build allowed"                            | test exe               |
| 6 | mirror folder check with the installed     | launch permission                          | -                      |
|   | exe, then the test exe                     |                                            |                        |
| 7 | full run, 4 batches; compare after each    | launch permission (one per session)        | results                |
| 8 | results note + open items rows; fixes go   | decisions on each fail                     | note                   |
|   | to normal jobs                             |                                            |                        |

Each launch does: start one as64_ed process with `-game multi/robz_pbt:combat -instance 2 -control -nosound` (no
editor window work, no MP, no Steam lobby), send the dbg commands over the pipe, wait for game_over or the batch time
cap, close it; restore the instance-2 options.set from its snapshot. At most 2 processes (game + tool).

A later mod fix reaches the game for a re-test by either: re-pack of only the changed role pak (packer --package,
the normal deploy), or a loose overlay test mod `robz_pbt_fix` holding only the changed files, loaded after RobZ and
before robz_pbt, removed after the re-test (never loose files beside the RobZ paks). Re-run only the cases of the
system the fix touched (`pbtest build --only S29`).

Risks:
- Aim spread puts a shot on a plate other than the named one: graded per plate by the HIT line; without (c) such a
  shot is lost, so (a) needs more shots.
- AI that will not fire (fixed-mount yaw limits, too close, empty vehicles as targets): edrun preflight and `rear`,
  `sx`, `face` keys; limits PORT-150, TST-46, TST-70.
- 3.2x speed changing ballistic results: the control batch at 1x first (3.5).
- RobZ-only breeds and rounds need RobZ loaded first; canister and shrapnel need the canister sub-mod.
- Burning wrecks and debris spoil later cases in a lane: one case per lane per mission, fresh mission per batch.
- The mirror folder may not start (5.3): fallback needs the owner's yes.
- A crash: tools/mcp mow_game_crash reads the dump; the batch is rerun without the faulting case.

Reported back after each batch (text only): pass / fail table per system and per case (expected, seen, tolerance,
N); every failed cell with its HIT / BLAST2 lines; ROBZ-ALERT lines with counts; game.log errors (parse, missing
entity, script); run time and void batches. Screenshots (mow_game_shot) only if a case cannot be read from text.

----------------------------------------------------------------------------------------------------------------------

## 7. Open questions for the owner (with the recommended answer)

1. Engine instrument: may a local branch of the upstream as2 repo be built into a test-only editor exe with the HIT /
   RICO / BLAST2 / HEALTH2 report (section 2.3 c, about 200 lines, off by default, never shipped)?
   Recommended: yes, after the data-only pilot (step 4) has run; without it single-shot penetration is not visible.
2. Where the test exe runs: a mirror folder on E: with junctions to the install (nothing written to the install), or
   the renamed exe beside the installed ones for the run? Recommended: the mirror folder; the install folder only
   if the mirror will not start.
3. Sample size: N = 3 for exact cells and N = 10 for chance cells, with a rerun at N = 30 on a borderline cell (about
   4 h), or N = 20 everywhere (about 7 h)? Recommended: the first (borderline reruns catch the noise).

## 8. State 2026-12-06

What changed against the plan above, after the pilot and two smoke runs of the test exe on instance 2.

### 8.1 Test exe commands (as64_ed.exe test build, specs: hitreport-format.md rev 4, rzt-commands.md)
- Shots are now fired by pipe commands, not by mission orders. Per shot the runner sends
  rzt_view (the local side becomes the target's player, so the damage popups draw), rzt_status, rzt_fire
  (the weapon's own fire path) or rzt_shoot (a round made at a point), then waits for FIRE fired, HIT, the
  delayed STATUS and takes a picture (rzt_shot) at the end of the hold.
- Missions only place, crew, hold and load the units; "RZT <case> ready" tells the runner to start.
- The old mission-order path stays as a switch: pbtest build --drive mission.
- hitreport.log (rev 4) gives per round: HIT, every script event, action (with its source text), condition,
  delay, popup text, tags, part change, and STATUS with health, parts, crew, fires, burning, timers,
  inventory, disabled volumes and gun angles.

### 8.2 Why the editor AI did not fire
- The editor loads -game <mission> without starting it: the vehicle and soldier AI only engage while the game
  is running (eVehicleBrain, eHumanBrain gated on IsGameRunning). rzt_start starts it; rzt_fire does not need it.
- Second cause: a weapon fires only with its gunner seat taken. Empty vehicles never fire.

### 8.3 Crewed units
- Shooters and targets are crewed by the nation's crew breed read from the unit's buy card
  (breed1/breed2, crew1/crew2), not one breed for all. Seated by board orders at mission start [V smoke 4:
  aboard=4, all seats alive]. rzt_crew is the runner's fallback when FIRE says the gunner seat is empty.

### 8.4 Effect cases first
- Batch 1 = the controls plus the 1.31 script effect cases (spall, engine fire, ammunition fire, tyre,
  burst inside, fire bottle inside, bleeding, auto smoke ...), each with the popup text it must (or must not)
  show, the handlers and tags. Plain pen and blast cases move to later batches.
- Not expressed yet: E11 (evacuated vehicle fire), E31 (infantry auto smoke button), E35 (Karl / Thor),
  E28 shredded tyre (needs driving). S32 drive-over cases are not built.
- E29 (bleeding on a man) is now built: a man as the lane target, shot by rzt_shoot.

### 8.5 Distances and aim
- Map scale: 20 map units = 1 m (engine g_unitsPerMeter 20) [V]. The control case had used 15 m (300 map
  units of the old control pair taken as the distance); now 100 m. Other cases keep their own distances.
- Case aim words (body, turret, mantlet ...) are mapped per model to its real volume names (body1, gun ...),
  because rzt_fire refused "vol=body" on the T-34 [V smoke 4].

### 8.6 Speed
- Game speed is set per run (--ratio, rzt_speed); report delays are game time and scale with it. Pictures
  are best at speed 1.

### 8.7 Proven and not proven
- Proven [V]: the test exe loads RobZ 1.31 data cleanly; pipe commands work; crews take their seats;
  STATUS and SCRIPT lines are written; rzt_shot pictures show the interface from the target's side.
- Not proven [T]: no round has yet been fired by rzt_fire (first try: wrong volume name; second: aim
  timeout at 15 m); the rzt_shot crash in the screen encoder (engine job fixing); no effect case graded yet.

## 9. State after round 3 (2026-12-06)

- Batch 1 graded on test exe rev 9d: run3c PASS 17, FAIL 1, OBSERVE 3; run3d PASS 9, FAIL 1, OBSERVE 3; run3f
  PASS 8, FAIL 0, OBSERVE 1. Per effect table, pictures and open items: notes/robz-blast-pen-test-results.md.
- The one FAIL left is mod data: S33 alert robz_mantlet_gun_turret_tag. The def blocks {tags "-turret
  mantlet_gun"} are one string, and the engine drops a "-" word inside one string (eTags.cpp:77-128), so 169
  mantlet volumes keep the turret tag. Fix proposed, not applied (E:\arsenal-tmp\wave23\r3notes.records.md).
- Test faults fixed in round 3: camera hold for readable popups, picture on the E32 script line, ammo LoadNow,
  rzt_bail / rzt_part, handler name match, 15 deg aim margin, 8 men per S17 ring, E24 / E25 set-ups, Pak 40
  APCBC for E01, 25 s E28 window, E32-003 target with launchers (pbround3.records.md).
- E29 and E30 DROPPED (owner 2026-12-06: "Bleeding works it can be dropped").
- Still open: E32-003 random bail, E25-001, E21-002 (after the launcher change), S13-001 grader, popups over
  4 per shot, E22 robz_gw_ko, batches 2-4 (open items N-520 to N-528).
- The 2026-12-06 script changes (launcher cook-off by pierce, player auto smoke off, no tank hop, light tank
  duplicate row off) are not in the game copy tested; their cases are listed in the results, section 7.

## 10. Mantlet plates and mantlet gun group (2026-12-06, job mantletplate)

Owner 2026-12-06: "Just piercing the mantlet should only damage the gun. It has to go inside what would be the
actual turret to damage the turret". BALANCE.md 0zzzzzzzP, open items N-535 to N-539. None of it has run [T].
Set-up: AP round (Pak 40 APCBC or a 76 mm AP) at the mantlet front from 100 m, gun at rest; 10 shots a case.

| case  | target and aim                         | must                              | must not                        |
|-------|----------------------------------------|-----------------------------------|---------------------------------|
| MP-01 | pz4f mantlet, round pierces the        | gun break or nothing; Penetration | turret count, turret break, ammo|
|       | mantlet only (was decision 3.1 turret) | on the mantlet line               | fire, crew hit, spall rows      |
| MP-02 | mk4 (Churchill) mantlet, round goes on | turret rows: turret count, crew   | robz_mantlet_plate_no_turret; a |
|       | through plate_mantlet                  | hit or ammo fire chance           | shatter roll on plate_mantlet   |
| MP-03 | mk4 mantlet, low pen round that stops  | gun rows only                     | turret rows                     |
|       | in the mantlet                         |                                   |                                 |
| MP-04 | ostwind mantlet (7 mm), rifle round    | may reach the plate: turret       | log "Incorrect thickness" for   |
|       |                                        | bullet rows (N-539, expected)     | plate_mantlet                   |
| MP-05 | m4a3_75 mantlet (also tagged gun)      | one gun roll (gun_hit) per pierce | the mantlet gun break row too   |
| MP-06 | su122 mantlet2, pierce                 | gun rows only                     | turret rows                     |
| MP-07 | hitreport LIST mk4, ostwind, staghound | plate_mantlet tags turret and     | -                               |
|       |                                        | mantlet_plate, 0.1 mm every side  |                                 |
| MP-08 | every run with robz shrapnel canister  | 0 robz_mantlet_gun_turret_tag     | robz_mantlet_plate_no_turret on |
|       | on (after gen_copies.js, N-537)        |                                   | m3grant                         |
| MP-09 | ju-52 engine volume, LIST              | engine tags engine, inflammable   | body tag on the engine volume   |

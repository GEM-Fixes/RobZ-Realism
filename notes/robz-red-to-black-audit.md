# RobZ Realism: red to black audit (every part, every means of damage)

| item        | value                                                                                            |
|-------------|--------------------------------------------------------------------------------------------------|
| date        | 2026-12-10                                                                                       |
| owner order | "batch make sure all components can transition from red damaged to black destroyed by all means" |
| owner order | "torn off components should always be black" (2026-12-10, section 12)                             |
| status      | audit and prepared fix, nothing applied, not run in the game                                     |
| fix         | E:\arsenal-tmp\wave26\redblack\apply.js + robz_redblack.inc (36 edits in 9 files, 1 new file)    |
| tested      | on a copy of set/ only (E:\arsenal-tmp\wave26\redblack\copy), ialint, sdllint, iasim probes      |

Tags: [V] read in a file or the engine source, [I] inferred, [E] estimate, [T] needs a game run.

## 1. State model (engine lines)

- Three states: 0 work (white), 1 broken (red "190 35 35"), 2 destroyed (black "80 80 80").
  eVehiclePart.h:41-42, eActorComponent.cpp:40-45, set/interface.set:26-31 [V].
- The picture draws black for state 2, or for state 1 on a part with no RepairTime (eGC_PanelVehicle.cpp:36-39,
  80-84) [V]. A part needs `<structure>/<first tag>.mtl` to show at all (eActorComponent.cpp:63-82) [V].
- SetDamage (eActorComponent.cpp:152-165): work to destroyed passes through broken; same state = nothing.
  ChangeDamage (:167-197) sends `break` for any non-zero state, `repair` for 0 [V].
- The engine never destroys a part. Bullets and blasts only BREAK a working part (eBullet.cpp:974-983,
  edamageblastwave.cpp:349-357); one blast hits each part once (edamageblastwave.cpp:305-316) [V].
- BreakArmor (eGameEntityArmor.cpp:488-501): wear over an undamaged part sends `break_armor`, over a part already
  broken or destroyed `break_armor_again` (sender "pierce" or "blast") [V]. A worn-out spot (integrity 0) sends it
  again on every later hit over threshold (eGameEntityWound.cpp:154-166, 367-382) [V]. Pierce durability 99999
  (tank body, turret, turret_drive) means pierce never wears there [V].
- Scripts: `{components "X" destroy}` works from broken; `break` on a damaged part is a no-op
  (eIA_Actor.cpp:802-827, 879-906) [V]. Conditions work / broken / destroyed: no tags = the part of the hit;
  tags + count = at least count parts; tags alone = all parts (eIA_If.cpp:830-892) [V].
- Repair: only broken, not critical, RepairTime > 0 (eRepair.cpp:862) [V].

So black comes only from a script. A red part stays red for good when every script path that could destroy it is
guarded by `{if work "X"}` and no `break_armor_again` handler reacts to it. That is the dead end counted below.

## 2. Means of damage

| means                          | engine event / script entry          | what it did to a red part before         |
|--------------------------------|--------------------------------------|------------------------------------------|
| AP / shell pierce              | pierce rows (damage_process_pierce)  | most rows `if work`: nothing             |
| bullet or shell hit, no pierce | bullet_hit rows (tank.inc:1590-1683) | `if work`: nothing                       |
| armour worn again (pierce)     | break_armor_again, name "pierce"     | nothing for any part                     |
| armour worn again (blast)      | break_armor_again, name "blast"      | body only (mp_destroy / blast_body)      |
| blast on a part (blast_hit)    | blast_hit rows, wear pools           | pools: knock-out paths only              |
| wear pool module rolls         | safety_modules.inc robz_mod_*        | engine `if work`: nothing                |
| gun big hit                    | robz_gun_bighit.inc                  | barrel `if work`: nothing                |
| fire (engine fire)             | safety_fire.inc robz_fire_engine     | never touched the engine part            |
| burn-out, explosion, overload  | vehicle.inc break_all                | all black (OK)                           |
| crash / crush                  | robz_crash.inc, vehicle.inc contact  | crush band destroys (OK), lower bands no |
| firing a broken breech         | gsd.inc gun_breech_fire              | destroys (OK)                            |
| wheel blast (flat band)        | robz_tear.inc robz_tear_flat         | `if work`: nothing                       |

## 3. Matrix: can a red part go black? (before -> after the prepared fix)

Cells: yes, no, script (only by a scripted end path: knock-out, burn-out, explosion), flag (by a flag path only),
row (only for round classes whose row value is above 0). Tank = tank, medium tank, heavy tank, armoured car (tank
tag); car = car, truck; gun = towed gun (cannon.inc).

| part (tank)      | pierce row      | hit row       | wear again pierce  | wear again blast  | fire     | end paths  |
|------------------|-----------------|---------------|--------------------|-------------------|----------|------------|
| engine           | no -> yes 0.3*r | no -> yes 0.3 | no -> yes 0.5      | no -> yes 0.5     | no ->0.5 | script     |
| trackleft/right  | no -> yes 0.5   | -             | no -> yes 0.5      | no -> yes 0.5     | -        | script     |
| transmission     | no -> yes 0.5   | -             | no -> yes 0.5      | no -> yes 0.5     | -        | script     |
| turret           | row -> yes 0.3  | row           | never (99999)      | no -> yes 0.3     | -        | script     |
| gun              | no -> yes 0.2   | rows are 0    | no -> yes 0.2      | no -> yes 0.2     | -        | script     |
| gun (mantlet)    | flag -> yes 0.1 | -             | as gun             | as gun            | -        | script     |
| gun_breech       | no -> yes 0.3   | -             | no -> yes 0.3 [I]  | no -> yes 0.3 [I] | -        | yes (fire) |
| turret_drive     | flag            | -             | never (99999)      | flag              | -        | script     |
| vertical_drive   | flag            | -             | -                  | -                 | -        | script     |
| body             | row             | row           | never (99999)      | yes (mp_destroy)  | script   | yes        |
| wheel (arm. car) | -               | -             | no -> yes 0.5 tear | no -> yes 0.5     | -        | script     |

| part (car, gun) | pierce row      | wear again pierce  | wear again blast   | flat band blast | end paths |
|-----------------|-----------------|--------------------|--------------------|-----------------|-----------|
| car engine      | no (break only) | no -> yes 0.5      | yes (blast_body)   | -               | script    |
| car cabin       | no              | no -> yes 0.5      | yes (blast_body)   | -               | script    |
| car bodyback    | no              | no -> yes 0.5      | yes (blast_body)   | -               | script    |
| car body        | no              | no (by design)     | yes (blast_body)   | -               | script    |
| car fuel        | already black   | -                  | -                  | -               | -         |
| car wheel       | flat            | no -> yes 0.5 tear | no -> yes 0.5 tear | no -> yes 0.5   | script    |
| gun barrel      | tag -> yes 0.5  | no -> yes 0.2      | no -> yes 0.2      | -               | script    |
| gun turret      | -               | no -> yes 0.3      | blast: explosion   | -               | script    |
| gun body        | -               | no (by design)     | blast: explosion   | -               | script    |
| gun wheel       | -               | no -> yes 0.5 tear | no -> yes 0.5 tear | -               | script    |

r = the row value of the round class (pierce_engine__engine_brake).

## 4. Dead ends found (sites), by part

| part         | sites | where (file:line, as found)                                                                 |
|--------------|-------|---------------------------------------------------------------------------------------------|
| gun          | 10    | tank.inc:717 729 741 834 860; gsd.inc:254 259; robz_gun_bighit.inc:138;                     |
|              |       | cannon.inc:103 138                                                                          |
| track        | 6     | gsd.inc:274 279 288 293 301 306 (track_hit)                                                 |
| engine       | 5     | tank.inc:889 1595 1612; safety_modules.inc:138; safety_fire.inc:670 (fire never touched it) |
| gun_breech   | 3     | tank.inc:441 449 680                                                                        |
| turret       | 3     | tank.inc:723 735 747 (plain break, a no-op on a red turret)                                 |
| transmission | 1     | gsd.inc:390 (if work), flag transmission_destroyed can come late                            |
| wheel        | 1     | robz_tear.inc:166 (robz_tear_flat if work)                                                  |
| wear again   | 3     | gsd.inc:1678, car.inc:198, cannon.inc:339: no reaction for any part                         |
|              |       | except blast on body volumes                                                                |
| total        | 32    | 29 row sites + 3 handlers                                                                   |

Not changed (row values 0, so never run): tank.inc bullet_hit gun rows :1625-1676 (hit_turret_front__gun_brake 0
in all rows), engine row hit_engine__engine_brake 0 in all 26 rows (edited anyway, :1612, harmless).

## 5. Prepared changes (file:line as found -> new)

All in set/interaction_entity/ (gsd.inc = tank/general_scripts_defines.inc, safety_*.inc in tank/safeties/).
Each change carries a dated comment with the owner order and a "Was:" line.

| file:line               | old                                    | new                                         |
|-------------------------|----------------------------------------|---------------------------------------------|
| entity.set:15           | -                                      | include robz_redblack.inc (before bighit)   |
| robz_redblack.inc (new) | -                                      | defines robz_rb, robz_rb_cur, robz_rb_again |
| tank.inc:441 449 680    | if work breech: break                  | else broken: robz_rb gun_breech 0.3         |
| tank.inc:717 729 741    | if work gun: break                     | else broken: robz_rb gun 0.2                |
| tank.inc:723 735 747    | components turret break                | red: robz_rb turret 0.3, else break         |
| tank.inc:834 860        | if work gun: break (mantlet, mantlet1) | else broken: robz_rb gun 0.1                |
| tank.inc:889            | if work engine: destroy                | not destroyed engine 1: destroy             |
| tank.inc:1595 1612      | if work engine: break                  | else broken: robz_rb engine 0.3             |
| gsd.inc:254             | if work gun: destroy (big hit)         | not destroyed gun 1: destroy                |
| gsd.inc:259             | if work gun: break                     | else broken: robz_rb gun 0.2                |
| gsd.inc:274-306 (6)     | if work track: break                   | else broken: robz_rb track 0.5              |
| gsd.inc:415             | if work transmission (no else)         | else broken: flag: destroy + alert,         |
|                         |                                        | else robz_rb transmission 0.5               |
| gsd.inc:1678            | wear again: body, explosive            | ("robz_rb_again") first                     |
| safety_modules.inc:138  | if work engine (module roll)           | if not destroyed engine 1                   |
| safety_fire.inc:670     | fire put out: nothing on the part      | if broken engine: robz_rb engine 0.5        |
| robz_gun_bighit.inc:138 | if work gun (late barrel roll)         | if not destroyed gun 1                      |
| cannon.inc:101-103      | rgb_d destroy, else break              | else broken: robz_rb gun 0.5, else break    |
| cannon.inc:138          | components gun break                   | if broken: robz_rb gun 0.5, else break      |
| cannon.inc:339          | wear again: do_armor_break             | ("robz_rb_again") first                     |
| car.inc:198             | wear again: blast on body vols         | ("robz_rb_again") first                     |
| robz_tear.inc:166       | if work wheel: break                   | else broken: 0.5 tear_wheel                 |

robz_rb_again (wear again on a part already damaged): engine 0.5, tracks 0.5, transmission 0.5, turret 0.3,
gun_breech 0.3, gun 0.2, cabin 0.5, bodyback 0.5, wheel 0.5 tear_wheel. Body, fuel, inner parts: nothing.
robz_rb does nothing while any part of that tag still works, so a unit with two parts of one tag never loses its
working one through this rule.

Owner rules kept: no working part is destroyed more easily (every new roll needs the part red first; the probes
below show the same rates on working parts); no blast value, plate or range changed; no engine change; canister
sub-mod not touched; wrecks unchanged (mp_destroy and the end paths untouched); fuel never starts a fire; tracks:
the pierce rows are track_hit (direct hits on the track volume), and wear again on a track comes from the track
area thresholds (blast value %track_d, threshold %track_b), the existing massive-shell gate.

## 6. Picks and alternatives

| pick (mine)                                          | alternatives (one line)                                 |
|------------------------------------------------------|---------------------------------------------------------|
| red hit: engine, tracks, transmission 0.5;           | 1.0 (next hit black); 0.25 all; the row figure          |
| turret, breech 0.3; gun 0.2 (mantlet 0.1, towed 0.5) | of the round; a two-hit counter tag                     |
| a red gun hit again can go black without the         | keep the gun tag-only (gun-permanent-loss note:         |
| big hit tag (repairable while only red)              | repairable); drop the 10 gun edits                      |
| wear again reacts to pierce and blast, bullets too   | skip rounds with stuff "bullet" in robz_rb_again        |
| wheel: red then torn off (tear_wheel), 0.5           | plain component destroy, wheel stays on the model       |
| engine fire put out: a red engine 0.5 black          | no fire rule (fire spreads to a knock-out anyway)       |
| transmission flag on a red transmission: destroy     | ignore the flag, roll 0.5 only                          |
| body not in the rule: black hull = knock-out         | add body 0.5 to robz_rb_again (would wreck by wear)     |
| turret included (0.3)                                | leave turret: red turret only via turret_destroyed rows |

## 7. By design (left as is)

- Body black only through the knock-out paths (mp_destroy, explosion, burn-out, energy overload).
- mp_destroy wreck: only the body goes black; the picture is not shown once select is 0; wrecks stay plain.
- turret_drive and vertical_drive: flag paths (destroy roll via flags), fine.
- Sight and suspension modules: tags only (mod_sight_gone, mod_susp_gone), no part.
- Car fuel: no RepairTime, already drawn black when broken.
- Mantlet: no part (volume only). internal_components: never broken (rows commented out).
- turret_repair volume of guns: able clear, takes no hits.

## 8. How the fix was tested

- apply.js dry run and --write on E:\arsenal-tmp\wave26\redblack\copy\resource (a copy of set/), backups to a
  scratch folder; every anchor matched once; a second run stops at the marker; backups equal the mod files byte for
  byte; all 9 files CRLF kept, ASCII kept, brace balance per file unchanged.
- ialint and sdllint on the copy and on an unchanged copy: same findings (line numbers aside), none about the
  new file or defines. tools/check not run (it wants the whole mod tree; the copy holds set/ only).
- iasim, 3000-4000 seeded runs per case, medium tank tags (vehicle tank medium), before -> after:

| case                                          | destroyed before | after |
|-----------------------------------------------|------------------|-------|
| red engine, worn again (pierce or blast)      | 0.000            | 0.495 |
| red left track, worn again (blast)            | 0.000            | 0.495 |
| red gun, worn again (pierce)                  | 0.000            | 0.203 |
| red turret, worn again                        | 0.000            | 0.301 |
| red transmission, transmission_break          | 0.000            | 0.495 |
| red left track, 75 mm class pierce, side      | 0.000            | 0.194 |
| red engine, 75 mm class pierce, engine volume | 0.000            | 0.306 |
| red gun, 75 mm class pierce, gun volume       | 0.000            | 0.189 |
| red gun, 75 mm class pierce, turret side      | 0.000            | 0.035 |
| working engine / gun / track, same hits       | same             | same  |

iasim follows the documented engine rules; it is not the game [I].

## 9. Alerts (rows for robz-script-alerts.md, not added there)

| alert                  | where                         | means                                      |
|------------------------|-------------------------------|--------------------------------------------|
| robz_rb_destroy_failed | robz_redblack.inc robz_rb     | a red part rolled destroy but is not black |
|                        |                               | after it (tag mismatch or engine refused)  |
| robz_rb_cur_failed     | robz_redblack.inc robz_rb_cur | same, for the part of the hit (wear again) |
| robz_rb_flag_on_broken | gsd.inc transmission_break    | the transmission_destroyed flag came after |
|                        |                               | the first break; destroyed now             |

## 10. Game checks [T]

1. Medium tank, break the engine with one pierce (or console), then hit the engine deck again with 75 mm AP:
   about half the further hits turn it black (no repair button). No ROBZ-ALERT in the console.
2. Break a track with a side hit, hit the same track again: about 1 in 5 side hits (row x 0.5) turn it black.
3. Break the gun, hit the barrel again: black in about 1 of 5; a working gun breaks as before.
4. Towed Pak 40: break the barrel, hit it again: black in about half of the barrel pierces.
5. Truck: flat a tyre with a near burst, burst again near it: the wheel flies off in about half.
6. Engine fire on a red engine that is put out: engine black in about half.
7. game.log: no robz_rb_destroy_failed, robz_rb_cur_failed; note any robz_rb_flag_on_broken unit.

## 11. Open points

- Wear again on gun_breech needs its volume in a worn armour area [I]; the pierce rows cover it either way.
- tear_wheel on a unit without that handler does nothing [I] (tracked tanks have no wheel parts).
- Units with two parts of one tag (two engines tagged engine): red part waits until the other is red too [I];
  not counted.
- Car pierce rows (car.inc on pierce) still only break; the car side relies on wear again (body koef 15, engine
  12.5, wheel 5: they wear) [I].
- moto.inc, robz_karl.inc (inherits the tank block, so it gets the rule), airborne and marine not audited.
- general_scripts_defines.inc had another 2026-12-10 edit by a parallel job; apply.js re-checks every anchor at run
  time and stops before writing if any moved.
- Not run in the game; all chances [E].

## 12. Torn off parts are always black

Owner 2026-12-10: "torn off components should always be black". Prepared in the same apply.js (6 more edits, all
in robz_tear.inc and general_scripts_defines.inc) and robz_redblack.inc (defines robz_torn_cur, robz_torn).

Engine [V]: {tear} (eIA_Skeleton.cpp:24-82) runs on a 0 s timer, makes the piece (eEntitySlicer.cpp:154-196) and
cuts the bone (CutBone :70-79). It sets no part state: SetupPiece calls m_parts.Update() (:86), which only swaps the
damage view. The part stays in the unit's list, so a script can still destroy it by tag after the tear [I]; the
part of the command must be destroyed before the tear block (inside it the target is the piece). A second tear of
a bone already gone does nothing (Slice returns null, :156).

| site (file define / handler)                | part torn                         | how           | today   | fix     |
|---------------------------------------------|-----------------------------------|---------------|---------|---------|
| gsd.inc cut_shield_part (on break, tank.inc | tank skirts shieldl/r 1-10,       | break, big    | work /  | black   |
| pierce rows :903-972)                       | armor_hull, armor_turret          | shell pierce  | red     |         |
| robz_tear.inc robz_tear_shield (gun blast)  | shield: part on MG mounts, ammo   | blast E 2.5+  | work /  | black   |
|                                             | box (cannon_mgun*.ext, ammo_box)  |               | red     |         |
| same, guns on cannon_armor.ext              | shield plates                     | blast         | no part | no part |
| robz_tear.inc robz_tear_gun_turret_blast    | upper carriage (turret)           | E 9+, 0.3     | black   | black   |
| same                                        | barrel (gun) riding on it         | with carriage | work /  | black   |
|                                             |                                   |               | red     |         |
| robz_tear.inc robz_tear_bone, trail legs    | standl/standr                     | blast         | no part | no part |
| robz_tear.inc robz_tear_wheel_piece         | wheel (car, truck, armoured car,  | blast, flat   | black   | black   |
| (all tear_wheel handlers)                   | gun)                              | band, wear    |         |         |
| cannon.inc tear_wheel, robz_tear_gun_stand  | tow link link1                    | wheel / legs  | no part | no part |
| car.inc on "tear"                           | hit part                          | no caller     | black   | black   |
| tank.inc tear_turret*, m4calliope, car.inc, | turret, guns, death wheels, wreck | death paths   | black   | black   |
| cannon.inc, railway.inc cut_parts           | parts, railway pieces             | break_all 1st |         |         |
| glass, headlights (bone cut), buildings     | no part                           | bone cut      | no part | no part |

What the fix adds:
- cut_shield_part: ("robz_torn_cur") before the tear timer: the plate of the command is destroyed.
- robz_tear_shield: ("robz_torn" p(shield)) before both tears; quiet when the gun has no shield part.
- robz_tear_bone and robz_tear_wheel_piece: their {component destroy} now goes through robz_torn_cur (same
  destroy, plus the alert).
- robz_tear_gun_turret_blast: 0.1 s after the carriage row, when bone gun is gone, part gun is destroyed. On a
  model where the barrel is not under the carriage bone the gun stays as it is.
- Alert robz_torn_not_black (robz_torn_cur, robz_torn): a tear site called destroy but the part is still work or
  red after it.
- No new chance anywhere: a part goes black only when it is torn, and tears keep their old chances.

Tested (fresh copy of base, E:\arsenal-tmp\wave26\redblack\copy): dry run 36 edits clean, --write, second run
stops, ialint and sdllint same findings as the unchanged copy. iasim probe3.js (400 seeded runs; the bone
conditions set true in copies base-p and copy-p because iasim has no bones):

| case                                  | torn today: black | torn with fix: black |
|---------------------------------------|-------------------|----------------------|
| car wheel, mine blast E 3             | 400: 400          | 400: 400             |
| towed gun carriage, blast E 10        | 104: turret 104,  | 104: turret 104,     |
|                                       | gun 0             | gun 104              |
| MG mount shield part, blast E 7       | 400: 0            | 400: 400             |
| tank skirt shieldl2 breaks (on break) | 400: 0            | 400: 400             |

Not reachable by a script or left open:
- iasim cannot check bones: "if not bone gun" after the carriage tear is [I]; game check below.
- turret1..4 mounts with guns named other than gun (gun1, gun2) keep those parts [I]; none found in cannon.ext.
- The destroy of a skirt plate fires break again; on break calls cut_shield_part again and queues one more tear
  timer for a bone already gone (no-op, Slice returns null).
- Game checks [T]: tank skirt shot off by a big shell shows black on the damage picture; a Pak carriage thrown by
  a heavy blast leaves the gun black; MG mount shield torn shows black; no robz_torn_not_black in game.log.

## 13. Paste lines (not added to CHANGES.md or BALANCE.md)

CHANGES.md:
- 2026-12-10 red to black (owner: "batch make sure all components can transition from red damaged to black
  destroyed by all means"): a red part hit again can now be destroyed (new robz_redblack.inc, 9 files).
- 2026-12-10 torn parts (owner: "torn off components should always be black"): tank skirts and plates, gun
  shields and the barrel thrown with a gun carriage are destroyed when torn off; alert robz_torn_not_black.

BALANCE.md:
- Red to black chances, red part hit again: engine 0.3 / 0.5 wear, track 0.5, transmission 0.5, turret 0.3,
  gun 0.2 (mantlet 0.1, towed 0.5), breech 0.3, car cabin and body back 0.5, flat wheel torn 0.5 [E].
- Torn parts: no new chance; a torn skirt or shield no longer comes back by repair, a thrown carriage takes the gun.

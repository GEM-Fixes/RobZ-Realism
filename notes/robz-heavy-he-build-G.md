# Heavy HE build, worker G: long-range fragments (plan point 4, step 4 G), 2026-12-10

Owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks and gun
from longer ranges", plus the addition of 2026-12-10 ("Do all of it"): close band 0.12 for 203+, 0.06 for 150.

## Files changed

| file                                                       | lines      | what                                     |
|------------------------------------------------------------|------------|------------------------------------------|
| ie/robz_frag.inc                                           | new, 300   | class, bands, part roll, crew far tables |
| ie/tank/safeties/safety_open.inc                           | 263 -> 300 | op_b5 split, new op_b6, class per burst  |

Backup of safety_open.inc: backups/heavyhe/G/robz realism mod 1.31.0/resource/set/interaction_entity/tank/safeties/.
Both files CRLF; robz_frag.inc ASCII. Braces balance. ialint: no findings in either file.

## CRITICAL: include needed (coordinator)

entity.set, right after line 15 `(include "robz_redblack.inc")` (any place before vehicle.inc, car.inc, tank.inc,
cannon.inc works):

    (include "robz_frag.inc")

safety_open.inc now calls robz_frag_class and robz_frag_open_far_e4/e2/e1. Without this include the game stops
with "define not found". ialint does not flag a missing define, so merge this together with safety_open.inc.

## Hook lines for files that are not mine (coordinator)

Each with a dated owner comment and "Was: none".

| file                    | place                                                  | line                      |
|-------------------------|--------------------------------------------------------|---------------------------|
| tank/tank_armoredcar.inc| 1922, first line inside `{on blast ;higher energy ...` | `("robz_frag_part")`      |
| tank/tank_light.inc     | 2070, same                                             | `("robz_frag_part")`      |
| tank/tank_medium.inc    | 2038, same                                             | `("robz_frag_part")`      |
| tank/tank_heavy.inc     | 2069, same                                             | `("robz_frag_part")`      |
| car.inc                 | block "car", new handler after `{on blast_hit}` 191-197 | `{on blast ("robz_frag_part")}` |
| cannon.inc              | 463, block "cannon", first line inside `{on blast overload` | `("robz_frag_part")` |

Worker A: guns need the tags gc_he105 / gc_he150 / gc_he203 (no tag = small class).

## Alerts

| name                      | file            | condition                                                          |
|---------------------------|-----------------|--------------------------------------------------------------------|
| robz_he_class_by_energy   | robz_frag.inc   | no class tag, energy over 17.5 (taken c3) or 10.6 (taken c2)       |
| robz_frag_class_unknown   | robz_frag.inc   | two class tags on one gun, or gc_he105 over 12                     |
| robz_frag_part_unknown    | robz_frag.inc   | track volume on another part, or no part of the marked name        |
| robz_frag_double_roll     | robz_frag.inc   | part roll ran without a burst mark (unit in two calling blocks)    |
| robz_open_far_band_gap    | safety_open.inc | exposed crew reached the roll with no band tag op_b1..op_b6        |

## Built differently from the plan

- Crew far roll: one roll per open position, not per seat (keeps it at or below the closer op_b4 band).
- The sight has no engine part: a fittings hit breaks the part "gun" (red).
- Energy fallback also for 150 (over 10.6), not only 203 (over 17.5).
- Core cut-offs [I]: c3 over 19, c2 over 3.5; a close layer while rz_dh is set counts as core (no roll).
- Mines (mine_heavy, mine_light) roll nothing here; robz_mine.inc covers them.
- The 203 close band starts at about 0.5 m and so overlaps worker H's core zone (0.5 to 2.5 m); H must decide.
- One part roll per burst via a 0.5 s restarted delay: salvos inside 0.5 s merge into one roll.
- Fragment breaks are red only (`components break` on working parts); never black.

## Simulator (armorsim, scratch copy with the hooks, 1000 bursts, ground, left side)

The sim tests AMMO tags in a blast, so in the scratch copy the class tags went on bullet150.ger.fg.ammo and
bullet203.ammo. Rates = share of bursts; "frag" = by this path.

| unit        | shell | d m | track broken | track frag | gun broken | gun frag | black | crew report |
|-------------|-------|-----|--------------|------------|------------|----------|-------|-------------|
| marder_3h   | he150 |   5 |        0.069 |      0.069 |      0.000 |    0.000 | 0.000 |       0.619 |
| marder_3h   | he150 |  10 |        0.031 |      0.031 |      0.000 |    0.000 | 0.000 |       0.588 |
| marder_3h   | he150 |  20 |        0.013 |      0.013 |      0.000 |    0.000 | 0.000 |       0.068 |
| marder_3h   | he150 |  40 |        0.000 |      0.000 |      0.000 |    0.000 | 0.000 |       0.000 |
| marder_3h   | he203 |   5 |        1.000 |      0.000 |      1.000 |    0.000 | 1.000 |       0.000 |
| marder_3h   | he203 |  10 |        0.119 |      0.119 |      0.050 |    0.050 | 0.000 |       0.607 |
| marder_3h   | he203 |  20 |        0.058 |      0.058 |      0.000 |    0.000 | 0.000 |       0.257 |
| marder_3h   | he203 |  40 |        0.000 |      0.000 |      0.000 |    0.000 | 0.000 |       0.000 |
| sdkfz251_1  | he150 |   5 |        0.058 |      0.058 |      0.000 |    0.000 | 0.000 |       0.588 |
| sdkfz251_1  | he150 |  10 |        0.034 |      0.034 |      0.000 |    0.000 | 0.000 |       0.577 |
| sdkfz251_1  | he150 |  20 |        0.014 |      0.014 |      0.000 |    0.000 | 0.000 |       0.059 |
| sdkfz251_1  | he150 |  40 |        0.000 |      0.000 |      0.000 |    0.000 | 0.000 |       0.000 |
| sdkfz251_1  | he203 |   5 |        1.000 |      0.000 |      0.000 |    0.000 | 0.000 |       0.635 |
| sdkfz251_1  | he203 |  10 |        1.000 |      0.000 |      0.000 |    0.000 | 0.000 |       0.550 |
| sdkfz251_1  | he203 |  20 |        0.062 |      0.062 |      0.000 |    0.000 | 0.000 |       0.260 |
| sdkfz251_1  | he203 |  40 |        0.000 |      0.000 |      0.000 |    0.000 | 0.000 |       0.000 |
| pz6e        | he150 |   5 |        0.063 |      0.063 |      0.000 |    0.000 | 0.000 |       0.101 |
| pz6e        | he150 |  10 |        0.030 |      0.030 |      0.000 |    0.000 | 0.000 |       0.100 |
| pz6e        | he150 |  20 |        0.014 |      0.014 |      0.000 |    0.000 | 0.000 |       0.014 |
| pz6e        | he150 |  40 |        0.000 |      0.000 |      0.000 |    0.000 | 0.000 |       0.000 |
| pz6e        | he203 |   5 |        1.000 |      0.056 |      0.000 |    0.000 | 0.000 |       0.378 |
| pz6e        | he203 |  10 |        0.111 |      0.111 |      0.000 |    0.000 | 0.000 |       0.180 |
| pz6e        | he203 |  20 |        0.054 |      0.054 |      0.000 |    0.000 | 0.000 |       0.039 |
| pz6e        | he203 |  40 |        0.000 |      0.000 |      0.000 |    0.000 | 0.000 |       0.000 |

Reading: 203 close band about 0.12 track (10 m), b5 about 0.055 (20 m); 150 close about 0.06 (5 m), b5 0.03 (10 m),
b6 about 0.014 (20 m): all within 0.02 of table (d). Nothing at 40 m: no blast layer reaches 40 m, so the far band ends
with the 0.1 ring (about 20 to 30 m). Gun by fragments only on the Marder at 10 m (0.05): the ground ring rarely
reaches a gun or mantlet volume, a turret tank gun not at all. No part went black by this path; the black and the
100 % track rows at 5 and 10 m come from the existing core and anti-apc rules (trackByFrag 0 there). No G alerts fired;
robz_prop_mass_under_empty and robz_open_dead_vehicle (Marder 203 at 5 m) are existing alerts of a dead vehicle.

## Not done / risks

- Not tested in game. All chances [I].
- Scripted vehicle explosions with no stuff tag and energy over 17.5 take the 203 fallback (alert + close rolls).
- Untagged far bursts count as the small class. Shielded towed guns not checked.

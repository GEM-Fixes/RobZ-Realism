# HE on tanks: results of the code-only tests, 1.30.10 against the current version

| item     | value                                                                                   |
|----------|-----------------------------------------------------------------------------------------|
| date     | 2026-12-10                                                                              |
| design   | robz-he-compare-test-design.md (scenarios S0-S6)                                        |
| run      | simulator `tools/armorsim` (hit chains, runner `hecompare.js`); T-70, Pz IV H, Tiger E; |
|          | 81 mm mortar, 75 mm, 105 mm, 150 mm, 152 mm HE; 5 seeds; one-hit rows 200 samples per   |
|          | seed, chain rows 100 samples per seed, 30 hits; hits 120 s apart                        |
| cut      | the design asked 400 samples per seed; cut for memory and time. One group did not run:  |
|          | S1 Tiger, 105 and 150 mm, current version (shown as n/a)                                |
| status   | CODE ONLY. Nothing here was run in the game. OLD = 1.30.10, NEW = current.              |
| full     | E:\arsenal-tmp\wave26\blastcmp\run\grid\ (S0-S6 .md and .json, complaints.md)           |

Reading the tables: "2 / 5 / 5" = the hit number in the 10 % / middle / 90 % run. ">" = not within 30 hits.

## 1. Short answer

| complaint                       | what the tests show                                            | cause            |
|---------------------------------|----------------------------------------------------------------|------------------|
| tracks do not break after       | true. Where one or two hits broke a track in OLD, NEW needs    | track plate 6 mm |
| repeated hits                   | 2 to 8. Small shells beside the track break it in neither.     | to 15 / 20 / 30  |
| engines broken from far away    | true, and new. A burst up to 8 m behind the tank (the farthest | new volume       |
|                                 | tested) breaks the engine in NEW, with a 75 mm shell too. OLD: | highlights_mto,  |
|                                 | never beyond the shell's strong zone.                          | 0 mm plate       |
| how many HE hits, inconsistent  | NEW depends on the face far more than OLD: rear very weak,     | pool fed by      |
|                                 | side and turret count nothing at all.                          | front/rear only  |

## 2. Tracks (S1 near bursts, S2 direct side hits)

| tank    | shell and place          | OLD breaks at | NEW breaks at | track damage hit 1, OLD / NEW |
|---------|--------------------------|---------------|---------------|-------------------------------|
| T-70    | 105 mm, 1 m beside       | 1 / 1 / 1     | 2 / 2 / 2     | 1.00 / 0.95                   |
| T-70    | 105 mm, 3 m beside       | 1 / 1 / 1     | 3 / 3 / 3     | 1.00 / 0.47                   |
| Pz IV H | 105 mm, 0.2 m beside     | 1 / 1 / 1     | 2 / 2 / 2     | 1.00 / 0.69                   |
| Pz IV H | 105 mm, 1 m beside       | 2 / 2 / 2     | 5 / 5 / 5     | 0.80 / 0.24                   |
| Pz IV H | 150 mm, 1 m beside       | 1 / 1 / 1     | 4 / 4 / 4     | 1.00 / 0.29                   |
| Pz IV H | 105 mm, direct from side | 1 / 1 / 1     | 2 / 2 / 2     | 1.00 / 0.59                   |
| Tiger E | 75 mm, direct from side  | 2 / 2 / 2     | 8 / 8 / 8     | 0.67 / 0.13                   |
| Tiger E | 105 mm, direct from side | 1 / 1 / 1     | 5 / 5 / 5     | 1.00 / 0.23                   |
| Tiger E | 150 mm, direct from side | 1 / 1 / 1     | 3 / 3 / 3     | 1.00 / 0.35                   |
| all     | 75 mm or 81 mm mortar,   | never         | never         | 0 / 0                         |
|         | 0.2 to 3 m beside        |               |               |                               |

What the numbers say:
- No dice are involved: every run breaks on the same hit. The track simply takes less damage per hit in NEW.
- The damage per hit fell to about a third on the medium tank and a fifth on the heavy one. That follows the
  plate: track strength grows with the plate thickness (properties\tank_unarmed.ext, OLD :871, NEW :962).
- Small shells beside the track do nothing in either version: their strong zone is 0.1-0.2 m wide and the
  mark threshold is energy 3.6. This part is not new.
- On the Pz IV H a level 75 mm shell from the side meets the skirt first and never reaches the track, in both.
- Tracks add nothing to the wear pool (set\interaction_entity\safety_pool.inc:241-256).

## 3. Engines (S3)

Direct hits on the rear or the engine side: OLD and NEW agree within a few points at every distance, for all
three tanks (T-70, 105 mm rear: destroyed 76 % OLD, 75 % NEW; Pz IV H: 0 % both). The suspicion from reading,
that NEW destroys the engine by shell class alone, did not show in the runs.

Bursts on the ground behind the tank, share of runs with the engine broken after one burst:

| tank    | shell  | distance behind         | OLD   | NEW   |
|---------|--------|-------------------------|-------|-------|
| T-70    | 75 mm  | 3, 5 and 8 m            | 0 %   | 100 % |
| T-70    | 105 mm | 5 and 8 m               | 0 %   | 100 % |
| Pz IV H | 75 mm  | 8 m                     | 0 %   | 100 % |
| Pz IV H | 105 mm | 8 m                     | 0 %   | 100 % |
| Pz IV H | 150 mm | 8 m                     | 0 %   | 100 % |
| Tiger E | 75 mm  | 2 m                     | 0 %   | 100 % |
| Tiger E | 150 mm | 2 and 5 m               | 0 %   | 100 % |

The cause, read in the data and the engine:
- NEW has a volume `highlights_mto` on 145 vehicle models: a box on the engine bone with no plate value (0 mm)
  and `{component "engine"}`. Example: entity\-vehicle\tank_medium\pz4h\pz4h.mdl:1039.
- Its settings are `{able clear {touch} {bullet} {blast} {NoWoundDecal}}` (properties\tank_unarmed.ext:1730,
  also armoredcar.ext:309, car.ext:325). In the engine "clear" empties the list and each name after it switches
  that kind of hit ON (eEnumBitset.h Read; names at eGameEntityVolume.cpp:18-31). So blasts and shells do hit it.
- A plate of 0 mm is defeated by any blast energy, also the weak outer layer of a small shell (energy 0.1 out
  to 9 m for 75 mm, to 20 m for 150 mm). The break event on that volume breaks the part "engine".
- In the event lists the row reads: blast highlights_mto, break_armor highlights_mto, part broken (engine).
  OLD has no such volume; there the blast meets the `engine` volume with its real plate.
- An earlier reading (recon.md) took this line as "blast hits switched off". That reading was wrong.
- Not every distance breaks it in the simulator (Pz IV H: 8 m yes, 5 m no). Which layer reaches which volume
  first decides that; it should not be read as "safe at 5 m".
- 8 m was the farthest distance in the grid. The outer layers reach farther, so the real reach is likely more.
- The same volume can be hit by shells and bullets that get to it; that was not tested here.

## 4. How many HE hits until the tank is out (S4)

| tank    | shell  | face   | OLD out at | NEW out at | OLD cause            | NEW cause            |
|---------|--------|--------|------------|------------|----------------------|----------------------|
| T-70    | 75 mm  | front  | 5 / 5 / 5  | 4 / 4 / 4  | crew bailed          | wear pool full       |
| T-70    | 75 mm  | side   | 5 / 5 / 5  | never      | crew bailed          | -                    |
| T-70    | 75 mm  | rear   | 5 / 5 / 5  | 1 / 1 / 1  | crew bailed          | hull broken          |
| Pz IV H | 75 mm  | front  | never      | never      | -                    | -                    |
| Pz IV H | 75 mm  | rear   | never      | 4 / 4 / 4  | -                    | wear pool full       |
| Pz IV H | 105 mm | front  | 3 / 5 / 5  | 5 / 5 / 5  | crew bailed          | wear pool full       |
| Pz IV H | 105 mm | turret | 4 / 22 / > | never      | script knock-out     | -                    |
| Pz IV H | 105 mm | side   | 3 / 3 / 3  | 4 / 4 / 4  | hull broken          | engine, hull broken  |
| Pz IV H | 105 mm | rear   | 1 / 1 / 1  | 1 / 1 / 1  | hull broken          | hull broken          |
| Pz IV H | 150 mm | turret | 1 / 4 / 13 | never      | script knock-out     | -                    |
| Tiger E | 105 mm | front  | 13 / > / > | 8 / > / >  | script knock-out     | hull broken          |
| Tiger E | 105 mm | side   | 7 / > / >  | never      | script knock-out     | -                    |
| Tiger E | 150 mm | front  | 2 / 2 / 3  | 1 / 4 / 14 | hull broken          | hull broken          |
| Tiger E | 150 mm | turret | 2 / 2 / 3  | never      | hull broken          | -                    |
| Tiger E | 150 mm | side   | 1 / 2 / 3  | never      | hull broken          | -                    |
| Tiger E | 150 mm | rear   | 1 / 3 / 3  | 1 / 4 / 11 | script knock-out     | hull broken          |

What the numbers say:
- Side and turret hits never take a tank out in NEW, not even thirty 150 mm shells on a Tiger turret. The pool
  takes a hit only when the first volume reached is on the front or the back (safety_pool.inc:314-316), and
  only for body, turret, mantlet and engine parts (:241-256). S5 confirms it: after ten side hits the pool
  stands at 0 on all three tanks, where the OLD counter stood at 8 to 12 points on the T-70.
- The rear is much weaker than before: a 75 mm HE shell takes a T-70 out in one hit and a Pz IV H in four,
  where OLD needed five or never got there.
- Where NEW does count, the spread is wide on heavy tanks: Tiger front, 150 mm: 1 to 14 hits (OLD 2 to 3).
- 75 mm HE on the front, side or turret of a medium or heavy tank does nothing in thirty hits, in both.
- On the Pz IV H a front hit at hull centre meets a small fitting (detail7) first, which does not feed the pool.

## 5. One big burst near the tank (S6)

| tank    | shell and place       | OLD out | NEW out | NEW cause    |
|---------|-----------------------|---------|---------|--------------|
| Pz IV H | 150 mm, 0.5 m behind  | 100 %   | 100 %   | hull broken  |
| Pz IV H | 150 mm, 1 m behind    | 0 %     | 100 %   | hull broken  |
| Pz IV H | 152 mm, 1 m behind    | 0 %     | 100 %   | hull broken  |
| Pz IV H | 150 mm, beside, any   | 0 %     | 0 %     | -            |

The lethal distance behind the tank doubled. The suspect is the hull floor, 22 mm in OLD and 10 mm in NEW.
Beside the tank the same burst stopped the tank from moving in OLD (0.5 and 1 m) and does nothing in NEW.

## 6. Simulator doubts

- Fixed during this work: a blast had no hit side in the simulator, so front/back branches never fired
  (tools\armorsim\blast.js, with a test). All numbers here are after the fix.
- Handled: the unit's spawn script was not run, so class flags were missing; the runner runs it once per tank.
- A shell past the end of its penetration table is treated as spent with no burst (75 mm from 205 m, 105 mm
  from 235 m). In the game it flies on and bursts where it lands. Long-range rows of those shells are not
  modelled, they are not "no effect".
- Hits are 120 s apart; repair, crew return and fires still pending are cut off.
- Not followed: crew and riders as bodies, ground shape, fragments, fire reach, inventory explosions.
- Each share is a sample: about 2 points of error at 50 %.
- The simulator's blast results have never been checked against a shot in the game.

## 7. Not answered by these tests

- Which version is right, and the real number of HE hits a tank takes.
- Whether rifle and machine-gun bullets can reach `highlights_mto` and break the engine.
- The Tiger track rows for 105 and 150 mm in the current version (group did not run).
- Anything in the game: one track row, one far-burst engine row and one side-hit row should be repeated there.

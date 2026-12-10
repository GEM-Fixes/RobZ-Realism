# HE on tanks: code-only tests, 1.30.10 against the current version

| item    | value                                                                                    |
|---------|------------------------------------------------------------------------------------------|
| date    | 2026-12-10                                                                               |
| asked   | owner: "Explosives feel very inconsistent with wear. Tracks not breaking after repeated  |
|         | hits. Engines being broke from extreme ranges. Not quite sure how man he hits a tank     |
|         | should take. Design a few code only test scenarios to compare 1.30.10 scripts and all to |
|         | the current version scripts and all"                                                     |
| status  | DESIGN ONLY. Nothing here was run as a full test. Nothing was run in the game.           |
| facts   | E:\arsenal-tmp\wave26\blastcmp\recon.md (read from both versions, path:line evidence)    |

## 1. What "code only" means here

The shot simulator (`tools/armorsim`, mode `effects`) loads the real data of a version: the tank model and
its hit volumes, the shell's blast layers, and every interaction script. It places a burst, runs the engine's
blast rules and then the scripts, with the scripts' random rolls drawn from a seeded generator. No game is
started. The same command runs on both versions:

| version | folder the simulator reads                                                                |
|---------|-------------------------------------------------------------------------------------------|
| OLD     | `<game>\mods\robz realism mod 1.30.10` (packed, read as it is)                            |
| NEW     | `E:\RobZ Realism\robz realism mod 1.31.0` (loose tree)                                    |

Every scenario is run with the same tank, shell, burst point and seed on both, so any difference comes from
the data and scripts alone.

## 2. What is already known to differ (from reading, before any test)

| area                | OLD 1.30.10                                  | NEW current                                   |
|---------------------|----------------------------------------------|-----------------------------------------------|
| track plate         | 6 mm for every class                         | 15 / 20 / 30 mm (light / medium / heavy)      |
| track strength      | 22.5 (medium)                                | 75 (medium): grows with the plate             |
| energy to mark a    | 3.6                                          | 3.6 (unchanged)                               |
| track at all        |                                              |                                               |
| HE hit count        | fixed counter by burst energy, knocked out   | counter switched off; a 10-step pool per      |
|                     | at 11 points, no dice                        | front or rear half, filled by dice            |
| engine on a direct  | by the blast energy at the engine plate      | by the shell's size class only; rear pool:    |
| HE hit              |                                              | big shells destroy it for sure, no range term |
| side hits           | counted by the fixed counter                 | first volume reached is a skirt: pool does    |
|                     |                                              | not move                                      |
| tracks and the pool | counted                                      | tracks add nothing to the pool                |
| hull floor          | 22 mm                                        | 10 mm                                         |
| blast values        | 76 mm 4.37, 105 mm 7.475, 150 mm 12          | 76 mm 3.91, 105 mm 6.785, 150 mm 10.7         |

These are the suspects. The scenarios below are built to show each one as a number.

## 3. Shared set-up

| item        | choice                                                                                    |
|-------------|-------------------------------------------------------------------------------------------|
| tanks       | one per class, present in both versions: light (Pz II or T-70), medium (Pz IV H, T-34),   |
|             | heavy (Tiger, KV-1). Final names are picked by a first step that lists what both have.    |
| shells      | 75 mm HE, 105 mm HE, 150 mm HE (small, big, largest class); 81 mm mortar for S1 only      |
| seeds       | 5 seeds x 400 samples per row; a row is trusted when the 5 seeds agree within 5 points    |
| hit chains  | hit N starts from the state hit N-1 left (wounds, tags, pool steps), up to 30 hits        |
| output      | one table per scenario, OLD beside NEW, plus the raw JSON in the scratch folder           |

## 4. Scenarios

### S0. Control: is the simulator steady

Same command twice on each version, same seed: the output must be the same byte for byte. Then one row where
the answer is known from the scripts (OLD counter: a burst of energy above 24 knocks out in one hit).
If S0 fails, nothing else is read.

### S1. Track: how many near bursts until it breaks

| what       | value                                                                                      |
|------------|--------------------------------------------------------------------------------------------|
| burst at   | ground level beside the middle of the left track, at 0.2, 0.5, 1, 2 and 3 m from it        |
| shells     | 81 mm mortar, 75, 105, 150 mm HE                                                           |
| chain      | up to 30 bursts at the same point                                                          |
| measured   | hit number at which the track part breaks (median, 10 % and 90 %); "never in 30" counted;  |
|            | damage the track took per hit; whether the pool moved                                      |
| answers    | "Tracks not breaking after repeated hits"                                                  |
| expected   | [I] NEW needs about 3 times the hits of OLD where the burst marks the track at all, and    |
|            | small shells never break it beyond about 0.2 m                                             |

### S2. Track: direct hit from the side

Shell flies level into the track from 90 degrees, range 100 m, same shells and chain as S1. Measured as S1,
plus which volume the shell met first (track, wheel or skirt). Shows whether skirts and wheels shield the
track differently in the two versions.

### S3. Engine: does firing distance matter

| what       | value                                                                                      |
|------------|--------------------------------------------------------------------------------------------|
| part A     | direct HE hit on the rear plate and on the engine side, fired from 50, 100 and 190 m       |
|            | (75 mm) and 50, 200, 500, 1000 m (105 and 150 mm)                                          |
| part B     | near burst behind the tank at 0.5, 1, 2, 3, 5 and 8 m, no direct hit                       |
| measured   | share of runs with the engine destroyed, engine on fire, tank unable to move; one hit only |
| answers    | "Engines being broke from extreme ranges"                                                  |
| expected   | [I] part A: NEW flat across all distances and near 100 % for 105 mm and up; OLD lower.     |
|            | part B gives the real reach of a burst on the engine in each version                       |

Limit to keep in mind: the simulator takes the shell's range only for its penetration value. It does not
model the chance of hitting at long range.

### S4. How many direct HE hits until the tank is out

| what       | value                                                                                      |
|------------|--------------------------------------------------------------------------------------------|
| hits       | chains of direct hits on one face: front hull, turret front, side hull, rear               |
| shells     | 75, 105, 150 mm HE at 100 m                                                                |
| measured   | hit number at which the tank is out of action (knocked out, destroyed, or crew gone):      |
|            | median, 10 % and 90 %; and what took it out (pool full, engine, fire, floor, crew)         |
| answers    | "how man he hits a tank should take", and how wide the spread is ("inconsistent")          |
| expected   | [I] OLD: one fixed number per shell and face. NEW: a wide spread, about 20 hits on         |
|            | average for 75 mm on a medium front, with some runs far shorter and far longer             |

The spread (90 % minus 10 %) is the number that stands for "inconsistent". It is reported beside the median.

### S5. Side hits and the pool

Ten HE hits on the side hull and ten bursts 1 m beside the hull, 75 and 105 mm. Measured: pool steps added
per hit, front pool and rear pool apart; which volume was reached first. In NEW the suspicion is that the
pool stays at 0 because a skirt is reached first. OLD: counter points per hit for the same hits.

### S6. One big burst near the tank

150 mm and 152 mm bursts on the ground at 0.5, 1, 2, 3 and 5 m beside and behind the tank, one hit.
Measured: share out of action, and the cause. The thin hull floor (10 mm in NEW) is the suspect: in a first
probe a 150 mm burst about 1 m behind a Pz IV H took the tank out every time in NEW.

## 5. What the result tables look like

One row per tank x shell x distance (or face), columns OLD and NEW side by side:

```
S1 track, Pz IV H, burst beside left track        hits to break (10 % / median / 90 %)   never in 30
shell      dist     OLD              NEW                 OLD     NEW
75 mm HE   0.2 m    . / . / .        . / . / .           . %     . %
105 mm HE  1.0 m    . / . / .        . / . / .           . %     . %
```

A last table lists, per complaint, the rows that show it most clearly and the script line behind it.

## 6. What must be built first

| piece                                   | why                                                         | size  |
|-----------------------------------------|-------------------------------------------------------------|-------|
| hit chains in `armorsim effects`        | the command drops the state after each hit today; S1, S2,   | small |
| (option `--hits N`)                     | S4 and S5 need it carried over                              |       |
| a runner that loops the grid on both    | about 600 rows; writes the tables and the JSON              | small |
| versions                                |                                                             |       |

## 7. What these tests cannot tell

- Where shells really land. A burst point is set by hand; gun spread and shell drop are not modelled.
- Ground shape between the burst and the tank, and other objects in the way.
- Inventory explosions that follow a fire, and the size of the fire.
- Timing: script delays are approximated.
- The whole simulator is built from reading the engine code. Its blast results have not been checked against
  a shot in the game. One S1 row and one S4 row should be repeated in the game before any value is changed.
- These tests compare the two versions. They do not say which one is right. The real figure for "how many HE
  hits" is a separate question for the sources (open item N-628).

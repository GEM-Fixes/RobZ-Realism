# HE on tanks: plan to resolve the blast issues

## Status (2026-12-10)

Steps 1 to 6 were built on 2026-12-10 and tested in the simulator only; nothing was run in the game.
Build notes: robz-blast-fix-build-a.md (steps 1 and 5), robz-blast-fix-build-b.md (steps 2, 3, 4 and 6).
Open points and game checks: robz-open-items.md N-641 to N-643 and N-651. BALANCE.md topic 0zzzzzzzz1.
The status line in the table below is the state when the plan was written.

| item    | value                                                                                     |
|---------|-------------------------------------------------------------------------------------------|
| date    | 2026-12-10                                                                                |
| asked   | owner: "Plan how to resolve all the blast issues"                                         |
| status  | PLAN ONLY, NOT STARTED. No game file was changed for this. Nothing was run in the game.   |
| decided | owner 2026-12-10, second message: "Update blast plan do not start / Do all steps and test |
|         | at end / Step 1 option b / Step 2 just add handling for else side into a generic 3rd wear |
|         | pool / 5 option a, it should still require a direct hit with nothing not massive. Then    |
|         | shrapnel and very large blasts can hurt it / 6 option a"                                  |
| facts   | robz-he-compare-test-results.md (code-only runs, 1.30.10 against the current version)     |
| rules   | shell blast values stay as they are; plates stay at real values; no stowage factor;       |
|         | data and scripts only, no engine change; canister sub-mod not touched                     |

OLD = 1.30.10, NEW = the current loose tree. "Run" = the simulator (`tools/armorsim`, runner `hecompare.js`).

## 1. The issues, one list

| #  | issue                                              | seen in      | cause (file:line)                          |
|----|----------------------------------------------------|--------------|--------------------------------------------|
| B1 | any burst breaks the engine, seen out to 8 m       | S3 part B    | volume `highlights_mto`, 0 mm, takes blast |
|    |                                                    |              | (properties\tank_unarmed.ext:1730,         |
|    |                                                    |              | armoredcar.ext:309, car.ext:325)           |
| B2 | tracks take 2 to 8 hits where OLD took 1 or 2      | S1, S2       | track plate 6 -> 15 / 20 / 30 mm; strength |
|    |                                                    |              | grows with the plate (tank_unarmed.ext:962)|
| B3 | a burst beside the tank no longer stops it         | S6           | follows from B2                            |
| B4 | side and turret hits never wear the tank           | S4, S5       | pool takes front or back faces only        |
|    |                                                    |              | (safety_pool.inc:314-316)                  |
| B5 | a hit that meets a skirt or a small fitting first  | S4, S5       | only the first volume is looked at; parts  |
|    | counts nothing (Pz IV H hull centre: detail7)      |              | list is body, turret, mantlet, engine      |
|    |                                                    |              | (safety_pool.inc:241-256)                  |
| B6 | rear far weaker than before (T-70: one 75 mm hit)  | S4           | not traced yet: rear plate, engine part or |
|    |                                                    |              | pool rear rule (robz_pool_direct :264-294) |
| B7 | a big burst 1 m behind takes a Pz IV H out, always | S6           | hull floor 22 -> 10 mm; floor break counts |
|    |                                                    |              | as "hull broken"                           |
| B8 | wide spread on heavy tanks (Tiger front, 150 mm:   | S4           | pool steps come from dice with large jumps |
|    | 1 to 14 hits; OLD 2 to 3)                          |              | (safety_pool.inc:201-227)                  |
| B9 | small shells beside a track never mark it          | S1 (both)    | mark threshold energy 3.6; not new         |
| B10| no agreed figure for "how many HE hits"            | N-628        | no target to tune against                  |
| B11| the simulator was never checked against the game   | results 6    | built from reading the engine              |

## 2. Order of work

Owner: "Do all steps and test at end". So steps 1 to 6 are built one after the other with no test stop
between them; the simulator grid and the game shots all come after step 6. Work has not started: it waits for
the owner's word to begin.

| step | what                                                        | fixes      | risk   | runs to repeat |
|------|-------------------------------------------------------------|------------|--------|----------------|
| 1    | `highlights_mto` stops taking blast                         | B1         | low    | S3             |
| 2    | pool reads the right volume and all faces                   | B4, B5     | medium | S4, S5         |
| 3    | trace and set the rear                                      | B6         | medium | S4 rear, S3 A  |
| 4    | floor break by a ground burst                               | B7         | medium | S6             |
| 5    | tracks                                                      | B2, B3, B9 | medium | S1, S2, S6     |
| 6    | spread of the pool                                          | B8         | low    | S4             |
| 7    | tests, all at the end: whole grid on OLD and NEW, the three | all, B11   | -      | S0-S6          |
|      | simulator trust shots, then the game checks of section 5    |            |        |                |

Decided: step 1 option B, step 2 a third pool for side hits, step 5 option A with the direct-hit rule, step 6
option A. Steps 3 and 4 have no owner word yet; they go ahead as recommended below unless told otherwise.
The target table (section 4) is still a proposal; the track rows in it are replaced by the step 5 rule.

## 3. Each step

### Trust shots for the simulator (B11), moved to the end with the other tests

Three shots on the test range, each repeated five times, same tank and shell as the run row:

| shot                                              | run says (NEW)                 |
|---------------------------------------------------|--------------------------------|
| 105 mm HE, burst 1 m beside a Pz IV H track       | track breaks on hit 5          |
| 75 mm HE, burst 8 m behind a Pz IV H              | engine broken, every time      |
| 105 mm HE, ten direct hits on a Pz IV H side      | no wear, tank never out        |

The "run says" column is the state before the steps; the shots are taken on the finished build and compared
with a fresh run of the same rows. If one differs in the game, the simulator is fixed and the grid rerun.
Also to fix in the tool (no game needed): a shell past the end of its penetration table is treated as spent;
it must fly on and burst.

### Step 1. Engine highlight volume (B1)

| option | change                                                          | effect                             |
|--------|-----------------------------------------------------------------|------------------------------------|
| A      | take `{blast}` out of its able list in the three property files | blasts pass it and meet the real   |
|        |                                                                 | `engine` volume with its plate     |
| B      | also take `{bullet}` out                                        | shells and bullets pass it too     |
| DECIDED|                                                                 |                                    |
| C      | give it the engine deck plate value                             | still a second engine hit box      |

Decided: B (owner: "Step 1 option b"). Blast and bullet both come off the list; the box keeps touch only, so
no burst, shell or bullet can break the engine through it. Three lines in three files; 145 models are covered
because they all take the setting from those files. Expected in the run: S3 part B back to 0 % at 3 m and
beyond; part A unchanged.

### Step 2. Pool reads the right volume and all faces (B4, B5)

| part | change                                                                                           |
|------|--------------------------------------------------------------------------------------------------|
| a    | when the first volume reached is a skirt, a spaced plate or a fitting, the pool looks at the     |
|      | plate behind it (the hit place on the hull), not at the fitting                                  |
| b    | DECIDED (owner: "just add handling for else side into a generic 3rd wear pool"): the front and   |
|      | rear rules stay as they are; every hit that is on neither face (left, right, top, and a turret   |
|      | or mantlet hit from the side) goes into one third pool, the same ten steps and the same bands    |
| c    | the third pool full takes the tank out the same way a full front or rear pool does               |
| d    | a named alert when a hit lands on a volume the pool has no rule for                              |

Nothing needs to be read about the hit place along the hull: the existing front / back test gets an else
branch. Part a is kept so a skirt or fitting reached first does not hide the plate behind it; say if only
the third pool is wanted. Expected in the run: S5 side hits move the third pool; S4 side and turret rows end.

### Step 3. The rear (B6)

Trace first, then decide: one run with the event list printed for T-70 rear 75 mm and Pz IV H rear 75 mm,
to see which volume breaks and which rule calls "hull broken". Likely answers and what follows:

| if the trace shows                         | then                                                       |
|--------------------------------------------|------------------------------------------------------------|
| the rear plate itself is defeated          | real plate, real result: check the plate value against the |
|                                            | sources; keep if right                                     |
| the engine part breaks and that ends it    | engine broken = cannot move; it should not be "tank out"   |
| the rear pool rule kills by shell class    | give it the same plate ratio rule as the front             |

### Step 4. Ground burst and the hull floor (B7)

The 10 mm floor is the real figure and stays. What changes is the consequence: a floor defeated by a burst on
the ground behind or beside the tank should not read as the whole hull broken.

| option | change                                                                                       |
|--------|----------------------------------------------------------------------------------------------|
| A      | floor defeated by blast: wear steps on the nearer pool and a crew injury roll, no hull break |
| (pick) |                                                                                              |
| B      | the floor volume stops taking blast unless the burst is under the hull                       |

Recommended: A. B needs the burst position, which the script may not have. A mine under the hull keeps its own
rule and is not touched by this.

### Step 5. Tracks (B2, B3, B9)

The thicker plate was set so bullets and small shells stop breaking tracks; that part stays. The strength
should not have tripled with it.

| option | change                                                              | effect                         |
|--------|---------------------------------------------------------------------|--------------------------------|
| A      | keep the plate, set the track strength by its own value per class   | plate still stops bullets; HE  |
| DECIDED|                                                                     | breaks tracks by the rule below|
| B      | back to 6 mm for all                                                | OLD behaviour, bullets too     |
| C      | keep all, lower the HE mark threshold only                          | small shells start to count    |

Decided: A, with the owner's rule: "it should still require a direct hit with nothing not massive. Then
shrapnel and very large blasts can hurt it".

| what reaches the track                     | result                                                        |
|--------------------------------------------|---------------------------------------------------------------|
| direct hit, any HE shell that marks it     | breaks the track in few hits (1 to 3 by shell and tank class) |
| near burst, shell that is not massive      | never breaks the track on its own                             |
| near burst, very large shell or charge     | damages the track; can break it                               |
| fragments                                  | damage the track a little; add up with other damage           |

My reading, to be set when built: "massive" = the 150 mm class and larger (filler of about 5 kg and up),
plus bombs and demolition charges; 105 mm and smaller need the direct hit. Fragments need the fragment
system, which is planned and not built; until then that row has no effect. Option C is dropped: small shells
beside the track keep doing nothing (B9 stays as it is, on purpose). Tracks stay outside the wear pools.

### Step 6. Spread (B8)

| option | change                                                                                       |
|--------|----------------------------------------------------------------------------------------------|
| A      | wear adds up as a fixed share per hit by band (the average of today's dice), dice only for   |
| DECIDED| the last step                                                                                |
| B      | keep the dice, cap one hit at one step unless the plate is defeated                          |

Decided: A (owner: "6 option a"). Same average number of hits, far narrower range; a tank still does not die
on a known hit. It applies to all three pools.

## 4. Target table (B10): proposal, needs the owner's yes

Built from the rule already decided (plate an HE filler can defeat: 32 x filler kg ^ 1/3, in mm) and the bands
from r = that figure / plate. Figures are rounded and the fillers are typical ones; exact values per shell come
from the shell data when the table is used.

| shell       | filler, about | plate it defeats | light tank          | medium tank           | heavy tank          |
|-------------|---------------|------------------|---------------------|-----------------------|---------------------|
| 75 mm HE    | 0.7 kg        | 28 mm            | out in 2-4 hits     | wear only on side and | fittings only       |
|             |               |                  |                     | rear, 8-15 hits       |                     |
| 105 mm HE   | 1.5-2 kg      | 37-40 mm         | out in 1-2          | 4-8 hits              | 12-20 hits          |
| 150 mm HE   | 5-6 kg        | 55-58 mm         | out in 1            | 1-3 hits              | 4-8 hits            |

| track (after the step 5 rule)  | 75 mm              | 105 mm             | 150 mm             |
|--------------------------------|--------------------|--------------------|--------------------|
| direct hit, light / medium     | 1 / 1-2            | 1 / 1              | 1 / 1              |
| direct hit, heavy              | 2-3                | 1-2                | 1                  |
| burst within 1 m               | none               | none               | 1-2, heavy 2-3     |
| burst at 3 m                   | none               | none               | damage, no break   |

Engine from a burst on the ground: only inside the shell's strong zone and only when the engine deck or rear
plate is defeated; never at 3 m and beyond for 75 and 105 mm.

Face rule: the same shell needs fewer hits on the side and rear than on the front in the ratio of the plates,
and no face counts nothing.

## 5. Checks in the game after the steps (N-635)

| check                                                            | passes when                          |
|------------------------------------------------------------------|--------------------------------------|
| far burst behind each of T-70, Pz IV H, Tiger (75 and 150 mm)    | engine not broken at 3 m and beyond  |
| ten 105 mm side hits on a Pz IV H                                | wear shows, tank out inside the band |
| 105 mm beside a Pz IV H track, 1 m                               | track breaks inside the band         |
| 150 mm burst 1 m behind a Pz IV H                                | tank damaged, not out every time     |
| rifle and machine-gun fire on the engine deck area               | engine not broken                    |
| game.log after each                                              | no new script error, no alert        |

## 6. Open

- Not started; waits for the owner's word to begin.
- The tank rows of the target table in section 4 are still a proposal; the build tunes against them.
- Steps 3 (rear) and 4 (floor, option A) have no owner word; they follow the recommendation.
- Where "massive" starts for tracks (my reading: 150 mm class and up).
- The Tiger track rows for 105 and 150 mm in the current version are still missing from the run.

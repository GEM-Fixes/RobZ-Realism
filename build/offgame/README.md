# Off-game tests of the vehicle damage scripts

Runs the real script files of RobZ Realism outside the game and compares the result with the owner's decisions.
Nothing in the mod is written. It needs node, the tools folder (`C:/dev/as64/src/tools`) and the installed game (for the base files).

    node build/offgame/run.js                          all groups, about 1.5 minutes
    node build/offgame/run.js wear spall               only these groups
    node build/offgame/run.js --compare <older mod>    also lists every value that differs from an older copy, about 3 minutes
    node build/offgame/run.js --mod <folder>           test another copy of the mod
    node build/offgame/run.js --selftest               breaks values of each group in memory; every break must give a FAIL, about 8 minutes
    node build/offgame/run.js repair --all-modes       repair spots in co-op and missions as well (skirmish and multiplayer are the default)
    node build/offgame/run.js --json <file>            all checks and values as a file
    node build/offgame/run.js --list                   what each group is about

Exit code: 0 = all as expected, 1 = a FAIL, 2 = the test itself could not run.
Other places: set `ARSENAL_TOOLS` (tools folder) or `AS2_DIR` (game folder).
A copy for `--mod` or `--compare` may hold only some files. What is missing is read from the mod itself (from the `--mod` folder for `--compare`).

## Groups

| group        | what it checks                                                                                         | expected values from                               |
| ------------ | ------------------------------------------------------------------------------------------------------ | -------------------------------------------------- |
| static       | brackets, line ends, flags, tags, defines, parameters, events per unit, AS64+ copies (list below)      | engine rules, expected/static.json                 |
| wear         | hits of HE until a vehicle is out, by the plate tags; small HE never                                   | BALANCE.md                                         |
| pierce       | men and parts when a shell goes through                                                                | expected/pierce.json, taken before the spall build |
| modules      | red and black parts, gun, turret                                                                       | BALANCE.md, CHANGES.md                             |
| nearmiss     | HE bursts beside a vehicle                                                                             | BALANCE.md                                         |
| burst        | near bursts of 57 to 203 mm and rockets, small HE on the deck, on real armour shapes (list below)      | owner rules 2026-12-22, BALANCE.md 0zzzzzzzzzJ     |
| stall        | engine stall and stuck turret: times and overlaps                                                      | BALANCE.md, open item N-869                        |
| fire         | ammunition fire by load and place                                                                      | BALANCE.md                                         |
| bighe        | direct hits of 149 mm and more                                                                         | BALANCE.md, notes/robz-heavy-he-build-E.md         |
| crew         | roof machine gun, engine switch, dead engine, broken guns                                              | CHANGES.md, open items N-913 to N-918              |
| transmission | gearbox of every armoured car and half-track, none on trucks                                           | CHANGES.md                                         |
| charges      | Goliath and satchel on real armour shapes, also after a 20 mm hit (list below)                         | BALANCE.md 0zzzzzzzzzJ, open item N-849            |
| mines        | anti-tank mine under wheel, track, belly and engine and beside the hull; every car and truck                               | owner 2026-12-11, robz_mine.inc tables             |
| wheels       | what breaks a wheel, how many flat tyres stop a vehicle                                                | CHANGES.md, BALANCE.md                             |
| spall        | men, parts, fire and shock after a spall                                                               | notes/robz-spalling-numbers.md, own arithmetic     |
| repair       | a soldier can reach a repair spot of every part, all vehicles and guns                                 | owner 2026-12-22                                   |
| cards        | buy lists of every year: no hidden cards, no capital letters in card contents                          | open item N-873                                    |
| ground       | trenches under HE, smoke and WP on the grounds, end of the smoke screens, a burning man saved by water | none                                               |
| bots         | the bot script played outside the game: cards it asks for, seats in the team, flag table               | none                                               |

Three groups in more detail:

- `static`: also tags that are set and never cleared, `tagged` on a word of the props line, `{if work ...}` without a number, the
  number of flags, and the number of events of each unit (the engine allows 255).
- `burst`: a burst carries the words of the gun, as in the engine; guns without the word gun (105 mm gun2, 76 mm ZiS-3, 88 mm Flak 36)
  and the HVAR rocket are in. The first near burst never knocks out. After three bursts 105 mm is not worse than 150 mm for
  knock-out, engine and driver. Tracks and tyres are hit. HE of 20 and 57 mm on the deck of Sherman and T-34 never knocks out, 75 mm can.
- `charges`: energy steps of the charges; satchel beside, on and under the vehicle; one satchel 1 m beside breaks the track there on 18
  vehicles, heavy ones and full skirts included, and leaves the other track (N-902); Goliath, also 2 m beside Tiger and KV-1; a 20 mm hit
  first and then the satchel or Goliath still kills.

## How it works

- `lib.js` loads the scripts, spawns a unit, sends it an event (hit, shell through, blast, broken part) and reads the new state.
- Chances are exact in most groups: the rolls that matter are walked through yes and no and multiplied. No thousands of runs.
- Only `burst` (24 per cell, 48 in the comparisons), `charges` (20 per cell, 80 when a cell misses its limit) and `mines` (150, then 600) take samples, always with the same seed.
- `common.js` holds the test vehicles and shells. Shell words are read from the ammo files of the mod.
- The expected values stand in the group files. **After an owner decision, change them by hand from the decision, never from what came out.**
- `expected/make-pierce.js` made `expected/pierce.json` once from the scripts before 2026-12-22. Run it again only after a decided change of
  the penetration rows.
- `expected/static.json` lists places that were accepted on 2026-12-22. Only new places give a FAIL.

- `repair` works without the scripts. `repair-core.js` works out the places from the unit files in a process of its own, before the
  scripts are loaded. A part without a volume, with every place blocked, or with a blocked nearest place is a FAIL. The known
  exceptions (aircraft, spawners, ammunition boxes, 2 tractors without a gun) are the list `KNOWN` in `groups/repair.js`.
- `lib.js` tells two delays apart by the action, as the engine does. `iasim.js` itself goes by file and line.

- `spallgen/gen.js` makes the mod file `tank/safeties/safety_spall.inc` from the penetration rows of the tank class files. After a change
  of a `pierce_*__kill_*` number run it with `--write`. Without a word it only compares. Do not edit that mod file by hand.
- Known FAIL: none on 2026-12-22. Every FAIL is new. Repaired on 2026-12-22: the 4 in `spall` (a
  penetration or near burst stun ended a longer stun early), the 2 in `wheels` and the 1 in `static` (`robz_mine.inc`).

## Add a check

In the group file: `K.is(name, came out, expected, where)`, `K.near(name, came out, expected, tolerance, where)` or
`K.below(name, came out, highest, where)`. Use `K.value(name, value)` for a number that only `--compare` should watch.
A new group needs `about`, `run(S, K)` and `breaks`, and its name in `ORDER` in `run.js`.

## Limits

- It follows the engine source, it is not the game. Aim, flight, armour angle, animations, sound and texts on screen are not tested.
  A hit is given as "this shell on this volume from this side"; only `burst`, `charges` and `mines` use the real shape of the armour.
- Script words that the tool does not know are read as "no" and are listed at the end of a run (2026-12-22: `tex_mod`, `chassis`,
  `stuff_filled`).
- The flag count of `static` leaves out names that come in as macro parameters, so its limit is 118 instead of 128.
- One set of scripts needs about 600 MB of memory. A run stays near 1 GB and holds one set at a time.

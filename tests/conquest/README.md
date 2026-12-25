# The lists of AS64's Conquest mode

The mode (AS64 1.3.0) reads these lists and their names. All of it stands under the mod's `as64/` folder, which the original game never opens
and AS64 1.2.31 mounts: it reads the names with the other texts and does not use them, and it has no code for the lists. All of them
count when AS64 compares the files of two players, as every file of a mod does.

| File | What | Made |
|---|---|---|
| `as64/resource/set/multiplayer/conquest/atlas.set` | roads, sectors, their maps | by hand |
| `as64/resource/set/multiplayer/conquest/battalions.set` | the battalions without an `id` (AI players, older operations), then the points of a seat, the formations and the attached companies | by hand down to the line `; made by`, the rest by the program |
| `as64/resource/set/multiplayer/conquest/sections.set` | the sections: one to six units beside a formation and its company, at most 40 points. An AS64 without sections does not read it | by the program |
| `as64/resource/set/multiplayer/conquest/units_<list>.set` | cards that only Conquest sells: parachute squads and guns, captured tanks. Read after the year's list `units/units_<list>.set` | by hand |
| `as64/localization/#robz_conquest_cards.lng` | the names of these cards, in English as those of the other cards | by hand |
| `as64/localization/#robz_conquest.lng` | the names in English | by the program; the groups of the atlas and the old battalions by hand |
| `as64/localization/as64/#robz_conquest_<language>.lng` | the names that differ in that language | by the program |

## The Pacific

`atlas_pacific.set`, `battalions_pacific.set` and the cards of `units_*_pacific.set` stand beside the two lists, and their names in `#robz_conquest_pacific*.lng`
and `#robz_conquest_cards_pacific.lng`. AS64 reads them after the two lists. An AS64 that does not know them passes over them; put no fourth
road and none of the keys `picture`, `name` and `army` into `atlas.set`, which older ones would refuse. `make_conquest_lists.py` does not write these
files: change them by hand. The check reads them, and `--fix` writes `men` and `price` of every line. A new card of `units_*_pacific.set` needs a picture in
`as64/resource/interface/scene/unit_icon` and `unit_icon_small`.

## Change something

1. A formation, a line, a source: `plan.json` (one formation in a line). A name: `conquest_names.py`.
   `packs.json` has more formations and companies and all sections, ready as lists, with their names and sources.
   Give an army at least two sections that are not unique in every sector where it has a formation. The sections of the Pacific stand there too.
2. `python3 make_conquest_lists.py plan.json "../../robz realism mod 1.31.0"`
3. `python3 check_conquest_data.py "../../robz realism mod 1.31.0"` must end with "All correct."

After a new price or crew of a card steps 2 and 3 are enough; `--fix` in step 3 does the battalions without an `id`.
An `id` never changes: saves and running operations keep it.

`plan.json` has a table or a named assumption for each line (`from`, `sources`, `confidence`, `doubts`). Formations with `waits` need a sector
that does not exist yet (1941, the Black Sea, Italy, the Pacific) and stay out; `--waiting` takes them in.

A card that costs special points in a normal match costs MP in Conquest: `WORTH` in `make_conquest_lists.py` has the prices, from the mod's
own kill scores and price model (only the Typhoon controller's is an estimate). Cards of another year (the Romanians of 1942, the Italians of 1942 and 1943, the IS-2 of 1944 in 1945) are
notes of the check, no problems: AS64 brings them in Conquest only.

The cards `..._cq(<army>)` stand in `units_<list>.set`. Their parachute squads have no limit of one and wait 5 minutes, not 15. The first
company of the 82nd and 101st Airborne (1944, 1944-45) and of the 1st Parachute Brigade lands with them. An AS64 without that file does not
know the cards, and these lines cannot be bought there: the mode's players need the AS64 that has sections.

## The points of a seat

100 MP of a formation and its company at full strength are one point. The players of a side share their seats' points.
`make_conquest_lists.py` works the points out again each time and prints the table. For each year, with what a sector offers:

1. of `plan.json` alone, the formation in the middle of the list by price (the median) and the median attached company, together rounded to 10;
2. at least a third of the dearest formation and the two cheapest of its side on the same road, rounded up to 10: a team of three can then
   always take the dearest one.

| Year | Median formation | Median company | 1. | 2. | Points of a seat |
|---|---|---|---|---|---|
| 1942 | 195 | 36 | 230 | 220 (2nd New Zealand Division) | 230 |
| 1943 | 217 | 34.5 | 250 | 280 (24th Panzer Division) | 280 |
| 1944 | 248.5 | 49 | 300 | 380 (Panzer Lehr Division) | 380 |
| 1944-45 | 260 | 66 | 330 | 320 (1st SS Panzer Division) | 330 |
| 1945 | 251 | 65 | 320 | 320 (Panzer Division Müncheberg) | 320 |

A few very dear Panzer divisions would pull an average up; they do not move a median.

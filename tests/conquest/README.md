# The lists of AS64's Conquest mode

The mode (AS64 1.3.0) reads these lists and their names. All of it stands under the mod's `as64/` folder, which the original game never opens.
All of them count when AS64 compares the files of two players, as every file of a mod does.

| File | What | Made |
|---|---|---|
| `as64/resource/set/multiplayer/conquest/atlas.set` | roads, sectors, their maps | by hand |
| `as64/resource/set/multiplayer/conquest/battalions.set` | the battalions without an `id` (AI players, older operations), then the points of a seat, the formations and the attached companies | by hand down to the line `; made by`, the rest by the program |
| `as64/resource/set/multiplayer/conquest/sections.set` | the sections: one to six units beside a formation and its company, at most 40 points. An AS64 without sections does not read it | by the program |
| `as64/resource/set/multiplayer/conquest/sections_supply.set` | the ammunition section of each army, one more choice beside those of `sections.set`. Only an AS64 with a stock for each kind of round reads it | by the program |
| `as64/resource/set/multiplayer/conquest/supply.set` | the supply units of every battalion, also of those of the Pacific: trucks, half-tracks and crates with ammunition. An AS64 without the ammunition pool does not read it | by the program |
| `as64/resource/set/multiplayer/conquest/base_versions.set` | what each Veteran or Elite vehicle or gun is once its whole crew is gone: the base version with an ordinary crew. An AS64 without this rule does not read it | by `make_base_versions.py`: run it after a change of the battalions, the cards or the crews; `--check` tells whether that is needed |
| `as64/resource/set/multiplayer/conquest/high_command.set` | the maps of the mode High Command with their zones and flags. The maps with their missions `high_command*.mi` are in `as64/resource/map/multi/high_command/`. See `high_command_maps.md`. An AS64 without that mode does not read it | by `make_high_command_maps.py` |
| `as64/resource/set/multiplayer/conquest/units_<list>.set` | cards that only Conquest sells: parachute squads and guns, captured tanks, the British crate with special shells. Read after the year's list `units/units_<list>.set` | by hand |
| `as64/resource/set/multiplayer/conquest/designer.set` | switches the custom units on, and what a person decides about them. An AS64 without custom units does not read it | by hand |
| `as64/resource/set/multiplayer/conquest/designer_lists.set` | the custom units' groups and prices of equipment, weapons that are one kind, soldiers that are never on offer | by `make_designer.py` |
| `as64/localization/#robz_conquest_cards.lng` | the names of these cards, in English as those of the other cards | by hand |
| `as64/localization/as64/#robz_conquest_cards_<language>.lng` | the names of such cards in that language: a card stands in all eight files or in none | by hand |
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
   The last ones, `sec_<army>_engineering`, have no `sectors`: each army has its Mine Clearers in all its years and every sector. `title` gives them one name together.
   The other support sections and the ammunition of the companies come from `logistics.txt`, see "Support sections and ammunition".
   `supply.json` has the supply units of every battalion.
   `cards_by_year.json` says which card stands for a card name in a year (`names`), and which names have no card in a year (`left_out`).
   Lists may use the plain name; make_conquest_lists.py writes the name of the year.
2. `python3 make_conquest_lists.py plan.json "../../robz realism mod 1.31.0"`
3. `python3 check_conquest_data.py "../../robz realism mod 1.31.0"` must end with "All correct."
   Between steps 2 and 3 run `specialists.py`, the experience programs and `variety.py`, and last `python3 logistics.py "../../robz realism mod 1.31.0" "<game folder>"`:
   step 2 writes the lists anew and drops what those programs added.
4. `python3 check_supply_and_names.py "../../robz realism mod 1.31.0" "<game folder>"` too: every weapon can be resupplied and everything has a name.
5. `python3 check_resupply_exact.py "../../robz realism mod 1.31.0" "<game folder>"` after a change of rounds, loads or supply rows: the game's own resupply rules, unit by unit. One to four minutes, run it alone.

After a new price or crew of a card steps 2 and 3 are enough; `--fix` in step 3 does the battalions without an `id`.
An `id` never changes: saves and running operations keep it.

A line belongs to the unit that the formation names (`real_unit`, `unit/...`). `from` other than `battalion` (in packs.json and in the Pacific: `attached`) says that
a higher unit gave it. When one card comes from both, write two lines, never one with the sum.

`plan.json` has a table or a named assumption for each line (`from`, `sources`, `confidence`, `doubts`). Formations with `waits` need a sector
that does not exist yet (1941, the Black Sea, Italy, the Pacific) and stay out; `--waiting` takes them in.

A card that costs special points in a normal match costs MP in Conquest: `WORTH` in `make_conquest_lists.py` has the prices, from the mod's
own kill scores and price model (only the Typhoon controller's is an estimate). Cards of another year (the Romanians of 1942, the Italians of 1942 and 1943, the IS-2 of 1944 in 1945) are
notes of the check, no problems: AS64 brings them in Conquest only.

The cards `..._cq(<army>)` stand in `units_<list>.set`. Their parachute squads have no limit of one and wait 5 minutes, not 15. The first
company of the 82nd and 101st Airborne (1944, 1944-45) and of the 1st Parachute Brigade lands with them. An AS64 without that file does not
know the cards, and these lines cannot be bought there: the mode's players need the AS64 that has sections.

## The Tunnel Diggers

In an AS64 with its own tunnels a Tunnel Digger card has two men for 120 MP, without them one man for 150 MP. So each line of these cards stands twice, in `(mod not "as64_tunnels" ...)`
and `(mod "as64_tunnels" ...)`. `both_tunnels` in `check_conquest_data.py` writes the two: the programs here call it, and after a change by hand do the same. The game refuses a `(mod ...)`
in a `(mod ...)`, so none of these lines may stand in `(mod "as64_long_lists" ...)`.
The cards themselves are changed at the end of `units_44-45.set` and `units_45.set`. The copies of the soldier keep his perk in its block (`perk_mods` in `experience.py`).
The checks read all lists with the tunnels, and the men and prices once more without them. `--fix` leaves the lines for AS64 without tunnels alone.

## The supply units

`supply.json` has the purchase cards of each army and one group for the formations that share a table. A formation stands in one group, and a row of the group
counts for its years. A new formation, also one of the Pacific, needs a group: without it the program stops and names it.

- Every battalion has in each of its years at least 2 heavy trucks (`..._art`, small arms ammunition and shells) and 3 crates of each kind (infantry,
  artillery, special). The program adds them, and the check looks for them. A row says only what is more than that.
- The ammunition section is a choice of the player, not a part of every battalion: 2 more heavy trucks (`AMMO_SECTION`) in the place of the section, for no points.
  Each army has one, in every sector. The program writes it into `sections_supply.set`, not into `sections.set`: an AS64 with sections but without supply units
  refuses the role `supply` there and switches the mode off. The names are in `supply.json`.
- The tables count wagons, lorries and men, the mod has trucks: a lorry of 2 tons or more for ammunition is a heavy truck, a lighter one an infantry truck, 4 wagons with
  two horses are an infantry truck, 4 of 9 cargo lorries count, at most 6 of a kind. These rules are assumptions.
- `bearers` are teams on foot. Each one is one more infantry crate: two men move a crate, and no soldier of the mod carries ammunition for others.
- A row without `sources` has no number in any source that could be opened.
- What a card supplies is read from its entity. `np_sdkfz251_1_late_single` (the Wehrmacht's half-track of 1944) supplies nothing.

| Group | Heavy trucks | Infantry trucks | Half-tracks | Infantry crates |
|---|---|---|---|---|
| German infantry and Jäger, 1942 | 2 | 2 | 0 | 3 |
| German infantry and Jäger, 1943 to 1945 | 2 | 4 | 0 | 3 |
| Volksgrenadiers, 1944-45 to 1945 | 2 | 5 | 0 | 3 |
| German motorised infantry, 1941 to 1943 | 2 | 3 | 0 | 3 |
| Panzer and Panzergrenadier divisions, 1942 to 1945 | 2 | 0 | 0 | 3 |
| German parachute and mountain troops, 1942 to 1945 | 2 | 0 | 0 | 3 |
| Waffen-SS, 1941 to 1945 | 2 | 0 | 0 | 3 |
| Italy, Romania and Hungary, 1942 to 1945 | 2 | 0 | 0 | 3 |
| Finnish Jäger, 1944 | 2 | 1 | 0 | 6 |
| Japanese infantry, 1942 to 1945 | 2 | 0 | 0 | 9 |
| Japanese naval, parachute and tank troops, 1942 to 1945 | 2 | 0 | 0 | 3 |
| US infantry, 1942 | 3 | 2 | 0 | 6 |
| US infantry, 1943 to 1945 | 3 | 1 | 0 | 6 |
| US armored infantry, 1942 | 4 | 0 | 3 | 3 |
| US armored infantry, 1943 to 1945 | 4 | 0 | 1 | 3 |
| US tank battalions, 1944 to 1945 | 6 | 0 | 0 | 3 |
| US parachute infantry, 1943 to 1944 | 2 | 0 | 0 | 3 |
| US parachute infantry, 1944-45 to 1945 | 2 | 0 | 0 | 5 |
| US Marines, Rangers, cavalry and special units, 1942 to 1945 | 2 | 0 | 0 | 3 |
| Commonwealth infantry, 1941 to 1942 | 2 | 6 | 0 | 3 |
| Commonwealth infantry, 1943 to 1945 | 2 | 6 | 0 | 3 |
| Armoured divisions with a motor battalion, 1942 to 1945 | 6 | 6 | 0 | 3 |
| Tank and armoured brigades, 1942 to 1945 | 6 | 0 | 0 | 3 |
| Commonwealth airborne troops, 1943 to 1945 | 4 | 2 | 0 | 3 |
| Commandos and Chindits, 1944 to 1945 | 2 | 0 | 0 | 3 |
| Soviet and Polish rifle troops, 1941 | 2 | 2 | 0 | 3 |
| Soviet and Polish rifle troops, 1942 to 1945 | 2 | 1 | 0 | 3 |
| Soviet mechanised brigades, 1943 to 1945 | 2 | 0 | 0 | 3 |
| Soviet tank brigades, 1942 | 2 | 6 | 0 | 3 |
| Soviet tank brigades, 1943 to 1945 | 6 | 0 | 0 | 3 |
| Soviet heavy tanks and assault engineers, 1942 to 1945 | 2 | 0 | 0 | 3 |

Artillery and special crates: 3 each. The supply units cost a side no points, and the men and points of a battalion do not count them.

## Support sections and ammunition

`logistics.py` works on the finished lists, adds what is missing and changes nothing in a second run. `logistics.txt` is its table. `--check` writes nothing and
ends with 1 when something is missing, `--list` prints the decision for each company and section. Run it after every program that changes lines of `battalions*.set` or `sections.set`.

Every army has these sections in every sector and every year in which it has a formation. They have no real table.

| Section | Id | What it brings |
|---|---|---|
| Ammunition | `sec_<army>_ammo` | 2 heavy ammunition trucks |
| Mine Clearers | `sec_<army>_engineering` | 2 mine disposal teams. The id is older than the name and stays |
| Mine Layers | `sec_<army>_mine_layers` | 2 anti-tank and 2 anti-personnel miner teams, with the training of the Mine Clearers where such a card exists (one level more or less) |
| Trench Diggers | `sec_<army>_trench_diggers` | 4 teams of two men. In `(mod "as64_trenches" ...)`: only AS64 with trenches knows the cards |
| Engineering Trucks | `sec_<army>_engineer_trucks` | 2 trucks with engineering stores |
| Fuel Trucks | `sec_<army>_fuel` | 2 trucks with fuel |

The normal list of 1942 has no miner, digger or engineering truck card for the Guards. `units_42.set` adds these cards for Conquest.

### Ammunition of the companies

The small ammunition sources (infantry truck, infantry crate) refill small arms and guns up to 47 mm. Guns of 50 mm and more, rocket launchers and mortars from
107 mm need a heavy truck (`..._art`) or an artillery crate. The program takes this from the exact resupply of `check_resupply_exact.py`, weapon by weapon.
A supply unit is a line with the role `transport`, last in its block.

| Company or section | Ammunition |
|---|---|
| Company with 1 to 6 units that need shells | 1 heavy truck |
| 7 to 16 such units | 2 heavy trucks |
| 17 and more | 3 heavy trucks |
| The same, but parachute, glider, boat, cut off, jungle or mountain (`[crates]`), or Japanese without vehicles | 1 to 3 artillery crates, and infantry crates from 6 infantry units on |
| A heavy truck would cost more than 15 % of the company | artillery crates |
| Its trucks carry infantry ammunition only | that many of them become heavy trucks |
| A third of the units has small arms that the heavy truck does not refill (some minor Axis and captured rifles) | infantry crates too |
| No shells, but guns up to 47 mm, two or more heavy weapons, or 8 units of infantry | 1 infantry truck, 2 for more than 16 units; on foot infantry crates |
| Small group without heavy weapons | none |
| Section with 3 tanks or 2 guns that need shells, at most 40 points with it | 1 heavy truck, or 1 artillery crate when the truck costs more than 15 % |
| Any other section | none |

2026-12-31 owner: "Allow unlimited lines per company, section, battalion. Then do it". The AS64 branch conquest-unlimited-lines has no limit of lines; only
the 40 points of a section stay. AS64 1.3.5 and older take 36 lines of a formation, 6 of a company, 3 lines and 6 units of a section and 8 of a supply list, and
refuse every list of the mod when one block has more. So the lines above these numbers stand at the end of their block in a part of their own:

    (mod "as64_long_lists"
    {transport "ammo_box_ger_art" 1 1 2 75}
    )

An older AS64 passes such a part over. `check_conquest_data.py` reports a block that is too long without it; `split_list()` there writes the part.

The number of trucks is a choice of the game, not taken from a table.

## Platoon skills, replacements and year units

`variety.py` gives each platoon its skill, the replacements the skill of the weakest infantry squad, some formations other squads, and every card the
vehicle and soldier of its year. `variety.json` is its table, with a value and a source or estimate for each formation. A second run changes nothing.

    python3 variety.py "../../robz realism mod 1.31.0" --dry      figures only
    python3 variety.py "../../robz realism mod 1.31.0"            writes the lists
    python3 logistics.py "../../robz realism mod 1.31.0" "<game folder>"
    python3 check_variety.py "../../robz realism mod 1.31.0"      must end with "All correct."
    python3 check_balance.py "../../robz realism mod 1.31.0"

The rules stand at the top of `variety.py`. It never deletes a card or a soldier, because older saves use them.

## Custom units

A player can change the soldiers and the equipment of his own squads in the modes Battlegroup and High Command. AS64 takes the soldiers, weapons
and prices from the squads of each formation, so a new squad or soldier needs no line here. The format is in AS64's guide MODDING.md, "Custom units".

    python3 make_designer.py "../../robz realism mod 1.31.0"                         writes designer_lists.set, in one minute
    python3 make_designer.py "../../robz realism mod 1.31.0" --check                 is it up to date?
    python3 check_conquest_data.py "../../robz realism mod 1.31.0" --designer        checks both files, then searches for designs that are too good: one minute
    python3 check_conquest_data.py "../../robz realism mod 1.31.0" --offer rus_322_rifle 43     who is on offer for each squad of a formation, who is not, and why

- Run `make_designer.py` after a new weapon, grenade or soldier. The tables at its top are what a person decides: the price of an anti-tank
  grenade by the armour that it goes through, of a Panzerfaust by its range, of tools, which weapons are one kind, who is never on offer.
- `designer.set` is read after `designer_lists.set` and counts more. Write changes there, not in the other file.
- The search takes each normal squad of a formation and makes it again from every other card of the same formation, with the soldiers on offer
  that are as good or better and cheaper. What it finds at a lower price is a wrong price somewhere: of a soldier, of a card or of a thing.
  Cards with a price by hand (miners, trench and tunnel diggers, sappers in pairs) are in a list of their own.
- `designer.py` has the rules of AS64 for prices and limits (Designer.cpp, DesignerLists.cpp). It is in AS64's repository too: change both.
- Nothing of this changes a soldier, a card or a price of RobZ.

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

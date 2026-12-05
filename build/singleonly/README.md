# build/singleonly - single-only units for the RobZ single-player missions

Rules: notes/robz-single-only-guidelines.md. Results: notes/robz-singleplayer-missions.md part 12.
Needs node and the ARSENAL tools repo at C:/dev/as64/src/tools (vfs and entity index). Writes only in the mod tree.

| step | script    | does                                                              | writes                      |
|------|-----------|-------------------------------------------------------------------|-----------------------------|
| 1    | roles.js  | role / swap table of the base breeds the missions use             | roles.json, roles.md (here) |
| 2    | gen.js    | single-only breeds from roles.json (clone of a RobZ breed, icon)  | set/breed/mp/*/single_only/ |
| 3    | apply.js  | missions -> swapped / single-only breeds; ammunition lines;       | 0.mi, .lng, sdkfz232.def,   |
|      |           | tutorial units copy; sdkfz232 own load; reinf_arty_hint text      | skirmish_units(tutorial).mi |
| 4    | vehicles.js | mission vehicles, guns, planes, boats: twin swap (b) or single-   | -vehicle/single_only/,      |
|      |           | only copy (c) from the base def + donor; crew links, inventory    | 0.mi; vehicles.json/.md,    |
|      |           | ammunition, TexMod (guidelines part 8; table VEH in the script)   | vehicles-last.txt (here)    |
| 5    | verify.js | references, braces, single-only files, isolation, TexMod fit (at  | nothing                     |
|      |           | most 141 not fitting), single-only vehicle defs, crew links and   |                             |
|      |           | inventory shells of the swapped / single-only units               |                             |

gen.js also applies the KIT table (guidelines part 9): the base kit weapons as RobZ kit lines in the single-only
breeds. ammofit.js = which items a unit's guns take; places.js = crew place names of a def. vehicles.js -v prints
each inventory decision, --dump <dir> writes a copy of each planned def there for review.
Order: node roles.js && node gen.js && node apply.js && node vehicles.js && node verify.js
Every script but verify takes --check (writes nothing, exit 1 when there is work or a problem). A second run of
gen.js / apply.js changes nothing; roles.js keeps its last table when no base breed is left in the missions.
lib.js holds paths, the mission year table, weapon class and tier rules, byte-safe edit helpers (latin1, each line
keeps its own end) and the guard that refuses a write outside the mod tree. texfit.js is the TexMod check of the
spmissions job as a module. Set TEMP / TMP to a big drive (E:/arsenal-tmp) before a run. Everything [T].

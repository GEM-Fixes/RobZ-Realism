# build/singleonly - single-only units for the RobZ single-player missions

Rules: notes/robz-single-only-guidelines.md. Results: notes/robz-singleplayer-missions.md parts 12-14.
Needs node and the ARSENAL tools repo at C:/dev/as64/src/tools (vfs and entity index). Writes only in the mod tree.

Since job spinplace (2026-12-05, guidelines parts 10 and 11) the missions use the ORIGINAL base breeds and units,
updated in place (a mod file at the base path). apply.js and vehicles.js are superseded: they refuse to run without
--legacy (a rerun would redo the swaps). gen.js still writes the single-only breeds, which nothing references now.

| step | script      | does                                                              | writes                      |
|------|-------------|-------------------------------------------------------------------|-----------------------------|
| 1    | roles.js    | role / swap table of the base breeds the missions use             | roles.json, roles.md (here) |
| -    | gen.js      | single-only breeds (part 3, unused since spinplace)               | set/breed/mp/*/single_only/ |
| -    | apply.js    | LEGACY (--legacy): missions -> swapped / single-only breeds       | 0.mi, .lng, sdkfz232.def    |
| -    | vehicles.js | LEGACY (--legacy): twin swap / single-only vehicle copies         | -vehicle/single_only/, 0.mi |
| 2    | weapon.js   | RobZ weapon / shell files for the single-only guns from real      | gun/88mm_flak41,            |
|      |             | figures (88mm_flak41, 120mm_l50, bullet120.l50.fg; part 11)       | gun/120mm_l50, shell/       |
| 3    | inplace.js  | missions back to the old breed / unit / crew-link text; mission   | 0.mi, set/breed/<base>.set, |
|      |             | ammunition of the weapon.js guns; breeds in place (only the       | -vehicle/<base def>;        |
|      |             | {inventory} block RobZ); units in place (RobZ gun, load, crash    | inplace.json,               |
|      |             | class, donor armour and load tags; part 10)                       | inplace-last.txt (here)     |
| 4    | integrate.js| the mod Vanilla Skirmish Missions for RobZ (bro918, Workshop      | 0.mi, 18 breeds, 8 weapon / |
|      |             | 2299577549): its 18 missing breeds copied; 3-way merge of the 50  | ammo files, 4 defs;         |
|      |             | missions (base = git 71c7d1db6, mod wins conflicts); item renames,| integrate.json,             |
|      |             | flak41 rounds, new wrong-kind lines out; plane guns / rockets /   | integrate-last.txt (here)   |
|      |             | bombs, flak41 mass 11200 + g4 (job spintegrate, part 15)          |                             |
| 5    | remain.js   | what was still open (job spremain, part 16): TexMod lines the     | 0.mi, 2 .lng, 3 bomb files, |
|      |             | engine clears commented out, zone mission_inf -> mission_inf_act, | gun/23mm_vya, il-2 / bf109g |
|      |             | 2 text keys [E], bf109g bomb line out, bombs on real figures,     | defs, tank_unarmed.ext;     |
|      |             | Il-2 VYa-23, tank_unarmed props; counts mission ammunition fit    | remain.json, remain-last.txt|
| 6    | verify.js   | references, braces, single-only files, isolation, TexMod fit      | nothing                     |
|      |             | (lines on in-place breeds counted apart), crew links and shells   |                             |
|      |             | of the in-place units, breed token diff against the base file;    |                             |
|      |             | part 8: the integrate.js files and the flak41 values; part 9:     |                             |
|      |             | mission ammunition fit, TexMod left 0, the remain.js edits        |                             |

ammofit.js = which items a unit's guns take; places.js = crew place names of a def. inplace.js --dump <dir> writes a
copy of each planned breed and def there for review.
Order: node roles.js && node weapon.js && node inplace.js && node integrate.js && node remain.js && node verify.js
(integrate.js after inplace.js: inplace.js rewrites the in-place defs from the base text; integrate.js puts its
lines back)
Every script but verify takes --check (writes nothing, exit 1 when there is work or a problem). A second run of
weapon.js / inplace.js / integrate.js / remain.js changes nothing; roles.js keeps its last table when no base breed is
left in
the missions.
inplace.json counts only what the last run changed (a rerun shows 0 mission lines).
lib.js holds paths, the mission year table, weapon class and tier rules, byte-safe edit helpers (latin1, each line
keeps its own end) and the guard that refuses a write outside the mod tree. texfit.js is the TexMod check of the
spmissions job as a module. Set TEMP / TMP to a big drive (E:/arsenal-tmp) before a run. Everything [T].

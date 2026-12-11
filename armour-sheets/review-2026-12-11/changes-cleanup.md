# Wave 28 model fix, clean-up pass after the second wave (2026-12-11)

Owner words: items 2-6 "do as you think for these" (owner delegated the second-wave follow-up questions to the
coordinator); item 8 "flame pz 3 does have the main gun flame thrower". Every edit carries a dated comment with the
quote, the reason and Was: <old>. Nothing was run in the game. Nothing committed. No x files, shared files
(properties/*.ext, robz/*.inc, scripts, set files), mantlets, Black Prince or off-limits units of WAVE2.md touched.
No cast part is among the values changed (pz1b engine is a box, not an A1 cast part).

Backups: E:\RobZ Realism\backups\modelfix\cleanup\<path rel MOD> (11 files). Scripts: E:\arsenal-tmp\wave28\FIX\
cleanup\ scan.js (item 1), a8b.js (item 4), m7518fit.js (item 3), edit.js (all edits: latin1, CRLF kept, anchors
matched once, file re-read before write). Before json: FIX\cleanup\before\-vehicle\ (46 defs, one armorview run).
After sheets: review-2026-12-11\after\<kind>\ (11 defs, one run); json FIX\cleanup\after\.
Checks: avdiff before/after per def (below), defcheck (no finding on these defs; 2 old flashlight findings only),
every after PNG looked at (8 by eye; hetzer_ss, jagdpanther_ss, pz1b_ger2 have rows identical to their sisters).

## Changes (all under resource/entity/-vehicle/)

| item | unit (file)                 | old -> new                                  | tag  | why / source               |
|------|-----------------------------|---------------------------------------------|------|----------------------------|
| 2    | hetzer, hetzer_ss           | hetzer_body.inc: (define "robz_breech_box"  | [I]  | BREECH.md norm 61-90 mm;   |
|      | (tank_medium/hetzer/hetzer_ | {Box 10 7 7}) before ("armor_spa_light")    |      | the inc reads tank.ext     |
|      | body.inc)                   | gun_breech 0.5 m cube -> 0.50 x 0.35 x      |      | again so the def define    |
|      |                             | 0.35 m place -5 -0.17 0 kept; interior true |      | was reset breech.js line   |
|      |                             |                                             |      | unchanged                  |
| 2    | jagdpanther,                | jagdpanther_body.inc: define {Box 7 7 10}   | [I]  | as above, 88 mm (bore      |
|      | jagdpanther_ss              | before ("armor_spa_heavy"); place Position  |      | along bone z); -8 was      |
|      | (jagdpanther_body.inc +     | 0.06 -0.64 -8 -> -5 (old line commented)    |      | only for the cube; -5 =    |
|      | both defs)                  | interior true                               |      | breech.js and              |
|      |                             |                                             |      | jagdpanther_vet            |
| 3    | m7518 (m7518.mdl body1)     | body1 {Box .. 14.2131} centre z -5.2171 ->  | [I]  | see note 3                 |
|      |                             | {Box .. 14.3837} centre z -5.1318 (top      |      |                            |
|      |                             | +0.17, bottom unchanged); crew, inventory   |      |                            |
|      |                             | interior false -> true                      |      |                            |
| 4    | pz1b, pz1b_ger2             | ("armor_engine" t(10)) -> t(5) (old         | [I]  | light armour figure; A8    |
|      |                             | commented) engine 10 -> 5 on all six faces  |      | 10 rose above front 5 /    |
|      |                             |                                             |      | rear 6                     |
| 5    | sdkfz303                    | {volume "<x>" {Box 6 6 6}} for              | [I]  | see note 5                 |
|      |                             | internal_components, turret_drive,          |      |                            |
|      |                             | vertical_drive, transmission: 0.5 m -> 0.3  |      |                            |
|      |                             | m                                           |      |                            |
| 6    | zsu37                       | dead {volume "fuel" {thickness 1}} block    |      | zsu37.mdl has no fuel      |
|      |                             | commented out (kept)                        |      | volume under any name      |
|      |                             |                                             |      | (note 6)                   |
| 8    | pz3_m_flamer                | ("robz_breech_none") commented; define      | [I]  | flame projector is the     |
|      |                             | {Box 10 7 7} before ("armor_medium");       |      | main gun; breech.js line   |
|      |                             | place {Bone "gun_rot"} {Position -8 -0.06   |      | -5, set -8 as sister       |
|      |                             | -0.92} gun_breech: no hit -> 25 (own line   |      | pz3_m (narrow turret       |
|      |                             | kept), box on gun_rot                       |      | front); interior true      |
| 8    | flammpz38                   | ("robz_breech_none") commented; define      | [I]  | coordinator pick, same     |
|      |                             | {Box 10 7 7} before ("armor_spa_light");    |      | reading; place = hetzer    |
|      |                             | place {Bone "gun_rot"} {Position -5 -0.17   |      | (same hetzer.mdl,          |
|      |                             | 0} gun_breech: no hit -> 25 (area gun)      |      | breech.js) interior true   |

avdiff (before -> after): hetzer(_ss), jagdpanther(_ss), sdkfz303, zsu37: 0 rows (size / place / dead block only;
json shows gun_breech 0.50x0.35x0.35 m interior, sdkfz303 boxes 0.30 m interior). pz1b(_ger2): 6 MM engine 10 -> 5.
pz3_m_flamer, flammpz38: GONE additional_components/gun_breech, NEW <gun_rot>/gun_breech 25 (14 rows each).
m7518: INT crew and inventory false -> true (2 rows).

Note 3 (m7518, W0759): the place form cannot do it. The crew (1.1 m) and inventory (0.86 m) boxes are taller than
body1 (0.71 m) and body2 (0.64 m), so every place inside the hull crosses the seam; the sheet showed them through a
3 mm slit between body1 top (z 1.89) and body2 bottom (z 1.95, body bone units; body1 also tilts 0.0035). So body1
top was raised 0.17 units to overlap body2 (text box in m7518.mdl, a unit file used only by m7518.def; values,
bottom, length, width unchanged). Crew / inventory keep their mdl place. This is a deviation from "place form":
review it.
Note 5 (sdkfz303): new_components writes {Box 10 10 10} itself (no define), so the def-level shape line is the only
mechanism without a shared-file change. A later Box replaces the macro shape (eGameEntityVolumeGeneric.cpp:76-80),
which also writes one "Volume '<name>' box already configured!" warning per box to game.log at load (4 lines per
spawn of the unit); harmless, but log triage will show them. A define like robz_breech_box for these four boxes in
tank_unarmed.ext would avoid the warning (shared file: request, not done).
Note 6 (zsu37): mdl volumes are body1, body2, engine, gun, inventory, ram, trackleft, trackright, turret1-8; no
fuel volume under another name. The FuelBag line {fuel "fuel"} names the fuel kind (as tank_unarmed.ext:10), not a
volume, so commenting the block out changes nothing in game.

## Item 4: other second-wave A8 changes vs the thickest hull plate

229 defs carry the A8 comment (212 files, incs expanded to their defs). New engine figure from the A8 line, thickest
hull plate = max mm of body* / hull* rows in P\json\data (a8.tsv). No def has the engine figure ABOVE its thickest
hull plate. Closest (engine / thickest hull): ho-ha3mgun(_single) 5 / 8, sdkfz4 5 / 8, ha-go and ke-nu 10 / 12,
m18 10 / 12.7, lvt4 10 / 12.7, pz1 and pz1_ger2 10 / 13 (A8 lowered pz1 from 12 to 10), t20(_fin) engine 10 /
hull 10 (equal, not above; A8 line there is a comment only). pz1 / pz1_ger2 are the same case as pz1b (Panzer I
hull 13 front, thinner rear) but not above the thickest plate, so left at 10: question below.

## x file follow-ups (not changed)

- m7518_xx.mdl:365 body1 is the same box (copied from the living mdl, wreck job 4): copy the new Box height 14.3837
  and centre z -5.1318 for parity; the wreck has no crew / inventory, so nothing shows there either way.
- pz1b_x / pz1b_xx: engine block empty, nothing to copy. hetzer_x/_xx, jagdpanther_x/_xx, zsu37_xx, sdkfz303,
  pz3_m_flamer, flammpz38: no gun_breech, fuel or new_components lines in the wreck files: none.

## Open / for the owner (one line each)

- m7518: body1 raised 0.17 units in the mdl instead of a place line (note 3): accept?
- sdkfz303: four "box already configured" log warnings per unit from the def shape lines: accept, or add a size
  define for internal_components / turret_drive / vertical_drive / transmission in tank_unarmed.ext (shared)?
- pz1, pz1_ger2: engine 10 against 13 / thin rear plates, same as pz1b: set 5 as well?
- pz3_m_flamer keeps its own gun_breech 25 (sister pz3_m also 25); the gun volume of the flamer reads 6 (dummy
  tube): use 6 for the breech instead?

## Item 1: cross-batch check of shared .mdl / .inc files

146 files changed by the second wave (all .mdl / .inc in backups\modelfix\*-w2; picks\ holds defs only). Users =
every def in the mod whose {Extension} (through its includes) names the file, or that includes the inc (5610
extension lines scanned; no def extends another def). 200 defs use them, 0 x / wreck defs among them. Per user def:
the volume names new in the mdl / inc and the names the batch added to its own defs must appear in the def text
(own block or a name() macro argument); names gone from the mdl (A9 renames) must not appear.
Result: 0 defs outside an editing batch miss a line or name an old capitalised name. The 35 outside defs (users that
the batch did not edit itself, mostly sisters reached through a changed body inc) were drawn in one armorview run:
every new volume reads its intended figure (mgun* 6, gun_breech own / area gun), no problems, none reads 0.
In-batch defs reported by the script as "missing" engine / crew / inventory (m15_contraereo, P40, m1139, m149(_vet),
m7518, m9053(_vet), sig33b) are A9 renames of volumes whose values come from the class macros: not missing.
Fixed: 0. Skipped: 0 (no off-limits unit, towed gun, MG stand or x def is a user of these files).

State codes: ok = every user def carries the lines; in = all users are defs the batch edited itself.

| batch | file (rel resource/entity/-vehicle)      | new / gone volumes     | defs (* = not batch-edited)      | state |
|-------|------------------------------------------|------------------------|----------------------------------|-------|
| 01    | btr/ab41/ab41.mdl                        | mgun2,turret / gone    | ab41                             | in    |
|       |                                          | Turret                 |                                  |       |
| 01    | btr/ba11/ba11.mdl                        | mgun                   | ba11                             | in    |
| 01    | btr/ho-ha3mgun/ho-ha3mgun_body.inc       | -                      | ho-ha3mgun*, ho-ha3mgun_single*  | ok    |
| 01    | btr/m3/m15.mdl                           | mgun1,mgun2            | np_m15a1                         | in    |
| 01    | btr/m3/m3_body.inc                       | -                      | m3*, m3_rus*, m3_rus_single*,    | ok    |
|       |                                          |                        | m3_single*                       |       |
| 01    | btr/m3_eng/m3_eng_body.inc               | -                      | m3_eng*, m3_eng_single*          | ok    |
| 01    | btr/m3_usa/m3_usa_body.inc               | -                      | m3_usa*, m3_usa_single*          | ok    |
| 02    | btr/m2halftrack/m2_2.mdl                 | ot_floor               | m2halftrack_2                    | in    |
| 02    | btr/np_sdkfz231/sdkfz231.mdl             | mgun                   | np_sdkfz231                      | in    |
| 02    | btr/np_sdkfz251_1/sdkfz251_16.mdl        | flamer1,flamer2        | np_sdkfz251_16                   | in    |
| 02    | car/np_sdkfz251_1/sdkfz251_16.mdl        | flamer1,flamer2        | np_sdkfz251_16                   | in    |
| 03    | btr/sdkfz251_1/sdkfz251_1_body.inc       | -                      | sdkfz251_1*, sdkfz251_1_single*  | ok    |
| 03    | btr/sdkfz251_1/sdkfz251_1_late_body.inc  | -                      | sdkfz251_1_late*,                | ok    |
|       |                                          |                        | sdkfz251_1_late_single*,         |       |
|       |                                          |                        | sdkfz251_1_late_ss*              |       |
| 08    | tank_heavy/centurion/centurion.mdl       | mgun1                  | centurion                        | in    |
| 08    | tank_heavy/chi-ri/chi-ri.mdl             | mgun,hull_mgun,        | chi-ri, chi-ri_2                 | in    |
|       |                                          | hull_gun               |                                  |       |
| 08    | tank_heavy/churchill_avre/               | mgun                   | churchill_avre                   | in    |
|       | churchill_avre.mdl                       |                        |                                  |       |
| 08    | tank_heavy/churchill_crocodile/          | mgun                   | churchill_crocodile              | in    |
|       | churchill_crocodile.mdl                  |                        |                                  |       |
| 08    | tank_heavy/churchill_mk_vii/             | mgun                   | churchill_kangaroo               | in    |
|       | churchill_kangaroo.mdl                   |                        |                                  |       |
| 08    | tank_heavy/churchill_mk_vii/             | mgun                   | churchill_mk_vii                 | in    |
|       | churchill_mk_vii.mdl                     |                        |                                  |       |
| 08    | tank_heavy/elefant/elefant.mdl           | mgun                   | elefant, elefant_ger2            | in    |
| 08    | tank_heavy/ho-ri/ho-ri.mdl               | hull_mgun,hull_gun     | ho-ri                            | in    |
| 08    | tank_heavy/ho-ri_1/ho-ri_1.mdl           | hull_gun,mgun          | ho-ri_1                          | in    |
| 08    | tank_heavy/is1/is1.mdl                   | mgun                   | is1, is1_guard                   | in    |
| 08    | tank_heavy/is1/is122.mdl                 | back_mgun,ring         | is122, is122_guard               | in    |
| 09    | tank_heavy/kv1/kv1.mdl                   | mgun1                  | kv1, kv1_42, kv1_guard           | in    |
| 09    | tank_heavy/kv1_41/kv-1s.mdl              | mgun1                  | kv1s, kv1s_42, kv1s_guard        | in    |
| 09    | tank_heavy/kv1_41/kv-1_1940.mdl          | mgun3                  | kv1_40                           | in    |
| 09    | tank_heavy/kv1_41/kv-1_1941.mdl          | mgun3                  | kv1_41                           | in    |
| 09    | tank_heavy/kv1_41/kv-8_1941.mdl          | mgun3                  | kv8_41                           | in    |
| 09    | tank_heavy/kv2/kv2.mdl                   | mgun                   | kv2                              | in    |
| 09    | tank_heavy/pzkpfw756/pzkpfw756.mdl       | mgun1                  | pzkpfw756                        | in    |
| 10    | tank_heavy/pz6bh/pz6bh_body.inc          | gun_breech             | pz6bh*, pz6bh_ss*                | ok    |
| 10    | tank_heavy/pz6e/pz6e.mdl                 | mgun                   | pz6e, pz6e_ger2, pz6e_hungarian  | in    |
| 10    | tank_heavy/pz6e_ace/pz6e.mdl             | mgun                   | pz6e_ace                         | in    |
| 10    | tank_heavy/pz6h/pz6h.mdl                 | mgun                   | pz6h                             | in    |
| 10    | tank_heavy/sturmtiger/sturmtiger.mdl     | mgun                   | sturmtiger                       | in    |
| 10    | tank_heavy/veteran_tiger/pz6e.mdl        | mgun                   | veteran_tiger                    | in    |
| 10    | tank_light/bt7/bt7_35.mdl                | mgun                   | bt7_35                           | in    |
| 10    | tank_light/bt7/bt7_35k.mdl               | mgun                   | bt7_35k                          | in    |
| 10    | tank_light/bt7/bt7_37_0.mdl              | mgun                   | bt7_37_0                         | in    |
| 10    | tank_light/bt7/bt7_37_1.mdl              | mgun                   | bt7_37_1                         | in    |
| 10    | tank_light/L35Lf/l35lf.mdl               | mgun1                  | l35lf                            | in    |
| 11    | tank_light/bt7a/bt7a.mdl                 | mgun                   | bt7a                             | in    |
| 11    | tank_light/chi-ha57/chi-ha57.mdl         | mgun                   | chi-ha57                         | in    |
| 11    | tank_light/ha-go/ha-go.mdl               | mgun1,mgun2            | ha-go                            | in    |
| 11    | tank_light/ke-nu/ke-nu.mdl               | mgun1,mgun2            | ke-nu                            | in    |
| 11    | tank_light/m15_contraereo/               | engine,inventory,crew  | m15_contraereo                   | in    |
|       | m15_contraereo.mdl                       | / gone Engine,         |                                  |       |
|       |                                          | Inventory,Crew         |                                  |       |
| 11    | tank_light/m24/m24.mdl                   | mgun_coaxial           | m24                              | in    |
| 11    | tank_light/m3stuart_early/m3stuartus.mdl | turret / gone Turret   | m3stuart_early*, m3stuart_eng*   | ok    |
| 11    | tank_light/m3stuart_early/               | turret,gun_breech /    | m3stuart_early*, m3stuart_eng*   | ok    |
|       | m3stuart_e_body.inc                      | gone Turret            |                                  |       |
| 11    | tank_light/m5a1/m5a1.mdl                 | mgun_coaxial           | m5a1, m5a1_eng                   | in    |
| 11    | tank_light/marder_3h/marder_3h.mdl       | mgun                   | marder_3h                        | in    |
| 12    | tank_light/marder_3m/marder_3m_body.inc  | gun_breech             | marder_3m*, marder_3m_ss*        | ok    |
| 12    | tank_light/matildamk1/matildamk1.mdl     | gun                    | matildamk1                       | in    |
| 12    | tank_light/mk7/mk7.mdl                   | mgun                   | mk7, mk7_43                      | in    |
| 12    | tank_light/p40/p40.mdl                   | crew,inventory / gone  | P40                              | in    |
|       |                                          | Crew,Inventory         |                                  |       |
| 12    | tank_light/pz1b/pz1b.mdl                 | mgun,mgun1             | pz1b, pz1b_ger2                  | in    |
| 12    | tank_light/pz2f/pz2f.mdl                 | mgun                   | pz2f                             | in    |
| 12    | tank_light/pzkpfw38t_b/pz38t.mdl         | mgun2                  | pzkpfw38t_b                      | in    |
| 12    | tank_light/shinhoto/chi-ha120.mdl        | mgun                   | chi-ha120                        | in    |
| 12    | tank_light/shinhoto/chi-ha47.mdl         | mgun,mgun3             | chi-ha47                         | in    |
| 12    | tank_light/ss-d/ss-d.mdl                 | mgun,mgun1             | ss-d, ss-ki*, ss-ki_single*      | ok    |
| 12    | tank_light/ss-d/ss-ki_body.inc           | mgun,mgun1             | ss-ki*, ss-ki_single*            | ok    |
| 12    | tank_light/t26/t-26_1939.mdl             | mgun1,mgun2            | t26                              | in    |
| 12    | tank_light/t70/t70.mdl                   | mgun                   | t70, t70_guard                   | in    |
| 12    | tank_light/tacam_r2/tacam_r2.mdl         | mgun1                  | tacam_r2                         | in    |
| 13    | tank_light/toldi1/toldi1.mdl             | mgun1                  | toldi1                           | in    |
| 13    | tank_light/toldi1/toldi1_rocket.mdl      | mgun1                  | toldi1_rocket                    | in    |
| 13    | tank_light/zis30/zis30.mdl               | mgun                   | zis_30                           | in    |
| 13    | tank_medium/chi-he/chi-he.mdl            | mgun1,mgun3            | chi-he                           | in    |
| 13    | tank_medium/chi-nu/chi-nu.mdl            | mgun1                  | chi-nu                           | in    |
| 13    | tank_medium/chi-to/chi-to.mdl            | mgun                   | chi-to, chi-to_2                 | in    |
| 13    | tank_medium/cometa34/cometa34.mdl        | mgun                   | cometa34, cometa34_elite_gun     | in    |
| 13    | tank_medium/cromwell_mk_vi/              | mgun                   | cromwell_mk_vi, cromwell_mk_viii | in    |
|       | cromwell_mk_vi.mdl                       |                        |                                  |       |
| 13    | tank_medium/cromwell_mk_vii/             | mgun                   | cromwell_mk_iv, cromwell_mk_vii  | in    |
|       | cromwell_mk_vii.mdl                      |                        |                                  |       |
| 13    | tank_medium/grant_m3/grant_m3.mdl        | mgun01,mgun            | grant_m3*, grant_m3r*            | ok    |
| 13    | tank_medium/grant_m3/grant_m3_body.inc   | gun_breech,mgun01,mgun | grant_m3*, grant_m3r*            | ok    |
| 14    | tank_medium/ho-i/ho-i.mdl                | mgun1                  | ho-i                             | in    |
| 14    | tank_medium/jagdpanther/jagdpanther.mdl  | mgun                   | jagdpanther, jagdpanther_ss,     | in    |
|       |                                          |                        | jagdpanther_vet                  |       |
| 14    | tank_medium/jagdpanzer_iv_l48/           | gun_breech             | jagdpanzer_iv_l48*,              | ok    |
|       | jagdpanzer_iv_l48_body.inc               |                        | jagdpanzer_iv_l48_ss*            |       |
| 14    | tank_medium/kblitz/kblitz.mdl            | mgun                   | kblitz                           | in    |
| 14    | tank_medium/m1139/m1139.mdl              | mgun,inventory,crew /  | m1139                            | in    |
|       |                                          | gone Inventory,Crew    |                                  |       |
| 14    | tank_medium/m149/m149.mdl                | engine,inventory,crew  | m149, m149_vet                   | in    |
|       |                                          | / gone Engine,         |                                  |       |
|       |                                          | Inventory,Crew         |                                  |       |
| 14    | tank_medium/m3grant/m3grant.mdl          | mgun                   | m3grant                          | in    |
| 14    | tank_medium/m4/m4.mdl                    | mgun1                  | m4sherman                        | in    |
| 14    | tank_medium/m4a2/m4.mdl                  | mgun1                  | m4a2                             | in    |
| 14    | tank_medium/m4a2/m4a2_76.mdl             | mgun2                  | m4a2_76w                         | in    |
| 15    | tank_medium/m4a1/m4a1.mdl                | mgun1                  | m4a1                             | in    |
| 15    | tank_medium/m4a1_76w/m4a1_76w.mdl        | mgun1                  | m4a1_76w                         | in    |
| 15    | tank_medium/m4a1_76w_eng/m4a1_76w.mdl    | mgun1                  | m4a1_76w_eng                     | in    |
| 15    | tank_medium/m4a1_eng/m4a1.mdl            | mgun1                  | m4a1_eng                         | in    |
| 15    | tank_medium/m4a3c/m4a3c.mdl              | mgun                   | m4a3c                            | in    |
| 15    | tank_medium/m4a3e2_jumbo/                | mgun                   | m4a3e2_jumbo                     | in    |
|       | m4a3e2_jumbo.mdl                         |                        |                                  |       |
| 15    | tank_medium/m4a3e2_jumbo_76/             | mgun                   | m4a3e2_jumbo_76,                 | in    |
|       | m4a3e2_jumbo_76.mdl                      |                        | m4a3e2_jumbo_76_vet              |       |
| 15    | tank_medium/m4a3e8/m4a3e8.mdl            | mgun                   | m4a3e8                           | in    |
| 15    | tank_medium/m4a3e8_fury/m4a3e8.mdl       | mgun1                  | m4a3e8_fury                      | in    |
| 15    | tank_medium/m4a3_105/m4a3_105.mdl        | mgun                   | m4a3_105                         | in    |
| 15    | tank_medium/m4a3_75/m36b1.mdl            | mgun                   | m36b1                            | in    |
| 15    | tank_medium/m4a3_75/m4a3_75.mdl          | mgun                   | m4a3_75                          | in    |
| 15    | tank_medium/m4a3_zippo/m4a3_zippo.mdl    | mgun                   | m4a3_zippo                       | in    |
| 15    | tank_medium/m4a4/m4a4.mdl                | mgun                   | m4a4                             | in    |
| 15    | tank_medium/m4a4_tulip/m4a4_tulip.mdl    | mgun                   | m4a4_tulip                       | in    |
| 16    | tank_medium/m7518/m7518.mdl              | engine,inventory,crew  | m7518                            | in    |
|       |                                          | / gone Engine,         |                                  |       |
|       |                                          | Inventory,Crew         |                                  |       |
| 16    | tank_medium/m9053/m9053.mdl              | engine,inventory,crew  | m9053, m9053_vet                 | in    |
|       |                                          | / gone Engine,         |                                  |       |
|       |                                          | Inventory,Crew         |                                  |       |
| 16    | tank_medium/nashorn/nashorn_body.inc     | gun_breech             | nashorn*, nashorn_ss*            | ok    |
| 16    | tank_medium/ostwind/ostwind.mdl          | mgun1                  | ostwind, ostwind_ger2            | in    |
| 16    | tank_medium/pz3/pz3j.mdl                 | mgun1,mgun2            | pz3, pz3_ger2                    | in    |
| 16    | tank_medium/pz3/pz3j_kwk38.mdl           | mgun1,mgun2            | pz3j                             | in    |
| 16    | tank_medium/pz3/pz3_l.mdl                | mgun1,mgun2            | pz3_l                            | in    |
| 16    | tank_medium/pz3f/pz3f.mdl                | mgun1,mgun2            | pz3f, pz3f_ger2                  | in    |
| 16    | tank_medium/pz3n/pz3n.mdl                | mgun1,mgun2            | pz3n*, pz3n_42, pz3n_ss*         | ok    |
| 16    | tank_medium/pz3n/pz3n_body.inc           | gun_breech,mgun1,mgun2 | pz3n*, pz3n_ss*                  | ok    |
| 16    | tank_medium/pz3n/pz3_m.mdl               | mgun1,mgun2            | pz3_m*, pz3_m_ss*                | ok    |
| 16    | tank_medium/pz3n/pz3_m_body.inc          | gun_breech,mgun1,mgun2 | pz3_m*, pz3_m_ss*                | ok    |
| 16    | tank_medium/pz3n/pz3_m_flamer.mdl        | mgun1,mgun2            | pz3_m_flamer                     | in    |
| 16    | tank_medium/pz4f/pz4d.mdl                | mgun1,mgun2            | pz4d                             | in    |
| 16    | tank_medium/pz4f/pz4f.mdl                | mgun1,mgun2            | pz4f                             | in    |
| 17    | tank_medium/pz4f/pz4e.mdl                | mgun1,mgun2            | pz4e                             | in    |
| 17    | tank_medium/pz4g/pz4g.mdl                | mgun1,mgun2            | pz4g, pz4g_42, pz4g_ger2         | in    |
| 17    | tank_medium/pz4h/pz4h.mdl                | mgun1,mgun2            | pz4h, pz4h_ger2, pz4h_vet        | in    |
| 17    | tank_medium/pz4h/pz4j.mdl                | mgun1,mgun2            | pz4j, pz4j_vet                   | in    |
| 17    | tank_medium/pz5d/pz5d.mdl                | -                      | pz5d                             | in    |
| 17    | tank_medium/pz5g/pz5a.mdl                | mgun1                  | pz5a                             | in    |
| 17    | tank_medium/pz5g/pz5g.mdl                | mgun1                  | pz5g, pz5g_ger2                  | in    |
| 17    | tank_medium/pz5g_veteran/pz5g.mdl        | mgun1                  | panther5g_hungarian, pz5g_ace,   | in    |
|       |                                          |                        | pz5g_veteran                     |       |
| 17    | tank_medium/sig33b/sig33b.mdl            | engine,inventory,crew, | sig33b                           | in    |
|       |                                          | mgun1 / gone Engine,   |                                  |       |
|       |                                          | Inventory,Crew         |                                  |       |
| 18    | tank_medium/t34m/t34m.mdl                | mgun1                  | t34m*, t34m_single*              | ok    |
| 18    | tank_medium/t34m/t34m_body.inc           | mgun1                  | t34m*, t34m_single*              | ok    |
| 18    | tank_medium/t34_0/t34-76e.mdl            | mgun1                  | t34_0                            | in    |
| 18    | tank_medium/t34_1/t34-57.mdl             | mgun1                  | t34_1                            | in    |
| 18    | tank_medium/t34_2/t34-76.mdl             | mgun                   | t34_2, t34_2_guard               | in    |
| 18    | tank_medium/t34_2_ger/t34-76.mdl         | mgun                   | t34_2_ger                        | in    |
| 18    | tank_medium/t34_3/t34-85.mdl             | mgun                   | ot_t34_3, t34_3, t34_3_guard     | in    |
| 18    | tank_medium/t34_3/t34-85c.mdl            | mgun                   | t34_3_elite                      | in    |
| 18    | tank_medium/t34_3_43/t34-85_43.mdl       | mgun                   | t34_3_43                         | in    |
| 18    | tank_medium/t34_3_fin/t34-85_fin.mdl     | mgun                   | t34_3_fin, t34_3_fin_vet         | in    |
| 18    | tank_medium/t34_3_ger2/t34-85.mdl        | mgun                   | t34_3_ger2                       | in    |
| 18    | tank_medium/t34_41/t34_41.mdl            | mgun1                  | t34_41                           | in    |
| 18    | tank_medium/t34_42/t34_42.mdl            | mgun1                  | t34_42                           | in    |
| 18    | tank_medium/t34_42/t34_42stz.mdl         | mgun1                  | t34_42m                          | in    |
| 18    | tank_medium/turan1/turan1.mdl            | mgun1                  | turan1                           | in    |
| 18    | tank_medium/turan1/turan1_44.mdl         | mgun1                  | turan1_44                        | in    |
| 18    | tank_medium/turan2/turan2.mdl            | mgun1                  | turan2, turan2_vet               | in    |
| 18    | tank_medium/turan3/turan3.mdl            | mgun1                  | turan3                           | in    |
| 18    | tank_medium/turan3/turan3_vet.mdl        | mgun1                  | turan3_vet                       | in    |
| 18    | tank_medium/welberwind/wirbelwind.mdl    | mgun1                  | welberwind                       | in    |

Fixed in item 1: none needed. Skipped: none.

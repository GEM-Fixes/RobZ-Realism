# Weapon scales by class and the exceptions

Rules file: resource/properties/robz/range_scale.rules.inc, version 2. Tolerance 10% (a weapon within it counts as on the rule).
Mod: the mod folder; real data: notes/robz-weapon-scales-real.tsv. Weapons in a group: 589 (ok 503, exception 76, off 7, noreal 3).

Tags: [V] checked against the game files or in game, [I] inferred from the data, [T] needs an in-game test.

## Groups

| group | how the range is set | what the range stands for | range scale | speed scale | gravity | weapons | real scale min / median / max | tag |
|---|---|---|---|---|---|---|---|---|
| barrage | direct aim, range = 1/30 x real, rounded to 10 m | real max range at 45 deg, barrage mode of field and AA guns (direct aim) | 1/30 | 0.33 x MV | fitted to 45 deg | 22 | 1/23.4 / 1/30.2 / 1/35.5 | [V] |
| howitzer | adaptive aim, range = 1/30 x real, rounded to 10 m | real max range at 45 deg, adaptive-aim howitzers | 1/30 | engine solves it | file gravity | 35 | 1/13.9 / 1/29.9 / 1/39 | [V] |
| infantry_gun | adaptive aim, range = 1/15 x real, rounded to 5 m | real max range at 45 deg, infantry guns in barrage mode (adaptive aim) | 1/15 | 1 x MV | file gravity | 6 | 1/14.2 / 1/16.8 / 1/28 | [I] |
| mortar_heavy | curved aim, range = 226.5 + 0.01233 x real, rounded to 5 m | real max range, crew mortars (curved aim) on the heavy-mortar line | 0.01233 | fixed 220 | 10 | 16 | 1/5.6 / 1/12.5 / 1/20 | - |
| rocket | direct aim, range = 204 + 0.0146 x real, rounded to 5 m | real max range, rocket launchers on the rocket line | 0.0146 | fixed 100 | 3 | 21 | 1/7.7 / 1/15.4 / 1/31.4 | [I] |
| direct_hv | fixed tiers (5) | direct fire range of high-velocity guns (a preset tier, not the real range) | - | - | - | 134 | 1/9.4 / 1/42.8 / 1/93.9 | [I] |
| aa_autocannon | fixed tiers (4) | AA and autocannon fire range (a preset tier) | - | - | - | 25 | 1/26 / 1/36.1 / 1/55.9 | [V] |
| direct_lowvel | fixed tiers (4) | direct fire range of low-velocity guns and direct-aim howitzer files (a preset tier) | - | - | - | 58 | 1/10.2 / 1/58.6 / 1/141 | [I] |
| mortar_light | fixed tiers (2) | fire range of light mortars and grenade-launcher items (a preset band) | - | - | - | 10 | 1/3.5 / 1/4 / 1/8.5 | - |
| small_arms | fixed tiers (10) | small arms fire range by class (a preset tier) | - | - | - | 210 | 1/0.8 / 1/5 / 1/19.6 | [V] |
| at_launcher | fixed tiers (5) | fire range of AT launchers (a preset tier) | - | - | - | 11 | 1/1 / 1/1.7 / 1/5 | [I] |
| grenade | fixed tiers (3) | throw or launch range of grenades (per item) | - | - | - | 25 | 1/0.7 / 1/1.1 / 1/3.2 | [V] |
| flame | fixed tiers (2) | fire range of flamethrowers | - | - | - | 16 | 1/0.6 / 1/0.8 / 1/1 | - |

Real scale = the file max range / the real max range of each weapon with real data (1/30 = 1 game m per 30 real m).

## barrage: real max range at 45 deg, barrage mode of field and AA guns (direct aim)

range 1/30 of the real max range, speed 0.33 x MV, gravity fitted to 45 deg, rounded to 10 m [V]

Reference weapon: 76mm_zis3_2.

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 128mm_pak44_2 | range 800 800, speed 290.4, gravity 9.51 | range 810, speed 290.4, gravity 9.311 | 2.1% | sky box; gravity not fitted: 45-deg range 904 m vs file 800, range capped at 800 [V]; cap reason [I] |
| 75mm_dt_2 | range 440 440, speed 224.4, gravity 11.66 | range 380, speed 224.4, gravity 13.494 | 15.8% | range 1/25.9 vs class median 1/30.2: file range 440 vs group 380; speed_lowarc fed 680 (ZiS-3 HE) while the direct file uses 792; Resita HE MV not found [I] |
| 75mm_dt_2_elite | range 440 440, speed 224.4, gravity 11.66 | range 380, speed 224.4, gravity 13.494 | 15.8% | same as 75mm_dt_2: file range 440 vs group 380 [I] |
| 75mm_type41_2 | range 300 300, speed 143.55, gravity 7 | range 230, speed 143.55, gravity 9.124 | 30.4% | range 300 = 1/23.4 of 7022 m (1/30 would be 234); floor for a mountain gun or older data [I] |
| 75mm_type90_2 | range 500 500, speed 224.4, gravity 10.25 | range 500, speed 224.4, gravity 10.256 | 0.1% | sky box |
| 76mm_m7_2 | range 450 450, speed 264, gravity 15.78 | range 490, speed 264, gravity 14.484 | 8.9% | range 1/32.7, MV basis 800 not 853 [V] |
| 90mm_m90_53_2 | range 490 490, speed 270.6, gravity 12 | range 580, speed 270.6, gravity 12.856 | 15.5% | range 1/35.5: file range 490 vs group 580; gravity 12 not fitted (45-deg range 622 m vs file 490) [V values, I reason] |

Without real data: none.

## howitzer: real max range at 45 deg, adaptive-aim howitzers

range 1/30 of the real max range, rounded to 10 m; the engine solves the launch speed [V]

Reference weapon: 155mm_m114.

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 114mm_bl45 | range 770 600 | range 799.9 620 | 3.7% | sky box |
| 149mm_obice | range 945 710 | range 1102.5 790 | 14.3% | sky box; range 710 = 1/33 of 23.7 km (group 790); aim 945 > max 710 (flatter arc) [V values, I reason] |
| 149mm_obice_vet | range 945 710 | range 1102.5 790 | 14.3% | same as 149mm_obice: file range 710 vs group 790 [V values, I reason] |
| 150mm_type_89 | range 870 670 | range 769.8 600 | 11.7% | sky box; range 1/27.0: file range 670 vs group 600 |
| 152mm_ml20 | range 740 580 | range 733.2 570 | 1.8% | sky box |
| 155mm_gpf | range 565 500 | range 837.7 650 | 32.6% | sky box; range 500 = 1/39 of 19.5 km (group 650); 155mm_m12 (same gun) has 650 [I: inconsistent pair or towed-vs-SP balance] |
| 155mm_longtom | range 1040 760 | range 1068 770 | 2.6% | sky box |
| 155mm_longtom_vet | range 1105 790 | range 1068 770 | 2.6% | sky box |
| 155mm_m114 | range 565 500 | range 510.7 500 | 0% | sky box |
| 155mm_m114_vet | range 565 500 | range 510.7 500 | 0% | sky box |
| 155mm_m12 | range 840 650 | range 782.2 610 | 6.6% | sky box |
| 155mm_m12_vet | range 840 650 | range 782.2 610 | 6.6% | sky box |
| 170mm_kanone_18 | range 1040 760 | range 1586.3 990 | 34.4% | sky box; range 760 = 1/39 of 29.6 km (group 990), capped like the Long Tom at 760 [I: map-size cap] |
| 183mm_bl72 | range 770 600 | range 528.9 520 | 15.4% | sky box; range 1/25.8: file range 600 vs group 520 |
| 203mm_gun | range 770 600 | range 760.5 600 | 0% | sky box |
| 203mm_m115 | range 630 560 | range 572.4 560 | 0% | sky box |
| 203mm_m115_vet | range 630 560 | range 572.4 560 | 0% | sky box |
| 210mm_gun | range 630 560 | range 525.8 510 | 9.8% | sky box |
| 210mm_mrs18 | range 630 560 | range 569.1 560 | 0% | sky box |
| 600mm_gun | range 310 310 | range 140 | 121.4% | Karl: range 310 = 1/21 of 6.6 km (group 140); speed 283 from the light shell [I: playable floor] |

Without real data (2): 155mm_long, m149_40.

## infantry_gun: real max range at 45 deg, infantry guns in barrage mode (adaptive aim)

range 1/15 of the real max range, rounded to 5 m [V numbers]; one group for all infantry guns [I]

Reference weapon: 75mm_leig18_2.

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 150mm_sig33_2 | range 280 280 | range 315 | 11.1% | file range 280 vs group 315 |
| 150mm_sig33a | range 280 280 | range 315 | 11.1% | file range 280 vs group 315 |
| 150mm_type38_2 | range 290 290 | range 492.1 480 | 41.1% | range 290 = 1/24.8 (a 7.2 km howitzer): file range 290 vs group 480 [I] |
| 75mm_leig18_2 | range 250 250 | range 235 | 6.4% | range 1/14.2 vs class median 1/16.8 |
| skoda_75mm_gebirgskanone_2 | range 250 250 | range 465 | 46.2% | copied leIG 18 barrage block: speed 210, range 250 (real 349 m/s, 7-8.25 km), group 465 [I copy] |

Without real data: none.

## mortar_heavy: real max range, crew mortars (curved aim) on the heavy-mortar line

range 226.5 + 12.33 per real km, speed 220, gravity 10, rounded to 5 m [I: a line fitted to V data]

Reference weapon: 81mm_m1.

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 3_inch_mortar | range 260 260, speed 220, gravity 10 | range 245, speed 220, gravity 10 | 6.1% | fits only with the 2560 m charge [I] |
| 60mm_m2 | range 245 245, speed 250, gravity 6 | range 250, speed 250, gravity 6 | 2% | speed 250 gravity 6, range 245 on the heavy-mortar line [V] |
| t4_30cm | range 265 265, speed 100, gravity 1 | range 265, speed 100, gravity 1 | 0% | adaptive aim, speed 100, gravity 1, range 265 on the heavy line [V] |

Without real data: none.

## rocket: real max range, rocket launchers on the rocket line

range 204 + 14.6 per real km, speed 100, gravity 3, rounded to 5 m [I]

Reference weapon: katusha.

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 380mm_rw61 | range 180 180, speed 100, gravity 1.5 | range 285, speed 100, gravity 3 | 50% | file range 180 vs group 285 |
| nebel42 | range 250 250, speed 100, gravity 3 | range 320, speed 100, gravity 3 | 21.9% | 21 cm NbW 42 real 7.85 km but range 250 like the 28/32 cm frame (group 320) [I balance] |
| t4_20cm | range 255 255, speed 60, gravity 1.25 | range 240, speed 100, gravity 3 | 58.3% | file speed 60 vs group 100 |
| t4_20cm_elite | range 255 255, speed 60, gravity 1.25 | range 240, speed 100, gravity 3 | 58.3% | file speed 60 vs group 100 |
| tulip | range 180 180, speed 200, gravity 3 | range 225, speed 100, gravity 3 | 100% | RP-3 rails: speed 200, range 180 (group 100, 225) [V file, I reason] |
| tulip1 | range 180 180, speed 200, gravity 3 | range 225, speed 100, gravity 3 | 100% | as tulip: speed 200, range 180 [V file, I reason] |

Off the rule (not named as an exception, more than 10% off):

| weapon | file values | group values | off |
|---|---|---|---|
| calliope | range 280 280, speed 100, gravity 2.5 | range 260, speed 100, gravity 3 | 16.7% |
| nebel | range 250 250, speed 100, gravity 3.5 | range 230, speed 100, gravity 3 | 16.7% |

Without real data: none.

## direct_hv: direct fire range of high-velocity guns (a preset tier, not the real range)

tiers 170-250 by calibre and MV, +10 veteran, +20 elite; speed = the AP muzzle velocity; gravity 1.5 [I]

| tier | game range | preset macro |
|---|---|---|
| minimum | 170 | range_minimum |
| short | 190 | range_short |
| medium | 200 | range_medium |
| long | 230 | range_long |
| maximum | 250 | range_maximum |

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 28mm_spzb41 | range 150 150 | range 170 | 11.8% | squeeze-bore 1400 m/s: range_minimum 150 [V]; the calibre x MV fit overshoots (tier 190) |
| 47mm_m47_32 | range 200 200 | range 200 | 0% | speed scale 1.43 vs class median 1.00 |
| 57mm_type97 | range 180 180 | range 170 | 5.9% | speed 355 = the real low-velocity 57 mm [V]; range 180, a range_minimum tier inside the HV group |
| 90mm_m90_53_vet | range 250 250 | range 250 | 0% | speed scale 1.18 vs class median 1.00 |

Without real data: none.

## aa_autocannon: AA and autocannon fire range (a preset tier)

tiers 110-180 by the preset macro; gravity 1.5 [V]

| tier | game range | preset macro |
|---|---|---|
| zenite | 160 | range_zenite |
| zenite long | 170 | range_zenite_long |
| zenite high velocity | 180 | range_zenite_hv |
| autocannon | 110 | range_autocannon |

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 20mm_s18_100 | range 130 130 | range 110 | 18.2% | file range 130 vs group 160 |

Without real data: none.

## direct_lowvel: direct fire range of low-velocity guns and direct-aim howitzer files (a preset tier)

tiers 180-210; gravity 4 [I]

| tier | game range | preset macro |
|---|---|---|
| light howitzer | 180 | range_light_howitzer |
| grazing howitzer | 200 | range_grazing_howitzer |
| short 105-150 mm | 190 | - |
| heavy or long | 210 | - |

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 105mm_stuh42 | range 190 190 | range 190 | 0% | base speed 390 vs HE 470: fg speed 470 = real [V]; 390 is the HEAT base [I] |
| 105mm_stuh42_vet | range 200 200 | range 200 | 0% | same as 105mm_stuh42 |
| 120mm_type97 | range 190 190 | range 190 | 0% | gravity 6 [V] |
| 150mm_type_89_2 | range 210 210 | range 210 | 0% | direct speed 875 vs real 735 [I typo or other source] |
| 280mm_gun_2 | range 210 210 | range 210 | 0% | direct speed 420 vs real 356, file range 210 vs group 190 [I copy of the adaptive file value] |
| 75mm_leig18 | range 180 180 | range 180 | 0% | direct speed 380 vs real 221 (charge 5) [I copy from 75mm_m2] |
| 76mm_1909 | range 180 180 | range 180 | 0% | gravity 1 [V] |
| 76mm_qf3 | range 180 180 | range 180 | 0% | direct speed 210 vs real 180 (sources 180-210) [W disagree] |
| 88mm_oqfmk2_2_vet | range 180 180 | range 180 | 0% | file range 180 vs group 210 |
| 95mm_oqf | range 190 190 | range 190 | 0% | gravity 8 [V] |
| qf45 | range 180 180 | range 180 | 0% | BT-42 4.5in: speed 370 vs real 308 [I copy] |

Off the rule (not named as an exception, more than 10% off):

| weapon | file values | group values | off |
|---|---|---|---|
| 105mm_40_43m | range 220 240 | range 210 | 14.3% |

Without real data: none.

## mortar_light: fire range of light mortars and grenade-launcher items (a preset band)

band 100-150 m, crew mortars 130 (speed 220, gravity 6), items speed 75 [V values, I band]

| tier | game range | preset macro |
|---|---|---|
| crew light mortar (speed 220, gravity 6) | 130 | - |
| light items (speed 75) | 100 - 150 | - |

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 290mm_mortar | range 80 80 | range 100 | 20% | file range 80 vs group 130 |
| 5cm_type89 | range 110 110 | range 110 | 0% | speed 75 gravity 6 gives 96 m at 45 deg < file range 110 [V numbers; I unreachable] |
| brixia45 | range 150 150 | range 150 | 0% | file range 150 vs group 130 |
| brixia45_m35 | range 100 100 | range 100 | 0% | speed 75 gravity 6: 96 m at 45 deg < file range 100 [V numbers] |
| type89_grenadelauncher | range 110 110 | range 110 | 0% | 45-deg range 96 m < file range 110 |

Without real data: none.

## small_arms: small arms fire range by class (a preset tier)

class ranges 55-150 m [V]

| tier | game range | preset macro |
|---|---|---|
| pistol | 55 | - |
| smg | 70 | - |
| assault rifle | 90 | - |
| carbine | 95 | - |
| rifle | 100 | - |
| automatic rifle | 120 | - |
| AT rifle | 120 | - |
| LMG | 130 | - |
| sniper | 140 | - |
| mounted MG | 150 | - |

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| beam_rifle | range 90 100 | range 100 | 0% | file range 100 vs group 90 |
| boyes | range 120 120 | range 120 | 0% | speed 884 = W Mk II; 747 = W Mk I (speed scale 1.18 vs class median 1.00) [W disagree] |
| colt | range 55 55 | range 55 | 0% | speed scale 0.99 vs class median 0.73 |
| luger | range 55 55 | range 55 | 0% | speed 250 from pistol.pattern vs real 335-420 [V] |
| m3_carbine | range 50 50 | range 55 | 9.1% | file range 50 vs group 95 |
| nagan | range 55 55 | range 55 | 0% | speed 250 from pistol.pattern vs real 335-420 [V] |
| sg44 | range 100 100 | range 100 | 0% | file range 100 vs group 90 |
| sg44_scope | range 120 120 | range 120 | 0% | file range 120 vs group 90 |
| sg44b | range 120 120 | range 120 | 0% | file range 120 vs group 90 |
| tt | range 55 55 | range 55 | 0% | speed 250 from pistol.pattern (real 420), speed scale 0.60 vs class median 0.73 [V] |

Without real data: none.

## at_launcher: fire range of AT launchers (a preset tier)

panzerfaust 30/45/60, launchers 75, 90 the cap [I]

| tier | game range | preset macro |
|---|---|---|
| panzerfaust 30 | 30 | - |
| panzerfaust 45 | 45 | - |
| panzerfaust 60 | 60 | - |
| launcher | 75 | - |
| launcher or recoilless (cap) | 90 | - |

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| bazooka_m9 | range 80 80 | range 75 | 6.7% | speed 105 vs 81 (speed scale 1.30 vs class median 1.00) [I balance] |
| panzerfaust_30 | range 30 30 | range 30 | 0% | speed 30 vs 45 (speed scale 0.67) [W disagree] |
| panzershreck | range 75 75 | range 75 | 0% | speed 130 vs 110 (speed scale 1.18) [I] |
| type_4at | range - - | - | - | speed 120 vs 160 (speed scale 0.75) [W thin] |

Off the rule (not named as an exception, more than 10% off):

| weapon | file values | group values | off |
|---|---|---|---|
| raketenwerfer43 | range 120 120 | range 90 | 33.3% |

Without real data: none.

## grenade: throw or launch range of grenades (per item)

thrown 6-30 m per item, smoke 22-32, rifle grenades 95 [V]

| tier | game range | preset macro |
|---|---|---|
| thrown (per item) | 6 - 30 | - |
| smoke | 22 - 32 | - |
| rifle grenade | 95 | - |

Exceptions: none.

Off the rule (not named as an exception, more than 10% off):

| weapon | file values | group values | off |
|---|---|---|---|
| em3_mark1 | range 65 65 | range 95 | 31.6% |
| garand_grenade | range 75 75 | range 95 | 21.1% |
| type99rifle_at | range 75 75 | range 95 | 21.1% |

Without real data (1): breda42at.grenade.

## flame: fire range of flamethrowers

portable 35-40 m, vehicle 70-75 m [V values; real ranges W]

| tier | game range | preset macro |
|---|---|---|
| portable | 35 - 40 | - |
| vehicle | 70 - 75 | - |

Exceptions: none.

Without real data: none.

## How to add or change a group or a weapon

Commands (`node tools/rangescale/rangescale.js <command> <mod folder> ...`; every write is a preview until `--write`):

- see the groups: `groups <mod>`
- change a group value: `set <mod> group <name> range_scale 0.0333 --write` (any field: range_offset, speed_scale, speed, gravity, round, reference, title, note; value `-` removes it)
- add a group: `set <mod> add-group <name> --aim direct --range-scale 0.0333 --speed-scale 0.33 --gravity fit45 --write`
- the members of a group: `set <mod> group <name> members <weapon> <weapon> ... --write` (the whole list)
- name a weapon an exception: `set <mod> exception <group> <weapon> [range=N speed=N gravity=N ...] --why "the reason" --write`
- preset tiers: `set <mod> tier <group> "<label>" <range> [range_max] [preset macro] --write` (range_max makes a band), `set <mod> remove-tier <group> "<label>" --write`
- the values of a new weapon: `calc <mod> --group <name> --real-m <m> [--mps <m/s>]` (prints the exact macro values and the rounded hand values)
- write a weapon: `apply <mod> <weapon> --write` (macro call) or `apply <mod> <weapon> --plain --write` (rounded plain keys, the real inputs in a comment); `undo <mod> --write` puts the files back
- after a rules change: `macros <mod> --write` rewrites the scale_<group> macros; `check <mod> --real <weapons.tsv>` lists who is off
- this page: `doc <mod> --real <weapons.tsv>`

GUI (ARSENAL, node tools/gui/gui.js): Units & Balance tab > Balance > card Range scale (calculator, the groups with add, change and exceptions, check, apply to a weapon, undo).

A new group needs: a name (a-z 0-9 _), an aim (direct, adaptive, curved or preset), a range scale (and an offset if the line does not start at 0), a speed rule for direct aim (speed_scale K or a fixed speed), a gravity (fit45, a number or none), a note with [V] [I] or [T], and its members. The rules file is SDL; the game never reads it, only the generated macros.

## State in RobZ Realism (2026-11-28, not run in the game)

- This page is generated: `node tools/rangescale/rangescale.js doc "<mod folder>" --real notes/robz-weapon-scales-real.tsv --out notes/robz-weapon-scales.md`. This section is added by hand after it; keep it when the page is made again.
- Real data per weapon (velocity, max range, source, the scale each file has): notes/robz-weapon-scales-real.tsv (635 weapon files). One row per class: notes/robz-weapon-scales-classes.tsv.
- In the mod: `resource/properties/robz/range_scale.rules.inc` (the groups; no game exe reads it), `resource/properties/robz/range_scale.inc` (generated macros `scale_barrage`, `scale_howitzer`, `scale_infantry_gun`, `scale_mortar_heavy`, `scale_rocket`) and one include line in `resource/set/stuff/gun/.presets` and `resource/set/stuff/reactive/.presets` (marked `RANGESCALE`). Undo tag rangescale-20261128.
- No weapon value was changed by this work. No weapon file calls the new macros yet, so `macrostd lint` lists the five as never called (DEFINE_DEAD); leave them out of a macrostd `dead` step.
- [T] The include line and the macros have not been loaded in the game. The macro arithmetic rules are read from the engine code (limits SDL-15, SDL-26 to SDL-28, SDL-50).
- What follows real data exactly: only `barrage` and `howitzer` (1/30 of the real max range at 45 degrees). `infantry_gun` (1/15), `mortar_heavy` and `rocket` (a line with an offset) are fits to the files [I]. The other groups are fixed tiers with no real range behind them.
- A macro gives the exact value (ZiS-3: 13290 m gives 443 m); the hand values in the files are rounded to 10 m (440). `apply --plain` writes the rounded value as plain keys.
- Sky box: a macro cannot test the shell ceiling. The tool tests it for each weapon (worst spread roll, ground 40 m + 5 m) and, only for a weapon that would cross it, writes marked override lines. The 20 weapons already changed are named exceptions with the reason "sky box" (notes/robz-skyfix-revert.md).
- Two barrage files are used by no unit (no file under resource/entity or resource/set names them): `90mm_m90_53_2` (gravity 12, never fitted; the fit would be 15.23) and `155mm_long` (range 790; its worst roll would cross the ceiling). Both are left as they are.
- Off the rule and not yet named an exception (7): raketenwerfer43 (120 against the 90 cap), 105mm_40_43m (240, tiers end at 210), calliope (280 against 260), nebel (250 against 230), rifle grenades em3_mark1 65, garand_grenade 75, type99rifle_at 75 (tier 95). Decide per weapon: change the file or name it an exception with the reason.
- Still open from the gun audit (notes/robz-gunaxis.md, Finding 5): range and velocity values that differ from the real data (sIG 33, leIG 18, M43, Type 38, Type 41, Resita, GPF, obice 149/40, M7, Skoda).

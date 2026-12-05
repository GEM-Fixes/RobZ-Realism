# Weapon scales by class and the exceptions

Rules file: resource/properties/robz/range_scale.rules.inc, version 2. Tolerance 10% (a weapon within it counts as on the rule).
Mod: the mod folder; real data: notes/robz-weapon-scales-real.tsv. Weapons in a group: 586 (ok 518, exception 61, off 4, noreal 3).

Tags: [V] checked against the game files or in game, [I] inferred from the data, [T] needs an in-game test.

## Groups

| group | how the range is set | what the range stands for | range scale | speed scale | gravity | weapons | real scale min / median / max | tag |
|---|---|---|---|---|---|---|---|---|
| barrage | direct aim, range = 1/30 x real, rounded to 10 m | real max range at 45 deg, barrage mode of field and AA guns (direct aim) | 1/30 | 0.33 x MV | fitted to 45 deg | 21 | 1/23.4 / 1/30.2 / 1/32.7 | [V] |
| howitzer | direct aim, range = 1/30 x real, rounded to 10 m | real max range at 45 deg, howitzers and heavy guns (direct aim) | 1/30 | 0.33 x MV | fitted to 45 deg | 34 | 1/13.9 / 1/29.9 / 1/39 | - |
| infantry_gun | direct aim, range = 1/15 x real, rounded to 5 m | real max range at 45 deg, infantry guns in barrage mode (direct aim) | 1/15 | 1 x MV | fitted to 45 deg | 6 | 1/14.2 / 1/16.8 / 1/28 | [I] |
| mortar_heavy | curved aim, range = 226.5 + 0.01233 x real, rounded to 5 m | effective range of crew mortars (curved aim) against an area target, set from the real max range on the heavy-mortar line | 0.01233 | fixed 220 | 10 | 15 | 1/5.6 / 1/13.8 / 1/20 | - |
| mortar_direct | direct aim, range = 0.08833 x real, rounded to 5 m | effective range of the Type 4 Ha-To 30 cm mortar against an area target (direct aim), the file's range kept | 0.08833 | fixed 100 | fitted to 45 deg | 1 | 1/11.3 / 1/11.3 / 1/11.3 | [I] |
| rocket | direct aim, range = 204 + 0.0146 x real, rounded to 5 m | effective range of rocket launchers against an area target, set from the real max range on the rocket line | 0.0146 | 0.33 x MV | arc of speed 100 gravity 3 (3 x (speed / 100)^2) | 19 | 1/7.7 / 1/17.7 / 1/31.4 | [I] |
| direct_hv | fixed tiers (5) | effective direct fire range against armour, high-velocity guns (a preset tier, about 1/8 of the real effective range) | - | - | - | 134 | 1/9.4 / 1/42.8 / 1/93.9 | [I] |
| aa_autocannon | fixed tiers (4) | effective range against ground and low air targets, AA guns and autocannons (a preset tier) | - | - | - | 25 | 1/26 / 1/36.1 / 1/55.9 | [V] |
| direct_lowvel | fixed tiers (4) | effective direct fire range of low-velocity guns and direct-aim howitzer files (a preset tier) | - | - | - | 58 | 1/10.2 / 1/57.6 / 1/141 | [I] |
| mortar_light | fixed tiers (2) | effective range of light mortars and grenade-launcher items (a preset band) | - | - | - | 10 | 1/3.5 / 1/4 / 1/8.5 | - |
| small_arms | fixed tiers (10) | effective range against the typical target (a man, for an MG an area target), small arms by class (a preset tier) | - | - | - | 210 | 1/0.8 / 1/5 / 1/19.6 | [V] |
| at_launcher | fixed tiers (5) | effective range against a tank, AT launchers (a preset tier) | - | - | - | 12 | 1/1 / 1/1.9 / 1/6.3 | [I] |
| grenade | fixed tiers (3) | effective throw or launch range of grenades (per item) | - | - | - | 25 | 1/0.7 / 1/1.1 / 1/3.2 | [V] |
| flame | fixed tiers (2) | effective fire range of flamethrowers | - | - | - | 16 | 1/0.6 / 1/0.8 / 1/1 | - |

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

Without real data: none.

## howitzer: real max range at 45 deg, howitzers and heavy guns (direct aim)

range 1/30 of the real max range, rounded to 10 m; speed 0.33 x MV (as the barrage group), gravity fitted so the range is reached at 45 deg; a sky box gun gets a lower gravity and reaches its range below 45 deg [V numbers, T in game]

Reference weapon: 155mm_m114.

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 149mm_obice | range 710 710, speed 264, gravity 9.336 | range 790, speed 264, gravity 8.196 | 13.9% | sky box: gravity 9.336 (fit45 9.996), range 710 reached at 34.5 deg; range 710 = 1/33 of 23.7 km (group 790) [V values, I reason] |
| 149mm_obice_vet | range 710 710, speed 264, gravity 9.336 | range 790, speed 264, gravity 8.196 | 13.9% | same as 149mm_obice (inherits its values) [V values, I reason] |
| 150mm_type_89 | range 670 670, speed 242.55, gravity 8.418 | range 600, speed 242.55, gravity 9.985 | 15.7% | sky box: gravity 8.418 (fit45 8.942), range 670 reached at 35.1 deg; range 1/27.0: file range 670 vs group 600 |
| 155mm_gpf | range 500 500, speed 242.55, gravity 11.9818 | range 650, speed 242.55, gravity 8.701 | 37.7% | range 500 = 1/39 of 19.5 km (group 650); 155mm_m12 (same gun) has 650 [I: inconsistent pair or towed-vs-SP balance] |
| 155mm_longtom | range 760 760, speed 281.49, gravity 9.781 | range 770, speed 281.49, gravity 9.562 | 2.3% | sky box: gravity 9.781 (fit45 10.617), range 760 reached at 33.5 deg; range capped at 760 (group 770) |
| 155mm_longtom_vet | range 790 790, speed 281.49, gravity 9.318 | range 770, speed 281.49, gravity 9.562 | 2.6% | sky box: gravity 9.318 (fit45 10.214), range 790 reached at 32.9 deg |
| 155mm_m12 | range 650 650, speed 242.55, gravity 8.701 | range 610, speed 242.55, gravity 9.821 | 11.4% | sky box: gravity 8.701 (fit45 9.217), range 650 reached at 35.3 deg |
| 155mm_m12_vet | range 650 650, speed 242.55, gravity 8.701 | range 610, speed 242.55, gravity 9.821 | 11.4% | sky box: gravity 8.701 (fit45 9.217), range 650 reached at 35.3 deg |
| 170mm_kanone_18 | range 760 760, speed 305.25, gravity 11.502 | range 990, speed 305.25, gravity 8.12 | 41.7% | sky box: gravity 11.502 (fit45 12.485), range 760 reached at 33.5 deg; range 760 = 1/39 of 29.6 km (group 990), capped like the Long Tom [I: map-size cap] |
| 183mm_bl72 | range 600 600, speed 170.94, gravity 4.95935 | range 520, speed 170.94, gravity 5.722 | 15.4% | range 1/25.8: file range 600 vs group 520 |
| 600mm_gun | range 310 310, speed 72.6, gravity 1.73141 | range 140, speed 72.6, gravity 3.834 | 121.4% | Karl: range 310 = 1/21 of 4.3 km (group 140); speed 0.33 x 220 m/s, the heavy shell that gives the 4.3 km [I: playable floor] |

Without real data (1): m149_40.

## infantry_gun: real max range at 45 deg, infantry guns in barrage mode (direct aim)

range 1/15 of the real max range, rounded to 5 m [V numbers]; speed 1 x MV, gravity fitted so the range is reached at 45 deg; one group for all infantry guns [I]

Reference weapon: 75mm_leig18_2.

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 150mm_sig33_2 | range 280 280, speed 240, gravity 20.9485 | range 315, speed 240, gravity 18.621 | 12.5% | file range 280 vs group 315 |
| 150mm_sig33a | range 280 280, speed 240, gravity 20.9485 | range 315, speed 240, gravity 18.621 | 12.5% | file range 280 vs group 315 |
| 150mm_type38_2 | range 290 290, speed 290, gravity 29.5316 | range 480, speed 290, gravity 17.842 | 65.5% | range 290 = 1/24.8 (a 7.2 km howitzer): file range 290 vs group 480 [I] |
| 75mm_leig18_2 | range 250 250, speed 210, gravity 17.9633 | range 235, speed 210, gravity 19.11 | 6.4% | range 1/14.2 vs class median 1/16.8 |
| skoda_75mm_gebirgskanone_2 | range 250 250, speed 349, gravity 49.6134 | range 465, speed 349, gravity 26.674 | 86% | copied leIG 18 barrage block: range 250 (real 349 m/s, 7-8.25 km), group 465 [I copy] |

Without real data: none.

## mortar_heavy: effective range of crew mortars (curved aim) against an area target, set from the real max range on the heavy-mortar line

range 226.5 + 12.33 per real km, speed 220, gravity 10, rounded to 5 m [I: a line fitted to V data]

Reference weapon: 81mm_m1.

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 3_inch_mortar | range 260 260, speed 220, gravity 10 | range 245, speed 220, gravity 10 | 6.1% | fits only with the 2560 m charge [I] |
| 60mm_m2 | range 245 245, speed 250, gravity 6 | range 250, speed 250, gravity 6 | 2% | speed 250 gravity 6, range 245 on the heavy-mortar line [V] |

Without real data: none.

## mortar_direct: effective range of the Type 4 Ha-To 30 cm mortar against an area target (direct aim), the file's range kept

range 265 kept from the file (real 3 km, Type 3 300 mm mortar, 150 m/s); speed 100 kept; gravity fitted so 265 m is reached at 45 deg [I]

Reference weapon: t4_30cm.

Exceptions: none.

Without real data: none.

## rocket: effective range of rocket launchers against an area target, set from the real max range on the rocket line

range 204 + 14.6 per real km, rounded to 5 m; speed = 0.33 x the real muzzle velocity (one third, as the barrage group); gravity keeps the arc that speed 100 with gravity 3 flew, so range, launch angle and arc top stay and the flight time is 3 times the real-MV one [I]

Reference weapon: katusha.

Exceptions:

| weapon | file values | group values | off | why |
|---|---|---|---|---|
| 380mm_rw61 | range 180 180, speed 82.5, gravity 1.02094 | range 285, speed 82.5, gravity 1.021 | 36.8% | file range 180 vs group 285; arc of speed 100 gravity 1.5 |
| nebel42 | range 250 250, speed 105.6, gravity 3.34541 | range 320, speed 105.6, gravity 3.345 | 21.9% | 21 cm NbW 42 real 7.85 km but range 250 like the 28/32 cm frame (group 320) [I balance] |
| t4_20cm | range 255 255, speed 57.75, gravity 1.15801 | range 240, speed 57.75, gravity 1.158 | 6.3% | arc of speed 60 gravity 1.25 (the file's old values) |
| t4_20cm_elite | range 255 255, speed 57.75, gravity 1.15801 | range 240, speed 57.75, gravity 1.158 | 6.3% | arc of speed 60 gravity 1.25 (the file's old values) |
| tulip | range 180 180, speed 75.9, gravity 0.432061 | range 225, speed 75.9, gravity 0.432 | 20% | RP-3 rails: range 180 (group 225), arc of speed 200 gravity 3 [V file, I reason] |
| tulip1 | range 180 180, speed 75.9, gravity 0.432061 | range 225, speed 75.9, gravity 0.432 | 20% | RP-3 rails: range 180 (group 225), arc of speed 200 gravity 3 [V file, I reason] |

Without real data: none.

## direct_hv: effective direct fire range against armour, high-velocity guns (a preset tier, about 1/8 of the real effective range)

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

## aa_autocannon: effective range against ground and low air targets, AA guns and autocannons (a preset tier)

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

## direct_lowvel: effective direct fire range of low-velocity guns and direct-aim howitzer files (a preset tier)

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

Without real data: none.

## mortar_light: effective range of light mortars and grenade-launcher items (a preset band)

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

## small_arms: effective range against the typical target (a man, for an MG an area target), small arms by class (a preset tier)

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

## at_launcher: effective range against a tank, AT launchers (a preset tier)

panzerfaust 30/45/60, launchers 75, 90 the cap; speed = the real muzzle velocity, gravity scaled by (new speed / old speed)^2 so the arc stays [I]

| tier | game range | preset macro |
|---|---|---|
| panzerfaust 30 | 30 | - |
| panzerfaust 45 | 45 | - |
| panzerfaust 60 | 60 | - |
| launcher | 75 | - |
| launcher or recoilless (cap) | 90 | - |

Exceptions: none.

Off the rule (not named as an exception, more than 10% off):

| weapon | file values | group values | off |
|---|---|---|---|
| raketenwerfer43 | range 120 120 | range 90 | 33.3% |

Without real data (1): type_4at.

## grenade: effective throw or launch range of grenades (per item)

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

## flame: effective fire range of flamethrowers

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
- keep a flown arc at a new speed: `set <mod> group <name> gravity "arc 100 3" --write` (gravity = 3 x (speed / 100)^2; direct aim with a speed rule)
- name a weapon an exception: `set <mod> exception <group> <weapon> [range=N speed=N gravity=N "gravity=arc S G" ...] --why "the reason" --write`
- preset tiers: `set <mod> tier <group> "<label>" <range> [range_max] [preset macro] --write` (range_max makes a band), `set <mod> remove-tier <group> "<label>" --write`
- the values of a new weapon: `calc <mod> --group <name> --real-m <m> [--mps <m/s>]` (prints the exact macro values and the rounded hand values)
- write a weapon: `apply <mod> <weapon> --write` (macro call) or `apply <mod> <weapon> --plain --write` (rounded plain keys, the real inputs in a comment); `undo <mod> --write` puts the files back
- after a rules change: `macros <mod> --write` rewrites the scale_<group> macros; `check <mod> --real <weapons.tsv>` lists who is off
- this page: `doc <mod> --real <weapons.tsv>`

GUI (ARSENAL, node tools/gui/gui.js): Units & Balance tab > Balance > card Range scale (calculator, the groups with add, change and exceptions, check, apply to a weapon, undo).

A new group needs: a name (a-z 0-9 _), an aim (direct, adaptive, curved or preset), a range scale (and an offset if the line does not start at 0), a speed rule for direct aim (speed_scale K or a fixed speed), a gravity (fit45, a number, none, or arc S G = the arc that speed S flew with gravity G, kept at the new speed), a note with [V] [I] or [T], and its members. The rules file is SDL; the game never reads it, only the generated macros.

## State in RobZ Realism (2026-11-28, not run in the game)

- This page is generated: `node tools/rangescale/rangescale.js doc "<mod folder>" --real notes/robz-weapon-scales-real.tsv --out notes/robz-weapon-scales.md`. This section is added by hand after it; keep it when the page is made again.
- Real data per weapon (velocity, max range, source, the scale each file has): notes/robz-weapon-scales-real.tsv (632 weapon files). One row per class: notes/robz-weapon-scales-classes.tsv.
- In the mod: `resource/properties/robz/range_scale.rules.inc` (the groups; no game exe reads it), `resource/properties/robz/range_scale.inc` (generated macros `scale_barrage`, `scale_howitzer`, `scale_infantry_gun`, `scale_mortar_heavy`, `scale_mortar_direct`, `scale_rocket`) and one include line in `resource/set/stuff/gun/.presets` and `resource/set/stuff/reactive/.presets` (marked `RANGESCALE`). Undo tag rangescale-20261128.
- No weapon file calls the macros, so `macrostd lint` lists the six as never called (DEFINE_DEAD); leave them out of a macrostd `dead` step.
- [T] Nothing here has been loaded in the game: the include line, the macros, and the weapon values changed on 2026-11-28. The macro arithmetic rules are read from the engine code (limits SDL-15, SDL-26 to SDL-28, SDL-50).
- What a game range stands for (owner, 2026-11-28): outside artillery every range is the effective range against the weapon's typical target, not its maximum range. Tank and AT guns: against armour. Small arms: against a man (an MG against an area target). AT launchers: against a tank. Mortars and rockets: against an area target. The group titles in the rules file say this.
- What is scaled from the real maximum range: only `barrage` and `howitzer` (1/30 of the real max range at 45 degrees, owner rule). `infantry_gun` (1/15) is a fit to the files [I]. `mortar_direct` holds one file's range (t4_30cm, 265 m). `mortar_heavy` and `rocket` take the real max range as their input, but only to order the weapons on a line with a large offset (a fit to the files [I]); the result is an effective range, not a share of the maximum range. The other eight groups are fixed tiers. Aim (2026-11-28): no group and no weapon file uses adaptive aim any more.
- A macro gives the exact value (ZiS-3: 13290 m gives 443 m); the hand values in the files are rounded to 10 m (440). `apply --plain` writes the rounded value as plain keys.
- Sky box: a macro cannot test the shell ceiling. The tool tests it for each weapon (worst spread roll, ground 40 m + 5 m) and, only for a weapon that would cross it, writes marked override lines. Since the direct-aim change of 2026-11-28 the sky box guns of the `howitzer` group carry a "SKYFIX direct" gravity (below the 45 deg fit, range reached at 32.9 to 35.3 deg) and their exception reason gives it; nine former sky box exceptions now fit at 45 deg and are on the rule. notes/robz-skyfix-revert.md describes the old adaptive-aim pins and is out of date for these guns.
- Dropped from the mod on 2026-11-28 (owner: drop the unused), copies under undo tag unused-20261128: the barrage files `90mm_m90_53_2` and `155mm_long` (no file under resource/entity or resource/set named them) and the rocket files `nebel2.weapon` and `nebel3.weapon` (named only in two commented-out places of `np_sdkfz251_1w.def`).
- Owner order of 2026-11-28, done (every value in BALANCE.md section 0r, undo tag rocketmv-20261128):
  - Rockets fly at their real muzzle velocity (changed later the same day to one third of it, see the next order). Group `rocket`: `speed_scale 1`, `gravity arc 100 3`. That is: gravity = 3 x (speed / 100) squared, which keeps the arc that speed 100 with gravity 3 flew (range at 45 degrees 339 m). The range, the launch angle to every distance and the top of the arc are unchanged; only the flight time is shorter. Three per-weapon arcs are kept as exceptions: Sturmtiger first file (arc of 100 / 1.5), Type 4 20 cm (60 / 1.25), Tulip (200 / 3).
  - The other choice would have been gravity fitted so each launcher reaches its range exactly at 45 degrees, as the barrage guns do. It was not taken: it changes every launch angle (now 16 to 38 degrees) and with them what a launcher with a limited elevation can reach.
  - AT launchers (a tier group, the rules file does not rule their speed): speed is the real muzzle velocity, gravity scaled the same way. Bazooka 81, Panzerschreck 110, Raketenwerfer 43 140, Type 4 160, Faustpatrone 28. Panzerfaust 30 / 60 / 100 (30 / 45 / 60) and the M18 (370) already had it.
  - PIAT: new file `set/stuff/bazooka/piatrocket.weapon` in the mod (the stock file was used before): gravity 2.5 -> 1.5246. Launch angle at 75 m: 9.29 degrees before, bazooka 1.92, now 5.60 (the middle).
  - calliope and nebel: gravity put on the group value 3 (was 2.5 and 3.5), then scaled. Ranges 280 and 250 stay.
  - 105mm_40_43m (Zrinyi II): the file was `105mm_k18` with another range (speed 835, 206 mm at 20 m). Now range 190 190, speed 448 (source: 105 mm MAVAG 40/43M, L/20.5, 448 m/s, 10.4 km), damage values of `105mm_stuh42` [I: no source gives the penetration of the Hungarian shells]. The unit price was not changed.
- Owner order of 2026-11-28, later ("the rocket artillery feels really fast", "Okay set them to 1/3 for the rocket artillery"), done (every value in BALANCE.md section 0w, undo tag rocketthird-20261128): group `rocket` `speed_scale 1` -> `0.33`, the value of the barrage group. The 19 rocket files fly at one third of the real muzzle velocity (47.85 to 117.15 m/s); gravity keeps each weapon's arc (x 0.33 squared), so range, launch angle and the top of the arc stay and the flight takes about 3 times as long [computed, not run in the game]. The AT launchers keep the real muzzle velocity.
- Owner order of 2026-11-28, later ("make all of the adaptive aim howitzers direct"; infantry guns and the Type 4 30 cm mortar: "Yes they should be direct as well"), done (every value in BALANCE.md section 0x, undo tag howdirect-20261128) [computed, not run in the game]:
  - `howitzer` (34 files): direct aim, `speed_scale 0.33`, `gravity fit45`, as `barrage`. Range unchanged; 7 sky box guns reach their range at 32.9 to 35.3 deg, the others at 43.71 deg (fit uses 9.82).
  - `infantry_gun` (6 files): direct aim, speed 1 x MV kept, `gravity fit45` (gravities 17.96 to 49.61, flights 1 to 1.7 s).
  - `t4_30cm`: out of `mortar_heavy` into the new group `mortar_direct` (direct aim, range 265 and speed 100 kept, gravity fitted to 45 deg).
  - The five howitzer presets in `set/stuff/gun/.presets` are `{aimtype direct}`; per-ammo aimRange pins removed (only the adaptive angle used them). No unit file changed: the definition side does not read the aim type.
  - Short shots land flatter: 7.23 / 14.98 / 43.71 deg at 25 / 50 / 100 % of the range (adaptive was 11.25 / 22.5 / 45).
  - Five units cannot elevate to full range (M7 105 mm, Hummel, sdkfz138_1 sIG 33, M43 76 mm about 220 of 265 m, Skoda 75 mm about 192 of 250 m); none lost reach against adaptive aim.
- Sources of the real velocities added in this round: Bazooka 265 ft/s (https://en.wikipedia.org/wiki/Bazooka), Raketenwerfer 43 140 m/s, effective 230 m against a moving target (https://en.wikipedia.org/wiki/8.8_cm_Raketenwerfer_43), Panzerschreck 110 m/s (https://en.wikipedia.org/wiki/Panzerschreck), Faustpatrone 28 m/s and Panzerfaust 30 30 m/s by the table of https://en.wikipedia.org/wiki/Panzerfaust (the text of the same page says 45 m/s for the Panzerfaust 30), PIAT 76 m/s (https://en.wikipedia.org/wiki/PIAT), M-8 rocket 315 m/s (https://ru.wikipedia.org/wiki/%D0%91%D0%9C-8-48), M-31 rocket 245 m/s (https://en.missilery.info/node/13310; weak: no better source found), M8 rocket 270 m/s (https://en.wikipedia.org/wiki/M8_(rocket)), 28/32 cm Wurfkoerper 145 m/s (https://en.wikipedia.org/wiki/28/32_cm_Nebelwerfer_41).
- Still off the rule, an owner call:
  - raketenwerfer43 (range 120, group cap 90): keep 120 and name a tier for the carriage launcher, or lower it. Real effective range 230 m against 150 m for the Panzerschreck (game 75), so 120 keeps the same half scale.
  - rifle grenades em3_mark1 65, garand_grenade 75, type99rifle_at 75 against the 95 of rifle_grenade.pattern: name them a second tier (65 to 75) or raise them.
- Still open from the gun audit (notes/robz-gunaxis.md, Finding 5): range and velocity values that differ from the real data (sIG 33, leIG 18, M43, Type 38, Type 41, Resita, GPF, obice 149/40, M7, Skoda).
- Owner order of 2026-12-05 ("Direct fire guns should use the scaled max range where 250 ..."), done (BALANCE.md
  0zzzzzc, notes/robz-direct-gravity.md, open item N-229) [computed, not run in the game]: the direct groups
  `direct_hv` and `direct_lowvel` (194 files) get gravity per round = speed^2 / (9.82 x R45), R45 = real max range x
  0.125, capped at 1466 m (the Brummbar 45 deg range before) and raised where the gun elevation limit would block the
  aimed range. Aimed ranges unchanged; `aa_autocannon` and the indirect groups unchanged. The group notes in
  range_scale.rules.inc say so; tools/rangescale reads the new per-ammo lines.
  UNDONE 2026-12-05 (owner: "Keep the direct fire guns on the scale they were on. Just note this for future
  theory."): the bullet above is not live; direct-fire guns keep their earlier gravity.

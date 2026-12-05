# RobZ Realism 1.31.0: gravity of the direct-fire guns (directgrav, 2026-12-05)

STATUS: NOT IN THE MOD. FUTURE THEORY ONLY.
Owner 2026-12-05: "No undo that. Keep the direct fire guns on the scale they were on. Just note this for
future theory."
The change (commit a7b0341c8) was undone the same day: all 194 gun files and range_scale.rules.inc are back to
their state before it, byte for byte, and the direct-fire guns keep the gravity scale they had. Everything below
describes the rule as it was tried, for later reference. Do not apply it without a new owner go.

What this is : the gravity rule for direct-fire guns and direct modes, the cap, and every value set.
Owner words  : "Direct fire guns should use the scaled max range where 250 equals 2km vs their actual full range
               scaled to determine the amount of gravity needed. Only exception is there should be a cap like
               things like the brumbar had so things can't hill camp" (2026-12-05); earlier the same day: "Is it a
               direct fire gun? Those don't sign of 45 angle requirement. If it's the indirect mode then it's range
               should be scaled like everything else".
Status       : in the loose tree, computed, NOT run in the game. Every value here is [T].
Scripts      : E:/arsenal-tmp/wave23/directgrav/ (compute.js, apply.js, apply2.js; undo copies in orig/).
Also see     : robz-weapon-scales.md (all range groups), BALANCE.md 0zzzzzc, open item N-229.

## 1. The rule as applied

Reading [I] (the main session's reading, not the owner's words): for a direct-fire gun or mode the game 45 deg
range that sets gravity is the gun's real full (maximum) range x 0.125 (250 game m = 2000 real m), the real
muzzle velocity stays:

    R45     = real max range x 0.125, then the cap and the elevation floor below
    gravity = speed x speed / (9.82 x R45)          (mod unit: 450 m/s with gravity 1.44 gives 14320 m)

- Per round type: every round of a gun keeps its own speed and gets its own gravity, so all rounds of one gun
  have the same 45 deg range (AP, HE, APCR, HEAT, canister, smoke).
- Aimed ranges ({range}) are NOT changed. Indirect (barrage) modes keep the 1/30 scale and the 45 deg fit.
- Direct and indirect were told apart by the rangescale groups: direct_hv (136 files) and direct_lowvel (58
  files, the direct files of tank, AT, assault and field guns and the direct "_2" files of howitzers) are
  direct; barrage, howitzer and infantry_gun are the indirect modes; a gun with both modes has one file per mode
  and each file follows its own rule.
- Not changed: aa_autocannon (25 files: AA guns and autocannons, an owner question), 125mm_ampulomet (a
  projector), 290mm_mortar (spigot mortar), vanilla files not in the mod (5 used ones inherit from a changed
  file: 75mm_k51(l24), 75mm_m6, 76mm_zis5, 85mm_d5s, 85mm_d5t; also 88mm_flak41 from 88mm_flak18).
- Written as lines at the end of each file: one default {gravity G} and one {parameters "tag" {gravity G}} per
  round speed that differs from the default. In 14 veteran and elite files a preset call had set a block's own
  gravity and an unchanged default does not reach it: those blocks got their own line too (second pass).

## 2. The cap ("like the brumbar had")

- Found: no explicit cap of any kind on the Brummbar in the mod, its git history, the notes, BALANCE.md or
  CHANGES.md. gun/150mm_stuh43 has {range 190 190} (aimed and max range equal), speed 240 and gravity 4 from
  range_grazing_howitzer; brummbar.def gun_rot1 limits -30 8 (about +31 deg, the real limit). Base game: speed
  200, gravity 3.5.
- Reading [I]: what the Brummbar had and the flat guns did not is a short 45 deg range, so its shell drops and
  does not fly on far past the aimed point from a hill. The cap is that range: speed 240 x 240 / (9.82 x 4) =
  1466 m. No gun gets a 45 deg range above 1466 m (= 11.7 km real); 84 files are capped.
- Mechanism: a ceiling on the 45 deg range, i.e. a floor on gravity. The aimed range keeps gating fire.

## 3. The elevation floor (added by this job, an owner question)

A launch angle above the gun's elevation limit cannot be reached (limits AI-27): the gun would not fire at its
aimed range. Where the rule would need that, R45 is raised so the aimed range needs no more than the lowest
elevation limit of the units carrying the gun minus 1 deg (gunaxis survey of 2026-11-28, notes/robz-gunaxis.tsv).
17 files; most of them have published maximum ranges that look like effective ranges (2-pdr 1600 m, PaK 38
2700 m, 25 mm Hotchkiss 1800 m, QF 3-inch howitzer 1829 m).

Counts: 194 files, 93 on the rule, 84 capped, 17 raised by the elevation floor; 1191
lines. Real ranges: 149 from the mod's sourced tables [H], 6 [I] (a twin gun), 39 estimates [E].

## 4. Worked examples (20 m hill: where the shell lands when aimed at the aimed range on the hill's level)

- 75mm_41m: real 6876 m [E] x 0.125 = 859.5 m; speed 450, gravity 4 -> 23.992; at the aimed 190 m: launch 6.39 deg
  (was 1.06), arc top 5.3 m (was 0.88); aimed at 190 m from a 20 m hill the shell lands at 302 m (was 559 m); others:
  apcr 930 m/s 4 -> 102.47
- 75mm_pak40: real 7678 m [H] x 0.125 = 959.8 m; speed 792, gravity 1.5 -> 66.555; at the aimed 200 m: launch 6.01 deg
  (was 0.13), arc top 5.3 m (was 0.12); aimed at 200 m from a 20 m hill the shell lands at 319 m (was 1409 m); others:
  fg 570 m/s 10 -> 34.473, apcr 990 m/s 1.5 -> 103.99, heat_shell 450 m/s 1.5 -> 21.486
- 88mm_flak36: real 14860 m [H] x 0.125 = 1857.5 m (cap -> 1466.0 m); speed 810, gravity 1.5 -> 45.575; at the aimed
  230 m: launch 4.51 deg (was 0.15), arc top 4.5 m (was 0.15); aimed at 230 m from a 20 m hill the shell lands at 382
  m (was 1455 m); others: fg 820 m/s 10 -> 46.707, apcr 1000 m/s 1.5 -> 69.463, heat_shell 600 m/s 1.5 -> 25.007
- 75mm_kwk37: real 6200 m [H] x 0.125 = 775.0 m; speed 440, gravity 4 -> 25.439; at the aimed 180 m: launch 6.72 deg
  (was 1.05), arc top 5.3 m (was 0.82); aimed at 180 m from a 20 m hill the shell lands at 287 m (was 543 m); others:
  fg 420 m/s 5.429362 -> 23.179, heat_shell 450 m/s 4 -> 26.608
- 150mm_stuh43: real 4572 m [H] x 0.125 = 571.5 m; speed 240, gravity 4 -> 10.263; at the aimed 190 m: launch 9.71 deg
  (was 3.72), arc top 8.1 m (was 3.09); aimed at 190 m from a 20 m hill the shell lands at 272 m (was 355 m); others:
  heat_shell 280 m/s 4 -> 13.97
- 76mm_zis3: real 13290 m [H] x 0.125 = 1661.3 m (cap -> 1466.0 m); speed 680, gravity 1.5 -> 32.12; at the aimed 190
  m: launch 3.72 deg (was 0.17), arc top 3.1 m (was 0.14); aimed at 190 m from a 20 m hill the shell lands at 355 m
  (was 1220 m); others: apcr 950 m/s 1.5 -> 62.691, heat_shell 355 m/s 1.5 -> 8.7541
- 105mm_stuh42: real 10650 m [H] x 0.125 = 1331.3 m; speed 390, gravity 4 -> 11.635; at the aimed 190 m: launch 4.10
  deg (was 1.41), arc top 3.4 m (was 1.17); aimed at 190 m from a 20 m hill the shell lands at 344 m (was 500 m);
  others: fg 470 m/s 10 -> 16.898, apcr 475 m/s 4 -> 17.259, heat_shell 495 m/s 4 -> 18.743
- 122mm_d25: real 19800 m [H] x 0.125 = 2475.0 m (cap -> 1466.0 m); speed 792, gravity 1.5 -> 43.572; at the aimed 250
  m: launch 4.91 deg (was 0.17), arc top 5.4 m (was 0.18); aimed at 250 m from a 20 m hill the shell lands at 397 m
  (was 1436 m)
- 50mm_pak38: real 2700 m [H] x 0.125 = 337.5 m (elevation floor -> 433.4 m); speed 835, gravity 1.5 -> 163.81; at the
  aimed 190 m: launch 13.00 deg (was 0.11), arc top 11.0 m (was 0.10); aimed at 190 m from a 20 m hill the shell lands
  at 255 m (was 1474 m); others: fg 550 m/s 10 -> 71.073, apcr 1180 m/s 1.5 -> 327.15, heat_shell 110 m/s 1.5 ->
  2.8429
- 57mm_oqf: real 4600 m [H] x 0.125 = 575.0 m (elevation floor -> 614.9 m); speed 830, gravity 1.5 -> 114.1; at the
  aimed 190 m: launch 9.00 deg (was 0.12), arc top 7.5 m (was 0.10); aimed at 190 m from a 20 m hill the shell lands
  at 277 m (was 1466 m); others: heat_shell 807 m/s 1.5 -> 107.86, apcr 1220 m/s 1.5 -> 246.51

## 5. All files

Columns: real m = real max range used; t = tag; x0.125 = scaled range; R45 = the 45 deg range set; why = cap,
elevation floor or - (rule); aim = aimed range; elev = lowest elevation limit (deg, - = not in the survey);
need = launch angle at the aimed range now; speed / old g / new g = the default round.

| file                 | gr | real m | t | x0.125 |    R45 | why  | aim |  elev |  need | speed |  old g |   new g |
|----------------------|----|--------|---|--------|--------|------|-----|-------|-------|-------|--------|---------|
| 100mm_d10c           | hv |  14600 | H | 1825.0 | 1466.0 | cap  | 250 |    20 |  4.91 |   880 |    1.5 |  53.792 |
| 100mm_d10c_vet       | hv |  14600 | H | 1825.0 | 1466.0 | cap  | 250 |    20 |  4.91 |   880 |    1.5 |  53.792 |
| 105mm_40_43m         | lv |  10400 | H | 1300.0 | 1300.0 | -    | 190 |    15 |   4.2 |   448 |      4 |  15.722 |
| 105mm_k18            | hv |  25278 | E | 3159.8 | 1466.0 | cap  | 230 |     - |  4.51 |   835 |    1.5 |  48.431 |
| 105mm_l31_2          | lv |  10675 | H | 1334.4 | 1334.4 | -    | 190 |    50 |  4.09 |   475 |      4 |  17.219 |
| 105mm_m2a1_2         | lv |  11160 | H | 1395.0 | 1395.0 | -    | 190 |    15 |  3.91 |   472 |      4 |  16.263 |
| 105mm_m2a1_2_vet     | lv |  11270 | H | 1408.8 | 1408.8 | -    | 190 |    50 |  3.88 |   472 |      4 |  16.104 |
| 105mm_m4a3           | lv |  11160 | H | 1395.0 | 1395.0 | -    | 190 |    20 |  3.91 |   472 |      4 |  16.263 |
| 105mm_stuh42         | lv |  10650 | H | 1331.3 | 1331.3 | -    | 190 |    20 |   4.1 |   390 |      4 |  11.635 |
| 105mm_stuh42_vet     | lv |  10650 | H | 1331.3 | 1331.3 | -    | 200 |    20 |  4.32 |   390 |      4 |  11.635 |
| 105mm_type6          | hv |  33130 | E | 4141.3 | 1466.0 | cap  | 250 |     8 |  4.91 |  1000 |    1.5 |  69.463 |
| 105mm_type91_2       | lv |  10770 | H | 1346.3 | 1346.3 | -    | 190 |    50 |  4.06 |   546 |      4 |   22.55 |
| 114mm_bl45_2         | lv |  18750 | H | 2343.8 | 1466.0 | cap  | 200 | 74.99 |  3.92 |   686 |      4 |  32.689 |
| 120mm_type97         | lv |   5300 | H |  662.5 |  662.5 | -    | 190 |    30 |  8.33 |   290 |      6 |  12.927 |
| 122mm_a19s           | hv |  19800 | H | 2475.0 | 1466.0 | cap  | 250 |    20 |  4.91 |   792 |    1.5 |  43.572 |
| 122mm_a19s_vet       | hv |  19800 | H | 2475.0 | 1466.0 | cap  | 250 |    20 |  4.91 |   792 |    1.5 |  43.572 |
| 122mm_d25            | hv |  19800 | H | 2475.0 | 1466.0 | cap  | 250 |    20 |  4.91 |   792 |    1.5 |  43.572 |
| 122mm_d25_elite      | hv |  19800 | H | 2475.0 | 1466.0 | cap  | 250 |    20 |  4.91 |   792 |    1.5 |  43.572 |
| 122mm_d25_vet        | hv |  19800 | H | 2475.0 | 1466.0 | cap  | 250 |    20 |  4.91 |   792 |    1.5 |  43.572 |
| 122mm_m30_2          | lv |  11800 | H | 1475.0 | 1466.0 | cap  | 200 |    50 |  3.92 |   515 |      4 |  18.423 |
| 122mm_m30s           | lv |  11720 | H | 1465.0 | 1465.0 | -    | 200 |    25 |  3.92 |   515 |      4 |  18.436 |
| 128mm_kwk44          | hv |  24410 | H | 3051.3 | 1466.0 | cap  | 260 |     - |  5.11 |   930 |    1.5 |  60.079 |
| 128mm_l61            | hv |  21762 | E | 2720.3 | 1466.0 | cap  | 250 |     - |  4.91 |   880 |    1.5 |  53.792 |
| 128mm_pak44          | hv |  24410 | H | 3051.3 | 1466.0 | cap  | 260 |    15 |  5.11 |   930 |    1.5 |  60.079 |
| 128mm_pak44_vet      | hv |  24410 | H | 3051.3 | 1466.0 | cap  | 260 |    15 |  5.11 |   930 |    1.5 |  60.079 |
| 150mm_sfh18_2        | lv |  13250 | H | 1656.3 | 1466.0 | cap  | 200 |    42 |  3.92 |   520 |      4 |  18.783 |
| 150mm_sig33          | lv |   4700 | H |  587.5 |  587.5 | -    | 190 |    20 |  9.43 |   240 |      4 |   9.984 |
| 150mm_sig33a_2       | lv |   4700 | H |  587.5 |  587.5 | -    | 190 |    42 |  9.43 |   240 |      4 |   9.984 |
| 150mm_sig33b         | lv |   4700 | H |  587.5 |  587.5 | -    | 190 |     - |  9.43 |   240 |      4 |   9.984 |
| 150mm_stuh43         | lv |   4572 | H |  571.5 |  571.5 | -    | 190 | 30.86 |  9.71 |   240 |      4 |  10.263 |
| 150mm_type38         | lv |   7200 | H |  900.0 |  900.0 | -    | 190 |    50 |  6.09 |   290 |      4 |  9.5157 |
| 150mm_type96_2       | lv |  11900 | H | 1487.5 | 1466.0 | cap  | 200 | 45.05 |  3.92 |   540 |      4 |  20.255 |
| 150mm_type_89_2      | lv |  18100 | H | 2262.5 | 1466.0 | cap  | 210 |    45 |  4.12 |   875 |      4 |  53.183 |
| 152mm_bl6_2          | lv |  10430 | H | 1303.8 | 1303.8 | -    | 200 |    50 |  4.41 |   430 |      4 |  14.442 |
| 152mm_d1_2           | lv |  12400 | H | 1550.0 | 1466.0 | cap  | 200 | 50.67 |  3.92 |   508 |      4 |  17.926 |
| 152mm_m10t           | lv |  12541 | E | 1567.6 | 1466.0 | cap  | 200 |    15 |  3.92 |   530 |      4 |  19.512 |
| 152mm_ml20_2         | lv |  17230 | H | 2153.8 | 1466.0 | cap  | 210 | 45.24 |  4.12 |   655 |      4 |  29.801 |
| 152mm_ml20a          | lv |  17230 | H | 2153.8 | 1466.0 | cap  | 210 | 18.56 |  4.12 |   655 |      4 |  29.801 |
| 152mm_ml20a_vet      | lv |  17230 | H | 2153.8 | 1466.0 | cap  | 220 |    20 |  4.32 |   655 |      4 |  29.801 |
| 155mm_longtom_2      | lv |  23220 | H | 2902.5 | 1466.0 | cap  | 210 | 50.15 |  4.12 |   853 |      4 |  50.542 |
| 155mm_longtom_2_vet  | lv |  23220 | H | 2902.5 | 1466.0 | cap  | 210 | 50.15 |  4.12 |   853 |      4 |  50.542 |
| 155mm_m114_2         | lv |  14955 | H | 1869.4 | 1466.0 | cap  | 200 | 50.08 |  3.92 |   564 |      4 |  22.096 |
| 155mm_m114_2_vet     | lv |  14955 | H | 1869.4 | 1466.0 | cap  | 200 | 50.08 |  3.92 |   564 |      4 |  22.096 |
| 155mm_m12_2          | lv |  18375 | H | 2296.9 | 1466.0 | cap  | 210 |    50 |  4.12 |   735 |      4 |  37.526 |
| 155mm_m12_2_vet      | lv |  18375 | H | 2296.9 | 1466.0 | cap  | 210 |    50 |  4.12 |   735 |      4 |  37.526 |
| 170mm_kanone_18_2    | lv |  29600 | H | 3700.0 | 1466.0 | cap  | 210 |    70 |  4.12 |   860 |      4 |  51.375 |
| 183mm_bl72_2         | lv |  15500 | H | 1937.5 | 1466.0 | cap  | 210 | 50.15 |  4.12 |   517 |      4 |  18.567 |
| 203mm_gun_2          | lv |  17890 | H | 2236.3 | 1466.0 | cap  | 210 |  59.3 |  4.12 |   600 |      4 |  25.007 |
| 203mm_m115_2         | lv |  16800 | H | 2100.0 | 1466.0 | cap  | 210 | 50.15 |  4.12 |   587 |      4 |  23.935 |
| 203mm_m115_2_vet     | lv |  16800 | H | 2100.0 | 1466.0 | cap  | 210 | 50.15 |  4.12 |   587 |      4 |  23.935 |
| 210mm_mrs18_2        | lv |  16700 | H | 2087.5 | 1466.0 | cap  | 210 |    70 |  4.12 |   550 |      4 |  21.013 |
| 25mm_1934            | hv |   1800 | H |  225.0 |  225.0 | -    | 180 |     - | 26.57 |   900 |   none |   366.6 |
| 25mm_sa35            | hv |   1800 | H |  225.0 |  480.5 | elev | 180 |    12 |    11 |   900 |   none |  171.66 |
| 280mm_gun_2          | lv |  10650 | H | 1331.3 | 1331.3 | -    | 210 |  59.3 |  4.54 |   420 |      4 |  13.494 |
| 28mm_spzb41          | hv |   3390 | E |  423.8 |  423.8 | -    | 150 |  15.1 | 10.37 |  1400 |    1.5 |  471.02 |
| 37mm_hori            | hv |   5679 | E |  709.9 | 1221.5 | elev | 170 |     5 |     4 |   780 |    1.5 |  50.721 |
| 37mm_kwk36           | hv |   5484 | H |  685.5 |  685.5 | -    | 170 |    22 |  7.18 |   762 |    1.5 |  86.256 |
| 37mm_kwk38t          | hv |   5484 | H |  685.5 |  685.5 | -    | 170 |    15 |  7.18 |   762 |    1.5 |  86.256 |
| 37mm_l40             | hv |   5811 | E |  726.4 |  726.4 | -    | 180 |    12 |  7.17 |   792 |   none |  87.938 |
| 37mm_m3              | hv |   6900 | H |  862.5 |  862.5 | -    | 180 |    20 |  6.02 |   883 |    1.5 |  92.056 |
| 37mm_m5              | hv |   6900 | H |  862.5 |  862.5 | -    | 180 |     9 |  6.02 |   883 |    1.5 |  92.056 |
| 37mm_m6              | hv |   6900 | H |  862.5 |  862.5 | -    | 180 |    15 |  6.02 |   883 |    1.5 |  92.056 |
| 37mm_pak35           | hv |   5484 | H |  685.5 |  685.5 | -    | 170 | 15.63 |  7.18 |   762 |    1.5 |  86.256 |
| 37mm_pak36           | hv |   5484 | H |  685.5 |  685.5 | -    | 170 |    10 |  7.18 |   762 |    1.5 |  86.256 |
| 37mm_type38          | hv |   3595 | E |  449.4 |  453.8 | elev | 170 |    12 |    11 |   575 |    1.5 |  74.191 |
| 40mm_41m             | hv |   1661 | E |  207.6 |  404.7 | elev | 190 |    15 |    14 |   812 |    1.5 |   165.9 |
| 40mm_42m             | hv |   1624 | E |  203.0 |  582.5 | elev | 180 |    10 |     9 |   800 |    1.5 |  111.89 |
| 40mm_oqf2pdr         | hv |   1600 | H |  200.0 |  550.1 | elev | 170 |    10 |     9 |   808 |    1.5 |  120.85 |
| 40mm_oqf2pdr_at      | hv |   1600 | H |  200.0 |  362.1 | elev | 170 |    15 |    14 |   808 |    1.5 |   183.6 |
| 40mm_oqf2pdr_lj      | hv |   1600 | H |  200.0 |  200.0 | -    | 170 |     - | 29.11 |  1189 |    1.5 |  719.82 |
| 45mm_20k             | hv |   3715 | E |  464.4 |  559.1 | elev | 170 |  9.85 |  8.85 |   760 |    1.5 |  105.19 |
| 45mm_20k_at          | hv |   3715 | E |  464.4 |  550.1 | elev | 170 |    10 |     9 |   760 |    1.5 |  106.92 |
| 45mm_20k_vet         | hv |   3715 | E |  464.4 |  464.4 | -    | 180 |    25 |  11.4 |   760 |    1.5 |  126.66 |
| 45mm_m42             | hv |   4550 | H |  568.8 |  568.8 | -    | 180 |    25 |  9.23 |   870 |    1.5 |  135.52 |
| 45mm_m42_vet         | hv |   4550 | H |  568.8 |  568.8 | -    | 190 |    25 |  9.76 |   870 |    1.5 |  135.52 |
| 47mm_m47_32          | hv |   7000 | H |  875.0 |  875.0 | -    | 200 |     - |  6.61 |   630 |   none |  46.191 |
| 47mm_m47_40          | hv |   9183 | E | 1147.9 | 1147.9 | -    | 200 |    10 |  5.02 |   755 |   none |  50.569 |
| 47mm_type1           | hv |   6900 | H |  862.5 |  862.5 | -    | 180 | 10.01 |  6.02 |   830 |    1.5 |  81.337 |
| 50mm_kwk38           | hv |   2050 | E |  256.3 |  269.9 | elev | 180 | 21.91 | 20.91 |   685 |    1.5 |  177.01 |
| 50mm_kwk39           | hv |   2700 | H |  337.5 |  337.5 | -    | 190 |    20 | 17.13 |   835 |    1.5 |  210.37 |
| 50mm_pak38           | hv |   2700 | H |  337.5 |  433.4 | elev | 190 |    14 |    13 |   835 |    1.5 |  163.81 |
| 50mm_pak38_elite     | hv |   2700 | H |  337.5 |  479.0 | elev | 210 |    14 |    13 |   835 |    1.5 |  148.21 |
| 50mm_pak38_vet       | hv |   2700 | H |  337.5 |  456.2 | elev | 200 |    14 |    13 |   835 |    1.5 |  155.62 |
| 57mm_m1              | hv |   4600 | H |  575.0 |  913.8 | elev | 190 |     7 |     6 |   822 |    1.5 |  75.293 |
| 57mm_oqf             | hv |   4600 | H |  575.0 |  614.9 | elev | 190 |    10 |     9 |   830 |    1.5 |   114.1 |
| 57mm_oqf_at          | hv |   4600 | H |  575.0 |  913.8 | elev | 190 |     7 |     6 |   830 |    1.5 |  76.766 |
| 57mm_type2           | hv |   4985 | E |  623.1 |  623.1 | -    | 190 | 10.01 |  8.88 |   900 |    1.5 |  132.37 |
| 57mm_type97          | hv |   4818 | E |  602.3 |  602.3 | -    | 180 |    12 |   8.7 |   355 |    1.5 |  21.309 |
| 57mm_zis2            | hv |   8400 | H | 1050.0 | 1050.0 | -    | 200 |    10 |  5.49 |   990 |    1.5 |  95.054 |
| 57mm_zis2_vet        | hv |   8400 | H | 1050.0 | 1050.0 | -    | 210 |    10 |  5.77 |   990 |    1.5 |  95.054 |
| 57mm_zis4            | hv |   8400 | H | 1050.0 | 1050.0 | -    | 200 |    10 |  5.49 |   990 |    1.5 |  95.054 |
| 75mm_41m             | lv |   6876 | E |  859.5 |  859.5 | -    | 190 |    20 |  6.39 |   450 |      4 |  23.992 |
| 75mm_41m_vet         | hv |   6876 | E |  859.5 |  859.5 | -    | 200 |    20 |  6.73 |   450 |   1.44 |  23.992 |
| 75mm_43m             | hv |   8173 | E | 1021.6 | 1021.6 | -    | 200 |    15 |  5.64 |   770 |    1.5 |  59.099 |
| 75mm_43m_vet         | hv |   8173 | E | 1021.6 | 1021.6 | -    | 210 |    20 |  5.93 |   770 |    1.5 |  59.099 |
| 75mm_dt              | hv |  11400 | H | 1425.0 | 1425.0 | -    | 200 |    37 |  4.03 |   792 |    1.5 |  44.825 |
| 75mm_dt_elite        | hv |  11400 | H | 1425.0 | 1425.0 | -    | 220 |    37 |  4.44 |   792 |    1.5 |  44.825 |
| 75mm_kwk37           | lv |   6200 | H |  775.0 |  775.0 | -    | 180 | 21.91 |  6.72 |   440 |      4 |  25.439 |
| 75mm_kwk37_2         | lv |   6200 | H |  775.0 |  775.0 | -    | 180 |    10 |  6.72 |   440 |      4 |  25.439 |
| 75mm_kwk40           | hv |   7700 | H |  962.5 |  962.5 | -    | 200 |    22 |     6 |   740 |    1.5 |  57.936 |
| 75mm_kwk40(l48)      | hv |   7700 | H |  962.5 |  962.5 | -    | 200 |    22 |     6 |   750 |    1.5 |  59.513 |
| 75mm_kwk40(l48)_vet  | hv |   7700 | H |  962.5 |  962.5 | -    | 210 |    22 |   6.3 |   750 |    1.5 |  59.513 |
| 75mm_kwk40_vet       | hv |   7700 | H |  962.5 |  962.5 | -    | 210 |    22 |   6.3 |   740 |    1.5 |  57.936 |
| 75mm_kwk42           | hv |   9850 | H | 1231.3 | 1231.3 | -    | 230 |    14 |  5.38 |   935 |    1.5 |  72.305 |
| 75mm_kwk42_ace       | hv |   9850 | H | 1231.3 | 1231.3 | -    | 250 |    14 |  5.86 |   935 |    1.5 |  72.305 |
| 75mm_kwk42_veteran   | hv |   9850 | H | 1231.3 | 1231.3 | -    | 240 |    14 |  5.62 |   935 |    1.5 |  72.305 |
| 75mm_leig18          | lv |   3550 | H |  443.8 |  443.8 | -    | 180 |    79 | 11.97 |   380 |      4 |  33.137 |
| 75mm_m1897a4         | hv |  12430 | H | 1553.8 | 1466.0 | cap  | 190 | 29.03 |  3.72 |   619 |    1.5 |  26.616 |
| 75mm_m2              | lv |   8790 | H | 1098.8 | 1098.8 | -    | 180 |    15 |  4.71 |   380 |      4 |  13.383 |
| 75mm_m2a             | lv |   8790 | H | 1098.8 | 1098.8 | -    | 180 |    40 |  4.71 |   380 |      4 |  13.383 |
| 75mm_m3              | hv |  12802 | H | 1600.3 | 1466.0 | cap  | 190 |     9 |  3.72 |   619 |    1.5 |  26.616 |
| 75mm_m75_18          | hv |  11283 | E | 1410.4 | 1410.4 | -    | 190 |    18 |  3.87 |   450 |   none |  14.621 |
| 75mm_m75_27          | hv |   9657 | E | 1207.1 | 1207.1 | -    | 190 |    10 |  4.53 |   502 |    1.5 |  21.259 |
| 75mm_m75_32          | hv |  13383 | E | 1672.9 | 1466.0 | cap  | 200 |     - |  3.92 |   624 |    1.5 |  27.047 |
| 75mm_m75_34          | hv |  12500 | H | 1562.5 | 1466.0 | cap  | 200 |    17 |  3.92 |   624 |    1.5 |  27.047 |
| 75mm_mk5             | hv |  12802 | H | 1600.3 | 1466.0 | cap  | 190 |    15 |  3.72 |   619 |    1.5 |  26.616 |
| 75mm_pak39           | hv |   7700 | H |  962.5 |  962.5 | -    | 200 |    11 |     6 |   750 |    1.5 |  59.513 |
| 75mm_pak39_vet       | hv |   7700 | H |  962.5 |  962.5 | -    | 210 | 12.86 |   6.3 |   750 |    1.5 |  59.513 |
| 75mm_pak40           | hv |   7678 | H |  959.8 |  959.8 | -    | 200 |     8 |  6.01 |   792 |    1.5 |  66.555 |
| 75mm_pak40_vet       | hv |   7678 | H |  959.8 |  959.8 | -    | 210 |    17 |  6.32 |   792 |    1.5 |  66.555 |
| 75mm_stuk37          | lv |   6200 | H |  775.0 |  775.0 | -    | 180 |    12 |  6.72 |   440 |      4 |  25.439 |
| 75mm_stuk40          | hv |   7700 | H |  962.5 |  962.5 | -    | 200 |    20 |     6 |   750 |    1.5 |  59.513 |
| 75mm_stuk40_ace      | hv |   7700 | H |  962.5 |  962.5 | -    | 220 |    20 |  6.61 |   750 |    1.5 |  59.513 |
| 75mm_stuk40_l43      | hv |   7700 | H |  962.5 |  962.5 | -    | 200 |    20 |     6 |   740 |    1.5 |  57.936 |
| 75mm_stuk40_vet      | hv |   7700 | H |  962.5 |  962.5 | -    | 210 |    20 |   6.3 |   750 |    1.5 |  59.513 |
| 75mm_stuk42          | hv |   9850 | H | 1231.3 | 1231.3 | -    | 230 |    15 |  5.38 |   935 |    1.5 |  72.305 |
| 75mm_stuk42_vet      | hv |   9850 | H | 1231.3 | 1231.3 | -    | 240 |    15 |  5.62 |   935 |    1.5 |  72.305 |
| 75mm_type3           | hv |  14960 | I | 1870.0 | 1466.0 | cap  | 200 |    12 |  3.92 |   680 |    1.5 |   32.12 |
| 75mm_type41          | lv |   7022 | H |  877.8 |  877.8 | -    | 180 |  39.5 |  5.92 |   435 |      4 |  21.953 |
| 75mm_type5           | hv |  21322 | E | 2665.3 | 1466.0 | cap  | 230 |    20 |  4.51 |   865 |    1.5 |  51.974 |
| 75mm_type5_elite     | hv |  21322 | E | 2665.3 | 1466.0 | cap  | 250 |    50 |  4.91 |   865 |    1.5 |  51.974 |
| 75mm_type5a          | hv |  21322 | E | 2665.3 | 1466.0 | cap  | 230 |    15 |  4.51 |   865 |    1.5 |  51.974 |
| 75mm_type90          | hv |  14960 | H | 1870.0 | 1466.0 | cap  | 200 |    23 |  3.92 |   680 |    1.5 |   32.12 |
| 75mm_type99          | lv |   6876 | E |  859.5 |  859.5 | -    | 180 |    18 |  6.04 |   450 |      4 |  23.992 |
| 76mm_1909            | lv |   8550 | H | 1068.8 | 1068.8 | -    | 180 |    28 |  4.85 |   385 |      1 |  14.123 |
| 76mm_f32             | hv |  14058 | E | 1757.3 | 1466.0 | cap  | 190 |    15 |  3.72 |   680 |    1.5 |   32.12 |
| 76mm_f34             | hv |  13290 | H | 1661.3 | 1466.0 | cap  | 190 |    10 |  3.72 |   680 |    1.5 |   32.12 |
| 76mm_f34_vet         | hv |  13290 | H | 1661.3 | 1466.0 | cap  | 200 |    10 |  3.92 |   680 |    1.5 |   32.12 |
| 76mm_kt26            | lv |   8650 | E | 1081.3 | 1081.3 | -    | 180 |    35 |  4.79 |   390 | 4.4441 |  14.325 |
| 76mm_l11             | hv |  12091 | E | 1511.4 | 1466.0 | cap  | 190 |    10 |  3.72 |   615 |    1.5 |  26.273 |
| 76mm_m1a2            | hv |  13400 | H | 1675.0 | 1466.0 | cap  | 200 |    10 |  3.92 |   792 |    1.5 |  43.572 |
| 76mm_m1a2_fury       | hv |  13400 | H | 1675.0 | 1466.0 | cap  | 220 | 15.37 |  4.32 |   792 |    1.5 |  43.572 |
| 76mm_m1a2_vet        | hv |  13400 | H | 1675.0 | 1466.0 | cap  | 210 |    15 |  4.12 |   792 |    1.5 |  43.572 |
| 76mm_m43             | lv |   4200 | H |  525.0 |  525.0 | -    | 180 |    28 | 10.03 |   262 |      4 |  13.315 |
| 76mm_m5              | hv |  13400 | H | 1675.0 | 1466.0 | cap  | 200 |    30 |  3.92 |   792 |    1.5 |  43.572 |
| 76mm_m7              | hv |  13400 | H | 1675.0 | 1466.0 | cap  | 200 |    15 |  3.92 |   792 |    1.5 |  43.572 |
| 76mm_mk4             | hv |  10500 | H | 1312.5 | 1312.5 | -    | 230 |    15 |  5.05 |   883 |    1.5 |  60.494 |
| 76mm_mk4_2           | hv |  10500 | H | 1312.5 | 1312.5 | -    | 230 |    15 |  5.05 |   883 |    1.5 |  60.494 |
| 76mm_mk4_2elite      | hv |  10500 | H | 1312.5 | 1312.5 | -    | 250 |    15 |  5.49 |   883 |    1.5 |  60.494 |
| 76mm_mk4_elite       | hv |  10500 | H | 1312.5 | 1312.5 | -    | 250 |    15 |  5.49 |   883 |    1.5 |  60.494 |
| 76mm_mk4_vet         | hv |  10500 | H | 1312.5 | 1312.5 | -    | 240 |    15 |  5.27 |   883 |    1.5 |  60.494 |
| 76mm_qf13            | lv |   2305 | E |  288.1 |  288.1 | -    | 180 |     - | 19.33 |   210 |      4 |  15.586 |
| 76mm_qf3             | lv |   1829 | H |  228.6 |  360.0 | elev | 180 |    16 |    15 |   210 |      4 |  12.475 |
| 76mm_zis3            | hv |  13290 | H | 1661.3 | 1466.0 | cap  | 190 |    10 |  3.72 |   680 |    1.5 |   32.12 |
| 76mm_zis3_vet        | hv |  13290 | H | 1661.3 | 1466.0 | cap  | 200 |    10 |  3.92 |   680 |    1.5 |   32.12 |
| 76mm_zis5_vet        | hv |  13290 | H | 1661.3 | 1466.0 | cap  | 200 |    15 |  3.92 |   680 |    1.5 |   32.12 |
| 77mm_hv              | hv |   8553 | E | 1069.1 | 1069.1 | -    | 220 |    15 |  5.94 |   785 |    1.5 |  58.695 |
| 77mm_hv_elite        | hv |   8553 | E | 1069.1 | 1069.1 | -    | 240 |    15 |  6.49 |   785 |    1.5 |  58.695 |
| 85mm_52k             | hv |  15650 | H | 1956.3 | 1466.0 | cap  | 210 | 81.68 |  4.12 |   792 |    1.5 |  43.572 |
| 85mm_52k_vet         | hv |  15650 | H | 1956.3 | 1466.0 | cap  | 220 | 81.68 |  4.32 |   792 |    1.5 |  43.572 |
| 85mm_d5s_vet         | hv |  15650 | I | 1956.3 | 1466.0 | cap  | 220 |    20 |  4.32 |   792 |    1.5 |  43.572 |
| 85mm_d5t_vet         | hv |  15650 | I | 1956.3 | 1466.0 | cap  | 220 |    13 |  4.32 |   792 |    1.5 |  43.572 |
| 85mm_zis53           | hv |  15650 | I | 1956.3 | 1466.0 | cap  | 210 |    22 |  4.12 |   792 |    1.5 |  43.572 |
| 85mm_zis53_elite     | hv |  15650 | I | 1956.3 | 1466.0 | cap  | 230 |    22 |  4.51 |   792 |    1.5 |  43.572 |
| 85mm_zis53_vet       | hv |  15650 | I | 1956.3 | 1466.0 | cap  | 220 |    22 |  4.32 |   792 |    1.5 |  43.572 |
| 88mm_flak18          | hv |  14860 | H | 1857.5 | 1466.0 | cap  | 230 |    45 |  4.51 |   810 |    1.5 |  45.575 |
| 88mm_flak36          | hv |  14860 | H | 1857.5 | 1466.0 | cap  | 230 | 44.99 |  4.51 |   810 |    1.5 |  45.575 |
| 88mm_flak36_vet      | hv |  14860 | H | 1857.5 | 1466.0 | cap  | 240 |    45 |  4.71 |   810 |    1.5 |  45.575 |
| 88mm_flak37          | hv |  14860 | H | 1857.5 | 1466.0 | cap  | 230 |    42 |  4.51 |   810 |    1.5 |  45.575 |
| 88mm_kwk36           | hv |  10500 | H | 1312.5 | 1312.5 | -    | 230 |    15 |  5.05 |   773 |    1.5 |  46.361 |
| 88mm_kwk36_ace       | hv |  10500 | H | 1312.5 | 1312.5 | -    | 250 |    15 |  5.49 |   773 |    1.5 |  46.361 |
| 88mm_kwk36_veteran   | hv |  10500 | H | 1312.5 | 1312.5 | -    | 240 |    15 |  5.27 |   773 |    1.5 |  46.361 |
| 88mm_kwk43           | hv |   9350 | H | 1168.8 | 1168.8 | -    | 250 |    15 |  6.18 |  1000 |    1.5 |   87.13 |
| 88mm_kwk43_ace       | hv |   9350 | H | 1168.8 | 1168.8 | -    | 250 |    15 |  6.18 |  1000 |    1.5 |   87.13 |
| 88mm_kwk43_vet       | hv |   9350 | H | 1168.8 | 1168.8 | -    | 250 |    15 |  6.18 |  1000 |    1.5 |   87.13 |
| 88mm_oqfmk2_2        | lv |  12253 | H | 1531.6 | 1466.0 | cap  | 180 |    50 |  3.53 |   532 |      4 |   19.66 |
| 88mm_oqfmk2_2_vet    | lv |  12253 | H | 1531.6 | 1466.0 | cap  | 180 |    50 |  3.53 |   532 |      4 |   19.66 |
| 88mm_pak43           | hv |  15150 | H | 1893.8 | 1466.0 | cap  | 250 |    20 |  4.91 |  1000 |    1.5 |  69.463 |
| 88mm_pak43_vet       | hv |  15150 | H | 1893.8 | 1466.0 | cap  | 250 |    20 |  4.91 |  1000 |    1.5 |  69.463 |
| 88mm_pak43_vet_at    | hv |  15150 | H | 1893.8 | 1466.0 | cap  | 250 |    38 |  4.91 |  1000 |    1.5 |  69.463 |
| 88mm_type99          | hv |  14320 | E | 1790.0 | 1466.0 | cap  | 220 |     - |  4.32 |   800 |    1.5 |  44.456 |
| 90mm_m15             | hv |  23068 | E | 2883.5 | 1466.0 | cap  | 250 |    15 |  4.91 |   975 |    1.5 |  66.033 |
| 90mm_m15_ace         | hv |  23068 | E | 2883.5 | 1466.0 | cap  | 250 |    15 |  4.91 |   975 |    1.5 |  66.033 |
| 90mm_m3              | hv |  17890 | H | 2236.3 | 1466.0 | cap  | 230 |    15 |  4.51 |   853 |    1.5 |  50.542 |
| 90mm_m3_m36          | hv |  17890 | H | 2236.3 | 1466.0 | cap  | 230 |    15 |  4.51 |   853 |    1.5 |  50.542 |
| 90mm_m3_m36_vet      | hv |  17890 | H | 2236.3 | 1466.0 | cap  | 240 |    15 |  4.71 |   853 |    1.5 |  50.542 |
| 90mm_m3_vet          | hv |  17890 | H | 2236.3 | 1466.0 | cap  | 240 |    15 |  4.71 |   853 |    1.5 |  50.542 |
| 90mm_m90_53          | hv |  17400 | H | 2175.0 | 1466.0 | cap  | 230 |    18 |  4.51 |   865 |    1.5 |  51.974 |
| 90mm_m90_53_vet      | hv |  17400 | H | 2175.0 | 1466.0 | cap  | 250 |    18 |  4.91 |   865 |    1.5 |  51.974 |
| 93mm_vickers         | hv |  14132 | E | 1766.5 | 1466.0 | cap  | 230 | 69.42 |  4.51 |   793 |    1.5 |  43.682 |
| 95mm_oqf             | lv |   7315 | H |  914.4 |  914.4 | -    | 190 |    15 |     6 |   330 |      8 |  12.128 |
| np_76mm_f22          | hv |  16237 | E | 2029.6 | 1466.0 | cap  | 190 |     - |  3.72 |   800 |    1.5 |  44.456 |
| qf45                 | lv |   6218 | H |  777.3 |  777.3 | -    | 180 |    14 |   6.7 |   370 |      4 |  17.936 |
| skoda_75mm_gebirgskanone | lv |   8250 | H | 1031.3 | 1031.3 | -    | 180 |    25 |  5.03 |   380 |      4 |  14.259 |

Other round speeds (block speed old -> new gravity):

105mm_l31_2: wp/fg 472 m/s 4/10 -> 17.002; heat/heata/heatb/heatc/heat_shell 495 m/s 4 -> 18.699
105mm_m2a1_2: heat/heata/heatb/heatc/heat_shell 381 m/s 4 -> 10.597
105mm_m2a1_2_vet: heat/heata/heatb/heatc/heat_shell 381 m/s 4 -> 10.493
105mm_m4a3: heat/heata/heatb/heatc/heat_shell 381 m/s 4 -> 10.597
105mm_stuh42: wp/fg 470 m/s 4/10 -> 16.898; hvap/apds/apcr 475 m/s 4 -> 17.259;
     heat/heata/heatb/heatc/heat_shell 495 m/s 4 -> 18.743
105mm_stuh42_vet: wp/fg 470 m/s 4/10 -> 16.898; hvap/apds/apcr 475 m/s 4 -> 17.259;
     heat/heata/heatb/heatc/heat_shell 495 m/s 4 -> 18.743
128mm_kwk44: wp/fg/heat/heata/heatb/heatc/heat_shell 750 m/s 10/5/1.5 -> 39.073
128mm_pak44: wp/fg/heat/heata/heatb/heatc/heat_shell 750 m/s 10/5/1.5 -> 39.073
128mm_pak44_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 750 m/s 10/5/1.5 -> 39.073
150mm_sig33: heat/heata/heatb/heatc/heat_shell 280 m/s 4 -> 13.589
150mm_sig33a_2: heat/heata/heatb/heatc/heat_shell 280 m/s 4 -> 13.589
150mm_sig33b: heat/heata/heatb/heatc/heat_shell 280 m/s 4 -> 13.589
150mm_stuh43: heat/heata/heatb/heatc/heat_shell 280 m/s 4 -> 13.97
37mm_kwk36: wp/fg 550 m/s 10 -> 44.937; hvap/apds/apcr 1020 m/s 1.5 -> 154.55;
     heat/heata/heatb/heatc/heat_shell 110 m/s 1.5 -> 1.7975
37mm_kwk38t: wp/fg 550 m/s 10 -> 44.937; hvap/apds/apcr 1020 m/s 1.5 -> 154.55;
     heat/heata/heatb/heatc/heat_shell 110 m/s 1.5 -> 1.7975
37mm_m3: wp/fg/heat/heata/heatb/heatc/heat_shell 807 m/s 10/1.5 -> 76.891; canister 762 m/s 1.5 -> 68.555
37mm_m5: heat_shell/heat/heata/heatb/heatc/fg/wp 807 m/s 1.5/10 -> 76.891; canister 762 m/s 1.5 -> 68.555
37mm_m6: wp/fg/heat/heata/heatb/heatc/heat_shell 807 m/s 10/1.5 -> 76.891; canister 762 m/s 1.5 -> 68.555
37mm_pak35: wp/fg 550 m/s 10 -> 44.937; hvap/apds/apcr 1020 m/s 1.5 -> 154.55;
     heat/heata/heatb/heatc/heat_shell 110 m/s 1.5 -> 1.7975
37mm_pak36: wp/fg 550 m/s 10 -> 44.937; hvap/apds/apcr 1020 m/s 1.5 -> 154.55;
     heat/heata/heatb/heatc/heat_shell 110 m/s 1.5 -> 1.7975
45mm_20k: wp/fg/heat/heata/heatb/heatc/heat_shell 343 m/s 10/1.5 -> 21.426; hvap/apds/apcr 985 m/s 1.5 -> 176.7;
     canister 640 m/s 1.5 -> 74.597
45mm_20k_at: wp/fg/heat/heata/heatb/heatc/heat_shell 343 m/s 10/1.5 -> 21.778; hvap/apds/apcr 985 m/s 1.5 -> 179.6;
     canister 640 m/s 1.5 -> 75.82
45mm_20k_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 343 m/s 10/1.5 -> 25.799; hvap/apds/apcr 985 m/s 1.5 -> 212.76;
     canister 640 m/s 1.5 -> 89.821
45mm_m42: wp/fg/heat/heata/heatb/heatc/heat_shell 343 m/s 10/1.5 -> 21.065; hvap/apds/apcr 985 m/s 1.5 -> 173.72;
     canister 735 m/s 1.5 -> 96.726
45mm_m42_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 343 m/s 10/1.5 -> 21.065; hvap/apds/apcr 985 m/s 1.5 -> 173.72;
     canister 735 m/s 1.5 -> 96.726
47mm_m47_32: wp/fg 900 m/s 10 -> 94.268; cu 450 m/s  -> 23.567
47mm_m47_40: fg 946 m/s 10 -> 79.392; cu 450 m/s 0.226278 -> 17.965
50mm_kwk38: wp/fg 550 m/s 10 -> 114.11; hvap/apds/apcr 1050 m/s 1.5 -> 415.9;
     heat/heata/heatb/heatc/heat_shell 110 m/s 1.5 -> 4.5645
50mm_kwk39: wp/fg 550 m/s 10 -> 91.273; hvap/apds/apcr 1180 m/s 1.5 -> 420.13;
     heat/heata/heatb/heatc/heat_shell 110 m/s 1.5 -> 3.6509
50mm_pak38: wp/fg 550 m/s 10 -> 71.073; hvap/apds/apcr 1180 m/s 1.5 -> 327.15;
     heat/heata/heatb/heatc/heat_shell 110 m/s 1.5 -> 2.8429
50mm_pak38_elite: wp/fg 550 m/s 10 -> 64.304; hvap/apds/apcr 1180 m/s 1.5 -> 295.99;
     heat/heata/heatb/heatc/heat_shell 110 m/s 1.5 -> 2.5722
50mm_pak38_vet: wp/fg 550 m/s 10 -> 67.519; hvap/apds/apcr 1180 m/s 1.5 -> 310.79;
     heat/heata/heatb/heatc/heat_shell 110 m/s 1.5 -> 2.7008
57mm_m1: wp/fg/heat/heata/heatb/heatc/heat_shell 807 m/s 10/1.5 -> 72.571; hvap/apds/apcr 1220 m/s 1.5 -> 165.86
57mm_oqf: wp/fg/heat/heata/heatb/heatc/heat_shell 807 m/s 10/1.5 -> 107.86; hvap/apds/apcr 1220 m/s 1.5 -> 246.51
57mm_oqf_at: wp/fg/heat/heata/heatb/heatc/heat_shell 807 m/s 10/1.5 -> 72.571; hvap/apds/apcr 1220 m/s 1.5 -> 165.86
57mm_zis2: wp/fg/heat/heata/heatb/heatc/heat_shell 700 m/s 10/1.5 -> 47.522; hvap/apds/apcr 1270 m/s 1.5 -> 156.43
57mm_zis2_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 700 m/s 10/1.5 -> 47.522;
     hvap/apds/apcr 1270 m/s 1.5 -> 156.43
57mm_zis4: wp/fg/heat/heata/heatb/heatc/heat_shell 700 m/s 10/1.5 -> 47.522; hvap/apds/apcr 1270 m/s 1.5 -> 156.43
75mm_41m: hvap/apds/apcr 930 m/s 4 -> 102.47
75mm_43m: wp/fg 570 m/s 10 -> 32.385; hvap/apds/apcr 930 m/s 1.5 -> 86.211;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 20.185
75mm_43m_vet: wp/fg 570 m/s 1.5 -> 32.385; hvap/apds/apcr 930 m/s 1.5 -> 86.211;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 20.185
75mm_dt: apcbc/apcr 1030 m/s 2.53697 -> 75.814
75mm_dt_elite: apcbc/apcr 1030 m/s 2.53697 -> 75.814
75mm_kwk37: wp/fg 420 m/s 2.171745/5.429362 -> 23.179; heat/heata/heatb/heatc/heat_shell 450 m/s 4 -> 26.608
75mm_kwk37_2: wp/fg 420 m/s 2.171745/5.429362 -> 23.179; heat/heata/heatb/heatc/heat_shell 450 m/s 4 -> 26.608
75mm_kwk40: wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 919 m/s 1.5 -> 89.355;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_kwk40(l48): wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 930 m/s 1.5 -> 91.507;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_kwk40(l48)_vet: wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 930 m/s 1.5 -> 91.507;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_kwk40_vet: wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 919 m/s 1.5 -> 89.355;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_kwk42: wp/fg/heat/heata/heatb/heatc/heat_shell 700 m/s 10/1.5 -> 40.526; hvap/apds/apcr 1120 m/s 1.5 -> 103.75
75mm_kwk42_ace: wp/fg/heat/heata/heatb/heatc/heat_shell 700 m/s 10/1.5 -> 40.526;
     hvap/apds/apcr 1120 m/s 1.5 -> 103.75
75mm_kwk42_veteran: wp/fg/heat/heata/heatb/heatc/heat_shell 700 m/s 10/1.5 -> 40.526;
     hvap/apds/apcr 1120 m/s 1.5 -> 103.75
75mm_leig18: wp/fg 221 m/s 1.352936/3.38234 -> 11.208; heat/heata/heatb/heatc/heat_shell 304 m/s 4 -> 21.208
75mm_m1897a4: wp/fg/heat/heata/heatb/heatc/heat_shell 463 m/s 10/1.5 -> 14.891
75mm_m2: heat/heata/heatb/heatc/heat_shell 304 m/s 4 -> 8.5652
75mm_m2a: heat/heata/heatb/heatc/heat_shell 304 m/s 4 -> 8.5652
75mm_m3: wp/fg/heat/heata/heatb/heatc/heat_shell 463 m/s 10/1.5 -> 14.891
75mm_m75_34: ap 700 m/s 1.887635 -> 34.037
75mm_mk5: wp/fg 463 m/s 10 -> 14.891
75mm_pak39: wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 930 m/s 1.5 -> 91.507;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_pak39_vet: wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 930 m/s 1.5 -> 91.507;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_pak40: wp/fg 570 m/s 10 -> 34.473; hvap/apds/apcr 990 m/s 1.5 -> 103.99;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.486
75mm_pak40_vet: wp/fg 570 m/s 10 -> 34.473; hvap/apds/apcr 990 m/s 1.5 -> 103.99;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.486
75mm_stuk37: wp/fg 420 m/s 2.171745/5.429362 -> 23.179; heat/heata/heatb/heatc/heat_shell 450 m/s 4 -> 26.608
75mm_stuk40: wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 930 m/s 1.5 -> 91.507;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_stuk40_ace: wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 930 m/s 1.5 -> 91.507;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_stuk40_l43: wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 919 m/s 1.5 -> 89.355;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_stuk40_vet: wp/fg 570 m/s 10 -> 34.375; hvap/apds/apcr 930 m/s 1.5 -> 91.507;
     heat/heata/heatb/heatc/heat_shell 450 m/s 1.5 -> 21.425
75mm_stuk42: wp/fg/heat/heata/heatb/heatc/heat_shell 700 m/s 10/1.5 -> 40.526; hvap/apds/apcr 1120 m/s 1.5 -> 103.75
75mm_stuk42_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 700 m/s 10/1.5 -> 40.526;
     hvap/apds/apcr 1120 m/s 1.5 -> 103.75
76mm_f32: hvap/apds/apcr 950 m/s 1.5 -> 62.691; heat/heata/heatb/heatc/heat_shell 355 m/s 1.5 -> 8.7541
76mm_f34: hvap/apds/apcr 950 m/s 1.5 -> 62.691; heat/heata/heatb/heatc/heat_shell 355 m/s 1.5 -> 8.7541
76mm_f34_vet: hvap/apds/apcr 950 m/s 1.5 -> 62.691; heat/heata/heatb/heatc/heat_shell 355 m/s 1.5 -> 8.7541
76mm_kt26: heat/heata/heatb/heatc/heat_shell 290 m/s 2.4573/4.4441 -> 7.9206; shrapnel 370 m/s 4 -> 12.893
76mm_l11: hvap/apds/apcr 950 m/s 1.5 -> 62.691; heat/heata/heatb/heatc/heat_shell 355 m/s 1.5 -> 8.7541
76mm_m1a2: wp/fg/heat/heata/heatb/heatc/heat_shell 800 m/s 10/1.5 -> 44.456; hvap/apds/apcr 1036 m/s 1.5 -> 74.555
76mm_m1a2_fury: wp/fg/heat/heata/heatb/heatc/heat_shell 800 m/s 10/1.5 -> 44.456;
     hvap/apds/apcr 1036 m/s 1.5 -> 74.555
76mm_m1a2_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 800 m/s 10/1.5 -> 44.456;
     hvap/apds/apcr 1036 m/s 1.5 -> 74.555
76mm_m43: heat/heata/heatb/heatc/heat_shell 311 m/s 4 -> 18.761
76mm_m5: wp/fg/heat/heata/heatb/heatc/heat_shell 800 m/s 10/1.5 -> 44.456; hvap/apds/apcr 1036 m/s 1.5 -> 74.555
76mm_m7: wp/fg/heat/heata/heatb/heatc/heat_shell 800 m/s 10/1.5 -> 44.456; hvap/apds/apcr 1036 m/s 1.5 -> 74.555
76mm_mk4: hvap/apds/apcr 1203 m/s 1.5 -> 112.28
76mm_mk4_2: hvap/apds/apcr 1203 m/s 1.5 -> 112.28
76mm_mk4_2elite: hvap/apds/apcr 1203 m/s 1.5 -> 112.28
76mm_mk4_elite: hvap/apds/apcr 1203 m/s 1.5 -> 112.28
76mm_mk4_vet: hvap/apds/apcr 1203 m/s 1.5 -> 112.28
76mm_zis3: hvap/apds/apcr 950 m/s 1.5 -> 62.691; heat/heata/heatb/heatc/heat_shell 355 m/s 1.5 -> 8.7541
76mm_zis3_vet: hvap/apds/apcr 950 m/s 1.5 -> 62.691; heat/heata/heatb/heatc/heat_shell 355 m/s 1.5 -> 8.7541
76mm_zis5_vet: hvap/apds/apcr 950 m/s 1.5 -> 62.691; heat/heata/heatb/heatc/heat_shell 355 m/s 1.5 -> 8.7541
77mm_hv: hvap/apds/apcr 1120 m/s 1.5 -> 119.48
77mm_hv_elite: hvap/apds/apcr 1120 m/s 1.5 -> 119.48
85mm_52k: wp/fg/heat/heata/heatb/heatc/heat_shell 780 m/s 10/1.5 -> 42.261; hvap/apds/apcr 1030 m/s 1.5 -> 73.693
85mm_52k_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 780 m/s 10/1.5 -> 42.261; hvap/apds/apcr 1030 m/s 1.5 -> 73.693
85mm_d5s_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 780 m/s 10/1.5 -> 42.261; hvap/apds/apcr 1030 m/s 1.5 -> 73.693
85mm_d5t_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 780 m/s 10/1.5 -> 42.261; hvap/apds/apcr 1030 m/s 1.5 -> 73.693
85mm_zis53: wp/fg/heat/heata/heatb/heatc/heat_shell 780 m/s 10/1.5 -> 42.261; hvap/apds/apcr 1030 m/s 1.5 -> 73.693
85mm_zis53_elite: wp/fg/heat/heata/heatb/heatc/heat_shell 780 m/s 10/1.5 -> 42.261;
     hvap/apds/apcr 1030 m/s 1.5 -> 73.693
85mm_zis53_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 780 m/s 10/1.5 -> 42.261;
     hvap/apds/apcr 1030 m/s 1.5 -> 73.693
88mm_flak18: wp/fg 820 m/s 10 -> 46.707; hvap/apds/apcr 1000 m/s 1.5 -> 69.463;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 25.007
88mm_flak36: wp/fg 820 m/s 10 -> 46.707; hvap/apds/apcr 1000 m/s 1.5 -> 69.463;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 25.007
88mm_flak36_vet: wp/fg 820 m/s 10 -> 46.707; hvap/apds/apcr 1000 m/s 1.5 -> 69.463;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 25.007
88mm_flak37: wp/fg 820 m/s 10 -> 46.707; hvap/apds/apcr 1000 m/s 1.5 -> 69.463;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 25.007
88mm_kwk36: wp/fg 820 m/s 10 -> 52.17; hvap/apds/apcr 1000 m/s 1.5 -> 77.587;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 27.931
88mm_kwk36_ace: wp/fg 820 m/s 10 -> 52.17; hvap/apds/apcr 1000 m/s 1.5 -> 77.587;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 27.931
88mm_kwk36_veteran: wp/fg 820 m/s 10 -> 52.17; hvap/apds/apcr 1000 m/s 1.5 -> 77.587;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 27.931
88mm_kwk43: wp/fg 820 m/s 10/5 -> 58.586; hvap/apds/apcr 1200 m/s 1.5 -> 125.47;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 31.367
88mm_kwk43_ace: wp/fg 820 m/s 10/5 -> 58.586; hvap/apds/apcr 1200 m/s 1.5 -> 125.47;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 31.367
88mm_kwk43_vet: wp/fg 820 m/s 10/5 -> 58.586; hvap/apds/apcr 1200 m/s 1.5 -> 125.47;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 31.367
88mm_pak43: wp/fg 820 m/s 10/5 -> 46.707; hvap/apds/apcr 1200 m/s 1.5 -> 100.03;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 25.007
88mm_pak43_vet: wp/fg 820 m/s 10/5 -> 46.707; hvap/apds/apcr 1200 m/s 1.5 -> 100.03;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 25.007
88mm_pak43_vet_at: wp/fg 820 m/s 10/5 -> 46.707; hvap/apds/apcr 1200 m/s 1.5 -> 100.03;
     heat/heata/heatb/heatc/heat_shell 600 m/s 1.5 -> 25.007
90mm_m15: hvap/apds/apcr 1143 m/s 1.5 -> 90.75
90mm_m15_ace: hvap/apds/apcr 1143 m/s 1.5 -> 90.75
90mm_m3: wp/fg/heat/heata/heatb/heatc/heat_shell 823 m/s 10/1.5 -> 47.049; hvap/apds/apcr 1021 m/s 1.5 -> 72.411
90mm_m3_m36: wp/fg/heat/heata/heatb/heatc/heat_shell 823 m/s 10/1.5 -> 47.049; hvap/apds/apcr 1021 m/s 1.5 -> 72.411
90mm_m3_m36_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 823 m/s 10/1.5 -> 47.049;
     hvap/apds/apcr 1021 m/s 1.5 -> 72.411
90mm_m3_vet: wp/fg/heat/heata/heatb/heatc/heat_shell 823 m/s 10/1.5 -> 47.049; hvap/apds/apcr 1021 m/s 1.5 -> 72.411
95mm_oqf: heat/heata/heatb/heatc/heat_shell 503 m/s 8 -> 28.177
qf45: fg 308 m/s 6.929437 -> 12.429
skoda_75mm_gebirgskanone: wp/fg 349 m/s 3.373988/8.434972 -> 12.028;
     heat/heata/heatb/heatc/heat_shell 304 m/s 4 -> 9.1258

## 6. Real ranges that are not from the sourced tables

Estimate method [E]: the nearest gun of the same calibre or role with a sourced range, scaled by (speed / its
speed)^1.5. Estimates above 11.7 km do not matter (capped).

- 105mm_k18: 25278 m [E], ballistic estimate: 10.5 cm leFH 18 10675 m at 470 m/s x (835 / 470)^1.5
- 105mm_type6: 33130 m [E], ballistic estimate: 10.5 cm leFH 18 10675 m at 470 m/s x (1000 / 470)^1.5
- 128mm_l61: 21762 m [E], ballistic estimate: 12.8 cm PaK 44 24410 m at 950 m/s x (880 / 950)^1.5
- 152mm_m10t: 12541 m [E], ballistic estimate: 152 mm ML-20 17230 m at 655 m/s x (530 / 655)^1.5
- 28mm_spzb41: 3390 m [E], ballistic estimate: 25 mm Hotchkiss SA 34 1800 m at 918 m/s x (1400 / 918)^1.5 (nearest
  calibre with a published maximum)
- 37mm_hori: 5679 m [E], ballistic estimate: 3.7 cm PaK 36 5484 m at 762 m/s x (780 / 762)^1.5
- 37mm_l40: 5811 m [E], ballistic estimate: 3.7 cm PaK 36 5484 m at 762 m/s x (792 / 762)^1.5
- 37mm_type38: 3595 m [E], ballistic estimate: 3.7 cm PaK 36 5484 m at 762 m/s x (575 / 762)^1.5
- 40mm_41m: 1661 m [E], ballistic estimate: QF 2-pounder 1600 m at 792 m/s x (812 / 792)^1.5 (same calibre)
- 40mm_42m: 1624 m [E], ballistic estimate: QF 2-pounder 1600 m at 792 m/s x (800 / 792)^1.5 (same calibre)
- 45mm_20k: 3715 m [E], ballistic estimate: 45 mm M-42 4550 m at 870 m/s x (760 / 870)^1.5
- 45mm_20k_at: 3715 m [E], ballistic estimate: 45 mm M-42 4550 m at 870 m/s x (760 / 870)^1.5
- 45mm_20k_vet: 3715 m [E], ballistic estimate: 45 mm M-42 4550 m at 870 m/s x (760 / 870)^1.5
- 47mm_m47_40: 9183 m [E], ballistic estimate: 47/32 7000 m at 630 m/s x (755 / 630)^1.5
- 50mm_kwk38: 2050 m [E], ballistic estimate: 5 cm PaK 38 2700 m at 823 m/s x (685 / 823)^1.5
- 57mm_type2: 4985 m [E], ballistic estimate: QF 6-pounder 4600 m at 853 m/s x (900 / 853)^1.5
- 57mm_type97: 4818 m [E], ballistic estimate: 7.5 cm KwK 37 L/24 6200 m at 420 m/s x (355 / 420)^1.5 (short
  low-velocity tank gun)
- 75mm_41m: 6876 m [E], ballistic estimate: 7.5 cm KwK 37 L/24 6200 m at 420 m/s x (450 / 420)^1.5 (short low-velocity
  tank gun)
- 75mm_41m_vet: 6876 m [E], ballistic estimate: 7.5 cm KwK 37 L/24 6200 m at 420 m/s x (450 / 420)^1.5 (short
  low-velocity tank gun)
- 75mm_43m: 8173 m [E], ballistic estimate: 7.5 cm KwK 40 L/43 7700 m at 740 m/s x (770 / 740)^1.5
- 75mm_43m_vet: 8173 m [E], ballistic estimate: 7.5 cm KwK 40 L/43 7700 m at 740 m/s x (770 / 740)^1.5
- 75mm_m75_18: 11283 m [E], ballistic estimate: 75 mm pack howitzer M1 8790 m at 381 m/s x (450 / 381)^1.5 (short
  howitzer)
- 75mm_m75_27: 9657 m [E], ballistic estimate: 75 mm M1897A4 12430 m at 594 m/s x (502 / 594)^1.5
- 75mm_m75_32: 13383 m [E], ballistic estimate: 75 mm M1897A4 12430 m at 594 m/s x (624 / 594)^1.5
- 75mm_type3: 14960 m [I], Type 90 75 mm field gun (the Type 3 tank gun is its derivative),
  robz-weapon-scales-real.tsv
- 75mm_type5: 21322 m [E], ballistic estimate: Type 90 75 mm 14960 m at 683 m/s x (865 / 683)^1.5
- 75mm_type5_elite: 21322 m [E], ballistic estimate: Type 90 75 mm 14960 m at 683 m/s x (865 / 683)^1.5
- 75mm_type5a: 21322 m [E], ballistic estimate: Type 90 75 mm 14960 m at 683 m/s x (865 / 683)^1.5
- 75mm_type99: 6876 m [E], ballistic estimate: 7.5 cm KwK 37 L/24 6200 m at 420 m/s x (450 / 420)^1.5 (short
  low-velocity tank gun)
- 76mm_f32: 14058 m [E], ballistic estimate: 76 mm F-34 13290 m at 655 m/s x (680 / 655)^1.5
- 76mm_kt26: 8650 m [E], ballistic estimate: 76 mm mountain gun M1909 8550 m at 387 m/s x (390 / 387)^1.5
- 76mm_l11: 12091 m [E], ballistic estimate: 76 mm F-34 13290 m at 655 m/s x (615 / 655)^1.5
- 76mm_qf13: 2305 m [E], ballistic estimate: QF 3-inch howitzer 1829 m at 180 m/s x (210 / 180)^1.5
- 77mm_hv: 8553 m [E], ballistic estimate: QF 17-pounder 10500 m at 900 m/s x (785 / 900)^1.5
- 77mm_hv_elite: 8553 m [E], ballistic estimate: QF 17-pounder 10500 m at 900 m/s x (785 / 900)^1.5
- 85mm_d5s_vet: 15650 m [I], 85 mm 52-K (the D-5 has its ballistics), robz-weapon-scales-real.tsv
- 85mm_d5t_vet: 15650 m [I], 85 mm 52-K (the D-5 has its ballistics), robz-weapon-scales-real.tsv
- 85mm_zis53: 15650 m [I], 85 mm 52-K (the ZiS-S-53 has its ballistics), robz-weapon-scales-real.tsv
- 85mm_zis53_elite: 15650 m [I], 85 mm 52-K (the ZiS-S-53 has its ballistics), robz-weapon-scales-real.tsv
- 85mm_zis53_vet: 15650 m [I], 85 mm 52-K (the ZiS-S-53 has its ballistics), robz-weapon-scales-real.tsv
- 88mm_type99: 14320 m [E], ballistic estimate: 8.8 cm Flak 18/36/37 14860 m at 820 m/s x (800 / 820)^1.5
- 90mm_m15: 23068 m [E], ballistic estimate: 90 mm M3 17890 m at 823 m/s x (975 / 823)^1.5
- 90mm_m15_ace: 23068 m [E], ballistic estimate: 90 mm M3 17890 m at 823 m/s x (975 / 823)^1.5
- 93mm_vickers: 14132 m [E], ballistic estimate: 8.8 cm Flak 18/36/37 14860 m at 820 m/s x (793 / 820)^1.5
- np_76mm_f22: 16237 m [E], ballistic estimate: 76 mm ZiS-3 13290 m at 700 m/s x (800 / 700)^1.5

## 7. Game checks (all [T])

- Shot drop at the aimed range: 75mm_pak40 (high velocity) and 150mm_stuh43 (low velocity) hit a tank at their
  aimed range; the arc is visible (top about 5 m and 8 m).
- Reach from a hill: a Pak 40 on a 20 m hill aimed at 200 m lands its shell about 320 m out (was about 1400 m).
- Elevation floor guns (2-pdr, PaK 38, 6-pdr, 45 mm, 40 mm 41.M / 42.M) still fire at their aimed range.
- AI fires at its usual ranges; shells do not hit the near cover more often than before (watch tank duels).
- game.log clean after loading a match with the changed guns.

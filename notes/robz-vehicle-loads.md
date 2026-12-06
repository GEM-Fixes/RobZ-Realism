# RobZ vehicle loads: historical on-board rounds (job vehloads, 2026-12-05)

Owner 2026-12-05: "Use historical loads for the vehicles."
Script: build/vehloads/vehloads.js (read only by default, --apply writes, rerun safe, --state u1,u2 prints loads).
Axis minor part: notes/robz-axis-minor-ammo.md (section "Follow-up: job vehloads"). BALANCE 0zzzzzzz5.
Nothing here has run in the game [T].

## Scope

- Every self-propelled vehicle of the ger, ger2, ger_ss and axis_minor lists: main-gun total, split by type,
  and the machine-gun total for the Axis minor units.
- Towed guns keep the German class loads and are not touched. Test range mod and canister sub-mod untouched.
- Year availability of the cards is not changed by this job.

## Counting rule (read from the mod)

    on board = rounds in the inventory box + rounds loaded in the weapons at spawn

- {weapon "x" filling "tags" N} loads N; {weapon "x" filled} loads the magazine of x ({filling "tags" N} in its
  stuff file, following {from}). Spare machine guns in the box ({item "mg42" filled}) are not counted.
- German defs already follow it: Tiger E box 91 + 1 = 92, Pz IV F-J 86 + 1 = 87, StuG III G 53 + 1 = 54,
  Jagdtiger 39 + 1 = 40, Tiger II 85 + 1 = 86, Sturmtiger 13 + 1 = 14, Hummel 15 + 3 = 18.
- So pz6e was 92 already (the "91" seen before was the box only) and pz6e_ace too: no change.
- Special rounds (APCR, HVAP, HEAT, incendiary, WP) keep their counts; none added; AP and HE (and smoke where
  carried) take the difference, in the present proportions when the source gives only a total.

## German changes (on board, was -> now)

| unit                          | was  | now  | source                                                          | tag |
|-------------------------------|------|------|-----------------------------------------------------------------|-----|
| pz2f                          | 390  | 180  | Pz II with 2 cm KwK 30: 180 (en.wikipedia, militaryfactory)     | H   |
| pz2l (Luchs)                  | 390  | 330  | 330 x 20 mm, 2250 x 7.92 mm (en.wikipedia, militaryfactory)     | H   |
| sdkfz222                      | 210  | 180  | 18 magazines of 10 (historyofwar.org; War Thunder 180)          | H   |
| np_sdkfz231 (6-Rad)           | 500  | 200  | 200 x 20 mm, 1500 x 7.92 mm (Quartermaster Section)             | H   |
| np_sdkfz250_9                 | 490  | 230  | report Jan 1943 (Panzer Tracts 15-1, second hand); 1944 sheet 100| H I |
| pz3, pz3_ger2, pz3_l, pz3_m,  | 92   | 84   | 5 cm KwK 39 L/60: 84 (de.wikipedia; panzerworld 85)             | H   |
| pz3_m_ss                      |      |      |                                                                 |     |
| pz3f, pz3j                    | 100  | 99   | 5 cm KwK 38 L/42: 99 (de.wikipedia; panzerworld)                | H   |
| pz3e                          | 132  | 125  | 3.7 cm: 125 (de.wikipedia; panzerworld)                         | H   |
| pzkpfw38t_b                   | 101  | 90   | 90 (en and de.wikipedia; 72 once a loader rode, N-352)          | H   |
| pz5a, pz5d                    | 80   | 79   | 36 + 36 + 4 + 3 (en.wikipedia)                                  | H   |
| pz5g, pz5g_ger2               | 83   | 82   | 48 + 27 + 4 + 3 (en.wikipedia)                                  | H   |
| sdkfz182b (Porsche turret)    | 78   | 80   | Jentz and Doyle 1993 via en.wikipedia                           | H   |
| pz6bh_ace, pz6bh_vet          | 90/88| 86   | production turret 86 (Jentz and Doyle 1993)                     | H   |
| veteran_tiger                 | 98   | 92   | Tiger E 92                                                      | H   |
| hetzer, hetzer_ss, hetzer_ger2| 59   | 41   | 41, MG 1200 (en.wikipedia)                                      | H   |
| jagdpanther, _ss, _vet        | 66/67| 57   | 57, MG 600 (en.wikipedia)                                       | H   |
| nashorn, _ss, _ger2           | 66   | 40   | 8 + 8 by the gun, 24 under the floor (tankhistoria; panzerworld)| H   |
| brummbar, brummbar_early      | 34   | 38   | 38 (en.wikipedia Sturmpanzer)                                   | H   |
| kblitz                        | 1150 | 1200 | 1200 x 30 mm (valka.cz; War Thunder 1200)                       | H W |
| stug3e                        | 45   | 50   | Ausf. E six more than A-D: 50 (Jentz and Doyle via en.wikipedia)| H   |
| stug4g                        | 64   | 63   | 63, MG 600 (en.wikipedia)                                       | H   |
| marder_3h                     | 39   | 38   | 38 (Jentz and Doyle 2005 via en.wikipedia)                      | H   |
| sdkfz234, sdkfz234_ger2 (Puma)| 60   | 55   | 55 (de.wikipedia Sd.Kfz. 234)                                   | H   |
| np_sdkfz234_3, sdkfz234_3     | 60/61| 50   | 50 (de.wikipedia Sd.Kfz. 234)                                   | H   |
| np_sdkfz234_4, sdkfz234_4     | 49   | 36   | 36 (Jentz and Doyle; de.wikipedia also 30 = 12 + 18 bins)       | H   |
| wespe, wespe_ger2             | 44   | 40   | 40 (en.wikipedia)                                               | H   |

- Kept special counts that are now a large share: pz2f 60 APCR of 180, np_sdkfz231 80 of 200, np_sdkfz250_9
  80 of 230, sdkfz222 40 of 180, pz2l 60 of 330 (owner question N-353).
- At the source already: pz6e, pz6e_ace, pz6e_ger2, pz6h 92; Pz IV D/E 80, F-J 87; StuG III G 54; JPz IV L/48 79,
  L/70 55; Jagdtiger 40; Tiger II 86; Pz III N 64; Sturmtiger 14; Elefant 55; Hummel 18; marder_3m 28 (27 [H]
  Chamberlain and Doyle, one off, left); Ostwind and Wirbelwind within 3 %.

## Not changed, no clear source (N-351)

- grille, sdkfz138_1: 19 (box 15 + 3 + 1 in two gun objects); Ausf. M 15 [H] but the variant is unclear.
- stug3f, stug3f_8 54; stuh42 37; np_sdkfz234_1 490 (de.wikipedia 250, en.wikipedia 480: conflict).
- np_sdkfz250_10 101 (216 in one source); np_sdkfz251_10 161 (168 [W] only); np_sdkfz250_7 62 + loaded.
- np_sdkfz251_17, np_sdkfz8_flak / sdkfz8, sdkfz7_2, sdkfz250_11, pz1, pz1_ger2, pzkpfw756, pzkpfw38t_aufk.

## Machine guns (German, listed only, N-354)

No common factor in the mod: on board (box + loaded) against the source.

| unit         | mod  | source        |
|--------------|------|---------------|
| pz6e Tiger E | 3250 | 4800          |
| pz4h         | 1850 | 3150          |
| pz5g Panther | 1650 | 4800 to 5100  |
| pz3j         | 2550 | 3750          |
| pz6bh        | 6150 | 5850          |
| hetzer       | 1200 | 1200          |

## Defects met (not changed)

- brummbar and brummbar_early load "ammo bullet150 ger fg" in the gun while the box holds the gers rounds.
- np_sdkfz234_3 has no main-gun weapon line in its def, so no gun of it loads its 75 mm rounds.

## Game checks [T]

- Spawn the changed units, open the inventory: counts as the table, every stack fits the box.
- Hetzer, Jagdpanther, Nashorn, Pz III M: the shared body include changed the base and SS units together.
- Resupply fills to the new loads; loadgate tags regenerated (build/loadgate/loadgate_gen.js --check ok).

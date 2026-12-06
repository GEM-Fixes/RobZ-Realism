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

## Job vehloads2 (2026-12-05): loads with no source before (closes N-351)

Owner 2026-12-05: "For weapon loads adjust german mg ammo, fix the defects. Look at GoH and mace for the other
ammo loads you did not find a source on. Otherwise make an educated guess."
Same script (rows with own: 2), BALANCE 0zzzzzzz8. Reference tags:

- [H] history (book or article, second hand via Wikipedia, Quartermaster Section, valka.cz and the like)
- [G] base Gates of Hell def; [M] MACE GoH mod (workshop 2905667604); both read only, figures only, no file copied
- [E] educated guess from the nearest relative; [W] War Thunder wiki, last resort
- GoH loads are real figures, not balance figures: of 14 German main-gun loads checked 12 match the history
  exactly (Tiger E 92, Tiger II 86 / 80, Pz IV H 87, Panther A 79 / G 82, Pz III J 84 / E 125, Nashorn 40,
  Hetzer 41, Hummel 18, Sturmtiger 14, Puma 55, 234/3 50, 234/4 36); off: Panther D 82 (79), Sturmpanzer 32 (38),
  Jagdpanther 60 (57), Marder III M 38 (27). MG: Tiger 4800, Panther A 5100, G 4800, Pz IV H 3150, Pz III 3750,
  Jagdtiger 3300 all match; Tiger II 4800 (5850) and Puma 3000 (1050) do not. No scaling to undo.
- Shell types kept as they were (GoH year split not changed by this job); no special round added.

| unit                        | was  | now  | source                                                          | tag  |
|-----------------------------|------|------|-----------------------------------------------------------------|------|
| stug3f, stug3f_8            | 54   | 44   | ww2db 44; GoH stug3f 44 (QMS 54 disagrees)                      | H G  |
| stuh42, stuh42_vet          | 37   | 36   | en.wikipedia 36; GoH 36                                         | H G  |
| np_sdkfz234_1, sdkfz234_1   | 490  | 250  | de.wikipedia 250; GoH 250 (en.wikipedia, QMS 480)               | H G  |
| np_sdkfz250_7               | 63   | 42   | 42 mortar bombs (en.wikipedia Sd.Kfz. 250)                      | H    |
| np_sdkfz250_10              | 101  | 216  | Gander, second hand (tank-afv, Battlefront)                     | H    |
| np_sdkfz251_10              | 161  | 168  | War Thunder and forum only, weak                                | W    |
| np_sdkfz251_17              | 510  | 600  | Panzer Tracts 15-3 via valka.cz 600; GoH 610                    | H G  |
| np_sdkfz8_flak, sdkfz8      | 41   | 40   | GoH 40, no history found                                        | G    |
| sdkfz7_2                    | 1008 | 300  | GoH 300; one fan page 120 + 432 in the trailer                  | G    |
| sdkfz250_11                 | 168  | 168  | GoH 168, kept                                                   | G    |
| pz1, pz1_ger2 (Flakpz. I)   | 350/410 | 320 | MACE flakpanzer1a 300 + 20                                    | M    |
| pzkpfw756 (KV-1 7.5 cm)     | 93   | 80   | GoH pz756r 80                                                   | G    |
| pzkpfw38t_aufk              | 485  | 330  | as the Luchs (same 2 cm KwK 38 recce tank)                      | E    |
| grille, sdkfz138_1          | 19   | 15   | en.wikipedia, Tank Encyclopedia H and M 15 (QMS K 18)           | H    |
| as423 (AS42 47/32)          | 41   | 70   | as Semovente L40 da 47/32, 70 (no GoH or MACE Italian units)    | E    |
| m15_contraereo              | 1720 | 640  | War Thunder 640, nothing else found                             | W    |
| fiataa35                    | 492  | 492  | kept: within 8 % of AB 41 456 [H], a truck carries more         | E    |
| 3ro (90/53 truck)           | 31   | 31   | kept: no figure; above the 8 of the Semovente 90/53             | E    |

- Kept special counts that are now a large share: np_sdkfz234_1 80 APCR of 250, pzkpfw38t_aufk 80 of 330
  (N-353). grille: the two gun objects load 3 + 1, so the box holds 11.

## Machine guns (German, job vehloads2, closes N-354)

- One belt item pair for every MG (hull, coax, AA): ammo mg_mauser belt and belt ap; no separate types in the mod.
- On board = box + rounds loaded in the MGs. AP belt = 40 % of the on-board total (owner rule 2026-12-04, [H2]
  D5 9. Pz.Div. 1941-42), rounded to 50. Halftracks carry drums (no AP item).
- Box fit: a belt item weighs 1, so a stack of 10000 / 15000 rounds takes one cell group; no box was enlarged.

| unit(s)                                  | was  | now  | source                                     | tag |
|------------------------------------------|------|------|--------------------------------------------|-----|
| pz6e, _ace, _ger2, pz6h, veteran_tiger   | 3250 | 4800 | Jentz and Doyle 2000 via en.wikipedia; QMS | H G |
| pz6bh, _ss, _ger2, _ace, _vet, sdkfz182b | 6150 | 5850 | Jentz and Doyle 1997 via en.wikipedia; QMS | H   |
| pz5a, pz5d                               | 1650 | 5100 | panther1944.de, QMS                        | H G |
| pz5g, _ger2, _ace, _veteran              | 1650 | 4800 | panther1944.de (QMS 6900 counts the AA MG) | H G |
| pz4d, pz4e                               | 1550 | 2700 | QMS, historyofwar.org                      | H   |
| pz4f, pz4g, pz4g_42                      | 1550 | 3000 | QMS F2 (a US report on a G: 2250)          | H   |
| pz4h, pz4h_vet, pz4j, pz4j_vet           | 1850 | 3150 | de.wikipedia, QMS                          | H G |
| pz3e                                     | 4400 | 4500 | de.wikipedia, QMS                          | H   |
| pz3, pz3f, pz3j, pz3_ger2, pz3_l, pz3_m* | 2550 | 3750 | de.wikipedia table (QMS L 4950, J 2700)    | H G |
| pz3n, pz3n_ss, pz3n_42                   | 2550 | 3450 | de.wikipedia, QMS                          | H   |
| pz2f                                     | 2430 | 2550 | de.wikipedia (QMS 2700)                    | H   |
| pz2l                                     | 2430 | 2250 | QMS, en.wikipedia                          | H   |
| pz1b, pz1b_ger2                          | 2500 | 1525 | de.wiki 61 x 25; ger2 was 2150             | H   |
| pzkpfw38t_b                              | 2600 | 2700 | de.wikipedia (QMS 2400)                    | H   |
| stug3g, stug3g_vet, stug3g_ace           | 1350 | 600  | QMS, en.wikipedia                          | H   |
| stug4g                                   | 1250 | 600  | en.wikipedia                               | H   |
| jagdpanzer_iv, _ss, _vet                 | 950  | 1200 | QMS, en.wikipedia                          | H   |
| jagdpanzer_iv_l48, _l48_ss               | 900  | 1200 | QMS, en.wikipedia                          | H   |
| jagdpanther, _ss, _vet                   | 750  | 600  | en.wikipedia                               | H   |
| elefant, elefant_ger2                    | 2650 | 1200 | QMS (hull MG of the Elefant)               | H   |
| jagdtiger, jagdtiger_ger2                | 3450 | 3300 | QMS; GoH 3300                              | H G |
| marder_3h                                | 700  | 600  | en.wikipedia                               | H   |
| brummbar                                 | 1050 | 1200 | QMS                                        | H   |
| sturmtiger                               | 750  | 600  | QMS                                        | H   |
| sig33b                                   | 750  | 600  | as the StuG III                            | E   |
| ostwind, _ger2, welberwind               | 1500 | 1350 | QMS                                        | H   |
| kblitz                                   | 1500 | 1350 | as the Ostwind, same Pz IV hull MG         | E   |
| sdkfz222                                 | 850  | 1050 | QMS                                        | H   |
| sdkfz223                                 | 1350 | 1050 | QMS                                        | H   |
| np_sdkfz231                              | 850  | 1500 | QMS                                        | H   |
| np_sdkfz234_1, sdkfz234_1                | 850  | 2400 | QMS                                        | H   |
| sdkfz234, sdkfz234_ger2 (Puma)           | 1350 | 1050 | QMS (GoH 3000)                             | H   |
| np_sdkfz234_3                            | 2500 | 1950 | QMS                                        | H   |
| sdkfz234_4                               | 1200 | 1950 | QMS                                        | H   |
| np_sdkfz250_1 (drums, 50 in MG)          | 2350 | 2100 | QMS                                        | H   |
| sdkfz251_1, _late, _late_ss              | 2500 | 2010 | QMS Ausf. D                                | H   |

- pz3_m* = pz3_m, pz3_m_ss, pz3_m_flamer.
- At the source already, not changed: hetzer, hetzer_ss, hetzer_ger2, flammpz38 1200; marder_3m 600; stuh42 600.
- Not changed, no source or odd line: other halftrack variants (250/10, 251/10, 251/9, 251/1w, 251_1_stuka,
  np_sdkfz251_1 and _late with the line {item "mg_mauser" "drum" "ammo" 2500}), soft vehicles, MG tripods,
  captured T-34s, pz1_ger2 (MG 2280 on a Flakpanzer I that had no MG: N-382), pzkpfw756, pzkpfw38t_aufk.
  No MG item added where a def has none (nashorn, wespe, hummel, grille, stug3e/f/f8, sdkfz234_3, np_sdkfz234_4).

## Defects (fixed in job vehloads2, closes N-355)

- brummbar, brummbar_early: the gun loaded "ammo bullet150 ger fg" (the sFH 18 round) while the box holds the
  StuH 43 gers rounds; the gun now loads "ammo bullet150 gers fg". On board stays 38 (box fg 27 + 1).
- np_sdkfz234_3: the gun line is there, written {Weapon "75mm_k51(l24)" ...} with a capital W. Keys are read
  case blind by the game (modweb engine/extenders [V]), so the gun loads; only the script regex missed it.
  The script now reads weapon keys case blind; the box fg went 40 -> 39 so on board is 50, not 51.
  The unit is live (ger and ger_ss vehicles_44 / 45 cards) and not a duplicate. Same capital W in np_sdkfz251_9.

## Game checks [T]

- Spawn the changed units, open the inventory: counts as the table, every stack fits the box.
- Hetzer, Jagdpanther, Nashorn, Pz III M: the shared body include changed the base and SS units together.
- Resupply fills to the new loads; loadgate tags regenerated (build/loadgate/loadgate_gen.js --check ok).
- vehloads2: Brummbaer fires its first round and resupplies the gers fg round; np_sdkfz234_3 shows 50 rounds;
  Tiger E holds 4800 MG rounds (2900 + 1900 AP, 300 in the guns) and every MG stack fits; halftrack drums refill.

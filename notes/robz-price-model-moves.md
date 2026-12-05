# RobZ Realism: card price moves of 2026-12-05 (jobs pricemodel and noanchor)

Owner, 2026-12-05: "Do the price model changes." Owner answer on out-of-date prices: "yes adjust to the calculator
if not specialists". Then: "No drop the an hors. It all comes from the formula and a few set specialist price".
So every calculator priced buy card now has the plain formula price of robz-price-model-current.md, with no army
or year anchor. The 153 hand priced specialist cards were not touched by either job.

Moves are measured against the HAND PRICE BEFORE 2026-12-04 (before job priceimpl): the "2026-12-04 was cost(N)"
on the card line, else the "2026-12-05 was cost(N)" of job pricemodel, else the live price (no job moved it).
"anchored" = the price job pricemodel set (with the anchor factor); "now" = the live price after job noanchor.
"review" = more than 15 % from the hand price (the 15 % step cap [E] of plan step 2): for the owner to look at,
not blocked. Each card job noanchor moved ends "; 2026-12-05 was cost(N) (noanchor, owner: ...)".
Nothing run in game [T]. Files are under resource/set/multiplayer/units/.

## Summary

| figure                                             |          value |
|----------------------------------------------------|---------------:|
| calculator priced cards                            |            532 |
| moved by job noanchor (anchored -> now)            |            451 |
| new cards (Japan 1942-43 sequences, no hand price) |              8 |
| cards with a hand price above 0 (compared)         |            494 |
| more than 15 % from the hand price                 |            221 |
|   of them up                                       |             63 |
|   of them down                                     |            158 |
| hand total of the compared cards                   |          64391 |
| now total of the compared cards                    | 60989 (-5.3 %) |

## By army and year

"anchor shift" = now total / anchored total (the effect of dropping the anchor alone); "vs hand" = now total / hand
total of the cards with a hand price above 0.

| army year       | cards | moved | anchored total | new total | anchor shift | vs hand | over 15 % |
|-----------------|------:|------:|---------------:|----------:|-------------:|--------:|----------:|
| axis_minor      |    28 |    22 |           2290 |      2331 |       +1.8 % |  -7.8 % |        14 |
| eng 40-41       |    19 |    18 |           2372 |      2505 |       +5.6 % |  -7.6 % |         8 |
| eng 42-45       |    26 |    24 |           3065 |      3568 |      +16.4 % |  -4.6 % |        11 |
| ger 40          |    15 |    14 |           2106 |      1752 |      -16.8 % |  -9.4 % |         9 |
| ger 41          |    17 |    16 |           2445 |      2033 |      -16.9 % |  -7.4 % |         9 |
| ger 42          |    24 |    22 |           3137 |      2916 |       -7.0 % |  +0.1 % |        10 |
| ger 43          |    28 |    26 |           3827 |      3559 |       -7.0 % |  -0.7 % |        13 |
| ger 44          |    38 |    35 |           4577 |      4903 |       +7.1 % |  -2.1 % |        12 |
| ger2            |    21 |    19 |           1970 |      2253 |      +14.4 % | -11.3 % |        10 |
| ger_ss 40       |     2 |     1 |            126 |       105 |      -16.7 % | +29.6 % |         1 |
| ger_ss 41       |    16 |    15 |           2035 |      1691 |      -16.9 % |  -7.3 % |         9 |
| ger_ss 42       |    20 |    19 |           2448 |      2209 |       -9.8 % |  -3.6 % |        11 |
| ger_ss 43       |    21 |    19 |           2482 |      2344 |       -5.6 % |  -5.3 % |         9 |
| ger_ss 44       |    33 |    29 |           4632 |      4784 |       +3.3 % |  +1.3 % |        10 |
| jap 42-43       |    34 |    29 |           3900 |      3978 |       +2.0 % |  -4.1 % |         9 |
| jap 44-45       |    40 |    34 |           4292 |      4429 |       +3.2 % |  +0.6 % |        14 |
| rus 41-42       |    21 |    20 |           1882 |      1382 |      -26.6 % | -21.4 % |        14 |
| rus 43-45       |    42 |    33 |           4329 |      4292 |       -0.9 % |  -6.9 % |        15 |
| rus_guard 43-45 |    23 |    17 |           2619 |      2671 |       +2.0 % |  -7.6 % |         6 |
| usa 42          |    27 |     6 |           2927 |      2921 |       -0.2 % | -10.7 % |        14 |
| usa 43-45       |    37 |    33 |           5250 |      5441 |       +3.6 % |  -7.6 % |        13 |
| all             |   532 |   451 |          62711 |     62067 |       -1.0 % |  -5.3 % |       221 |

### Biggest move up and down per army and year (hand price before 2026-12-04 -> now)

| army year       | biggest up                                      | biggest down                       |
|-----------------|-------------------------------------------------|------------------------------------|
| axis_minor      | suomi_m31 13 -> 23 (+76.9 %)                    | panzershreck 114 -> 54 (-52.6 %)   |
| eng 40-41       | smgs2_40 9 -> 13 (+44.4 %)                      | at_rifles 70 -> 32 (-54.3 %)       |
| eng 42-45       | paratroopers_drop 237 -> 315 (+32.9 %)          | bazookers 122 -> 61 (-50.0 %)      |
| ger 40          | snipers 81 -> 105 (+29.6 %)                     | flamers 75 -> 52 (-30.7 %)         |
| ger 41          | snipers 81 -> 105 (+29.6 %)                     | flamers 75 -> 52 (-30.7 %)         |
| ger 42          | grenadier_stg_42 16 -> 21 (+31.3 %)             | flamers 75 -> 52 (-30.7 %)         |
| ger 43          | grenadier_stg_43 16 -> 21 (+31.3 %)             | stormtrooper5 160 -> 72 (-55.0 %)  |
| ger 44          | pzgren_pios 223 -> 271 (+21.5 %)                | bazooker3 62 -> 28 (-54.8 %)       |
| ger2            | mgs2 69 -> 88 (+27.5 %)                         | bazookers 78 -> 28 (-64.1 %)       |
| ger_ss 40       | snipers 81 -> 105 (+29.6 %)                     | none down                          |
| ger_ss 41       | snipers 81 -> 105 (+29.6 %)                     | flamers 75 -> 52 (-30.7 %)         |
| ger_ss 42       | snipers 81 -> 105 (+29.6 %)                     | flamers 75 -> 52 (-30.7 %)         |
| ger_ss 43       | snipers 81 -> 105 (+29.6 %)                     | bazookers 160 -> 72 (-55.0 %)      |
| ger_ss 44       | tk_pzgrens_44 295 -> 365 (+23.7 %)              | bazooker3 69 -> 31 (-55.1 %)       |
| jap 42-43       | snipers2 40 -> 90 (+125.0 %)                    | at_rifles 100 -> 42 (-58.0 %)      |
| jap 44-45       | type89_section 100 -> 143 (+43.0 %)             | kamikaze 50 -> 12 (-76.0 %)        |
| rus 41-42       | rifle_sa 10 -> 15 (+50.0 %)                     | bazookers 100 -> 32 (-68.0 %)      |
| rus 43-45       | smgs2 12 -> 14 (+16.7 %)                        | bazookers 47 -> 29 (-38.3 %)       |
| rus_guard 43-45 | elite_guards_shock_assault 186 -> 231 (+24.2 %) | bazookers_piat 129 -> 65 (-49.6 %) |
| usa 42          | smgs2 10 -> 14 (+40.0 %)                        | bazookers 100 -> 33 (-67.0 %)      |
| usa 43-45       | riflemans_assault 176 -> 191 (+8.5 %)           | bazookers 66 -> 33 (-50.0 %)       |

## Top 10 each way (against the hand price before 2026-12-04)

Up:

| file                  | card           | hand | anchored | now |  vs hand |
|-----------------------|----------------|-----:|---------:|----:|---------:|
| jap/squads_42-43.set  | snipers2       |   40 |       88 |  90 | +125.0 % |
| axis_minor/squads.set | suomi_m31      |   13 |       23 |  23 |  +76.9 % |
| jap/squads_42-43.set  | snipers        |   60 |       88 |  90 |  +50.0 % |
| rus/squads_41-42.set  | rifle_sa       |   10 |       20 |  15 |  +50.0 % |
| eng/squads_40-41.set  | smgs2_40       |    9 |       12 |  13 |  +44.4 % |
| jap/squads_42-43.set  | smgs2          |    9 |       13 |  13 |  +44.4 % |
| jap/squads_44-45.set  | type89_section |  100 |      139 | 143 |  +43.0 % |
| usa/squads_42.set     | smgs2          |   10 |       14 |  14 |  +40.0 % |
| usa/squads_42.set     | snipers        |   60 |       83 |  83 |  +38.3 % |
| eng/squads_40-41.set  | riflemans2_40  |   11 |       14 |  15 |  +36.4 % |

Down:

| file                 | card          | hand | anchored | now | vs hand |
|----------------------|---------------|-----:|---------:|----:|--------:|
| jap/squads_44-45.set | kamikaze      |   50 |       12 |  12 | -76.0 % |
| rus/squads_41-42.set | bazookers     |  100 |       44 |  32 | -68.0 % |
| usa/squads_42.set    | bazookers     |  100 |       33 |  33 | -67.0 % |
| ger2/squads.set      | bazookers     |   78 |       24 |  28 | -64.1 % |
| usa/squads_42.set    | stormtrooper5 |  150 |       58 |  58 | -61.3 % |
| rus/squads_41-42.set | at_rifles     |  120 |       64 |  47 | -60.8 % |
| usa/squads_42.set    | shotguns      |   60 |       24 |  24 | -60.0 % |
| jap/squads_42-43.set | at_rifles     |  100 |       41 |  42 | -58.0 % |
| ger_ss/squads_44.set | bazooker3     |   69 |       30 |  31 | -55.1 % |
| ger/squads_43.set    | stormtrooper5 |  160 |       77 |  72 | -55.0 % |

## Card by card

### axis_minor (28 cards, 22 moved by noanchor, 14 over 15 % from hand)

| file       | card                       | rule     | hand | anchored | now | vs hand | review |
|------------|----------------------------|----------|-----:|---------:|----:|--------:|--------|
| squads.set | Bulgarian_Infantry         | squad    |   75 |       75 |  76 |  +1.3 % |        |
| squads.set | hungarian_smg_squad        | squad    |   84 |       91 |  92 |  +9.5 % |        |
| squads.set | romanian_rifle_squad       | squad    |  114 |      114 | 116 |  +1.8 % |        |
| squads.set | fin_pioneer                | squad    |  220 |      182 | 185 | -15.9 % | > 15 % |
| squads.set | fin_kaukopartio            | squad    |  148 |      173 | 176 | +18.9 % | > 15 % |
| squads.set | Bersaglieri                | squad    |  158 |      148 | 151 |  -4.4 % |        |
| squads.set | Sissi                      | squad    |  159 |      189 | 192 | +20.8 % | > 15 % |
| squads.set | Hungarian_Assualt_Infantry | squad    |  186 |      186 | 189 |  +1.6 % |        |
| squads.set | Alpini                     | squad    |  215 |      201 | 205 |  -4.7 % |        |
| squads.set | Paracadutisti              | squad    |  311 |      290 | 295 |  -5.1 % |        |
| squads.set | carcano                    | single   |   13 |       11 |  12 |  -7.7 % |        |
| squads.set | zb_24rifle                 | single   |   13 |       11 |  11 | -15.4 % | > 15 % |
| squads.set | orita                      | single   |   13 |       14 |  14 |  +7.7 % |        |
| squads.set | suomi_m31                  | single   |   13 |       23 |  23 | +76.9 % | > 15 % |
| squads.set | danuvia                    | single   |   13 |       15 |  15 | +15.4 % | > 15 % |
| squads.set | solothurn_31m              | squad    |   46 |       44 |  45 |  -2.2 % |        |
| squads.set | zb_vz26                    | squad    |   44 |       37 |  38 | -13.6 % |        |
| squads.set | breda30_alpini             | squad    |   55 |       43 |  44 | -20.0 % | > 15 % |
| squads.set | breda30_bers               | squad    |   61 |       48 |  49 | -19.7 % | > 15 % |
| squads.set | breda30_para               | squad    |   80 |       62 |  63 | -21.3 % | > 15 % |
| squads.set | Boys_AT_Rifle              | squad    |   66 |       34 |  35 | -47.0 % | > 15 % |
| squads.set | pzb_at_Rifle               | squad    |  101 |       66 |  68 | -32.7 % | > 15 % |
| squads.set | panzerfaust                | squad    |   52 |       35 |  36 | -30.8 % | > 15 % |
| squads.set | panzershreck               | squad    |  114 |       53 |  54 | -52.6 % | > 15 % |
| squads.set | flamers                    | squad    |   83 |       56 |  57 | -31.3 % | > 15 % |
| squads.set | finnish_sniper             | single   |   90 |       89 |  90 |   0.0 % |        |
| squads.set | officer                    | sequence |    0 |        0 |   0 |       - |        |
| squads.set | officers_40                | sequence |    0 |        0 |   0 |       - |        |

### eng 40-41 (19 cards, 18 moved by noanchor, 8 over 15 % from hand)

| file             | card               | rule   | hand | anchored | now | vs hand | review |
|------------------|--------------------|--------|-----:|---------:|----:|--------:|--------|
| squads_40-41.set | smgs_40            | squad  |  111 |      117 | 123 | +10.8 % |        |
| squads_40-41.set | riflemans_40       | squad  |  140 |      140 | 148 |  +5.7 % |        |
| squads_40-41.set | riflemans_can      | squad  |  147 |      140 | 148 |  +0.7 % |        |
| squads_40-41.set | riflemans_scot     | squad  |  188 |      167 | 177 |  -5.9 % |        |
| squads_40-41.set | elites_40          | squad  |  209 |      202 | 213 |  +1.9 % |        |
| squads_40-41.set | paratroopers       | squad  |  270 |      249 | 263 |  -2.6 % |        |
| squads_40-41.set | stormtroopers      | squad  |  297 |      260 | 275 |  -7.4 % |        |
| squads_40-41.set | paratroopers_drop  | squad  |  370 |      299 | 315 | -14.9 % |        |
| squads_40-41.set | stormtroopers_drop | squad  |  397 |      312 | 330 | -16.9 % | > 15 % |
| squads_40-41.set | riflemans2_40      | single |   11 |       14 |  15 | +36.4 % | > 15 % |
| squads_40-41.set | smgs2_40           | single |    9 |       12 |  13 | +44.4 % | > 15 % |
| squads_40-41.set | at_rifles          | squad  |   70 |       31 |  32 | -54.3 % | > 15 % |
| squads_40-41.set | mgs2_40            | single |   40 |       33 |  35 | -12.5 % |        |
| squads_40-41.set | elite3             | squad  |   91 |       71 |  75 | -17.6 % | > 15 % |
| squads_40-41.set | stormtrooper6      | squad  |  105 |       78 |  82 | -21.9 % | > 15 % |
| squads_40-41.set | flamers            | squad  |   75 |       49 |  51 | -32.0 % | > 15 % |
| squads_40-41.set | snipers            | single |   81 |       99 | 105 | +29.6 % | > 15 % |
| squads_40-41.set | officers           | single |    0 |        0 |   0 |       - |        |
| squads_40-41.set | snipers_d          | single |  100 |       99 | 105 |  +5.0 % |        |

### eng 42-45 (26 cards, 24 moved by noanchor, 11 over 15 % from hand)

| file             | card               | rule     | hand | anchored | now | vs hand | review |
|------------------|--------------------|----------|-----:|---------:|----:|--------:|--------|
| squads_42-45.set | smgs               | squad    |  147 |      126 | 146 |  -0.7 % |        |
| squads_42-45.set | pioneers           | squad    |  306 |      229 | 267 | -12.7 % |        |
| squads_42-45.set | riflemans_can      | squad    |  147 |      125 | 146 |  -0.7 % |        |
| squads_42-45.set | riflemans          | squad    |  163 |      163 | 190 | +16.6 % | > 15 % |
| squads_42-45.set | riflemans_at       | squad    |  184 |      163 | 190 |  +3.3 % |        |
| squads_42-45.set | riflemans_scot     | squad    |  175 |      150 | 175 |   0.0 % |        |
| squads_42-45.set | mech_rifles        | squad    |  208 |      213 | 248 | +19.2 % | > 15 % |
| squads_42-45.set | elites_40          | squad    |  215 |      183 | 213 |  -0.9 % |        |
| squads_42-45.set | elites             | squad    |  215 |      174 | 202 |  -6.0 % |        |
| squads_42-45.set | paratroopers       | squad    |  237 |      225 | 263 | +11.0 % |        |
| squads_42-45.set | stormtroopers      | squad    |  302 |      217 | 252 | -16.6 % | > 15 % |
| squads_42-45.set | paratroopers_drop  | squad    |  237 |      271 | 315 | +32.9 % | > 15 % |
| squads_42-45.set | stormtroopers_drop | squad    |  302 |      260 | 303 |  +0.3 % |        |
| squads_42-45.set | riflemans2         | single   |   17 |       13 |  15 | -11.8 % |        |
| squads_42-45.set | smgs2              | single   |   14 |       11 |  13 |  -7.1 % |        |
| squads_42-45.set | at_rifles          | squad    |   66 |       30 |  35 | -47.0 % | > 15 % |
| squads_42-45.set | bazookers          | squad    |  122 |       53 |  61 | -50.0 % | > 15 % |
| squads_42-45.set | stormtrooper5      | squad    |  143 |       62 |  72 | -49.7 % | > 15 % |
| squads_42-45.set | mgs2               | squad    |   62 |       41 |  48 | -22.6 % | > 15 % |
| squads_42-45.set | elite3             | squad    |   91 |       65 |  75 | -17.6 % | > 15 % |
| squads_42-45.set | stormtrooper6      | squad    |  105 |       67 |  78 | -25.7 % | > 15 % |
| squads_42-45.set | flamers            | squad    |   71 |       44 |  51 | -28.2 % | > 15 % |
| squads_42-45.set | snipers            | single   |  105 |       90 | 105 |   0.0 % |        |
| squads_42-45.set | officers           | sequence |    0 |        0 |   0 |       - |        |
| squads_42-45.set | officers_40        | sequence |    0 |        0 |   0 |       - |        |
| squads_42-45.set | snipers_d          | single   |  105 |       90 | 105 |   0.0 % |        |

### ger 40 (15 cards, 14 moved by noanchor, 9 over 15 % from hand)

| file          | card             | rule   | hand | anchored | now | vs hand | review |
|---------------|------------------|--------|-----:|---------:|----:|--------:|--------|
| squads_40.set | grenadiers_40    | squad  |  161 |      161 | 134 | -16.8 % | > 15 % |
| squads_40.set | fusiliers_40     | squad  |  182 |      177 | 147 | -19.2 % | > 15 % |
| squads_40.set | stormtroopers_40 | squad  |  224 |      226 | 188 | -16.1 % | > 15 % |
| squads_40.set | elites_39        | squad  |  316 |      390 | 325 |  +2.8 % |        |
| squads_40.set | elites_39_drop   | squad  |  416 |      468 | 390 |  -6.3 % |        |
| squads_40.set | riflemans2       | single |   12 |       13 |  11 |  -8.3 % |        |
| squads_40.set | smgs2_40         | single |   12 |       17 |  14 | +16.7 % | > 15 % |
| squads_40.set | at_rifles        | squad  |  100 |       84 |  70 | -30.0 % | > 15 % |
| squads_40.set | mg2              | squad  |   61 |       65 |  54 | -11.5 % |        |
| squads_40.set | stormtrooper6_39 | squad  |   84 |       85 |  70 | -16.7 % | > 15 % |
| squads_40.set | fallschirm_mg_39 | squad  |  109 |      105 |  87 | -20.2 % | > 15 % |
| squads_40.set | flamers          | squad  |   75 |       63 |  52 | -30.7 % | > 15 % |
| squads_40.set | snipers          | single |   81 |      126 | 105 | +29.6 % | > 15 % |
| squads_40.set | officers         | single |    0 |        0 |   0 |       - |        |
| squads_40.set | snipers_d        | single |  100 |      126 | 105 |  +5.0 % |        |

### ger 41 (17 cards, 16 moved by noanchor, 9 over 15 % from hand)

| file          | card             | rule   | hand | anchored | now | vs hand | review |
|---------------|------------------|--------|-----:|---------:|----:|--------:|--------|
| squads_41.set | grenadiers_40    | squad  |  161 |      161 | 134 | -16.8 % | > 15 % |
| squads_41.set | fusiliers_40     | squad  |  182 |      177 | 147 | -19.2 % | > 15 % |
| squads_41.set | stormtroopers_41 | squad  |  217 |      244 | 203 |  -6.5 % |        |
| squads_41.set | gebirgsjager_41  | squad  |  254 |      294 | 245 |  -3.5 % |        |
| squads_41.set | elites_41        | squad  |  317 |      394 | 328 |  +3.5 % |        |
| squads_41.set | elites_41_drop   | squad  |  417 |      473 | 393 |  -5.8 % |        |
| squads_41.set | riflemans2       | single |   12 |       13 |  11 |  -8.3 % |        |
| squads_41.set | grenadier_sa_41  | single |   13 |       18 |  15 | +15.4 % | > 15 % |
| squads_41.set | smgs2_40         | single |   12 |       17 |  14 | +16.7 % | > 15 % |
| squads_41.set | at_rifles        | squad  |  100 |       84 |  70 | -30.0 % | > 15 % |
| squads_41.set | mg2              | squad  |   61 |       65 |  54 | -11.5 % |        |
| squads_41.set | stormtrooper6_39 | squad  |   84 |       85 |  70 | -16.7 % | > 15 % |
| squads_41.set | fallschirm_mg_39 | squad  |  109 |      105 |  87 | -20.2 % | > 15 % |
| squads_41.set | flamers          | squad  |   75 |       63 |  52 | -30.7 % | > 15 % |
| squads_41.set | snipers          | single |   81 |      126 | 105 | +29.6 % | > 15 % |
| squads_41.set | officers         | single |    0 |        0 |   0 |       - |        |
| squads_41.set | snipers_d        | single |  100 |      126 | 105 |  +5.0 % |        |

### ger 42 (24 cards, 22 moved by noanchor, 10 over 15 % from hand)

| file          | card             | rule   | hand | anchored | now | vs hand | review |
|---------------|------------------|--------|-----:|---------:|----:|--------:|--------|
| squads_42.set | grenadiers_42    | squad  |  176 |      176 | 164 |  -6.8 % |        |
| squads_42.set | fusiliers_42     | squad  |  188 |      180 | 167 | -11.2 % |        |
| squads_42.set | jagers_42        | squad  |  202 |      197 | 183 |  -9.4 % |        |
| squads_42.set | stormtroopers_42 | squad  |  225 |      240 | 223 |  -0.9 % |        |
| squads_42.set | gebirgsjager_42  | squad  |  258 |      274 | 255 |  -1.2 % |        |
| squads_42.set | elites_42        | squad  |  337 |      439 | 408 | +21.1 % | > 15 % |
| squads_42.set | elites_42_drop   | squad  |  437 |      527 | 490 | +12.1 % |        |
| squads_42.set | riflemans2       | single |   12 |       11 |  11 |  -8.3 % |        |
| squads_42.set | grenadier_sa_41  | single |   13 |       16 |  15 | +15.4 % | > 15 % |
| squads_42.set | smgs2_40         | single |   12 |       15 |  14 | +16.7 % | > 15 % |
| squads_42.set | grenadier_stg_42 | single |   16 |       23 |  21 | +31.3 % | > 15 % |
| squads_42.set | at_rifles        | squad  |  100 |       75 |  70 | -30.0 % | > 15 % |
| squads_42.set | mg2              | squad  |   61 |       58 |  54 | -11.5 % |        |
| squads_42.set | mgs2             | squad  |   65 |       69 |  64 |  -1.5 % |        |
| squads_42.set | elite3_42        | squad  |   70 |       82 |  76 |  +8.6 % |        |
| squads_42.set | stormtrooper6_39 | squad  |   84 |       76 |  70 | -16.7 % | > 15 % |
| squads_42.set | stormtrooper6    | squad  |   88 |       86 |  80 |  -9.1 % |        |
| squads_42.set | fallschirm_mg_39 | squad  |  109 |       94 |  87 | -20.2 % | > 15 % |
| squads_42.set | fallschirm_mg    | squad  |  113 |      104 |  97 | -14.2 % |        |
| squads_42.set | flamers          | squad  |   75 |       56 |  52 | -30.7 % | > 15 % |
| squads_42.set | snipers          | single |   81 |      113 | 105 | +29.6 % | > 15 % |
| squads_42.set | sniper3          | single |   90 |      113 | 105 | +16.7 % | > 15 % |
| squads_42.set | officers         | single |    0 |        0 |   0 |       - |        |
| squads_42.set | snipers_d        | single |  100 |      113 | 105 |  +5.0 % |        |

### ger 43 (28 cards, 26 moved by noanchor, 13 over 15 % from hand)

| file          | card                | rule   | hand | anchored | now | vs hand | review |
|---------------|---------------------|--------|-----:|---------:|----:|--------:|--------|
| squads_43.set | grenadiers_43       | squad  |  176 |      176 | 164 |  -6.8 % |        |
| squads_43.set | fusiliers_43        | squad  |  188 |      184 | 171 |  -9.0 % |        |
| squads_43.set | jagers_43           | squad  |  201 |      205 | 190 |  -5.5 % |        |
| squads_43.set | stormtroopers_43    | squad  |  225 |      240 | 223 |  -0.9 % |        |
| squads_43.set | grenadiers_elite_43 | squad  |  300 |      377 | 351 | +17.0 % | > 15 % |
| squads_43.set | gebirgsjager_43     | squad  |  257 |      271 | 252 |  -1.9 % |        |
| squads_43.set | elites_43           | squad  |  349 |      462 | 430 | +23.2 % | > 15 % |
| squads_43.set | elites_43_drop      | squad  |  439 |      555 | 516 | +17.5 % | > 15 % |
| squads_43.set | riflemans2          | single |   12 |       11 |  11 |  -8.3 % |        |
| squads_43.set | grenadier_sa        | single |   13 |       16 |  15 | +15.4 % | > 15 % |
| squads_43.set | smgs2_40            | single |   12 |       15 |  14 | +16.7 % | > 15 % |
| squads_43.set | grenadier_stg_43    | single |   16 |       23 |  21 | +31.3 % | > 15 % |
| squads_43.set | at_rifles           | squad  |   80 |       75 |  70 | -12.5 % |        |
| squads_43.set | bazookers           | squad  |  120 |       68 |  63 | -47.5 % | > 15 % |
| squads_43.set | stormtrooper5       | squad  |  160 |       77 |  72 | -55.0 % | > 15 % |
| squads_43.set | mg2                 | squad  |   61 |       58 |  54 | -11.5 % |        |
| squads_43.set | mgs2                | squad  |   65 |       69 |  64 |  -1.5 % |        |
| squads_43.set | elite3              | squad  |   70 |       83 |  77 | +10.0 % |        |
| squads_43.set | stormtrooper6_39    | squad  |   84 |       76 |  70 | -16.7 % | > 15 % |
| squads_43.set | stormtrooper6       | squad  |   88 |       86 |  80 |  -9.1 % |        |
| squads_43.set | gd_pzgren_mg        | squad  |   99 |      107 | 100 |  +1.0 % |        |
| squads_43.set | fallschirm_mg_39    | squad  |  109 |       94 |  87 | -20.2 % | > 15 % |
| squads_43.set | fallschirm_mg       | squad  |  113 |      104 |  97 | -14.2 % |        |
| squads_43.set | flamers             | squad  |   75 |       56 |  52 | -30.7 % | > 15 % |
| squads_43.set | snipers             | single |   81 |      113 | 105 | +29.6 % | > 15 % |
| squads_43.set | sniper3             | single |   90 |      113 | 105 | +16.7 % | > 15 % |
| squads_43.set | officers            | single |    0 |        0 |   0 |       - |        |
| squads_43.set | snipers_d           | single |  100 |      113 | 105 |  +5.0 % |        |

### ger 44 (38 cards, 35 moved by noanchor, 12 over 15 % from hand)

| file          | card               | rule     | hand | anchored | now | vs hand | review |
|---------------|--------------------|----------|-----:|---------:|----:|--------:|--------|
| squads_44.set | home_guards        | squad    |   84 |       73 |  78 |  -7.1 % |        |
| squads_44.set | volksgrens         | squad    |  112 |       96 | 103 |  -8.0 % |        |
| squads_44.set | volksgrens_sturm   | squad    |  110 |      104 | 112 |  +1.8 % |        |
| squads_44.set | volksgrens_heavy   | squad    |  134 |      143 | 153 | +14.2 % |        |
| squads_44.set | sturmgrens_44      | squad    |  134 |      145 | 155 | +15.7 % | > 15 % |
| squads_44.set | sturmgrens_44_mech | squad    |  223 |      191 | 205 |  -8.1 % |        |
| squads_44.set | grenadiers_44      | squad    |  152 |      152 | 163 |  +7.2 % |        |
| squads_44.set | fusiliers_44       | squad    |  180 |      170 | 182 |  +1.1 % |        |
| squads_44.set | jagers_44          | squad    |  197 |      191 | 205 |  +4.1 % |        |
| squads_44.set | pzgren_pios        | squad    |  223 |      253 | 271 | +21.5 % | > 15 % |
| squads_44.set | stormtroopers_44   | squad    |  226 |      211 | 226 |   0.0 % |        |
| squads_44.set | pzgren_mech        | squad    |  276 |      257 | 276 |   0.0 % |        |
| squads_44.set | grenadiers_elite   | squad    |  336 |      333 | 357 |  +6.3 % |        |
| squads_44.set | gebirgsjager_44    | squad    |  254 |      241 | 258 |  +1.6 % |        |
| squads_44.set | elites_44          | squad    |  373 |      371 | 397 |  +6.4 % |        |
| squads_44.set | elites_44_drop     | squad    |  423 |      445 | 476 | +12.5 % |        |
| squads_44.set | riflemans2         | single   |   10 |       11 |  11 | +10.0 % |        |
| squads_44.set | grenadier_sa       | single   |   15 |       15 |  16 |  +6.7 % |        |
| squads_44.set | smgs2_40           | single   |   14 |       13 |  14 |   0.0 % |        |
| squads_44.set | grenadier_stg      | single   |   21 |       20 |  22 |  +4.8 % |        |
| squads_44.set | at_rifles          | squad    |   92 |       63 |  68 | -26.1 % | > 15 % |
| squads_44.set | bazookers          | squad    |   94 |       59 |  63 | -33.0 % | > 15 % |
| squads_44.set | bazooker3          | squad    |   62 |       26 |  28 | -54.8 % | > 15 % |
| squads_44.set | stormtrooper5      | squad    |  103 |       67 |  72 | -30.1 % | > 15 % |
| squads_44.set | mg2                | squad    |   62 |       50 |  54 | -12.9 % |        |
| squads_44.set | mgs2               | squad    |   62 |       60 |  64 |  +3.2 % |        |
| squads_44.set | elite3             | squad    |   94 |       72 |  77 | -18.1 % | > 15 % |
| squads_44.set | stormtrooper6_39   | squad    |   81 |       64 |  68 | -16.0 % | > 15 % |
| squads_44.set | stormtrooper6      | squad    |   81 |       73 |  78 |  -3.7 % |        |
| squads_44.set | gd_pzgren_mg       | squad    |  140 |       93 | 100 | -28.6 % | > 15 % |
| squads_44.set | fallschirm_mg_39   | squad    |  118 |       81 |  87 | -26.3 % | > 15 % |
| squads_44.set | fallschirm_mg      | squad    |  131 |       91 |  97 | -26.0 % | > 15 % |
| squads_44.set | flamers            | squad    |   78 |       49 |  52 | -33.3 % | > 15 % |
| squads_44.set | snipers            | single   |  105 |       98 | 105 |   0.0 % |        |
| squads_44.set | sniper3            | single   |  105 |       98 | 105 |   0.0 % |        |
| squads_44.set | officers           | sequence |    0 |        0 |   0 |       - |        |
| squads_44.set | officers_40        | sequence |    0 |        0 |   0 |       - |        |
| squads_44.set | snipers_d          | single   |  105 |       98 | 105 |   0.0 % |        |

### ger2 (21 cards, 19 moved by noanchor, 10 over 15 % from hand)

| file       | card           | rule     | hand | anchored | now | vs hand | review |
|------------|----------------|----------|-----:|---------:|----:|--------:|--------|
| squads.set | home_guards    | squad    |   56 |       54 |  62 | +10.7 % |        |
| squads.set | home_guards2   | squad    |  119 |      115 | 132 | +10.9 % |        |
| squads.set | smgs           | squad    |  179 |      167 | 190 |  +6.1 % |        |
| squads.set | riflemans      | squad    |  176 |      176 | 201 | +14.2 % |        |
| squads.set | elites         | squad    |  207 |      165 | 188 |  -9.2 % |        |
| squads.set | stormtroopers  | squad    |  315 |      229 | 262 | -16.8 % | > 15 % |
| squads.set | elites_para    | squad    |  374 |      360 | 411 |  +9.9 % |        |
| squads.set | storm_mech_ost | squad    |  182 |      128 | 147 | -19.2 % | > 15 % |
| squads.set | riflemans2     | single   |   16 |       14 |  16 |   0.0 % |        |
| squads.set | smgs2          | single   |   16 |       15 |  17 |  +6.3 % |        |
| squads.set | at_rifles      | squad    |  104 |       59 |  68 | -34.6 % | > 15 % |
| squads.set | at_rifles2     | squad    |  104 |       59 |  68 | -34.6 % | > 15 % |
| squads.set | bazookers      | squad    |   78 |       24 |  28 | -64.1 % | > 15 % |
| squads.set | bazooker3      | squad    |  103 |       55 |  63 | -38.8 % | > 15 % |
| squads.set | mgs2           | squad    |   69 |       77 |  88 | +27.5 % | > 15 % |
| squads.set | stormtroopers2 | squad    |  125 |       50 |  57 | -54.4 % | > 15 % |
| squads.set | stormtroopers3 | squad    |  127 |       82 |  94 | -26.0 % | > 15 % |
| squads.set | flamers        | squad    |   81 |       46 |  52 | -35.8 % | > 15 % |
| squads.set | snipers        | single   |  109 |       95 | 109 |   0.0 % |        |
| squads.set | officers       | sequence |    0 |        0 |   0 |       - |        |
| squads.set | officers_40    | sequence |    0 |        0 |   0 |       - |        |

### ger_ss 40 (2 cards, 1 moved by noanchor, 1 over 15 % from hand)

| file          | card     | rule   | hand | anchored | now | vs hand | review |
|---------------|----------|--------|-----:|---------:|----:|--------:|--------|
| squads_40.set | snipers  | single |   81 |      126 | 105 | +29.6 % | > 15 % |
| squads_40.set | officers | single |    0 |        0 |   0 |       - |        |

### ger_ss 41 (16 cards, 15 moved by noanchor, 9 over 15 % from hand)

| file          | card               | rule   | hand | anchored | now | vs hand | review |
|---------------|--------------------|--------|-----:|---------:|----:|--------:|--------|
| squads_41.set | ssvts_41           | squad  |  133 |      117 |  97 | -27.1 % | > 15 % |
| squads_41.set | ssvts_44           | squad  |  129 |      109 |  90 | -30.2 % | > 15 % |
| squads_41.set | grenadiers_41      | squad  |  183 |      183 | 152 | -16.9 % | > 15 % |
| squads_41.set | pzgrens_41         | squad  |  215 |      230 | 191 | -11.2 % |        |
| squads_41.set | tk_pzgrens_41      | squad  |  279 |      370 | 308 | +10.4 % |        |
| squads_41.set | lssah_pzgrens_41   | squad  |  313 |      422 | 351 | +12.1 % |        |
| squads_41.set | riflemans2         | single |   14 |       14 |  12 | -14.3 % |        |
| squads_41.set | grenadier_sa_41    | single |   15 |       21 |  17 | +13.3 % |        |
| squads_41.set | smgs2_40           | single |   14 |       20 |  16 | +14.3 % |        |
| squads_41.set | at_rifles          | squad  |  100 |       84 |  70 | -30.0 % | > 15 % |
| squads_41.set | mg2                | squad  |   70 |       71 |  59 | -15.7 % | > 15 % |
| squads_41.set | tk_pzgren_mg_39    | squad  |   96 |       97 |  81 | -15.6 % | > 15 % |
| squads_41.set | lssah_pzgren_mg_39 | squad  |  107 |      108 |  90 | -15.9 % | > 15 % |
| squads_41.set | flamers            | squad  |   75 |       63 |  52 | -30.7 % | > 15 % |
| squads_41.set | snipers            | single |   81 |      126 | 105 | +29.6 % | > 15 % |
| squads_41.set | officers           | single |    0 |        0 |   0 |       - |        |

### ger_ss 42 (20 cards, 19 moved by noanchor, 11 over 15 % from hand)

| file          | card               | rule   | hand | anchored | now | vs hand | review |
|---------------|--------------------|--------|-----:|---------:|----:|--------:|--------|
| squads_42.set | ssvts_41           | squad  |  133 |      107 |  97 | -27.1 % | > 15 % |
| squads_42.set | grenadiers_42      | squad  |  196 |      196 | 177 |  -9.7 % |        |
| squads_42.set | gebirgs_42         | squad  |  189 |      170 | 153 | -19.0 % | > 15 % |
| squads_42.set | pzgrens_42         | squad  |  224 |      239 | 216 |  -3.6 % |        |
| squads_42.set | tk_pzgrens_42      | squad  |  284 |      363 | 328 | +15.5 % | > 15 % |
| squads_42.set | lssah_pzgrens_42   | squad  |  320 |      411 | 371 | +15.9 % | > 15 % |
| squads_42.set | riflemans2         | single |   14 |       13 |  12 | -14.3 % |        |
| squads_42.set | grenadier_sa_41    | single |   15 |       19 |  17 | +13.3 % |        |
| squads_42.set | smgs2_40           | single |   14 |       18 |  16 | +14.3 % |        |
| squads_42.set | at_rifles          | squad  |  100 |       77 |  70 | -30.0 % | > 15 % |
| squads_42.set | mg2                | squad  |   70 |       66 |  59 | -15.7 % | > 15 % |
| squads_42.set | mgs2               | squad  |   74 |       77 |  69 |  -6.8 % |        |
| squads_42.set | tk_pzgren_mg_39    | squad  |   96 |       90 |  81 | -15.6 % | > 15 % |
| squads_42.set | tk_pzgren_mg       | squad  |   99 |      101 |  91 |  -8.1 % |        |
| squads_42.set | lssah_pzgren_mg_39 | squad  |  107 |      100 |  90 | -15.9 % | > 15 % |
| squads_42.set | lssah_pzgren_mg    | squad  |  111 |      111 | 100 |  -9.9 % |        |
| squads_42.set | flamers            | squad  |   75 |       58 |  52 | -30.7 % | > 15 % |
| squads_42.set | snipers            | single |   81 |      116 | 105 | +29.6 % | > 15 % |
| squads_42.set | sniper3            | single |   90 |      116 | 105 | +16.7 % | > 15 % |
| squads_42.set | officers           | single |    0 |        0 |   0 |       - |        |

### ger_ss 43 (21 cards, 19 moved by noanchor, 9 over 15 % from hand)

| file          | card               | rule   | hand | anchored | now | vs hand | review |
|---------------|--------------------|--------|-----:|---------:|----:|--------:|--------|
| squads_43.set | ssvts_41           | squad  |  133 |      103 |  97 | -27.1 % | > 15 % |
| squads_43.set | grenadiers_43      | squad  |  198 |      198 | 187 |  -5.6 % |        |
| squads_43.set | gebirgs_43         | squad  |  192 |      176 | 166 | -13.5 % |        |
| squads_43.set | pzgrens_43         | squad  |  224 |      229 | 216 |  -3.6 % |        |
| squads_43.set | tk_pzgrens_43      | squad  |  284 |      347 | 328 | +15.5 % | > 15 % |
| squads_43.set | lssah_pzgrens_43   | squad  |  359 |      435 | 411 | +14.5 % |        |
| squads_43.set | riflemans2         | single |   14 |       12 |  12 | -14.3 % |        |
| squads_43.set | grenadier_sa       | single |   15 |       19 |  17 | +13.3 % |        |
| squads_43.set | smgs2_40           | single |   14 |       17 |  16 | +14.3 % |        |
| squads_43.set | at_rifles          | squad  |   80 |       74 |  70 | -12.5 % |        |
| squads_43.set | bazookers          | squad  |  160 |       76 |  72 | -55.0 % | > 15 % |
| squads_43.set | mg2                | squad  |   70 |       63 |  59 | -15.7 % | > 15 % |
| squads_43.set | mgs2               | squad  |   74 |       73 |  69 |  -6.8 % |        |
| squads_43.set | tk_pzgren_mg_39    | squad  |   96 |       86 |  81 | -15.6 % | > 15 % |
| squads_43.set | tk_pzgren_mg       | squad  |   99 |       96 |  91 |  -8.1 % |        |
| squads_43.set | lssah_pzgren_mg_39 | squad  |  107 |       95 |  90 | -15.9 % | > 15 % |
| squads_43.set | lssah_pzgren_mg    | squad  |  111 |      106 | 100 |  -9.9 % |        |
| squads_43.set | flamers            | squad  |   75 |       55 |  52 | -30.7 % | > 15 % |
| squads_43.set | snipers            | single |   81 |      111 | 105 | +29.6 % | > 15 % |
| squads_43.set | sniper3            | single |   90 |      111 | 105 | +16.7 % | > 15 % |
| squads_43.set | officers           | single |    0 |        0 |   0 |       - |        |

### ger_ss 44 (33 cards, 29 moved by noanchor, 10 over 15 % from hand)

| file          | card               | rule     | hand | anchored | now | vs hand | review |
|---------------|--------------------|----------|-----:|---------:|----:|--------:|--------|
| squads_44.set | ssvts_44           | squad    |   85 |       86 |  89 |  +4.7 % |        |
| squads_44.set | kosaken_44         | squad    |   93 |       90 |  93 |   0.0 % |        |
| squads_44.set | grenadiers_44      | squad    |  184 |      184 | 190 |  +3.3 % |        |
| squads_44.set | sturmgrens         | squad    |  203 |      208 | 214 |  +5.4 % |        |
| squads_44.set | sturmgrens_heavy   | squad    |  268 |      285 | 295 | +10.1 % |        |
| squads_44.set | gebirgs_44         | squad    |  124 |      129 | 133 |  +7.3 % |        |
| squads_44.set | gebirgs_cqc_44     | squad    |  155 |      160 | 165 |  +6.5 % |        |
| squads_44.set | sturmpios          | squad    |  249 |      243 | 251 |  +0.8 % |        |
| squads_44.set | pzgrens_44         | squad    |  205 |      218 | 226 | +10.2 % |        |
| squads_44.set | pzgren_mech        | squad    |  272 |      267 | 276 |  +1.5 % |        |
| squads_44.set | tk_pzgrens_44      | squad    |  295 |      354 | 365 | +23.7 % | > 15 % |
| squads_44.set | lssah_pzgrens_44   | squad    |  377 |      419 | 433 | +14.9 % |        |
| squads_44.set | lssah_mech         | squad    |  391 |      467 | 483 | +23.5 % | > 15 % |
| squads_44.set | elites_44          | squad    |  246 |      254 | 262 |  +6.5 % |        |
| squads_44.set | elites_44_drop     | squad    |  296 |      305 | 315 |  +6.4 % |        |
| squads_44.set | riflemans2         | single   |   12 |       11 |  12 |   0.0 % |        |
| squads_44.set | grenadier_sa       | single   |   17 |       17 |  17 |   0.0 % |        |
| squads_44.set | smgs2_40           | single   |   16 |       16 |  16 |   0.0 % |        |
| squads_44.set | grenadier_stg      | single   |   23 |       23 |  24 |  +4.3 % |        |
| squads_44.set | at_rifles          | squad    |  104 |       66 |  68 | -34.6 % | > 15 % |
| squads_44.set | bazookers          | squad    |  103 |       69 |  72 | -30.1 % | > 15 % |
| squads_44.set | bazooker3          | squad    |   69 |       30 |  31 | -55.1 % | > 15 % |
| squads_44.set | mg2                | squad    |   69 |       57 |  59 | -14.5 % |        |
| squads_44.set | mgs2               | squad    |   78 |       67 |  69 | -11.5 % |        |
| squads_44.set | tk_pzgren_mg_39    | squad    |  105 |       78 |  81 | -22.9 % | > 15 % |
| squads_44.set | tk_pzgren_mg       | squad    |  116 |       90 |  93 | -19.8 % | > 15 % |
| squads_44.set | lssah_pzgren_mg_39 | squad    |  140 |       87 |  90 | -35.7 % | > 15 % |
| squads_44.set | lssah_pzgren_mg    | squad    |  127 |       97 | 100 | -21.3 % | > 15 % |
| squads_44.set | flamers            | squad    |   81 |       51 |  52 | -35.8 % | > 15 % |
| squads_44.set | snipers            | single   |  109 |      102 | 105 |  -3.7 % |        |
| squads_44.set | sniper3            | single   |  109 |      102 | 105 |  -3.7 % |        |
| squads_44.set | officers           | sequence |    0 |        0 |   0 |       - |        |
| squads_44.set | officers_40        | sequence |    0 |        0 |   0 |       - |        |

### jap 42-43 (34 cards, 29 moved by noanchor, 9 over 15 % from hand)

| file             | card               | rule     | hand | anchored | now |  vs hand | review |
|------------------|--------------------|----------|-----:|---------:|----:|---------:|--------|
| squads_42-43.set | home_guards_42     | squad    |  125 |      104 | 106 |  -15.2 % | > 15 % |
| squads_42-43.set | smgs_42            | squad    |  140 |      123 | 125 |  -10.7 % |        |
| squads_42-43.set | riflemans_t96_42   | sequence |  160 |      160 | 163 |   +1.9 % |        |
| squads_42-43.set | riflemans_t96_42_2 | sequence |  new |      144 | 147 |        - |        |
| squads_42-43.set | riflemans_t96_42_3 | sequence |  new |      144 | 147 |        - |        |
| squads_42-43.set | riflemans_t96_42_4 | sequence |  new |      128 | 131 |        - |        |
| squads_42-43.set | riflemans_t96_42_5 | sequence |  new |      112 | 114 |        - |        |
| squads_42-43.set | riflemans_42       | sequence |  160 |      160 | 163 |   +1.9 % |        |
| squads_42-43.set | riflemans_42_2     | sequence |  new |      144 | 147 |        - |        |
| squads_42-43.set | riflemans_42_3     | sequence |  new |      144 | 147 |        - |        |
| squads_42-43.set | riflemans_42_4     | sequence |  new |      128 | 131 |        - |        |
| squads_42-43.set | riflemans_42_5     | sequence |  new |      112 | 114 |        - |        |
| squads_42-43.set | elites_ig_42       | squad    |  250 |      241 | 246 |   -1.6 % |        |
| squads_42-43.set | elites_42_takasago | squad    |  275 |      277 | 282 |   +2.5 % |        |
| squads_42-43.set | elites_42          | squad    |  300 |      305 | 311 |   +3.7 % |        |
| squads_42-43.set | elites_42_drop     | squad    |  400 |      366 | 373 |   -6.8 % |        |
| squads_42-43.set | stormtroopers_42   | squad    |  325 |      329 | 336 |   +3.4 % |        |
| squads_42-43.set | riflemans2b        | single   |    9 |       10 |  10 |  +11.1 % |        |
| squads_42-43.set | riflemans2         | single   |    9 |       10 |  10 |  +11.1 % |        |
| squads_42-43.set | smgs2              | single   |    9 |       13 |  13 |  +44.4 % | > 15 % |
| squads_42-43.set | smg3               | single   |   12 |       10 |  11 |   -8.3 % |        |
| squads_42-43.set | kamikaze           | squad    |   50 |       24 |  24 |  -52.0 % | > 15 % |
| squads_42-43.set | at_rifles          | squad    |  100 |       41 |  42 |  -58.0 % | > 15 % |
| squads_42-43.set | mg3                | single   |   32 |       34 |  35 |   +9.4 % |        |
| squads_42-43.set | mg2                | single   |   36 |       34 |  35 |   -2.8 % |        |
| squads_42-43.set | mgs2               | single   |   36 |       34 |  35 |   -2.8 % |        |
| squads_42-43.set | elite_ig2          | squad    |   96 |       70 |  71 |  -26.0 % | > 15 % |
| squads_42-43.set | elite3             | squad    |  103 |       90 |  91 |  -11.7 % |        |
| squads_42-43.set | stormtrooper6      | squad    |  123 |       98 | 100 |  -18.7 % | > 15 % |
| squads_42-43.set | flamers            | squad    |   75 |       47 |  48 |  -36.0 % | > 15 % |
| squads_42-43.set | snipers2           | single   |   40 |       88 |  90 | +125.0 % | > 15 % |
| squads_42-43.set | snipers            | single   |   60 |       88 |  90 |  +50.0 % | > 15 % |
| squads_42-43.set | officers           | single   |    0 |        0 |   0 |        - |        |
| squads_42-43.set | snipers_d          | single   |  100 |       88 |  90 |  -10.0 % |        |

### jap 44-45 (40 cards, 34 moved by noanchor, 14 over 15 % from hand)

| file             | card                 | rule     | hand | anchored | now | vs hand | review |
|------------------|----------------------|----------|-----:|---------:|----:|--------:|--------|
| squads_44-45.set | home_guards          | squad    |  105 |      102 | 106 |  +1.0 % |        |
| squads_44-45.set | home_guards_throwgun | squad    |  105 |       87 |  90 | -14.3 % |        |
| squads_44-45.set | smgs                 | squad    |  157 |      154 | 159 |  +1.3 % |        |
| squads_44-45.set | riflemans_t96        | sequence |  163 |      163 | 168 |  +3.1 % |        |
| squads_44-45.set | riflemans_t96_2      | sequence |  147 |      147 | 151 |  +2.7 % |        |
| squads_44-45.set | riflemans_t96_3      | sequence |  147 |      147 | 151 |  +2.7 % |        |
| squads_44-45.set | riflemans_t96_4      | sequence |  130 |      130 | 135 |  +3.8 % |        |
| squads_44-45.set | riflemans_t96_5      | sequence |  114 |      114 | 118 |  +3.5 % |        |
| squads_44-45.set | riflemans            | sequence |  163 |      163 | 168 |  +3.1 % |        |
| squads_44-45.set | riflemans_2          | sequence |  147 |      147 | 151 |  +2.7 % |        |
| squads_44-45.set | riflemans_3          | sequence |  147 |      147 | 151 |  +2.7 % |        |
| squads_44-45.set | riflemans_4          | sequence |  130 |      130 | 135 |  +3.8 % |        |
| squads_44-45.set | riflemans_5          | sequence |  114 |      114 | 118 |  +3.5 % |        |
| squads_44-45.set | type89_section       | squad    |  100 |      139 | 143 | +43.0 % | > 15 % |
| squads_44-45.set | elites_ig            | squad    |  252 |      238 | 246 |  -2.4 % |        |
| squads_44-45.set | elites_takasago      | squad    |  238 |      273 | 282 | +18.5 % | > 15 % |
| squads_44-45.set | elites               | squad    |  254 |      320 | 330 | +29.9 % | > 15 % |
| squads_44-45.set | elites_drop          | squad    |  304 |      379 | 391 | +28.6 % | > 15 % |
| squads_44-45.set | stormtroopers        | squad    |  291 |      287 | 297 |  +2.1 % |        |
| squads_44-45.set | riflemans2b          | single   |    9 |       10 |  10 | +11.1 % |        |
| squads_44-45.set | riflemans2           | single   |   11 |       10 |  10 |  -9.1 % |        |
| squads_44-45.set | smgs2                | single   |   11 |       12 |  13 | +18.2 % | > 15 % |
| squads_44-45.set | smgs2b               | single   |   10 |       12 |  13 | +30.0 % | > 15 % |
| squads_44-45.set | smg3                 | single   |   12 |       14 |  14 | +16.7 % | > 15 % |
| squads_44-45.set | kamikaze             | squad    |   50 |       12 |  12 | -76.0 % | > 15 % |
| squads_44-45.set | at_rifles            | squad    |   84 |       41 |  42 | -50.0 % | > 15 % |
| squads_44-45.set | bazookers            | squad    |   82 |       49 |  50 | -39.0 % | > 15 % |
| squads_44-45.set | stormtrooper5        | squad    |  113 |       55 |  57 | -49.6 % | > 15 % |
| squads_44-45.set | teishin_at_rifles    | squad    |  134 |       81 |  84 | -37.3 % | > 15 % |
| squads_44-45.set | mg3                  | squad    |   39 |       37 |  38 |  -2.6 % |        |
| squads_44-45.set | mgs2                 | squad    |   39 |       37 |  38 |  -2.6 % |        |
| squads_44-45.set | elite_ig2            | squad    |   81 |       69 |  71 | -12.3 % |        |
| squads_44-45.set | elite3               | squad    |   84 |       73 |  75 | -10.7 % |        |
| squads_44-45.set | stormtrooper6        | squad    |  112 |       91 |  94 | -16.1 % | > 15 % |
| squads_44-45.set | flamers              | squad    |   74 |       47 |  48 | -35.1 % | > 15 % |
| squads_44-45.set | snipers2             | single   |   83 |       87 |  90 |  +8.4 % |        |
| squads_44-45.set | snipers              | single   |   83 |       87 |  90 |  +8.4 % |        |
| squads_44-45.set | officers             | sequence |    0 |        0 |   0 |       - |        |
| squads_44-45.set | officers_40          | sequence |    0 |        0 |   0 |       - |        |
| squads_44-45.set | snipers_d            | single   |   83 |       87 |  90 |  +8.4 % |        |

### rus 41-42 (21 cards, 20 moved by noanchor, 14 over 15 % from hand)

| file             | card           | rule   | hand | anchored | now | vs hand | review |
|------------------|----------------|--------|-----:|---------:|----:|--------:|--------|
| squads_41-42.set | home_guards_41 | squad  |   85 |       99 |  73 | -14.1 % |        |
| squads_41-42.set | home_guards_42 | squad  |   80 |       91 |  67 | -16.3 % | > 15 % |
| squads_41-42.set | conscripts     | squad  |   70 |       95 |  70 |   0.0 % |        |
| squads_41-42.set | riflemans_41   | squad  |  123 |      123 |  90 | -26.8 % | > 15 % |
| squads_41-42.set | riflemans_42   | squad  |  109 |      105 |  77 | -29.4 % | > 15 % |
| squads_41-42.set | smg3           | squad  |  150 |      170 | 125 | -16.7 % | > 15 % |
| squads_41-42.set | elites_40      | squad  |  166 |      188 | 139 | -16.3 % | > 15 % |
| squads_41-42.set | elites_42      | squad  |  142 |      164 | 120 | -15.5 % | > 15 % |
| squads_41-42.set | riflemans2     | single |    8 |       13 |   9 | +12.5 % |        |
| squads_41-42.set | rifle_sa       | single |   10 |       20 |  15 | +50.0 % | > 15 % |
| squads_41-42.set | smgs2          | single |   10 |       14 |  10 |   0.0 % |        |
| squads_41-42.set | at_rifles      | squad  |  120 |       64 |  47 | -60.8 % | > 15 % |
| squads_41-42.set | bazookers      | squad  |  100 |       44 |  32 | -68.0 % | > 15 % |
| squads_41-42.set | mgs2_41        | single |   36 |       31 |  23 | -36.1 % | > 15 % |
| squads_41-42.set | elite3_40      | squad  |   67 |       73 |  53 | -20.9 % | > 15 % |
| squads_41-42.set | elite3         | squad  |   67 |       73 |  53 | -20.9 % | > 15 % |
| squads_41-42.set | flamers        | squad  |   75 |       67 |  49 | -34.7 % | > 15 % |
| squads_41-42.set | snipers        | squad  |  100 |      163 | 120 | +20.0 % | > 15 % |
| squads_41-42.set | snipers3       | squad  |  140 |      163 | 120 | -14.3 % |        |
| squads_41-42.set | officers       | single |    0 |        0 |   0 |       - |        |
| squads_41-42.set | snipers_d      | single |  100 |      122 |  90 | -10.0 % |        |

### rus 43-45 (42 cards, 33 moved by noanchor, 15 over 15 % from hand)

| file             | card                | rule     | hand | anchored | now | vs hand | review |
|------------------|---------------------|----------|-----:|---------:|----:|--------:|--------|
| squads_43-45.set | home_guards         | squad    |   95 |       81 |  80 | -15.8 % | > 15 % |
| squads_43-45.set | smgs                | sequence |  120 |      124 | 123 |  +2.5 % |        |
| squads_43-45.set | smgsv2              | sequence |  106 |      109 | 108 |  +1.9 % |        |
| squads_43-45.set | smgsv3              | sequence |  106 |      109 | 108 |  +1.9 % |        |
| squads_43-45.set | smgsv4              | sequence |   98 |      102 | 101 |  +3.1 % |        |
| squads_43-45.set | smgsv5              | sequence |   98 |      102 | 101 |  +3.1 % |        |
| squads_43-45.set | smgs_mot            | squad    |  137 |      123 | 122 | -10.9 % |        |
| squads_43-45.set | sapper_squad        | squad    |  172 |      136 | 135 | -21.5 % | > 15 % |
| squads_43-45.set | riflemans           | sequence |  142 |      142 | 141 |  -0.7 % |        |
| squads_43-45.set | riflemansv2         | sequence |  125 |      125 | 124 |  -0.8 % |        |
| squads_43-45.set | riflemansv3         | sequence |  125 |      125 | 124 |  -0.8 % |        |
| squads_43-45.set | riflemansv4         | sequence |  116 |      116 | 115 |  -0.9 % |        |
| squads_43-45.set | riflemansv5         | sequence |  116 |      116 | 115 |  -0.9 % |        |
| squads_43-45.set | riflemans_rifle     | sequence |  132 |      132 | 131 |  -0.8 % |        |
| squads_43-45.set | riflemans_riflev2   | sequence |  116 |      116 | 115 |  -0.9 % |        |
| squads_43-45.set | riflemans_riflev3   | sequence |  116 |      116 | 115 |  -0.9 % |        |
| squads_43-45.set | riflemans_riflev4   | sequence |  108 |      108 | 107 |  -0.9 % |        |
| squads_43-45.set | riflemans_riflev5   | sequence |  108 |      108 | 107 |  -0.9 % |        |
| squads_43-45.set | riflemans_rifle_mot | squad    |  167 |      130 | 129 | -22.8 % | > 15 % |
| squads_43-45.set | shock_assault       | squad    |  138 |      143 | 142 |  +2.9 % |        |
| squads_43-45.set | shock_assault_mech  | squad    |  196 |      201 | 200 |  +2.0 % |        |
| squads_43-45.set | shock               | squad    |  121 |      125 | 124 |  +2.5 % |        |
| squads_43-45.set | elites              | squad    |  137 |      140 | 139 |  +1.5 % |        |
| squads_43-45.set | bsf_marines         | squad    |  205 |      226 | 225 |  +9.8 % |        |
| squads_43-45.set | paras               | squad    |  266 |      286 | 283 |  +6.4 % |        |
| squads_43-45.set | paras_drop          | squad    |  316 |      343 | 340 |  +7.6 % |        |
| squads_43-45.set | riflemans2          | single   |    9 |       11 |  10 | +11.1 % |        |
| squads_43-45.set | rifle_sa            | single   |   13 |       15 |  15 | +15.4 % | > 15 % |
| squads_43-45.set | smgs2               | single   |   12 |       14 |  14 | +16.7 % | > 15 % |
| squads_43-45.set | at_rifles           | sequence |   70 |       45 |  44 | -37.1 % | > 15 % |
| squads_43-45.set | at_riflesv2         | sequence |   63 |       40 |  40 | -36.5 % | > 15 % |
| squads_43-45.set | at_riflesv3         | sequence |   63 |       40 |  40 | -36.5 % | > 15 % |
| squads_43-45.set | at_riflesv4         | sequence |   56 |       36 |  35 | -37.5 % | > 15 % |
| squads_43-45.set | at_riflesv5         | sequence |   49 |       31 |  31 | -36.7 % | > 15 % |
| squads_43-45.set | bazookers           | squad    |   47 |       29 |  29 | -38.3 % | > 15 % |
| squads_43-45.set | mgs2                | squad    |   45 |       38 |  38 | -15.6 % | > 15 % |
| squads_43-45.set | elite3              | squad    |   61 |       54 |  53 | -13.1 % |        |
| squads_43-45.set | flamers             | squad    |   78 |       50 |  49 | -37.2 % | > 15 % |
| squads_43-45.set | snipers             | squad    |  180 |      121 | 120 | -33.3 % | > 15 % |
| squads_43-45.set | snipers3            | squad    |  180 |      121 | 120 | -33.3 % | > 15 % |
| squads_43-45.set | officers            | sequence |    0 |        0 |   0 |       - |        |
| squads_43-45.set | officers_40         | sequence |    0 |        0 |   0 |       - |        |

### rus_guard 43-45 (23 cards, 17 moved by noanchor, 6 over 15 % from hand)

| file             | card                       | rule     | hand | anchored | now | vs hand | review |
|------------------|----------------------------|----------|-----:|---------:|----:|--------:|--------|
| squads_43-45.set | recons                     | squad    |   71 |       70 |  71 |   0.0 % |        |
| squads_43-45.set | sapper_squad               | squad    |  154 |      151 | 154 |   0.0 % |        |
| squads_43-45.set | specialinf_smg             | squad    |  143 |      144 | 147 |  +2.8 % |        |
| squads_43-45.set | specialinf_rifle           | squad    |  183 |      183 | 187 |  +2.2 % |        |
| squads_43-45.set | specialinf                 | squad    |  185 |      185 | 189 |  +2.2 % |        |
| squads_43-45.set | guards_shock_assault       | squad    |  223 |      206 | 210 |  -5.8 % |        |
| squads_43-45.set | guards_shock               | squad    |  224 |      233 | 238 |  +6.3 % |        |
| squads_43-45.set | elite_guards_smg           | squad    |  165 |      167 | 170 |  +3.0 % |        |
| squads_43-45.set | elite_guards               | squad    |  220 |      217 | 222 |  +0.9 % |        |
| squads_43-45.set | elite_guards_shock_assault | squad    |  186 |      226 | 231 | +24.2 % | > 15 % |
| squads_43-45.set | elite_guards_shock         | squad    |  259 |      277 | 282 |  +8.9 % |        |
| squads_43-45.set | riflemans2                 | single   |   16 |       16 |  16 |   0.0 % |        |
| squads_43-45.set | rifle_sa                   | single   |   17 |       17 |  17 |   0.0 % |        |
| squads_43-45.set | smg                        | single   |   16 |       16 |  16 |   0.0 % |        |
| squads_43-45.set | smg2                       | single   |   20 |       17 |  17 | -15.0 % |        |
| squads_43-45.set | at_rifles                  | squad    |  123 |       66 |  67 | -45.5 % | > 15 % |
| squads_43-45.set | bazookers                  | squad    |   75 |       37 |  38 | -49.3 % | > 15 % |
| squads_43-45.set | bazookers_piat             | squad    |  129 |       64 |  65 | -49.6 % | > 15 % |
| squads_43-45.set | mgs2                       | squad    |   62 |       53 |  54 | -12.9 % |        |
| squads_43-45.set | snipers                    | squad    |  210 |      137 | 140 | -33.3 % | > 15 % |
| squads_43-45.set | snipers3                   | squad    |  210 |      137 | 140 | -33.3 % | > 15 % |
| squads_43-45.set | officers                   | sequence |    0 |        0 |   0 |       - |        |
| squads_43-45.set | officers_40                | sequence |    0 |        0 |   0 |       - |        |

### usa 42 (27 cards, 6 moved by noanchor, 14 over 15 % from hand)

| file          | card             | rule   | hand | anchored | now | vs hand | review |
|---------------|------------------|--------|-----:|---------:|----:|--------:|--------|
| squads_42.set | smgs             | squad  |  141 |      152 | 152 |  +7.8 % |        |
| squads_42.set | riflemans        | squad  |  164 |      164 | 164 |   0.0 % |        |
| squads_42.set | riflemans_bar    | squad  |  174 |      171 | 170 |  -2.3 % |        |
| squads_42.set | specialinf       | squad  |  186 |      171 | 170 |  -8.6 % |        |
| squads_42.set | elites           | squad  |  242 |      282 | 281 | +16.1 % | > 15 % |
| squads_42.set | elites_drop      | squad  |  342 |      339 | 338 |  -1.2 % |        |
| squads_42.set | paramarines      | squad  |  251 |      221 | 220 | -12.4 % |        |
| squads_42.set | paramarines_drop | squad  |  351 |      265 | 265 | -24.5 % | > 15 % |
| squads_42.set | stormtroopers    | squad  |  244 |      232 | 232 |  -4.9 % |        |
| squads_42.set | devils_brigade   | squad  |  225 |      256 | 255 | +13.3 % |        |
| squads_42.set | riflemans2       | single |   11 |       15 |  15 | +36.4 % | > 15 % |
| squads_42.set | rifle3           | single |   11 |       14 |  14 | +27.3 % | > 15 % |
| squads_42.set | smgs2            | single |   10 |       14 |  14 | +40.0 % | > 15 % |
| squads_42.set | shotguns         | squad  |   60 |       24 |  24 | -60.0 % | > 15 % |
| squads_42.set | bazookers        | squad  |  100 |       33 |  33 | -67.0 % | > 15 % |
| squads_42.set | stormtrooper5    | squad  |  150 |       58 |  58 | -61.3 % | > 15 % |
| squads_42.set | mgs2             | single |   30 |       23 |  23 | -23.3 % | > 15 % |
| squads_42.set | mg2              | single |   45 |       40 |  40 | -11.1 % |        |
| squads_42.set | elite6           | squad  |   44 |       37 |  37 | -15.9 % | > 15 % |
| squads_42.set | elite3           | squad  |   51 |       45 |  45 | -11.8 % |        |
| squads_42.set | elite3b          | squad  |   71 |       67 |  67 |  -5.6 % |        |
| squads_42.set | paramarine3      | squad  |   76 |       36 |  36 | -52.6 % | > 15 % |
| squads_42.set | stormtrooper6    | squad  |   58 |       50 |  50 | -13.8 % |        |
| squads_42.set | flamers          | squad  |   75 |       52 |  52 | -30.7 % | > 15 % |
| squads_42.set | snipers          | single |   60 |       83 |  83 | +38.3 % | > 15 % |
| squads_42.set | officers         | single |    0 |        0 |   0 |       - |        |
| squads_42.set | snipers_d        | single |  100 |       83 |  83 | -17.0 % | > 15 % |

### usa 43-45 (37 cards, 33 moved by noanchor, 13 over 15 % from hand)

| file             | card                  | rule     | hand | anchored | now | vs hand | review |
|------------------|-----------------------|----------|-----:|---------:|----:|--------:|--------|
| squads_43-45.set | smgs                  | squad    |  163 |      159 | 164 |  +0.6 % |        |
| squads_43-45.set | riflemans             | squad    |  171 |      171 | 177 |  +3.5 % |        |
| squads_43-45.set | riflemans_bar         | squad    |  190 |      184 | 191 |  +0.5 % |        |
| squads_43-45.set | riflemans_assault     | squad    |  176 |      184 | 191 |  +8.5 % |        |
| squads_43-45.set | mech_armor_rifles     | squad    |  221 |      196 | 203 |  -8.1 % |        |
| squads_43-45.set | engineers             | squad    |  271 |      219 | 227 | -16.2 % | > 15 % |
| squads_43-45.set | specialinf            | squad    |  211 |      208 | 216 |  +2.4 % |        |
| squads_43-45.set | elites                | squad    |  288 |      279 | 289 |  +0.3 % |        |
| squads_43-45.set | elites_drop           | squad    |  338 |      335 | 347 |  +2.7 % |        |
| squads_43-45.set | elites_101st          | squad    |  352 |      334 | 346 |  -1.7 % |        |
| squads_43-45.set | elites_101st_drop     | squad    |  402 |      401 | 415 |  +3.2 % |        |
| squads_43-45.set | paramarines           | squad    |  278 |      229 | 237 | -14.7 % |        |
| squads_43-45.set | paramarines_drop      | squad    |  328 |      253 | 262 | -20.1 % | > 15 % |
| squads_43-45.set | stormtroopers         | squad    |  269 |      271 | 281 |  +4.5 % |        |
| squads_43-45.set | stormtroopers_assault | squad    |  286 |      275 | 285 |  -0.3 % |        |
| squads_43-45.set | stormtroopers_heavy   | squad    |  356 |      344 | 357 |  +0.3 % |        |
| squads_43-45.set | devils_brigade        | squad    |  261 |      247 | 255 |  -2.3 % |        |
| squads_43-45.set | riflemans2            | single   |   15 |       15 |  15 |   0.0 % |        |
| squads_43-45.set | rifle3                | single   |   14 |       13 |  14 |   0.0 % |        |
| squads_43-45.set | smgs2                 | single   |   14 |       13 |  14 |   0.0 % |        |
| squads_43-45.set | shotguns              | single   |   25 |       14 |  14 | -44.0 % | > 15 % |
| squads_43-45.set | bazookers             | squad    |   66 |       32 |  33 | -50.0 % | > 15 % |
| squads_43-45.set | stormtrooper5         | squad    |  116 |       56 |  58 | -50.0 % | > 15 % |
| squads_43-45.set | stormtrooper_at       | single   |  116 |       77 |  80 | -31.0 % | > 15 % |
| squads_43-45.set | mgs2                  | squad    |   53 |       45 |  46 | -13.2 % |        |
| squads_43-45.set | mg2                   | squad    |   70 |       55 |  57 | -18.6 % | > 15 % |
| squads_43-45.set | elite3                | squad    |   67 |       55 |  57 | -14.9 % |        |
| squads_43-45.set | elite6                | squad    |   72 |       61 |  64 | -11.1 % |        |
| squads_43-45.set | elite_101st_para3     | squad    |  101 |       72 |  75 | -25.7 % | > 15 % |
| squads_43-45.set | stormtrooper6         | squad    |  112 |       88 |  91 | -18.8 % | > 15 % |
| squads_43-45.set | elite3b               | squad    |  104 |       75 |  78 | -25.0 % | > 15 % |
| squads_43-45.set | paramarine3           | squad    |   99 |       70 |  73 | -26.3 % | > 15 % |
| squads_43-45.set | elite_101st_para3b    | squad    |  126 |       90 |  94 | -25.4 % | > 15 % |
| squads_43-45.set | flamers               | squad    |   77 |       50 |  52 | -32.5 % | > 15 % |
| squads_43-45.set | snipers               | single   |   83 |       80 |  83 |   0.0 % |        |
| squads_43-45.set | officers              | sequence |    0 |        0 |   0 |       - |        |
| squads_43-45.set | officers_40           | sequence |    0 |        0 |   0 |       - |        |

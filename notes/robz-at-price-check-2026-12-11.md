# RobZ Realism: anti-tank infantry prices, check of the 2026-12-11 re-price

Read-only check, 2026-12-11. Nothing in the mod or the game was changed. Tags: [V] read from the files, [I] worked
out. Nothing here was run in the game.

Sources:

| name       | where                                                                                        |
|------------|----------------------------------------------------------------------------------------------|
| now        | E:\RobZ Realism\robz realism mod 1.31.0\resource\set\multiplayer\units (loose tree)          |
| before     | the same tree with E:\RobZ Realism\backups\reprice-2026-12-11 laid over it                   |
| 1.30.10    | <game>\mods\robz realism mod 1.30.10\resource\gamelogic.pak (mod.info "Robz Realism mod      |
|            | 1.30.10"); it has only the 44-45 year list                                                   |
| published  | <game>\mods\robz realism mod 1.31.0\resource\gamelogic.pak (files dated 2026-12-06 / -10)    |
| model calc | pricecalc calc --json on the loose tree, with --game and with --rules robz.rules.inc         |

Correction to the brief: the published 1.31.0 paks do NOT hold the 1.30.10 prices. Every AT card there equals the
"before" value (e.g. ger bazookers 63, bazooker3 28) [V]. The real 1.30.10 data is the separate folder
"mods\robz realism mod 1.30.10" (ger bazookers 94, bazooker3 62) [V], and that is the folder the re-price notes
(robz-price-models-mp-cp.md 4.3) compared with. All 1.30.10 figures below come from it.

Card CP = sum of member breed CP x count (engine rule, notes 2.1). Breed MP and CP = the {score} and {cp} of the
define a breed row points at. Extracted copies and scripts: E:\arsenal-tmp\wave28\PRICECHK.

## 1. Breeds: are the new prices in the breed rows?

Yes, with one small systematic gap on the Japanese side.

- Every AT breed row in soldiers.set and years_soldiers.set that was off the chart now points at a define with the
  model MP ({score}) and CP: 146 of the 154 rows listed in the appendix were rewritten [V].
- Not rewritten, and right not to be: usa_bazooker (S:1357), usa_rifle_at (S:1359), usa_ranger_bazooka (S:3546),
  usa_ranger_recoiless (S:3548): they already held the model values (20/0.6 and 40/1.73) [V].
- jap/bazooker3 (S:7560) is a rifle-grenade man (knee mortar line), not AT; already on the chart.
- ss_fallschirm_pzfst_stg (soldier.set:1093) and jap__type99_at (soldier.set:1199) sit in soldier.set, which no
  units_*.set includes: the game never reads them, so they have no price [V].
- The five new breeds: rus_tank_rider_pzf60 (S:1650) 12/0.97 -> 13.21/1.01, rus_at_rifle_vet3 (S:926)
  45/0.58 -> 30.05/0.59, rus_at_rifle_ptrs (S:916) 45/0.58 -> 45.05/0.59: written and on the chart; none of the
  three is in 1.30.10, and they are used only by hero cards (dual_ot_34s_w_tank_riders_hero,
  ptr_anti_tank_detachment_hero). teishin_type97_atr (S:3235) 52.5/1.54 -> 20.1/0.42 and teishin_type97_atr_asst
  (S:2579) 10/1.34 -> 12.2/2.04: written (both exist in 1.30.10), but see the Japanese gap below.

Japanese gap (flag): 12 Japanese AT rows are 0.05 MP and 0.01 CP under the chart (the asst row 0.10 / 0.02):
jap_at_rifle, jap_at_rifleassist, jap/at_rifle, jap/at_rifle2, teishin_type97_atr, teishin_type97_atr_asst,
jap_type4_atassist, jap_kanoeshidan_at, elite_ig4, elite_ig4_type2, jap_snlf_at2 (left unchanged), jap_snlf_atassist.
Cause [V]: the re-price ran pricecalc without --game. The Type 3 AT grenade (grenade type3at_a) is a base-game stuff
file, so without the game its throwable tier is unknown and counts 0. A run without --game reproduces every written
value exactly; a run with --game gives +0.05 per grenade. The old ;{price} comment above jap_at_rifle (S:895, from an
earlier run with the game) still shows {throwable_mp 0.05} {mp 35.05}. Effect on cards: 1 MP each on at_rifles(jap)
47 (model 48) and teishin_at_rifles 99 (model 100), and 1 to 2 MP on 10 Japanese squads (elites, elites_drop,
elites_ig, stormtroopers, ...). Fix: re-run the re-price with --game, or accept the gap.

How the breed figure becomes a card price (price_model.inc, notes 1.1):

    effective level = breed weapon skill + weapon_skill of its start rank (1..10)
    man MP          = weapon table MP of his class and tier at that level        (at_rifles, at, smg, ...)
                    + panzerfaust add-on per faust (pzf tiers, 0.75 .. 3.75 each) + shovel 2.5 + 0.05 per throwable tier
    card total      = (sum of man MP x count + vehicle add-on) x single mult x modifier [x sequence percent]
    cost(N)         = card total rounded; the calculator writes it on the card line

The breed row's {score} is now the same man MP, but the game does not build cost(N) from it: cost(N) is a separate
number written on each card. Before today the breed defines were shared level_N values carried over from the old
sheet and did not equal the model at all.

Example jap/at_rifles (squads_44-45.set:130):

| step                         | before today                              | now                                       |
|------------------------------|-------------------------------------------|-------------------------------------------|
| jap_at_rifle row {score}     | 45 (shared define level_26_v2; not used)  | 20 (level_254, S:887)                     |
| jap_at_rifle model MP        | at_rifles medium L1 = 35 (old table)      | at_rifles medium L1 = 20 (= at medium)    |
| jap_at_rifleassist model MP  | 7.1 (smg low L1)                          | 7.1                                       |
| rule                         | squad, mult 1: 42.2 -> cost 42            | single_buy at_team_jap, at_rifle 1.75:    |
|                              | (old comment S:128 of the backup)         | 27.1 x 1.75 = 47.4 -> cost 47             |

So the tsv line "jap/jap_at_rifle 45 -> 20" is the breed define, not a price: the man got cheaper (35 -> 20, the AT
rifle table moved to the AT table) while the card went up (42 -> 47) because the 2-man team now takes the AT rifle
single multiplier 1.75 instead of 1.

Note: the model puts type_97_antitank in the at_rifles MEDIUM tier (price_model.inc tier "medium"); the low price of
the Japanese AT rifle comes from the gunner's level 1, not from a low tier. Suggestion 4.6.1 of the price note
("move the Japanese AT rifle from low to medium") therefore does not apply as written; raising the gunner's skill
or the tier to high would.

## 2. bazooker3(ger) 28, bazooker3(ger_ss) 31, bazookers(ger2) 28

| card (now)                          | members                                   | 1.30.10 | before | now |
|-------------------------------------|-------------------------------------------|--------:|-------:|----:|
| bazooker3(ger) squads_44.set:129    | ger_panzerfaust x2 (rifle + panzerfausts) |      62 |     28 |  28 |
| bazooker3(ger_ss) squads_44.set:123 | ss_panzerfaust x2                         |      69 |     31 |  31 |
| bazookers(ger2) squads.set:72       | ost_panzerfaust x2                        |      78 |     28 |  28 |

All three: squad rule, mult 1. ger2 card text: "Panzerfaust Team", Karabiner 98k x2, Panzerfaust 60 x4
(localization info/mod/squad/ger2/squad2.inc:22).

Why the rule left them: the two compensated multipliers are at_launcher (class "at") and at_rifle (class
"at_rifles"). A panzerfaust man's main weapon is his rifle (class rifles, level 4-5); the fausts are add-on MP only
(13.95 MP per man now). The new {single_buy "at_team_<army>"} rows (price_model.inc:1210-1218) name only the AT
rifle and launcher team cards, so these 2-man cards stay squad cards at mult 1. Their small change today is the
breed rows only (ger_panzerfaust 9 -> 13.95, but card cost unchanged at 28 because cost(N) was already the model
value: 2 x 13.95 = 27.9).

By the owner order: the letter ("move at rifle prices to at prices / compensate both single buy modifiers") covers
AT rifle and AT launcher buys; panzerfaust cards use neither modifier, so leaving them is consistent [I]. By its aim
("80 % of single 1.30 price") they are a miss: they stand at 45 %, 45 % and 36 % of 1.30.10. They fell on
2026-12-05 (jobs pricemodel and noanchor: 62 -> 37 -> 26 -> 28, card comment ger/squads_44.set:129), not today.
Even with the launcher multiplier 1.45 they would be 40 / 45 / 40 (65 %, 65 %, 52 %). Owner decision needed.
The same holds for stormtroopers2(ger2) (2 Panzergrenadiers with panzerfausts, 125 -> 48, 38 %) and
panzerfaust(axis_minor) (52 -> 36, 69 %).

ger vs ger2 names: not an error. Contents are the same kind of team under swapped card keys, and it was so in
1.30.10 already: ger bazookers = Panzerschreck team, bazooker3 = 2 panzerfaust men; ger2 bazookers = 2 panzerfaust
men (1.30.10 ger2/squads.set:46), bazooker3 = Panzerschreck team (:47). Each key has its own matching text
("Panzerfaust Team" / "Jaeger RPzB 54 Team"), and the at_team_ger2 row names ^bazooker3$ on purpose, so ger2
bazooker3 got 63 -> 92 like ger bazookers. Only the naming is inconsistent between the two armies.

## 3. Every AT infantry single-buy card against 1.30.10

MP130 / CP130 = 1.30.10 (44-45 list), bef = before today, now = loose tree; %130 = now / 1.30.10. Mark: OK = 70 to
90 % of 1.30.10 (target 80 %), high = 91 to 100 %, ABOVE = over 1.30.10, LOW = under 70 %. "*" = the card file
does not exist in 1.30.10 (41-43 year files); compared with the same card name of the 1.30.10 44-45 list.
Not in 1.30.10 at all: rus at_riflesv3, v4, v5 (1.30.10 had a 2-step Soviet AT rifle sequence, 70 then 42).
Excluded: AT miners; hero cards; rifle singles that carry a panzerfaust (riflemans2, grenadier_sa, grenadier_stg,
smgs2(ger2)); squads with an AT man inside. solothurn_31m(axis_minor) is listed because the brief named it: it is
the Hungarian 31M machine gun team (class mg), not an AT card.

| file:line (now)                | card              | MP130 | bef | now | %130 | CP130 |  bef |  now | %130 | mark    |
|--------------------------------|-------------------|------:|----:|----:|-----:|------:|-----:|-----:|-----:|---------|
| axis_minor/squads.set:109      | Boys_AT_Rifle     |    66 |  35 |  43 |  65% |  1.94 | 1.94 | 0.96 |  49% | LOW     |
| axis_minor/squads.set:112      | pzb_at_Rifle      |   101 |  68 |  88 |  87% |  0.78 | 0.78 | 2.13 | 273% | OK      |
| axis_minor/squads.set:118      | panzerfaust       |    52 |  36 |  36 |  69% |  1.94 | 1.94 |  2.1 | 108% | LOW     |
| axis_minor/squads.set:121      | panzershreck      |   114 |  54 |  79 |  69% |  0.88 | 0.88 | 1.12 | 127% | LOW     |
| axis_minor/squads.set:95       | solothurn_31m     |    46 |  45 |  45 |  98% |  2.69 | 2.69 | 2.26 |  84% | MG card |
| eng/squads_40-41.set:75        | at_rifles *       |    66 |  32 |  39 |  59% |  1.94 |    2 | 0.89 |  46% | LOW     |
| eng/squads_42-45.set:90        | at_rifles         |    66 |  35 |  45 |  68% |  1.94 | 1.94 | 1.07 |  55% | LOW     |
| eng/squads_42-45.set:93        | bazookers         |   122 |  61 |  89 |  73% |  2.06 | 2.06 | 1.76 |  85% | OK      |
| eng/squads_42-45.set:96        | stormtrooper5     |   143 |  72 | 104 |  73% |  4.63 | 4.63 | 5.04 | 109% | OK      |
| ger/squads_40.set:83           | at_rifles *       |    92 |  70 |  91 |  99% |  1.94 |    2 | 3.01 | 155% | high    |
| ger/squads_41.set:93           | at_rifles *       |    92 |  70 |  91 |  99% |  1.94 |    2 | 3.01 | 155% | high    |
| ger/squads_42.set:98           | at_rifles *       |    92 |  70 |  91 |  99% |  1.94 |    2 | 3.01 | 155% | high    |
| ger/squads_43.set:103          | at_rifles *       |    92 |  70 |  91 |  99% |  1.94 |    2 | 3.01 | 155% | high    |
| ger/squads_43.set:106          | bazookers *       |    94 |  63 |  92 |  98% |  2.78 |    2 | 3.01 | 108% | high    |
| ger/squads_43.set:109          | stormtrooper5 *   |   103 |  72 | 104 | 101% |  2.53 |  2.5 | 4.05 | 160% | ABOVE   |
| ger/squads_44.set:123          | at_rifles         |    92 |  68 |  88 |  96% |  1.94 | 1.94 | 2.15 | 111% | high    |
| ger/squads_44.set:126          | bazookers         |    94 |  63 |  92 |  98% |  2.78 | 2.78 | 3.01 | 108% | high    |
| ger/squads_44.set:129          | bazooker3         |    62 |  28 |  28 |  45% |  1.94 | 1.94 | 2.12 | 109% | LOW     |
| ger/squads_44.set:132          | stormtrooper5     |   103 |  72 | 104 | 101% |  2.53 | 2.53 | 4.05 | 160% | ABOVE   |
| ger2/squads.set:67             | at_rifles         |   104 |  68 |  88 |  85% |  2.88 | 2.88 | 2.15 |  75% | OK      |
| ger2/squads.set:69             | at_rifles2        |   104 |  68 |  88 |  85% |  2.88 | 2.88 | 2.15 |  75% | OK      |
| ger2/squads.set:72             | bazookers         |    78 |  28 |  28 |  36% |  3.22 | 3.22 | 2.12 |  66% | LOW     |
| ger2/squads.set:74             | bazooker3         |   103 |  63 |  92 |  89% |  2.78 | 2.78 | 3.01 | 108% | OK      |
| ger2/squads.set:82             | stormtroopers2    |   125 |  48 |  48 |  38% |  3.73 | 3.73 | 6.06 | 162% | LOW     |
| ger_ss/squads_41.set:88        | at_rifles *       |   104 |  70 |  91 |  88% |  2.88 |    2 | 3.01 | 105% | OK      |
| ger_ss/squads_42.set:89        | at_rifles *       |   104 |  70 |  91 |  88% |  2.88 |    2 | 3.01 | 105% | OK      |
| ger_ss/squads_43.set:89        | at_rifles *       |   104 |  70 |  91 |  88% |  2.88 |    2 | 3.01 | 105% | OK      |
| ger_ss/squads_43.set:92        | bazookers *       |   103 |  68 |  98 |  95% |  2.78 |    2 | 4.12 | 148% | high    |
| ger_ss/squads_44.set:117       | at_rifles *       |   104 |  68 |  88 |  85% |  2.88 | 2.88 | 2.15 |  75% | OK      |
| ger_ss/squads_44.set:120       | bazookers *       |   103 |  68 |  98 |  95% |  2.78 | 2.78 | 4.12 | 148% | high    |
| ger_ss/squads_44.set:123       | bazooker3 *       |    69 |  31 |  31 |  45% |  3.22 | 3.22 | 2.86 |  89% | LOW     |
| jap/squads_42-43.set:111       | at_rifles *       |    84 |  42 |  47 |  56% |  1.16 |    2 | 0.82 |  71% | LOW     |
| jap/squads_44-45.set:130       | at_rifles         |    84 |  42 |  47 |  56% |  1.16 | 1.16 | 0.82 |  71% | LOW     |
| jap/squads_44-45.set:133       | bazookers         |    82 |  50 |  73 |  89% |  1.16 | 1.16 |  0.8 |  69% | OK      |
| jap/squads_44-45.set:136       | stormtrooper5     |   113 |  57 |  82 |  73% |  4.58 | 4.58 |  4.6 | 100% | OK      |
| jap/squads_44-45.set:139       | teishin_at_rifles |   134 |  72 |  99 |  74% |  5.56 | 5.56 | 6.54 | 118% | OK      |
| rus/squads_41-42.set:93        | at_rifles *       |    70 |  71 |  56 |  80% |  1.16 |    2 | 1.03 |  89% | OK      |
| rus/squads_41-42.set:96        | bazookers *       |    47 |  32 |  47 | 100% |  1.18 |    2 | 1.23 | 104% | high    |
| rus/squads_43-45.set:128       | at_rifles         |    70 |  66 |  51 |  73% |  1.16 | 1.16 | 0.85 |  73% | OK      |
| rus/squads_43-45.set:130       | at_riflesv2       |    42 |  58 |  45 | 107% |  1.16 | 1.16 | 0.85 |  73% | ABOVE   |
| rus/squads_43-45.set:132       | at_riflesv3       |     - |  50 |  38 |    - |     - | 1.16 | 0.85 |    - | new     |
| rus/squads_43-45.set:134       | at_riflesv4       |     - |  41 |  32 |    - |     - | 1.16 | 0.85 |    - | new     |
| rus/squads_43-45.set:136       | at_riflesv5       |     - |  33 |  26 |    - |     - | 1.16 | 0.85 |    - | new     |
| rus/squads_43-45.set:139       | bazookers         |    47 |  29 |  42 |  89% |  1.18 | 1.18 | 1.05 |  89% | OK      |
| rus_guard/squads_43-45.set:95  | at_rifles         |   123 | 101 | 101 |  82% |  2.41 | 2.41 | 1.64 |  68% | OK      |
| rus_guard/squads_43-45.set:98  | bazookers         |    75 |  38 |  55 |  73% |  2.78 | 2.78 |  2.4 |  86% | OK      |
| rus_guard/squads_43-45.set:100 | bazookers_piat    |   129 |  65 |  94 |  73% |  2.98 | 2.98 |  2.6 |  87% | OK      |
| usa/squads_42.set:98           | bazookers *       |    66 |  33 |  48 |  73% |  1.28 |    2 | 1.31 | 102% | OK      |
| usa/squads_42.set:101          | stormtrooper5 *   |   116 |  58 |  84 |  72% |  3.73 |    3 | 3.76 | 101% | OK      |
| usa/squads_43-45.set:121       | bazookers         |    66 |  33 |  48 |  73% |  1.28 | 1.28 | 1.31 | 102% | OK      |
| usa/squads_43-45.set:124       | stormtrooper5     |   116 |  58 |  84 |  72% |  3.73 | 3.73 | 3.76 | 101% | OK      |
| usa/squads_43-45.set:126       | stormtrooper_at   |   116 |  80 |  58 |  50% |  1.73 | 1.73 | 1.73 | 100% | LOW     |

Members and the model price now (pricecalc calc; share = members priced as a squad):

| card                     | members now (count 1 unless :n)                   | model now: share x mult = calc |
|--------------------------|---------------------------------------------------|--------------------------------|
| axis_minor Boys_AT_Rifle | axm_fin_at_rifle, axm_fin_at_rifleassist          | 24.8 x 1.75 = 43               |
| axis_minor pzb_at_Rifle  | axm_bul_at_rifle, axm_bul_at_rifle_assist         | 50.05 x 1.75 = 88              |
| axis_minor panzerfaust   | axm_hun_assualt_pzf:2                             | 35.8 x 1 = 36                  |
| axis_minor panzershreck  | axm_rom_bazooker, axm_rom_bazooker_assist         | 54.2 x 1.45 = 79               |
| axis_minor solothurn_31m | axm_hun_assualt_mgun, axm_hun_assualt_mgun_assist | 44.5 x 1 = 45                  |
| eng at_rifles            | at_rifle, at_rifle2                               | 22.45 x 1.75 = 39              |
| eng at_rifles            | eng_at_rifle, eng_at_rifle_assist                 | 25.45 x 1.75 = 45              |
| eng bazookers            | eng_bazooker, eng_bazooker_assist                 | 61.45 x 1.45 = 89              |
| eng stormtrooper5        | eng_sas_piat, eng_sas_piat_assist                 | 72.05 x 1.45 = 104             |
| ger at_rifles            | at_rifle, at_rifle2                               | 52.15 x 1.75 = 91              |
| ger at_rifles            | at_rifle, at_rifle2                               | 52.15 x 1.75 = 91              |
| ger at_rifles            | at_rifle, at_rifle2                               | 52.15 x 1.75 = 91              |
| ger at_rifles            | at_rifle, at_rifle2                               | 52.15 x 1.75 = 91              |
| ger bazookers            | bazooker, bazooker2                               | 63.15 x 1.45 = 92              |
| ger stormtrooper5        | sturmovik5, sturmovik5b                           | 71.6 x 1.45 = 104              |
| ger at_rifles            | ger_at_rifle, ger_at_rifleassist                  | 50.15 x 1.75 = 88              |
| ger bazookers            | ger_panzerschreck, ger_panzerschreckassist        | 63.15 x 1.45 = 92              |
| ger bazooker3            | ger_panzerfaust:2                                 | 27.9 x 1 = 28                  |
| ger stormtrooper5        | ger_pzgren_panzershreck, ger_pzgren_mp40          | 71.6 x 1.45 = 104              |
| ger2 at_rifles           | ost_at_rifle, ost_at_rifleassist                  | 50.15 x 1.75 = 88              |
| ger2 at_rifles2          | ost_at_rifle_ptrd, ost_at_rifleassist             | 50.15 x 1.75 = 88              |
| ger2 bazookers           | ost_panzerfaust:2                                 | 27.9 x 1 = 28                  |
| ger2 bazooker3           | ost_panzershreck, ost_panzershreckassist          | 63.15 x 1.45 = 92              |
| ger2 stormtroopers2      | ost_pzgren_pzfaust_g43, ost_pzgren_pzfaust_rifle  | 48.4 x 1 = 48                  |
| ger_ss at_rifles         | at_rifle, at_rifle2                               | 52.15 x 1.75 = 91              |
| ger_ss at_rifles         | at_rifle, at_rifle2                               | 52.15 x 1.75 = 91              |
| ger_ss at_rifles         | at_rifle, at_rifle2                               | 52.15 x 1.75 = 91              |
| ger_ss bazookers         | bazooker, bazooker2                               | 67.6 x 1.45 = 98               |
| ger_ss at_rifles         | ss_at_rifle, ss_at_rifleassist                    | 50.15 x 1.75 = 88              |
| ger_ss bazookers         | ss_panzershreck, ss_panzershreckassist            | 67.6 x 1.45 = 98               |
| ger_ss bazooker3         | ss_panzerfaust:2                                  | 30.9 x 1 = 31                  |
| jap at_rifles            | at_rifle, at_rifle2                               | 27.2 x 1.75 = 48               |
| jap at_rifles            | jap_at_rifle, jap_at_rifleassist                  | 27.2 x 1.75 = 48               |
| jap bazookers            | jap_type4_atassist, jap_type4_atassist            | 50.1 x 1.45 = 73               |
| jap stormtrooper5        | jap_snlf_at2, jap_snlf_atassist                   | 56.7 x 1.45 = 82               |
| jap teishin_at_rifles    | teishin_type97_atr, teishin_type97_atr_asst:3     | 57.05 x 1.75 = 100             |
| rus at_rifles            | at_rifle, at_rifle2                               | 32.25 x 1.75 = 56              |
| rus bazookers            | bazooker, bazooker2                               | 32.25 x 1.45 = 47              |
| rus at_rifles            | rus_at_rifle, rus_at_rifleassist                  | 29.25 x 1.75 x seq = 51        |
| rus at_riflesv2          | rus_at_rifle, rus_at_rifleassist                  | 29.25 x 1.75 x seq = 45        |
| rus at_riflesv3          | rus_at_rifle, rus_at_rifleassist                  | 29.25 x 1.75 x seq = 38        |
| rus at_riflesv4          | rus_at_rifle, rus_at_rifleassist                  | 29.25 x 1.75 x seq = 32        |
| rus at_riflesv5          | rus_at_rifle, rus_at_rifleassist                  | 29.25 x 1.75 x seq = 26        |
| rus bazookers            | rus_bazooker, rus_bazookerassist                  | 29.25 x 1.45 = 42              |
| rus_guard at_rifles      | guard_at_rifle, guard_at_rifleassist              | 57.45 x 1.75 = 101             |
| rus_guard bazookers      | guard_bazooker, guard_bazookerassist              | 37.95 x 1.45 = 55              |
| rus_guard bazookers_piat | guard_piat, guard_piatassist                      | 64.95 x 1.45 = 94              |
| usa bazookers            | bazooker, bazooker2                               | 33.15 x 1.45 = 48              |
| usa stormtrooper5        | sturmovik5, sturmovik5b                           | 58.15 x 1.45 = 84              |
| usa bazookers            | usa_bazooker, usa_bazookerassist                  | 33.15 x 1.45 = 48              |
| usa stormtrooper5        | usa_ranger_bazooka, usa_ranger_bazookaassist      | 58.15 x 1.45 = 84              |
| usa stormtrooper_at      | usa_ranger_recoiless                              | 40 x 1.45 = 58                 |

Summary by army (MP now as % of 1.30.10):

| army       | AT rifle teams         | launcher teams                        | panzerfaust cards          |
|------------|------------------------|---------------------------------------|----------------------------|
| axis_minor | Boys 65 LOW, PzB 87 OK | Panzerschreck 69 LOW                  | panzerfaust 69 LOW         |
| eng        | 59 / 68 LOW            | bazookers 73, SAS PIAT 73 OK          | -                          |
| ger        | 96 to 99 high          | bazookers 98 high, stormtrooper5 101  | bazooker3 45 LOW           |
|            |                        | ABOVE                                 |                            |
| ger2       | 85 OK (both)           | bazooker3 89 OK                       | bazookers 36 LOW,          |
|            |                        |                                       | stormtroopers2 38 LOW      |
| ger_ss     | 85 to 88 OK            | bazookers 95 high                     | bazooker3 45 LOW           |
| jap        | 56 LOW, Teishin 74 OK  | bazookers 89, stormtrooper5 73 OK     | -                          |
| rus        | 73 to 80 OK, v2 107    | 89 OK (41-42 list 100 high)           | -                          |
|            | ABOVE, v3-v5 new       |                                       |                            |
| rus_guard  | 82 OK                  | bazookers 73, PIAT 73 OK              | -                          |
| usa        | -                      | bazookers 73, stormtrooper5 72 OK;    | -                          |
|            |                        | stormtrooper_at 50 LOW                |                            |

"Close to squad price while 80 % of 1.30": the two aims pull apart. Every 2-man launcher team is now its squad
share x 1.45 and every AT rifle team share x 1.75, so all are 45 % / 75 % over the squad price. Against 1.30.10,
of the 43 AT rifle and launcher cards compared, 23 are OK (70 to 90 %), 10 high, 3 above and 7 low. The German
and SS teams sit at 95 to 101 % (their squad share was already high); the British, Japanese and Finnish AT rifles,
the axis Panzerschreck and the US 1-man recoilless card are under 70 %.

CP: card CP follows the new breed CP and moved a lot without any order on CP: pzb_at_Rifle 0.78 -> 2.13,
ger stormtrooper5 2.53 -> 4.05, ger_ss bazookers 2.78 -> 4.12, ger2 stormtroopers2 3.73 -> 6.06; Boys 1.94 -> 0.96,
eng at_rifles 1.94 -> 1.07, ger2 / SS 44 at_rifles 2.88 -> 2.15.

## 4. Anomalies

Cheaper than 1.30.10 by more than 35 % (MP):

| card                                  | 1.30.10 | now |   % | note                                                   |
|---------------------------------------|--------:|----:|----:|--------------------------------------------------------|
| bazookers(ger2) squads.set:72         |      78 |  28 |  36 | 2 panzerfaust men; fell 2026-12-05, not touched today  |
| stormtroopers2(ger2) squads.set:82    |     125 |  48 |  38 | 2 Panzergrenadiers with fausts; fell before today      |
| bazooker3(ger) squads_44.set:129      |      62 |  28 |  45 | 2 panzerfaust men; fell 2026-12-05                     |
| bazooker3(ger_ss) squads_44.set:123   |      69 |  31 |  45 | 2 panzerfaust men; fell before today                   |
| stormtrooper_at(usa) squads_43-45:126 |     116 |  58 |  50 | 1 man, recoilless rifle; today 80 -> 58 (single mult   |
|                                       |         |     |     | 2 -> 1.45 on a 1-man card)                             |
| at_rifles(jap) 44-45:130, 42-43:111   |      84 |  47 |  56 | gunner level 1 (at_rifles medium L1 = 20 MP)           |
| at_rifles(eng) squads_40-41:75        |      66 |  39 |  59 | Boys, low tier, gunner level 1                         |

Just inside 35 %: Boys_AT_Rifle 65 %, eng at_rifles 68 %, panzershreck(axis_minor) 69 %, panzerfaust(axis_minor) 69 %.

Other cards that fell today: the Soviet AT rifles (rus at_rifles 66 -> 51, v2-v5 to 26; 41-42 list 71 -> 56),
as the AT rifle table dropped to the AT table and the sequence keeps its steps.

More expensive than 1.30.10 (MP): stormtrooper5(ger) 103 -> 104 (squads_44:132 and squads_43:109, 101 %);
at_riflesv2(rus) 42 -> 45 (107 %: 1.30.10 buy 2 was 60 % of buy 1, now 87.5 %); bazookers(rus) 41-42 list 47 = 47.

Not following the model:
- at_rifles(jap) 47 (model 48), teishin_at_rifles(jap) 99 (model 100): the run without --game (section 1).
- jap bazookers (squads_44-45:133) has no gunner breed: both members are jap_type4_atassist, which carries the
  Type 4 launcher (class at), so the card is priced as two launcher men (25 + 25 x 1.45 = 73). Same in 1.30.10
  (squads_44-45.set:82). Check whether a gunner breed was meant.
- The ;{price} comments above the AT cards and breed rows still show the old figures (e.g. ger/squads_44.set:125
  "{rule squad} {members 63.15} {cost 63}" above cost(92)); known item 4.5.13 of the price note.
- usa stormtrooper_at: the note 4.6.3 proposal (1-man AT launcher mult 1.75 -> 70) is still open.

## Appendix: every AT breed row

row: S = soldiers.set, Y = years_soldiers.set, X = soldier.set (not read by any year list); line of the breed row
now. Values MP/CP of the define. Sides: axm = axis_minor, g2 = ger2, ss = ger_ss, rg = rus_guard. Class = class /
tier and effective level, +f = carries panzerfausts. chart now: ok = equals the model calc with the game; "-0.05/
-0.01" = that much under it; "=" = row not changed today; "no calc" = not priced (soldier.set).


| breed                                 | row    | class        | 1.30.10   | before    | now        | chart now     |
|---------------------------------------|--------|--------------|-----------|-----------|------------|---------------|
| axm/axm_bul_at_rifle                  | S:762  | atr/med L5   | 30/0.58   | 30/0.58   | 37.6/1.46  | ok            |
| axm/axm_bul_at_rifle_assist           | S:66   | smg/med L3   | 8/0.2     | 8/0.2     | 12.45/0.67 | ok            |
| axm/axm_fin_at_rifle                  | S:1685 | atr/lo L1    | 50/0.97   | 50/0.97   | 14.4/0.48  | ok            |
| axm/axm_fin_at_rifleassist            | S:1716 | smg/hi L2    | 9/0.97    | 9/0.97    | 10.4/0.48  | ok            |
| axm/axm_hun_assualt_mgun              | S:3402 | mg/lo L4     | 45/1.72   | 45/1.72   | 35.25/1.61 | ok            |
| axm/axm_hun_assualt_mgun_assist       | S:1746 | rif/lo L3    | 9/0.97    | 9/0.97    | 9.25/0.65  | ok            |
| axm/axm_hun_assualt_pzf               | S:1579 | smg/hi L4+f  | 12/0.97   | 12/0.97   | 17.9/1.05  | ok            |
| axm/axm_rom_bazooker                  | S:1377 | at/hi L3     | 45/0.68   | 45/0.68   | 45.1/0.7   | ok            |
| axm/axm_rom_bazooker_assist           | S:76   | smg/med L2   | 8/0.2     | 8/0.2     | 9.1/0.42   | ok            |
| eng/at_rifle                          | Y:253  | atr/lo L1    | absent    | 1.5/1     | 14.15/0.43 | ok            |
| eng/at_rifle2                         | Y:263  | smg/lo L2    | absent    | 1.5/1     | 8.3/0.46   | ok            |
| eng/eng_anzac_at_rifle                | S:1991 | atr/lo L1    | 33/0.97   | 33/0.97   | 14.25/0.45 | ok            |
| eng/eng_at_rifle                      | S:1981 | atr/lo L1    | 33/0.97   | 33/0.97   | 14.15/0.43 | ok            |
| eng/eng_at_rifle_assist               | S:1925 | smg/lo L3    | 11/0.97   | 11/0.97   | 11.3/0.64  | ok            |
| eng/eng_bazooker                      | S:2263 | at/hi L4     | 50/1.09   | 50/1.09   | 50.15/1.12 | ok            |
| eng/eng_bazooker_assist               | S:1927 | smg/lo L3    | 11/0.97   | 11/0.97   | 11.3/0.64  | ok            |
| eng/eng_pioneer_at                    | S:2273 | at/hi L4     | 50/1.09   | 50/1.09   | 50.25/1.14 | ok            |
| eng/eng_rifle_piat                    | S:2275 | at/hi L4     | 50/1.09   | 50/1.09   | 50.2/1.13  | ok            |
| eng/eng_sas_at_rifle                  | S:4722 | atr/lo L1    | 42/2.44   | 42/2.44   | 14.15/0.43 | ok            |
| eng/eng_sas_at_rifle_assist           | S:4429 | rif/vet L7   | absent    | 21/2.14   | 13.3/2.55  | ok            |
| eng/eng_sas_bran_assist               | S:4903 | at/hi L7     | 57.5/2.49 | 57.5/2.49 | 57.65/2.52 | ok            |
| eng/eng_sas_piat                      | S:4893 | at/hi L7     | 57.5/2.49 | 57.5/2.49 | 57.7/2.53  | ok            |
| eng/eng_sas_piat_assist               | S:4425 | smg/lo L7    | 21/2.14   | 21/2.14   | 14.35/2.51 | ok            |
| eng/sturmovik3                        | Y:543  | at/hi L7     | absent    | 1.75/1.75 | 57.65/2.52 | ok            |
| eng/sturmovik4                        | Y:553  | atr/lo L1    | absent    | 1.75/1.75 | 14.15/0.43 | ok            |
| ger/at_rifle                          | Y:613  | atr/med L5   | absent    | 1.5/1     | 37.7/1.48  | ok            |
| ger/at_rifle2                         | Y:623  | smg/med L5   | absent    | 1.5/1     | 14.45/1.53 | ok            |
| ger/bazooker                          | Y:633  | at/hi L5     | absent    | 1.5/1     | 52.7/1.58  | ok            |
| ger/bazooker2                         | Y:643  | rif/lo L5    | absent    | 1.5/1     | 10.45/1.43 | ok            |
| ger/ger_at_rifle                      | S:1695 | atr/med L5   | 50/0.97   | 50/0.97   | 37.7/1.48  | ok            |
| ger/ger_at_rifleassist                | S:1915 | smg/med L3   | 11/0.97   | 11/0.97   | 12.45/0.67 | ok            |
| ger/ger_fallschirm_pzfst_stg          | S:5210 | carb/hi L7+f | 24/3.09   | 24/3.09   | 26.25/3.14 | ok            |
| ger/ger_fusilier_pzfst                | S:3082 | rif/lo L5+f  | 15/1.54   | 15/1.54   | 12.73/1.39 | ok            |
| ger/ger_fusilier_pzfst_sa             | S:2394 | rif/hi L5+f  | 10/1.34   | 10/1.34   | 17.23/1.59 | ok            |
| ger/ger_gd_pzgren_pzfst_sa            | S:5148 | rif/hi L8+f  | 22/2.99   | 22/2.99   | 21.75/3.04 | ok            |
| ger/ger_gd_pzgren_pzfst_stg           | S:5388 | carb/hi L8+f | 26/3.64   | 26/3.64   | 28.8/3.7   | ok            |
| ger/ger_gebirgsjager_pzfst_sa         | S:4799 | rif/hi L7+f  | 21/2.49   | 21/2.49   | 21.5/2.54  | ok            |
| ger/ger_grenadier_pzfst               | S:1795 | rif/lo L4+f  | 9/0.97    | 9/0.97    | 12.46/1.01 | ok            |
| ger/ger_jager_pzfst                   | S:2404 | rif/lo L5+f  | 10/1.34   | 10/1.34   | 12.73/1.39 | ok            |
| ger/ger_panzerfaust                   | S:1815 | rif/lo L4+f  | 9/0.97    | 9/0.97    | 13.95/1.06 | ok            |
| ger/ger_panzerschreck                 | S:2600 | at/hi L5     | 37.5/1.34 | 37.5/1.34 | 52.7/1.58  | ok            |
| ger/ger_panzerschreckassist           | S:2733 | rif/lo L5    | 14/1.44   | 14/1.44   | 10.45/1.43 | ok            |
| ger/ger_pzgren_mp40                   | S:2984 | smg/med L6   | 12/1.44   | 12/1.44   | 16.4/2.01  | ok            |
| ger/ger_pzgren_panzerfaust            | S:3112 | rif/lo L4+f  | 15/1.54   | 15/1.54   | 12.48/1.01 | ok            |
| ger/ger_pzgren_panzershreck           | S:2242 | at/hi L6     | 50/1.09   | 50/1.09   | 55.2/2.04  | ok            |
| ger/ger_pzgren_pio_at                 | S:2252 | at/hi L4     | 50/1.09   | 50/1.09   | 50.2/1.13  | ok            |
| ger/ger_pzgren_smg_panzerfaust        | S:2754 | smg/med L5+f | 14/1.44   | 14/1.44   | 16.73/1.48 | ok            |
| ger/ger_pzgren_stg_panzerfaust        | S:4108 | carb/hi L5+f | 20/2.05   | 20/2.05   | 22.73/2.09 | ok            |
| ger/ger_sturmgren_sg44_pzfst          | S:3335 | carb/hi L4+f | 18/1.56   | 18/1.56   | 19.09/1.62 | ok            |
| ger/ger_volksgren_pzfst               | S:369  | rif/lo L2+f  | 7/0.25    | 7/0.25    | 8.66/0.42  | ok            |
| ger/ger_volksgren_pzfst2              | S:1479 | carb/hi L2+f | 14/0.7    | 14/0.7    | 12.74/0.74 | ok            |
| ger/ger_volkssturm_rifle_faustpatrone | S:438  | rif/lo L1+f  | 6/0.25    | 6/0.25    | 7.19/0.4   | ok            |
| ger/ger_volkssturm_rifle_panzerfaust  | S:440  | rif/lo L1+f  | 6/0.25    | 6/0.25    | 7.19/0.4   | ok            |
| ger/ger_volkssturm_smg_faustpatrone   | S:279  | smg/lo L1+f  | 5/0.2     | 5/0.2     | 7.19/0.4   | ok            |
| ger/ger_volkssturm_smg_panzerfaust    | S:289  | carb/lo L1+f | 5/0.2     | 5/0.2     | 10.25/0.4  | ok            |
| ger/skg_at                            | S:2253 | at/hi L4     | absent    | 50/1.09   | 50.2/1.13  | ok            |
| ger/sturmovik5                        | Y:1141 | at/hi L6     | absent    | 1.25/1.25 | 55.2/2.04  | ok            |
| ger/sturmovik5b                       | Y:1151 | smg/med L6   | absent    | 1.25/1.25 | 16.4/2.01  | ok            |
| g2/ost_at_rifle                       | S:3020 | atr/med L5   | 55/1.44   | 55/1.44   | 37.7/1.48  | ok            |
| g2/ost_at_rifle_ptrd                  | S:3022 | atr/med L5   | 55/1.44   | 55/1.44   | 37.7/1.48  | ok            |
| g2/ost_at_rifleassist                 | S:2795 | smg/med L3   | 14/1.44   | 14/1.44   | 12.45/0.67 | ok            |
| g2/ost_fallschirm_pzfst_fg            | S:5499 | ar/hi L10+f  | 30/4.81   | 30/4.81   | 52.89/5.82 | ok            |
| g2/ost_jager_pzfst                    | S:3445 | rif/vet L6+f | 11/1.73   | 11/1.73   | 13.16/2.05 | ok            |
| g2/ost_panzerfaust                    | S:3384 | rif/lo L4+f  | 9/1.61    | 9/1.61    | 13.95/1.06 | ok            |
| g2/ost_panzershreck                   | S:2604 | at/hi L5     | 37.5/1.34 | 37.5/1.34 | 52.7/1.58  | ok            |
| g2/ost_panzershreckassist             | S:2799 | rif/lo L5    | 14/1.44   | 14/1.44   | 10.45/1.43 | ok            |
| g2/ost_pzgren_g43_pzfaust             | S:5130 | rif/hi L8+f  | 55/2.97   | 55/2.97   | 19.98/3.06 | ok            |
| g2/ost_pzgren_pzfaust_g43             | S:3875 | rif/hi L8+f  | 18/2      | 18/2      | 26.7/3.03  | ok            |
| g2/ost_pzgren_pzfaust_rifle           | S:6445 | rif/vet L8+f | 20/1.73   | 20/1.73   | 21.7/3.03  | ok            |
| g2/ost_pzgren_sg44_pzfuast            | S:6414 | carb/hi L8+f | 26/1.93   | 26/1.93   | 27.29/3.71 | ok            |
| g2/ost_pzgren_smg_pzfaust             | S:6455 | smg/med L8+f | 20/1.73   | 20/1.73   | 20.98/3.04 | ok            |
| g2/ost_recon_pzfst                    | S:1107 | rif/lo L3+f  | 8/0.6     | 8/0.6     | 9.89/0.64  | ok            |
| g2/ost_rifle_pzfst                    | S:6370 | rif/vet L5+f | 26/1.93   | 26/1.93   | 12.16/1.59 | ok            |
| ss/at_rifle                           | Y:1166 | atr/med L5   | absent    | 1.5/1     | 37.7/1.48  | ok            |
| ss/at_rifle2                          | Y:1167 | smg/med L5   | absent    | 1.5/1     | 14.45/1.53 | ok            |
| ss/bazooker                           | Y:1177 | at/hi L6     | absent    | 1.5/1     | 55.2/2.04  | ok            |
| ss/bazooker2                          | Y:1187 | rif/vet L6   | absent    | 1.5/1     | 12.4/2.08  | ok            |
| ss/dr_pzgren_pzfst                    | S:6985 | rif/vet L7+f | 15/1      | 15/1      | 17.05/2.55 | ok            |
| ss/dr_pzgren_pzfst60_sa               | S:7007 | rif/hi L7+f  | 15/1      | 15/1      | 20.3/2.55  | ok            |
| ss/dr_pzgren_pzfst_stg                | S:6996 | carb/hi L7+f | 15/1      | 15/1      | 28.1/3.16  | ok            |
| ss/grenadier_pzfst                    | Y:1226 | rif/lo L5+f  | absent    | 1.25/1.25 | 11.15/1.38 | ok            |
| ss/lssah_pzgren_at                    | Y:1289 | at/hi L8     | absent    | 1.75/1.75 | 60.2/3.03  | ok            |
| ss/ss_at_rifle                        | S:3018 | atr/med L5   | 55/1.44   | 55/1.44   | 37.7/1.48  | ok            |
| ss/ss_at_rifleassist                  | S:2766 | smg/med L3   | 14/1.44   | 14/1.44   | 12.45/0.67 | ok            |
| ss/ss_fallschirm_pzfst_stg            | X:1093 | ?            | 20/0.6    | 45/3.09   | 45/3.09    | = no calc     |
| ss/ss_gebirgs_pzfst                   | S:2437 | rif/lo L5+f  | 10/1.34   | 10/1.34   | 12.7/1.38  | ok            |
| ss/ss_gebirgs_pzfst_ber               | S:6215 | smg/hi L5+f  | 15/1.34   | 15/1.34   | 17.35/1.51 | ok            |
| ss/ss_grenadier_pzfst                 | S:2451 | rif/lo L5+f  | 10/1.34   | 10/1.34   | 11.15/1.38 | ok            |
| ss/ss_lssah_pzgren_at                 | S:4932 | at/hi L8     | 45/2.55   | 45/2.55   | 60.2/3.03  | ok            |
| ss/ss_lssah_pzgren_pzfst              | S:6330 | rif/hi L8+f  | 22/2.55   | 22/2.55   | 23.05/3.05 | ok            |
| ss/ss_lssah_pzgren_pzfst60_sa         | S:6320 | rif/hi L8+f  | 22/2.55   | 22/2.55   | 21.8/3.05  | ok            |
| ss/ss_lssah_pzgren_pzfst_stg          | S:5418 | carb/hi L8+f | 26/3.64   | 26/3.64   | 30.1/3.71  | ok            |
| ss/ss_panzerfaust                     | S:3382 | rif/lo L5+f  | 9/1.61    | 9/1.61    | 15.45/1.43 | ok            |
| ss/ss_panzershreck                    | S:2602 | at/hi L6     | 37.5/1.34 | 37.5/1.34 | 55.2/2.04  | ok            |
| ss/ss_panzershreckassist              | S:2791 | rif/vet L6   | 14/1.44   | 14/1.44   | 12.4/2.08  | ok            |
| ss/ss_pzgren_pzfst                    | S:2457 | rif/lo L5+f  | 10/1.34   | 10/1.34   | 12.7/1.38  | ok            |
| ss/ss_pzgren_pzfst_sa                 | S:3142 | rif/hi L5+f  | 15/1.54   | 15/1.54   | 17.25/1.59 | ok            |
| ss/ss_pzgren_sl_asst_pzfst            | S:6264 | rif/lo L5+f  | 10/1.54   | 10/1.54   | 13.95/1.38 | ok            |
| ss/ss_sturmgren_stg_pzf               | S:4182 | carb/hi L5+f | 20/2.05   | 20/2.05   | 22.71/2.09 | ok            |
| ss/ss_sturmpio_at                     | S:3257 | at/hi L4     | 35/1.56   | 35/1.56   | 50.2/1.13  | ok            |
| ss/ss_tk_pzgren_pzfst                 | S:4323 | rif/vet L7+f | 12/2.14   | 12/2.14   | 17.05/2.55 | ok            |
| ss/ss_tk_pzgren_pzfst60_sa            | S:4809 | rif/hi L7+f  | 21/2.49   | 21/2.49   | 20.3/2.55  | ok            |
| ss/ss_tk_pzgren_pzfst_stg             | S:5252 | carb/hi L7+f | 24/3.09   | 24/3.09   | 28.1/3.16  | ok            |
| ss/ssvt_pzfst                         | Y:1388 | rif/lo L2+f  | absent    | 0.5/0.5   | 9.7/0.44   | ok            |
| jap/at_rifle                          | Y:1511 | atr/med L1   | absent    | 1.5/1     | 20/0.4     | -0.05/-0.01   |
| jap/at_rifle2                         | Y:1521 | smg/lo L1    | absent    | 1.5/1     | 7.1/0.42   | -0.05/-0.01   |
| jap/bazooker3                         | S:7560 | rgr/med L3   | absent    | 20.1/0.6  | 20.1/0.6   | = ok          |
| jap/elite_ig4                         | Y:1574 | at/med L5    | absent    | 1.25/1.25 | 37.6/1.36  | -0.05/-0.01   |
| jap/elite_ig4_type2                   | S:2952 | at/med L5    | 15/1.44   | 15/1.44   | 37.6/1.36  | -0.05/-0.01   |
| jap/jap__type99_at                    | X:1199 | ?            | 8/0.6     | 8/0.6     | 8/0.6      | = no calc     |
| jap/jap_at_rifle                      | S:896  | atr/med L1   | 45/0.58   | 45/0.58   | 20/0.4     | -0.05/-0.01   |
| jap/jap_at_rifleassist                | S:936  | smg/lo L1    | 10/0.58   | 10/0.58   | 7.1/0.42   | -0.05/-0.01   |
| jap/jap_kanoeshidan_at                | S:2614 | at/med L5    | 37.5/1.34 | 37.5/1.34 | 37.6/1.36  | -0.05/-0.01   |
| jap/jap_snlf_at                       | S:6022 | at/med L7    | 57.5/2.14 | 57.5/2.14 | 42.6/2.16  | ok            |
| jap/jap_snlf_at2                      | S:4441 | at/med L7    | 42.5/2.14 | 42.5/2.14 | 42.5/2.14  | = -0.05/-0.01 |
| jap/jap_snlf_atassist                 | S:4696 | smg/lo L7    | 14/2.44   | 14/2.44   | 14.1/2.46  | -0.05/-0.01   |
| jap/jap_type4_atassist                | S:1000 | at/med L2    | 10/0.58   | 10/0.58   | 25/0.4     | -0.05/-0.01   |
| jap/sturmovik3                        | Y:1795 | at/med L7    | absent    | 1.75/1.75 | 42.6/2.16  | ok            |
| jap/teishin_type97_atr                | S:3235 | atr/med L1   | 52.5/1.54 | 52.5/1.54 | 20.1/0.42  | -0.05/-0.01   |
| jap/teishin_type97_atr_asst           | S:2579 | rif/vet L6   | 10/1.34   | 10/1.34   | 12.2/2.04  | -0.10/-0.02   |
| rus/at_rifle                          | Y:1846 | atr/med L1   | absent    | 1.5/1     | 20.05/0.41 | ok            |
| rus/at_rifle2                         | Y:1856 | smg/med L3   | absent    | 1.5/1     | 12.2/0.62  | ok            |
| rus/bazooker                          | Y:1866 | at/lo L3     | absent    | 1.5/1     | 20.05/0.61 | ok            |
| rus/bazooker2                         | Y:1876 | smg/med L3   | absent    | 1.5/1     | 12.2/0.62  | ok            |
| rus/rus_at_rifle                      | S:906  | atr/med L1   | 45/0.58   | 45/0.58   | 20.05/0.41 | ok            |
| rus/rus_at_rifle_ptrs                 | S:916  | atr/hi L3    | absent    | 45/0.58   | 45.05/0.59 | ok            |
| rus/rus_at_rifle_vet3                 | S:926  | atr/med L3   | absent    | 45/0.58   | 30.05/0.59 | ok            |
| rus/rus_at_rifleassist                | S:790  | smg/med L2   | 11/0.58   | 11/0.58   | 9.2/0.44   | ok            |
| rus/rus_bazooker                      | S:1355 | at/lo L3     | 20/0.6    | 20/0.6    | 20.05/0.61 | ok            |
| rus/rus_bazookerassist                | S:792  | smg/med L2   | 11/0.58   | 11/0.58   | 9.2/0.44   | ok            |
| rus/rus_partisan_at                   | S:426  | rif/lo L1+f  | 7/0.25    | 7/0.25    | 7.76/0.4   | ok            |
| rus/rus_tank_rider_pzf60              | S:1650 | smg/med L4+f | absent    | 12/0.97   | 13.21/1.01 | ok            |
| rg/guard_at_rifle                     | S:3072 | atr/hi L3    | 70/1.44   | 70/1.44   | 45.15/0.61 | ok            |
| rg/guard_at_rifleassist               | S:1654 | smg/med L4   | 12/0.97   | 12/0.97   | 12.3/1.03  | ok            |
| rg/guard_bazooker                     | S:2643 | at/lo L5     | 25.5/1.34 | 25.5/1.34 | 25.65/1.37 | ok            |
| rg/guard_bazookerassist               | S:3006 | smg/med L4   | 12/1.44   | 12/1.44   | 12.3/1.03  | ok            |
| rg/guard_piat                         | S:3225 | at/hi L5     | 52.5/1.54 | 52.5/1.54 | 52.65/1.57 | ok            |
| rg/guard_piatassist                   | S:3008 | smg/med L4   | 12/1.44   | 12/1.44   | 12.3/1.03  | ok            |
| usa/bazooker                          | Y:2111 | at/lo L3     | absent    | 1.5/1     | 20/0.6     | ok            |
| usa/bazooker2                         | Y:2121 | rif/hi L3    | absent    | 1.5/1     | 13.15/0.71 | ok            |
| usa/paramarine_boys                   | Y:2328 | atr/lo L1    | absent    | 1.5/1.5   | 14.15/0.43 | ok            |
| usa/paramarine_boys_asst              | Y:2329 | rif/hi L6    | absent    | 1.5/1.5   | 16.23/2.05 | ok            |
| usa/sturmovik5                        | Y:2426 | at/med L6    | absent    | 1.5/1.5   | 40/1.73    | ok            |
| usa/sturmovik5b                       | Y:2436 | carb/lo L6   | absent    | 1.5/1.5   | 18.15/2.03 | ok            |
| usa/usa_bazooker                      | S:1357 | at/lo L3     | 20/0.6    | 20/0.6    | 20/0.6     | = ok          |
| usa/usa_bazookerassist                | S:1419 | rif/hi L3    | 12/0.68   | 12/0.68   | 13.15/0.71 | ok            |
| usa/usa_elite_101st_para4             | S:5796 | at/med L7    | 43/2.49   | 43/2.49   | 42.65/2.17 | ok            |
| usa/usa_engineer_at                   | S:2157 | at/lo L3     | 23/0.97   | 23/0.97   | 20/0.6     | ok            |
| usa/usa_paramarine_boys               | S:3830 | atr/lo L1    | 39/1.93   | 39/1.93   | 14.15/0.43 | ok            |
| usa/usa_paramarine_boys_asst          | S:3960 | rif/hi L6    | absent    | 18/2      | 16.23/2.05 | ok            |
| usa/usa_ranger_bazooka                | S:3546 | at/med L6    | 40/1.73   | 40/1.73   | 40/1.73    | = ok          |
| usa/usa_ranger_bazookaassist          | S:3972 | carb/lo L6   | 18/2      | 18/2      | 18.15/2.03 | ok            |
| usa/usa_ranger_recoiless              | S:3548 | at/med L6    | 40/1.73   | 40/1.73   | 40/1.73    | = ok          |
| usa/usa_rifle_at                      | S:1359 | at/lo L3     | 20/0.6    | 20/0.6    | 20/0.6     | = ok          |

## Japanese grenade fault fixed 2026-12-11

The flag of section 1 is fixed. Re-run: pricecalc calc --game <game install> --rules robz.rules.inc on the loose
tree; every Japanese breed row and buy card whose model result differed from the written value was rewritten
(formula results only; card cost(N) = round of the model total). The grenade fault reached further than the 12 AT
rows of section 1: every Japanese breed carrying the Type 3 AT grenade (grenade type3at_a, the only item priced
differently with --game) was 0.05 MP per grenade and 0.01 to 0.02 CP low.
72 breed rows (47 soldiers.set, 25 years_soldiers.set) and 14 cards changed; no other army differs with --game
(the 95 kept capture weight rows of tank crew, vehicle crew and miners differ in cw only, as before, not touched).
CP, cooldowns, multipliers and sequences of the cards were not edited; card CP follows the breed rows (sum of member
CP), so cards holding a changed breed gain a little CP (0.01 to 0.02 per such man). Each changed row and card line
has a comment "2026-12-11 base game item now counted in the price run (old value ...)"; new defines (level_629 to
level_651, <name>_m<k>) carry a header line. Backups: backups/pricefix. After: 0 Japanese differences, sdllint 0
findings on the 4 files. Not run in the game [T].

S = soldiers.set, Y = years_soldiers.set (line numbers before the fix). MP / CP of one man.

| breed row                               | file   | old define   | old MP/CP  | new define   | new MP/CP  |
|-----------------------------------------|--------|--------------|------------|--------------|------------|
| jap/jap_at_rifle                        | S:896  | level_254    | 20/0.4     | level_629    | 20.05/0.41 |
| jap/jap_at_rifleassist                  | S:936  | level_221    | 7.1/0.42   | level_630    | 7.15/0.43  |
| jap/jap_smg                             | S:946  | level_258    | 11.11/0.6  | level_631    | 11.16/0.61 |
| jap/jap_smg2                            | S:956  | level_259    | 11.15/0.61 | level_632    | 11.2/0.62  |
| jap/jap_smg2b                           | S:958  | level_258    | 11.11/0.6  | level_631    | 11.16/0.61 |
| jap/jap_smg3                            | S:968  | level_260    | 12.15/0.61 | level_252    | 12.2/0.62  |
| jap/jap_smgb                            | S:970  | level_258    | 11.11/0.6  | level_631    | 11.16/0.61 |
| jap/jap_squadleader                     | S:980  | level_261    | 11.2/1.01  | level_633    | 11.3/1.03  |
| jap/jap_squadleader2                    | S:990  | level_262    | 11.25/1.02 | level_633    | 11.3/1.03  |
| jap/jap_type4_atassist                  | S:1000 | level_263    | 25/0.4     | level_634    | 25.05/0.41 |
| jap/jap_flamerassist                    | S:1119 | level_224    | 8.1/0.42   | level_266    | 8.15/0.43  |
| jap/elite_ig2_scoped                    | S:2144 | level_348    | 50.1/2.25  | level_635    | 50.15/2.26 |
| jap/jap_kanoe_shidan_type38             | S:2480 | level_277    | 10.2/1.38  | level_636    | 10.3/1.4   |
| jap/jap_kanoeshidan_type38rifle         | S:2482 | level_277    | 10.2/1.38  | level_636    | 10.3/1.4   |
| jap/jap_kanoeshidan_type99rifle         | S:2484 | level_277    | 10.2/1.38  | level_636    | 10.3/1.4   |
| jap/jap_kanoeshidan_rifle_apminer       | S:2486 | level_277    | 10.2/1.38  | level_636    | 10.3/1.4   |
| jap/elite_ig1_ammo                      | S:2530 | level_277    | 10.2/1.38  | level_636    | 10.3/1.4   |
| jap/elite_ig1h_ammo                     | S:2540 | level_373    | 14.7/1.58  | level_637    | 14.8/1.6   |
| jap/elite_ig1h_asst                     | S:2542 | level_373    | 14.7/1.58  | level_637    | 14.8/1.6   |
| jap/elite_ig1h                          | S:2544 | level_373    | 14.7/1.58  | level_637    | 14.8/1.6   |
| jap/ki_at_grenade                       | S:2554 | level_374    | 10.1/1.36  | level_638    | 10.15/1.37 |
| jap/teishin_type97_atr_asst             | S:2579 | level_376    | 12.2/2.04  | level_639    | 12.3/2.06  |
| jap/jap_kanoeshidan_at                  | S:2614 | level_378    | 37.6/1.36  | level_640    | 37.65/1.37 |
| jap/elite_ig3b_type2                    | S:2950 | level_402    | 14.25/1.49 | level_641    | 14.35/1.51 |
| jap/elite_ig4_type2                     | S:2952 | level_378    | 37.6/1.36  | level_640    | 37.65/1.37 |
| jap/jap_kanoeshidan_type100_44          | S:3004 | level_406    | 12.25/1.49 | level_642    | 12.35/1.51 |
| jap/teishin_type97_atr                  | S:3235 | level_420    | 20.1/0.42  | level_643    | 20.15/0.43 |
| jap/jap_elite_takasago_rifle            | S:3448 | level_376    | 12.2/2.04  | level_644    | 12.25/2.05 |
| jap/jap_elite_takasago_rifle2           | S:3450 | level_376    | 12.2/2.04  | level_644    | 12.25/2.05 |
| jap/elite_takasago_mgun_ammo            | S:3476 | level_376    | 12.2/2.04  | level_644    | 12.25/2.05 |
| jap/elite_takasago_mgun_asst            | S:3478 | level_376    | 12.2/2.04  | level_644    | 12.25/2.05 |
| jap/jap_elite_takasago_smg2             | S:3683 | level_451    | 13.25/1.98 | level_645    | 13.35/2    |
| jap/jap_kanoeshidan_mg                  | S:4227 | level_490    | 40.1/2.07  | level_646    | 40.15/2.08 |
| jap/jap_snlf_mg_asst                    | S:4336 | level_473    | 12.1/2.02  | level_435    | 12.15/2.03 |
| jap/jap_teishin_type2rifle              | S:4347 | level_499    | 13.15/2.52 | level_647    | 13.2/2.53  |
| jap/jap_teishin_type2rifle_apminer      | S:4349 | level_499    | 13.15/2.52 | level_647    | 13.2/2.53  |
| jap/elite_mgun_ammo                     | S:4371 | level_499    | 13.15/2.52 | level_647    | 13.2/2.53  |
| jap/elite_mgun_asst                     | S:4373 | level_499    | 13.15/2.52 | level_647    | 13.2/2.53  |
| jap/ki_sl                               | S:4385 | level_376    | 12.2/2.04  | level_644    | 12.25/2.05 |
| jap/jap_snlf_at2                        | S:4441 | level_99     | 42.5/2.14  | level_648    | 42.55/2.15 |
| jap/jap_snlf_atassist                   | S:4696 | level_520    | 14.1/2.46  | level_649    | 14.15/2.47 |
| jap/jap_snlf_type100_44                 | S:4706 | level_521    | 14.2/2.48  | level_650    | 14.3/2.5   |
| jap/jap_elite_takasago_lmg              | S:4980 | level_541    | 42.6/2.58  | level_651    | 42.65/2.59 |
| jap/jap_teishin_mg                      | S:5948 | level_556    | 45.1/3.11  | level_563    | 45.15/3.12 |
| jap/jap_snlf_mg_type99                  | S:5950 | level_556    | 45.1/3.11  | level_563    | 45.15/3.12 |
| jap/jap_teishin_type100_44_apminer      | S:5970 | level_588    | 14.15/2.47 | level_521    | 14.2/2.48  |
| jap/jap_snlf_rifle_type99               | S:5997 | level_493    | 13.1/2.51  | level_499    | 13.15/2.52 |
| jap/at_rifle                            | Y:1511 | at_rifle_m5  | 20/0.4     | at_rifle_m9  | 20.05/0.41 |
| jap/at_rifle2                           | Y:1521 | at_rifle_m6  | 7.1/0.42   | at_rifle_m10 | 7.15/0.43  |
| jap/elite                               | Y:1542 | vet_7_m37    | 13.15/2.52 | vet_7_m44    | 13.2/2.53  |
| jap/elite_ig1                           | Y:1543 | vet_5_m17    | 10.2/1.38  | vet_5_m35    | 10.3/1.4   |
| jap/elite_ig1b                          | Y:1544 | vet_5_m17    | 10.2/1.38  | vet_5_m35    | 10.3/1.4   |
| jap/elite_ig2                           | Y:1554 | vet_5_m27    | 40.1/2.07  | vet_5_m36    | 40.15/2.08 |
| jap/elite_ig3                           | Y:1564 | vet_5_m28    | 12.25/1.49 | vet_5_m37    | 12.35/1.51 |
| jap/elite_ig4                           | Y:1574 | vet_5_m29    | 37.6/1.36  | vet_5_m38    | 37.65/1.37 |
| jap/elite_takasago_lmg                  | Y:1584 | vet_6_m16    | 42.6/2.58  | vet_6_m33    | 42.65/2.59 |
| jap/elite_takasago_rifle                | Y:1594 | vet_6_m17    | 12.2/2.04  | vet_6_m34    | 12.25/2.05 |
| jap/elite_takasago_rifle2               | Y:1595 | vet_6_m17    | 12.2/2.04  | vet_6_m34    | 12.25/2.05 |
| jap/elite_takasago_smg                  | Y:1605 | vet_6_m18    | 13.25/1.98 | vet_6_m35    | 13.35/2    |
| jap/elite2                              | Y:1606 | vet_7_m37    | 13.15/2.52 | vet_7_m44    | 13.2/2.53  |
| jap/elite3                              | Y:1616 | vet_7_m38    | 45.1/3.11  | vet_7_m45    | 45.15/3.12 |
| jap/elite4                              | Y:1626 | vet_7_m39    | 14.15/2.47 | vet_7_m46    | 14.2/2.48  |
| jap/flamer2                             | Y:1646 | flamer_m6    | 8.1/0.42   | flamer_m9    | 8.15/0.43  |
| jap/smg                                 | Y:1723 | vet_3_m7     | 11.11/0.6  | vet_3_m17    | 11.16/0.61 |
| jap/smg2                                | Y:1733 | vet_2_m7     | 8.11/0.42  | vet_2_m12    | 8.16/0.43  |
| jap/smg3                                | Y:1743 | vet_2_m8     | 9.15/0.43  | vet_2_m13    | 9.2/0.44   |
| jap/squadleader                         | Y:1764 | vet_4_m11    | 11.2/1.01  | vet_4_m20    | 11.3/1.03  |
| jap/squadleader2                        | Y:1774 | vet_3_m8     | 11.25/0.63 | vet_3_m18    | 11.3/0.64  |
| jap/sturmovik                           | Y:1784 | vet_7_m40    | 14.2/2.48  | vet_7_m47    | 14.3/2.5   |
| jap/sturmovik2                          | Y:1785 | vet_7_m38    | 45.1/3.11  | vet_7_m45    | 45.15/3.12 |
| jap/sturmovik4                          | Y:1805 | vet_7_m42    | 13.1/2.51  | vet_7_m37    | 13.15/2.52 |
| jap/sturmovik6b                         | Y:1816 | vet_7_m43    | 13.2/2.53  | vet_7_m48    | 13.25/2.54 |

| card                     | file:line                | old cost | new cost |
|--------------------------|--------------------------|---------:|---------:|
| elites_ig_42(jap)        | jap/squads_42-43.set:47  |      244 |      246 |
| elites_42_takasago(jap)  | jap/squads_42-43.set:52  |      249 |      250 |
| elites_42(jap)           | jap/squads_42-43.set:55  |      265 |      266 |
| elites_42_drop(jap)      | jap/squads_42-43.set:57  |      318 |      319 |
| stormtroopers_42(jap)    | jap/squads_42-43.set:62  |      295 |      296 |
| at_rifles(jap)           | jap/squads_42-43.set:111 |       47 |       48 |
| elites_ig(jap)           | jap/squads_44-45.set:56  |      244 |      246 |
| elites_takasago(jap)     | jap/squads_44-45.set:61  |      249 |      250 |
| elites(jap)              | jap/squads_44-45.set:64  |      268 |      269 |
| elites_drop(jap)         | jap/squads_44-45.set:67  |      323 |      324 |
| stormtroopers(jap)       | jap/squads_44-45.set:74  |      267 |      268 |
| at_rifles(jap)           | jap/squads_44-45.set:130 |       47 |       48 |
| teishin_at_rifles(jap)   | jap/squads_44-45.set:139 |       99 |      100 |
| stormtrooper6(jap)       | jap/squads_44-45.set:158 |       81 |       82 |

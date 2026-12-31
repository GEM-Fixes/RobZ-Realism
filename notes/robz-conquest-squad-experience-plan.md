# Conquest: More Experience Difference Between Squads, More Kinds Of Squad

Status: BUILT on 2026-12-31 with researched values (tests/conquest/variety.py, CHANGES.md 2026-12-30 and 31). The text below is the plan
of 2026-12-30 and its figures are those from before the build. Nothing here was played in the game.
Picture: robz-conquest-squad-experience-plan.png (same folder).
Measured on: main, commit 5c794d50a, mod 1.31.0.

Marks used below:
- [M] measured in the mod files or read in the engine source.
- [C] calculated by a simulation of this plan on those files.
- [I] inferred, or general history without a source checked for this plan.
- [T] needs a test in the game.

## 0. In Short

- Today most squads of a formation have nearly the same skill: in 419 of 642 entries (65 %) the weakest and the
  strongest squad are at most one level apart. [M]
- Proposal: split the company blocks into platoons with their own skill. The usual gap grows from 1 level to 3 or 4;
  the average squad stays almost the same (4.13 to 4.25). [C]
- Add 41 existing RobZ squads to 91 entries where history supports it (some are in use elsewhere already), for example Das Reich squads in the
  2nd SS Panzer Division, which today fights with the plain SS squad. [C]
- Data only. No engine change. No new squad, picture or name has to be invented.

Which meaning of "inter squad experience" is planned:

| Reading | Meaning                                         | Decision                                              |
|---------|-------------------------------------------------|-------------------------------------------------------|
| A       | Squad against squad                             | Planned. Fits the owner's words of 2026-12-30: "Its   |
|         |                                                 | the squads as a whole that should be distributed".    |
| B       | Gunner against rifleman inside one squad        | Not planned. The same message asks for a uniform      |
|         |                                                 | squad with the leader one higher.                     |

An "entry" is one formation in one year and one set of sectors. "Skill" is the starting weapon skill with the start
rank included, as on the unit sheets (Veteran from 5, Elite from 7, Ace from 9).

## 1. How It Works Today

### 1.1 Where the skill comes from [M]

| Step                                                         | Where                                                     |
|--------------------------------------------------------------|-----------------------------------------------------------|
| Each formation has a profile (share of men per skill)        | tests/conquest/experience.json, "profiles" and "settings" |
| The profile moves the squad up or down from its RobZ card,   | tests/conquest/balance.py:222                             |
| by 2 levels at most                                          | (average level 4.7 = no move, balance.py:19)              |
| Names are kept: Veteran 5, Elite 7, Ace 9                    | tests/conquest/balance.py:11 and :223                     |
| All men of the squad get this skill, the leader one more     | tests/conquest/balance.py:226                             |
| The formation buys the finished cards                        | as64/resource/set/multiplayer/conquest/battalions.set     |

Why the squads are alike:
- One line of the list is a whole company (often 9 or 12 squads), and a line has one card, so one skill.
  Example: battalions.set:3969, nine squads "pzgrens_43_cq(ger_ss)".
- 390 of 642 entries use the neutral profile A. Nearly all of them are marked "Roster": no evidence was looked up.

### 1.2 How experience grows [M]

- A man who survives keeps his score and rank for the next battle (engine: ConquestMatch.cpp:1606, rule VETERANS).
  Ranks 1, 3 and 5 each add 1 skill (resource/set/ability/veterancy.set:1-59).
- A dead man is replaced by the breed in the tag "cqr<place>_..." of the card (ConquestMatch.cpp:1564-1579).
  balance.py:326-339 writes this tag only for men above the lowest skill of the card. In a uniform squad this is
  the leader only. So riflemen who join an Elite squad arrive as Elite, and heavy losses never cost quality.

### 1.3 Skill by role today [M]

Weighted by the number of units. "RobZ card" is the skill of the same squad in the normal buy menu.

| Role                | RobZ card | Conquest now | Difference inside the squad |
|---------------------|-----------|--------------|-----------------------------|
| Rifle               | 3.7       | 3.7          | leader +1                   |
| Assault             | 4.9       | 5.5          | leader +1                   |
| Engineer            | 3.1       | 3.5          | leader +1                   |
| Infantry anti-tank  | 4.0       | 4.0          | small teams                 |
| Sniper              | 5.2       | 6.6          | single men or pairs         |

Rifle and assault are counted in the named formations. The other three rows include every Conquest list.
Figures for gun and vehicle crews are not given: they use other skills and are not part of this plan.

### 1.4 Kinds of squad today [M]

- 345 of 642 entries (54 %) use one kind of rifle or assault squad for all companies.
- Every army has unused squads. The table in appendix B gives the numbers by army and year.
- Not real variations: Soviet riflemansv2 to v5, smgsv2 to v5, riflemans_riflev2 to v5 and the Japanese _2, _3 and
  x2 to x4 cards. They hold the same men at a lower price. Do not count or use them as variety.

## 2. Proposal

### 2.1 Experience: platoons with their own skill

Each company block of 6 or more squads becomes two lines: two platoons (core) and one platoon (small). Where a company
already has two or more kinds of squad, each line gets its own skill and is split only where
appendix A adds a platoon. The numbers are levels
above or below the average of the formation, in the order 1st, 2nd, 3rd company.

| Formation group         | Entries | Core       | One platoon | Historical reason [I]                                  |
|-------------------------|---------|------------|-------------|--------------------------------------------------------|
| Green and garrison      | 53      | 0, -1, +1  | 0, -1, +2   | Mostly untrained men, a small cadre of old soldiers    |
| Worn and rebuilt        | 36      | -1, 0, -1  | +2, 0, +2   | Many replacements around a few experienced platoons    |
| Trained line infantry   | 415     | 0, +1, -1  | -2, +2, 0   | One good and one weak company, one replacement platoon |
| Experienced and elite   | 138     | 0, +1, 0   | -2, +1, -1  | High standard, but losses are filled with new men      |

Limits: at most 3 levels from the RobZ card (2 today). Skill 1 only in green formations or where it is 1 today. Skill 9
only where the card is an Ace or 9 today. The names Veteran, Elite and Ace stay as lower limits, Guards count as
Veteran. The leader stays one higher.

Groups by profile letter: green I, G, C; worn R, W; line A, T and formations without a setting; elite all others.

Result by group [C]:

Average over the entries, each time now -> plan.

| Formation group         | Weakest squad | Average squad | Strongest squad |
|-------------------------|---------------|---------------|-----------------|
| Green and garrison      | 2.1 -> 1.8    | 3.0 -> 3.2    | 4.1 -> 5.1      |
| Worn and rebuilt        | 3.8 -> 3.4    | 4.5 -> 4.5    | 5.4 -> 6.3      |
| Trained line infantry   | 3.0 -> 2.4    | 3.6 -> 3.8    | 4.2 -> 5.4      |
| Experienced and elite   | 5.5 -> 4.2    | 6.1 -> 6.0    | 6.9 -> 7.1      |

Result by role [C]:

| Role            | Average now -> plan | Skill 6 or more, now -> plan | Comment                                    |
|-----------------|---------------------|------------------------------|--------------------------------------------|
| Rifle           | 3.7 -> 3.9          | 12 % -> 16 %                 | Skill 3 falls from 30 % to 23 % of squads  |
| Assault         | 5.5 -> 5.5          | 51 % -> 53 %                 | Weak assault squads appear too             |
| Engineer        | 3.5 -> 3.5          | no change                    | 2 or 3 squads: too few to split            |
| Infantry AT     | 4.0 -> 4.0          | no change                    | Already differs between companies          |
| Sniper          | 6.6 -> 6.6          | no change                    | Chosen men                                 |

Example, 2nd Panzer Division 1944: 27 squads with skill 5 become 6 x 5, 3 x 3, 6 x 6, 3 x 7, 6 x 4, 3 x 5. The average stays 5.

### 2.2 Kinds of squad

All squads exist in RobZ. "Company" replaces the third company, "platoon" one platoon, "all" every company.
The placement is [I] unless a step 0 source confirms it. The full list with card names is in appendix A.

| Army            | Variation                                             | Where                                                |
|-----------------|-------------------------------------------------------|------------------------------------------------------|
| Waffen-SS       | Das Reich squads (all)                                | 2nd SS Panzer 1943 to 1944-45; platoons at Rzhev     |
| Waffen-SS       | Reserve Squad (company)                               | 10th and 17th SS 1944                                |
| Waffen-SS       | Sturmgrenadiers (platoon)                             | 1st, 3rd SS 1944; 9th, 12th SS 1944-45               |
| Ostfront (ger2) | Panzergrenadiers (company), Sturmjaeger (platoon)     | 10th, 16th, 116th; Sturmjaeger also 5th Jaeger       |
| Ostfront (ger2) | Volksgrenadiers (all), Paratroopers (platoons)        | 12th Volksgrenadier 1945, 9th Parachute 1945         |
| Germany         | Eastern Battalion (company), Fusiliers (platoon)      | 716th Static; 352nd and 89th Infantry, 1944          |
| Germany         | Luftwaffe Field squad, Volkssturm (platoon)           | Group Stahel 1942; Frankfurt and Reichswald 1945     |
| Japan           | Takasago, Tank Fighters, Infiltration (platoon)       | New Guinea 1943; Burma 1944; Okinawa 1945            |
| Soviet Union    | Greatcoat rifles (company), Black Sea Marines         | Stalingrad 1942; Novorossiysk and Eltigen 1943       |
| Soviet Guards   | Guards Assault Rifles, Guards Shock Rifles (platoon)  | 34th, 67th and other Guards 1943; 79th 1944 and 1945 |
| USA             | Marine BAR and Marine Assault squads (platoon)        | Marines 1942; 1944 and 1945                          |
| USA             | French Rifle Squad (company), Heavy Rangers (platoon) | 2nd French Armoured; 2nd and 6th Rangers             |
| Britain         | Gurkha (company) and British (platoon) sections       | Indian divisions 1943 to 1945                        |
| Britain         | Paratroopers, 28th Maori, Polish and rifle companies  | 6th Airborne, 2nd New Zealand 1942, armoured divs    |
| Axis Minor      | Guastatori, Hungarian SMG Squad (platoon)             | Folgore 1942; 24th Infantry, 2nd Armoured 1944       |

Engineers (one card each, not in the figures above): Parachute Pioneers for the German parachute formations of 1944
and 1945 (today a Panzergrenadier pioneer squad), Airborne Engineers for the 82nd and 101st in 1944.

Result [C]: entries with only one kind of squad fall from 345 to 288 of 642. 678 of 21,336 squads (3 %) change kind.
So the skill split does most of the work; the variations give single formations their character.

### 2.3 Where a variation does NOT make sense

- British, Canadian and Australian infantry, US armored infantry: one kind of section per battalion. Use skill only.
- Japanese "_4" sections (three grenade dischargers): the formations already buy these as separate Type 89 teams
  (18 in each company of the 38th Division). They would be counted twice.
- Volksgrenadiers in summer 1944, Volkssturm before October 1944: not raised yet.
- 28th Maori squad for the whole New Zealand Division: it was one battalion of the division. One company only.
- Mountain squads outside mountain formations; Bulgarian squads, because no Bulgarian formation exists in the lists.
- Fusilier squads in German infantry divisions before late 1943: the fusilier battalion did not exist yet.

## 3. Effects And Risks

| Matter             | Effect                                                                    | What to do                               |
|--------------------|---------------------------------------------------------------------------|------------------------------------------|
| Price              | Infantry of an entry: middle value +1 %, 90 % of entries -6 % to +10 %.   | Prices come from the RobZ formula in     |
|                    | 38 entries over 10 %. Highest: 2nd SS Panzer +40 to +52 %, 9th Parachute  | balance.py. Decide question 2. Figures   |
|                    | (ger2) +27 %. Lowest: 12th Volksgrenadier -25 %. [C]                      | are estimates from today's prices.       |
| Balance            | From skill 6 a bolt rifle becomes the Veteran make. 16 % of the rifle     | Average stays the same; test two equal   |
|                    | squads reach skill 6 instead of 12 %; they gain twice. [M rule, C share]  | formations against each other [T]        |
| Running operations | A line whose card is missing cannot be bought (ConquestMatch.cpp:2310).   | Keep every old card and formation id.    |
|                    | 115 old squad and skill pairs are no longer used by the new lists. [C]    | Only add cards. Load an old save [T]     |
| Campaign veterans  | Waiting units go to the best line: same card, then same role, then same   | None are lost by a new card name, but    |
|                    | company (Roster.cpp:2090-2115).                                           | they can change the company [T]          |
| Multiplayer sync   | Fixed data, no chance at run time. All players need the same mod version. | Nothing beyond the normal rule           |
| Performance        | About 550 new cards beside 6,718, and about 650 to 1,000 new soldier      | Measure loading time before and after    |
|                    | files beside 3,082. [C, the upper soldier figure is I]                    | [T]. No extra cost in battle expected    |
| Buy menu           | 3.8 skills per entry instead of 2.2; 15 -> 18 lines (middle value).       | The name already ends in "[Skill 5]".    |
|                    | Highest 34, engine limit 36. The rule of the lists is 30 and 10 entries   | Join lines in these 10 entries. Look at  |
|                    | would pass it.                                                            | the menu [T]                             |
| Resupply           | New squads bring other weapons (FG 42, BAR, PIAT, captured rifles).       | check_resupply_exact.py                  |
| Names and pictures | All 41 have a name or are in use. No picture under their own name for     | Give these an existing picture. The      |
|                    | ger2 stormtroopers, hungarian_smg_squad and ger home_guards. [M]          | copies take it by the info entry [T]     |
| Bots               | They buy from the same lines; more lines do not change their total.       | One battle with bots [T]                 |

Britain keeps its exemption from the 10x cost multiplier. The shrapnel sub-mod is not touched.

## 4. Order Of Work

| Step | Work                                                         | Size                                     | Check                                            |
|------|--------------------------------------------------------------|------------------------------------------|--------------------------------------------------|
| 0    | Look up sources for the placements in appendix A; strike     | 49 rows                                  | A source for each row, or the mark "estimate"    |
|      | what does not hold                                           |                                          |                                                  |
| 1    | Teach the generator the platoon split and the pattern table; | balance.py, about 100 lines of code;     | Run in a copy outside the repository; compare    |
|      | write it so that a second run changes nothing                | a new small table file                   | the figures with section 2.1                     |
| 2    | Trial with 6 formations: 2nd Panzer, 2nd SS Panzer, 30th US, | 6 entries, about 40 cards                | check_balance, check_experience,                 |
|      | 322nd Rifle, 17th Indian, 38th Japanese                      |                                          | check_conquest_data. Owner plays one operation   |
| 3    | All 642 entries: split, skills, names, prices                | battalions.set, battalions_pacific.set,  | The same checks, check_supply_and_names; no old  |
|      |                                                              | 5 experience_*.inc, about 550 cards      | card or id missing; no line count over 30        |
| 4    | Squad variations and the engineer cards                      | 91 entries, 41 squads                    | check_resupply_exact, pictures and names         |
| 5    | Optional, question 1: recruits below the squad               | tags on all squads of skill 5 and more   | New check: recruit has the same weapon and kit   |
| 6    | Optional, question 3: replace profile A by evidence          | first about 30 of the 390 entries        | A source key for each in experience.json         |
| 7    | Documents and packing                                        | CHANGES.md, EXPERIENCE.md, open items    | Old save, bots and loading time in the game      |

Important for step 1: balance.py must not run twice on the same files. Its input is the mod after the first pass
(see tests/conquest/EXPERIENCE.md), and later hand changes must be merged first.

## 5. Questions For The Owner

1. Should replacements for dead men be weaker than an experienced squad?
   Recommendation: yes, as step 5 after the trial. Squads of skill 5 or more get recruits two levels lower, never
   below 3. Losses then cost quality and survivors matter. It works with data only. After losses the squad is no
   longer uniform, and this departs from the rule of 2026-12-30; therefore the question. A recruit must keep the
   rifle make of his place, or the stock count can be wrong [T].
2. May the 2nd SS Panzer Division use the Das Reich squad in all companies, at 40 to 52 % more for its infantry?
   Recommendation: yes. The Leibstandarte and Totenkopf already use their own squads in every company, and the price
   shows the strength. If it is too expensive in the trial, use it in one company only.
3. Should the neutral profile A be replaced by researched values, formation by formation?
   Recommendation: yes, but later and in batches of about 30. The split in this plan does not depend on it.

## Appendix A. Variations By Card

How: all = every company; company = third company; platoon = one platoon of the second company; platoons = one platoon of
every company. Cards without the army suffix. 445 = 1944-45.

| Army       | Card                          | How      | Formation ids and years                                                          |
|------------|-------------------------------|----------|----------------------------------------------------------------------------------|
| ger_ss     | dr_pzgrens_42                 | platoons | gerss_kumm_rzhev: 42                                                             |
| ger_ss     | dr_pzgrens_43                 | all      | ss_2_panzer: 43                                                                  |
| ger_ss     | dr_pzgrens_44_44              | all      | ss_2_panzer: 44                                                                  |
| ger_ss     | dr_pzgrens_44                 | all      | ss_2_panzer: 445                                                                 |
| ger_ss     | ssvts_44_44                   | company  | ss_10_panzer, ss_17_panzergrenadier: 44                                          |
| ger_ss     | sturmgrens_44                 | platoon  | ss_1_panzer, ss_3_panzer: 44                                                     |
| ger_ss     | sturmgrens                    | platoon  | ss_12_panzer, ss_9_panzer: 445                                                   |
| ger2       | smgs_44                       | platoon  | ost_5_jager, ost_10_panzergrenadier, ost_16_panzer, ost_116_panzer: 44           |
| ger2       | stormtroopers_44              | company  | ost_10_panzergrenadier, ost_16_panzer, ost_116_panzer: 44                        |
| ger2       | stormtroopers_45              | company  | ost_10_panzergrenadier, ost_16_panzer: 45                                        |
| ger2       | stormtroopers                 | company  | ost_116_panzer: 445                                                              |
| ger2       | volksgrens                    | all      | ost_12_volksgrenadier: 45                                                        |
| ger2       | volksgrens_sturm              | platoon  | ost_12_volksgrenadier: 45                                                        |
| ger2       | elites_para                   | platoons | ost_9_parachute: 45                                                              |
| ger        | lw_field_42                   | platoon  | ger_group_stahel_whole: 42                                                       |
| ger        | eastern_battalion             | company  | ger_716_static: 44                                                               |
| ger        | home_guards                   | platoon  | ger_frankfurt_fortress, ger_84_reichswald: 45                                    |
| ger        | fusiliers_44_44               | platoon  | ger_352_infantry, ger_89_infantry: 44                                            |
| jap        | jap_infiltration              | platoon  | jap_24_division, jap_44_brigade: 45                                              |
| jap        | elites_42_takasago            | platoon  | jap_20_division, jap_51_division: 43                                             |
| jap        | jap_tank_fighters             | platoon  | jap_33_division, jap_31_division: 44                                             |
| jap        | jap_rifle_t11                 | platoon  | jap_finschhafen_garrison, jap_213_infantry: 43                                   |
| rus        | riflemans_coat_42             | company  | rus_138_rifle, rus_latoshinka_landing: 42                                        |
| rus        | bsf_marines                   | platoon  | rus_botylev_novorossiysk, rus_kunikov_landing, rus_eltigen_beachhead: 43         |
| rus        | recons                        | platoon  | rus_19_mechanized: 45                                                            |
| rus_guard  | specialinf                    | platoons | grd_67_rifle_m3, grd_34_heavy_tank, grd_1529_su152: 43                           |
| rus_guard  | guards_shock                  | platoon  | grd_79_rifle: 44, 45                                                             |
| rus_guard  | specialinf                    | platoon  | grd_13_rifle, grd_20_mechanized: 44, 45                                          |
| usa        | riflemans_fra                 | company  | usa_2_french_armoured: 44, 45                                                    |
| usa        | riflemans_assault             | platoon  | usa_29_infantry, usa_task_force_cota: 44                                         |
| usa        | us_marine_assault             | platoon  | usmc_2_marine, usmc_3_marine, usmc_4_marine: 44                                  |
| usa        | us_marine_assault             | platoon  | usmc_3_marine, usmc_4_marine, usmc_5_marine, usmc_6_marine, usmc_1_marine: 45    |
| usa        | us_marine_bar                 | platoons | usmc_1_marine, usmc_2_marine: 42                                                 |
| usa        | stormtroopers_heavy           | platoon  | usa_2_ranger: 44, 45                                                             |
| usa        | stormtroopers_heavy           | platoon  | usa_6_ranger: 445, 45                                                            |
| eng        | riflemans_nz                  | company  | eng_2_new_zealand: 42                                                            |
| eng        | reconnaissance_assault        | company  | eng_53_reconnaissance: 44, 45                                                    |
| eng        | riflemans_pol                 | company  | eng_1_polish_armoured: 44, 45                                                    |
| eng        | riflemans_gurkha              | company  | eng_17_indian, eng_20_indian: 44, 45                                             |
| eng        | riflemans_gurkha              | company  | eng_5_indian: 43, 44, 45                                                         |
| eng        | riflemans_gurkha              | company  | eng_7_indian: 43, 44                                                             |
| eng        | riflemans_gurkha              | company  | eng_14_indian: 43                                                                |
| eng        | riflemans_44                  | platoon  | eng_17_indian, eng_20_indian, eng_5_indian: 44, 45                               |
| eng        | riflemans_44                  | platoon  | eng_19_indian: 45                                                                |
| eng        | paratroopers                  | company  | eng_6_airborne: 44, 45                                                           |
| eng        | riflemans_44                  | company  | eng_11_armoured: 44, 45                                                          |
| axis_minor | ita_guastatori                | platoon  | it_folgore: 42                                                                   |
| axis_minor | hungarian_smg_squad           | platoon  | hun_24_infantry, hun_2_armoured: 44                                              |
| axis_minor | motorized_hungarian_rifles_42 | platoon  | hun_light_don: 42, 43                                                            |

Not in the simulation: fallschirm_pioneer_44 (ger parachute formations 1944, 1945), airborne_engineer_44 (82nd, 101st, 1944).

## Appendix B. Squads On Foot For Sale, Used And Unused

Five men or more, all roles, no tank crews. "Same men" are the cheaper repeat cards of section 1.4. [M]

Each field: for sale / used / unused (+ same men).

| Army       | 1942                | 1943                | 1944                | 1945                | 1944-45             |
|------------|---------------------|---------------------|---------------------|---------------------|---------------------|
| ger        | 12 / 8 / 4          | 13 / 9 / 4          | 19 / 11 / 8         | 18 / 14 / 4         | 13 / 11 / 2         |
| ger_ss     | 8 / 2 / 6           | 8 / 4 / 4           | 12 / 5 / 7          | 13 / 6 / 7          | 11 / 5 / 6          |
| ger2       | -                   | -                   | 15 / 2 / 13         | 13 / 3 / 10         | 6 / 3 / 3           |
| axis_minor | 19 / 7 / 12         | 18 / 7 / 11         | 17 / 10 / 7         | 6 / 3 / 3           | 10 / 2 / 8          |
| jap        | 21 / 9 / 6 (+6)     | 23 / 8 / 10 (+5)    | 22 / 10 / 9 (+3)    | 21 / 12 / 7 (+2)    | 17 / 12 / 2 (+3)    |
| rus        | 13 / 6 / 7          | 34 / 12 / 10 (+12)  | 34 / 14 / 10 (+10)  | 34 / 13 / 9 (+12)   | 22 / 3 / 7 (+12)    |
| rus_guard  | -                   | 11 / 6 / 5          | 12 / 7 / 5          | 13 / 8 / 5          | 11 / 3 / 8          |
| usa        | 9 / 5 / 4           | 15 / 10 / 5         | 17 / 11 / 6         | 16 / 10 / 6         | 13 / 9 / 4          |
| eng        | 18 / 11 / 7         | 22 / 13 / 9         | 21 / 11 / 9 (+1)    | 21 / 10 / 10 (+1)   | 9 / 6 / 3           |

Entries with only one kind of rifle or assault squad, now -> plan [M, C]:

| Army       | Entries | One kind now | One kind in the plan | Squads that change kind |
|------------|---------|--------------|----------------------|-------------------------|
| ger        |     123 |           60 |                   59 |                   0.9 % |
| ger_ss     |      28 |           20 |                   15 |                  16.1 % |
| ger2       |      13 |            8 |                    2 |                  24.6 % |
| axis_minor |      35 |           24 |                   19 |                   1.9 % |
| jap        |      84 |           33 |                   29 |                   1.0 % |
| rus        |      45 |           12 |                   12 |                   2.9 % |
| rus_guard  |      24 |            1 |                    1 |                   5.1 % |
| usa        |     157 |           81 |                   64 |                   2.1 % |
| eng        |     133 |          106 |                   87 |                   4.4 % |

## Appendix C. Not Verified

- No game run. Crew skill was not measured.
- The simulation covers rifle and assault squads of the 642 named entries, not the 41 generic battalions, the attached
  companies or the combat sections. These keep their squads.
- Prices are estimated from the price steps between today's cards, not calculated with the RobZ formula.
- New soldier files are counted only for squads whose men are already used in Conquest; hence the wide range.
- Historical placements come from general knowledge. Step 0 must confirm them.
- Engine source read: as2 pull request 538, commit c1cbc88f2. Line numbers can move.

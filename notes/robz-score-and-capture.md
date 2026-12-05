# RobZ Realism: kill score from price, capture weight of cannons, cars and armoured cars

Job scorecap, 2026-12-05. Nothing here has run in the game [T]. Open item N-245, BALANCE.md 0zzzzzq.
Records (every changed line): E:/arsenal-tmp/wave23/scorecap.records.md.
Ace rule (section 2b): job acescore, records E:/arsenal-tmp/wave23/acescore.records.md, N-246, 0zzzzzr.

Owner, 2026-12-05:
- A. "Make sure all the score are setup based on price for vehicles"
- B. "Make sure cannons, cars, and armored cars have capture weight"

## 1. Kill score: what it is [V code read, AS64 source]

- Each unit has one buy card: the card named exactly as the unit (vehicle or gun: entity name; soldier: breed).
  GetUnitCard, mp_unit.cpp:135-145. No such card: score 0, cw 1.
- Its score is the kill score. The killer gets it as personal score; killing your own side takes it off
  (mp_game.cpp:713-723). Combat modes add it to the team score and can end the game at the score limit
  (mp_game_combat.cpp:30-48, 163-170). Frontline counts it in the team score (mp_game_frontline.cpp:404-411) and
  needs score above 0 to treat a unit as a vehicle (mp_game_frontline.cpp:731).
- Cards named "name(side)" (all sided and sequence cards) are never a unit card. Their score only adds to the buy
  tooltip total when their content has "*" (mp_unit.cpp:215-247).
- vehicles_x.set is read last by every era list, so its sc() is the one kill score of that unit in all eras.

## 2. The rule (owner rule BALANCE.md section 0b: "score = cost except officer cards")

- R1. A vehicle card line (button v1 to v6, v22) with score(N): score = its own cost.
- R2. A hero card line with a score: score = the MP price of its vehicle. Hero points are not MP.
- R3. An "extra" line in vehicles_x.set: sc = the MP price of that unit, in this order:
  1. its own card;
  2. the most common single-buy card (later sequence buys left out; a tie takes the lower price);
  3. for a hero-only unit, its base vehicle by name (_ace, _vet, _elite and so on stripped);
  4. for a gun sold only with its tractor, the card cost less the tractor, rounded to 5.
  When the price differs between era lists, the line takes the most common one. 52 lines have such a spread
  (listed by scorecheck --verbose).
- Not rounded further: the cost figures are used as they are (1063, 938 and so on, after the x1.25 SP artillery
  raise).

## 2b. Ace and veteran rule (jobs acescore, acescore2, 2026-12-05, open item N-246, BALANCE.md 0zzzzzr) [T]

Owner, 2026-12-05:
- "The ace tanks should be 150 percent of base mp" / "Base score*"
- "Veterans that do not have an mp buy equivalent to service score should be 125% of base"
- "Also this is only for u it's with the ace or vet weapon presets"
  (read: only units with the ace or vet weapon presets)

- Applies to hero-only vehicles priced by their base vehicle (rule R3 step 3); a hero vehicle with its own MP
  price keeps score = its own cost. Base score = base MP price under the score = cost rule.
- The weapon preset decides, not the card name: the {weapon "X"} names in the entity def.
  X ends _ace or _elite (also the Fury special 76mm_m1a2_fury): round(1.5 x base).
  X ends _vet or _veteran: round(1.25 x base). Neither: score = base MP price.
- Rounded to a whole number, 0.5 up (1062.5 -> 1063, 937.5 -> 938).
- Result: 10 ace or elite, 11 veteran, 3 with only the ordinary weapons of the
  base (t34_3_ger2, chi-ri_2, nebelwerfer41_2: back to the base price).
- Card name and preset agree on every line except m4a3e8_fury (card says Fury, crew elite, preset _fury: taken as
  ace, it is better than the _vet gun: reload 5.95 s, range 220).
- Not touched: the 40 hero or tractor-only vehicles with no base MP price, infantry, officer and smoke cards.
  Candidates there (veteran or elite of a priced vehicle, not changed): stug4g_vet, m4a4_firefly_vet,
  type4_75mm_elite, Elite_Resita (records E:/arsenal-tmp/wave23/acescore2.records.md).
- Check: node build/scorecheck/scorecheck.js --check, rules A0 / A1 / A2 (reads the preset from the def).
- scorecap = value after the scorecap job (base price), now = this rule (acescore 1.5 x values in the records).

| line | entity              | weapon preset        | class    | base vehicle      | scorecap | now  | kind
|------|---------------------|----------------------|----------|-------------------|----------|------|-----
|   65 | m149_vet            | 149mm_obice_vet      | vet 1.25 | m149              |     1100 | 1375 | SP artillery
|   66 | m9053_vet           | 90mm_m90_53_vet      | vet 1.25 | m9053             |      850 | 1063 | SP AT gun
|   71 | pz5g_ace            | 75mm_kwk42_ace       | ace 1.5  | pz5g              |     1325 | 1988 | tank
|   73 | pz6bh_ace           | 88mm_kwk43_ace       | ace 1.5  | pz6bh             |     2350 | 3525 | tank
|   76 | pz5g_veteran        | 75mm_kwk42_veteran   | vet 1.25 | pz5g              |     1325 | 1656 | tank
|   77 | pz6e_ace            | 88mm_kwk36_ace       | ace 1.5  | pz6e              |     1550 | 2325 | tank
|   81 | pak38_elite         | 50mm_pak38_elite     | ace 1.5  | pak38             |      180 |  270 | towed AT gun
|   82 | mg42_lafette_vet    | mg42_mount_optic_vet | vet 1.25 | mg42_lafette      |      150 |  188 | MG tripod
|   89 | t34_3_ger2          | -                    | none 1   | t34_3             |      625 |  625 | tank
|   93 | jagdtiger_ger2      | 128mm_pak44_vet      | vet 1.25 | jagdtiger         |     2400 | 3000 | tank destroyer
|  100 | stug3g_ace          | 75mm_stuk40_ace      | ace 1.5  | stug3g            |      550 |  825 | assault gun
|  108 | chi-ri_2            | -                    | none 1   | chi-ri            |      750 |  750 | tank
|  112 | m4a3e8_fury         | 76mm_m1a2_fury       | ace 1.5  | m4a3e8            |      500 |  750 | tank
|  113 | m36_vet             | 90mm_m3_m36_vet      | vet 1.25 | m36               |      950 | 1188 | tank destroyer
|  114 | m4a3e2_jumbo_76_vet | 76mm_m1a2_vet        | vet 1.25 | m4a3e2_jumbo_76   |      900 | 1125 | tank
|  115 | m26_pershing_vet    | 90mm_m3_vet          | vet 1.25 | m26_pershing      |     1350 | 1688 | tank
|  116 | m12gmc_vet          | 155mm_m12_vet        | vet 1.25 | m12gmc            |     1688 | 2110 | SP artillery
|  119 | m4a4_firefly_tulip  | 76mm_mk4_vet         | vet 1.25 | m4a4_firefly      |      900 | 1125 | tank
|  128 | t34_3_elite         | 85mm_zis53_elite     | ace 1.5  | t34_3             |      625 |  938 | tank
|  129 | is2_elite           | 122mm_d25_elite      | ace 1.5  | is2               |     1800 | 2700 | tank
|  130 | is2_elite_44        | 122mm_d25_elite      | ace 1.5  | is2 via is2_elite |     1800 | 2700 | tank
|  173 | pdr25_vet           | 88mm_oqfmk2_vet      | vet 1.25 | pdr25             |      400 |  500 | towed gun
|  207 | nebelwerfer41_2     | -                    | none 1   | nebelwerfer41     |      450 |  450 | rocket launcher
|  254 | type4_200mm_elite   | t4_20cm_elite        | ace 1.5  | type4_200mm       |      600 |  900 | rocket launcher

Four more (job acescore3), owner 2026-12-05 "Yes same rule" (asked about the four candidates):

- Same preset rule; their base is not found by the price steps, so scorecheck takes it from its HERO_BASE table
  (rule A3): stug4g_vet and m4a4_firefly_vet are sold by no card, type4_75mm is priced only as a gun with its
  tractor (step 4, after the hero step), elite_resita has the elite_ prefix.
- stug4g has two era prices (44-45 575 by the SS card, 45 550 by its own card): most common, tie = the lower, 550
  (scorecap convention).
- stug4g_vet and m4a4_firefly_vet are bought by no card at all, so their score shows only if a mission or script
  spawns them.

| line | entity              | weapon preset        | class    | base vehicle (MP)                   | old  | now  |
|------|---------------------|----------------------|----------|-------------------------------------|------|------|
|   63 | Elite_Resita        | 75mm_dt_elite        | ace 1.5  | resita 300                          |  500 |  450 |
|   99 | stug4g_vet          | 75mm_stuk40_vet      | vet 1.25 | stug4g 44-45=575 45=550 -> 550      |  700 |  688 |
|  105 | type4_75mm_elite    | 75mm_type5_elite     | ace 1.5  | type4_75mm 600                      | 1000 |  900 |
|  120 | m4a4_firefly_vet    | 76mm_mk4_vet         | vet 1.25 | m4a4_firefly 900                    | 1000 | 1125 |

## 3. What changed (A)

- 94 score lines: 36 card lines in the side files, 58 lines in vehicles_x.set. 1205 of 1255 lines now follow
  the rule. 50 are not checked: 4 spawners, 6 smoke hero cards, and 40 hero or tractor-only units with no MP
  price to follow (for example dodge, wasp, sturmtiger, 17cm_kanone, brummbar, t20, steyr_rso, pak40 extra line).
- Main moves: SP artillery scores follow their x1.25 cost (Wespe 800 -> 1000, Hummel 1150 -> 1438, M7 850 ->
  1063, M12 1125 -> 1406). Hero and veteran tanks drop to their base MP price (pz6bh_ace 3200 -> 2350, is2_elite
  2850 -> 1800, m4a3e8_fury 1050 -> 500). Towed artillery rises to its gun price (lefh18 400 -> 500, sfh18 660 ->
  750, flak36a 610 -> 700).
- Check: node build/scorecheck/scorecheck.js --check (exit 1 when a line is off the rule).

## 4. Capture weight: what it is [V code read]

- A flag zone sums the weight of the units of each side standing in it (mp_mappointcapture.cpp:315-350).
  Weight = zone falloff (1 - d*d / r*r: 1 at the centre, 0 at the edge) x the cw of the unit card.
- A vehicle or gun counts only while a crew member holds a station and it is not destroyed (CheckOperatable,
  eActor.cpp:676-690). An empty vehicle or gun counts nothing. Men inside a vehicle add nothing.
- A side alone in the zone takes it at full speed at any weight above 0 (limits MIS-64). With cw 0 a unit can not
  take or hold a flag at all.
- Mod scale: soldiers cw = cp per man (0.2 to 5), tankman 1, officers 100; tanks 0; 55 guns already 2.

## 5. Capture weight values (B), all [E]

One labelled place: resource/set/multiplayer/units/robz_capture_weight.inc, read last in units_41, 42, 43, 44-45
and 45.set. Each line merges into the card of the same name and sets only cw.

| class         | cw  | what                                                              | units set |
|---------------|-----|-------------------------------------------------------------------|-----------|
| cannon        | 2   | towed guns, AA guns, mortars, rocket launchers, MG on tripod      | 68        |
| armoured car  | 2   | armoured and scout cars, half-tracks, carriers (folder btr)       | 74        |
| car           | 1   | cars, trucks, tractors, gun trucks                                | 50        |
| motorcycle    | 0.5 | folder car/moto and guzzi                                         | 6         |

- 198 units had cw 0 and got the class value. np_bm31 (truck rocket launcher) got weight 1 on its own card line
  instead (era 43 has no card for it, so a new card there would change its CP).
- Left as they were: tanks cw 0; ammo boxes, airdrop and off-map spawners; 73 cannons and cars that already had a
  cw above 0 (mostly 2; isuzutx40art 2; elite_resita 1 by having no card; mg42_lafette_ss 10, see below).
- Lines for units not sold in an era make a card with only cw there, as vehicles_x.set already does [I].
- Crew needed: yes (see 4).

## 6. Found, not changed

- mg42_lafette_ss (units/ger_ss/vehicles_44.set:34) is called through "vs_seq" with no cw and cp: the slots take
  "10w" and "10p" (NUMBER_GLUED at vehicles.set:25/26), likely read as cw 10 and cp 10 [I].

## 7. Game checks [T]

1. Kill a Wespe (1944 German): the killer gets 938, the score screen shows it.
2. A crewed armoured car alone on a neutral flag takes it; a car and a crewed gun too; an empty one does not.
3. A tank alone still can not take a flag (cw 0 kept).
4. Buy panel tooltip of a towed gun with tractor: total score = card cost.
5. game.log: no new errors from robz_capture_weight.inc.

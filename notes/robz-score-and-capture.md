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

## 2b. Ace rule (job acescore, 2026-12-05, open item N-246, BALANCE.md 0zzzzzr) [T]

Owner, 2026-12-05: "The ace tanks should be 150 percent of base mp" / "Base score*"

- R2 / R3 change for hero-only vehicles priced by their base vehicle (rule R3 step 3): kill score =
  round(1.5 x MP price of the base vehicle). Base score = base MP price under the score = cost rule.
  Rounded to a whole number (0.5 up): 1325 -> 1988, 625 -> 938, 1688 -> 2532.
- Scope read by Claude, not the owner: every hero-point card line that follows a base vehicle (24 lines in
  vehicles_x.set), tanks and the rest; the non-tanks are listed below so the owner can take them out.
  Not touched: the 40 hero or tractor-only vehicles with no base MP price, infantry and officer cards, the
  6 smoke hero cards.
- is2_elite_44 has base is2_elite, which is itself priced by is2: 1.5 x 1800 (is2), not of the ace score.
- before = before scorecap. * = scorecap left these at the same value (they were already at the base price).
- Check: node build/scorecheck/scorecheck.js --check expects 1.5 x base on these lines (rule A1 in its header).

Tanks (13):

| line | card / entity       | base vehicle       | before  | scorecap | now  |
|------|---------------------|--------------------|---------|----------|------|
|   71 | pz5g_ace            | pz5g               |    1900 |     1325 | 1988 |
|   73 | pz6bh_ace           | pz6bh              |    3200 |     2350 | 3525 |
|   76 | pz5g_veteran        | pz5g               |    2200 |     1325 | 1988 |
|   77 | pz6e_ace            | pz6e               |    2050 |     1550 | 2325 |
|   89 | t34_3_ger2          | t34_3              |     900 |      625 |  938 |
|  108 | chi-ri_2            | chi-ri             |     775 |      750 | 1125 |
|  112 | m4a3e8_fury         | m4a3e8             |    1050 |      500 |  750 |
|  114 | m4a3e2_jumbo_76_vet | m4a3e2_jumbo_76    |    1400 |      900 | 1350 |
|  115 | m26_pershing_vet    | m26_pershing       |    1850 |     1350 | 2025 |
|  119 | m4a4_firefly_tulip  | m4a4_firefly       |     400 |      900 | 1350 |
|  128 | t34_3_elite         | t34_3              |    1350 |      625 |  938 |
|  129 | is2_elite           | is2                |    2850 |     1800 | 2700 |
|  130 | is2_elite_44        | is2 via is2_elite  |    2850 |     1800 | 2700 |

Not tanks (11), owner may exclude any of them (back to the base price):

| line | card / entity       | base vehicle       | before  | scorecap | now  | kind
|------|---------------------|--------------------|---------|----------|------|-----
|   65 | m149_vet            | m149               |   1100* |     1100 | 1650 | SP artillery (Semovente 149/40)
|   66 | m9053_vet           | m9053              |    850* |      850 | 1275 | SP AT gun (Semovente 90/53)
|   81 | pak38_elite         | pak38              |     295 |      180 |  270 | towed AT gun (PaK 38)
|   82 | mg42_lafette_vet    | mg42_lafette       |     200 |      150 |  225 | MG on tripod (MG 42 Lafette)
|   93 | jagdtiger_ger2      | jagdtiger          |    2900 |     2400 | 3600 | tank destroyer (Jagdtiger)
|  100 | stug3g_ace          | stug3g             |     950 |      550 |  825 | assault gun (StuG III G)
|  113 | m36_vet             | m36                |    1450 |      950 | 1425 | tank destroyer (M36 Jackson)
|  116 | m12gmc_vet          | m12gmc             |    1850 |     1688 | 2532 | SP artillery (M12 155 mm GMC)
|  173 | pdr25_vet           | pdr25              |     687 |      400 |  600 | towed gun (25-pounder)
|  207 | nebelwerfer41_2     | nebelwerfer41      |     900 |      450 |  675 | rocket launcher (Nebelwerfer 41)
|  254 | type4_200mm_elite   | type4_200mm        |    600* |      600 |  900 | rocket launcher (Type 4 20 cm)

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

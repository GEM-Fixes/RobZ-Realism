# RobZ Realism: kill score from price, capture weight of cannons, cars and armoured cars

Job scorecap, 2026-12-05. Nothing here has run in the game [T]. Open item N-245, BALANCE.md 0zzzzzq.
Records (every changed line): E:/arsenal-tmp/wave23/scorecap.records.md.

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

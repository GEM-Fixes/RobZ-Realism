# RobZ Realism: the current price model (buy card prices)

State on 2026-12-06 after job rifleclass (open items N-440 to N-445, BALANCE 0zzzzzzzD), before it job
boltprice (rifle MP tables by rule B, open items N-400 to N-405, BALANCE topics
0zzzzzzzA and 0zzzzzzzB), on top of job pricetune2 (open items N-390 to N-395, BALANCE topic 0zzzzzzz9), job pricetune
(N-370 to N-374, BALANCE 0zzzzzzz7), job noanchor
(N-227, BALANCE 0zzzzza), which follows job pricemodel (N-220, BALANCE 0zzzzx).
Owner, 2026-12-05: "Do the price model changes. Also give me a table of the current updated model."
Owner, 2026-12-05, later: "No drop the an hors. It all comes from the formula and a few set specialist price"
(read: no anchors; every card price comes from the formula alone, except the hand priced specialist classes).

Where the model lives:
- resource/set/multiplayer/units/price_model.inc: the model itself. No game exe reads it; the ARSENAL price
  calculator (tools/pricecalc) reads it and writes the plain numbers the game reads (cost(N) on each card).
- tools/pricecalc/rules/robz.rules.inc (tools repo): the rules that seed a fresh model; kept equal to the model.
- build/pricecheck/pricecheck.js --sync / --check: keeps the ;{price ...} comment line above each card equal to
  the live price (see robz-price-rule.md).
All figures below are read from price_model.inc and the calculator output of 2026-12-05 [V calculator output].
Nothing here has been run in game: buy panel prices are [T].

## 1. How a card price is made

    soldier MP  = weapon table MP at the soldier's level + add-on weapons + kit + throwables + stats (weights 0)
    member sum  = sum over the card's soldiers of soldier MP x count (vehicle crew of a transport left out)
    add-on      = transport price (or drop share x member sum)
    card total  = (member sum + add-on) x single mult x modifier
    sequence    = buy k of a family costs (buy 1 price) x percent k / 100
    cost(N)     = card total rounded to a whole MP point

The rule: every infantry card price comes from this formula alone, plus a few set specialist prices. Hand priced
specialist cards skip the formula: their live price is the price (section 9). Vehicle and gun cards are hand priced
by their own rule and are not touched by the calculator. There is no army or year scale on top: the anchor factors
of job pricemodel (one rifle squad per army and year held at its old hand price) were dropped on 2026-12-05.

## 2. Soldier level and veterancy

| term              | value | meaning                                                                   |
|-------------------|-------|---------------------------------------------------------------------------|
| apply_skill_bonus | 1     | effective level = breed weapon skill + weapon_skill of the start rank     |
| max_skill         | 10    | tables run from level 1 to level 10                                       |
| stat_bonus        | 1     | start rank health / stamina bonus added before the stat weights (all 0)   |
| skill_from_item   | 1     | the skill perk follows the main weapon's stuff folder                     |
| main_priority     | -     | radio, snipers, flame, at_rifles, at, mg, light_mortar, rifle_grenades,   |
|                   |       | auto_rifle, carbines, smg, rifles, pistol (first found decides the class) |
| rounding          | -     | soldier MP and CP to 0.01, card cost to 1                                 |

## 3. Weapon tables: MP per soldier by effective level

-1 = no value in the sheet at that level. Source: the owner's sheet MP_1.30.8.tsv [V price_model.inc].

| group / tier                | L1  | L2  | L3  | L4  | L5   | L6   | L7   | L8   | L9   | L10  |
|-----------------------------|-----|-----|-----|-----|------|------|------|------|------|------|
| snipers medium              | 30  | 30  | 35  | 45  | 50   | 52.5 | 55   | 57.5 | 60   | 62.5 |
| snipers medium, jap (x 0.8) | 24  | 24  | 28  | 36  | 40   | 42   | 44   | 46   | 48   | 50   |
| flame medium                | 40  | 41  | 42  | 43  | 44   | 45   | 46   | 47   | 48   | 49   |
| at_rifles low               | 24  | 27  | 30  | 33  | 36   | 39   | 42   | 45   | 48   | 51   |
| at_rifles medium            | 35  | 40  | 45  | 50  | 55   | 60   | 65   | 70   | 75   | 80   |
| at_rifles high (ptrs)       | 40  | 45  | 55  | 60  | 70   | 75   | 80   | 85   | 90   | 95   |
| at low                      | 14  | 17  | 20  | 23  | 25.5 | 28   | 30.5 | 33   | 35.5 | 38   |
| at medium                   | 20  | 25  | 30  | 35  | 37.5 | 40   | 42.5 | 45   | 47.5 | 50   |
| at high                     | 35  | 40  | 45  | 50  | 52.5 | 55   | 57.5 | 60   | 62.5 | 65   |
| mg low                      | 15  | 20  | 30  | 35  | 40   | 42.5 | 45   | 47.5 | 50   | 52.5 |
| mg medium                   | 20  | 25  | 35  | 45  | 50   | 52.5 | 55   | 57.5 | 60   | 62.5 |
| mg high                     | 25  | 35  | 40  | 55  | 60   | 62.5 | 65   | 67.5 | 70   | 72.5 |
| light_mortar medium         | 34  | 34  | 40  | 43  | 46   | 49   | 51   | 54   | 57   | 60   |
| light_mortar smoke only     | 17  | 17  | 20  | 22  | 23   | 25   | 25   | 25   | 25   | 25   |
| rifle_grenades medium       | 10  | 10  | 20  | 25  | 30   | 35   | 40   | 45   | 50   | 55   |
| rifle_grenades low (jap)    | -1  | -1  | 10  | 15  | 20   | 25   | 30   | -1   | -1   | -1   |
| rifle_grenades high [I]     | 10  | 10  | 20  | 25  | 30   | 35   | 40   | 45   | 50   | 55   |
| auto_rifle medium           | -1  | -1  | 20  | 24  | 28   | 32   | 36   | 40   | 44   | 48   |
| auto_rifle high (FG42)      | -1  | -1  | 23  | 27  | 31   | 35   | 39.5 | 43.5 | 47.5 | 51.5 |
| carbines low                | 10  | 10  | 12  | 14  | 16   | 18   | 20   | 22   | 24   | 26   |
| carbines medium             | 11  | 11  | 14  | 16  | 18   | 20   | 22   | 24   | 26   | 28   |
| carbines high               | 12  | 12  | 16  | 18  | 20   | 22   | 24   | 26   | 28   | 30   |
| smg low                     | 7   | 8   | 11  | 11  | 12   | 13   | 14   | 15   | 16   | 17   |
| smg medium                  | 7   | 9   | 12  | 12  | 14   | 16   | 18   | 20   | 22   | 24   |
| smg high                    | 7   | 10  | 13  | 13  | 15   | 17   | 19   | 21   | 23   | 25   |
| rifles low                  | 7   | 8   | 9   | 9   | 10   | 11   | 12   | 13   | 14   | 15   |
| rifles medium (Lee Enfield) | 8.5 | 10  | 11  | 11  | 12.5 | 13.5 | 15   | 16   | 17.5 | 18.5 |
| rifles high (semi auto)     | 10  | 11.5| 13  | 13  | 14.5 | 16   | 17.5 | 19   | 20.5 | 22   |
| rifles high_fast (SKS)      | 12  | 14  | 15.5| 15.5| 17.5 | 19   | 21   | 22.5 | 24.5 | 26   |
| rifles vet                  | -1  | -1  | -1  | -1  | 11   | 12   | 13   | 14   | 15   | 16   |
| pistol flat                 | 0   | 0   | 0   | 0   | 0    | 0    | 0    | 0    | 0    | 0    |

Changed 2026-12-05 (job pricetune), owner: "Sniper should go 30, 30, the follow mg medium. Carbines epcial can just
be carbines high. flame gains 1 mp per skill level." Snipers medium MP: L1 and L2 stay 30, L3 to L10 = the mg medium
MP (was 30 30 50 55 60 70 72.5 75 77.5 80). Flame medium MP: L1 40, then +1 per level (was 40 and -1 above L1; a -1
level fell back to 40). The carbines special tier (M3 grease gun on the sniper table) is commented out in
price_model.inc; m3_carbine is now an item of carbines high. CP and CW tables unchanged (the flame CP table has no
-1 levels, so nothing to fill there).

Changed 2026-12-05 (job pricetune2), owner: "no the knee mortar is light_mortar medium. as is the british 2 in if it
has he. The Germand and American light mortars are fixed price". Items of the light mortar group now:
mortar_legrw_36 (German 5 cm) and type89_grenadelauncher (Japanese knee mortar, was rifle_grenades medium) in tier
medium; mortar_mkvii (British 2 inch) in tier smoke_only, and in tier medium through {when_carried "mortar_mkvii"
"mortar50 eng fg"} when the man carries HE rounds (the 2 inch crew of light_mortar_eng does; the two para mortar men
carry smoke only). rifle_grenades now holds k98_gewehrgranat and garand_grenade (medium, high by {when_carried});
its low (jap) tier is empty: the Japanese cup launcher type99rifle_at is an item of rifles low.

Changed 2026-12-05 (job boltprice, section 11.000): rifles medium, high and vet MP by rule B after the interim shot
times (rifles low x sqrt(tier index / rifles low index), rounded to 0.5). Was: medium 10 11 13 13 15 18 21 22 23 24,
high 9 9 13 13 15 18 21 22 23 24, vet -1 x4 14 16 18 20 22 24. CP tables unchanged.

Changed 2026-12-05 / 06 (job rifleclass, section 11.0000), owner: "okay implement the rifle pricings. grenadier is
a grenader launcher", "johnson light machine gun is an auto rifle", "Add that japan gets a 20% flat mp discount on
snipers. Give their snipers 1 of the tree buildables.". Items: em3_mark1, type99rifle_at, type99rifle_he are
rifle_grenades medium (rifle_grenades low_jap is still empty); johnson_m1941_rifle is auto_rifle medium; g41b rifles
high; m91_carcano rifles low; sks has its own tier rifles high_fast (MP 12 14 15.5 15.5 17.5 19 21 22.5 24.5 26,
rule B factor 1.7331, CP = rifles high). Japanese snipers pay 0.8 x the snipers table MP at every level:
{class_mp_factor "jap_snipers" {sides "jap"} {classes "snipers"} {factor 0.8}} (L5 50 -> 40); CP / CW unchanged.
The AT tables (at low / medium / high) stay as above (owner 2026-12-06: "no ignore the at pricing changes").

Changed 2026-12-06 (job pricefill, open items N-480 to N-485, BALANCE 0zzzzzzzG), owner: "make sure the bazooka
man and squad leaders have the relavant prices. Johnson is an auto rifle as already said. We are not doing the
elite squad rules".
johnson_m1941 (the Johnson LMG as a stuff mgun item) is an item of auto_rifle medium beside johnson_m1941_rifle;
skill_from_item gives it the mgun skill perk (its stuff folder), the table is auto_rifle. helmet1_jap and cap_eng
are in the helmet group (price 0). New soldiers.set rows: mp/jap/bazooker3 level_200 (rifle_grenades medium L3,
MP 20.1, CP / CW 0.6) and mp/eng/squadleader2 level_201 (MP 20.4, CP / CW 0.66).
The elite squad rules (graded squad discount, flat MG / rifle grenade / AT prices from L5): the owner declined them
on 2026-12-06 ("We are not doing the elite squad rules"); not in the model.

Add-on weapon (priced on top of the main weapon), now per panzerfaust carried (plan step 5):

| group / tier | L1   | L2   | L3   | L4   | L5   | L6   | L7   | L8   | L9   | L10  |
|--------------|------|------|------|------|------|------|------|------|------|------|
| pzf low      | 0.75 | 1.5  | 1.75 | 2    | 2    | 2    | 2    | 2    | 2    | 2    |
| pzf medium   | 1    | 1.75 | 2    | 2.25 | 2.5  | 2.5  | 2.5  | 2.5  | 2.5  | 2.5  |
| pzf high     | 1.25 | 2.25 | 2.75 | 3.25 | 3.75 | 3.75 | 3.75 | 3.75 | 3.75 | 3.75 |

Each tier also has a CP table (soldier command points, written to soldiers.set level_N rows). CP does not enter the
card price; the CP tables are in price_model.inc next to each MP table.

CP and CW changes of job rifleclass (2026-12-05 / 06) [V price_model.inc]:
- Snipers: {cw_as "smg" "medium"} dropped (owner "Snipers to their own cp"): sniper CW = own CP (cw_factor 1).
- Lunge mine (jap/ki_at_stick): lunge_mine_6 like the kamikaze, mp 6, cp 0.25, cw 0.25 (was lunge_mine_10: 10 / 1.34
  / 1.34).
- rifle_grenades medium and high CP L6-L10: 1.93 2.44 2.97 3.52 4.09 (was 2.77 3.34 3.93 4.55 5.19); low_jap CP L3
  0.58 (was 10, a typing slip). Owner 2026-12-06: "for cp suggestions. Do 1, 2, 3."
- Panzerfaust (pzf) add-on CP rows 0.4 .. 4.3: kept. The calculator never adds an add-on CP to the soldier CP
  (calc.js: soldier cp = main weapon CP curve + throwable CP), so suggestion 1 changes nothing.

## 4. Radios: priced by the calibre called (sole rule)

A soldier with a call-in item is priced ONLY by that item's tier (no weapon table, no kit, no veterancy).

| tier | MP  | CP  | items                                   |
|------|-----|-----|-----------------------------------------|
| 60   | 20  | 5   | mortar_60_flaregun                      |
| 81   | 200 | 5   | mortar_flaergun, airstrike_rp3_flaregun |
| 105  | 450 | 5   | artillery_105_flaregun                  |
| 155  | 550 | 5   | artillery_155_flaregun                  |
| 240  | 700 | 5   | artillery_240_flaregun                  |

Breed override (new, plan step 3): {call_in_breed "usa/devil_brigade_radio" {tier "60"}}. Owner, 2026-12-04: "the
radioman for devils uses the 60mm price for the radio." The 1942 breed carries mortar_flaergun (tier 81, MP 200);
the override prices it at tier 60 (MP 20) without changing what the breed carries.

## 5. Kit, throwables, stats

| term            | value                             | note                                                |
|-----------------|-----------------------------------|-----------------------------------------------------|
| shovel / spade  | 2.5 MP per item (was 8) [E]       | plan step 5; scrape shovel stays free               |
| every other kit | 0 MP                              | 43 groups: grenades, mines, charges, ammo, medkit,  |
|                 |                                   | helmets, binoculars, kits, ammo boxes and so on     |
| throwables      | 0.05 MP and 0.01 CP per tier each | tier from the stuff file: frag / smoke / incendiary |
|                 |                                   | cut points 10 20 40 80, AT grenade / bundle 30 60   |
|                 |                                   | 100; expected count from the breed's item line      |
| stat weights    | 0 for all 9 stats                 | health, stamina, speed, sight, stealth, avoidance,  |
|                 |                                   | rocket, tankgun, at_rifle: not priced               |

Mines, mine detectors, demolition charges and hedgehog kits price at 0, which is why miners and mine disposal are
hand priced (section 9).

## 6. Fixed-price breeds (officers, dummy weapons)

| id                 | MP   | CP   | CW   | card MP | breeds |
|--------------------|------|------|------|---------|--------|
| officer_1000       | 1000 | -10  | 100  | 0       | 15     |
| officer_1500       | 1500 | -15  | 100  | 1500    | 1      |
| officer_1500_cw150 | 1500 | -15  | 150  | 1500    | 1      |
| kamikaze_6         | 6    | 0.25 | 0.25 | 6       | 1      |
| lunge_mine_6       | 6    | 0.25 | 0.25 | 6       | 1      |
| lunge_mine_10      | 10   | 1.34 | 1.34 | 10      | 1      |

Fixed CP of support breeds (soldier CP only, not the card price): vehicle supporter 0.2 / elite 0.5, tankman 0.5,
tank commander 2, miner 0.5, radio 5 when bought single; 0 inside a squad.

## 7. Card rules

### 7.1 Single buy multiplier (one soldier, no vehicle; first match wins)

| rule                  | classes                   | min level | mult |
|-----------------------|---------------------------|-----------|------|
| at_launcher           | at                        | -         | 2    |
| sniper_flame_at_rifle | snipers, flame, at_rifles | -         | 1.5  |
| elite                 | any                       | 6         | 1.3  |
| regular               | any                       | -         | 1.15 |

A squad card has mult 1, so a squad always costs less than its men bought one by one (plan step 4, by
construction; not a separate check).

{single_buy} (2026-12-05, job pricetune): the cards a {single_buy} row names take the single multiplier even as a
sequence buy or a 2-man team. The deciding man is the member whose class comes first in main_priority. Rows:
jap_knee_mortar (jap, cards ^type89mortarinf: the mortar man is light_mortar, rule regular 1.15) and
soviet_at_rifle (rus and rus_guard, cards at_rifles, at_riflesv2 - v5: the AT rifle man decides, rule
sniper_flame_at_rifle 1.5). Comment line: ;{price {rule sequence} {members 44.25} {single_buy "soviet_at_rifle"}
{mult 1.5} {step 1} ...}.

### 7.2 Transport add-ons

| add-on    | price                      | driver                     | matches                                   |
|-----------|----------------------------|----------------------------|-------------------------------------------|
| halftrack | 116 (was 58)               | vehicle_supporter left out | halftrack, m3, m5, m3a1, m5a1, m16        |
| 251       | 50                         | vehicle_supporter left out | 251, sdkfz_251                            |
| 250       | 50                         | vehicle_supporter left out | sdkfz_250                                 |
| truck     | 16                         | vehicle_supporter left out | truck, opel, blitz, gaz, zis, studebaker, |
|           |                            |                            | bedford, gmc, isuzu, dodge, botond, fiat  |
| para drop | 20 % of the member sum [E] | -                          | airborne, para, spawner                   |

Owner 2026-12-23: "Double the mp price formula addition for halfatracks that have 50 cals like the US mechanized
infantry". The halftrack row is the American half-tracks, and each has a .50 cal: 58 -> 116. The Sd.Kfz. 250 and 251
(MG34 / MG42) stay at 50. Cards: usa mech_armor_rifles 203 -> 261, eng mech_rifles 249 -> 307, rus shock_assault_mech
202 -> 260. BALANCE.md 0zzzzzzzzzC.
Later that day, owner: "Adjust mechanized ranger", "Adjust the axis minors": the model now covers usa storm_mech (322) and
the axis_minor truck squads on the Botond (111) and the Fiat 35 (198). BALANCE.md 0zzzzzzzzzD.

Plan step 6: the add-on price includes its driver, so a vehicle_supporter member of a transport card is not also
summed (4 cards, all 251: ger sturmgrens_44_mech, ger pzgren_mech, ger_ss pzgren_mech, ger_ss lssah_mech).
The para drop was a flat 50; it is now 20 % of the member sum, so a bigger drop squad pays more.

### 7.3 Modifiers (army and card class; elite discounts)

| id                | army      | cards                               | factor | note                             |
|-------------------|-----------|-------------------------------------|--------|----------------------------------|
| rus_partisans     | rus       | home_guards, home_guards_41 / _42   | 0.88   | Soviet discount                  |
| rus_smg           | rus       | smgs, smgsv2-5, smgs_mot            | 0.88   | on sequences as the percent list |
| rus_rifle         | rus       | riflemans(v2-5), riflemans_41 / _42 | 0.88   | on sequences as the percent list |
| rus_assault       | rus       | riflemans_rifle(v2-5), _rifle_mot   | 0.88   | on sequences as the percent list |
| rus_sapper        | rus       | sapper_squad                        | 1.2    | sapper surcharge                 |
| rus_guard_sapper  | rus_guard | sapper_squad                        | 1.2    | sapper surcharge                 |
| ger2_elites       | ger2      | elites, stormtroopers (new) [I]     | 0.8    | Ostfront elite discount          |
| ger2_elites_para  | ger2      | elites_para                         | 0.8    | Ostfront elite discount          |
| ger2_mech_gebirgs | ger2      | storm_mech_ost                      | 0.9    | Ostfront mech discount           |

### 7.4 Sequence discounts by army and year (buy 1, 2, 3, 4, 5; past 5 the last repeats)

| army   | years | cards (buy 1 price)                          | percent             | prices              |
|--------|-------|----------------------------------------------|---------------------|---------------------|
| jap    | 42-43 | riflemans_t96_42, riflemans_42 (new)         | 100 90 90 80 70     | 163 147 147 131 114 |
| jap    | 44-45 | riflemans_t96, riflemans                     | 100 90 90 80 70     | 168 151 151 135 118 |
| jap    | 44-45 | type89mortarinf, x2 - x5 (knee mortar)       | 100 87.5 75 62.5 50 | 46 40 35 29 23      |
| rus    | 43-45 | riflemans (rifle squad)                      | 100 88 88 82 82     | 141 124 124 115 115 |
| rus    | 43-45 | riflemans_rifle (assault rifle squad)        | 100 88 88 82 82     | 131 115 115 107 107 |
| rus    | 43-45 | smgs (smg squad)                             | 100 88 88 82 82     | 123 108 108 101 101 |
| rus    | 43-45 | at_rifles, at_riflesv2 - v5 (2-man PTRD)     | 100 87.5 75 62.5 50 | 66 58 50 41 33      |
| others | all   | officer (hero points, not MP)                | -                   | -                   |

Owner, 2026-12-04: "Japan also had sequence pricing discounts on its regular infantry". Japan 44-45 already had
them; 42-43 now has them too with the same percent list (8 new cards). Buy 1 is the formula price of the squad
(163.17 MP for 42-43, 168.22 for 44-45); the earlier 160 / 163 were anchor prices. Soviet sequences keep the 0.88
average (100 88 88 82 82). Every other infantry sequence uses the model default 100 90 90 80 70 [I].
No other army has an infantry sequence today; vehicle and gun sequences are hand priced.

Owner, 2026-12-05 (job pricetune): "Also japan mortar buy and soviet at rifle buy use the single buy modifier and
then sequence down to half the starting cost after 5 buys." Families jap_knee and rus_at_rifle: buy 1 = formula
price x the single multiplier ({single_buy}, section 7.1), then 100 87.5 75 62.5 50 percent; past buy 5 the last
value (50) repeats. Knee mortar: mortar man 40 MP (light_mortar medium, L3, since job pricetune2; 20 as rifle_grenades
before) x 1.15 = 46 (23 after job pricetune; 40 20 20 10 10 hand
priced). AT rifles: PTRD man 35.05 + PPSh assistant 9.2 = 44.25 x 1.5 = 66.375 -> 66 (was 44 40 40 35 31). Buy 5
rounds half up (AT rifles 66.375 x 0.5 = 33.19 -> 33). Cards of these kinds that are not sequences take the same buy 1
rule: jap 42-43
type89mortarinf 46 (23 after pricetune, 90 hand priced before), rus 41-42 at_rifles 47.25 x 1.5 = 71 (was 47),
rus_guard at_rifles (PTRS)
67.45 x 1.5 = 101 (was 67). [T]

### 7.5 Step cap (plan step 2)

{step_cap {percent 15}} [E]: a card whose calculator price is more than 15 % from its live price is listed for
review (finding STEP_OVER_CAP). It does not block. Every non-specialist card is set to the formula price (owner
answers "yes adjust to the calculator if not specialists" and "No drop the an hors"). Against the hand prices from
before 2026-12-04, 221 of the 494 comparable calculator priced cards now differ by more than 15 % (63 up, 158 down);
list in robz-price-model-moves.md.

## 8. Rounding

Card cost = round(card total) to a whole MP point. Sequence buy k = round(buy 1 x percent / 100).

## 9. Hand priced specialist cards (not recalculated)

Owner, 2026-12-04: "Things like miners, light mortars, and tankmen, radiomen, mine disposals in the singlebuys are
manually priced since they are specialist equipment." The model names them as classes ({hand_priced}); their
comment line reads ;{price {rule R} {hand "class"} {cost N}} and the calculator keeps the live price. These are the
"few set specialist price" of the owner rule of 2026-12-05; job noanchor did not touch them.

| class         | cards                                            | count | price     | calculator is off because     |
|---------------|--------------------------------------------------|-------|-----------|-------------------------------|
| miners        | ap_miners, at_miners                             | 40    | 100 - 200 | mines and charges price at 0  |
| tank_crew     | tankmans, elite_tankmans, tankcrew, vet_tankcrew | 37    | 70 - 130  | tankman carries only a pistol |
| light_mortar  | light_mortar_ger, 5_cm_granatwerfer_36 (German)  | 12    | 110 - 150 | team weapon, specialist kit   |
| mine_disposal | sappers (2-man)                                  | 19    | 50 - 100  | detector and charges price 0  |
| vehicle_crew  | vehic_supporter (_40, _41)                       | 19    | 25 - 50   | repair kit prices at 0        |
| radioman      | radioman, radioman_mortar, _105, _155, _240      | 15    | 200 - 700 | call-in value, not the man    |
| kamikaze      | jap kamikaze (pair), 42-43 and 44-45             | 2     | 18        | owner set price, 2026-12-05   |
| all           |                                                  | 142   |           |                               |

153 = the 148 cards of job specprice + 5 that were already hand priced (jap type89mortarinfx3 - x5, usa radioman_105,
radioman_155). Owner answer on the rest ("none for now"): snipers, AT launchers, AT rifles, flamethrowers, engineer
squads with special kit and the lunge mine stay calculator priced.
Since 2026-12-05 (job pricetune) the 6 Japanese knee mortar cards (42-43 type89mortarinf, 44-45 type89mortarinf and
x2 - x5) left the light_mortar class: they are priced by the formula with the single buy multiplier and the sequence
of section 7.4, so the six classes hold 147 cards (153 - 6).
Since 2026-12-05 (job pricetune2), owner: "no the knee mortar is light_mortar medium. as is the british 2 in if it
has he. The Germand and American light mortars are fixed price". The 5 British 2 inch team cards (eng
light_mortar_eng, 1940 to 1945) left the light_mortar class too and are formula priced (2-man team, member sum, mult
1: 49); the German 5 cm cards (ger, ger_ss, ger2: 12) stay hand priced, so the six classes hold 142 cards. The
American light mortar (usa 60mm_brandt_usa, 220) is a gun card, hand priced by the vehicle rule like every gun card;
the axis_minor 45 mm Brixia sequence (100 75 50) likewise. Soviet and Guards rosters have no light mortar card.

Owner, 2026-12-05: "Kamikazes are a special case as well and should be 18mp". Seventh class, kamikaze: both jap
kamikaze cards cost 18 (calculator said 24 for 42-43 and 12 for 44-45; before 2026-12-04 both were 50). The count
row above (142 since job pricetune2) is the first six classes; with the 2 kamikaze cards 144 are hand priced. [T]

Owner, 2026-12-05 (job ostengineer):
"Add missing shovels to ostfront engineering truck, its engineering truck and mine disposal experts
should be 150% of other factions prices", then "ostfront is ger2. Add a rule to this". Eighth class engineer_truck
(vehicle cards: blitz3_6eng*, bedford_eng, zis5eng*, gmc_eng, isuzutx40_eng, all 250) and the rule
{side_factor "ger2_ostfront_engineers"}: ger2 cards of the classes engineer_truck and mine_disposal cost 1.5 x the
most common price the other sides pay in the same years. ger2 sappers 100 -> 105 (others 70), ger2 engineering truck
250 -> 375 (others 250). Rule text: robz-price-rule.md. [T]

## 10. Worked examples

### 10.1 Squad card: ger/squads_42.set grenadiers_42

| member                    | weapon (tier, level)               | weapon MP | throwables | MP each | count | MP     |
|---------------------------|------------------------------------|-----------|------------|---------|-------|--------|
| squadleader               | MP40 (smg medium, L5)              | 14        | 0.40       | 14.40   | 1     | 14.40  |
| grenadier_ober            | Mauser (rifles low, L5)            | 10        | 0.26       | 10.26   | 1     | 10.26  |
| grenadier_sa_41           | G41 (rifles high, L4)              | 13        | 0.21       | 13.21   | 1     | 13.21  |
| grenadier_rifle           | Mauser (rifles low, L4)            | 9         | 0.21       | 9.21    | 4     | 36.84  |
| grenadier_rifle_grenadier | Gewehrgranate (rifle_grenades, L4) | 25        | 0          | 25.00   | 1     | 25.00  |
| grenadier_mg              | MG42 (mg high, L4)                 | 55        | 0          | 55.00   | 1     | 55.00  |
| grenadier_mg_asst         | Mauser (rifles low, L3)            | 9         | 0          | 9.00    | 1     | 9.00   |
| member sum                |                                    |           |            |         | 10    | 163.71 |

Squad rule: mult 1, no modifier, no add-on: 163.71 -> cost(164) (was 176 with the ger_42 anchor 1.0751).
Comment line: ;{price {rule squad} {members 163.71} {cost 164}}.

### 10.2 Single card: ger/squads_42.set snipers (one sniper)

sniper: Mauser scoped (snipers medium, level 6) = 52.5 MP (was 70 before job pricetune), no throwables, kit 0 -> 52.5.
Single rule sniper_flame_at_rifle mult 1.5: 52.5 x 1.5 = 78.75 -> cost(79) (was 105; 113 before job noanchor).
Comment line: ;{price {rule single} {members 52.5} {mult 1.5} {cost 79}}.
A regular single (riflemans2: one grenadier_rifle 9.21): 9.21 x 1.15 = 10.6 -> cost(11) (unchanged).

### 10.3 Transport and drop

eng/squads_42-45.set mech_rifles: members 191.43 + halftrack 116 = 307.43 -> cost(307) (since 2026-12-23; with the
old addition of 58 and members of 189.93 it was 248).
ger/squads_42.set elites_42_drop: members 408.2 + drop 20 % (81.64) = 489.84 -> cost(490) (was 527).

### 10.4 Sequence: jap/squads_42-43.set riflemans_42

Buy 1 = members 163.17 -> 163; buy 2 and 3 = 163.17 x 0.90 = 146.9 -> 147; buy 4 = x 0.80 = 130.5 -> 131;
buy 5 = x 0.70 = 114.2 -> 114. (Was 160 / 144 / 144 / 128 / 112 from the jap_42_43 anchor 0.9818.)

### 10.5 devils_brigade (usa)

11 men 235.38 + radioman at the 60 mm radio price 20 = 255.38 -> cost(255) in both the 1942 and the 43-45 file
(was 256 and 247 with the anchors; 255 hand set before 2026-12-04).

### 10.6 Single buy sequence: rus/squads_43-45.set at_rifles (2-man PTRD team)

Members: PTRD man 35.05 + PPSh assistant 9.2 = 44.25. {single_buy "soviet_at_rifle"}: the AT rifle man decides,
rule sniper_flame_at_rifle 1.5: buy 1 base 66.375. Buys 1 - 5 at 100 87.5 75 62.5 50 %: 66 58 50 41 33 (was 44 40
40 35 31). Buy 6 and on: 33.

## 11. What changed on 2026-12-05

### 11.0000 What changed 2026-12-05 / 06 (job rifleclass)

Owner quotes and items: section 3 ("Changed 2026-12-05 / 06 (job rifleclass)") and the CP paragraph after the pzf
table. Card prices: BALANCE.md 0zzzzzzzD; card by card: E:\arsenal-tmp\wave23\rifleclass.records.md.
Calculator (tools repo): new model form {class_mp_factor "id" {sides ..} {classes "weapon group" ..} {factor F}}:
a breed of those sides whose main weapon group is listed pays F x the table MP before add-ons, kit and card rules.
Nothing run in game: every price here is [T].

### 11.000 What changed 2026-12-05 (job boltprice)

Owner, 2026-12-05: "store this as a note. For now just move all bolts actions to 1.4 seconds except the lee enfield.
Adjust for veteran appropriately. Adjust snipers to the similar rifles. SKS and johnson to 0.4 fire rate. Then
recalculate the rifle firepower and apply the pricing table. Show me firepower and price of an array of german squads"

Shot times (robz-rifle-fire-rates.md section 6): the 2.2 s bolt rifles go to 1.4 s, their vets 1.65 -> 1.05 s,
de_lisle 0.6 s automatic -> 1.4 s single shots, mosin_s_elite 0.84 -> 1.05 s, sks and johnson 0.6 -> 0.4 s.
Firepower: priceadvice damage randomizer model (hit model perf.js + human.inc damage randomizer, kill rate per
minute at 15 / 35 / 70 m, index = mean over the three bands against a Mauser man at L4 = 1.00). Tier index at L4:

| tier          | before | after | factor sqrt(tier / low) | MP table after (L1 - L10)               |
|---------------|-------:|------:|------------------------:|-----------------------------------------|
| rifles low    | 0.862  | 1.052 | 1                       | 7 8 9 9 10 11 12 13 14 15 (unchanged)   |
| rifles medium | 2.073  | 1.627 | 1.2436                  | 8.5 10 11 11 12.5 13.5 15 16 17.5 18.5  |
| rifles high   | 2.175  | 2.228 | 1.4553                  | 10 11.5 13 13 14.5 16 17.5 19 20.5 22   |
| rifles vet    | 1.103  | 1.226 | 1.0795                  | -1 -1 -1 -1 11 12 13 14 15 16           |

Rifles medium dropped because de_lisle lost its automatic fire; em3 (Lee-Enfield) and em3_mark1 (the rifle grenade
Lee-Enfield, also an item of rifles medium) did not change, so the eng rifle grenadiers got cheaper too.
Cards: 170 formula cards set in 24 unit files (167 down, 3 up), all armies 33449 -> 31329 MP (-6.3 %): axis_minor
-8.8 %, eng -7.2 %, ger -5.0 %, ger2 -5.0 %, ger_ss -5.4 %, jap -12.8 %, rus -9.6 %, rus_guard -9.2 %, usa -3.9 %.
Each changed card line carries `; 2026-12-05 was cost(N) (boltprice, owner: "...")`; pricecheck --sync rewrote
192 comment lines (186 of these cards, 4 hero member sums, 2 notes from earlier jobs). The elite squad rules E3 / E6
of priceadvice are not applied. Card by card: E:\arsenal-tmp\wave23\boltprice.records.md and BALANCE.md topics
0zzzzzzzA (timings) and 0zzzzzzzB (rifle price tables). Nothing run in game: every timing and price here is [T].

### 11.00 What changed 2026-12-05 (job pricetune2)

Owner, 2026-12-05: "no the knee mortar is light_mortar medium. as is the british 2 in if it has he. The Germand and
American light mortars are fixed price"

| group          | model change                                | cards | moves                                  |
|----------------|---------------------------------------------|------:|----------------------------------------|
| Japanese knee  | type89_grenadelauncher: rifle_grenades      |     7 | 44-45: 23 20 17 14 12 ->               |
| mortar         | medium -> light_mortar medium (L3 20 -> 40) |       | 46 40 35 29 23; 42-43 single 23 -> 46; |
|                |                                             |       | type89_section 143 -> 203              |
| British 2 inch | mortar_mkvii: smoke_only, medium with HE    |     9 | light_mortar_eng 170 -> 49 (43-44:     |
|                | (when_carried); eng cards out of the        |       | 140 -> 49); paratroopers 263 -> 240,   |
|                | hand class light_mortar                     |       | drop 315 -> 288 (para mortar: smoke)   |
| German, US     | unchanged (hand priced)                     |     0 | -                                      |
| all            |                                             |    16 | in 9 unit files                        |

pricecheck --sync rewrote 18 comment lines: the 16 cards and 2 eng paratrooper_platoon_hero comments (member sums
846.97 -> 777.97 and 737.62 -> 668.62, SP cost 7 kept). Each changed card line carries `; 2026-12-05 was cost(N)
(pricetune2, owner: "...")`. rules/robz.rules.inc carries the same rows; no calculator code change. Card by card:
E:\arsenal-tmp\wave23\pricetune2.records.md and BALANCE.md topic 0zzzzzzz9. Nothing run in game: every price here is
[T].

### 11.0 What changed 2026-12-05 (job pricetune)

Owner, 2026-12-05: "Adjust the price-model-current. Sniper should go 30, 30, the follow mg medium. Carbines epcial
can just be carbines high. flame gains 1 mp per skill level. Also japan mortar buy and soviet at rifle buy use the
single buy modifier and then sequence down to half the starting cost after 5 buys."

| group             | model change                           | cards | moves                                       |
|-------------------|----------------------------------------|------:|---------------------------------------------|
| snipers           | MP 30 30 35 45 50 52.5 55 57.5 60 62.5 |    74 | single sniper 105 -> 79 (25 cards)          |
|                   | (L3 on = mg medium)                    |       | 90 -> 75 (8), usa 83 -> 68 (3)              |
|                   |                                        |       | ger2 109 -> 83; rus 2-man 120 -> 100 (4)    |
|                   |                                        |       | rus_guard 2-man 140 -> 105 (2)              |
|                   |                                        |       | 31 squads with a sniper: -10 to -21         |
| flame             | MP 40 41 42 ... 49 (+1 per level)      |    26 | flamers +1 to +4, squads +1 to +5           |
| M3 carbine        | special tier off; m3_carbine high      |     0 | one hero comment line (SP cost kept)        |
| Japan knee mortar | jap_knee 100 87.5 75 62.5 50           |     5 | 44-45: 40 20 20 10 10 -> 23 20 17 14 12     |
|                   | single_buy, no longer hand priced      |       | (x2 stays 20); 42-43 single 90 -> 23        |
| Soviet AT rifles  | rus_at_rifle 100 87.5 75 62.5 50       |     7 | rus 43-45: 44 40 40 35 31 -> 66 58 50 41 33 |
|                   | single_buy (rus, rus_guard)            |       | rus 41-42 47 -> 71; rus_guard 67 -> 101     |
| others            | -                                      |     0 | -                                           |
| all               |                                        |   112 | in 21 unit files                            |

pricecheck --sync rewrote 128 comment lines: the 112 cards, type89mortarinfx2 (price kept at 20) and 14 hero card
comments in 13 vehicle files whose member sums moved (sniper and flame members, the M3 marines; hero point costs
unchanged). Each changed card line carries `; 2026-12-05 was cost(N) (pricetune, owner: "...")`. Calculator:
tools/pricecalc gained the {single_buy} rule (calc.js, model.js, rules.js, pricecalc.js, test section 11);
rules/robz.rules.inc carries the same rows. Nothing run in game: every price here is [T].
Card by card list: E:\arsenal-tmp\wave23\pricetune.records.md (job records) and BALANCE.md topic 0zzzzzzz7.

### 11.1 Job noanchor: anchors dropped

Owner: "No drop the an hors. It all comes from the formula and a few set specialist price". The 20 {anchor} rows
(factors 0.8582 to 1.3595) are gone from price_model.inc and from the calculator; 451 of the 532 calculator priced
cards changed price (8 of them the new Japanese 1942-43 sequence cards); the 153 hand priced cards did not.
"anchor shift" = new total / anchored total of the file group; "vs hand" = new total / the hand prices from before
2026-12-04 (cards with a hand price above 0 only).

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

### 11.2 Job pricemodel (earlier the same day, anchored prices)

| army       | cards moved | new cards | over 15 % | old total | new total | change  |
|------------|-------------|-----------|-----------|-----------|-----------|---------|
| axis_minor | 22          | 0         | 3         | 2276      | 2227      | -2.2 %  |
| eng        | 42          | 0         | 3         | 6105      | 5437      | -10.9 % |
| ger        | 114         | 0         | 44        | 14994     | 16070     | 7.2 %   |
| ger2       | 19          | 0         | 7         | 2364      | 1970      | -16.7 % |
| ger_ss     | 83          | 0         | 18        | 11394     | 11678     | 2.5 %   |
| jap        | 52          | 8         | 12        | 6434      | 6675      | 3.7 %   |
| rus        | 55          | 0         | 24        | 5613      | 6075      | 8.2 %   |
| rus_guard  | 17          | 0         | 1         | 2632      | 2553      | -3.0 %  |
| usa        | 39          | 0         | 1         | 6847      | 6655      | -2.8 %  |
| all        | 443         | 8         | 113       | 58659     | 59340     | 1.2 %   |

The card by card list (hand price before 2026-12-04 -> anchored -> now) is in robz-price-model-moves.md.

## Self-propelled artillery x 1.25 (2026-12-05, job spartcost, N-237)

Owner, 2026-12-05: "Increase self propelled artillery guns mp and CP cost by 25 percent." Hand priced vehicle
cards, changed on the card lines (rule: robz-price-rule.md). All [T], not run in game.

| file                         | card         | MP old -> new | CP old -> new |
|------------------------------|--------------|---------------|---------------|
| eng/vehicles_42.set          | bishop       | 600 -> 750    | 15 -> 19      |
| eng/vehicles_42.set          | m7_eng       | 850 -> 1063   | 15 -> 19      |
| eng/vehicles_43-44.set       | m7_eng       | 920 -> 1150   | 15 -> 19      |
| eng/vehicles_45.set          | bishop       | 600 -> 750    | 15 -> 19      |
| eng/vehicles_45.set          | m7_eng       | 850 -> 1063   | 15 -> 19      |
| ger/vehicles_43.set          | grille       | 850 -> 1063   | 15 -> 19      |
| ger/vehicles_43.set          | wespe        | 800 -> 1000   | 15 -> 19      |
| ger/vehicles_43.set          | hummel       | 1150 -> 1438  | 20 -> 25      |
| ger/vehicles_44.set          | wespe        | 750 -> 938    | 15 -> 19      |
| ger/vehicles_44.set          | grille       | 1040 -> 1300  | 15 -> 19      |
| ger/vehicles_44.set          | hummel       | 1280 -> 1600  | 20 -> 25      |
| ger/vehicles_45.set          | grille       | 850 -> 1063   | 15 -> 19      |
| ger/vehicles_45.set          | wespe        | 800 -> 1000   | 15 -> 19      |
| ger/vehicles_45.set          | hummel       | 1150 -> 1438  | 20 -> 25      |
| ger2/vehicles_all.set        | wespe_ger2   | 750 -> 938    | 15 -> 19      |
| ger2/vehicles_all.set        | sdkfz138_1   | 850 -> 1063   | 15 -> 19      |
| ger_ss/vehicles_43.set       | wespe_ss     | 800 -> 1000   | from wespe    |
| ger_ss/vehicles_43.set       | hummel_ss    | 1150 -> 1438  | from hummel   |
| ger_ss/vehicles_44.set       | wespe_ss     | 750 -> 938    | from wespe    |
| ger_ss/vehicles_44.set       | hummel_ss    | 1280 -> 1600  | from hummel   |
| ger_ss/vehicles_45.set       | wespe_ss     | 800 -> 1000   | from wespe    |
| ger_ss/vehicles_45.set       | hummel_ss    | 1150 -> 1438  | from hummel   |
| jap/vehicles_all.set         | ho-ni2       | 780 -> 975    | 20 -> 25      |
| jap/vehicles_all.set         | ho-ro        | 960 -> 1200   | 25 -> 31      |
| rus/vehicles_42.set          | su122        | 700 back      | 15 back       |
| rus/vehicles_43.set          | su122        | 600 back      | 10 back       |
| rus/vehicles_43.set          | su152        | 900 back      | 15 back       |
| rus/vehicles_43.set          | isu152       | 1000 back     | 20 back       |
| rus/vehicles_44-45.set       | su122        | 550 back      | 10 back       |
| rus/vehicles_44-45.set       | su152        | 750 back      | 15 back       |
| rus/vehicles_44-45.set       | isu152       | 900 back      | 20 back       |
| rus_guard/vehicles_43-45.set | su122_guard  | 650 back      | from su122    |
| rus_guard/vehicles_43-45.set | isu152_guard | 1000 back     | 25 back       |
| usa/vehicles_42.set          | np_t19       | 720 -> 900    | 15 -> 19      |
| usa/vehicles_42.set          | m7           | 765 -> 956    | 15 -> 19      |
| usa/vehicles_42.set          | m12gmc       | 1125 -> 1406  | 20 -> 25      |
| usa/vehicles_43-45.set       | np_t19       | 720 -> 900    | 20 -> 25      |
| usa/vehicles_43-45.set       | m7           | 920 -> 1150   | 20 -> 25      |
| usa/vehicles_43-45.set       | m12gmc       | 1350 -> 1688  | 25 -> 31      |
| vehicles_x.set               | m12gmc_vet   | (hero card)   | 20 -> 25      |

Rounding of CP: 15 -> 19 is +26.7 %, 10 -> 13 is +30 %, 25 -> 31 is +24 %, 20 -> 25 exact.
Side effects through content CP: two_m7_priest_artillery_tanks_hero (2 x m7) 30 -> 38 (1942), 40 -> 50 (43-45);
isu_122_hero in rus/vehicles_43.set and rus_guard/vehicles_43.set uses the isu152 entity: 20 -> 25 [I], back to
20 with the correction below.

Correction 2026-12-05, owner: "SU and ISU series were not to be included in those changes. This is specifically
about units that were in the artillery tab and had range past 250". Class now: card in the Artillery tab (button
v22) and weapon range past 250 (largest fire mode, the _2 indirect weapon included). The rows marked "back" above
(SU-122, SU-152, ISU-152, button v2) carry their old cost and CP again. Ranges of the cards kept [V data]: Bishop
410, M7 and T19 380, M12 650, Wespe 350, Grille and Sd.Kfz 138/1 280, Hummel 440, Ho-Ni II 360, Ho-Ro 290.

Owner, same day: "it also includes US veterans". US hero cards, cost in hero points x 1.25, nearest whole; their CP
comes from the base card (content) and rose with it:

| file                   | card                               | hero points | CP old -> new          |
|------------------------|------------------------------------|-------------|------------------------|
| usa/vehicles_42.set    | two_m7_priest_artillery_tanks_hero | 13 -> 16    | 30 -> 38 (2 x m7)      |
| usa/vehicles_43-45.set | two_m7_priest_artillery_tanks_hero | 14 -> 18    | 40 -> 50 (2 x m7)      |
| usa/vehicles_43-45.set | one_veteran_155mm_gmc_m12_hero     | 12 -> 15    | 20 -> 25 (m12gmc_vet)  |

No other US veteran card of these vehicles. Other armies: no veteran or hero card of a raised vehicle (the
veteran cards found are tanks, tank destroyers and towed guns), nothing raised.

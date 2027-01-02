# RobZ Realism: the price rule (buy card prices and their ;{price} lines)

Owner, 2026-12-04: "no you edited the wrong breed numbers. You are changing the commented line above which is the
numbers soon to be implemented. In fact just implement them and then put the old price as a comment. Keep the old
comment line but have a rule to keep it updated when actual prices change." (job priceimpl, notes N-188)

## What the comment line is

Above each priced buy card in `resource/set/multiplayer/units/<side>/*.set` sits one line from the price
calculator (ARSENAL `tools/pricecalc`):

    ;{price {rule squad} {members 163.71} {cost 164}}
    ("squad_7" side(ger) name(grenadiers_42) ... cost(164) fore(1.0))

| field              | meaning                                                                      |
|--------------------|------------------------------------------------------------------------------|
| {rule}             | squad, single (one man), sequence (buy k of a family), hero_squad (points)    |
| {members}          | sum of the member soldiers MP from the price model (price_model.inc)          |
| {mult}             | single buy factor (1.15)                                                      |
| {scale} {modifier} | card scaling from a model modifier or a card_price line (ger2 0.8, rus 0.88)  |
| {add} {add_price}  | transport add-on (para drop, half-track)                                      |
| {step} {of} {percent} {base} {avg} | sequence cards: buy k costs base x percent / 100              |
| {cost}             | the price the card has: MUST equal the live cost(N) of the card line          |
| {manual} {calc N}  | the live price was set by hand; {calc} = what the calculator says instead     |
| {hand "class"}     | hand priced specialist class of price_model.inc: the live price is the price  |
| ({anchor "id" F})  | gone: army / year anchor factor of job pricemodel, dropped 2026-12-05 later   |
| {crew_out ...}     | transport driver left out of the member sum (the add-on includes him)         |
| {side_factor} ...  | side factor rule: {base} = price other sides pay, {factor} 1.5 (ger2 only)    |
| {single_buy "id"}  | single buy rule: the card takes the single {mult} as a sequence buy or a team |

The whole current model, every term with its numbers and worked examples: robz-price-model-current.md
(jobs pricemodel and noanchor, 2026-12-05). Card moves: robz-price-model-moves.md.

Hero cards are paid in hero points: their {cost} is the live point cost, never the MP sum.
A trailing `; 2026-12-04 was cost(N)` on a card line = its price before job priceimpl.
Soldier rows in soldiers.set (`;{price {class ...}}`, `{rule special}`, `{rule sole}`) are not part of this rule:
their live value is a shared level_N define, not one number per row (N-188).

## The rule

1. Live price and comment {cost} are always equal.
2. After ANY change to a card price, a card member list, a soldier load (breed, item) or price_model.inc run

       node build/pricecheck/pricecheck.js --sync
       node build/pricecheck/pricecheck.js --check

   --sync rewrites the comment of each card the calculator now prices differently (since the last sync), marks
   a live price changed by hand as {manual}, adds missing lines, and updates build/pricecheck/pricecheck.state.json.
   --check fails (exit 1) while a live price differs from its comment {cost} or a priced card has no line:
   then set the live price to the new {cost}, or keep the hand price (the next --sync marks it {manual}).
3. Commit the unit lists and pricecheck.state.json together.
4. Write the old price as `; <date> was cost(N)` on the card line when a live price changes.

Needs node and the ARSENAL tools (C:\dev\as64\src\tools, or --tools / env PRICECHECK_TOOLS).
Always give the calculator the game folder (--game / env AS2_GAME). Without it the base-game Type 3 AT grenade counts 0
and Japanese cards come out 1 or 2 MP low; that happened twice on 2026-12-11. pricecheck.js warns since 2026-12-23.
{manual} needs an owner ruling. A card whose mark had none was skipped by the re-price of 2026-12-11 and drifted; the
marks without a ruling were removed 2026-12-23 (BALANCE.md 0zzzzzzzzzD). Left: riflemans_t96_4 and riflemans_4 (100),
tunnel_digger (150; with AS64's own tunnels 2 men for 120).

## Hand priced specialist cards

Owner, 2026-12-04: "Things like miners, light mortars, and tankmen, radiomen, mine disposals in the singlebuys
  are manually priced since they are specialist equipment." (job specprice, N-198)

Six groups keep the hand price they had before job priceimpl (commit 5aef2c0e2), 148 card lines:
miners (ap / at miners, 40), tank crew (tankmans, elite_tankmans, tankcrew, vet_tankcrew, 37), light mortar team
(light_mortar_eng / _ger, 5_cm_granatwerfer_36, jap type89mortarinf, 20), mine disposal (2-man sappers, 19),
vehicle crew (vehic_supporter, 19), radioman (call-in singles, 13). Five more cards of these kinds were already
{manual}: jap type89mortarinfx3 / x4 / x5, usa/squads_42 radioman_105 and radioman_155.
How they are marked (since 2026-12-05, job pricemodel): price_model.inc names six {hand_priced} classes by card name
(miners, tank_crew, light_mortar, mine_disposal, vehicle_crew, radioman). The calculator keeps their live price and
writes ;{price {rule R} {hand "class"} {cost N}}; 153 card lines (the 148 above + the 5 that were {manual}).
Before that the comment held {cost <hand price>} {manual} {calc N}; {manual} is still what --sync writes for any
other card whose live price is changed by hand.
Since 2026-12-05 (job pricetune) the 6 Japanese knee mortar cards (type89mortarinf, x2 - x5) are no longer hand
priced: light_mortar holds 17 cards and the six classes 147 (section "Single buy sequences" below).
Since 2026-12-05 (job pricetune2) the 5 British 2 inch cards (light_mortar_eng) are formula priced too: light_mortar
holds the 12 German 5 cm cards and the six classes 142 (section "Light mortars" below).
Why the calculator is far off here [V calculator output, price_model.inc]: it prices mines (ap_mine, at_mine),
mine detectors, demolition charges and hedgehog kits at 0, and a tankman carries only a pistol (pistol flat 0).
Owner answer "none for now" (2026-12-05): snipers, AT launchers, AT rifles, flamethrowers, engineer squads with
special kit and the lunge mine stay calculator priced (devils_brigade: radio price set by the owner, below).

## No anchors; the step cap (2026-12-05, jobs pricemodel and noanchor)

Job pricemodel (plan step 1) scaled every calculator-priced card of an army and year so that one standard rifle
squad kept its hand price. Owner, 2026-12-05, later: "No drop the an hors. It all comes from the formula and a few
set specialist price". Job noanchor removed the anchors from price_model.inc and the calculator: every card price is
the formula alone, except the six hand priced specialist classes. A calculator price more than 15 % [E] from the
live price is listed by the calculator as STEP_OVER_CAP for review (plan step 2); it does not block the change.

### devils_brigade: the radio at the 60 mm price

Owner, 2026-12-04: "the radioman for devils uses the 60mm price for the radio."
usa/squads_42.set devils_brigade(usa) now costs 255:
11 men at the calculator price 235.38 + the radioman at the 60 mm radio price 20 (price_model.inc radio tier "60",
MP 20 [V]) = 255.38, squad rule, no scale -> 255; marked {manual} {calc 435}. The calculator says 435 because the
1942 breed devil_brigade_radio carries mortar_flaergun, which the rules put in radio tier "81" (MP 200, sole rule).
The 43-45 card is already 255: its usa_devil_brigade_radio carries mortar_60_flaregun.
Done 2026-12-05 (job pricemodel): the general form below is now in the model and the rules,
{call_in_breed "usa/devil_brigade_radio" {tier "60"}}; the card is calculator priced again: 255.38 -> 255 in both
files since job noanchor (with the anchors it was 256 for 1942 and 247 for 43-45). {manual} is gone.
The options as written on 2026-12-04:
- data only, in price_model.inc: a fixed-price block {special "radio_60_devils" {label "owner 2026-12-04: devils
  radio at the 60 mm price"} {mp 20} {cp 5} {cw 5} {breeds "usa/devil_brigade_radio"}}; a {special} breed wins
  over weapon and sole pricing [V pricecalc.js:370], result 255 [I not run].
- general form, in tools/pricecalc/rules/robz.rules.inc: a radio is priced by the calibre the squad radio is meant
  to call, not by the flare gun item; needs a new rules line such as {call_in_breed "usa/devil_brigade_radio"
  {tier "60"} {why "owner 2026-12-04"}} (rules.js has no breed-level tier line today [V rules.js header]).
- or give the 1942 breed the 60 mm flare gun (mortar_60_flaregun) like the 43-45 breed: changes play, owner call.

## Self-propelled artillery cards: MP cost and CP x 1.25 (2026-12-05, job spartcost)

Owner, 2026-12-05: "Increase self propelled artillery guns mp and CP cost by 25 percent." (notes N-237)

Path used: the card values themselves. Vehicle and gun cards are hand priced and price_model.inc / the
calculator do not cover them (no ;{price} line, pricecheck counts infantry cards only), so a factor in the model
would do nothing. The rule, repeatable for any new card of the class:

    new cost(N)   = round(old cost x 1.25)     nearest whole, half up (850 -> 1062.5 -> 1063)
    new points(N) = round(old points x 1.25)   the card CP; 10 -> 13, 15 -> 19, 20 -> 25, 25 -> 31

- The class (corrected 2026-12-05): a self-propelled vehicle card in the Artillery tab of the buy panel (button
  v22) whose weapon range is past 250, the largest range of its fire modes including the "<gun>_2" indirect
  weapon [V data]. Owner: "SU and ISU series were not to be included in those changes. This is specifically
  about units that were in the artillery tab and had range past 250". The SU-122, SU-152 and ISU-152 cards
  (rus, rus_guard, button v2) went back to their old cost and CP the same day.
- Owner, same day: "it also includes US veterans": the US veteran / hero cards of the class vehicles get x 1.25
  on their cost (hero points, nearest whole) and on CP.
- Rocket launchers, mortar carriers and other cards in the tab with range past 250 were not raised (owner
  question in N-237).
- Answered 2026-12-05 (job answers193), owner: "189 only increase the cp by 25 percent": those cards (Katyusha
  family, BM-31, 3 inch carrier, Sd.Kfz 250/7, Karl, Panzerwerfer, Isuzu mortar truck, Ha-To, M4 halftrack,
  Calliope, zgkw303f) got points() x 1.25 only, cost unchanged; vehicles_x.set zgkw303f cp 15 -> 19 and
  karlthor cp 25 -> 31 (Karl hero card, hero points kept). Table: BALANCE.md 0zzzzzo.
- Card CP = the sum of its content (mp_unit.cpp 215-247 [V code]): a unit_tank card adds its own points() and
  its crew (tankman cp 0). A *_info_sided / *_sided card (ger_ss wespe_ss, hummel_ss, rus_guard su122_guard)
  has no points of its own: it takes the CP of the base card of the same vehicle, so only its cost was changed.
  The veteran M12 hero card takes its CP from vehicles_x.set {"m12gmc_vet" ... cp(20)}: now cp(25).
- score() (kill score) was left as it was. Hero point costs x 1.25 after the US veterans answer: two M7 hero
  13 -> 16 (1942) and 14 -> 18 (1943-45), veteran M12 hero 12 -> 15.
- Each changed card line carries `; 2026-12-05 owner: "..." - ... was cost(N) points(N)`.
- Full card table: robz-price-model-current.md section "Self-propelled artillery x 1.25".

## Ostfront = ger2: engineering truck and mine disposal at 1.5 x other sides (2026-12-05, job ostengineer)

Owner, 2026-12-05: "Add missing shovels to ostfront engineering truck, its engineering truck and mine disposal experts
should be 150% of other factions prices", then "ostfront is ger2. Add a rule to this".

Standing rule: "Ostfront" (also "Ost front", "Osfront") is the side ger2. The ger2 engineering truck
(blitz3_6eng_ger2) and the ger2 mine disposal experts (sappers, 2 men) cost 1.5 x what the other sides pay for the
same card kind in the same years. The calculator works it out: price_model.inc
{side_factor "ger2_ostfront_engineers" {sides "ger2"} {classes "engineer_truck" "mine_disposal"} {factor 1.5}}.
Base = the most common live price of that class on the other sides in the card years (file name years, else the
year tags); a hand priced class, so the base is itself a set specialist price. engineer_truck is a new hand priced
class of vehicle cards ({vehicles 1}). The sappers comment line reads
  ;{price {rule squad} {hand "mine_disposal"} {side_factor "ger2_ostfront_engineers"} {base 70} {factor 1.5} {cost 105}}
The truck is a vehicle card: no comment line; its card line comment names the rule, and score = cost (BALANCE 0b).
If another side changes its sapper or truck price, rerun the calculator and set the two ger2 cards again.

## Single buy sequences: Japanese knee mortar, Soviet AT rifles (2026-12-05, job pricetune)

Owner, 2026-12-05: "Adjust the price-model-current. Sniper should go 30, 30, the follow mg medium. Carbines epcial
can just be carbines high. flame gains 1 mp per skill level. Also japan mortar buy and soviet at rifle buy use the
single buy modifier and then sequence down to half the starting cost after 5 buys."

Rule: a card named by a {single_buy} row of price_model.inc takes the single buy multiplier of section 7.1 of
robz-price-model-current.md even when it is a sequence buy or a 2-man team; the deciding man is the member whose
class comes first in main_priority. On a sequence the multiplier is part of buy 1, so every later buy follows it.
Rows: {single_buy "jap_knee_mortar" {sides "jap"} {cards "^type89mortarinf"}} (rule regular 1.15) and {single_buy
"soviet_at_rifle" {sides "rus" "rus_guard"} {cards "^at_rifles(v[2-5])?$"}} (rule sniper_flame_at_rifle 1.5). Their
sequence families jap_knee and rus_at_rifle run 100 87.5 75 62.5 50 percent of buy 1 (half after 5 buys); past buy 5
the last value repeats. A card of these kinds that is not a sequence (jap 42-43 knee mortar, rus 41-42 and rus_guard
AT rifles) is priced as buy 1. The comment line names the row:
  ;{price {rule sequence} {members 44.25} {single_buy "soviet_at_rifle"} {mult 1.5} {step 2} {of 5} {percent 87.5}
   {base 66.38} {cost 58} ...}
Same day, same job: snipers medium MP 30 30 35 45 50 52.5 55 57.5 60 62.5 (L3 on = mg medium), flame medium MP 40 41
... 49, m3_carbine in carbines high (the carbines special tier commented out). Tables and card moves:
robz-price-model-current.md sections 3, 7.4 and 11.0; BALANCE.md 0zzzzzzz7.

## Light mortars: knee mortar and British 2 inch by formula, German and US fixed (2026-12-05, job pricetune2)

Owner, 2026-12-05: "no the knee mortar is light_mortar medium. as is the british 2 in if it has he. The Germand and
American light mortars are fixed price"

- Japanese knee mortar (item type89_grenadelauncher, the Type 89 grenade discharger): weapon group light_mortar, tier
  medium (MP 34 34 40 43 46 49 51 54 57 60). Every card whose members carry it is formula priced; the single buy
  family of job pricetune stays: buy 1 = formula x single buy multiplier, then 100 87.5 75 62.5 50 %.
- British 2 inch (item mortar_mkvii): light_mortar medium when the man carries HE rounds for it ("ammo mortar50 eng
  fg"), else tier smoke_only: {when_carried "mortar_mkvii" "mortar50 eng fg"} in price_model.inc, the form the
  rifle grenade launchers use. The British cards (light_mortar_eng) are formula priced: a 2-man team = member sum,
  mult 1; a one-man card would take the single buy rule of section 7.1 of robz-price-model-current.md by level.
- German 5 cm (light_mortar_ger, 5_cm_granatwerfer_36_ss / _ger2): hand class light_mortar, price kept. The US
  60 mm (60mm_brandt_usa) is a gun card: hand priced by the vehicle rule, never by the calculator.
- A new light mortar item: put it in light_mortar (medium, or smoke_only with a {when_carried} HE line), rerun the
  calculator, write the costs, pricecheck --sync and --check.
Card table: robz-price-model-current.md section 11.00; BALANCE.md 0zzzzzzz9.

## Mortars of 107 to 150 mm and rocket launchers over 10 rockets x 1.25 (2026-12-23, job mortarmlrs)

Owner 2026-12-23: "In robz. Increase the cost of 107/4.2 through 150mm mortars as well as all mlrs with more than 10
rockets by 25 percent in mp, sp, and CP. Increase the cost of their ammo by 50 percent rounded up. Leave nothing to
interpretation. Double the mp price formula addition for halfatracks that have 50 cals like the US mechanized infantry"

- Class: a mortar with a bore of 107 to 150 mm, or a launcher whose full load ({filling "..." N}) is more than 10 rockets.
- MP, SP and CP x 1.25, nearest whole, halves up, as the self-propelled artillery above. Kill score = the new MP price.
- A towed launcher: the launcher x 1.25, its tractor as before.
- Their resupply rows: {value} x 1.5, rounded up.
- A new unit of the class is priced at its level with these cards; the 1.25 is not applied a second time.
- 2026-12-24 owner: "do it": the 8 cm Raketen-Vielfachwerfer (zgkw303f) costs the same as the BM-8-48, 813 MP (was 938). Its CP went by the same
  factor, 24 -> 21. BALANCE.md 0zzzzzzzzz5.
- Half-track addition of the formula: 116 for a half-track with a .50 cal (was 58), 50 for the Sd.Kfz. 250 and 251.
Tables: BALANCE.md 0zzzzzzzzzC.

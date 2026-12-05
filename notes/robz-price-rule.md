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

## Hand priced specialist cards

Owner, 2026-12-04: "Things like miners, light mortars, and tankmen, radiomen, mine disposals in the singlebuys
  are manually priced since they are specialist equipment." (job specprice, N-198)

Six groups keep the hand price they had before job priceimpl (commit 5aef2c0e2), 148 card lines:
miners (ap / at miners, 40), tank crew (tankmans, elite_tankmans, tankcrew, vet_tankcrew, 37), light mortar team
(light_mortar_eng / _ger, 5_cm_granatwerfer_36, jap type89mortarinf, 20), mine disposal (2-man sappers, 19),
vehicle crew (vehic_supporter, 19), radioman (call-in singles, 13). Five more cards of these kinds were already
{manual}: jap type89mortarinfx3 / x4 / x5, usa/squads_42 radioman_105 and radioman_155.
How they are marked: the comment line holds {cost <hand price>} {manual} {calc <calculator price>} (written by
--sync), the card line ends "; 2026-12-04 hand price kept (owner: ...); calculator said N". --sync keeps {manual}
and the live price while the calculator price differs from it; --check compares {cost} with the live price.
Why the calculator is far off here [V calculator output, price_model.inc]: it prices mines (ap_mine, at_mine),
mine detectors, demolition charges and hedgehog kits at 0, and a tankman carries only a pistol (pistol flat 0).
Not decided by the owner (left at the calculator price): snipers, AT launchers, AT rifles, flamethrowers,
engineer squads, lunge mine (devils_brigade: radio price set by the owner, below).

### devils_brigade: the radio at the 60 mm price

Owner, 2026-12-04: "the radioman for devils uses the 60mm price for the radio."
usa/squads_42.set devils_brigade(usa) now costs 255:
11 men at the calculator price 235.38 + the radioman at the 60 mm radio price 20 (price_model.inc radio tier "60",
MP 20 [V]) = 255.38, squad rule, no scale -> 255; marked {manual} {calc 435}. The calculator says 435 because the
1942 breed devil_brigade_radio carries mortar_flaergun, which the rules put in radio tier "81" (MP 200, sole rule).
The 43-45 card is already 255: its usa_devil_brigade_radio carries mortar_60_flaregun.
Rule change that would make the calculator give 255 by itself (not made; tools repo and model left as they are):
- data only, in price_model.inc: a fixed-price block {special "radio_60_devils" {label "owner 2026-12-04: devils
  radio at the 60 mm price"} {mp 20} {cp 5} {cw 5} {breeds "usa/devil_brigade_radio"}}; a {special} breed wins
  over weapon and sole pricing [V pricecalc.js:370], result 255 [I not run].
- general form, in tools/pricecalc/rules/robz.rules.inc: a radio is priced by the calibre the squad radio is meant
  to call, not by the flare gun item; needs a new rules line such as {call_in_breed "usa/devil_brigade_radio"
  {tier "60"} {why "owner 2026-12-04"}} (rules.js has no breed-level tier line today [V rules.js header]).
- or give the 1942 breed the 60 mm flare gun (mortar_60_flaregun) like the 43-45 breed: changes play, owner call.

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

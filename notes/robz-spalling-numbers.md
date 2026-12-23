# Spalling: are the effects accurate? (2026-12-22)

Owner: "Are the numbers in effects of a spalling accurate?", then "Spalling you are looking at side effects causes not the chnace".
So this note is about what happens AFTER a spall. The chance of a spall stays as it is.
Last word: "The effects were to account for the target hit, location, and the shell size as everything else does".
Open item N-870. **State: approved 2026-12-22 (owner: "yes and do the spall plan, just don't break the other systems"), being built.** Method: scripts read line by line, sources searched, one reader
judged, another tried to disprove it. Nothing was run in the game. No source gives a rate per spall: every new number is an estimate.

## Short answer

- Heavy tanks: the crew numbers are about right.
- Medium tanks: crew losses somewhat high, ammunition fire too high.
- Light tanks: far too deadly. A big AP shell that FAILS kills more men (2.5 of 5) than one that goes through (2.15 of 5).
- Today the target counts only as light, medium or heavy, and the place hit does not count at all. The plan below uses the target
  (real plate), the place and the shell size.
- All seats are hit alike, wherever the shell struck. Real fragments fly in a cone behind the hit.

## Each effect

| effect                          | now                                         | verdict                                    |
|---------------------------------|---------------------------------------------|--------------------------------------------|
| Men killed, light tank          | 20 / 30 / 50 / 60 % per seat, HE 70 %       | much too high                              |
| Men killed, medium tank         | 10 / 15 / 20 / 25 %, HE 20 / 30 / 40 %      | somewhat high                              |
| Men killed, heavy tank          | 5 / 10 / 15 / 20 %, HE 10 / 20 / 30 %       | about right                                |
| Second HE roll for every seat   | 0.7 x the seat value, even with no spall    | too high, remove                           |
| Crew shock                      | 5 to 11 s, driving back after half of it    | real shock lasts longer; fine for play     |
| Ammunition fire, light tank     | about 21 to 43 % of spalls at base load     | much too high                              |
| Ammunition fire, medium tank    | 0 to 45 %                                   | too high                                   |
| Ammunition fire, heavy tank     | AP 0 to 9 %, HE 0 to 27 %                   | AP about right, large HE too high          |
| What an ammunition fire does    | fire, crew climbs out, burns out or         | realistic, keep                            |
|                                 | explodes 10 to 90 s later (10 to 40 %)      |                                            |
| Knock-out by HE spall           | 6 to 22.5 %                                 | no case found for 89 to 105 mm; one trial  |
|                                 |                                             | shot for 122 mm. The redesign plan already |
|                                 |                                             | drops it                                   |
| Gun damaged                     | never                                       | missing; best supported part damage        |
| Turret stuck                    | never by AP spall; HE has it in the wear    | weak support, small chance at most         |
| Sights, radio                   | never                                       | real, but the script cannot do it          |
| Fuel fire                       | never                                       | right, no case found                       |

Percent order: small / medium / big / very big AP; HE 89 to 105 mm / 122 mm / 149 mm and more.

## Proposal (approved 2026-12-22): by target, place and shell size

**Rule:** a spall does a fraction of what the SAME shell does when it goes through the SAME place of that tank.

    fraction = shell base x plate step, never above 0.55

| part of the rule | what sets it                                                                                                 |
|------------------|--------------------------------------------------------------------------------------------------------------|
| Shell size       | base by the shell energy class already on the shell (owner 113.2: highvel tags), and the penetration row of   |
|                  | that very shell (its shell_small / medium / big / verybig / maximum tag)                                     |
| Target           | plate step from the real plate at the place hit, by the tags of the unit (hull sgf_ sgs_ sgr_, turret sgtf_  |
|                  | sgts_ sgtr_): shell thinner than the plate x0.85, up to twice the plate x1, more x1.2                        |
| Place            | hull hit: the hull seat table of the penetration (driver most); turret hit: the turret table (gunner most);  |
|                  | engine hit: nobody dies                                                                                      |

| shell base                      | AP   | HE                                                                                     |
|---------------------------------|------|----------------------------------------------------------------------------------------|
| energy small (57 mm, 76 mm F-34)| .15  |                                                                                        |
| energy medium (75 L/48, 88 L/56)| .25  |                                                                                        |
| energy big (88 L/71, 90 mm)     | .35  |                                                                                        |
| energy very big (100, 122, 152) | .45  |                                                                                        |
| 89 to 105 mm                    |      | .25                                                                                    |
| 114 to 128 mm                   |      | .45                                                                                    |
| 149 mm and more                 |      | .45, one crew roll only: today safety_bighe.inc rolls the crew once more                |

HE does not spall on thin plate: up to 50 mm (89 to 105 mm shells), 60 mm (114 to 128) and 70 mm (149 and more) it counts as a
burst inside the plate (owner 14.2) and the wear system does the damage. So T-70, Pz II L and T-34 never get an HE spall.

**But the crew is hurt there too** (owner: "Why would the t34 no spall against he?", then "yes"). Before, a T-34 crew was never hurt by
a 105 or 122 mm HE hit on the hull, while a Tiger I crew was. So a burst inside the plate now gives the crew effects (men, shock) at
the highest step: .30 for 89 to 105 mm, .54 for 114 to 128 mm, by the place hit. Only the crew: gun, turret, engine and ammunition
stay with the wear system. 149 mm and more keeps its own crew rule. Estimates.

Chance per man, driver / gunner / loader / commander / second gunner (work/spall/plan4.js, all 302 tanks, all shells):

| shell and place               | T-34 1941                 | Pz IV H                   | Tiger I                   | now: T-34 and Pz IV / Tiger I |
|-------------------------------|---------------------------|---------------------------|---------------------------|-------------------------------|
| 76 mm F-34, hull front        | 15 / 3 / 5 / 3 / 3        | 13 / 3 / 4 / 3 / 3        | 13 / 3 / 3 / 3 / 3        | 10 / 5 each                   |
| 75 mm L/48, hull front        | 25 / 5 / 8 / 5 / 5        | 21 / 4 / 6 / 4 / 4        | 21 / 4 / 5 / 4 / 4        | 15 / 10 each                  |
| 88 mm L/56, hull front        | 30 / 8 / 11 / 8 / 8       | 25 / 6 / 9 / 6 / 6        | 21 / 5 / 6 / 5 / 5        | 15 / 10 each                  |
| 88 mm L/56, turret side       | 8 / 30 / 8 / 11 / 11      | 8 / 30 / 8 / 11 / 11      | 6 / 25 / 6 / 8 / 8        | 15 / 10 each                  |
| 100 mm Soviet, turret side    | 14 / 54 / 14 / 19 / 19    | 14 / 54 / 14 / 19 / 19    | 11 / 45 / 11 / 14 / 14    | 25 / 20 each                  |
| 105 mm HE, hull front         | no spall                  | 25 / 6 / 9 / 6 / 6        | 21 / 5 / 6 / 5 / 5        | 31 / 16 each                  |
| 122 mm HE, hull front         | no spall                  | 45 / 14 / 18 / 14 / 14    | 45 / 14 / 16 / 14 / 14    | 45 / 31 each                  |

Checked over every tank and shell: a spall never does more than 55 % of what the same shell does when it goes through.
"Killed" stands for dead or badly wounded, until the injury system exists.

Other effects, all x the same fraction:

| effect                | rule                                                                                                       |
|-----------------------|------------------------------------------------------------------------------------------------------------|
| Ammunition fire       | chance of the penetration rule (place and load) x fraction x 0.4; AP small: none. Full load, step x1:      |
|                       | 4 % medium, 6 % big, 8 % very big. Engine hit: none                                                        |
| Gun damaged           | turret front hit: 0.25 x fraction, repairable                                                              |
| Turret stuck 30 s     | turret hit, AP only: 0.4 x fraction (HE has it in the wear system)                                         |
| Engine stalls 10 s    | engine hit, AP only: 0.4 x fraction (HE has it in the wear system)                                         |
| Shock                 | the time of today, never shorter; a turret hit stops turret and guns, not the driving. 149 mm HE: its own  |
|                       | rule only                                                                                                  |
| Knock-out by HE spall | removed, as robz-safety-redesign-plan.md already says                                                      |
| Second HE seat roll   | removed (0.7 x, runs even without a spall); a turret break by HE and a spall never both roll the crew      |

**One weak spot.** No tank carries its own ammunition rack tags. The rack place is a guess by class (safety_fire.inc 88-96), and
one rack zone lies behind nearly every place. So ammunition fire will follow the place hit only when each tank gets rack tags;
48 of 302 tank files name an ammunition volume that could give them. This would sharpen penetrations as well.

What the build needs: the shell_* size kept as a tag at the hit (today AP and HE share one), a plate lookup for AP (the wear one
is for HE only), four ready-made value sets because a script cannot multiply by a tag, a turret-only shock, and the 100 mm Soviet
HE shell must spall once, not twice. Armoured cars: no spall today, none added. Casemates use their hull plates.

Estimates: every base, step, cap and part figure. The sources only give the direction (bigger shell worse, men near the hit most).

## Beside spalling (light tanks, owner decides)

These matter more on light tanks than spalling does:

- HE of 89 to 105 mm on the hull wrecks the tank at once in 80 % of hits (tank_light.inc 1898).
- AP that does not go through breaks the engine in 20 to 40 % of hull hits.
- When a turret breaks, gunner, loader and commander each die at 50 % (tank.inc 2060), unless the player drives the tank himself.

## Sources for the effects

| source                                       | what it shows                                                                              |
|----------------------------------------------|--------------------------------------------------------------------------------------------|
| British trial on a Comet, 1963 [1]           | three squash-head hits: turret crew out of action, gun unserviceable in two, turret still  |
|                                              | turned. This shell is built to throw metal, so it is the upper limit                       |
| Soviet trial on a Tiger I [2]                | 76 mm hits that fail often put the crew out; 85 mm also breaks mechanisms and sights; no   |
|                                              | count                                                                                      |
| Soviet trial on a Tiger II, 122 mm HE [3]    | spalling 300 x 300 mm, burst welds, fire inside. Another page says the flame came in       |
|                                              | through the machine gun mount                                                              |
| Soviet trial on a Tiger II, 100 mm [4]       | crew judged unfit for 20 to 30 minutes; nobody was aboard                                  |
| Churchills in combat, 1942 [5]               | jammed turrets and guns out of action from hits; spalling is not named                     |
| British trial on a Conqueror, 1957 [6]       | hits that DID go through: men hit only inside a cone; used as a ceiling                    |

[1] https://archive.org/stream/DTIC_AD0348021/DTIC_AD0348021_djvu.txt
[2] https://www.tankarchives.com/2019/05/t-34s-vs-tiger.html
[3] https://www.tankarchives.com/2013/03/is-2-vs-german-big-cats.html
[4] https://www.tankarchives.com/2020/12/king-tiger-battlefield-penetration.html
[5] https://www.tankarchives.com/2023/03/prime-minister-on-front-lines.html
[6] https://archive.org/stream/DTIC_ADA474293/DTIC_ADA474293_djvu.txt

The Tiger I report [2] is the best argument against going low. No case was found of an ammunition fire started by spall alone.

## Kept for later: the chance of a spall (the owner did not ask for this)

An earlier version of this note judged the chance. It is not part of the proposal. The sources found for it:

| source                                                                                   | what it shows                                                          |
|------------------------------------------------------------------------------------------|------------------------------------------------------------------------|
| Soviet survey 1942, T-34, 534 hits [c1] [c2]                                               | spalling 0.6 % of all hits, about 1 % of the hits that failed; with     |
|                                                                                          | cracks and broken pieces about 3 %. Mostly shells of 50 mm and smaller |
| Soviet plate trials [c3]                                                                  | damage on the back starts at about 90 to 97 % of the speed that goes    |
|                                                                                          | through; on thin plate at 77 to 90 %                                   |
| Soviet trial against the Tiger II [c4] [c5] [c6]                                            | 100 and 122 mm AP that failed: about 16 hits, 2 threw a piece inside;   |
|                                                                                          | a 122 mm HE hit burst welds. The plate was brittle                     |
| British survey 1945 [c7]                                                                  | 9 % (30) of tank crew losses came from hits that did not go through.    |
|                                                                                          | Seen only as a search extract, not read at the source                  |

[c1] https://www.tankarchives.com/2013/05/soviet-armour-quality.html
[c2] https://t34inform.ru/doc/1942-11-03_NII-48_T-34.html
[c3] https://www.tankarchives.com/2017/11/t-34-armour-research.html
[c4] https://www.tankarchives.com/2013/03/is-2-vs-german-big-cats.html
[c5] https://www.tankarchives.com/2020/11/an-overloaded-big-cat.html
[c6] https://www.tankarchives.com/2020/12/king-tiger-battlefield-penetration.html
[c7] https://tanks-encyclopedia.com/british-tank-losses-march-to-may-1945-the-war-in-north-west-europe/

One fault seen there: the 100 mm Soviet HE shell (bullet100.rus.fg.ammo) carries two size tags and rolls for spalling twice.

## Built 2026-12-22

- Built and checked off game, not run in the game [T]. Six tanks x nine shells x five places match the plan.
- Two expected differences: 152 mm HE on plates up to 70 mm has no spall, only the single crew roll of safety_bighe.inc; and the
  StuG superstructure (volume turret, part body) uses hull seats and hull plates.
- safety_spall.inc is generated. When a pierce_*__kill_* number in tank_light.inc, tank_medium.inc or tank_heavy.inc changes, run
  "node build/offgame/spallgen/gen.js --write", then "node build/offgame/run.js spall static". Without --write it only compares.
- The hit_tank__kill_* and ammunition fire values in the bullet_hit rows are no longer read on tanks.
- Two shells in one tick share one roll, with the numbers of the first shell.
- Open tops: a burst inside thin plate rolls the crew, and the burst over the open top can roll too. M10, 105 mm HE on the turret
  side: somebody dies in 78 % of hits from the hit alone, 88 % with the burst.

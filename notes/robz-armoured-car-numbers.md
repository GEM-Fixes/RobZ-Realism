# Armoured cars and half-tracks: are the numbers realistic?

Last updated: 2026-12-22. Checked only, NOTHING CHANGED. Not run in the game. Waits for the owner (N-877).
Owner: "Check the numbers in the armored cars for realism".

## Proposals, after a second reader tried to refute them

| #  | matter                                    | now                         | proposal                                                    |
|----|-------------------------------------------|-----------------------------|-------------------------------------------------------------|
| 1  | gearbox, HE to 57 mm on the front hull    | .60 / .30, gone for good    | .15 / .05, red, can be repaired (all vehicles, small HE)    |
| 2  | engine, HE to 57 mm on a thin outer plate | gone at hit 1 (some cars)   | .35 / .15 per hit, red, can be repaired                     |
| 3  | gearbox, AP that goes through             | 0, never                    | the light tank values (20 mm .08, 37 mm .25, 50 mm .45 ...) |
| 4  | turret ring rolls on cars                 | lock a drive cars lack      | test that the part exists, in three places                  |
| 5  | nose of Sd.Kfz. 232, np 231, np 251/1,    | read as a side plate        | front 16, side 8 and the tag sg_rf, through safetygen       |
|    | np 251/9                                  |                             |                                                             |
| 6  | rifle and MG AP: ammunition fire / wreck  | .05 / .03                   | rifle calibre 0 / .01; 12.7 to 15 mm .02 / .03              |
| 7  | engine repair time                        | 15 s                        | 60 s, like the gearbox                                      |
| 8  | Humber front plate                        | 10 mm (Gates of Hell)       | 15 mm only if the owner prefers the other source            |

Dropped after the second reading: an own class for 20 mm HE (it would make thin plate immune), Daimler front 16 mm.
Right as they are: most plates, AP knock-out figures, belly mines, near misses.
No trial data was found for 20 to 50 mm HE on 5 to 15 mm plate: the chances above are estimates fitted to the light tanks.

## Second reading, point by point

- Proposal 1; tank/safeties/safety_modules.inc, robz_modules_front, lines 243-244
  CHANGE. The finding is right, but 'cars only' is the wrong key, and the roll still destroys the gearbox for good.
  Evidence: The rolls 0.6 (band d) and 0.3 (band h) are there and give the reported hits: Sd.Kfz. 222 front stopped at 1/2/7 and M3 at 1/1/3 (10 / 50 / 90 percent). The same rows run on light tanks with the same front tag 13: Pz I, BT-5, Ha-Go, Toldi 1, M18. A car-only rule would leave a Pz I nose at 0.6 beside a car at 0.15. The gun roll in the same define is already split by shell size with sg_c_small, so there is a pattern to follow. The owner rule on class words is about HE wear, but the same reasoning fits here.
  Fix: For sg_c_small only: band d 0.15 and band h 0.05, call transmission_break on a working part (red, can be repaired), for all vehicles. Leave 75 mm and up as it is. My run of this variant: 222 front stopped at 4/17/none, M3 at 1/4/5, gearbox never black by this roll. The chances are estimates.
- Proposal 2, option A (20 to 30 mm HE own ammo tag, never knocks out by wear)
  DROP option A. It makes 5 to 10 mm plate immune to 20 mm HE and touches many files.
  Evidence: The check's own test of A shows no knock-out, no gearbox loss and no engine loss in 30 hits, on every tested car. No trial source supports that. It would also apply to every light tank side or rear tagged 5 to 13 (over 20 units, for example Pz I, Toldi, SS-D, ZiS-30). No tag separates 20 mm HE today: these rounds carry only size_minimum, the same as 37 to 50 mm HE. The existing word 20mm cannot be reused, because it selects AP rows, fire rows and flame rows. Every 20 to 30 mm HE ammo file would need a new tag.
  Fix: Leave the wear bands alone (4 to 5 hits on thin sides). Fix the odd result, the engine lost at hit 1, in robz_modules_rear and robz_modules_side: for sg_c_small, engine break (red) at 0.35 in band d and 0.15 in band h instead of a sure or 0.5 destroy. My run: engine red at 1/2/4 hits instead of 1/1/1. If the owner still wants 20 mm weaker than 37 mm, use option B as a later, separate job.
- Finding 'a hit on the engine plate destroys the engine at hit 1', given for all six cars
  Too broad. It needs the engine volume to be the first volume the shell meets.
  Evidence: The pool takes the first volume met (safety_pool.inc header). The def comments of m8grayhound, ba64 and mk2daimler say the engine box is interior, enclosed by the hull volumes. sdkfz222 has a separate volume body4 for the engine compartment sides. On those a side or rear hit wears the body, not the engine. The simulation simply set the part to 'engine' for every car. It is real where the engine volume is itself the armour, as on np_sdkfz231 and np_sdkfz251_1, whose defs say so.
  Fix: State it only for cars whose engine volume is the outer plate. Correct the notes table line before it is saved.
- Proposal 4; robz_mod_ring in safety_modules.inc
  CHANGE. The proposal misses two more places with the same fault, and 'locks the turret' for good is not proven.
  Evidence: robz_mod_ring line 54 sets the flag with no part test: confirmed. The same happens in robz_bighe_drive (safety_bighe.inc line 166) for 149 mm and up. robz_mod_ring_jam uses {if work "turret_drive"} without the number 1, which is true when the part does not exist, so a car turret is also locked by the 0.15 jam roll with a false report. update_turret in tank.inc has the same test without a number, so a later call of it can free the turret again. The other branch of the jam roll writes the alert robz_turr_stick_no_drive on a car, although the car is not faulty. The AP rows are no source of the flag: all 28 pierce_turret_drive_break values are 0.
  Fix: Test work 1 or broken 1 of turret_drive before the flag, the report and ik_enable, in robz_mod_ring, robz_mod_ring_jam and robz_bighe_drive. Decide what a car does instead: either nothing, or a timed 30 s stick that needs no turret_drive part. Otherwise a car turret ring can never suffer.
- Proposal 5; def tags of sdkfz232, np_sdkfz231, np 250 and np 251
  CHANGE. The unit list is partly wrong, and a half fix makes the 232 worse.
  Evidence: sdkfz232: the nose face is labelled right (14.5) and right already reads side tag 16, so the wear there is about right today. Only the front module rules and the front label are wrong. With tags front 16 / side 8 but no sg_rf, the nose would read 8: my run gives knock-out at 4/5/5 instead of never. np_sdkfz251_1 and np_sdkfz251_9 are truly wrong: nose face right 14.5, tags 8 / 8 / 8, so a nose hit knocks out at 4/5/5, and a hit on an engine face labelled right destroys the engine at hit 1. np_sdkfz231 has the same fault on body3 and engine, although its front tag is 16. np_sdkfz250_7, np_sdkfz250_9 and np_sdkfz251_17 have no right plate line; their front label is front (10 and 14.5), so sg_rf does not belong there. The generator sets sg_rf only when the label right covers less than 0.05 m2 of the side view (tools/safetygen/lib.js line 344), which is the likely reason it skipped the 232.
  Fix: sdkfz232, np_sdkfz231, np_sdkfz251_1, np_sdkfz251_9: front 16, side 8 and sg_rf together, after a check that no real side face is labelled right. Do it through a named exception in the safetygen rules, not by hand, or the next run undoes it. np_250_7, np_250_9, np_251_17: no sg_rf; at most review front 10 against the 14.5 nose. Also look at np_sdkfz231 sgtf_5: its turret front plate is 14.5 on the right face, and 5.5 is the roof. sg_rf does not help the turret.
- AP table: ammunition fire part for 37 mm, 45 to 57 mm and 75 mm
  The fire share is calculated from a number that is only a gate for these rounds.
  Evidence: tank.inc line 405 rolls pierce_body__ammo_fire times 1000, so any value above 0 always passes. With fire_old_ammo 0 (shell_minimum, shell_small, shell_medium and most others) it then calls robz_fire_pierce_body, which uses the load class and the hit zone, not .05, .10 or .20. Only bullets, AT rifle, 20 mm and small APCR use the row value as the chance. The old small-round line is also described in safety_fire.inc as not knocking out through robz_fire_ko, so adding it as a knock-out for rifle AP is not proven either.
  Fix: Mark the 37 mm and larger figures (.38, .55, .73) as without the real ammunition fire chance. Do not write them into the notes as exact. Internal damage and body destroy parts are right.
- Proposal 6; tank_armoredcar.inc bullet rows, lines 15 to 313
  CHANGE. Right for rifle calibre, too flat for heavy machine guns.
  Evidence: All six bullet rows hold .05 / .03, and the light tank rows hold 0 / .01, as reported. In the car file a rifle bullet (.05) has a higher ammunition fire chance than a 20 mm AP round (.03), which is the wrong way round. The hmg rows also cover 12.7 mm and 15 mm rounds (stuff hmgun and bullet15). Putting them at 0 / .01 beside the car AT rifle row (.05 / .15) and 20 mm row (.03 / .20) leaves a large gap.
  Fix: Rows sac_pis, sac_rb, sac_rap, sac_rinc: fire 0, body destroy .01. Rows sac_hmg and sac_hinc: fire .02 (the light tank AT rifle value), body destroy .03 as now. The hmg values are my estimate.
- Proposal 7; armoredcar.ext component engine
  CHANGE to 60 s. The 75 s guess breaks the rule written in the same file.
  Evidence: armoredcar.ext says its repair times are the light tank times x 0.8. components_tank in tank_unarmed.ext gives engine and transmission the same base 50, so with repair 1.5 the light tank engine is 75 and the car value is 60, the same as the car gearbox. The first check said it did not find the light tank value. Some defs override the time: np_sdkfz251_1, np_sdkfz251_9, np_sdkfz251_17 and type93scout 20, np_sdkfz8_flak 10. car.ext (trucks) also has 15.
  Fix: Engine 60 in armoredcar.ext, and raise or remove the overrides on the armoured half-tracks and type93scout in the same step. Leave trucks alone.
- Proposal 8; humber.def and mk2daimler.def
  DROP the Daimler change. Humber is weakly sourced and reverses an earlier choice.
  Evidence: Daimler: Wikipedia gives only a range of 7 to 16 mm with no place. Search results give hull front 14 mm in two sources (an older War Thunder wiki page and wwiitanks.co.uk) and 16 mm in one (the newer War Thunder page). The def has 14 from Gates of Hell, and its turret front is already 16. Humber: one version of the Wikipedia article gives 15 mm overall and another gives 21 mm. The def was 15 and was set to 10 on 2026-11-30 from Gates of Hell under the owner words 'Assume goh is right'. The tanks-encyclopedia page refused my request, so the first check's extract is not confirmed.
  Fix: Daimler front stays 14. Humber front 15 only on an owner yes, with the wear tag regenerated from 10 to 16 in the same step. The search results give Daimler hull sides as 10 mm, the def has 14: list that as an open question, not as a change.
- Proposal 3; tank_armoredcar.inc pierce_transmission_break
  KEEP, with one correction to the description.
  Evidence: All car rows are 0 and the light tank values are as reported. The factors are not only .85 front, .4 side, .2 rear: the front first rolls value x 0.3 to destroy the gearbox for good, then value x 0.85 to break it. For 37 mm that is .075 black, then about .20 red. Cars already have higher knock-out values than light tanks, so the added stops are small.
  Fix: Copy the light tank values row by row in tank_armoredcar.inc only; tank.inc needs no edit. Bullets stay 0. Do it after or together with proposal 4, because gearbox plus turret ring is a knock-out pair in tank.inc lines 1058-1059.
- Systems the check did not count
  Three things that stop a car today are missing from the hit numbers.
  Evidence: Wheels: car.inc counts flat and destroyed wheels together (its comments: 4 wheels, 2 stop it; 6 wheels, 3; 8 wheels, 5). The check says wheels were read but not simulated. Crew: the new file safety_spall.inc can kill the driver, and it was written at 10:07 today, after the simulation output of 10:01. AP body break: tank.inc makes the crew leave and sets select 0, so the check's 'stopped' by body break is in practice an abandoned car.
  Fix: Add one line each to the notes, and count AP body break as out of action. Rerun the car simulation once after the spall file is final.

## First check (where it differs, the second reading is right)

## Armoured cars and half-tracks: check of the damage numbers (2026-12-22)

State: read only, nothing changed. Not run in the game. [V] read or computed from the scripts, [S] web source, [E] my estimate.

### Table

| number | now | realistic range | source | proposal | priority |
|---|---|---|---|---|---|
| gearbox destroyed, small HE on the front hull, plate to 13 mm | .60 [V] | .05 to .20 | [E]; gearbox is at the rear on M8, Humber, Daimler [S] | .15, cars only | high |
| the same, plate 16 to 20 mm | .30 [V] | 0 to .10 | [E] | .05, cars only | high |
| 20 to 30 mm HE wear class | same as 57 mm [V] | well below 37 mm | [E], no trial found | own ammo tag, lower band | high |
| engine destroyed, 20 mm HE on a thin engine plate | hit 1 [V] | several hits | [E] | follows from the line above | high |
| gearbox break by AP | 0 in all rows [V] | above 0 | light tank rows [V] | light tank values | high |
| turret ring flag without a turret_drive part | set [V] | not set | script [V] | test the part first | medium |
| front tags of 232, np 231, np 250, np 251 | nose read as side [V for 232 and np 251/1] | front 16, side 8 | 14.5 / 8 on the 251 [S] | correct tags, add sg_rf | medium |
| rifle and MG AP: ammunition fire / body destroy | .05 / .03 [V] | near 0 | light tank 0 / .01 [V] | 0 / .01 | medium |
| engine repair time | 15 s [V] | 60 to 90 s | other parts of the file [E] | 75 s | low |
| Humber / Daimler front plate | 10 / 14 mm [V] | 15 / 16 mm | [S] | 15 / 16 mm | low |
| 20 to 75 mm AP knock-out chance | .28 to .73 [V] | believable | [E] | keep | - |
| belly mine knock-out | .30 [V] | believable, thin floors | [S] M8 | keep | - |

### Hits, HE (300 seeded runs, median, 10 to 90 percent in brackets)

| car | small HE front, before | small HE front, now | small HE side or rear | 75 mm HE front | 75 mm HE side |
|---|---|---|---|---|---|
| Sd.Kfz. 222, 251/1, M8, BA-64 | never stopped | stopped 2 (1-7), never knocked out | knocked out 5 (4-5) | knocked out 1 (1-2) | knocked out 1 |
| M3 half-track | knocked out 4 (4-5) | stopped 1 (1-3), knocked out 4 (4-5) | knocked out 5 (4-5) | knocked out 1 (1-2) | knocked out 1 |
| Sd.Kfz. 234/1 | never | never | knocked out 5 (4-5) | knocked out 2 (2-3) | knocked out 1 |

Small HE = 20 to 57 mm, one class today. The gearbox raises "stopped at the first 75 mm HE hit from the front" from 56 to 83 percent (234/1: 0 to 29 percent).

### AP, per round that goes through the hull (arithmetic, no change today)

| round | knocked out | stopped or knocked out |
|---|---|---|
| 20 mm | .28 | .45 |
| 37 mm (45 and 47 mm rounds seen use the same row) | .38 | .56 |
| 50 mm | .55 | .71 |
| 75 mm | .73 | .87 |

An engine or driver hit comes on top. The load factor of the ammunition fire line is not included.

### Tested variants

- Gearbox .15 / .05: Sd.Kfz. 222 front stopped at 17 hits (median), M3 at 4.
- 20 mm HE option A (d to l2, h to f3): no knock-out, no gearbox or engine loss in 30 hits.
- 20 mm HE option B (d to h, h to l2, run together with the gearbox change): knocked out in 5 to 6 hits, engine destroyed at 2 (1-4).

### Sources

- https://en.wikipedia.org/wiki/M8_Greyhound
- https://en.wikipedia.org/wiki/Leichter_Panzersp%C3%A4hwagen
- https://en.wikipedia.org/wiki/Sd.Kfz._251
- https://en.wikipedia.org/wiki/M3_half-track
- https://en.wikipedia.org/wiki/Autoblinda_41
- Search extracts only, page not opened: https://en.wikipedia.org/wiki/Daimler_armoured_car , https://en.wikipedia.com/wiki/Panhard_178 , https://tanks-encyclopedia.com/ww2/gb/Humber_Armoured_Car.php , https://tanks-encyclopedia.com/ww2/US/M8_Greyhound.php , https://tanks-encyclopedia.com/ww2/soviet/soviet_BA-64.php

### Gaps

- No trial data found for 20 to 50 mm HE on 5 to 15 mm plate, no survey of armoured car losses by cause.
- The gearbox place of most cars is known only from the def.

Scripts: E:/arsenal-tmp/robzplan/work/cars/ (carsim.js, carsim2.js, carsim3.js, ap.js, rows.js, tags.js, plates.js).

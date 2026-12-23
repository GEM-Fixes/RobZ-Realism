# Repair spots: how a soldier finds them, and the helper boxes

Last updated: 2026-12-22. Built, not run in the game [T].

What this file is: how the game picks the place of a repair, the two helper macros, the rules for them, and what was done per folder.
Later parts correct earlier ones: where two lines differ, "Fixes after the review" is right.

## The macros

2026-12-22 Repair spots (owner: "Make sure all repair spots are easily reachable and the vehicle does not obstruct")
- New file properties/robz_repair_spots.inc, read by properties/vehicle.ext. Two macros:
  robz_repair_spot: gives a part without any volume a place to repair it (own bone robz_spot_<part>).
  robz_repair_spot_on: gives a part whose volume is blocked a second, lower box at the same x and y (robz_spot_<part>_<n>).
- The helper box can not be hit, has no weight, is no obstacle and is not an aim point. It must be the last line of the def and stay inside the outer bounds of the unit.
- How the soldier chooses: the nearest volume centre of all broken parts, in 3D. That is why the second box has the same x and y and sits lower.
- A part gets a helper when it has no volume, when its spots are blocked by the obstacle zones of the unit, or when it has under 3 free places with the turret straight.
- tank_unarmed.ext (and the as64 copy): the internal boxes (turret drive, vertical drive, transmission, internal components, gun breech) of turretless vehicles are now there in every mode. Was: multiplayer only, so in co-op and missions these parts could break but not be repaired (59 defs).
- Open: new_components.ext and new_components_vol.ext give 12 models the same boxes a second time outside multiplayer; both blocks should be switched off.
- Open: the helper lines in the unit defs; T-26 obstacle zones; no in-game test yet. Test: break the turret of a Sd.Kfz. 251/1, a StuG III F and a Pak 40, order a repair from the front, the rear and both sides, then read game.log.
- Tools (scratch): E:/arsenal-tmp/robzplan/work/five/design/check.js and spot.js.

## Vehicles

2026-12-22 Repair spots, vehicles part (owner: "Make sure all repair spots are easily reachable and the vehicle does not obstruct")
- 128 units in btr, car, single_only (mk10_single) and tank_light (Goliath sdkfz303) got 293 helper repair spots, as the last lines of the def; the same lines are in the 96 AS64+ copies.
- 251 lines: parts that could break but had no place to repair them. Turret, gun and mantlet at the gun mount of the model; cabin at the driver seat; bodyback at the load bed or rear body.
- 42 lines: a second, lower box for parts with under 3 free places: wheels of gaz67, gaz67b, horch, kubel, kubel_mgun, np_willysmb, willysat, willysmb, and the mantlet of np_sdkfz234_3 and staghound_mk3.
- isuzutx40 family: the third wheel pair is named in the def but the model has only two axles; its repair spot is at the rear wheel of that side.
- guzzi-sa500: sidecar wheel (wheel3) has a spot at the sidecar.
- m20: turret, gun and mantlet have a spot at the ring mount. The volume turret1 still names a part turret1 that does not exist. Pointing it at turret would let contact and tearing scripts break the turret through it, so that is an open question.
- Not changed on purpose: ammo crates (their shield and body are not real parts), 84_smoke_off_map (far off the map), airborne_spawner, aircraft.
- Open: k50_tractor and np_sdkfz8 / np_sdkfz8_single still have no spot for turret, gun and mantlet (k50: turret and mantlet).
- Open: from a few directions (2 to 5 of 48) a soldier still picks the old wheel box with 2 places on 20 wheels of small cars.
- Open: no in-game test. Test: break the turret of a Sd.Kfz. 251/1, the cabin and a wheel of a Kubelwagen, wheel3 of an Isuzu TX40 and the engine of a Goliath; order a repair from the front, the rear and both sides; then read game.log.
- Tools (scratch): E:/arsenal-tmp/robzplan/work/five/vehicles/gen.js, apply.js, plan.json, files.json.

## Tanks

2026-12-22 Repair spots, tank folders (owner: "Make sure all repair spots are easily reachable and the vehicle does not obstruct")
- 124 units in tank_light, tank_medium and tank_heavy got 161 helper repair spots (macros in properties/robz_repair_spots.inc), as the last lines of each def. 111 AS64+ copies have the same lines.
- Turret on 75 units (casemate, open and turretless vehicles) and mantlet on 70 units had no box, so a broken part could not be repaired. The new place is at the gun root of each model, or at the hull centre when the model has no turret or gun (churchill_kangaroo, ss-d, ss-ki, m4a3m).
- T-26: its three obstacle zones blocked 8 parts. 11 helpers below the real boxes cure this; the obstacle zones are unchanged.
- crusaderaa2, mk6, mk6_42, sig33b (mantlet) and m3grant (gun2) had only 2 free places with the turret straight; each has one helper now.
- Checker result: no part without a spot, no blocked part, every new helper has 4 or more free places in every gun state.
- Left as it is: 39 parts (nearly all mantlet) have 2 free places while the turret is turned sideways; 194 parts have a nearest box with 1 or 2 places while another box has more.
- Rule for a helper below an irregular box: use the average of its corner points as the centre, as the engine does, not the middle of its outer bounds.
- Open: no in-game test yet. Test: break the turret of a StuG III G, the mantlet of a T-34/76 and the transmission of a T-26, order a repair from the front, the rear and both sides, then read game.log.
- Open, choice for the owner: one obstacle zone for the T-26 with the same outside size instead of three.
- Full file list: E:/arsenal-tmp/robzplan/work/five/tanks/files.json.

## Guns

2026-12-22, guns: repair spots and leg zones (owner: "Make sure all repair spots are easily reachable and the vehicle does not obstrcut").
- 137 gun, machine gun stand and mortar defs got 191 repair spot helper lines at the end of the def (macros in properties/robz_repair_spots.inc). 92 are for parts that had no volume at all, such as a shield part on a stand with no shield, or mortar wheels. 99 are for parts whose own volume is blocked by the obstacle zones or had under 3 free places. Places come from each model's own bones and volumes. No part list, thickness, damage value or real volume was changed.
- Obstacle zone openl had the tag close instead of open in 8 models (bofors, bs3, m2a1l, m30_1938, pak38, pak43, type4_75mm, type96_150mm; 15 guns). The left leg now blocks when the gun is deployed and not when it is closed, the same as the right leg.
- Calculated result: every helper has 3 or more free places in every gun state. Left as they are: 112 rows for turned gun states with few places.
- To test in game: load in vanilla, Classic and AS64+; repair turret, shield and body on pak47, pak57, swg41, nebelwerfer42, 22 (Scotti), a machine gun stand and a mortar; crew boarding on type96_150mm and pak38, closed and deployed.
- Open: bl45 and 22 (Scotti) have openl and openr zones without an open or close tag, so they stand in both modes.

## Gearbox boxes and the DShK stand

2026-12-22 leftovers of the five fixes (not run in the game):
- dshk_stan: a broken gun stops firing and fires again after repair. Its weapon place is named mgun, so the rows for place gun (with_gun, burst pause, contused pause) never reached it. New block "mg_stan flak" in cannon.inc and its as64 copy; the repair row added to the block flak earlier the same day is removed, as with_gun already does that work on every other flak unit.
- np_sdkfz8 (both defs): gearbox box set behind the front engine, Position 25.4 0 -1. Was: mid hull.
- k50_tractor: gearbox box moved out of the engine, Box 10 10 9 at -10.5 0.3 16.6. Was: 10 10 10 at 0 0 20.
- tank.inc, pierce rows of the transmission: they need a real part (number 1), and the flag transmission_destroyed is no longer set on a unit without a gearbox. Chances unchanged.
- Open: the other machine gun stands on cannon_mgun.ext (place mgun) also keep firing with a broken gun. Owner decision needed.
- To test in the game: break the gun of dshk_stan, check that it stops, repair it, check that it fires. Repair the gearbox of k50_tractor and np_sdkfz8.
Undo copies: E:/RobZ Realism/robz realism mod 1.31.0.arsenal-undo/five-fixes-20261222/ (cannon.inc and tank.inc under repair/).

## Fixes after the review

2026-12-22 Repair spots, fixes after the review (owner: "Make sure all repair spots are easily reachable and the vehicle does not obstruct")
- Never write a second {Box}, {Cylinder}, {Sphere} or {Polyhedron} for a volume that a macro or model already made. The engine frees the first shape while the volume still points at it: possible crash or random box. To size the gearbox box, put (define "robz_transmission_box" {Box L W H}) BEFORE the class macro call, and write only {volume "transmission" {Position x y z}} after it. The breech box works the same way with robz_breech_box.
- Corrected this way: 3 inch gun carrier, Universal Carrier, Universal Carrier with PTRS, Wasp, K50 tractor.
- new_components.ext and new_components_vol.ext are switched off (kept empty, because 14 models name them). The macro new_components gives these boxes in every mode. Was: 17 defs read all five boxes twice in co-op and missions.
- zgkw303f has no such boxes in co-op and missions any more, the same as in multiplayer.
- New repair spots: K50 tractor (turret, mantlet), Sd.Kfz. 8 truck, both defs (turret, gun, mantlet).
- The centre of an irregular volume (.vol file) is the mean of 16 random points, drawn new at each load. One helper below its middle can lose to it, so put four helpers around the middle. Replaces the older note "use the average of its corner points".
- Done this way: T-26 body and turret, mantlet of Staghound Mk III, Crusader AA Mk II, Mk VI (both), body of 37 mm Bofors, front shield of the Flak 18a and 36a family.
- One more helper below the second real box: M5 gun (both), ML-20, Oerlikon (both), Pak 47, Pak 57.
- Check result, 702 units, both modes: no blocked spot. Without a spot are only aircraft, ammunition boxes, airdrop spawners and the off-map smoke unit.
- Open: Isuzu TX40 family has parts for a third axle it does not have; Flak 38 on wheels, right shield: 2 places from about 15 % of the directions; aircraft have few or no spots.
- Open: no game test yet. Test: load the Universal Carrier, Wasp, 3 inch gun carrier and K50 tractor in a skirmish. Load a StuG III F, Hetzer and Marder in a co-op mission. Read game.log for "box already configured": there must be none for these units. Then break the T-26 turret and hull and order a repair from all four sides.

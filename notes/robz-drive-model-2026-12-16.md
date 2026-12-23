# RobZ: the vehicle drive model (AS64+ Enhanced only), 2026-12-16

Owner's brief 3: "build the realistic vehicle drive model (AS64 engine, Enhanced only) and wire RobZ to it".
ENHANCED ONLY: everything below runs only in AS64 Enhanced (AS64+ applied, feature `vehicleDriveModel` on). The game
exe (vanilla 3.262), AS64 Classic and any copy of RobZ without AS64 skip every new line: they all sit inside
`(mod "as64_enhanced" ...)`, the same kind of list as RobZ's own `(mod "mp" ...)`.
Nothing here has run in the game [T]. Engine: AS64 branch `vehicle-drive-model` (E:\as64_unbuilt\as2-drive-model, not
merged, not pushed). Design and owner answers: E:\arsenal-tmp\oc-accel\rework.md; build report and all numbers:
E:\arsenal-tmp\oc-accel\build-report.md.

2026-12-22: the drive keys are now in the copies under as64/resource/, no longer in (mod "as64_enhanced" ...) lists in the
root files; features.set is there too. Where this note says "inside (mod ...)", read the as64 copy. The old generators in
E:/arsenal-tmp/oc-accel must not be rerun as they are.

## What changes in Enhanced

- A vehicle drives by its engine power, its mass, its gears, the grip of the ground, the rolling resistance of the
  ground and the slope. The old speed code (a fixed pull per gear share, StopTime as both pull and coast) is not used
  for RobZ vehicles in Enhanced. In Classic and vanilla it is unchanged.
- Keys released (direct control): firm brake at MaxSpeed / BrakeTime to a stop (owner answer 1). No long roll.
- Driver lost, engine or track/wheel knocked out, no fuel: rolls on 0.5 s, then brakes at the same rate (answer 4).
- Hills (answer 3): the driver drops one gear at a time as the speed falls and settles in the first gear that holds
  the grade, power-limited, within the grip. Hold speeds 6-10 km/h (game) on 10 deg for the tanks (table below).
- Every gear change while moving dips the pull: tracked 0.8 s, half-track 0.6 s, wheeled 0.5 s, moto 0.3 s; a change
  down 0.3 of that; none at a crawl (answer 7). Same for AI and ordered moves.
- AI and ordered moves slow down ahead of curves (track turn rate x radius, side grip for wheels) and ahead of stop
  points, with the slope (answer 6). A moving vehicle ordered to a point it must pivot for brakes first, then plans again from where it stopped (a raw scripted move too, brief 4).
- Terrain changes the pull: rolling resistance and grip per drive class and ground (pather.set Drive rows), and the
  off-road speed per drive class (answer 8).
- Reverse: the RearGears values stay as they are (answer 2); reverse runs through the same model.

## Brief 4 (owner answers, same day)

- Brakes (answer 1): `{BrakeTime x}` inside each `(mod "as64_enhanced" ...)` list, 455 defs (423 lists, plus the
  include parameter `dbrake` of moto.inc and churchill_mk_vii.inc). No sourced brake figure exists for any of them
  (loco.report.tsv, gearboxes.md, the defs' comments and these notes have none), so every one uses the fallback rule:
  0.35 g tracked, 0.42 g half-track, 0.5 g wheeled and moto, BrakeTime = (MaxSpeed / 3.6) / (9.81 x share). Each
  line says "fallback rule" and "was: ..." (the def's own BrakeTime, or the ("locomotion") macro's: car.ext and
  armoredcar.ext 2, tank_unarmed.ext 0.6). Classic keeps the old BrakeTime (outside the list, unchanged). The grip
  still caps the brakes (bikes: tan(MaxSlope 20) + rolling = 0.38 g, under the 0.5 g rule).
- Mass (answer 2, both modes on purpose): entity `{mass}` set to the real weight on 90 defs (86 files; the ones more
  than 15 % off loco.report.tsv), e.g. Opel Blitz 2000 -> 5800, Bedford 2000 -> 6570, Ho-Ri 71700 -> 40000, M10
  42500 -> 29900; moto.inc takes `{mass %dmass}` from each bike's include line. Collisions, pushing and crushing in
  Classic and Enhanced now use the real weight. Defs within 15 % keep their {mass} and their DriveMass.
  `{DriveMass}` dropped from the Enhanced list on 198 defs where it now equals {mass} (the model's default).
- Pivot under a raw scripted move (answer 4): engine only (AS64 commit 8d956a16e): the move plans again from where
  the vehicle braked to a stop, pivots and goes on.
- Passengers' mass (answer 5): not now (owner); open item N-822.
- Undo copies: E:\RobZ Realism\backups\drive-model-brief4-2026-12-16\. Generator: E:\arsenal-tmp\oc-accel\drive-gen4.js
  (+ drive-gen4-fixwas.js for the macro "was:"), list drive-gen4-brakes.tsv.

Stop on release from the top (game km/h; old BrakeTime -> new; s / m):

| vehicle | BrakeTime | old stop | new stop |
|---|---|---|---|
| IS-2 | 2 -> 2 | 1.5 s / 5.3 m | 1.5 s / 5.3 m |
| T-34-85 | 4 -> 2.86 | 2.8 / 14.2 | 2.2 / 11.0 |
| Pz IV H | 1 -> 2.05 | 1.0 / 3.5 | 1.6 / 5.7 |
| Tiger E | 2.5 -> 2.05 | 1.8 / 6.6 | 1.6 / 5.7 |
| Panther G | 2 -> 2.48 | 1.6 / 7.0 | 1.9 / 8.3 |
| M4A3 | 1.5 -> 2.27 | 1.2 / 4.9 | 1.7 / 6.9 |
| SdKfz 251/1 | 1.5 -> 2.36 | 1.8 / 8.7 | 2.0 / 9.8 |
| M3A1 half-track | 2 -> 3.24 | 1.9 / 13.1 | 2.8 / 18.8 |
| Opel Blitz | 2 -> 3.21 | 2.6 / 21.0 | 2.9 / 22.9 |
| Kuebelwagen | 2 -> 3.02 | 2.5 / 18.7 | 2.7 / 20.4 |
| M-72 | 2 -> 3.21 | 3.5 / 28.4 | 3.5 / 28.4 (grip-limited both) |
| Goliath | 0.6 -> 0.93 | 0.6 / 0.8 | 0.8 / 1.2 |

## The keys (inside `(mod "as64_enhanced" ...)` in each def's Locomotion block)

| key               | unit | RobZ value                                                    | default when absent |
|-------------------|------|---------------------------------------------------------------|---------------------|
| Power             | hp   | real hp x 2/3 (the speed scale; force = power / speed stays real); Goliath x 1 | none: the old pull formula (level 1) |
| DriveMass         | kg   | real t x 1000 from loco.report.tsv where it differs from {mass} (brief 4: {mass} is the real weight where it was more than 15 % off; DriveMass dropped where equal) | entity {mass} |
| BrakeTime (brief 4) | s  | fallback rule (MaxSpeed / 3.6) / (9.81 x 0.35 tracked / 0.42 half-track / 0.5 wheeled, moto); Classic keeps the old value | the def's BrakeTime |
| RollingResistance | x g  | tracked and half-tracks: the 2026-12-04 physical StopTime as rolling drag, (MaxSpeed / 3.6) / StopTime / 9.81 (IS-2 0.047); wheels and bikes: class figure | tracked 0.035, half-track 0.025, wheeled 0.015, moto 0.02 |
| Gears             | shares | the whole historical gearbox (up to 10 gears, AS64 Enhanced takes 12), shares of the real top; a governed box (last gear above the real top, e.g. Tiger 45.4 vs 38) has a last share above 1 | the Classic list |
| DriveClass        | name | macros: "tracked" (tank_unarmed.ext), "wheeled" (car.ext, armoredcar.ext); defs: "halftrack" (56), "moto" (7), "tracked" (1, a carrier on a wheel chassis); (2026-12-23: these 16, the Skink and four more have their keys now, BALANCE.md 0zzzzzzzzzT) 16 defs without hp or mass in loco.report get no keys of their own and drive by the old pull formula with the model's brakes, gears and terrain (level 1) | from the chassis |

Engine keys RobZ leaves at their defaults: DriveEfficiency (tracked 0.8, half-track 0.82, wheeled 0.88), TorquePeak
0.6, TorqueDrop 0.2, Grip (tracked 0.8, half-track 0.7, wheeled 0.55, moto 0.6, never above tan(MaxSlope) + rolling),
EngineBrake, GearInertia, ShiftTime, ShiftPull 0, ReleaseBrake 1, IdleBrake 1, CoastTime (none), ReverseDelay
(= GearSwitchDelay, off in RobZ), TurnBrake 0.8, TurnDrag (tracked 1 m/s2), LateralGrip, DriverLossDelay 0.5.
The old keys keep their values and meaning in Classic. MaxSpeed, BrakeTime, MaxSlope, maxSpeedAtMaxTurn, TurnTime,
RearGears are read by the model too. StartTime and StopTime are not used when Power is given.

## Files

- 471 vehicle defs (loco.report.tsv), 433 lines (423 Locomotion blocks, 2 shared includes, 8 include lines): one `(mod "as64_enhanced" ...)` line
  each, with the reason and sources in its comment. Shared Locomotion includes of different vehicles (moto.inc,
  churchill_mk_vii.inc) take the values as include parameters (dpower, dmass, drolling, dgears) from each def's
  include line. Generator: E:\arsenal-tmp\oc-accel\drive-gen.js (drive-plan.tsv lists every def and its keys).
- properties/tank_unarmed.ext, car.ext, armoredcar.ext: DriveClass in the "locomotion" macro.
- set/pather.set: in tank, tank.light, amphibia, armored, vehicle.large, vehicle.small, moto: Drive rows per drive
  class (rolling factor, grip factor, share of MaxSpeed) and the Enhanced off-road route cost.

| ground        | tracked        | half-track      | wheeled        | moto            |
|---------------|----------------|-----------------|----------------|-----------------|
| road          | 1 / 1 / 1      | 1 / 1 / 1       | 1 / 1 / 1      | 1 / 1 / 1       |
| ground        | 2.0 / 1.0 / 0.55 | 2.4 / 0.9 / 0.5 | 3.3 / 0.8 / 0.45 | 3.0 / 0.8 / 0.45 |
| shallow_water | 3 / 0.8 / 0.4  | 3.5 / 0.7 / 0.35 | 4 / 0.6 / 0.3  | 4 / 0.5 / 0.25  |
| swamp         | 4 / 0.6 / 0.3  | 5 / 0.5 / 0.25  | 7 / 0.4 / 0.2  | 7 / 0.35 / 0.15 |

(rolling factor / grip factor / share of MaxSpeed.) Off-road route cost (Terrain "ground", Enhanced): tank,
tank.light, amphibia 0.75 -> 0.55; armored 0.75 -> 0.5; vehicle.large, vehicle.small, moto 0.75 -> 0.45. The AI keeps
to roads more. [Superseded 2026-12-16/17: the Terrain "ground" row is 0.75 again in every mode; while the drive model
drives, a {DriveTerrain} row gives the speed share (ground 0.65 / 0.6 / 0.55 tracked / half-track / wheeled profile,
shallow water 0.4 / 0.35 / 0.3), and AS64+ takes the route cost 1 / share - 1. Power is the real horsepower while top
speeds stay 2/3 of real (CHANGES.md).] Swamp and deep water stay closed to the path search.

Undo: git (commits e16c65f98, 6f46034a5, 108c12ede) or the copies in backups/drive-model-2026-12-16/.

## Numbers (the model's own code, tests/unit/drive_model.py in the AS64 branch; game km/h, 2/3 of real)

Forces are real and speeds are 2/3 of real, so the time to a game speed is the real time to that same speed.
Hold = steady speed up the slope after a run at the road's top in top gear (the gear it settles in, 1 = lowest).

| vehicle | top road / ground / mud | 0-10 s | 0-20 s | hold 10 / 20 / 30 deg, road | stop on key release | reverse top |
|---|---|---|---|---|---|---|
| IS-2 (347 hp scaled, 46 t) | 24.7 / 13.6 / 6.6 | 4.6 | 14.5 | 6.6 (3) / 3.6 (1) / 2.5 (1) | 1.5 s, 5.3 m | 14.4 (5.0 s to 90 %) |
| T-34-85 (333, 32 t) | 35.3 / 19.4 / 9.0 | 2.9 | 7.8 | 9.0 (2) / 4.8 (1) / 3.6 (1) | 2.8 s, 14.2 m | 8.2 |
| Pz IV H (200, 25.7 t) | 25.3 / 13.9 / 5.6 | 3.3 | 13.3 | 6.4 (3) / 3.0 (1) / 1.0 (1) | 1.0 s, 3.5 m | 5.2 |
| Tiger E (467, 57 t) | 25.3 / 13.9 / 6.1 | 3.3 | 13.5 | 6.6 (5) / 4.1 (3) / 2.9 (2) | 1.8 s, 6.6 m | 7.2 |
| Panther G (467, 45.5 t) | 30.7 / 16.9 / 8.7 | 2.1 | 8.9 | 8.7 (3) / 5.3 (2) / 1.0 (1) | 1.6 s, 7.0 m | 3.4 |
| M4A3 (333, 31.6 t) | 28.0 / 15.4 / 6.6 | 2.5 | 9.3 | 9.2 (3) / 5.2 (2) / 2.7 (1) | 1.2 s, 4.9 m | 5.4 |
| SdKfz 251/1 (67, 8.6 t) | 35.0 / 17.5 / 7.0 | 2.6 | 10.3 | 7.0 (2) / 3.5 (1) / slides | 1.8 s, 8.7 m | 9.3 |
| M3A1 half-track (99, 8.4 t) | 48.0 / 24.0 / 12.0 | 2.1 | 5.6 | 9.6 (2) / 5.1 (1) / 5.0 (1) | 1.9 s, 13.1 m | 12.8 |
| Opel Blitz 3 t (50, 5.8 t) | 56.7 / 25.5 / 11.3 | 2.0 | 6.0 | 9.0 (2) / stops / slides | 2.6 s, 21.0 m | 11.5 |
| Kuebelwagen (17, 0.73 t) | 53.3 / 24.0 / 10.7 | 1.0 | 2.6 | 24.0 (3) / 11.9 (1) / slides | 2.5 s, 18.7 m | 9.0 |
| M-72 motorcycle (15, 0.35 t) | 56.7 / 25.5 / 0 (stuck) | 0.9 | 2.0 | 47.6 (4) / 24.6 (2) / slides | 3.5 s, 28.4 m | 4.0 |
| Goliath (12.5 x 1, 0.43 t) | 11.5 / 6.3 / 3.5 | 0.5 | - | 11.5 / 11.5 / 11.5 (1) | 0.5 s, 0.7 m | 11.5 |

The full table with ground and mud holds and the comparison with real figures is build-report.md section 4.
"slides": steeper than the grip of that class on that ground (the def's MaxSlope caps the grip). "stops": the power
or grip in the lowest gear cannot hold the grade; the vehicle stands on its brakes, it does not roll back.

## Full horsepower (owner, 2026-12-16, after brief 6)

"Horsepower should be full, but top speed stays the same restricted": Power is now the real hp x 1 on every entry
(BALANCE.md 0zzzzzzzzU, N-826). The table above was worked out at 2/3 power, so in the game the pick-up times are
shorter and the slope holds higher than it shows; the top speeds and stops are unchanged. The Blitz and Bedford
now weigh empty (3200, 3277 kg), not 5.8 and 6.57 t.

## How to test (AS64 Enhanced, RobZ applied)

The steps and expected numbers per vehicle are in E:\arsenal-tmp\oc-accel\rework.md section 8 (D1-D24). Quick
checks: `sp_drive` in a dev build or the editor lists each vehicle with "drive power class ..." when the model drives
it; a Classic start with the RobZ Classic copy must log nothing new; the game exe with RobZ must still start.

## Open

Open items N-817 to N-821 (notes/robz-open-items.md).

## Lobby switch (2026-12-16)

Owner: "make the adaptations of the existing keys and the use of the new keys into a toggle in lobby like reverse
has". The Enhanced lists now carry {DriveGears} and {DriveBrakeTime} in place of {Gears} and {BrakeTime}, and the
pather profiles carry {DriveTerrain "ground" x} in place of the Enhanced "ground" Terrain row. AS64+ reads them only
while its "Realistic vehicle driving" lobby setting is on; off, every vehicle keeps the game's Gears, BrakeTime and
route costs. Same values as before.## BS-3 unlinker and the lobby switch (2026-12-17)

The BS-3's tow unlinker (cannon.inc "bs3" on contact, dummy.inc "tractor": a light tractor drops the gun) sits inside
`(mod not "as64_enhanced" ...)`. A data list can test which mod is loaded, not the lobby switch, so it cannot follow
"Realistic vehicle driving". With AS64+ loaded and the switch OFF the unlinker stays off: a light tractor keeps the
BS-3 hooked and drives with the game's own keys, held back only by the engine's tow slowdown (AS64+ TowSpeedShare),
not by the drive model's weight pull. With the switch on, the drive model limits the tow by weight, as planned.
AS64 Classic and vanilla keep the unlinker. No data change (owner review 2026-12-17); open item N-836.

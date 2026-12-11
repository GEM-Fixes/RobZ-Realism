# Heavy HE wave 27, build I: incendiary engine fire, fuel tank fire, heating audit (2026-12-10)

Owner: "greatly increase fire chance on engine hits via incendiary ammo. Also are all the incendiary ammo, or that
which should be in that place from the ammo changes have the right heating effects?"; then "engine penetrations that
is. Go by realistic numbers"; "Vehicles should be tagged petrol or diesel"; "fuel tanks should probably have their
own fire control since most of them are outside and had controls for this." Nothing run in the game; all [T].

## Files changed (backups: E:\RobZ Realism\backups\heavyhe\I\)

| file                                               | change                                                   |
|----------------------------------------------------|----------------------------------------------------------|
| set/interaction_entity/robz_fuelfire.inc (new)     | 113 lines, defines only, two tuning blocks, 4 alerts     |
| set/interaction_entity/car.inc                     | +32 lines, 5 marked blocks "ROBZ-FF BEGIN / END"         |
| set/stuff/ammo/magazines/dt29_mag.ap.ammo          | +8 lines: damage fire radius 0.3 heating 0.5 time 0.3    |
| set/stuff/ammo/magazines/rus_mg_belt.ap.ammo       | +8 lines: same                                           |

car.inc blocks: (1) on pierce engine row sac_rinc, (2) sac_hinc, both now call robz_ff_engine_rinc / _hinc;
(3) break_armor fuel, bullet branch after robz_sa_class: robz_ff_fuel_bullet; (4) break_armor fuel, first line:
non-bullet rounds robz_ff_fuel_other; (5) new car-block handler {on "fuel_fire"} (see audit, heating gap).
Worker B's engine hit count rows, blast_hit and blast_body untouched. Braces balance; ialint: no finding in my files.

## REQUIRED include (car.inc calls these defines; without it the calls fail)

entity.set, new line right after line 12 `(include "robz_sa_class.inc")`:
`	(include "robz_fuelfire.inc")	; 2026-12-10 owner: "greatly increase fire chance on engine hits via`
`  incendiary ammo" (wave 27 build I): fire defines, before car.inc, moto.inc and tank.inc. Was: none` (one line)

## Audit (set/stuff, 1420 files read; tags = file-name parts + {tag} words, eStuffs.cpp LoadStuff)

Incendiary bullets found: 5. Tags correct: 5. Heating (damage fire) fixed: 2. Left for the owner: 4 groups.

| ammo                        | real round        | tags        | class    | damage fire   | status          |
|-----------------------------|-------------------|-------------|----------|---------------|-----------------|
| ammo/hmgun.inc              | .50 M8 API        | hmgun inc   | sac_hinc | 0.5/1.0/0.3   | correct         |
| ammo/dshk_belt              | 12.7 "ball" belt  | hmgun inc   | sac_hinc | 0.5/1.5/0.5   | as owner (62.4) |
| ammo/dshk_belt.ap           | 12.7 B-32 API     | hmgun inc   | sac_hinc | 0.5/1.0/0.3   | correct         |
| magazines/dt29_mag.ap       | 7.62 B-32 API     | 7-62 inc ap | sac_rinc | none -> added | FIXED (heating) |
| magazines/rus_mg_belt.ap    | 7.62 B-32 API     | 7-62 inc ap | sac_rinc | none -> added | FIXED (heating) |

Left for the owner (not clear-cut):
- ptr.ammo: 14.5 mm B-32 / BS-41 are API, but the file is shared with the Boys (W Mk1 AP) and Type 97; no inc tag.
- hmgun.ap (.50 M2 AP, 112 loadout refs): US belts were mostly M8 API from 1943-44; a by-year split, not a retag.
- 20 mm fg rounds (bullet20.*.fg, 7 files): several were HE-incendiary (German Brandsprgr, Soviet OZ); the 20 mm
  rows do not read inc and on cars already burn 0.58 per engine pass for ANY 20 mm round.
- mortar76.wp: smoke tags, no fire block, no weapon fires it; left.
Not present (no file): .30 M1 incendiary, 7.92 PmK, British B Mk VI/VII (aircraft rounds), 13.2 incendiary.
Belts: one ammo per item, no mixed belts. Fillings "ammo hmgun" find the ball file first; incendiary only where a
loadout names "hmgun inc" (21 refs) or a DShK / DT / Soviet belt ap item.
Fire items with fire blocks (all present): 9 WP shells (wp.pattern 0.5), 8 WP mortar rounds, mortar120.rus.inc and
nebel.incendiary (heating 2), bazooka.wp, m18recoilless.wp, m1garand_grenade.wp, bullet_azh1, molotov, m15 / n77 WP
grenades. Flame: 14 weapon_flame files + balloons (engine flame).

Where the tags reach: (a) cars car.inc engine rows sac_rinc / sac_hinc (and moto.inc); fuel tank rows were all
commented out (2026-12-04 rule). (b) tanks / armoured cars: the sac_rinc / sac_hinc rows of tank_light, tank_medium,
tank_heavy, tank_armoredcar.inc (fire_engine 0.10) -> safety_fire.inc robz_fire_engine_pierce (diesel x 0.4, tag
ff_diesel); WP only in robz_af_rack_mark and robz_asv. (c) guns: never burn (cannon.inc _burn refused, by design).
(d) men, buildings: no ammo-tag fire rows; only the engine's damage fire heating; generic.inc hit fx.
Heating gap found: vehicle.inc burn_volume (outside fire on the engine) calls fuel_fire, which only the tank blocks
define; on cars it was a silent no-op. Fixed in car.inc block 5 (petrol burns out, diesel 0.4) [I] [T].
Rows testing a tag no ammo carries: none found among fire rows.

## Fuel type
An existing tag: ff_diesel (safety_fire.inc, written by safetygen; 91 defs, 8 of them btr, 0 in car). No tag = petrol.
robz_ff_fuel_mark reads ff_diesel, fuel_diesel, fuel_petrol (worker T); alert once per vehicle when none.

## Fire chances (per PENETRATING hit; only on pierce of the engine / fuel volume) [I]

| class                     | engine today | engine new petrol / diesel | fuel today | fuel new petrol / diesel |
|---------------------------|--------------|----------------------------|------------|--------------------------|
| rifle incendiary sac_rinc | 0.10         | 0.20 / 0.08                | 0          | 0.20 / 0.05              |
| HMG API sac_hinc          | 0.20         | 0.40 / 0.16                | 0          | 0.45 / 0.11              |
| rifle ball / AP           | 0            | unchanged                  | 0          | 0.03 / 0.0075            |
| HMG ball / AP sac_hmg     | 0.05         | unchanged                  | 0          | 0.06 / 0.015             |
| AT rifle ptr              | 0.10         | unchanged                  | 0          | 0.06 / 0.015             |
| 20-40 mm zenite           | 0.58         | unchanged                  | 0          | 0.15 / 0.0375            |
| shell                     | 0.72         | unchanged                  | 0          | 0.30 / 0.075             |

Fuel tank fire control: 0.30 contained, 0.70 burns the car out after 4-10 s; the fuel volume is switched off after a
fuel fire (one per vehicle). Tanks today: sac_rinc 0.10 / sac_hinc 0.10 petrol (x 0.4 diesel); new below.

## Text for files that are not mine

1. tank/tank_light.inc, tank_medium.inc, tank_heavy.inc (line 235 / 349) and tank_armoredcar.inc (238 / 352):
   sac_rinc `fire_engine(0.10)` -> `fire_engine(0.20)`; sac_hinc `fire_engine(0.10)` -> `fire_engine(0.40)`.
   Diesel x 0.4 is applied by robz_fire_engine_pierce (0.08 / 0.16); under the 0.5 alert.
2. tank/safeties/safety_fire.inc line 405 (robz_fire_engine_pierce): put `("robz_ff_fuel_mark")` before
   `{if tagged "ff_diesel"`, change that test to `{if tagged "ffx_dsl"`, and add `{tags remove "ffx_dsl"}` after its
   closing brace, so fuel_diesel (worker T) counts too.
3. moto.inc lines 78-89: sac_rinc `{if rand 0.1 {call "_burn"}}` -> `("robz_ff_engine_rinc")`; sac_hinc
   `{if rand 0.2 {call "_burn"}}` -> `("robz_ff_engine_hinc")`.
4. Tank-block vehicles with a fuel volume (mod tree: ab41, Lancia 1ZM, Ho-Ha, M3A1 Scout, Steyr RSO, Pz I; vanilla
   models not scanned; pz4h, m4a2, t-34 have none): tank.inc damage_process_pierce has no fuel row. Proposal
   (conservative, internal tank feeds the existing engine fire with its own 50 % put-out): before `else volume "engine"`
   (tank.inc about line 896) add `else volume "fuel" {if rand (* %fire_engine 1000000) ("robz_fire_engine_pierce"
   petrol(%fire_engine))}`. No crew kill, no cook-off from it; an outside fuel fire alone cannot wreck a tank.

Earlier rule lines this reverses (car.inc only): the 2026-12-04 "Fuel tanks should themselves not cause a fire for
now" rows in break_armor fuel stay commented; the new live rows sit above them. pierce_fuel (alert
robz_pierce_fuel_called) is still not called. tank.inc:383 and the fuel_leak chain are unchanged.

## Alerts (new)

| name                       | file              | condition                                            |
|----------------------------|-------------------|------------------------------------------------------|
| robz_ff_fuel_tag_missing   | robz_fuelfire.inc | no ff_diesel / fuel_diesel / fuel_petrol; petrol, once |
| robz_ff_fuel_both          | robz_fuelfire.inc | a diesel tag and fuel_petrol together; diesel used   |
| robz_ff_fuel_stuff_unknown | robz_fuelfire.inc | non-bullet round on fuel tank without ptr zenite shell |
| robz_ff_fuel_no_class      | robz_fuelfire.inc | bullet on fuel tank without a calibre class tag      |
Until worker T's tags exist, robz_ff_fuel_tag_missing fires once per car that rolls a fire.

## Simulator
casecompare X x13 (blitz3_6, MG42 belt, 30 hits, engine): no fire in 3 seeds (brk 1/3/3, dstr 6/6/6). The tool has
no incendiary ammo and its MG42 belt is ball / AP, whose rows did not change, so before = after. Not editable here.

## Sources for incendiary fire chances
Little primary data reached; every figure below is secondary. DTIC BRL MR 464 could not be fetched (403).

| figure                                                                | grade                       |
|-----------------------------------------------------------------------|-----------------------------|
| .50 M8 API about 2 rounds per fuel tank fire; M1 incendiary 5-6       | secondary (forum, US trials)|
| M8 API single-shot ignition, P-38 wing tank: 0.50 at 100 m, 0.37 at   | secondary estimate          |
| 400 yd, 0.05 at 1000 m                                                |                             |
| .50 and 20 mm incendiaries "often in the 50-100% range" vs fuel tanks | secondary quoting primary   |
| kinetic hits: rifle 3-5 %, HMG 10-12.5 %, 20 mm 15-20 %               | secondary, unsourced        |
| P(kill) = P(perforate) x P(function) x P(ignite) x P(fire grows)      | primary (abstract only)     |
| B Mk VI (De Wilde) unreliable in trials; small hole limits ignition   | secondary                   |
| JP-8 (kerosene) less prone to gunfire fire than JP-4                  | secondary quoting primary   |
| Panther 63 % / Tiger 80 % (n 5) burned after penetration; T-34 Kursk  | secondary, all causes,      |
| 68 % fire from fuel tanks                                             | shells, not bullets         |
| Engine-hit fire rates, B-32, PmK: nothing found                       | -                           |

URLs: forum.warthunder.com/t/50s-deserve-a-buff/85850/1342 ; forum.warthunder.com/t/military-aviation-ammunition-
visualized-and-overall-effectiveness/212061 ; forum.il2sturmovik.com/topic/91502-change-of-fuel-tanks-fire-rate/ ;
apps.dtic.mil/sti/pdfs/ADA800109.pdf (BRL MR 464, Stein and Torsch) ; firedoc.nist.gov/article/dHcyXYQBWEcjUZEYoKk2
(AFAPL-TR-73-50) ; sites.google.com/site/britmilammo/-303-inch/-303-inch-incendiary ;
en.wikipedia.org/wiki/Incendiary_ammunition ; warhistory.org/article/the-survivability-of-tanks-and-crews ;
forums.matrixgames.com/viewtopic.php?p=2658946 ; fire.tc.faa.gov/pdf/ar98-26.pdf

How the picks follow: engine = fuel-tank ignition of the round at close range x about 0.8 (petrol engine bay:
carburettor, pump, lines, hot exhaust) [I]: M8 0.5 -> 0.40; rifle incendiary about half the .50 M1 -> 0.20.
Diesel x 0.4 (mod rule) for engines, x 0.25 for fuel tanks (liquid diesel is hard to light) [I]. Fuel tank values
take the kinetic and incendiary rows above at the low end. Ball and AP keep today's engine values; the data does
not ask for a change.

| class                    | today | new (petrol) | source figure                   | confidence |
|--------------------------|-------|--------------|---------------------------------|------------|
| rifle incendiary engine  | 0.10  | 0.20         | M1 .50 0.17-0.2 per hit, halved | low        |
| HMG API engine           | 0.20  | 0.40         | M8 about 0.5 per hit, x 0.8     | low-medium |
| 20 mm+ engine            | 0.58  | 0.58 kept    | 50-100 % (already high)         | low        |

## Open points
- entity.set include (above) must land before this is loaded. Rows 1-4 above for their owners.
- No popup text for a fuel fire (localization file not mine).
- ptr, hmgun.ap, 20 mm HEI, dshk ball belt: owner calls. Car fuel_fire handler (block 5) is a new burn path for
  flame and WP on cars: check in game that a molotov on a truck engine burns it at about 0.3.

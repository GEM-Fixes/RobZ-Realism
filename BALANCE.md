Last updated: 2026-11-30

This file lists every change to RobZ Realism 1.31.0 that affects balance or gameplay since the import of the original mod; it is kept up to date with every change to the mod.

# RobZ Realism 1.31.0: balance and gameplay changes

## How to read this file

- Baseline: the imported mod, git commits efd0c93aa..3b6bd4535 ("Start (part N/28)").
- Covered: commits fb2612215..2566d233a (2026-11-16 to 2026-11-19), plus the not yet committed work of 2026-11-19 evening (undo tags shovelall-20261119, mortar60-20261119, pricecalc-20261119d; sections 3, 3a, 3b).
- Undo tag = folder name under `robz realism mod 1.31.0/.arsenal-undo/`. It holds the files as they were before the change. "git only" = no undo folder; undo with git.
- "old -> new" values come from a full macro expansion of the mod over vanilla at each commit, not from the notes.
- Paths are relative to `robz realism mod 1.31.0/resource/`.
- Nothing here was tested in the game. See "Not yet loaded in the game".

## Topics (newest first)

0zzv. Wave 22: materials, walls, truck wear, tripod legs, tank follow-ups (2026-12-03)
0zzu. Armour check, wave 21: every entity group, wrecks, static objects, helmets (2026-12-03)
0zzt. Armour split, wave 20: Pak double shields, Axis trucks on Opel figures (2026-12-03)
0zzs. Armour split, wave 19: towed guns of all nations, soft vehicles, three follow-ups (2026-12-03)
0zzr. Armour split, wave 18: Shermans, German mediums and heavies, T-34 and KV families (2026-11-30)
0zzq. Small arms against soft vehicles, MG mounts and gun shields (2026-11-30)
0zzp. Safety system: open tops and hatches (W9), fire by cause (W7) (2026-11-30)
0zzo. Damage model left-overs (Set 57): AS.42 engine deck, mine rollers that can break, DShK barrel (2026-11-30)
0zzn. Blast rework F-long: built in the blast test range sub-mod only, no RobZ mod data changed (2026-11-30)
0zzm. Damage model fixes on nine vehicles: dead volumes, unbreakable wheels, engines, 0 mm shields (2026-11-30)
0zzl. Shells (Set 54): bouncing rounds burst once, HE speed outliers, AP spall blast only on pierce (2026-11-30)
0zzk. Resupply: 112 missing ammo types refilled, captured ammo at 10 x and capped to load, limits (2026-11-30)
0zzj. Accuracy on the move: every gun on the block of its class; car guns on the tank ladder; 20 mm on AA (2026-11-30)
0zzi. Canister and shrapnel tails: one carrier per shot, started on the shell's line (T-49) (2026-11-29)
0zzh. Armour split, more tanks: Panzer III J / L / M / flame, Jagdpanzer IV L/48, Hun. Tiger, IS family (2026-11-29/30)
0zzg. Armour sheet fixes: IS-122 boxes placed as on the IS-1, Hetzer track outlines, Aufklaerer barrel (2026-11-29)
0zzf. Wear events break modules (W3); a burst inside the plate gets no spall on top (W4) (2026-11-29)
0zze. HE wear pool replaces the old blast counter (W1 + W2); added plates on the no-shatter side of R1 (2026-11-29)
0zzd. Spall only on hits that do not go through; old armour-hit ladder and pool spall rows removed (2026-11-29)
0zzc. Multiplayer set-up audit fixes: name texts, roster entries, vehicle figures, name capitals (2026-11-29)
0zzb. Blast counter typos A and B fixed; shell shatter only on the main plates (rule R1) (2026-11-29)
0zza. Japanese HE rifle grenade: Type 99 grenade from the Type 100 discharger, two 1942-43 rifle squads (2026-11-29)
0zz. Blast values after the corrected fillers; Japanese 37 mm one ring; three fillers from the mods (2026-11-29)
0zy. QF 3.7-inch rows from Gates of Hell, KwK 30 speed, Nebelwerfer 41 and Ha-To masses, Littlejohn price (2026-11-29)
0zx. Small armour plates: study fixes (List A) and new hit boxes (2026-11-29)
0zw. Card data faults: phantom members dropped, breed names fixed, owner picks for six hero cards (2026-11-29)
0zv. Shrapnel rounds stage 1 (Soviet 76 mm, Italian, Japanese); KT-28 speeds; canister follow-ups (2026-11-29)
0zu. Calliope rocket below its 75 mm AP against armour; Goliath charge gets the class shell_maximum (2026-11-29)
0zt. Armour split into the real plates from Gates of Hell; cast factor, mantlets, gun barrel and track pass (2026-11-29)
0zs. Class tags for the classless rounds; HE of 183 mm and up and HE rockets get classes; AZh ampoule fire only (2026-11-29)
0zr. Named error alerts in scripts: three run-time ROBZ-ALERT lines, static checks, a standing rule (2026-11-29)
0zq. Spall and shell-hit crew kills only on body, turret and engine hits; the mantlet counts as turret (2026-11-29)
0zp. Canister rounds, US 37 mm and Soviet 45 / 76 mm: carrier and chance rings, loads, targeting (2026-11-29)
0zo. Masses of shells, ammunition and weapons at real values; Goliath 100 kg blast, kill radius held (2026-11-29)
0zn. Duplicate rounds merged, AA speeds, short Soviet 76 mm own rounds, QF 3.7-inch solid shot and SAP (2026-11-29)
0zm. Big-calibre solid shot: new class shell_big_no_filler for the 25-pdr and 3.7-inch AP shot (2026-11-29)
0zl. Rounds audit follow-up: Littlejohn Daimler, 1944 hero cards, Italian EP 70 mm, KwK 37 smoke, GoH scales (2026-11-29)
0zk. Blast test range sub-mod (untested), blast redesign spec, canister study, fragment inputs: no mod data changed (2026-11-29)
0zj. Captured equipment: one rare round in place of five; the 50 % chance is not possible in the engine (2026-11-29)
0zi. Rounds audit, Axis side: 20 mm HE, Italian EP HEAT, BT-42 HEAT, 1941 PaK 36 card (2026-11-29)
0zh. Rounds audit, Allied side: M61 / M62, 95 mm smoke, 2-pdr HE from 1943, units split by year (2026-11-29)
0zg. "Nebelwerfer 42" is the 28/32 cm Nebelwerfer 41; Ha-To muzzle blast, bomb mass 60 -> 170 kg (2026-11-29)
0zf. Blast values by filler: proposal and tier fixes, grenades, large blocks on the cube-root curve (2026-11-29)
0ze. Type 4 Ha-To: real muzzle velocity and range, heavy mortar instead of rocket (2026-11-29)
0zd. Blast values: Calliope rocket 5.0 -> 5.9 (M8A3), Type 4 Ha-To 30 cm at 50 kg of filler (2026-11-29)
0zc. Weapon jam: only the jammed gun model is blocked, legs free, clearing progress kept (2026-11-28)
0zb. Every breed carries at least 5 bandages: 697 breeds raised or given a new line (2026-11-28)
0za. Bleeding stops after 6 s still, not firing, not hit; shows at once; fire mode kept after crew shock (2026-11-28)
0z. Small shovel: name, tooltip line and mass 16 -> 1 kg (2026-11-28)
0y. Gun elevation at the real limits: M7, both Grilles, 76 mm M1943, Skoda 75 mm (2026-11-28)
0x. Every adaptive-aim weapon now on direct aim: howitzers, infantry guns, Type 4 30 cm mortar (2026-11-28)
0w. Rocket artillery at one third of the real muzzle velocity (2026-11-28)
0v. Cannons: a fixed traverse arc, no carriage turning in place (2026-11-28)
0u. 17 cm Kanone and 21 cm Moerser: barrel tube in line with the shot (2026-11-28)
0t. Howitzer presets: the fixed upward tilt of every shot removed (2026-11-28)
0r. Rockets and launchers at their real muzzle velocity, three weapon fixes, PIAT arc (2026-11-28)
0s. Launch below 45 degrees for the units that hit the sky box (2026-11-28)
0g. Gravity of the direct barrage guns (2026-11-28)
0. Owner rulings of 2026-11-28: prices, veteran rifles, SS ranks, sequences, officer cards, year folder pilot
1. Veteran and elite vehicles and cannons (2026-11-19)
2. Sniper rifles (2026-11-19)
3. Price model (2026-11-19): calculator model, small shovel for every priced breed, 60 mm mortar call-in price
4. Grenade item names (2026-11-19)
5. Soldier breeds: skill, health and kit remap (2026-11-18 / 2026-11-19)
6. Bug fixes in cards, vehicles and props (2026-11-18)
7. Data fixes made with the localization work (2026-11-18)
8. SDK auto fixes (2026-11-17)

## 0zzv. Wave 22: materials, walls, truck wear, tripod legs, tank follow-ups

Loose tree only, not run in the game. Tags: [G] Gates of Hell, [M] MACE, [H] historical ([H1] one source),
[E] estimate asked for by the owner, [I] inferred. Full lists: notes/robz-open-items.md, RESULT blocks of wave 22.

| what                                   | part or value          | before        | after         | source          |
|----------------------------------------|------------------------|---------------|---------------|-----------------|
| material steel                         | steel equivalent       | 0.1           | 0.3           | [H1] / [I]      |
| material concrete                      | steel equivalent       | 0.1           | 0.07          | [H]             |
| material wood                          | steel equivalent       | 0.01          | 0.015         | [H]             |
| material straw                         | steel equivalent       | 0.001         | 0.003         | [I]             |
| material sand, ground, rock, ice       | steel equivalent       | 1.0           | .03 .02 .06 .02 | [H], ice [I]  |
| new materials fabric, glass, misc      | steel equivalent       | none          | .001 .001 .01 | [G]             |
| tree trunk (tree.inc bole)             | thickness              | 3             | 10            | [G]             |
| windows (construction_generic.inc)     | thickness              | 0.2           | 0.01          | [E]             |
| log bunkers (60 defs)                  | walls / roofs          | ray cast 4-18 | 20 / 15 (20)  | [E]             |
| Japanese log bunkers                   | walls / roofs          | ray cast      | 27 / 23       | [E] / [H]       |
| earth bunker dzot                      | body1-11               | 35-431        | 7-86          | [E]             |
| hay bales                              | all                    | 0 or 20       | 2.5-5.1       | [E]             |
| tents                                  | all                    | 0.2, 11-30    | 0.01          | [E]             |
| trench cells ardenn_trench_01-07       | all                    | 50            | 20            | [E]             |
| concrete trench t00-08                 | all                    | 20            | 30            | [E]             |
| trucks (car.ext) pierce durability     | body / engine          | value 60 / 75 | koef 15 / 12.5| owner 107.1     |
| trucks (car.ext) pierce durability     | wheel / cabin          | value 10 / 15 | koef 5 / 10   | owner 107.1     |
| trucks cargo bed (body_back)           | thickness, 5 volumes   | 4             | 2             | [G]             |
| trucks fuel tank                       | thickness, 10 volumes  | 1             | 2             | [G]             |
| trucks glass, windows                  | thickness              | 0 (2 on Blitz)| 0.1           | [G]             |
| towed guns stand area                  | 11 volumes; Pak 44     | 0; 10         | 7             | owner 93.2      |
| mortar class wheels                    | thickness              | 10            | 0.5           | owner 86.1      |
| MG tripod legs                         | thickness              | 7 or 3        | 5             | [E], [M] Type 92|
| AS 42, Lancia 3Ro, M3 GMC              | cradle / pedestal      | 0             | 7             | [E]             |
| AS 42, AB 41                           | gun barrel             | 0             | 20            | [E]             |
| Fiat trucks, AB 41                     | spare wheels           | 0             | 0.5           | owner 86.1      |
| Type 93 scout car                      | MG shields             | 0             | 6             | [E]             |
| Staghound                              | rocket rails           | 0             | 2             | [E]             |
| Isuzu mortar truck                     | tube                   | 0             | 5             | [E]             |
| Chi-Ha 47 and 120                      | turret front           | 25            | 57            | [M]             |
| 38(t) Aufklaerer                       | hull (Ausf. M try)     | 50 / 30       | 50 / 30 kept  | owner, put back |
| Ostwind, Wirbelwind                    | gun cradle             | 0             | 7             | owner 93.2      |
| Jagdpanther, IS-2, ISU, Tiger, Tiger II| inner hull faces       | 60-102        | 0.1           | owner 105.1     |
| Sherman Calliope                       | rocket tubes           | 25            | 2             | [E]             |
| Kugelblitz                             | ball turret / housing  | 30 / 25       | 20 / 30       | [H]             |
| rounds 75 mm (5) and 76 mm (2)         | tag highvel_small      | none          | set           | owner 102.2     |
| helmet against 6.5 mm                  | own row                | fell to c500  | rand 0.85     | [I]             |

## 0zzu. Armour check, wave 21: every entity group, wrecks, static objects, helmets

Loose tree only, not run in the game. Sources: [G] Gates of Hell, [M] MACE, [H] historical ([H1] one source),
[W] War Thunder wiki, [I] inferred. Full lists per group: notes/robz-open-items.md, RESULT blocks of wave 21.

| unit                                   | part              | before  | after       | source                |
|----------------------------------------|-------------------|---------|-------------|-----------------------|
| towed guns, mortars, MG tripods        | trail, stand, legs| 0       | 7           | owner "old carriage"  |
| 8 more guns, PM-38, sGrW 42            | tyres             | 10 / 14 | 0.5         | [G]                   |
| 76 mm M1909 family                     | shield            | 4       | 3.5         | [H]                   |
| DS-39, Maxim 1910/30, SG-43            | shield            | 4       | 6           | [G]                   |
| Vickers, DS-39, Maxim, SG-43           | ammunition box    | 0       | 2           | [G]                   |
| Type 92 / Type 1 HMG                   | tripod            | 3       | 5           | [M]                   |
| Pz IV J                                | hull (per plate)  | 80/30/20| 80/20/30/20 | [G]                   |
|                                        | turret top        | 10      | 16          | [G]                   |
|                                        | skirts            | 10      | 5           | [G]                   |
|                                        | mantlet           | 0       | 50          | [G]                   |
| Panther A                              | glacis            | 85      | 80          | [G]                   |
|                                        | mantlet           | 110     | 94.7        | [G] cast 100          |
|                                        | skirts            | 8       | 5           | [G]                   |
| IS-2 (is122)                           | outer fuel tanks  | 2       | 5           | [G]                   |
| L3 tankettes                           | mantlet           | 0       | 14          | [W]                   |
| Pz 38(t) scout                         | mantlet           | 0       | 30          | [G]                   |
| Marder III H                           | side shields      | 15      | 10          | [G] Marder III M      |
| Sd.Kfz. 7/2                            | cab               | 8       | 14.5        | [G]                   |
|                                        | side shields      | 10      | 4.5         | [G]                   |
| Sd.Kfz. 7, Steyr RSO                   | body              | 6 to 8  | 2           | [G] Opel Blitz        |
|                                        | engine            | 2 / 10  | 1.5         | [G] Opel Blitz        |
| LCVP                                   | sides, ramp       | 55 / 10 | 6.35        | [H]                   |
| M3 GMC (np_t15)                        | gun shield        | 0       | 15.9 / 6.35 | [H] / [H1]            |
| Humber, Staghound, Sd.Kfz. 234/3, 250/9| gun barrel        | 0       | 20 to 25    | [G]                   |
| Lancia 3Ro                             | gun shield        | 0       | 8           | [H1]                  |
| AA trucks (fiataa35, isuzutx40_aa)     | mount, platform   | 10 to 15| 2           | owner "opel"          |
| K-50 tractor                           | body / engine     | 3 / 3   | 2 / 1.5     | owner "opel"          |
| engineer trucks (5)                    | inventory box     | 0.2 to 8| 1           | mod ammunition crate  |
| wrecks (about 182 of 410)              | hull faces        | 0       | living value| same vehicle alive    |
| log bunkers (61 defs)                  | class             | heavy   | medium      | [G] earth pillbox     |
| concrete bunker roofs (5)              | 0.69 m slab       | 7       | about 69    | [I] material concrete |
| Czech hedgehog / Belgian gate          | steel             | 150 / 5+| 80          | [G]                   |
| camo nets, wire coils, baskets         | thickness         | to 50   | 0.01 to 4   | [G] convention        |
| hay bales                              | thickness         | 20      | 0           | [G] straw             |
| spades                                 | thickness         | 10      | 1           | real                  |
| helmet items (8 sets)                  | head armour       | on / off| by real item| [H]                   |

Scripts: a turret hit roll that reports the vertical drive now destroys it (was the turret drive, chance 0.4);
the breech fire roll (0.5) now breaks the vertical drive (named a part nothing has). No chance or damage figure
changed. Test range only: knock down v3 and one posture scale (kneeling 1.30, lying 2.00, lying braced 2.40,
cover 2.50, cover braced 1.60).

Effect: gun carriages and tripods no longer let rifle bullets through for free; wrecks give cover again; log
bunkers now break under 57 mm HE; soft parts on halftracks and trucks take rifle fire like an Opel Blitz.

## 0zzt. Armour split, wave 20: Pak double shields, Axis trucks on Opel figures

Loose tree only, not run in the game. Sources: [G] Gates of Hell, [H] historical.

| unit                                   | part            | before | after        | source              |
|----------------------------------------|-----------------|--------|--------------|---------------------|
| Pak 38, Pak 40 (6 defs)                | shield          | 8      | 4 + 4, 25 mm | [H] two 4 mm plates |
| Italian, Hungarian, Japanese trucks    | body, bed       | 4      | 2            | [G] Opel Blitz      |
|                                        | cab             | 1.5    | 2            | [G] Opel Blitz      |
|                                        | engine          | 6      | 1.5          | [G] Opel Blitz      |
|                                        | wheels          | 2      | 0.5          | [G]                 |
|                                        | fuel tank       | 1      | 2            | [G]                 |
| np_sdkfz8 tractor                      | body            | 8      | 2            | [G] Opel Blitz      |
|                                        | engine          | 10     | 1.5          | [G] Opel Blitz      |
|                                        | wheels          | 5      | 0.5          | [G]                 |
| guzzi-sa500                            | body, engine    | 1      | 1.5          | [G] BMW motorcycle  |
| blitz3_6eng                            | inventory box   | 8      | 1            | mod ammunition crate|
| Willys 50 and AT                       | shield4         | 0      | 6            | spelling fix        |

Effect: a front hit on a Pak 38 or Pak 40 shield meets 4 then 4 with a gap instead of one 8. Trucks of all Axis
nations now take rifle fire alike. Open: thin plates at or under the pierce threshold wear slower per hit.

## 0zzs. Armour split, wave 19: towed guns of all nations, soft vehicles, three follow-ups

Owner 2026-11-30: "Then keep working on the armor updates"; 2026-12-03: 85.1 "use actual", 85.2 "double", 85.3
"yes", 86.1 to 86.6. Loose tree only, not in the packed game copy, not run in the game [T]. Full tables (part,
before, after, source line) per group: E:/arsenal-tmp/wave19/splits/<group>.records.md (gerguns, gerflak, sovguns,
usguns, ukguns, italhunguns, japguns, axiscars, alliedsoft, follow4); armour sheets beside them. Values in mm.
[G] = Gates of Hell, [M] = MACE, [H] = historical source.

Rules of this wave: carriage (body), top carriage (turret) and trails keep the old class values 10 / 7 / 0 unless
that gun has its own figure (85.1); a spaced shield on one volume gets one plate figure, never the sum; the old
thick figures on tyres are dropped for the reference tyre figure 0.5 (86.1); barrels take the per-gun figure (86.2).

| group                  | barrel (old 7)          | shield                                   | wheels (old 14 or 10) |
|------------------------|-------------------------|------------------------------------------|-----------------------|
| Pak 36                 | 20                      | 5 -> 4.5                                 | 0.5                   |
| Pak 38, Pak 40         | 25                      | 8 kept (open: two 4 mm plates, Set 88)   | 0.5                   |
| Pak 43, Pak 44 [M]     | 30                      | 10 kept / no figure                      | 0.5                   |
| leIG 18, sIG 33        | 20 / 30                 | none / 4 -> 8                            | 0.5 / 10 solid        |
| leFH 18, sFH 18        | 30                      | 4 -> 10 / none                           | 10 solid              |
| Moerser 18, 17 cm K 18 | 50, carriage 10 -> 25   | none                                     | 10 solid              |
| Nebelwerfer 41, 42     | tubes 7 -> 6            | none                                     | 0.5                   |
| Karl                   | 30 -> 50                | body 30/20/10 -> 15, engine 40 -> 15     | tracks kept           |
| 2 cm Flak 38, Vierling | 15 / no volume          | 4 -> 4.5 / 4 -> 5                        | 0.5                   |
| 3.7 cm Flak, 8.8 cm    | 20 / 30                 | none / Flak 18 4 -> 10, Flak 36 10 kept  | 0.5                   |
| ZiS-2, ZiS-3           | 25                      | 4.5 -> 8                                 | 0.5                   |
| 45 mm M-37, M-42, M-43 | 20                      | 4.5 / 7 kept; M-43 4 -> 4.5              | 0.5                   |
| BS-3, D-1 [M], M-30    | 30                      | 10 -> 8 / 10 kept / 4 -> 10              | 0.5                   |
| 52-K, ML-20, 61-K      | 30 / 30 / 20            | 4 kept / no volume / none                | 0.5                   |
| B-4, Br-5              | 25 -> 30                | B-4 7 -> 8                               | tracks 20 kept        |
| Maxim, DS-39, DShK     | unchanged               | 4 -> 6 / 4 -> 6 / 4 -> 8                 | DShK 10 solid         |
| US 155 mm and 203 mm   | 30                      | M114 10 -> 5; Schneider 10 -> 4          | 0.5; GPF, Schneider 10|
| 105 mm M2A1, 75 mm M1A1| 30                      | 4 -> 5 / none                            | 0.5                   |
| 37 mm M3, 3 inch M5    | 20 / 30                 | 4 -> 4.5 / plates 7 -> 8                 | 0.5                   |
| Maxson quad .50        | none                    | 4 -> 5                                   | 0.5                   |
| 2 pdr, 6 pdr, 17 pdr   | 20 / 25 / 25            | 4 -> 5 / 8 / 8                           | 0.5                   |
| 25 pdr, BL guns, 3.7 AA| 30                      | 25 pdr 4 -> 8; others no volume          | 0.5; BL 6, 7.2: 14    |
| Bofors 40, 37 PstK/36  | 20                      | none / turret volume 7 -> 5              | 0.5                   |
| Oerlikon, Land Mattress| 15 / frame 6            | 4 kept                                   | 0.5                   |
| Resita 75 mm [H]       | unchanged               | 4 -> 6, second 6 mm plate behind (85.2)  | unchanged             |
| Solothurn [M]          | unchanged               | body 10 -> 6                             | unchanged             |
| Type 90, Type 91 [M]   | 30                      | 4 confirmed                              | 10                    |
| Type 96 150 mm [M]     | 30                      | 10 -> 4 (86.4)                           | 10                    |
| Type 2 20 mm [M]       | 20                      | no volume                                | 0.5                   |
| Type 1 47 mm [M]       | 20                      | 4 -> 4.5                                 | 0.5                   |
| Type 89 15 cm [M]      | 30                      | not built (no shape to follow, Set 87)   | 0.5                   |

Soft vehicles (owner 86.6), per-def lines over the shared areas of properties/car.ext (body 4, cab 1.5, engine 6,
wheels 2), car.ext itself unchanged:

| vehicle                               | body and bed | cab  | engine | wheels | other                          |
|---------------------------------------|--------------|------|--------|--------|--------------------------------|
| Opel Blitz group (7), Kfz. 15         | 2            | 2    | 1.5    | 0.5    | fuel tank 1 -> 2               |
| Kuebelwagen (2), Schwimmwagen         | 1.5          | -    | 1.5    | 0.5    | fuel tank 2 (Kuebelwagen)      |
| Bedford, GMC, ZiS-5, GAZ-AAA 4M       | 2            | 2    | 1.5    | 0.5    | canvas 0.5; 4M mount 6; fuel 2 |
| GAZ-67B, Willys (7 defs)              | 1.5          | -    | 1.5    | 0.5    | jeep gun shields 8 -> 6 [M]    |
| BM-13, BM-31, BM-8-48                 | 2.5          | 2.5  | 1.5    | 0.5    | rails 6 or 10 -> 2             |
| Dodge WC-55 (M6 GMC)                  | 2            | -    | 1.5    | 0.5    | shield 5 -> 6.35, barrel 20    |
| Motorcycles (6 defs, one model)       | 1 -> 1.5     | -    | 1.5    | 2 kept |                                |
| Sd.Kfz. 251 copies (car folder)       | hull 15 -> 8 sides and rear, 14.5 nose, 10 driver plate; MG shield 8     |

\Allied wheels 2 -> 0.5 and fuel tanks 1 -> 2 (17 defs whose model has a fuel volume) were set the same day.

Follow-ups: np_sdkfz8_flak bonnet 15 -> 5, frame and platform 15 -> 14.5 (86.3 "keep"); Turan III and veteran
turret rear wall re-tagged left -> rear in turret1.vol and turret2.vol (reads 25); Puma gun.vol re-tag: cast
mantlet cone 10 -> 40.3, nose 10 -> 80.6, inner back 0.1.

Known side effect, not fixed [T]: body and engine figures under the pierce threshold 3 of car.ext wear slower per
hit than the old 4 and 6 (wear = 0.5 x thickness / durability at or under the threshold). Shots still pass through
to crew and cargo. A fix belongs in car.ext.

Unchanged for want of a reference: Italian, Hungarian and Japanese trucks and cars; gun truck shields and turrets
(3ro, fiataa35, isuzutx40_aa); np_sdkfz8 tractor; K-50 tractor; 76mm_m1909; type41_mountaingun; type4_75mm; pak57;
swg41; both Italian 20 mm AA guns; obice14940; obice210; cannone9053; Skoda mountain gun; 44M launcher; Brixia; MG
stand bodies (3, owner 59.6 a).

## 0zzr. Armour split, wave 18: Shermans, German mediums and heavies, T-34 and KV families

Owner 2026-11-30: "yes begin doing it token efficently while maintaining accuracy". Loose tree only, not in the
packed game copy, not run in the game [T]. Method and rules: topic 0zt and 0zzh. Full tables (slot, before, after,
real plate, source line) per tank: E:/arsenal-tmp/wave18/splits/sherman75.records.md, shermanlate.records.md,
germedium.records.md; armour sheets before and after beside them in <group>/sheets. Values in mm; "cast" = nominal
x cast factor. The class macro areas are set to 0 where a volume now reads its own plates.

### Shermans, 75 mm and 105 mm

Folders (entity/-vehicle/tank_medium): m4, m4a1, m4a1_eng, m4a2, m4a3_75, m4a3_105, m4a3_zippo, m4a3c, m4a4,
m4a4_tulip. 11 defs, data only.

| tank                          | part                  | old       | new                          |
|-------------------------------|-----------------------|-----------|------------------------------|
| M4A3 75 / 105 / Zippo / M4A3C | nose, upright part    | 38        | 103.5 (cast 107.9)           |
|                               | nose, curve           | 64        | 44.3 (cast)                  |
|                               | glacis                | 51        | 63.5                         |
|                               | hull roof             | 22        | 19.5                         |
|                               | sponson floor         | 22        | 9.5                          |
|                               | belly                 | class     | 25.4                         |
|                               | turret front          | 76        | 69.2 (105 mm: 69.0)          |
|                               | turret sides and rear | 51        | 44.3                         |
|                               | turret roof           | 25        | 21.0 (105 mm: 15.9)          |
|                               | mantlet               | 89        | 82.7 (105 mm: 91 -> 84.8)    |
|                               | mud guards            | 8         | 5                            |
| M4A4, M4A4 Tulip              | nose                  | 51        | 44.1                         |
|                               | glacis                | class     | 50.8                         |
|                               | belly                 | class     | 12.5                         |
|                               | turret front / sides  | 76 / 51   | 69.2 / 44.3, roof 21.0       |
|                               | gun shield / collar   | 89        | 82.7 / 44.3                  |
|                               | mud guards            | 8 (T: 35) | 5                            |
| M4, M4A1, M4A1 eng, M4A2,     | hull and turret       | class     | own blocks: M4 nose 103.5,   |
| M4A2 76W (old model)          |                       | values    | glacis 50.8, sides 38.1;     |
|                               |                       |           | M4A1 cast glacis 44.1, cast  |
|                               |                       |           | sides 32.3; M4A2 nose 44.1;  |
|                               |                       |           | 76W glacis 63.5, turret 56.4 |

Not changed: m36b1 (open-topped, own pass), m4a3m (mine roller), engine box inside, M4A3C rocket tubes.
M4A2 76W: the RobZ model has the 56 degree hull; the figures of the real 47 degree hull were brought over.

### Late Shermans

Folders: m4a1_76w, m4a1_76w_eng, m4a3e8, m4a3e8_fury, m4a3e2_jumbo, m4a3e2_jumbo_76, m4a4_firefly. 11 defs, data
only.

| tank                     | part                    | old      | new                             |
|--------------------------|-------------------------|----------|---------------------------------|
| M4A3E8, Fury             | nose                    | 64       | 103.5 (cast 107.9)              |
|                          | glacis                  | 51       | 63.5                            |
|                          | sides / roof / belly    | class    | 38.1 / 19.5 / 25.4              |
|                          | turret (T23)            | 64       | 56.4 (cast 63.5), roof 18.3     |
|                          | mantlet, rotor block    | 89       | 83.8                            |
| Jumbo, Jumbo 76, veteran | nose                    | 102      | 139.7                           |
|                          | glacis                  | 114      | 101.6                           |
|                          | upper / lower sides     | 38 / 76  | 76.2 / 38.1                     |
|                          | turret                  | class    | 152.4, front roof 56.4, roof 21 |
|                          | mantlet                 | 178      | 178 (kept)                      |
| Firefly (3 defs), Tulip  | nose                    | 51       | 44.1                            |
|                          | glacis / belly          | class    | 50.8 / 12.5                     |
|                          | turret front / sides    | 76 / 51  | 69.2 / 44.3, rotor 82.7         |
|                          | mantlet                 | 89       | 44.3                            |
|                          | second "plate1" block   | read 0   | plate2, 25.4                    |
| M4A1(76)W, eng           | glacis / sides (cast)   | class    | 56.4 / 32.3, nose 103.5         |
|                          | turret / gun shield box | class    | 56.4 / 83.8                     |
|                          | engine                  | 25       | its own plates                  |

Left for lack of a slot or volume: Jumbo final drives 114.3, Firefly side applique 63.5, turret front roof on the
m4a1 and Fury models. Kept at the Gates of Hell figure: Firefly hood top 44.1, hull roof 19.5.

### German mediums

Folders: pz3f, pz4f, stug3e, stug3f, stug3f_8, stug4g, nashorn, hummel. 14 defs and incs, 8 .vol files.
Model edits (side bytes of .vol files only, file sizes unchanged): pz3f body1 and body2; pz4f body1; stug4g body1;
stug3f and stug3f_8 body and body2. Hetzer and Hetzer ger2 were split before.

| tank                      | part                       | old          | new                          |
|---------------------------|----------------------------|--------------|------------------------------|
| Panzer III E / F / F ger2 | hull rear                  | 50 (E: 21)   | 20                           |
|                           | roof / glacis / belly      | 22 / 30 / 22 | 16 / 25 / 16                 |
|                           | mantlet ("mantled")        | read 0       | 20, layered                  |
| Panzer IV D / E / F       | glacis                     | 30 to 50     | 20                           |
|                           | belly / roof               | 22 / 22      | 10 / 12                      |
|                           | mantlet ("mantled")        | read 0       | 35 / 35 / 50, layered        |
| Panzer IV E [I]           | nose / driver plate / side | class        | 50 / 60 (30+30) / 40 (20+20) |
|                           | turret front / sides       | 50 / 30      | 30 / 20                      |
| StuG III E                | roof                       | 17           | 10, glacis 25, deck 16       |
| StuG III F, F/8           | hull volume "body"         | not declared | declared: glacis 25, roof    |
|                           |                            |              | 10, belly 15                 |
| StuG III F/8              | front / mantlet            | class / 80   | 80 (50+30 [I]) / 50          |
| StuG IV, veteran [I]      | glacis                     | 80           | 20                           |
|                           | belly, deck / rear / roof  | 30 / 30 / 30 | 10 / 20 / 10                 |
|                           | mantlet / side shields     | 0 / 10       | 50 / 5                       |
| Nashorn (2 defs), Hummel  | compartment walls          | 20 / 30      | 10                           |
|                           | compartment top            | 15           | 0.1 (open)                   |
|                           | hull rear / gun shield     | 20 / 20      | 10 / 15                      |

Left: engine volumes still on the class value (Nashorn and Hummel 30 all round, Panzer IV E top 22); StuG IV cab
roof 30 and casemate floor 30 (no source). Kept at the Gates of Hell figure: Panzer IV D hull side 30 (real 20),
Panzer III rear 20 (real 21). Bolted-on plates are entered as one summed figure, as on the built StuG III G.

### German heavies

Folders (tank_heavy, pz5d in tank_medium): pz5d, sdkfz182b, jagdtiger, elefant, sturmtiger, pzkpfw756. 8 defs.
Records: E:/arsenal-tmp/wave18/splits/gerheavy.records.md. pz6e_205 is a skin folder without a def.
Model edits: elefant.mdl + boxes body5, body6; sturmtiger.mdl + box body6; pzkpfw756.mdl + boxes body4, body5,
body6; pzkpfw756 engine.vol: 2 deck triangles re-tagged rear -> top. Not run in the game [T].

| tank                    | part                       | old              | new                           |
|-------------------------|----------------------------|------------------|-------------------------------|
| Panther D               | hull front / side / rear   | 85 / 82 / 62     | 80 / 80 / 60, roof 16, belly  |
|                         |                            |                  | 30                            |
|                         | turret                     | class            | 100 / 45 / 45 / 17            |
|                         | mantlet                    | 100              | 94.7 (cast 100), layered      |
|                         | skirts                     | 8                | 5                             |
| Tiger II, early turret  | belly                      | 40               | 25                            |
|                         | turret front               | 110              | 100                           |
|                         | mantlet                    | 110              | 117.4 (cast 120)              |
|                         | skirts                     | 10               | 5                             |
| Jagdtiger (2 defs)      | hull, one value per side   | 250 / 150 / 150  | per plate: casemate front 250,|
|                         |                            |                  | glacis 50, lower front 100,   |
|                         |                            |                  | sides 80, belly 25            |
|                         | mantlet                    | 500              | 200                           |
|                         | skirts                     | 8                | 5                             |
| Elefant (2 defs)        | nose, driver plate         | 200              | 100 base + 100 own layer      |
|                         | sponson floors             | class            | 25                            |
|                         | mantlet                    | 125              | 123.3 (cast)                  |
| Sturmtiger              | sides upper / lower        | class            | 80 / 60                       |
|                         | glacis / belly, deck       | class            | 60 / 25                       |
|                         | lower nose                 | class            | 100 base + 50 own layer       |
|                         | skirts                     | 8                | 4 [I]                         |
| Captured KV-1 1942      | hull front / rear / sides  | class            | 75 / 75 / 90, roof 40         |
|                         | add-on plates (3 boxes)    | in the base value| 25.0 / 20.7 / 20.7 (cast)     |
|                         | turret / turret roof       | 75               | 100.2 (cast) / 34             |
|                         | engine box                 | 40 75 60 40      | 10 90 60 30, deck reads 30    |
|                         | skirts                     | 25               | 5                             |

Left: no cupola volume on Panther D and Tiger II; Sturmtiger MG port 150 (no volume); Elefant glacis strip 40, gun
shield 80, belly 50 kept; captured KV-1 mantlet 90 kept (one volume for centre 50 and cheeks 105).

### T-34 family

Folders (entity/-vehicle/tank_medium): t34_0, t34_1, t34_3, t34_3_43, t34_3_fin, t34_3_ger2, t34_41, t34_42, t34m,
su85, su100, su122. 19 defs and incs. Records: E:/arsenal-tmp/wave18/splits/t34.records.md.
Model edits (side bytes of .vol files only): t34_3, t34_3_43, t34_3_fin body1 and turret1; t34_41 and t34_42 body1
and body2; t34m body1. Cast: 45 -> 38.6, 53 -> 46.2, 75 -> 68, 90 -> 83.8, 100 -> 94.7. Not run in the game [T].

| tank                              | part                     | old               | new                       |
|-----------------------------------|--------------------------|-------------------|---------------------------|
| T-34 1940 (t34_0), T-34-57 (t34_1)| hull                     | class             | as t34_2, nose beam 94.7  |
|                                   | turret / roof            | 52                | 45 / 15                   |
|                                   | mantlet                  | class             | 12.2 (t34_0), 45 (t34_1)  |
| T-34-85 (t34_3, guard, OT, ger2)  | turret front / side /    | 90 / 75 / 75 / 22 | 83.8 / 68 / 45.2 / 16.4   |
|                                   | rear / roof              |                   |                           |
|                                   | mantlet                  | class             | 83.8, layered             |
| T-34-85 (elite, 1943, Finnish)    | hull and turret          | class             | own blocks: hull 45, roof |
|                                   |                          |                   | and deck 20, turret as    |
|                                   |                          |                   | above                     |
| T-34 1941, 1942, STZ              | upper hull side          | 16 / 22 (belly)   | 40                        |
|                                   | hull rear / deck         | class             | 40 / 16                   |
|                                   | turret                   | 52                | 45 welded (1941, STZ [I]),|
|                                   |                          |                   | 46.2 cast (1942)          |
|                                   | turret roof              | class             | 15 / 12.2                 |
| T-34 tractor (t34m)               | hull                     | class             | 45, upper side 40, deck 16|
| SU-85, SU-100, SU-122, guards     | front                    | class             | 45 / 75 / 45              |
|                                   | driver hatch             | class             | 68                        |
|                                   | mantlet                  | 75 / 75 / 65      | 45.2 / 68 / 45.2, layered |
|                                   | spare track              | 15                | 10                        |

Left: no MG port, cupola or mud guard volumes on these models; glacis and nose share one slot on t34-85.mdl and
the SU-85 / SU-100; SU-100 engine box front still reads 110; the built t34_2 hull (ot34__body1.vol) still has the
upper side on the belly slot. The 1943 T-34-85 uses the 1944 figures of Gates of Hell.

### KV family and Soviet light tanks

Folders: tank_heavy kv1, kv1_41 (also KV-1S, KV-8, SU-152), kv2, kv85; tank_light t70, su76, bt5, bt7, bt7a, t26,
zis30. 25 defs, data only (no model edit). Records: E:/arsenal-tmp/wave18/splits/kv.records.md. Not run [T].

| tank                         | part                      | old       | new                              |
|------------------------------|---------------------------|-----------|----------------------------------|
| KV-1 1942 (3 defs)           | lower front               | 100       | 94.0 (cast, 75+25)               |
|                              | glacis / driver plate     | 75 / 100  | 54.9 / 97.5                      |
|                              | sides                     | 75        | 90                               |
|                              | turret (cast)             | 75        | 100.2                            |
|                              | mantlet / gun             | 90 / 30   | 83.8 and 68.0, layered / 25      |
| KV-1 1940, 1941, KV-8        | driver plate, lower front | 75        | 94.0                             |
|                              | glacis / roof / deck      | class     | 54.9 / 40 / 30, upper rear 52    |
|                              | turret                    | class     | 75 / 90 / 90                     |
|                              | mantlet                   | 120       | 68.0 or 83.8                     |
|                              | screens (kv1_40)          | class     | turret 30, hull 25               |
| KV-1S (3 defs)               | glacis / nose             | class     | 65.3 / 75.3                      |
|                              | turret (cast)             | class     | 75.3 / 68.0, roof 25             |
|                              | mantlet                   | class     | 83.8 face / 48.1                 |
| KV-2                         | nose                      | 75        | 90.0, glacis 54.9, belly 20      |
|                              | turret / mantlet          | 75 / 110  | 75 (roof 30) / 90 face, 75       |
| KV-85 (2 defs)               | nose                      | 100       | 75.3, glacis 65.3, sides 60      |
|                              | turret / mantlet          | class / 95| 94.7 (roof 25) / 100             |
| SU-152                       | casemate front / sides    | class     | 75 / 60, nose 75                 |
|                              | mantlet                   | 60        | 94.7 (cast)                      |
| T-70 (2 defs)                | glacis                    | 15        | 35 [I]                           |
|                              | turret front / mantlet    | class     | 50 / 43.3 (cast)                 |
| SU-76M (2 defs)              | glacis, casemate front    | class     | 25, casemate sides 10            |
|                              | gun                       | 25        | 20                               |
| BT-7 (4 defs), BT-7A         | hull                      | class     | nose 20, sides 15, glacis 15,    |
|                              |                           |           | rear 13, roof 10, belly 6        |
|                              | turret                    | class     | 15 / 13                          |
| T-26                         | deck / belly / roof       | class     | 7 / 6 / 10                       |
| ZiS-30                       | cab front / rest / shield | class     | 10 / 7 (deck 5) / 8              |
| BT-5                         | turret                    | class     | front 20, sides and rear 15      |

Left: SU-152 has no lower hull volume; kv1_41 and KV-8 screens stay 25; SU-76M lower nose shares the glacis slot;
BT-5 hull kept as it was (no sure source).

Wave 18a in all: 88 defs and incs, 20 .vol side re-tags, 3 .mdl (6 new boxes), 54 unit folders.

### Wave 18b: US tanks

Folders: m8, m24, m15_contraereo, lvt4, grant_m3, m3grant, m3stuart_early, m26_pershing, m26e4. 11 files, 13
defs, data only. Records: E:/arsenal-tmp/wave18/splits/ustank.records.md. Not run in the game [T].

| tank                    | part                        | old            | new                            |
|-------------------------|-----------------------------|----------------|--------------------------------|
| M8 HMC                  | lower nose / sides / roof   | 38 / 28 / 10   | 63.5 / 28.5 / 12.7             |
|                         | turret top (open)           | 25             | 0.1                            |
|                         | turret front, gun face      | class          | 38.1                           |
|                         | fenders / gun               | 2.5 / 15       | 5 / 25                         |
| M24                     | belly / turret roof         | 13 / 25        | 19 / 13                        |
| LVT(A)(4)               | hull front                  | 38             | 12.7 [I]                       |
|                         | sides, rear, roof           | 25 / 6         | 6.35 [I]                       |
|                         | turret top (open) / track   | 6 / 20         | 0.1 / 15                       |
| M15/42 contraereo       | open top                    | 42             | 0.1                            |
| M3 Lee                  | hull nose / roof / belly    | 51 / 51 / 51   | 44.1 (cast) / 22 / 25          |
|                         | turret                      | 76 / 51 / 32   | 44.1 / 32.3 / 18.3 (cast)      |
|                         | sponson mantlet             | 76             | 38.1                           |
| Grant                   | hull front / roof / belly   | class / 51     | 50.8 / 12.7 / 25               |
|                         | turret front / roof / rear  | class          | 69.2 / 26.6 / 44.1 (cast)      |
|                         | mantlet                     | 76             | 38.1                           |
| M3 Stuart early         | front / roof / belly        | 29             | 44.4 / 15.8 / 10               |
|                         | turret front / sides / gun  | 25 / 15        | 38.1 / 31.8 / 20               |
| M26 Pershing (2 defs)   | glacis / sides              | 102 / 76       | 96.9 / 69 (cast)               |
|                         | roof / belly / firewall     | class / 102    | 18.1 / 20.7 / 40               |
|                         | turret / rotor / mantlet    | class / 114    | 96.9 and 69 / 102 / 110.5      |
| M26E4 (2 defs)          | as the Pershing, and        |                |                                |
|                         | boiler plates               | 8 (read)       | 13                             |
|                         | shield5 / counterweight     | class / 6      | 80 / 50                        |
|                         | mantlet                     | 127            | 110.5                          |

Left: M15/42 has no source; Lee and Grant hull front is one slot, their gun area stays 20; M24 sides one slot;
M26E4 turret side plates and track links have no volumes.

### Wave 18b: German light carriers

Folders: ostwind, welberwind, kblitz, sig33b, sdkfz138_1, grille, marder_3h, marder_3m, wespe (sdkfz303, the
Goliath, skipped). 11 defs and incs. Model edits (side bytes of .vol files only): kblitz body1; grille body1,
body5; marder_3m body10, body9. Records: E:/arsenal-tmp/wave18/splits/gerlight.records.md. Not run [T].

| vehicle                   | part                         | old            | new                          |
|---------------------------|------------------------------|----------------|------------------------------|
| Ostwind (2), Wirbelwind   | hull, every slot             | 80 / 30 / 30 / | nose 80, walls 30, glacis 20,|
|                           |                              | 20             | rear 20, belly 10, roof 12   |
|                           | turret / open top            | 20             | 25 or 16 / 0.1               |
| Kugelblitz                | glacis, rear / belly         | 30 / 20        | 20 / 10 (Panzer IV J hull)   |
| sIG 33 B                  | casemate sides / deck / belly| 30 / 22 / 22   | 50 / 25 / 15                 |
| Grille M, Marder III M    | hull front / glacis / belly  | 50             | 15 / 10 / 8                  |
|                           | compartment walls            | 50 / 15        | 10 outside, 0.1 inside       |
|                           | mud guards                   | class          | 4 [I]                        |
| Grille H                  | front / open top             | 50             | 15 / 0.1 (Grille M figures)  |
| Marder III H              | glacis / roof                | 15             | 12 / 8                       |
|                           | compartment walls, mantlet   | 15             | 10                           |
| Wespe (2)                 | walls / glacis / belly       | 20 / 30 / 15   | 15 / 20 / 8                  |
|                           | cab / open top               | class          | 20 and 8 / 0.1               |

Left: engine volumes on the class value; Ostwind and Wirbelwind mantlet reads 0; sIG 33 B deck also runs under
the casemate; Marder III H side shield boxes 15; Kugelblitz turret 30 (no source).

### Wave 18b: US tank destroyers and carriers

Folders: m10wolverine, m36, m18, m7, m12gmc, m19, m4a3m, and m4a3_75/m36b1.def. 15 defs, data only. Records:
E:/arsenal-tmp/wave18/splits/ustd.records.md. Not run in the game [T].

| vehicle                 | part                          | old          | new                           |
|-------------------------|-------------------------------|--------------|-------------------------------|
| M10 (3 defs)            | nose / glacis                 | 38 / 51      | 44.1 (cast) / 38.1            |
|                         | lower / upper sides           | 19 / 25      | 25.4 / 19.05                  |
|                         | deck                          | 223          | 9.5                           |
|                         | turret front / top            | 35 / 19      | 57.15 / 0.1                   |
|                         | counterweights                | class        | 43.3 (50 cast)                |
| M36 (2 defs)            | nose / upright faces          | class        | 44.1 / 103.4                  |
|                         | turret / top / bustle         | 32 / 127     | 31.7 / 0.1 / 25.4             |
| M36B1                   | glacis / sides / nose         | 64 / 51      | 63.5 / 38.1 / 44.3 (cast)     |
|                         | turret / bustle / skirts      | class / 8    | 31.7 / 25.4 / 5               |
| M18                     | hull / floor                  | 32 / 8       | 12.7 / 8                      |
|                         | turret front / sides / top    | class        | 25.4 / 12.7 / 0.1             |
|                         | mantlet                       | 19           | 25.4                          |
| M7 (2 defs)             | nose                          | 64           | 44.1                          |
|                         | superstructure front / sides  | 38           | 50.8 / 12.7, top 0.1          |
| M12 (2 defs)            | nose / sides / cab front      | 19           | 44.1 / 38.1 / 50.8            |
| M19                     | class areas                   | class        | 0: own 12.7 / 25.4 / 13 [I]   |
| M4A3M mine roller (3)   | nose / glacis / roof          | 64 / 51      | 44.1 / 50.8 / 19.5            |
|                         | driver hoods / shields        | 0            | 32.3, 44.1, 15.9 / 5          |

Left: M10 belly and M36B1 nose hold two plates in one slot; M36B1 engine bottom 19.5 (real 9.5); M18 shields 10;
engine boxes and gun barrels not touched.

Owner 2026-11-30 "74.1 a / 74.2 a": the M10 upright nose faces stay 44.1. The 1942 M10 (m10wolverine_42.def) has
no counterweights: volumes turret2 and turret3 are switched off for shells, blasts and thrown things; the turret
rear behind them is 25.4. The model still shows them. The other two M10 defs keep the 43.3 counterweights.

### Wave 18b: British tanks

Folders: churchill_avre, churchill_crocodile, churchill_mk_vii, challenger_a30, cometa34, crusaderaa1,
crusaderaa2, crusaderi, achilles, archer, matildamk1, mk4, mk6. 24 files (23 defs, 1 inc), data only. Records:
E:/arsenal-tmp/wave18/splits/british.records.md. Not run in the game [T].

| tank                       | part                          | old          | new                           |
|----------------------------|-------------------------------|--------------|-------------------------------|
| Churchill VII, Crocodile   | nose / driver plate           | 152          | 139.7 / 152.4                 |
|                            | sides / pannier               | 95           | 82.55 and 57.15 / 95.25       |
|                            | turret front / sides / roof   | class        | 152.4 / 89.4 (cast) / 20      |
| Churchill AVRE             | front / sides                 | 152 / class  | 76.2 and 89 / 50.8 and 63.5   |
|                            | turret front / sides          | 152          | 82.7 / 69.2                   |
|                            | engine side                   | 95           | 63.5                          |
| Churchill IV, IV 1942,     | driver plate / glacis / nose  | class        | 89 / 38 / 76.2                |
| V CS, IX, Kangaroo         | sides                         | class        | 50.8 / 38.1                   |
|                            | Kangaroo hull                 | 152          | 89 [I]                        |
| Comet (2 defs)             | hull front upper / nose       | 76           | 76.2 / 63.5                   |
|                            | sides / turret front, sides   | 43 / class   | 36.1, 42.5 (cast) / 102, 63.5 |
| Challenger (2 defs)        | hull / sides                  | 64 / 51      | 63.5 / 29                     |
|                            | turret front / sides          | 101 / 20     | 102 / 63                      |
| Crusader I, I CS, II       | hull front / sides            | 28, 32 / 27  | 20, 34.3 / 14                 |
|                            | turret / mantlet              | class / 20   | 20, 31.75 / 33.1 (cast)       |
| Crusader III (2 defs)      | hull and turret / mantlet     | 46, 27 / 32  | per plate 14 to 40.2 / 50.8   |
| Crusader AA I / AA II      | turret                        | 25 / 49      | 6 (open shield) / 50.8        |
|                            | AA II mantlet                 | 20           | 44.1                          |
| Achilles (2 defs)          | nose / engine deck / mantlet  | 38 / 223 / 57| 44.1 (cast) / 10 / 50.2       |
|                            | counterweights / open top     | 25 (read)    | 43.3 (50 cast) / 0.1          |
| Archer                     | nose / sides / open top       | 60 / 15      | 20 / 20 / 0.1                 |
| Matilda I                  | front / sides                 | 60 / 30      | 65 / 60                       |
|                            | turret walls / roof           | class        | 60 / 12                       |

Left: the Churchill IV family pannier wall 63.5 has no volume (side reads 38.1); Challenger belly 10 shares the
roof slot; no volume for the Crusader outer 14 side plates, the Comet hull MG mount, the Crusader III cast
mantlet 88.9, the AVRE 178 plate; Mk IX and Kangaroo have no Gates of Hell file.

### Wave 18b: left-overs of 18a and the Set 72 answers

22 defs and incs, 2 .vol side re-tags (ot34__body1, su76 body), 4 .mdl with 11 new boxes (su152 1, pz4e 3,
stug3f8 3, stug4g 4). Records: E:/arsenal-tmp/wave18/splits/leftover.records.md. Not run in the game [T].

| vehicle                    | part                          | old          | new                           |
|----------------------------|-------------------------------|--------------|-------------------------------|
| Nashorn, Hummel            | engine box (inner)            | class 30     | sides 20, front, rear, deck   |
|                            |                               |              | 10, belly 15                  |
| Panzer IV E                | engine box (inner)            | 30/30/20/22  | 10 / 10 / 20 / 30             |
| SU-100 (2 defs)            | engine box front (inner)      | 110          | 10                            |
| OT-34 (ot34_2)             | hull body1 / body2            | class        | 45, 40, 20 / 40, 45, 16       |
| SU-152                     | lower hull (new box body4)    | none         | 60 all round, belly 40        |
| SU-76M (2 defs)            | glacis / walls / lower nose   | one slot     | 25 / 15 / 30                  |
| M4A3 75, Zippo, M4A3 (c)   | three nose slots              | 44.3 / 103.5 | 44.1 (cast 50.8)              |
| M4A1, M4A1 76 (4 defs)     | hull volume name              | "body1"      | "body" (figures unchanged)    |
| Panzer IV E                | driver plate                  | 60           | 30 + box 30                   |
|                            | superstructure sides          | 40           | 20 + boxes 20                 |
| StuG III F/8               | nose (2 faces), casemate front| 80           | 50 + boxes 30                 |
| StuG IV G (2 defs)         | nose, lower nose, cab front,  | 80           | 50 + boxes 30                 |
|                            | casemate front                |              |                               |

Left: SU-152 cast nose band 85 has no volume; Panzer IV E angled front corners and the engine-bay length of the
side walls read 20 (were 40); StuG lower nose kept at 50 + 30 to hold the total [I]; StuG IV casemate front box:
base face shows 0 % exposed on the sheet [T]. An engine box behind a hull plate counts that plate twice (as on
all built tanks).

Wave 18b in all: 83 defs and incs, 7 .vol side re-tags, 4 .mdl (11 new boxes).

### Wave 18c: Italian tanks

Folders: m1139, m149, m7518, m9053, p40, L35Lf, l335, l335c. 10 defs, data only. Gates of Hell has no Italian
vehicle, so no figure is sourced: the class figures were moved onto the face they name. Records:
E:/arsenal-tmp/wave18/splits/italy.records.md. Not run in the game [T].

| vehicle                 | part                          | old          | new                           |
|-------------------------|-------------------------------|--------------|-------------------------------|
| L3/35, L3 cc            | glacis, front, nose           | 10           | 13                            |
|                         | roofs / one side              | 13 / 6       | 6 / 10                        |
|                         | engine deck                   | 5            | 6                             |
| L3 Lf                   | inner joints                  | 10 to 14     | 0.1                           |
| P26/40                  | turret front / roof           | 45 / 60      | 60 / 20                       |
|                         | turret rear / sides           | 45 / 40, 20  | 40 / 45                       |
|                         | hull and engine floors        | 14 / 20      | 0.1 (inner faces)             |
| M11/39                  | turret roof                   | 30           | 7                             |
| Semovente 149/40, 90/53 | gun platform top, bottom      | 20           | 0.1 (open, inner)             |
| Semovente 75/18         | nose / belly                  | 50 / 15      | 30 / 6 [I]                    |

Left: L3 lower hull holds belly and lower nose in one slot (6 used); L3 MG mantlets read 0; M11/39 turret front
wall reads 14 (class 30); engine boxes keep the plate figures.

### Wave 18c: Hungarian, Romanian, Finnish

Folders: turan1, turan2, turan3, zrinyi1, zrinyi2, toldi1, toldi2, nimrod (not changed), tacam_r2, tacam_t60,
bt42, bm_8_24. 15 defs, data only. Gates of Hell files for the BT-42, BM-8-24, T-60 and Pz 35(t) hulls; the
Hungarian figures are from the web [I]. Records: E:/arsenal-tmp/wave18/splits/minor.records.md. Not run [T].

| vehicle                 | part                          | old          | new                           |
|-------------------------|-------------------------------|--------------|-------------------------------|
| Turan I, I 1944         | hull sides / rear             | 30 / 50      | 25 / 25                       |
| Turan I to III          | inner joints                  | 20 to 22     | 0.1                           |
| Zrinyi I, II            | casemate roof                 | 22           | 13                            |
| Toldi I (+ rocket)      | front, turret front, mantlet  | 20           | 13 (upper bound of 7 to 13)   |
| BT-42                   | sides / glacis / belly        | 13 / 10 / 10 | 15 / 15 / 6                   |
|                         | turret / roof / gun           | 20 / 20 / 15 | 15, 15, 13 / 10 / 30          |
| BM-8-24                 | lower front, driver plate     | 35           | 20                            |
|                         | rear / roof / belly           | 25 / 15 / 15 | 15 / 13 / 10                  |
|                         | launcher rails                | 15           | 2.5                           |
| TACAM T-60              | sides / roof / engine deck    | 10 / 10 / 20 | 15 / 13 / 10                  |
| TACAM R-2               | glacis / roof / tracks        | 25 / 8 / 20  | 16 / 12 / 15                  |
|                         | casemate open top             | 17           | 0.1                           |

Left: Nimrod 28 all round (no source); Turan front 50 is 35 + 15 riveted, to be built as two layers; Turan roof
and belly 22, Zrinyi belly, Toldi deck unsourced.

### Wave 18c: Japanese tanks

Folders: chi-ri, ho-ri, ho-ri_1, chi-he, chi-nu, chi-to, ho-i, chi-ha57, ha-go, ho-ni, ho-ni_3, ho-ro, ke-nu,
shinhoto; ss-d not changed. 18 defs, data only. Gates of Hell has no Japanese vehicle. A slot got a real figure
where one is sure [I], 0.1 on inner faces and open tops, an older own figure of the def only where it is lower
than what was read, else what was read before. Records: E:/arsenal-tmp/wave18/splits/japan.records.md.
Not run in the game [T].

| vehicle                 | part                          | old          | new                           |
|-------------------------|-------------------------------|--------------|-------------------------------|
| Ha-Go, Ke-Nu            | glacis / engine wall          | 12 / 12      | 9 / 10                        |
|                         | deck and floors               | 9            | 6                             |
| Ke-Nu                   | turret rear / roof            | 12 / 8       | 25 / 10                       |
| Chi-Ha 57               | sides / rear / glacis         | 15 / 7 / 15  | 20 lower, 25 upper / 20 / 12  |
|                         | turret rear / cupola          | 12 / 25      | 25 / 17                       |
| Shinhoto 47, 120        | upper sides / glacis          | 20 / 20      | 25 / 12                       |
| Ho-Ni I, II, III        | lower side / rear             | 25 / 7, 12   | 20 / 20                       |
| Ho-Ni I, II             | shield front                  | 10           | 25                            |
| Ho-Ro                   | side / rear / open top        | class        | 20 / 20 / 0.1                 |
| Chi-He                  | sides / rear / glacis         | 30 / 8 / 30  | 25, 20 / 20 / 12              |
|                         | turret sides / rear / cupola  | 45 / 12 / 50 | 25 / 25 / 25                  |
| Chi-Nu, Ho-I            | sides / roof / belly          | 30 / 22 / 22 | 25, 20 / 12 / 9               |
| Ho-I                    | turret front                  | 60           | 50                            |
| Chi-To (2 defs)         | rear, glacis / floors         | 35 / 20      | 20 / 10                       |
|                         | firewall                      | 75           | 10                            |
| Chi-Ri, Ho-Ri, Ho-Ri I  | inner faces / engine wall     | class        | 0.1 / 10                      |

Left (would read higher, no source): Chi-Ri front 100 (reads 75), Ho-Ri casemate front 180 (75), Ho-Ri I 150
(125), Chi-To cheeks 50 (35), roofs 30 (20).

Wave 18c in all: 43 defs, no model edits.

### Source order for plate figures (owner 2026-11-30)

Owner: "Use mace goh mod for another reference. War thunder wiki isn't the best but can give more info."

| order | source                                   | tag | used for                                         |
|-------|------------------------------------------|-----|--------------------------------------------------|
| 1     | base game Gates of Hell                  | [G] | every vehicle it has ("Assume goh is right")     |
| 2     | MACE mod for Gates of Hell               | [M] | vehicles the base game lacks (all Japanese)      |
| 3     | historical sources on the real vehicle   | [H] | where 1 and 2 have nothing (Italian, Hungarian)  |
| 4     | War Thunder wiki (last backup)           | [W] | only where 1 to 3 have nothing                   |

Owner, later the same day: "The war thunder is only a backup if you cant find historical sources or nothing in goh
or mace." [H] = published reference figures for the real vehicle, two references that agree ([H1] = one only).
A [W] figure may replace an unsourced figure; it never replaces a [G], [M] or [H] figure. Reference only: figures and
plate layout are read, no file is copied. Gates of Hell and MACE numbers go through the Gates of Hell scale rule.

### Wave 18d: German armoured cars

11 defs, 4 .vol re-tags (np_sdkfz231 body3 and turret, np_sdkfz234_3 and _4 body), all figures [G].
Records: E:/arsenal-tmp/wave18/splits/gercars.records.md. Not run in the game [T].

| vehicle            | part                           | old            | new                          |
|--------------------|--------------------------------|----------------|------------------------------|
| 222, 223           | walls / roof / belly           | 8 / 8 / 5      | 9 / 6 / 4                    |
|                    | turret walls / top             | 15 / 15        | 10 / 0.1 (open)              |
| 234/1, /3, /4      | body roof (inner face)         | 18, 13         | 0.1                          |
|                    | rear / engine deck / belly     | 10 / 8 / 5     | 14.5 / 5 / 8                 |
| 234/1              | turret walls                   | 14.5           | 8, open top 0.1              |
| 234/3              | gun shield                     | 20             | 14.5                         |
| 234/2 Puma         | turret front / walls / roof    | read 10 / 15   | 30 / 14.5 / 8                |
|                    | hull walls / under-hull front  | 10 / 30        | 8 / 10                       |
| np_234_3, np_234_4 | walls / nose                   | read 30 / 10   | 8 / 30, glacis 15            |
| np_231 (6-Rad)     | hull (no block, read 0)        | 0              | 8 sides, 14.5 front, 5.5 top |

Left: Puma and np_234_1 glacis 15 shares the 30 nose slot; no volume for the Puma cast mantlet.

### Wave 18d: German half-tracks

13 folders, 1 .vol re-tag (np_sdkfz250_11 engine deck). [G], Wanze and the 251/9 shield [M].
Records: E:/arsenal-tmp/wave18/splits/gerhalf.records.md. Not run in the game [T].

| vehicle                | part                            | old         | new                         |
|------------------------|---------------------------------|-------------|-----------------------------|
| np 251 family (7 defs) | sides, rear / nose / driver     | 15 all      | 8 / 14.5 / 10               |
|                        | deck / MG shield                | 15 / 15     | 10 / 8                      |
| np 251/9               | gun shield and mantlet          | 20          | 14.5 [M]                    |
| np 251/17              | gun shield                      | 20          | 10                          |
| np 250 family          | driver plate / engine deck      | 14.5 / 8    | 10 / 6                      |
| np 250/9               | turret                          | 8           | 10, open top 0.1            |
| 250/1, 250/11 (Godny)  | belly / deck / MG shield        | 6 / 8 / 6   | 8 / 6 / 8                   |
| 251/1 (Godny), Stuka   | driver plate / hood / belly     | 8 / 8 / 6   | 10 / 10 / 8                 |
| Wanze                  | front / sides, top / belly      | class 10    | 20 / 10 / 5 [M]             |
|                        | launcher shields                | 10          | 5 [M]                       |
| Sd.Kfz. 8, 8 flak      | cab / roof / gun shield         | 8, 15 / 6, 8 / 25 | 14.5 / 8 / 10         |

Left: sdkfz7, steyr_rso (soft), zgkw303f, sdkfz4 (no source), sdkfz7_2 (volume file not in the mod);
np_8_flak soft parts and engine 15 (Gates of Hell 5).

### Wave 18d: other nations' armoured cars

8 files, data only. Records: E:/arsenal-tmp/wave18/splits/othercars.records.md. Not run in the game [T].

| vehicle         | part                          | old        | new                 | source |
|-----------------|-------------------------------|------------|---------------------|--------|
| Lancia 1ZM      | all plates                    | 15         | 9                   | [I]    |
| AB 41           | turret sides, rear            | 9          | 8 (front 18 stays)  | [W]    |
| Csaba 39M, 40M  | hull roof, sides, belly, rear | 10         | 7 (front 13 stays)  | [W]    |
| Panhard         | gun                           | 7          | 20                  | [G]    |
| Type 93         | roofs / belly / rear          | 6 / 5 / 8  | 4 / 4 / 4           | [M]    |
|                 | nose                          | read 0.1   | 8                   | [M]    |
| Ho-Ha           | fronts / cab roofs            | 12 / 6     | 8 / 8, open top 0.1 | [M]    |
| Ha-To           | walls / deck, roof, belly     | class 15, 8 | 12 / 8             | [M]    |

### Wave 18d: Allied armoured cars and half-tracks

31 files (28 defs, 3 incs), data only, [G] except the T-20 roof and deck 7 [I].
Records: E:/arsenal-tmp/wave18/splits/alliedcars.records.md. Not run in the game [T].

| vehicle                         | part                          | new                              |
|---------------------------------|-------------------------------|----------------------------------|
| US half-tracks (M2 to M16, T19, T48) | walls / windscreen, radiator | 6.35 / 12.7                    |
|                                 | open tops, inner faces        | 0.1                              |
| M8, M20                         | roof / sponson front          | 6.35 / 9.5                       |
| Staghound Mk I, E1, Mk III      | turret front / mantlet        | cast 38.6 / 25                   |
| Humber                          | hull / roof / floor           | 10 / 8 / 4 (were 12 to 15)       |
|                                 | turret front                  | 14 (was 15)                      |
| Daimler                         | front                         | 14 (was 16)                      |
| T-20, Universal Carrier, Wasp   | tub / open tops               | 10 / 0.1 (class areas now 0)     |

Left: BA-11 (no source); np_t15 and np_t48 turret and gun 10 (no source).

### Set 75 answers built: Churchill IV family and Challenger

13 files. Records: E:/arsenal-tmp/wave18/splits/british2.records.md. Not run in the game [T].

| vehicle                              | part                     | old              | new                      |
|--------------------------------------|--------------------------|------------------|--------------------------|
| Churchill Mk IV, IV 1942, Mk V CS    | pannier outer wall       | none (side 38.1) | own thin box 63.5 [G]    |
| Churchill Mk IX, Kangaroo            | pannier outer wall       | none (side 38.1) | own thin box 63.5 [I]    |
| Challenger A30 (2 defs)              | belly                    | 29 (roof slot 20) | 10, own bottom slot [G] |

The hull side behind the pannier wall stays 38.1 as its own plate. Archer nose 20 proven from Gates of Hell.
Crusader AA II turret stays 50.8: Gates of Hell and the War Thunder wiki agree (51).

### Sourced pass: Italian tanks (War Thunder wiki)

8 defs, data only, every figure [W]. The wiki gives one line per vehicle (hull and turret front / side / rear).
Records: E:/arsenal-tmp/wave18/splits/italy2.records.md. Not run in the game [T].

| vehicle           | part                          | old          | new          |
|-------------------|-------------------------------|--------------|--------------|
| L3/35, L3 cc      | glacis, front, nose / rears   | 13 / 10      | 14 / 8       |
| L3 Lf             | rears                         | 10           | 8            |
| P26/40            | turret front / turret rear    | 60 / 40      | 50 / 45      |
| Semovente 75/18   | hull rear                     | 25           | 27           |
| Semovente 90/53   | hull front / sides, rear      | 40 / 20      | 30 / 25      |
|                   | gun platform sides            | 20           | 15           |

Kept though the wiki differs: L3 sides 10 (wiki 14), 90/53 platform front and rear 20. No page: Semovente 149/40.

### Sourced pass: Hungarian tanks (War Thunder wiki)

6 defs, data only, every figure [W]. Records: E:/arsenal-tmp/wave18/splits/hungary2.records.md.
Not run in the game [T].

| vehicle          | part                           | old            | new        |
|------------------|--------------------------------|----------------|------------|
| Turan I 1944     | turret sides, rear / engine box | 30 / 30, 30, 50 | 25 / 25   |
| Turan III        | hull front / hull sides        | 80 / 30        | 75 / 35    |
|                  | turret sides                   | 30             | 35         |
| Toldi I, IIa     | hull rear                      | 13             | 9          |

Confirmed as they were: Turan I and II 50 / 25 / 25 (one front plate of 50; 35 + 15 not confirmed), Zrinyi
75 / 25 / 25. Kept though the wiki differs: Turan III turret front 50 (wiki 75), hull rear 20 (wiki 35).
No page: Nimrod (28 all round), Toldi I (rear taken from the Toldi IIA page, same hull).

### Sourced pass: Japanese tanks (MACE)

18 defs, data only, every figure [M] (MACE .ext, real mm; file and line in each def comment).
Records: E:/arsenal-tmp/wave18/splits/japan2.records.md. Not run in the game [T].

| vehicle                       | part                           | old            | new            |
|-------------------------------|--------------------------------|----------------|----------------|
| Ha-Go, Ke-Nu                  | hull rear / floors             | 6 / 6          | 10 / 9         |
| Ke-Nu                         | turret front / roof            | 25 / 10        | 32 / 11        |
| Chi-Ha 57, Shinhoto, Ho-Ni    | lower side / nose              | 20 / 25        | 25 / 20        |
|                               | front deck / belly / roofs     | 12 / 8 / 10    | 25 / 12 / 11   |
| Chi-Ha 57, Shinhoto           | cupola / mantlet               | 17 / 25, 30    | 25 / 35        |
| Ho-Ni I, II                   | shield front / sides           | 25 / 10        | 50 / 25        |
| Ho-Ni III                     | casemate rear / roof           | 12 / 8         | 25 / 12        |
| Ho-Ro                         | lower side / nose / roof       | 20 / 25 / 8    | 25 / 20 / 12   |
| Chi-He, Chi-Nu, Ho-I          | upper side / engine deck       | 20 / 10        | 25 / 12        |
| Chi-He                        | upper rear                     | 8              | 20             |
| Chi-To (2 defs)               | cheeks / rear / belly          | 35 / 20 / 10   | 50 / 35 / 20   |
|                               | cupola (cast)                  | 75             | 68             |
| Chi-Ri (2 defs)               | glacis                         | 35             | 20             |
| Ho-Ri                         | hull front / casemate front    | 75 / 75        | 120 / 200      |
|                               | glacis / lower side            | 55 / 55        | 50 / 75        |
| Ho-Ri I                       | hull front / casemate front    | 125 / 125      | 120 / 200      |

Confirmed by MACE: Chi-Ri front 75 and roofs 20. Kept: mantlets with no MACE volume (Chi-Ri 100, Ho-Ri 250,
Chi-To 75, Chi-He 50), Shinhoto turret front 25, open tops 0.1. SS-Ki not split (needs a .vol re-tag).

Follow-up the same day (owner "77.8 yes", "77.9 adjust both to 32"), not run in the game [T]:

| vehicle        | part                                   | old          | new                    |
|----------------|----------------------------------------|--------------|------------------------|
| SS-Ki (4 defs) | sides                                  | 25           | 8 [M]                  |
|                | fronts / superstructure, sponson rears | 25           | 25 [M]                 |
|                | roofs, floors / inner faces            | 10           | 10 [M] / 0.1           |
|                | engine box rear                        | 25           | 8 (no MACE line, asked) |
| Chi-Ha 57      | turret front                           | 25           | 32 [M ke_nu.ext]       |

The SS-Ki volumes are six re-tagged copies of the game's files in the mod folder (sizes unchanged).

### Historical check of the wiki figures (owner: "The war thunder is only a backup")

11 defs. [H] two references agree, [H1] one. Records: E:/arsenal-tmp/wave18/splits/hist.records.md.
Not run in the game [T].

| vehicle                  | part                        | old (source)   | new                           |
|--------------------------|-----------------------------|----------------|-------------------------------|
| P26/40                   | turret front                | 50 [W]         | 60 [H] Wikipedia, OnWar       |
| Turan III (2 defs)       | hull sides, engine box sides | 35 [W]        | 25 [H1] Hungarian Wikipedia   |
| Semovente 75/18          | hull rear                   | 27 [W]         | 25 [H] Wikipedia, OnWar       |
| Semovente 90/53 (2 defs) | gun platform sides          | 15 [W]         | 10 [H1] OnWar                 |
| Semovente 149/40 (2 defs) | hull sides                 | 20             | 14 [H1] Wikipedia             |
| M11/39                   | hull, superstructure rear   | 14             | 8 [H1] Wikipedia              |
| 40M Nimrod               | hull sides / rear           | 16 / 14        | 10 / 7 [H1] Wikipedia         |
| AB 41                    | hull front                  | 15             | 15 confirmed [H1]             |

Still wiki only: L3 fronts 14 and rears 8; AB 41 turret sides and rear 8; Turan III turret sides 35 and rear 25;
Toldi hull rear 9; Semovente 90/53 hull rear 25. Open choices: Set 78 in the open items.

### Ho-Ri casemate front and Puma glacis (owner answers of 17:14)

Not run in the game [T].

| vehicle                    | part              | old                  | new                         |
|----------------------------|-------------------|----------------------|-----------------------------|
| Ho-Ri (2 defs)             | casemate front    | 200 [M]              | 125 [H1] Takizawa           |
| Puma (2 defs), 234/1       | glacis            | 30 (with the nose)   | 15 [G], own slot (re-tag)   |
|                            | nose, driver plate | 30                  | 30 [G]                      |
|                            | side walls        | 8 (two slots)        | 8 (one slot)                |

### Set 78 (owner: "78.1 historical", the rest by Claude)

13 defs and one re-tagged volume. Not run in the game [T].

| vehicle                    | part                          | old        | new                           |
|----------------------------|-------------------------------|------------|-------------------------------|
| Crusader AA Mk II          | turret front / sides / rear   | 50.8 [G]   | 30 / 14 / 17 [H1] Bingham     |
| Turan III (2 defs)         | turret front                  | 50         | 75 [H1] English Wikipedia     |
| M11/39                     | turret front / sides, rear    | 14         | 30 [H1] / 14 [I]              |
|                            | turret roof                   | 7          | 6 [H1]                        |
|                            | hull roof, deck, belly        | 10         | 6 [H1]                        |
| 40M Nimrod                 | hull front                    | 20         | 13 [H1]                       |
| Turan I, II, III (6 defs)  | belly                         | 22         | 14 [H1]                       |
| Semovente 149/40 (2 defs)  | deck, driver box roof         | 10         | 6 [H1]                        |
| Semovente 90/53 (2 defs)   | belly                         | 10         | 6 [H1]                        |

## 0zzq. Small arms against soft vehicles, MG mounts and gun shields

Owner, earlier, the reason for the work: "the old robz damage script system was not setup to handle rifle caliber
bullets, it specifically raised armor to prevent this. So that needs to be realistically handled".
Owner answers to Set 59 (Q-80 in notes/robz-open-items.md), 2026-11-30, word for word: "59.1 b", "59.2 plan a new
wear system on top of the rng", "59.3 b", "59.4 a, also do all small arms bullet penetrations", "59.5 leave it
dynamic now, add to notes", "59.6 a", "59.7 a", "59.8 a".
Status: loose tree only, NOT RUN IN THE GAME. Every effect below is [T] until a game run shows it.
Two jobs wrote the mod the same day. Records:
E:\arsenal-tmp\wave15\smallarms-scripts\scripts.records.md (changes.tsv, tables.tsv) and
E:\arsenal-tmp\wave15\smallarms-plates\plates.records.md (changes.tsv, changes-volumes.tsv).
Design, sources and plan: notes/robz-small-arms-vs-armour.md sections 6.1, 11 and 12.
Files: 2 scripts (set/interaction_entity/car.inc, moto.inc); 25 weapon files under set/stuff/ (27 penetration
tables); 64 armour files (properties/car.ext, the moto.inc and guzzi-sa500.inc includes, 61 unit defs).
No flag name and no tag added. One new alert (robz_smallarms_shell_tag).

### What the answers mean
- "59.1 b" = option B of the note: real plates on soft parts, a bullet branch in the scripts, and rifle-calibre
  rounds no longer wear truck bodies.
- Readings by Claude (the coordinator), recorded as such:
  - 59.2 is a PLAN, not a build (see "Wear plan" below). Until it is built, the interim is the calibre 12 gate on
    soft bodies: rifle-calibre rounds add no wear there.
  - 59.4 = every small-arms table (pistol to AT rifle) set from real figures on the mod's gun distance scale
    (real 500 m = 62.5 m in the game); no table gets longer.
  - 59.5 = tracks stay at 15 / 20 / 30 mm as they are; nothing changed on tracks.
- The tank-family part (the AI-only crew loss on a worn plate no longer runs for bullets) is in topic 0zzp.

### What a bullet does to a truck, car or motorcycle [I, T]
| hit                                       | before                            | now                                  |
|-------------------------------------------|-----------------------------------|--------------------------------------|
| bullet through a truck or car engine      | 30 in 100: engine killed and fire | 10 in 100: engine stops, repairable, |
|                                           |                                   | no fire                              |
| incendiary bullet (tag inc), same         | 30 in 100: engine killed and fire | engine stop 10 in 100, and a fire    |
|                                           |                                   | 10 in 100                            |
| fuel tank worn through, ball or AP bullet | fire 50 in 100                    | fire 10 in 100 (0.2 x 0.5)           |
| fuel tank worn through, incendiary bullet | fire 50 in 100                    | unchanged, 50 in 100 [V]             |
| bullet through a motorcycle engine        | nothing by script                 | stops 10 in 100; inc fire 10 in 100  |
| shell, 20 mm gun, AT rifle (no bullet tag)| 30 in 100 kill plus fire          | unchanged                            |

- Where [V files]: car.inc car {on pierce} lines 41-81 (the `{if stuff "bullet"` branch first, the old engine and
  body lines after the else); car.inc car {on break_armor} fuel lines 87-101; moto.inc moto {on pierce} lines
  59-69. cannon.inc unchanged: a bullet that passes a gun shield flies on and hits the crew.
- Chances: engine stop 0.1 = owner "59.3 b" (the pilot used 0.05). Incendiary fire 0.1 and the fuel roll 0.2 x 0.5
  come from the design (note 6.1) and the pilot [I, T]. Every new line sits inside the bullet test; no shell
  carries the bullet tag [V].
- AT rifles keep tag zenite (no bullet tag), so they keep the shell lines. Every DShK belt keeps tag inc, so DShK
  hits roll the incendiary lines (question 62.4).

### Penetration tables (59.4)
- Scale [V file]: set/stuff/gun/.presets:88-90, "IRL range 10m - 500m - 1000m - 1500m - 2000m" on "MOW range
  0m - 62.5m - 125m - 187.5m - 250m". Game distance = real / 8 past 10 m. The .50 and DShK tables already sat on
  it. AT rifles keep their own points 20 / 100 / 170 / 215 / 250 for the same real distances.
- Values below are game m : mm. Every figure is from a secondary source [I]; sources in note 11.3, each point in
  tables.tsv. No weapon range changed.

| round (files)                              | before                       | after                                 |
|--------------------------------------------|------------------------------|---------------------------------------|
| rifle and MG ball (rifle.pattern,          | 50:8 250:0                   | 0:6 62.5:3 125:1.5 187.5:0.5 250:0    |
|   mgun.pattern)                            |                              |                                       |
| 7.92 SmK AP (mg42, Reibel)                 | 20:26 100:13 150:8           | 0:13.5 62.5:8 125:4 150:3.5           |
| pistol and SMG ball (pistol.pattern,       | 12.5:3 100:0 / 25:3 100:0    | 0:2.5 62.5:0.5 100:0                  |
|   smg.pattern)                             |                              |                                       |
| .30 Carbine (m1, m1a1, m2, m3 carbine)     | 30:4.5 150:0                 | 0:3 62.5:1 125:0                      |
| 7.92 Kurz (mkb42, mp43, sg44, sg44_scope,  | 30:6 150:0                   | 0:4.5 62.5:1.5 125:0.5 150:0          |
|   vsg)                                     |                              |                                       |
| .50 AP M2 (browning, browning_an_m2)       | 0:30, rest kept              | 0:23 62.5:19 125:12 187.5:8 250:6     |
| .50 API M8 (the same two files, inc block) | 0:23, rest kept              | 0:21 62.5:16 125:10 187.5:6 250:5     |
| 12.7 B-32 (dshk, ap block)                 | 0:27, rest kept              | 0:23 62.5:17 125:11 187.5:7 250:6     |
| 13.2 Hotchkiss (hotchkiss_132)             | 0:24 50:20 100:16 150:13     | 0:21 62.5:17 125:11 187.5:6.5 225:0   |
|                                            |   200:4.5 225:0              |                                       |
| .55 Boys (at_rifle.pattern, boyes)         | 20:30 100:25 170:20 215:10   | 20:23.5 100:18.5 170:13 215:9 250:5   |
|                                            |   250:5                      |                                       |
| 14.5 mm (ptrd; ptrs, one table)            | 45/40/35/20/10; 40/35/30/20/ | 20:40 100:31 170:22 215:15 250:10     |
|                                            |   10 at 20/100/170/215/250   |                                       |
| 7.92 x 94 PzB (pzb39)                      | 20:37 100:30 170:22 215:13   | 20:31 100:20 170:12 215:7 250:4       |
|                                            |   250:5                      |                                       |
| 20 mm Type 97 (type_97_antitank)           | 20:40 100:30 170:20 215:15   | 20:33 100:24.5 170:17.5 215:13 250:9  |
|                                            |   250:5                      |                                       |

- 27 tables in 25 files. None got longer; one got shorter (carbine, 150 -> 125).
- One value rose: Type 97 at game 250 (real 2000 m) 5 -> 9; the real figure is about 9 mm [I].
- Owner "4 mm at 400 m" for the MG 42 AP (59.4 a): on the scale the real round reaches 4 mm at real 1000 m = game
  125; the table now ends at 3.5 mm at 150 instead of holding 8. A point at 400 would make the table longer.
- Not changed, and why: the .50 ball and DShK belt tables (no real figure found); the single projectileDamage
  values 8 / 30 / 27 (the table is read when it exists [I]); grenade, flare, shotgun and beam tables (not
  small-arms bullets); the type_97 fg block {0 0}. One ball table per weapon class, not per calibre.

### Plates: rules R1 to R7 (59.1 b, 59.6 a, 59.7 a)
| rule | part (where it is set)                   | before  | after  | units | volumes | source                    |
|------|------------------------------------------|---------|--------|-------|---------|---------------------------|
| R1   | car body, cargo bed (car.ext body*)      | 0-15    | 4      | 54    | 125     | [I] note 6.1              |
| R2   | car engine (car.ext engine*)             | 3-15    | 6      | 45    | 45      | [I] note 6.1              |
| R3   | car body: no wear below calibre 12       | none    | 12     | -     | -       | [V] code; Claude interim  |
| R4   | car cab (car.ext cabin*)                 | 5       | 1.5    | 41    | 67      | [I] note 6.1              |
| R5   | wheels (car.ext wheel*)                  | 5       | 2      | 56    | 252     | [I] note 6.1              |
| R5   | wheels (moto.ext, motorcycles)           | 5       | 2      | 7     | 20      | [I] note 6.1              |
| R6   | MG tripod and stand frame (body area)    | 10      | 3      | 38    | 107     | owner 59.6 a; [I] steel   |
| R7   | gun shields (shield area, per gun)       | 4       | 4.5-8  | 18    | 30      | owner 59.7 a; [I] per gun |

- In all: 120 units and 651 volume rows changed (armour index over 636 units, before against after; 2 rows are a
  double listing of np_sdkfz251_16). Each volume: changes-volumes.tsv.
- What the parts are [I]: a truck or car body is 1 to 2 mm sheet on a frame; 6 mm on the engine stands in for
  block, radiator and fittings; a cab is about 1 mm sheet; a wheel is a tyre on a steel disc or spoked rim; an MG
  mount is tube and sheet steel.
- How it takes effect [V code read, eGameEntityArmor.cpp GetThickness]: an area thickness other than 0 wins over
  the per-volume value, so the old per-volume values in the defs stay in the text but no longer count. Areas merge
  by name, so each moto, MG and shield value is one `{armor {setting "x" ...}}` line in the unit after its preset;
  the shared preset files are untouched.
- R3, the calibre gate [V code, eGameEntityArmor.cpp:156-157]: on the car body area a round under 12 mm adds no
  wear. A rifle round still goes through when its table beats the plate; it just does not wear the body down. A
  12.7 mm round and up still wears it.
- 53 body volumes at 3 mm or less went up to 4: soft parts lifted above the area limit 3 mm. A plate at or under
  that limit wears by 0.5 x t / durability per hit [V code read]. 55 rows left that state, none entered it. None
  of the raised volumes is a tank or armoured plate.
- R6 MG mounts: thickness 3, gate calibre 12, pierce durability 9 (durability 9 is the job's choice [I]). Rifle
  rounds add no wear; a 12.7 mm or AT rifle round that passes wears 3/9 of a spot, so about three such passes
  break the mount. Without the two extra fields 3 mm would break on the first rifle round that passed.
  Units: 20 tripods under mg_tripods/ and 18 stands under cannon/ (list in plates.records.md section 5).

### Gun shields per gun (R7, owner "59.7 a")
| gun               | units                              | mm  | source                                       |
|-------------------|------------------------------------|-----|----------------------------------------------|
| 3.7 cm Pak 36     | pak36, pak36_41, pak36_ger2        | 5   | Buchner, quoted on a Battlefront forum [I]   |
| 5 cm Pak 38       | pak38, pak38_elite, pak38_ger2     | 8   | two 4 mm plates with a gap, one model        |
|                   |                                    |     | volume: one-plate equivalent [I]             |
| 7.5 cm Pak 40     | pak40, pak40_ger2, np_pak40        | 8   | as Pak 38; lonesentry handbook: two 4 mm     |
|                   |                                    |     | sheets and an apron [I]                      |
| 45 mm 53-K (1937) | m37                                | 4.5 | Wikipedia M-42 article [I]                   |
| 45 mm M-42        | m42, m42_guard                     | 7   | Wikipedia M-42 article [I]                   |
| 76 mm ZiS-3       | zis3, zis3_41, zis3_42, zis3_guard | 4.5 | quartermastersection.com, one source [I]     |
| 57 mm ZiS-2       | zis2, zis2_guard                   | 4.5 | same carriage and shield as ZiS-3 [I]        |

- The shield area sets every shield* volume, so the Pak 38 / 40 apron (shield1) follows. In pak38 and pak40 the
  volume `shield` is one box over the spaced pair; no volume was added.
- Every other gun shield keeps its preset value (4 mm light and medium, 10 mm heavy): no source found.

### Set 56 / 57 values again (owner "59.8 a")
| unit                  | volume                | before | after | why                                           |
|-----------------------|-----------------------|--------|-------|-----------------------------------------------|
| as423 (AS.42)         | body4, engine deck    | 15     | 4     | unarmoured, 3 mm sheet [I]; 4 stays over the  |
|                       |                       |        |       | limit 3; the body area gives 4 anyway (0zzo)  |
| gazaaa4m (GAZ-AA)     | body_gun, pedestal    | 8      | 4     | tube and sheet mount [I]; R1 (0zzm)           |
| np_sdkfz251_16        | shield_flamml / r     | 15     | 8     | as the 251 MG shield [I], no source read      |
| dshk_stank            | barrel                | 7      | 7     | kept: a 12.7 mm barrel wall is about 7-8 mm   |
|                       |                       |        |       | [I]; the 7 followed the gun area (0zzo)       |

### Exceptions and held units
- zgkw303f (8 cm rockets on a SOMUA half-track, car class): body and engine area set back to 0 and no gate, so its
  20 mm volumes stay; wheels follow R5. Held for the owner (question 62.5).
- isuzutx40_aa fuel tank 15 -> 1, the fuel value of every other car; 15 was a copy of the gun value.
- Motorcycles: body and engine are 1 mm already (real); only the wheels changed.
- np_willysmb body2 (0 mm) now gets the body area 4 by R1; 3 "zero plate" rows of the damage check are gone.
- Held, not changed: Sd.Kfz. 7 and Sd.Kfz. 8 (share armoredcar.ext with the armoured cars, 62.6); Steyr RSO,
  Fiat 35 engineer truck, K50 tractor; jeep MG shields 5 mm under the limit 7 (62.10); Dodge WC55 turret and gun;
  guns and turrets on gun trucks (3ro, fiataa35, isuzutx40_aa turret3, bm8-48); field-gun wheels and carriage
  bodies at 10-14 mm (real 3-5 mm, 62.8); shields without a source (62.7); Maxson (1/4 inch plate), 20 mm guns,
  oerlikon, besa and zb53 mounts; tracks (owner "59.5").
- MG 34 family, BESA, ZB 53, MG 13 load an AP belt but have no AP table: that belt flies on the ball table (62.2).
- The car.ext body_back area never applies to bodyback* volumes (body* matches first); left as it is.

### What it adds up to in play [I]
Read off the new tables against the built plates (straight line between table points; game m, real m about
game x 8):
| round                | truck body 4 mm      | cab 1.5 mm           | engine 6 mm          | Pak 40 shield 8 mm   |
|----------------------|----------------------|----------------------|----------------------|----------------------|
| rifle and MG ball    | to about 42 (330 m)  | to 125 (1000 m)      | point blank only     | never                |
| 7.92 SmK AP          | to 125 (1000 m)      | to the table end 150 | to about 94 (750 m)  | to 62.5 (500 m)      |
| 7.92 Kurz            | to about 10          | to 62.5 (500 m)      | never                | never                |
| .30 Carbine          | never                | to about 47          | never                | never                |
| pistol and SMG       | never                | to about 31          | never                | never                |
| .50 AP M2            | whole table          | whole table          | whole table          | to 187.5 (1500 m)    |
- So rifle fire riddles cabs at most ranges and bodies at short range, but stops an engine only by AP, an HMG or a
  shot at point blank; then the 10 in 100 engine stop applies. The body takes no wear from rifles (R3).
- ZiS-3 / 53-K shields 4.5 mm: ball passes to about game 31, AP to about 117. MG mounts 3 mm: ball to 62.5.

### Alert
- robz_smallarms_shell_tag: a round tagged both bullet and shell took the bullet branch. One test each in car.inc
  {on pierce}, car.inc {on break_armor} fuel and moto.inc {on pierce}. Row in notes/robz-script-alerts.md.

### Checked, and not verified
- Checked [V]: ialint 6 findings before and after, none in car.inc or moto.inc; flag names 120 before and after;
  the 27 script and weapon files pure CRLF, no byte over 127 added, braces net unchanged; armour index and
  damage check before and after (3 rows gone, none new); a second run of the plate script changed nothing.
- Not verified: everything in the game [T]. Whether `stuff` gives the round inside {on break_armor} [I, T] (if not,
  the old fuel roll stays: no harm). How the game reads between and past table points [I]. All real figures [I].

### Wear plan (owner "59.2 plan a new wear system on top of the rng"): PLAN ONLY, NOT BUILT
- Many bullet passes add up on a soft vehicle: steps per part (radiator, engine, fuel, body, cab) kept as run-time
  tags, so a long burst always ends the engine and a short one only sometimes; the 10 in 100 roll stays under it.
- Signs first (steam, a fuel drip, a report), then slower, then the engine quits; never destroyed by bullets alone
  except a fuel fire; every step repairable. Four alerts planned. Details: note section 12.
- Until it is built, the calibre 12 gate (R3) is the interim (reading by Claude).

### Needs a game run [T]
- Opel Blitz vs MG 42 AP at game 20 and 60: the engine stops in about 1 pass of 10, no fire, repairable.
- Blitz vs Browning incendiary belt at 60: a fire in about 1 engine pass of 10.
- The same truck vs one HE shell and one AT rifle round: the old lines (30 in 100 kill plus fire).
- Fuel tank worn through by rifles, 20 trials: about 2 fires (incendiary belt about 10).
- BMW motorcycle vs a rifle squad at game 10: the engine stops now and then, no instant loss; a wheel breaks on the
  first round that passes it (durability 2).
- Rifle at game 0 / 40 / 80 on a 4 mm plate: passes at 0 and 40, not at 80.
- MG 42 tripod under rifle fire: no break; under a PTRD: breaks after a few passes.
- Pak 40 shield: ball stops at game 100; .50 AP at game 100 passes (15 mm).
- zgkw303f keeps its 20 mm body and engine; the Isuzu AA fuel tank now catches rifle fire.
- game.log after a load and every run: no ROBZ-ALERT robz_smallarms_shell_tag, no unknown key or parse error in
  car.ext, the moto includes, the 38 MG defs and 18 gun defs; a two-player run: no out-of-sync.

### Open questions
- Set 62 (Q-83, 10 questions: table scale, AP tables, per-calibre tables, DShK belt, zgkw303f, tractors, shields,
  field-gun wheels, motorcycle wheels, jeep shields) and Set 63 (Q-84, 5 questions on the wear plan), both in
  notes/robz-open-items.md.

## 0zzp. Safety system: open tops and hatches (W9), fire by cause (W7)

Owner, 2026-11-30, asked whether to start the safety packages that do not wait on the blast range test: "A".
The same day the owner answered the follow-up questions 60.1-60.6 and 59.1 (Set 60) and changed the fire rule once
more; each answer is quoted below. Status: loose tree only, not run in the game [T]. Records:
E:\arsenal-tmp\wave14\safety79\safety79.records.md (changes79.tsv, patch79.js, gate79.js) and
E:\arsenal-tmp\wave15\set60\set60.records.md (changes60.tsv). Plan: notes/robz-safety-redesign-plan.md A2, A9,
Part 4 W7 / W9.
Files: set/interaction_entity/tank.inc, NEW tank/safeties/safety_open.inc (251 lines) and
tank/safeties/safety_fire.inc (484 lines); the four class files tank/tank_light / _medium / _heavy / _armoredcar.inc
(two new arguments on each of the 92 damage rows); tank/general_scripts_defines.inc (59.1); 14 unit defs (the
"opened" marker). Alerts: 14 robz_open_* and robz_fire_* plus robz_tank_break_bullet_shell, each with a row in
notes/robz-script-alerts.md. 42 new tags (fire 26, open tops 16), no new flag. Every chance below comes from the
plan or the owner's answers and is unsupported [I]; none of it was seen in the game [T].

### Open tops and hatches (W9)
| State | Who                                              | Pressure | Fragments | Man hit              |
|-------|--------------------------------------------------|----------|-----------|----------------------|
| E4    | open-topped vehicle (props "opened")             | 1.0      | 1.0       | a random seat        |
| E2    | a man getting in or out, for 2 s                 | 0.5      | 0.3       | driver or commander  |
| E3    | empty, evacuated vehicle                         | none     | contents  | ammunition or sight  |
| E1    | commander turned out (com_mode units)            | 0.3      | 0.15      | the commander        |

- One roll per burst, by the strongest blast layer that reached the vehicle (energy bands 8 / 5 / 3.4 / 1.4 / 0.02,
  read from today's blast presets [I]): a crew man killed, badly hurt or lightly hurt. A closed, crewed tank is not
  touched.
- Pressure stun, owner "60.6 a": only an open-topped vehicle (E4) can be stunned 2 to 3 s by the pressure. Was: E1
  (chance 0.3) and E2 (0.5) too; their wound outcomes stay. [T]
- Stand-in until crew injuries (W6) exist: killed = the seat is killed; badly hurt = the whole vehicle is stunned
  3 s; lightly hurt = a report line only. One call, robz_open_wound, which W6 takes over. Owner "60.5 b": the 3 s
  stun stand-in stays.
- The "opened" marker, owner "60.4 a": added to 14 unit defs, so these units are E4 (tag op_top at spawn) and an
  explosive breaking inside calls the explosion: m10wolverine, m10wolverine_42, m10wolverine_eng, m36, m36_vet,
  m36b1, m18, achilles, achilles_elite_gun, grille, m12gmc, m12gmc_vet, crusaderaa1, crusaderaa2. [T]

### Fire (W7)
- Ammunition fire: only when a round goes through hull or turret and reaches a rack zone that holds rounds. One
  roll, for the first loaded zone the pierce reaches; the zones are where the ammunition is (by hull or turret
  face). Chance = 0.425 x load share:

  | fill (load / class reference) | zones loaded | share | chance per pierce              |
  |-------------------------------|--------------|-------|--------------------------------|
  | up to 0.15                    | HF           | 0.2   | 0.085                          |
  | 0.15 to 0.5                   | HF SL SR     | 0.5   | 0.2125                         |
  | 0.5 to 1.0 (a normal load)    | every zone   | 0.8   | 0.34                           |
  | 1.0 to 1.5                    | every zone   | 1.0   | 0.425                          |
  | over 1.5                      | every zone   | 1.0   | 0.425; instant detonation 0.3  |

  An ammunition fire is a knock-out: fire and explosion as today, the crew bails, the vehicle is dead. The old
  chance was 0 to 0.5 by shell size. The fighting-compartment spread uses the same table. [T]
- Owner "60.1 is it realistic not to factor shell size/type/hit location? Should half it for now": the chance above
  is half the first build (0.85 x share, 0.68 at a normal load). The instant detonation 0.3 is not halved; the E3
  contents roll stays 0.05 (owner question open: halve it too). [T]
- PROPOSAL, design only, NOT BUILT (owner decision open): a factor k for shell size and type, p = 0.425 x share x
  k. Relative weights from the old per-class table [I]: small 0.1, medium 0.13, big 0.18, big HEAT 0.30,
  cumulative 0.18; APCR about half of HE of the same size, no-filler about 0.8 x; scaled so the biggest common
  round gives k = 1. One more argument on the 92 damage rows, no new tags. Hit location is already in (the zone).
- Owner "60.2 c for now, note it": AT rifle (ptr), 20 mm and small APCR rounds keep their old ammunition fire
  chance (the old per-class ammunition_loads line of 1.31.0), then the electrical roll. Review fix by Claude, same
  reading: the armoured car bullet row (old chance 0.05) keeps the old line too (it had the zone rule, 0.34 at a
  normal load). NOTED: these small-round rows are to be looked at again with the size / type factor. Rows whose old
  chance was 0 (bullets on tanks, cumulative_charge) still start no ammunition or electrical fire. [T]
- Engine fire, owner "60.3 a": per engine pierce, petrol 0.10 for bullets, AT rifles and 20 mm, 0.25 for every
  other round; diesel = petrol x 0.4 [I] (0.04 / 0.10); a worn engine (wear pool at step 6 or more) +0.05. Was
  0.25 petrol, 0.10 diesel for every round. A big HE burst on the engine deck 0.05 / 0.10 / 0.20. Half are put
  out in 10 s, the rest spread into the fighting compartment. [T]
- Electrical fire: 0.03 per hull or turret pierce, 0.05 once when a wear pool reaches step 8; 70 % put out.
- Until the unit tags (W13) exist every vehicle uses its class: armoured car zones HF FR, light SL SR HF, medium
  and heavy SL SR HF TB; all petrol; fill references 250 / 250 / 300 / 360 (the turret rows used 290 / 340
  before).
- 2026-11-30 owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where the ammunition is
  for the most part" - the storage-type factor is removed; the rule goes by rack position and load.
  Removed with it: three unit tags, a helper tag and two alerts. Tags now 42 (was 46), fire tags 26 (was 30).

### Other (Set 60)
- Owner "59.1 b": the AI-only crew loss on a worn-through plate ({on break_armor}) no longer runs for bullets; a
  shell still does it. A round tagged both bullet and shell counts as a bullet and raises the alert
  robz_tank_break_bullet_shell. [T]

### Held
- No blast size changed. "The explosion grows with the load carried" waits for W12.
- Crew injuries (W6), unit tags (W13), propellant fire of solid-shot loads, the inside burst, mortar x 2, the
  far tail band (W8), Ferdinand electrical x 2.
- Bishop and ZSU-37 have no "opened" marker: their defs exist only in the base game paks, so the marker needs a
  copy of the def in the mod (owner question open). Half-tracks and carriers outside the four class blocks: no
  hooks.

### Needs a game run [T]
- Open-top Wespe and closed StuG under one barrage: near-burst lines on the Wespe only.
- Commander out on a com_mode tank, HE near it: wound lines, no stun; hatch down: no lines.
- M10 (or another marked unit): tag op_top at spawn; an explosive breaking inside calls the explosion.
- 20 pierces into a Sherman with a full load: every ammunition fire ends dead; about 8 of 20 burn.
- AT rifle, 20 mm or small APCR pierces: the old line chance and the electrical roll, no alert.
- 20 engine pierces on a petrol tank: about 5 fires by shells, about 2 by machine-gun bullets; half put out.
- A bullet wearing a plate through on an AI tank: no crew loss; a shell still does it.
- game.log: ROBZ-ALERT robz_open_*, robz_fire_* and robz_tank_break_bullet_shell; no script error from the new
  row arguments.

## 0zzo. Damage model left-overs (Set 57): AS.42 engine deck, mine rollers that can break, DShK barrel

Owner, 2026-11-30: "57.1 adjust it properly either direction / 57.2 add realistic shears and thicknesses to that and
the t34m / 57.3 a". Status: loose tree only, not run in the game [T]. Record:
E:\arsenal-tmp\wave13\set57\set57.records.md (changes57.tsv, held57.tsv, patch57.js); note
notes/robz-damage-model-audit.md section 11. 7 game files, CRLF kept, dated owner comments on every change.
"Shears" was read as "the roller gear can break off"; that reading is Claude's [I].

| Unit                               | Volume            | Before                   | Now                              |
|------------------------------------|-------------------|--------------------------|----------------------------------|
| as423 (AS.42)                      | body4             | 15 mm, part engine       | 15 mm, part body                 |
| m4a3m, m4a3m_eng, m4a3m_eng_single | wheel (stopped)   | 1500 mm, no part         | 76 mm, part roller               |
| m4a3m, m4a3m_eng, m4a3m_eng_single | wheel_work        | 150 mm, no part          | 76 mm, part roller               |
| t34m, t34m_single (t34m_body.inc)  | roller            | 150 mm, no part          | 30 mm, part roller               |
| dshk_stank                         | barrel            | 0 mm, no part            | 7 mm, part gun                   |

- AS.42: body4 is the engine deck plate (its box matches the drawn engine deck). A shot through the deck no longer
  breaks the engine by itself; the engine breaks when the round goes on into the engine box below. The real deck
  thickness is not settled (sources give 3, 8.5 and 17 mm); 15 mm, the hull value of this unit, is kept [I].
- Mine rollers: new part "roller" (repair time 30 s [I]). It breaks on a hit that goes through a drum, or by blast
  wear: a blast of energy 2 or more on a drum breaks the roller 1 time in 10 [I]. Broken: the drums vanish, their
  volumes are off, a repair puts them back. Script in tank.inc block "mine_exploder"; tag robz_roller_off, no new
  flag; alerts robz_roller_hit_while_off, robz_roller_double_break, robz_roller_repair_untracked.
  Thickness: Sherman T1E3 discs 76 mm (3 inch, seen only as a search snippet [I]); T-34 PT-3 discs 30 mm (estimate
  from the 4.8 t weight and the drum in the model [I]).
- DShK stand: every machine gun stand with a gun volume uses 7 mm (Breda M31, Browning M2 tripod, Maxim, Vickers,
  Maxim 1910/30, Browning .30).

### Held
- A broken roller still sets mines off at once on contact: the engine reads the unit's fixed props; engine work.
- Roller push arms stay 15 mm with no part (no figure found). No broken-roller look, no PT-3 frame volume: model work.
- One thickness for all faces of a drum [I].

### Needs a game run [T]
- AS.42: a deck hit reaches the engine only through the engine box.
- Rollers: a hit that goes through breaks the part; the wear odds; drums vanish and come back on repair; watch
  game.log for ROBZ-ALERT robz_roller_*.
- DShK: the gun breaks when the barrel is pierced.

### Open
- The 7 mm, 15 mm and similar thin values are among those the owner says were raised to keep rifle bullets out
  (open items N-55); they are looked at again with the small-arms audit.

## 0zzn. Blast rework F-long: built in the blast test range sub-mod only (no RobZ mod data changed)

Owner, 2026-11-30, word for word as the record gives them: "51.1 a" (W2 on); 20-30 mm core "Give 20mm itd own sure
kill zone based on those around it". Status: built ONLY in the sub-mod "robz blast test range"; the main mod blast
files are untouched. Not run in the game [T]; static check only (fcheck.js ALL PASS on the sub-mod and on a
patch-mod copy of the main mod). Record: E:\arsenal-tmp\wave11\blastbuild\blastbuild.records.md; scripts and tables in
that folder (flib.js, fparse.js, fscope.js, ftrans.js, fhandler.js, fbuild.js, fcheck.js, fcore.js, fcoreprobe.js,
patch-mod.js, patch-mod.sha1, fbuild-out.tsv, fbuild-left.tsv, fcheck-out.txt, patch-mod-copy-run.txt, modcopy\).
Follows the blast redesign spec of 0zk.

Sub-mod files: resource/properties/robz/weapon.inc, resource/set/interaction_entity/human.inc, 174 ammo files,
build/blast_f/ (tool copies), README.md (F section and test plan). Notes: robz-script-alerts.md (4 alert rows).

### How it works (as built in the test range)

- One ladder layer per round, listed first: {damage blastwave {energy 0.006}{area c rz}}; the first strong layer
  becomes "damage add"; the flat 0.1 ring is cut. 20-30 mm: energy 0.00598, area 0 rz (no core; then the core of the
  section below).
- One shared rung table: 32 rungs of equal chance step, E0 0.006, E = E0 (1 - x). Bands: strong E > 0.006001, core
  0.00599 < E <= 0.006001, ladder 0 < E <= 0.00599.
- W2 (owner "51.1 a", on): a strong event on a man with no lock tag calls blast_hit_main at once (as today). Relies on
  the ladder being listed first [I]. Kill credit and friendly fire as today.
- Lock tag blast_f_lock, 0.05 s: one roll per man per burst. A second shell bursting within 0.05 s at a man already
  locked is merged, no second roll [T].
- Kill: health_damage 100000. Spared: health_damage round(150 p) plus the bleed roll of blast_hit_main. Dead, linked
  and impregnable men go to blast_hit_main as today.
- Rounds with no real figure take the nearest family row (calibre, else today's sure-kill radius T) [I].
- Blocker: per-round tables are impossible in script (`stuff` reads the launcher for gun and mortar shells,
  eBullet.cpp Detonate, eIA_If.cpp stuff). Built: (A) one shared table, each round sets c and rz so the shared shape
  fits its F-long law (max dP 0.02-0.10; 20 mm 0.29 [I]). Not built: (B) tags by launcher; (C) per-round tables.

### 20-30 mm core (owner 2026-11-30: "Give 20mm itd own sure kill zone based on those around it")

- fcore.js, called from fscope.scope(). Neighbours: 37 converted rounds with a real core and a filler figure
  (tools/blastscale/rules/robz.seed.inc): 37-57 mm gun shells (22) and hand / rifle grenades and the 5 cm grenade
  (15). The 4 inline 37 / 40 mm AA rounds (core 0.15 m) are left out of the fit [I].
- Fit 1, core against filler: c = 1.458 kg^-0.119, r2 0.11; falls with filler, not used [I]. With the AA rounds: b
  0.371, r2 0.07. Fixed cube root: c = 4.212 kg^(1/3) (20 mm 0.01 kg: 0.91 m).
- Fit 2, core against calibre, the 22 shells: c = 0.665 cal^0.251, r2 0.78 (20 mm 1.41, 25 mm 1.49, 28 mm 1.53,
  30 mm 1.56 m). Used.
- Cap: every fit reads above the round R (1.6 m, g20 family [I]) x 0.491, the median c / R of the 21 neighbours that
  are a family row (37 mm 0.50, 45 mm 0.40, 50 mm 0.38, 57 mm 0.31, F-1 0.51, M24 0.49, M39 0.50, OTO / Breda 0.76).
  So c = 0.79 m for all 13 rounds of the class.
- rz kept as without a core: 1.40 m (7 x 20 mm AA, 25 mm AA, 28 mm, ptr_fg), 2.03 m (30 mm), 6.38 / 6.45 m (20 mm
  105b hun, 25 mm fra; fg preset). 50 % ring 0.89 / 1.00 / 1.8 m, 10 % ring 1.14 / 1.50 / 4.0 m.

| class                 | kill total, m2 (area / pi) | today   | real | misfit against the old F-long law |
|-----------------------|----------------------------|---------|------|-----------------------------------|
| 20 mm AA              | 0.21 -> 0.89               | 0.02    | 2.56 | 0.29 -> 0.95 (AA class)           |
| 30 mm                 | 0.44 -> 1.25               | 0.08    | -    | 0.31 -> 0.76                      |
| 20 mm 105b, 25 mm fra | 4.3-4.4 -> 6.1-6.2         | 7.3-7.7 | -    | 0.58 -> 0.36                      |

- The old law has the 0.13 m core the owner replaced, so a large misfit is expected; a new law cannot be built (core
  area 0.62 m2 > the F-long total 0.21) [I]. Rest of the rounds: worst misfit 0.219 (inline 37 / 40 mm AA, as
  before), the others 0.02-0.10.

### Main mod: not changed

- patch-mod.js only, run on a copy (modcopy\): 176 patched, 0 refused, fcheck ALL PASS on the copy. patch-mod.sha1
  re-hashed from a fresh copy of the main mod with the plan 50 renames in; patch-mod.js refuses a missing file.
- RobZ renames (plan 50): fscope reads ptr_fg as well as ptr.fg; fbuild.js keeps build/blast_f/fbuild-manifest.txt
  and deletes only manifest copies whose RobZ file is gone or no longer converted; the first run removed ptr.fg.ammo,
  8cm_wurfgranate.ammo and bullet37.us.zenite.fg.ammo. fcheck fails on a ladder copy with no RobZ file of the same
  path.

### Known gaps

- W2 off removes all blast damage from rounds not on the ladder: test only, never ship.
- canister_test.js overwrites human.inc (G1 back, F handler gone); rerun fbuild.js after it. With F, the g1test round
  reads as ladder rung 32.
- Ramp-edge misread ring: median 2.3 mm, widest 90 mm (bullet600 at 63 m), 83 mm, 68 mm (sturmtiger).
- AP steel-hit script blasts (generic.inc, energy 1): strong band, W2, as today; a man in their 9-18 mm ramp fringe
  rolls the ladder [I]. (Set 54.4, 0zzl, moved them to {on pierce} in the main mod.)
- Bounce rounds: mortar120.rus.hefg converted (each bang a burst, own roll); mortar120.rus.inc and nebel.incendiary
  left (incendiary), via W2. Shrapnel / canister rounds left as today; canister_ring unchanged.

What it would do to play (if shipped later): every HE burst rolls one chance per man on a 32-rung ladder instead of
fixed rings; 20-30 mm rounds get their own sure-kill core of 0.79 m. Nothing of this is in the RobZ mod now.

## 0zzm. Damage model fixes: nine vehicles (Set 56)

Owner, 2026-11-30: "56.1 sure / 56.2 a / 56.3 a". Status: loose tree only, not run in the game; every "now" is what
the files say should happen [T]. Record: E:\arsenal-tmp\wave12\dmgmodels\dmg.records.md; line list changes56.tsv,
held list held56.tsv; note notes/robz-damage-model-audit.md. Nine def files, lines added only.

| unit                     | before                                          | now                                |
|--------------------------|-------------------------------------------------|------------------------------------|
| GAZ-AA quad Maxim        | invisible 0 mm "shield" volume (old sideboards, | takes no shots or blasts; shots    |
| (gazaaa4m)               | mesh off) broke the body: truck out, crew       | above the bed fly through          |
|                          | bailed; an AA round half the time               |                                    |
| GAZ-AA                   | gun pedestal 0 mm, no part: every round went    | 8 mm plate of the body; rifle and  |
|                          | through                                         | MG rounds can stop on it; a pierce |
|                          |                                                 | damages the body                   |
| GAZ-AA                   | rear-rear wheels could not break; mines and     | count as the rear wheels (wheel 2  |
|                          | wheel scripts ignored them                      | each side): can break, show broken |
| Panhard (panhard_rom),   | no wheel could break (volume names differ from  | each wheel can be shot out and     |
| Dodge WC-55 (dodgewc55)  | the wheel parts; Dodge: base game)              | shows broken                       |
| BA-11 (ba11)             | front right and rear left wheels could not      | all six wheels can be shot out     |
|                          | break (typo, short name; base game)             |                                    |
| Sd.Kfz. 250/7            | front wheels could not break                    | can be shot out and show broken    |
| (np_sdkfz250_7)          |                                                 |                                    |
| Pz.Kpfw. 756 (pzkpfw756) | one of two engine volumes (40 mm) never         | a pierce of either engine volume   |
|                          | damaged the engine                              | damages the engine                 |
| Type 93 scout car        | pierces through the two engine doors never      | they damage the engine             |
| (type93scout)            | damaged the engine (base game)                  |                                    |
| Breda 20 mm stand        | invisible 0 mm MG volume, no part, mostly in    | takes no shots or blasts; gun body |
| (bredasafat77_stan)      | air beside the gun                              | and shield unchanged               |
| Sd.Kfz. 251/16           | two flamethrower shields 0 mm                   | 15 mm, like the gun shield of the  |
| (np_sdkfz251_16)         |                                                 | same vehicle; rifle and MG fire    |
|                          |                                                 | stops on them                      |

- Left alone on purpose: the dead "cabine" block of the GAZ-AA; the GAZ-AA has no fuel tank volume (model work); a
  second copy of the 251/16 def in the car folder is not loaded by the game [I], not changed.
- Still open: as423 body plate that breaks the engine (owner choice); DShK stand barrel at 0 mm (a thickness to pick);
  M149 hidden gun cylinder and long gun volumes past the muzzle (M115, BL 7.2, Jagdpanzer IV L/48, Pz III J, T-34 42);
  Fiat 35 family and Fiat AA 35 engine never breaks; Isuzu and Daimler Mk II rear wheels never break; hull meshes with
  no volume behind them (Sd.Kfz. 234 family, Blitz bed, others): model work.

Needs a game run [T]: shoot over the GAZ-AA bed, at its pedestal and its rear wheels; shoot out a wheel on each listed
car; engine pierces on the Pz 756 and Type 93; rifle fire on the 251/16 shields and beside the Breda stand.

## 0zzl. Shells (Set 54): bouncing rounds burst once, HE speed outliers at real speed, AP spall blast only on pierce

Owner, 2026-11-30: "54.1 default / 54.2 drop this question / 54.3 as suggested / 54.4 b". Status: loose tree only,
not run in the game [T]. Record: E:\arsenal-tmp\wave12\shells\shells.records.md; full detail
notes/robz-shell-burst-audit.md section 6; changes54.tsv, held54.tsv, patch54.js, orig\ in
E:\arsenal-tmp\wave12\shells\.
23 places in 11 files under resource/set/, CRLF kept; every changed line carries `; 2026-11-30 owner: "54.x ..."`.

Changed later the same day (the Skoda rows and remarks below show the state before this):
- Skoda mountain gun, taken back the same day. Owner, asked why the barrage speed changed, then:
  "Whatever the skoda should actually be". The 54.3 slow-down was Claude's suggestion and took the gun off the
  infantry-gun rule of 2026-11-28 (speed 1 x real muzzle velocity, gravity fitted). Arty mode
  (skoda_75mm_gebirgskanone_2) is back at speed 349, gravity 49.6134, range 250. Direct mode
  (skoda_75mm_gebirgskanone): HE speed 380 -> 349 (380 was a leIG 18 copy; the real muzzle velocity is 349), gravity
  fg 10 -> 8.434972 and wp 4 -> 3.373988 so the longest range is kept; AP and HEAT speeds unchanged (no real figure
  in the notes). The rule file exception text says so. Not run in the game [T].
Notes changed: robz-script-alerts.md (alert robz_ap_steel_blast_smoke_round), robz-shell-burst-audit.md section 6.

### 54.1: bouncing rounds burst once where they land

| file (set/stuff/reactive/)        | change          | effect                                        |
|-----------------------------------|-----------------|-----------------------------------------------|
| mortar120/mortar120.rus.hefg.ammo | tag fg added    | no bounce with an extra bang; now bursts on a |
|                                   |                 | man and on water too                          |
| mortar120/mortar120.rus.inc.ammo  | tag no_ricochet | fire bomb bursts once where it lands          |
| nebel.incendiary.ammo             | tag no_ricochet | German fire rocket bursts once where it lands |

- The bang on the ground does not change (the terrain chains test mortar_fg_medium first) [V read]. Side effect on the
  hefg: a hit on steel now takes the "shell fg" branch (metal_hit_fg, no AP spall blast; before metal_hit_br_max +
  6-9 m blast). Its own blast layers are unchanged.

### 54.2: dropped

- No change to the six-shell orders or the explosion look.

### 54.3: speed outliers at 1.0 x real muzzle velocity, gravity x (new / old)^2, 45 degree range kept

| weapon (set/stuff/gun/)           | round | speed old -> new | gravity old -> new | range 45 deg, m    |
|-----------------------------------|-------|------------------|--------------------|--------------------|
| 47mm_m47_32                       | AP    | 900 -> 630       | 1 -> 0.49          | 82484.73 (kept)    |
| 75mm_kwk37, kwk37_2, stuk37       | HE    | 570 -> 420       | 10 -> 5.429362     | 3308.55 (kept)     |
| 75mm_kwk37, kwk37_2, stuk37 (wp)  | wp    | 570 -> 420       | 4 -> 2.171745      | 8271.38 -> 8271.39 |
| 75mm_leig18                       | HE    | 380 -> 221       | 10 -> 3.382340     | 1470.47 (kept)     |
| 75mm_leig18 (wp)                  | wp    | 380 -> 221       | 4 -> 1.352936      | 3676.17 (kept)     |
| qf45 (4.5 inch howitzer)          | HE    | 370 -> 308       | 10 -> 6.929437     | 1394.09 (kept)     |
| skoda_75mm_gebirgskanone_2 (arty) | all   | 349 -> 115.17    | 49.6134 -> 5.40290 | 250.00 (kept)      |

- Gravity rounded down, so no range goes down. Kept as before by extra lines: 47mm_m47_32 HE and wp at 900 (gravity
  10), cu 450 / 1, APBC 630 / 0.49; 47mm_m47_40 at ap / apbc gravity 1 (946 m/s); skoda_75mm_gebirgskanone fg 10 /
  wp 4 (380 m/s). HEAT, AP and smoke rows of every gun unchanged. The unused 47mm_m47_32 default block is now 630 / 1
  [I].
- Skoda arty mode keeps {aimtype direct} (0x); at 115 m/s it needs up to 45 degrees and about 3 s to 250 m; whether
  direct aim takes that arc is [T]. The range-scale rules file (tool file, read by no game exe) still lists it in group
  infantry_gun; held by the record, then the why-text of that exception (range_scale.rules.inc:119) was updated the
  same day to state the 54.3 change (speed_lowarc 115.17 m/s, gravity 5.4029, range 250, direct aim kept).
- What the player sees: HE of the short 75 mm guns (KwK 37, StuK 37), the leIG 18, the 4.5 inch howitzer and the
  Italian 47/32 AP fly slower, same longest range; the Skoda mountain gun in arty mode lobs its shells like the other
  arty modes.
- Held: APCR rows (45 / 57 / 76 / 85 mm) and the curved-group mortars (5cm_grw36, 60mm_m2, 8cm_sgrw34, _vet,
  brixia45) by the owner rules; 47/32 HE and 4.5 inch HEAT (real speed not in the notes).

### 54.4 b: AP spall blast on steel only when the round goes through

- interaction_entity/generic.inc (9 places): the 8 blastwave lines of {on bullet_hit} steel (95-116) are commented
  out; a new {on pierce} block in "generic" (after line 239) repeats the steel class chain with the same blasts. No new
  flag or tag; ialint before and after the same 6 findings, none in generic.inc.
- Effect: one spall blast per plate gone through; none for a hit that bounces or stops in the plate, so a bouncing
  shell no longer hurts men beside the tank with up to three blasts. A hit that only breaks the plate (pierced, not
  passed) gives no blast [T]. "First hit only" is held: no script condition can tell the first hit.
- This is the outside blast of generic.inc; the tank.inc spall rows of 0zzd are a separate system.

Needs a game run [T]: 120 mm HE and fire bombs, nebel fire rockets land once; kwk37 / stuk37 / leig18 / qf45 HE fly
slower to the same max range; Skoda arty mode reaches 250 m; AP on tanks gives a spall blast only on a pierce; watch
game.log for ROBZ-ALERT.

## 0zzk. Resupply: 112 missing ammo types refilled, captured ammo at 10 x and capped to load, limits

Owner, 2026-11-30, word for word as the records give them: Set 45 "45.1 a" (captured or lend-lease ammo at 10 x the
cost), "45.2 raise or lower", "45.3 yes"; Set 49 "49.1 normal", "49.2 cap to load", "49.3 a", "49.4 a"; Set 50 "50.1
a", "50.2 a", "50.4 fix", 50.3 "yes raise the limit"; Set 52 "52.1 a"; Set 53 "Set 53 default". Status: loose tree
only, not run in the game; checked with the resupply simulator only; every row is [T] until tested.
Records: E:\arsenal-tmp\wave11\resupply\resupplyfix.records.md (Sets 45, 49, 50 / 52 / 53); tables in
E:\arsenal-tmp\wave11\resupply\fix\ (resupply-fix49-changes.tsv, held49.tsv, rerun49.txt, resupply-fix50-changes.tsv,
plan50-renames.tsv, held50.tsv, rerun50.txt; originals orig50\, orig53\). Main file:
resource/properties/resupply_generic.inc. Where a later set changed an earlier figure, the table shows the path.

### What changed (Set 45, with the later sets on the same lines)

- Ammo trucks and boxes now refill 112 ammo types that no supply vehicle gave before (124 were missing). Infantry
  included: Italian tank crew pistols, Breda MG, German rifle grenades AP2 / AP3, Japanese Type 99 HE grenade, radio
  operator flares on every side.
- Captured and lend-lease ammo (45.1 a): German trucks and boxes refill captured Soviet weapons (Kosaken and Ost
  troops: DP-27, Mosin, PPSh; captured T-34/76 and T-34/85 shells, DT drums); Soviet trucks and boxes refill captured
  German weapons (partisans and home guard: MG drums, MP40, Mauser) and lend-lease US / British kit (Grant, Sherman
  M4A2 and M4A2 76 shells, Browning belts, PIAT). US boxes refill the Boys rifle and the 76 mm smoke shell. Axis minor
  boxes refill Italian / Hungarian AA rounds, the 37 mm and 25 mm French gun of the Panhard, the Reibel MG and the
  special AP / HEAT rounds of Turan, Zrinyi, Semovente, BT-42.
- Price: captured and lend-lease ammo costs 10 x the supply points of the same ammo at home. A captured T-34 shell
  costs 40 to 50 points per refill tick instead of 4 to 5; a captured DP-27 drum 10 instead of 1. Axis minor German
  ammo lines (flare mortar, MG belt, Walther) stay at the normal price ("49.1 normal").
- 13 supply lines gave nothing because of misspelt ammo names (axis minor KwK 37 short 75 mm, Soviet 20 mm and 85 mm,
  the APCBC line of the Resita gun): fixed.
- US bazooka supply lines ask for the bazooka AP rocket by name; before, they could pick the Italian Brixia mortar
  round first. Same for the small US ammo box (no rostered unit carries it).
- New lines use the refill amount and limit of the nation that owns the weapon.

### Limits (max per box or truck line)

| line                                         | before     | Set 45       | later                    | now        |
|----------------------------------------------|------------|--------------|--------------------------|------------|
| captured / lend-lease lines (60 lines)       | no line    | nation limit | 49.2: cap to the largest | start load |
|                                              |            |              | start load on that side  |            |
| Kosaken MG DP-27 (captured)                  | no line    | 1504         | 49.2: 235                | 235        |
| Italian tank crew pistol rounds              | no line    | 200          | -                        | 200        |
| US bazooka smoke rockets                     | no line    | 3            | -                        | 3          |
| German 20 mm HE (box / truck)                | 100 / 1000 | 1600         | -                        | 1600       |
| M18 recoilless plain round                   | 6          | 11           | -                        | 11         |
| M18 recoilless HE round (lowered on purpose) | 6          | 3            | -                        | 3          |
| DShK AP belts (IS-2, ISU-152)                | 300        | 1000         | -                        | 1000       |
| Italian 20 mm AA plain (2 lines), HE added   | 100        | 200          | 49.4 a: 1720             | 1720       |
| Hungarian 20 mm AA plain (2 lines), HE added | 100        | 200          | 49.4 a: 1354             | 1354       |
| Hungarian 40 mm AA plain, HE added           | 100        | 200          | -                        | 200        |
| Japanese 75 mm aphe3                         | 10         | -            | 49.4 a: 48               | 48         |
| US art box 37 mm AP / HE                     | 10 / 10    | -            | 49.4 a: 79 / 55          | 79 / 55    |
| special box German HEAT 150 mm               | 3          | -            | 50.3: 9                  | 9          |
| special box Soviet WP 76 mm                  | 10         | -            | 50.3: 12                 | 12         |
| special box US WP 75 mm, US WP 75 mm (M8)    | 10, 10     | -            | 50.3: 16, 16             | 16, 16     |
| Long Tom APHE (US art box, GMC art truck)    | 3          | -            | 52.1 a: 6                | 6          |

- Set 45 also raised the box or truck limit where a unit could never get back to its start load: Obice 210 shells,
  Crusader AA, German 20 mm HE (Wirbelwind, Flakvierling, Sd.Kfz. 251/17, Pz I flak), Chi-Ri HE, Isuzu AA truck, T-60,
  Type 41 mountain gun HE, DShK AP belts on IS-2 / ISU-152, M18 recoilless. Figures other than those in the table:
  in resupply-fix tables, not in the record.
- Set 49.2: 60 lines capped ("6 were already there", record). Each line written by Sets 49 / 50 / 52 says its old
  limit in a comment (for example `; 2026-11-30 owner: "52.1 a" - max was 3`). Set 50.3 / 52.1 rule: new max =
  largest start + loaded magazine of the units with the round.

### What the player sees

- Supply trucks drain much faster when they feed captured or lend-lease vehicles (10 x price).
- Captured and lend-lease refills stop at the start load of the biggest user on that side (49.2): Kosaken MG DP-27
  235 (was 1504 after Set 45), captured T-34 76 mm 42 / 46 and 85 mm 20 / 37 rounds, Romanian Panhard 25 mm 401 AP /
  101 HE (was 30 / 25), Soviet Grant 37 mm 31 / 28 (was 100). Smaller users on the same line can fill above their
  start: German Pz 756 DT up to 2400 (start 1200), British M3 Grant canister 15 (start 6), Guards M4A2 75 mm HE 51
  (start 45), M4A2 76 mm HE 45 (start 39).
- Some infantry refill above their start load: Italian tank crews up to 200 pistol rounds (start 35), US bazooka teams
  up to 3 smoke rockets (start 1).
- German 20 mm HE: only the Wirbelwind needs 1600; other guns stop at their own start load.
- M18 recoilless: the paratroop and ranger teams get back 8 plain and 3 HE.
- DShK AP belts: IS-2 and ISU-152 get their full AP belts back.
- Italian and Hungarian 20 mm AA guns refill far more plain rounds (49.4): M15 AA 80 -> 680 (start 800), Fiat AA 100
  -> 140, AB41 100 -> 128, Csaba 100 -> 575. Still below start: the HE rounds share the count.
- US art box refills 37 mm guns fully: M5A1 AP 9 -> 77, Stuart AP 9 -> 69, Greyhound AP 9 -> 39, HE to start. US
  Grant 37 mm from that box: AP 0 -> 18, HE 0 -> 12 (start 30 / 27).
- Chi-Ri (late) 75 mm aphe3 from the special box: 7 -> 42 (start 45).
- 15 cm sIG 33 starts with 6 HEAT rounds: the special box gave back only 2 once the gun holds a magazine; now 6. The
  Grille and the sdkfz138/1 (start 3) can now carry 8 HEAT (5 above start).
- ZiS-3 and SU-76 start with 6 WP rounds: 5 came back, now 6. No other unit on that line goes above start.
- M4A1 and M4 Sherman start with 6 WP rounds: 5 -> 10 (4 above start); M8 howitzer the same with M8 WP.
- Long Tom starts with 3 APHE: 2 -> 5 (2 above start). M12 GMC (start 2) now gets 5 (3 above).
- Snipers and anti-tank riflemen: held in Set 45 and Set 49 (a tag of their own cannot keep the line off plain rifles:
  the engine matches the file name, not added tags); fixed by the Set 50.1 / 50.2 renames below: the 11 sniper and
  AT-rifle breeds now reach their start load.

### Set 50.1 / 50.2 / 53: renamed rounds (owner "50.1 a", "50.2 a", "Set 53 default")

- patch50.js --game --yes with --hun40 ap, --t97 word (ptr20), --grant on; --check on the live tree first: planned =
  landed for every kind, 37 files. Each file re-read and compared right before its write; none had changed. All 37
  stay w/crlf in git. Comments quote "50.1 a", "50.2 a" or "Set 53 default".
- 9 ammo files renamed with git mv: sniper_clip.mauser_fg, sniper_clip.mosin_fg, ptr_fg, bullet20_ita.zenite.ap,
  bullet20_hun.zenite.ap, bullet40_hun.zenite.ap, 8cm_wurfgranate.fg, bullet37.us_aa.zenite.ap,
  bullet37.us_aa.zenite.fg. With them: 13 ammo file lines, 2 fillings (type_97_antitank "ammo ptr20", 37mm_m1a2
  "bullet37 us_aa zenite"), 13 kits, 3 price words, 11 mission lines, 18 text lines, 3 np_m15a1 def lines, 4
  resupply word lines, 19 new resupply lines.
- Simulator on the live tree: crowded 59 -> 47, missing 12 -> 1 (goliath), dead 16. The 11 sniper and AT-rifle
  breeds, 2 Japanese assistants, 7 AA rows, the zgkw303f rocket and the 4 Grant 37 mm rows reach start; none ends
  below start. Simulator flag rule (49): a crowded row is flagged only when the unit ends below its start load.
- Effects to watch [I]: the 40 mm round gains the ap tag (UI, AI ammo pick, target tables); Grant, Stuart and M3
  37 mm guns no longer load US AA rounds; G41 and the other AT rifles no longer load the special rounds; old saves
  lose renamed stacks.

### Not changed (held)

- Main guns end one loaded magazine short after a refill (39 rows; 50.4, owner "Set 53 default": they stay). The cap
  is the first def box stack (eSupplyZoneExtender.cpp:396-399, 435-473) while the count adds the loaded magazine
  (478, 501-503).
- pak44 (2 rows): rests on an estimate; settle with a game test (empty the pak44 next to blitz3_6art). nebel41 (8
  rows): vanilla file. Goliath. 16 supply lines whose meant ammo can not be told (listed for a later unit file fix).

Needs a game run [T]: every row above; first a captured T-34 next to a German truck (price and cap), a Wirbelwind, an
IS-2 DShK, a sniper and an AT rifleman next to their box.

## 0zzj. Accuracy on the move: every gun on the block of its class; car guns on the tank ladder; 20 mm on AA

Owner, 2026-11-30, word for word as the records give them: Set 44 "44.1 block of class", "44.2 down to tank
settings", "44.3 b"; Set 48 "As suggested except / 48.5 the pz 2 should probably be as no? / 48.6 the number was
given worse abm on purpose / 48.13 fix the t19 to gun equivalent"; Set 55 "55.1 a / 55.2 a". Status: loose tree only,
not run in the game [T]. Records: E:\arsenal-tmp\wave11\abm\abmfix.records.md; full lists
E:\arsenal-tmp\wave11\abm\fix\abm-fix-changes.tsv, fix48\changes48.tsv, fix48\held48.tsv.

Figures: gun accuracy at 10 km/h (1.00 = no loss), then accuracy while the turret or hull turns, then the settle time.
"-" = not given by the record. Where a later set changed an earlier figure, the row shows the path.

| unit(s)                                                  | at 10 km/h         | turning      | settle       | set   |
|----------------------------------------------------------|--------------------|--------------|--------------|-------|
| KV-1 1940 / 1941, KV-1S, KV-1S 1942 main gun (was MG     | 0.69 -> 0.35       | 0.80 -> 0.40 | -            | 44    |
| block, now the KV-1 tank block)                          |                    |              |              |       |
| KV-1S guard                                              | 0.69 -> 0.40       | -            | -            | 44    |
| T48 57 mm GMC (3 versions)                               | 1.00 -> 0.35       | -            | -            | 44    |
| T12 75 mm GMC                                            | 1.00 -> 0.30       | -            | -            | 44    |
| T19 105 mm HMC direct (44: 0.79 -> 0.30; 48.13: direct   | 0.30               | 0.40         | 2 -> 5 s     | 48.13 |
| howitzer block, full loss from 3 km/h, was 7)            |                    |              |              |       |
| T19 105 mm HMC indirect (howitzer block, as the M7)      | 1.00 -> 0.90       | -            | -            | 44    |
| Crusader AA 40 mm                                        | 1.00 -> 0.53       | 0.80         | -            | 44    |
| Japanese towed 47 mm, 57 mm, Type 4 75 mm (pushed)       | 1.00 -> 0.20       | -            | -            | 44    |
| towed AA: Flak 38, Flakvierling, Flak 36 37 mm, Breda,   | 0.90 -> 0.53       | 0.80 stays   | 1.0 -> 1.4 s | 44.3  |
| Oerlikon, DShK mounts, Type 2, Scotti, Cannone 90/53     |                    |              |              |       |
| towed 40 mm Bofors, 37 mm 61-K (to the towed AA block)   | 0.20 -> 0.53       | 0.40 -> 0.80 | 1.4 s        | 48.9  |
| BA-11, Daimler (3), Sd.Kfz.8 88 mm, 250/10 and 251/10    | 0.70 -> 0.30       | 0.60 -> 0.40 | -            | 44.2  |
| copies                                                   |                    |              |              |       |
| M8, Staghound, Staghound E1, Staghound Mk III, 234/2,    | 0.70 -> 0.35       | 0.60 -> 0.40 | -            | 44.2  |
| 234/3, 234/4 and copies, 251/9 copy                      |                    |              |              |       |
| Sd.Kfz.8 Flak copy 88 mm                                 | 0.70 -> 0.30       | -            | -            | 44.2  |
| Sd.Kfz.250/11 (28 mm sPzB 41), to the low tank block     | 0.70 -> 0.30       | 0.60 -> 0.40 | 1.5 -> 2.0 s | 48.7  |
| Jagdpanther and SS (as the Elefant)                      | 0.40 -> 0.30       | -            | -            | 44    |
| Nashorn and SS (as the Elefant)                          | 0.35 -> 0.30       | -            | -            | 44    |
| Achilles (as the Archer), Ho-Ni III (as the Chi-Nu)      | 0.40 -> 0.35       | -            | -            | 44    |
| Chi-He (as the Chi-Ha 47)                                | 0.35 -> 0.30       | -            | -            | 44    |
| Churchill V CS (as the Cromwell 95 mm)                   | 0.40 -> 0.30       | -            | 5 s          | 44    |
| Sd.Kfz.138/1 direct fire (as the Grille)                 | 0.35 -> 0.30       | -            | -            | 44    |
| SU-152 (as the ISU-152)                                  | 0.30 same          | -            | 2 -> 5 s     | 44    |
| Pz II L (44: 0.53 -> 0.30, turning 0.80 -> 0.40; 48.5:   | 0.30 -> 0.53       | 0.40 -> 0.80 | 2.0 -> 1.4 s | 48.5  |
| back to the AA block, like Toldi, Csaba, L3/35 C)        |                    |              |              |       |
| Sd.Kfz.234/1 (44: 0.70 -> 0.30; 55.2: AA block)          | 0.30 -> 0.53       | 0.40 -> 0.80 | 2.0 -> 1.4 s | 55.2  |
| Sd.Kfz.234/1 np copy (44: 0.53 -> 0.30, turning 0.80 ->  | 0.30 -> 0.53       | 0.40 -> 0.80 | 2.0 -> 1.4 s | 55.2  |
| 0.40; 55.2: AA block)                                    |                    |              |              |       |
| Pz 38(t) Aufklaerer, T-60 (low tank block; 55.2: AA)     | 0.30 -> 0.53       | 0.40 -> 0.80 | 2.0 -> 1.4 s | 55.2  |
| L3/35 C 20 mm (MG block -> AA block)                     | 0.69 -> 0.53       | 0.90 -> 0.80 | -            | 44    |
| M15 Contraereo quad 20 mm (MG block -> AA block)         | 0.69 -> 0.53       | -            | -            | 44    |
| IS-1 guard, IS-122 guard, KV-85 guard                    | 0.35 -> 0.40       | -            | 2.0 -> 1.5 s | 44    |
| M90/53 veteran                                           | 0.30 -> 0.40       | -            | -            | 44    |
| PaK 38 elite, 25 pdr veteran, Resita elite, Type 4 75 mm | 0.20 same          | -            | 2.0 -> 1.5 s | 44    |
| elite                                                    |                    |              |              |       |
| vehicle MGs: StuG III G (3), StuG IV (2), StuH 42 (2),   | 1.00 -> 0.69 (0.72 | 0.80         | -            | 44    |
| sIG 33 B, M3 Grant, M4A1 76 W (+ eng), M4A3E8, LCVP, M4  | on cars)           |              |              |       |
| half-track, 250/1 and 251/1 W copies, AS 42,             |                    |              |              |       |
| Schwimmwagen, M15A1 twin .50                             |                    |              |              |       |
| TACAM T-60 76 mm ZiS-3 (as SU-76, TACAM R-2)             | 0.35 -> 0.30       | 0.40 stays   | -            | 48.1  |
| Cromwell IV, Cromwell VII 75 mm (as the Churchill VII)   | 0.40 -> 0.35       | 0.40 stays   | -            | 48.2  |
| Hungarian Tiger pz6e_hungarian (as the German Tiger)     | 0.40 -> 0.35       | -            | 1.5 -> 2.0 s | 48.3  |
| Hungarian Panther panther5g_hungarian (as Panther G)     | 0.40 as before     | 0.50 -> 0.40 | 1.0 -> 2.0 s | 48.4  |
| 203 mm B-4, 280 mm Br-5 direct place (howitzer block of  | 0.35 -> 0.90       | 0.40 -> 0.90 | 1.0 s        | 48.8  |
| the indirect place)                                      |                    |              |              |       |

Files and blocks:
- armoredcar.ext gains the tank blocks abm_low_v4 and abm_medium (44.2). The 20 mm AA block (55.2) is the same in
  tank_unarmed.ext and armoredcar.ext: 15 / 0.3 / 4 / 0.8 / 1.2 / 1.4.
- T19 (48.13): the direct howitzer block is copied into the T19 file with the same numbers (the car files have none);
  the block every self-propelled 105 mm and 150 mm carrier uses for direct fire (M7 Priest with the same 105 mm M2A1,
  Wespe, Ho-Ni II, Grille, Hummel). The old unused block abm_medium_v2 stays defined in the T19 file, used by nothing.
- 48.8: the scan now flags the B-4 and Br-5 as a howitzer block on a direct place; that is what was asked.

No change on purpose: Humber 15 mm Besa keeps its worse block (48.6 "the number was given worse abm on purpose");
48.10, 48.11, 48.12; the Hungarian veteran Tiger (pz6e_hun_vet, veteran gun) stays one step up; 37 mm Bofors and
Hungarian 20 mm Solothurn on wheels stay on the field-gun block (anti-tank guns: no flak prop, AP rounds; 55.1 a);
88 mm Flak 18 / 36; cars fiataa35 (abm_low) and isuzutx40_aa (abm_zenite_v2) keep their own blocks.

What it does to play: guns that fired as well on the move as standing (US GMCs, Crusader AA, Japanese towed guns, the
vehicle MGs listed) now lose accuracy while moving; big guns on cars and half-tracks shoot like tank guns on the move
(worse than before); towed AA guns lose more while pushed; every 20 mm gun on tanks and armoured cars is on the AA
block and fires much better on the move. Machine guns on those 20 mm vehicles are unchanged.

Needs a game run [T]: a KV-1S and a T48 firing on the move; a Luchs, 234/1 and T-60 firing the 20 mm on the move; a
T19 in direct fire; a towed Flak 38 pushed and fired.

## 0zzi. Canister and shrapnel tails: one carrier per shot, started on the shell's line (T-49)

Found by the canister grid job (wave 10, test range only) and fixed by Claude 2026-11-29. No owner words: a fault
fix. Status: loose tree only, not run in the game. Source: notes/robz-open-items.md T-49. Scripts:
E:\arsenal-tmp\wave10\grid\rate0fix.js, originals in rate0fix_orig. Changes the tail files of 0zp (canister) and 0zv
(shrapnel).

| what                   | before             | after                          | why                           |
|------------------------|--------------------|--------------------------------|-------------------------------|
| emission area {speed}  | {speed 0} (rate 0) | removed (default: one carrier, | rate 0 may never end the emit |
|                        |                    | then stop)                     | loop: endless spawn [I]       |
| emission area {radius} | none (default 1 m) | {radius 0.01}                  | carrier started 1 m off line  |

- Files: the 11 tail files of the mod, fx/weapon/canister_tail_37 / 45 / 76 and shrapnel_tail_* (8), and 4 test range
  tails. The two generators (wave1/canister/build.js, wave7/shrapnel/build.js) are patched too.
- a, rate 0: the emit loop of an entity generator stops only on a negative rate; with 0 the next delay is
  FloatToInt(1000 / 0), most likely 0, so the loop never ends: an endless spawn (a freeze) on the first canister or
  shrapnel shot (eParticleGeneratorEntity.cpp:60-131) [I, undefined shift].
- b, default radius 1 m: the carrier started 1 m off the shell's line at a random angle, so often in the ground
  (eParticleGenerator.h:35, eParticleGeneratorEntity.cpp:84-86).
- 0.01 and not 0: a radius of 0 is guarded in AS64 only; the grid def of the test range still uses 0 [T on the
  32-bit game]. Scan of the mod's 171 entity generators: only these used rate 0.
- What the player sees: canister and shrapnel rings start on the shell's line every shot, and the first shot cannot
  hang the game on an endless carrier spawn.

Needs a game run [T]: first game test of any canister or shrapnel round: one shot, watch for a freeze and where the
carrier starts.

## 0zzh. Armour split, more tanks: Panzer III J / L / M / flame, Jagdpanzer IV L/48, Hungarian Tiger, IS family

Owner, word for word as the records give them: "40.1 approved" (2026-11-29; brief
E:\arsenal-tmp\wave11\splits\BRIEF.md); "Assume goh is right"; "If versions are different and the only option in
robz ..." (Jagdpanzer IV L/48); cast factor "As recommended"; IS-2 nose "46.1 a" (2026-11-30). Status: loose tree
only, not run in the game [T]. Static proof only (sheets before / after, looked at; problems [] on all).
Records: E:\arsenal-tmp\wave11\splits\ pz3.records.md, mix.records.md, is.records.md, follow.records.md (the
follow-up closes leftovers of is and pz3). Scratch, originals, scripts and sheets in the group folders (pz3\, mix\,
is\, follow\). Same method as 0zt: the class macro area set to 0 so each volume's own slots are read
(eGameEntityArmor.cpp:135-137), Gates of Hell figures, cast = N x min(1, 0.7866 + 0.0016 x N), inner faces 0.1. Every
changed line carries a 2026-11-29 "40.1 approved" comment with the old value. All changed files w/crlf in git.
Changes figures of 0zt sections 14 and 15 (see the notes there). Paths under resource/entity/-vehicle/.

### 1. Panzer III J, Panzer III L, Flammpanzer III (records: pz3)

Defs: pz3/pz3j.def (pz3j_kwk38.mdl), pz3/pz3_l.def (pz3_l.mdl), pz3n/pz3_m_flamer.def (pz3_m_flamer.mdl). [G]
panzer3j.ext, panzer3l.ext, panzer3_flamm.ext, panzer3m.ext (skirts); no part cast. Layout: body1 = upper hull,
body2 = lower hull. Values of pz3j; the L and the flamer differ as listed below the table.

| slot                                      | before      | after       | source                         |
|-------------------------------------------|-------------|-------------|--------------------------------|
| body area macro                           | 50 30 50 22 | 50 0 50 0   | opens own slots                |
| body1 front (driver plate)                | 50 a        | 50 a        | [G] panzer3j.ext:35            |
| body1 top (roof, deck, deck slope)        | 22 a        | 16          | [G] :36, :44                   |
| body1 left (both side walls, form b)      | 30 a        | 30          | [G] :34                        |
| body1 right (rear overhang floor, form b) | 22 a        | 15          | [G] :46                        |
| body1 rear (upper rear + deck slope)      | 50 a        | 50 a        | [G] :45                        |
| body1 bottom (inner face over body2)      | 22 a        | 0.1         | as the Godny inner walls, T-25 |
| body2 front (upper + lower nose)          | 50 a        | 50 a        | [G] :26                        |
| body2 top (inner face under body1)        | 22 a        | 0.1         | -                              |
| body2 left (both side walls, form b)      | 30 a        | 30          | [G] :25                        |
| body2 right (glacis, 84 deg, form b)      | 30 a        | 25          | [G] :27 "Glacis"               |
| body2 rear (lower rear plate)             | 50 a        | 50 a        | [G] :45                        |
| body2 bottom (belly)                      | 22 a        | 15          | [G] :29                        |
| cupola (new box, tag turret)              | no volume   | 50 / top 10 | [G] :69-73                     |
| zip1 (new, turret bin, zip1.vol)          | no volume   | 5           | [G] :75-77                     |
| detail6 (new box, nose spare track)       | no volume   | 10          | [G] :10-11, 20 x 0.5 links     |
| turret 50 30 30 10, mantled 30, gun 25    | same        | same        | [G] :50-67, kept               |

- pz3_l: belly and overhang floor 16 ([G] panzer3l.ext:27, :42); glacis [G] :25; shield area 30 -> 20 (shieldr8
  spaced driver plate, shieldl9 spaced mantlet plate, [G] :73-77, :69-72; shieldr9, shieldl8, shieldr7 pieces of the
  same spaced front [I]); turret front kept 50 ([G]; 57 recalled from books, "Assume goh is right").
- pz3_m_flamer: belly and overhang floor 16 ([G] panzer3_flamm.ext:27, :42); body macro 0 0 50 0 (front opened too);
  body1 front 50 (+ armor_hull 20 in front); body2 front 50 -> 80 (50 + 30 welded-on, [G] :24); skirts and shieldl8 /
  shieldr7 / shieldr9 8 -> 5 ([G] panzer3m.ext:14-32; the flamer file has none, M figure brought over and noted);
  armor_hull / armor_turret 20 kept.
- Files: the three defs (apply_def.js); pz3j_kwk38.mdl, pz3_l.mdl, pz3_m_flamer.mdl 3 new volumes each (vol.add);
  pz3j_kwk38__body1/2.vol, pz3_l__body1/2.vol, pz3_m_flamer__body1/2.vol 8 SIDE bytes each, size 416 kept (body1
  tris 4-9 right -> left, 18-19 bottom -> right; body2 tris 0-5 right -> left, 14-15 left -> right).

### 2. Panzer III M (records: follow, part 2)

pz3n/pz3_m_body.inc (pz3_m.def, pz3_m_ss.def): body1 / body2 blocks as the J / flamer; macro body(50 30 50 0) ->
body(50 0 50 0). pz3_m__body1.vol and __body2.vol: form b, 8 SIDE bytes each, size 416 kept; now byte-identical to
the pz3_m_flamer pair. Final values after 0zt section 14 and this pass:

| slot                                 | before        | after | source (panzer3m.ext) |
|--------------------------------------|---------------|-------|-----------------------|
| body1 front (driver plate)           | 50 a          | 50    | :53                   |
| body1 top (roof, deck, deck slope)   | 16            | 16    | :54, :61              |
| body1 left (both walls, form b)      | 30 a          | 30    | :51-56                |
| body1 right (rear overhang floor, b) | 30 a / 22 bot | 16    | :63                   |
| body1 rear                           | 50 a          | 50    | :62                   |
| body1 bottom (inner face over body2) | 22            | 0.1   | as J / L / flamer     |
| body2 front (upper and lower nose)   | 50 a          | 50    | :45                   |
| body2 top (inner face under body1)   | 22            | 0.1   | as J / L / flamer     |
| body2 left (both walls, form b)      | 30 a          | 30    | :43-49                |
| body2 right (glacis, form b)         | 30 a (left)   | 25    | :46 "Glacis"          |
| body2 rear                           | 50 a          | 50    | :62                   |
| body2 bottom (belly)                 | 16            | 16    | :48                   |

The M now equals the flamer on every body1 / body2 / mantled / armor_hull / cupola / zip1 / detail6 slot except the
nose (50 against 80). Areas: overhang floor 0.82 m2, glacis 1.14 m2.

### 3. Jagdpanzer IV L/48 (records: mix, part 1)

jagdpanzer_iv_l48/jagdpanzer_iv_l48_body.inc (both defs, jagdpanzer_iv_l48 and _ss). Early figures, 60 mm front: the
only early Jagdpanzer IV in RobZ (jagdpanzer_iv carries the late 80 mm, T-15); brought over and noted. [G]
jagdpanzer4_l48_early.ext. Data only.

| slot                          | before | after | source / note             |
|-------------------------------|--------|-------|---------------------------|
| casemate front (body1)        | 60     | 60    | [G]                       |
| upper nose (body3 front)      | 60     | 60    | [G]                       |
| lower nose (body4 front)      | 60     | 50    | [G]                       |
| gun housing (body5)           | 60     | 75    | [G] (no own 80 volume)    |
| mantlet                       | 80     | 68.0  | cast 75 x 0.9066, layered |
| upper side (body1)            | 40     | 40    | [G]                       |
| lower side (body2/3/4)        | 30     | 30    | [G]                       |
| casemate rear (body1)         | 20     | 30    | [G]                       |
| engine rear                   | 40     | 22    | [G]                       |
| engine side                   | 40     | 30    | [G]                       |
| engine front (firewall strip) | 30     | 10    | [G]                       |
| roof (body1, engine1)         | 22     | 20    | [G]                       |
| belly (body1/4, engines)      | 22     | 20    | [G]                       |
| inner faces body2/3/4         | 22     | 0.1   | inner wall                |
| skirts / shields              | 10     | 5     | [G]                       |

Macro now ("armor_jagdpanzer" body_mm(60 40 30 0) body2(60 30 30 0) body3(60 30 30 0) body4(50 30 0 0) body5(75 0 0
0)), was 60 40 20 22 / 60 30 20 22; armor_engine t(30 40 40 22) -> t(10 30 22 0). Layered mantlet: {volume "mantlet"
{tags "-turret mantlet_gun"}} added (gun housing 75 and casemate front behind it). Left: body2 front slot also holds
an inner face (reads 60); the mantlet's own 80 is hidden by the area 68; gun 25 and tracks 20 shared macros.

### 4. Tiger I E, Hungarian (records: mix, part 2)

tank_heavy/pz6e/pz6e_hun.def and pz6e_hun_vet.def (5 identical edits each); values of the built pz6e (T-12);
Hungarian names, crew, kit, flags not touched. Data only.

| slot                        | before | after | note                         |
|-----------------------------|--------|-------|------------------------------|
| driver plate (body1 front)  | 100    | 102   | T-12                         |
| glacis (body2 front)        | 60     | 62    | T-12                         |
| nose (body3 front)          | 100    | 102   | T-12                         |
| upper side (body1)          | 80     | 82    | T-12                         |
| lower side (body2/3)        | 80     | 62    | behind the road wheels       |
| hull rear (body2/3, engine) | 80     | 82    | T-12                         |
| hull roof (body1, engine)   | 25     | 26    | T-12                         |
| belly                       | 25     | 25    | T-12                         |
| engine front (firewall)     | 10     | 10    | T-12                         |
| turret front                | 100    | 100   | T-12                         |
| turret side / rear          | 80     | 82    | T-12                         |
| turret roof (turret1)       | 25     | 40    | whole roof one slot          |
| mantlet                     | 129.3  | 129.3 | cast 130 x 0.9946 (mantletB) |
| inner faces                 | 80/25  | 0.1   | inner wall                   |
| mud guards (shield)         | 8      | 4     | T-12                         |

Left: the hun models have no zip1; their bin is volume turret2 (turret tag, reads turret values; making it 5 would let
rifle fire pierce the turret: owner); no cupola, MG port or exhaust guard volumes (model work).

### 5. Pz 38(t) Aufklaerer (records: mix, part 3)

tank_light/pzkpfw38t_aufk/pzkpfw38t_aufk.def and body2.vol (form b, as T-24: tris 0,1 front -> top for the glacis,
8,9 front -> bottom for the belly front; 4 bytes in 312). The model is the 38(t) tank hull, so the hull takes [G]
pz38t_g.ext (Ausf G, 50 / 30); the real Aufklaerer was on the Ausf M chassis (15 / 15): brought over and noted, owner
to decide. Turret 30 / 8 / 8 / 8 from the 234/1, already right.

| slot                         | before | after      | source             |
|------------------------------|--------|------------|--------------------|
| superstructure front (body1) | 50     | 50         | [G] pz38t_g (T-24) |
| nose (body2 front)           | 50     | 50         | [G]                |
| glacis (body2, re-tagged)    | 50     | 12         | [G]                |
| belly front (re-tagged)      | 50     | 8          | [G]                |
| superstructure side (body1)  | 30     | 30         | [G]                |
| lower side (body2)           | 30     | 15         | [G]                |
| superstructure rear (body1)  | 30     | 15         | [G]                |
| lower rear (body2)           | 30     | 8          | [G]                |
| superstructure roof (body1)  | 15     | 8          | [G]                |
| belly (body2)                | 15     | 8          | [G]                |
| engine front / side / rear / | 12 all | 8/15/15/10 | [G]                |
| deck                         |        |            |                    |
| turret front / side / rear   | 30/8/8 | 30/8/8     | [G] sdkfz234_1     |
| turret roof (mesh screen)    | 8      | 8          | [G] turret1 base 8 |
| mantlet                      | 0      | 0          | none (see below)   |

Macro ("armor_light" turret(30 8 8 8) body(50 0 0 0)), was body(50 30 30 15); ("armor_engine" t(8 15 15 10)) added.
Mantlet reads 0 on purpose: the box sits inside the turret volume behind the 30 mm front; the 234/1 has no mantlet
volume; owner answer "0" for internal modules (3.2). The barrel volume (0zzg) is kept. Gun 15 from the shared macro
(Gates of Hell 234/1 gives 25): not touched.

### 6. IS-1 and IS-122 (records: is)

is1/is1.def, is1_guard.def, is122.def, is122_guard.def (is122: the 3 vol_body_part_lower lines became full body1/2/3
blocks plus a turret block). Same castings: both tanks share every figure. Macro armor_heavy_advanced turret(100 90 90
30) body_mm(120 90 60 30) body2(60 90 60 30) body3(100 90 60 30) -> turret(0 0 0 0) body_mm(0 0 60 0) body2(0 0 0 0)
body3(0 0 60 0). [G] is1_43.ext. No .mdl or .vol changed (the placements of 0zzg kept).

| slot          | before | after | real plate                         |
|---------------|--------|-------|------------------------------------|
| body1 front   | 120    | 94.7  | lower nose, cast 100               |
| body1 top     | 30     | 0.1   | inner face                         |
| body1 left    | 90     | 83.8  | lower hull sides, cast 90          |
| body1 right   | 90     | 53.0  | upper glacis 60, cast              |
| body1 rear    | 60     | 60    | rear plate (macro)                 |
| body1 bottom  | 30     | 16.4  | front belly, cast 20               |
| body2 front   | 60     | 117.4 | driver plate 120, cast             |
| body2 top     | 30     | 25.0  | roof 30, cast                      |
| body2 sides   | 90     | 117.4 | upper hull sides of the cast front |
| body2 rear    | 60     | 0.1   | inner face                         |
| body2 bottom  | 30     | 20.7  | inner face, cast 25                |
| body3 front   | 100    | 20    | inner face behind the nose (T-23)  |
| body3 bottom  | 30     | 25    | belly (engine2 bottom)             |
| turret all    | 100/90 | 94.7  | cast turret 100                    |
| turret top    | 30     | 25.0  | roof 30, cast                      |
| turret bottom | 30     | 94.7  | ring faces read as turret wall     |
| mantlet       | 100    | 100   | base 100, layered tag added        |

- The body1 right slot holds only the upper glacis (4 tris at 72 deg, 1.41 m2), a 60 mm plate on the stepped-nose
  IS-1 / IS-122; the 120 plate is the driver plate (body2 front, read 60 before). So no .vol edit; the "glacis reads
  the side value" note of 0zzg is settled this way. Plate behind the mantlet on 49 of 49 rays: layered.
- What it does: an 85-88 mm AP that went through the driver plate at 60 now fails at 117.4; the glacis (53) is the
  weak front spot.

### 7. ISU-152 and ISU-122 (records: is, then follow part 1)

isu152/isu152.def, isu152_guard.def; isu122/isu122.def, isu122_44.def, isu122_guard.def, isu122_guard_44.def;
isu152/body2.vol form b (tris 6 and 7 top -> bottom, 2 bytes, size 208 kept; now byte-identical to the built
isu122/body2.vol). The ISU-122 figures are the ISU-122S ones (version note in each comment). Path of the macro on the
ISU-152: armor_spa_heavy armor(90 75 60 30) -> (90 0 60 0) (is) -> (0 0 60 0) (follow; the ISU-122 went (90 0 60 0) ->
(0 0 60 0), its 0zt section 15 step was the first).

| slot (ISU-152; ISU-122 only for the fronts) | before   | after | source                               |
|---------------------------------------------|----------|-------|--------------------------------------|
| body1 top                                   | 30       | 0.1   | inner face, as the ISU-122           |
| body1 sides                                 | 75       | 90    | isu152.ext body1 90                  |
| body1 bottom                                | 30       | 20    | belly                                |
| body2 top                                   | 30       | 60    | upper nose, 57-60 deg, 0.70 m2       |
| body2 bottom                                | 30       | 30    | roof strip ahead of the casemate (b) |
| body2 sides                                 | 75       | 90    | hull sides                           |
| body3 sides                                 | 75       | 75    | casemate sides (own value now)       |
| body3/4 bottom                              | 30       | 20    | belly                                |
| body5 top / sides                           | 30 / 75  | 65    | superstructure nose                  |
| mantlet                                     | 60       | 94.7  | cast 100, layered tag added          |
| body1 front, both tanks                     | 90 macro | 90    | lower hull front (own now)           |
| body2 front, both tanks                     | 90 macro | 90    | lower nose (own now)                 |
| body3 front, both tanks                     | 90 macro | 20    | engine bulkhead, inner (own was 10)  |
| body4 front, both tanks                     | 90 macro | 90    | casemate front (own, unchanged)      |
| body5 front, both tanks                     | 90 macro | 65    | gun housing, superstructure nose     |

- Sheet diff of the front step: only body3 front (0.81 m2, inner) and body5 front (0.95 m2) changed, on all 6 defs.
  body3 front 20 is the Gates of Hell engine2 front ("Assume goh is right", as the IS-2 body3 front, T-23); the
  records said 10 (Godny inner wall) before.
- What it does: a shot on the gun housing beside the mantlet now meets 65 (was 90); casemate front still 90; the
  ISU-152 mantlet 60 -> 94.7.

### 8. IS-2 nose plate (records: follow parts 3 and 4)

Check first (2026-11-29, nothing changed): all six defs (is2, is2_44, is2_elite, is2_elite_44, is2_guard,
is2_guard_44) use is2.mdl, which has the straight 1944 nose (body1 right = one 60 deg plate, 1.69 m2, plus two 52 deg
corner faces; no 72 deg glacis). The 1943 defs carry a 1944 nose because RobZ has one IS-2 model (noted). Then owner
"46.1 a" (2026-11-30):

| defs (tank_heavy/is2/, 6) | slot        | before                | after | source                         |
|---------------------------|-------------|-----------------------|-------|--------------------------------|
| is2 ... is2_guard_44      | body1 right | 117.4 (cast 120; was  | 94.7  | straight nose glacis, cast 100 |
|                           |             | 96.8, 0zt section 15) |       | x 0.9466, is2_44.ext:37-42,    |
|                           |             |                       |       | is2_45.ext                     |

Script follow/apply46.js; sheets before46 / after46: only body1 right changed (1.97 m2: the plate and the two corner
faces, 0.14 m2 each). What it does: an 88 / 85 mm AP on the IS-2 upper nose now meets 94.7 (was 117.4).

### Left (listed, not forced)

- Panzer III J / L / M / flame: body1 rear slot holds the upper rear plate and the 42 deg deck slope at 50 (no free
  slot); turret floor reads the top 10; cupola bottom 50; flamer and M shieldl8 / shieldr7 / shieldr9 read the skirt 5
  (on the L 20; a rename is needed); wrecks have no armour.
- IS family: tools_box1 / tools_box2 (IS-122 only, 5 mm, no mesh on one side) and armorf (10 mm box on the lower
  nose) left; turret_drive is in neither IS model; one belly slot per volume shows a step on the sheet (16.4 / 20,
  83.8 / 90); no cupola, rear MG, fuel tank or box pass volumes on IS-1 / IS-122; ISU-152 has no hatches, fuel tanks or
  mud guards (the ISU-122 has); Gates of Hell mantlet2 (65 cast) has no RobZ volume; the ISU macro rear 60 still hides
  the own rear 0.1 of body2 and body5; older ISU comments that say "front stays the macro 90" are left, the new dated
  comments say they are out of date; IS-1 armor_engine t(20 20 20 30) untouched; wrecks not changed.
- ialint after the pz3 job: STATS 95 flag names, 6 able names, 340 handler names (no before run; no script touched).
  ialint and armorsim were not run on the mix job.

### Needs a game run [T]

- J: glacis 25 and belly 15; L: spaced 20 in front of the driver plate and mantlet; flamer: nose holds 80 against a
  50 mm-class AP that went through before; M: glacis 25, overhang floor 16, belly 16; cupola, zip1, detail6 hits.
- Jagdpanzer IV L/48: front 60 / 50 / 75 / mantlet 68; side 40 upper against 30 lower; rear 30 against 22; HE on the
  20 roof. Hungarian Tiger: driver plate 102 against glacis 62; lower side 62; roof 26 / turret roof 40; rifle on the
  bin. Aufklaerer: 37 mm AP on glacis 12 against nose 50; lower side 15; HE on the screen roof.
- IS-1 / IS-122: driver plate 117.4, glacis 53, lower nose and turret 94.7; mantlet hit damages the gun only. ISU:
  upper nose 60, roof strip 30, mantlet 94.7, gun housing 65. IS-2 upper nose 94.7.
- game.log: no "Incorrect thickness", decimal values load, no volume or .vol warnings for the changed models.

### Open questions for the owner

1. Panzer III inner hull faces 0.1 (entered, as the Godny pz3 / pz3n) or 22; pz3_l turret front 50 ([G]) or 57.
2. Aufklaerer chassis Ausf G 50 / 30 (entered) or Ausf M 15 / 15.
3. Hungarian Tiger bin (turret2) at 5: needs the turret area zeroed and a new tag.
4. ISU body3 front (inner engine bulkhead) 20 (entered) or the Godny 10.
5. ISU-152 box pass (hatches, fuel tanks, mud guards) like the ISU-122: a later job?

## 0zzg. Armour sheet fixes: IS-122 boxes placed as on the IS-1, Hetzer track outlines, Aufklaerer barrel

Owner, 2026-11-29, word for word as the records give them: "is122 ... is all messed up on the armor views"; after the
new sheet "gun barrel on the is122 is off the turret still" and "you arent lenthening it, just moving it to the right
place"; "hetzer tracks look off"; "the aufk is missing its gun. Its just from the 234/1 20mm puma". Status: loose tree
only, not run in the game [T]; model and sheet checks only (armorview, armorsim, tools/lib/model readers).
Records: E:\arsenal-tmp\wave10\sheetfix\ is.records.md, hetzer.records.md, aufk.records.md. Scripts in
sheetfix\work\ (fix-is122-mdl.js, outline.js, sweep.js) and the job folders (is\gunmove.js, aufk\gunvol.js);
originals in is\orig, is\orig2, hetzer\orig, aufk\orig. Placement and shape only: no thickness, area rule, def or
script changed here (the IS and Aufklaerer values were split later, 0zzh). Paths under resource/entity/-vehicle/.

### 1. IS-122: hull, turret and mantlet boxes (tank_heavy/is1/is122.mdl; units is122, is122_guard)

What was wrong: RobZ 1.31.0 gave is1.mdl the base-game "garry" skeleton (body bone at the hull floor) but is122.mdl
kept the 2014 "visa" skeleton (body bone mid-hull) and its old half-turn transforms. The shared body1/2/3, turret and
mantlet .vol files (byte-identical in 1.30.10 and 1.31.0) fit the garry frame. So the hull armour was upside down and
back to front (front read the rear slot), body2 lay under the floor, the turret armour floated above the hull, and the
mantlet lay on its side 1 m ahead of the turret. Already so in 1.30.10. Not a tool fault: armorview composes a volume
as the engine does (eGameEntityVolume.cpp:193-194). The original visa .vol files are on no copy on this PC.

Fix: 5 counted replacements of volume transforms in is122.mdl, CRLF kept; no .vol written. A y mirror in the matrix
cancels the mirrored visa body bone, so each plate has the IS-1 slot and the IS-1 world orientation.

| volume  | bone    | was                                          | now (Matrix34 rows x / y / z / t)        |
|---------|---------|----------------------------------------------|------------------------------------------|
| body1   | body    | -1 0 0 / 0 1 0 / 0 0 -1 / -10.0894 0 10.3564 | 1 0 0 / 0 -1 0 / 0 0 1 / 0.6 0 -13       |
| body2   | body    | -1 0 0 / 0 1 0 / 0 0 -1 / -1.21121 0 3.95528 | 1 0 0 / 0 -1 0 / 0 0 1 / 0.6 0 -13       |
| body3   | body    | Position -3.10993 0 -11.9641                 | 1 0 0 / 0 -1 0 / 0 0 1 / 0.6 0 -13       |
| turret  | turret  | Position 0 -0.476866 -3.52702                | 1 0 0 / 0 -1 0 / 0 0 1 / 0.6 0 -11.1     |
| mantlet | gun_rot | Position 1.11324 0.203152 0                  | 1 0 0 / 0 0 1 / 0 1 0 / -19.45 -7.6 -0.2 |

Result in metres (sheet is122.json against is1.json):

| volume  | IS-1 box                    | IS-122 now                      |
|---------|-----------------------------|---------------------------------|
| body1   | x -3.19..3.31  z 0.39..1.20 | x -3.22..3.28  z 0.40..1.21     |
| body2   | x -0.20..2.47  z 1.20..1.55 | x -0.23..2.44  z 1.21..1.56     |
| body3   | x -2.91..-0.20 z 1.20..1.55 | x -2.95..-0.23 z 1.21..1.56     |
| turret  | x -0.80..2.25  z 1.54..2.35 | x -0.97..2.08  z 1.58..2.38 (*) |
| mantlet | x 1.88..2.28   z 1.61..2.26 | x 1.88..2.29   z 1.63..2.28     |

(*) 0.17 m further back than on the IS-1: the IS-122 turret mesh sits there. Span 9.66 x 3.18 x 2.76 -> 9.23 x 3.18
x 2.38 m (gun tip to hull rear). Slot areas unchanged. is122_guard.def uses the same model, so it is fixed too.

What the player sees (slot values of that day; the armour split of 0zzh changed the values afterwards): from the
front, before: body1 60 with armorf 10 and body2 60 under it, turret 100 high above the hull, mantlet away from the
turret; after: lower nose 120, driver plate 60, upper glacis 90, turret 100 / 90, mantlet 100 on it. From the rear,
before: body1 120, body2 90 under the floor; after: body1 60, engine deck 60, turret 90. Sides, after: body1/2/3
90, turret 90, mantlet 100, tracks 30. Top, after: turret 30, body2 30, body3 30, glacis body1 90. Bottom, after:
body1 30, rear plate 60, lower nose 120.

Gun barrel, later the same day (owner "you arent lenthening it, just moving it to the right place"): Volume "gun"
(bone gun) Cylinder 1.9 68, centre 38 -> centre 31.5 (moved 6.5 units back): it began 0.22 m ahead of the mantlet
volume, now starts at the rear end of gun1.ply inside the mantlet. Length unchanged on the owner's word; it ends 0.67
m short of the muzzle of the mesh. A first try with length 81.3 was taken back.

Listed, not changed: body1.vol upper glacis carries the right-side slot (the same on the IS-1); settled by 0zzh, where
that slot holds only the glacis. Sweep of shared .vol files (E:\arsenal-tmp\wave10\sheetfix\shared-vol-sweep.tsv, 918
.mdl, 3952 polyhedron volumes): 47 wrong, 27 to look at, 4 no mesh, 714 fine by a box test; worst: pz5d / pz5g /
pz5g_veteran turret1, morser18 body6, kv1_41_xx engine / tracks (6 models), t26 body1 / body2, m3 t48 / m149 / turan3
turret, jpz4l48_xx body4 upside down, pzkpfw38t_aufk turret 0.98 m above its mesh bottom. List only.

### 2. Hetzer family: track hit areas follow the track loop

| file (tank_medium/)        | change                                                                   |
|----------------------------|--------------------------------------------------------------------------|
| hetzer/hetzer.mdl          | trackleft, trackright: {Box 90 8 20} + Matrix34 -> {Polyhedron} + Pos 0  |
| hetzer/trackleft.vol       | NEW, 15-point side outline prism, 56 triangles, 780 bytes                |
| hetzer/trackright.vol      | NEW, same outline, right side                                            |
| hetzer_ger2/hetzer.mdl     | trackleft, trackright: {Box 91.69 22.94 8.76} -> {Polyhedron} + Matrix34 |
|                            | y -1 (undoes the mirrored wheel bones)                                   |
| hetzer_ger2/trackleft.vol  | NEW, 13-point side outline prism, 48 triangles, 676 bytes                |
| hetzer_ger2/trackright.vol | NEW, same outline, right side                                            |

Units: hetzer, hetzer_ss, flammpz38 (hetzer/hetzer.mdl), hetzer_ger2. x/hetzer_x has its own model: not touched. Track
thickness 15 and the area rule unchanged; the outline is solid (AS64 has no Gates of Hell hole rule), which gives the
same first plate at wheel height as Gates of Hell.

What was off: not the height (the track loop really is 1.10 m tall and the skirts cover its upper run) but the shape:
a square block filled air under the nose and behind the lower run, missed the top of the front upper run, stood over
the rear one, was 3 cm too wide and touched the hull side and the skirts. hetzer_ger2: the same block, 0.09 m too tall
and 7 cm too wide (into the skirts).

Side shots after the fix (armorsim, 75 mm KwK 40 AP, 100 m, horizontal; x / z in metres):

| point                          | now                             | before (box) |
|--------------------------------|---------------------------------|--------------|
| x 0.3 z 0.60 wheel height      | track 15 > body2 side 16.4      | same         |
| x 0.3 z 0.87 / 0.98 upper run  | skirt 5 > track 15 > body2 16.4 | same         |
| x 0.3 z 1.10 track top / skirt | skirt 5 > body2 16.4            | same         |
| x 1.95 z 1.10 ahead of skirts  | body2 16.4 direct               | same         |
| x 1.95 z 0.20 under the nose   | nothing (air)                   | track 15     |
| x -2.25 z 0.10 / 0.95 rear end | nothing (air)                   | track 15     |

hetzer_ger2: the same pattern (body1 is its lower hull). What the player sees: shells under the nose and behind the
rear wheels no longer hit a track that is not there. Other sheets with the same square-track fault (list only,
E:\arsenal-tmp\wave10\sheetfix\track-slabs.tsv): brummbar, jagdpanther (+ vet), m5a1 (+ eng), mk2a, mk3, mk3_43, the
pz3 family, t34_2 (+ ger, guard), ot34_2, ho-ni1, ho-ni2; mk3
and mk3_43 boxes are also 1.00 m against a 0.50 m mesh (the mesh may be split, check).
The 16.4 / 6.4 Hetzer side and roof figures (cast factor, owner "As recommended") are unchanged; note for the owner
[I]: Gates of Hell puts the cast factor on the whole volume, RobZ keeps the 60 mm fronts rolled.

### 3. Aufklaerer 38(t): barrel volume (tank_light/pzkpfw38t_aufk/pz38t.mdl)

| item         | before                                  | after                                  |
|--------------|-----------------------------------------|----------------------------------------|
| Volume "gun" | Cylinder 1.05 20 at -0.28 on the barrel | Cylinder 0.658719 41.2458 at 17.7961   |
| reach, world | x -2.8 .. 17.2 (inside the turret)      | x 4.6 .. 45.9 (barrel mesh 27.9..46.4) |
| radius       | 1.05 (5 cm)                             | 0.66 (3.3 cm)                          |

20 game units = 1 m. The barrel volume of the Sd.Kfz. 234/1, whose turret it carries; the turret, gun_rot and gun
bones of the two models are the same numbers. Barrel armour unchanged (15 mm). One block replaced, dated comment with
the old values. What the player sees: the 2 cm barrel can be hit; a side hit breaks the gun instead of passing
through. The mantlet reading 0 is settled in 0zzh section 5.

### Needs a game run [T]

- IS-122 and IS-122 guard: a gun that pierces 60 but not 120 at the range on front hull, rear hull, turret front and
  gun shield; dbg volume display: boxes on the mesh; a shell from above hits the deck, not air; turret turn and gun
  elevation: the mantlet follows the gun shield.
- Hetzer family (4 units): spawn, drive, turn (the track volume is the mover part: no stuck or jump); low side AP still
  breaks the track; hits between track top and skirt edge reach the hull side; a shell just under the nose passes.
- Aufklaerer: game.log clean on spawn; a side hit on the barrel breaks the gun.
- game.log: no "Invalid block in .VOL" or volume load errors for is122.mdl, trackleft.vol / trackright.vol.

## 0zzf. Wear events break modules (W3); a burst inside the plate gets no spall on top (W4)

Owner: the record quotes no owner words for this job; the plan line it follows is "the pool rung decides" (D1), and
O4 "knocked out by wear" (D5). Set 41 (2026-11-29): "41.1 raise it / 41.2 take them" (section at the end).
Status: loose tree only, not run in the game [T]. Records:
E:\arsenal-tmp\wave9\w34.records.md; scripts mods.js, gen.js (patched by patchgen.js), w34.js in
E:\arsenal-tmp\wave9\w34\, originals in w34\orig\ (tank.inc = W1 + W2 state, safeties/safety_pool.inc). Builds on
0zze (the wear pool) and 0zzd (the spall roll). Mod path: resource/set/interaction_entity/.

| date       | id    | change                                                                                                                                                                                                                                                             | tag |
|------------|-------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|-----|
| 2026-11-29 | W3+W4 | wear events break modules: fittings (A5.1 chances, report only), ring jam / bent ring, gun barrel, sight, gearbox, torsion bars, engine (bands h / d, chances [I]); a burst inside the plate (HE, band h / d, no pierce) has no spall rows on top of its pool roll | [T] |

Files:

| file                             | change                                                                                                                                                                                                                                                                                                                                                 |
|----------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| tank/safeties/safety_modules.inc | NEW, 162 lines, md5 b0a035edaf584122fdb1c2ce6afc9eb1                                                                                                                                                                                                                                                                                                   |
| tank/safeties/safety_pool.inc    | regenerated, 345 lines, md5 c45d97ef7ff5d284b5f0e2e793f459c9: apply macros call robz_modules_front / _rear before the band tags go; robz_pool_direct clears sg_hd first and marks it through robz_pool_mark_hd on bands h / d; the own-burst skip no longer clears the part mark (D4)                                                                  |
| tank/safeties/safety_rungs.inc   | unchanged, md5 812e41da8a862e0568dd1902bc971c31 (as W2)                                                                                                                                                                                                                                                                                                |
| tank.inc                         | md5 83afa7a3f5ec2a816ccc7daee5f94dab: include safety_modules.inc before safety_rungs.inc (:50); {on repair} permanence test (:1654-1660), define robz_module_repaired_alert (:1650); lodged branch in the spall roll of damage_process_bullet_hit (:1197-1213); sp_lodged cleared at each capture (:1152), sp_lodged + sg_hd in robz_spall_watch (:37) |

All CRLF, ASCII, no bare LF, no apostrophes [V counted].

### W3: module rules (safety_modules.inc), run on every pool wear event (direct HE hit or blast past the guard)

| module      | where               | chance by band                            | effect                                 |
|-------------|---------------------|-------------------------------------------|----------------------------------------|
| fittings    | any part, any half  | d 1, h .8, l2/l1 .6, f3 .4, f2 .25, f1 .1 | report only (repairable)               |
| ring jam    | turret part         | f3 / l1 / l2: 0.4                         | turret_drive break, repairable         |
| ring bent   | turret part         | h 0.3, d 0.6                              | turret_drive destroy, flag existing    |
| gun barrel  | turret part, front  | d 0.3                                     | gun destroy, flag gun_destroyed        |
| sight       | turret part, front  | h 0.3, d 0.6                              | tag mod_sight_gone + report; no effect |
| gearbox     | hull part, front    | h 0.3, d 0.6                              | transmission_break with the flag set   |
| torsion bar | hull part, any half | h 0.2, d 0.4                              | tag mod_susp_gone + report; no effect  |
| engine      | engine part, rear   | h 0.5, d 1                                | engine destroy, tag mod_engine_gone    |
| structure   | the pool            | -                                         | KO at step 10 (W2)                     |

- Fitting chances are plan A5.1 [V read]; every other figure is the job's own [I], for the owner to check.
- Only existing flags are read or set (gun_destroyed, turret_drive_destroyed, transmission_destroyed); 3 new tags
  plus the scratch tag mod_hit. Static proof: transmission and turret_drive are in properties/tank_unarmed.ext
  (7 / 8 lines), gun and engine are in every tank model [V grep].

### W4: burst inside the plate

- Engine [V eBullet.cpp:879-886]: a shell that pierces but is stopped (energy >= detonationThickness) detonates in
  the plate, adds a wound and calls no pierce. To a script this looks the same as an outside burst: bullet_hit and
  no pierce.
- The job's test for it: an HE hit in pool band h or d (sg_hd) that no pierce followed (sp_pend still set at the
  delay 0 roll). It gets tag sp_lodged, and the spall rows are skipped. The one heavy roll is the pool roll the hit
  already had at bullet_hit time.

Decided by the job (for the owner to check):
- D1 The module rules run inside the pool apply macros, so a module breaks only on a wear event (plan: "the pool
  rung decides"), read as the band of the event, not the step count.
- D2 Not built: cooling (needs E >= 0.65 on the back half, a blast-energy rule against the layers that wait on the
  owner) and radio / antenna (no radio rule in AS2). Sight and torsion bars have tag and report only: add_view and
  movement_limit are not tested [T].
- D3 W4 lodged = band h / d with no pierce (the engine gives the script no other sign). A band d lodged hit keeps
  its d roll (3 steps): the roll is made before the armour test.
- D4 Fix of a W2 gap: one burst fires blast_hit once per layer, and the first layer used to clear the part mark, so
  the later layers of the own burst counted. Now the mark stays for its 0.1 s and every layer of the own burst on
  that part is skipped.
- D5 The six tag-only knock-outs in tank.inc are left alone (none is a wear knock-out): :376 body pierce and :603
  turret pierce internal damage "Knocked out"; :890 shield branch "Destroyed beyond repair"; :1273 the spall roll
  row "Knocked out", kept until W6 (0zzd Q1); :2326 and :2491 {on contact} of the medium and heavy blocks.

Old blast layers against the W2 guard (E > 3.5 at the volume; falloff linear r0 -> r1), from the record:
- 75 mm KwK 40 HE, fg_minimum 3.5: the core is 4.03 at 0.1-0.2 m and passes the guard only within 0.11 m
  (contact); its other layers (1.2, 0.1) never pass. 37 mm (core 1.44) and 50 mm (core 2.0) never pass.
- 105 mm US HE, fg_medium 6.5: the core 7.48 at 0.8-1.0 m passes within 0.91 m; the 3.6 layer at 2.5-3 m passes
  within 2.51 m. Medium rear 30 mm: core band D, 3.6 layer band H. Medium front 50 mm: core band H, 3.6 layer f3.
  One near miss counts both layers.
- 150 mm German HE, fg_heavy 10.7: the core 10.7 at 0-2 m passes within 1.35 m. Tiger front 100 mm: f3 at
  contact, f2 near 1 m. Medium rear 30 mm: D within 1.04 m, H out to 1.35 m.
- Verdict (record): the 3.6 anti-personnel ring of fg / fg_medium passes out to 1.5-2.5 m and on thin rear plates
  acts like a heavy hit: too strong. Fix without new layers: guard min_energy 3.6 (strictly greater, so it drops
  exactly that ring and keeps the cores). Changed by Set 41.1 (below): guard 3.5 -> 3.6.

Proof: ialint with --game, exit 0 before and after: STATS 120 flag names, 6 able, 414 handlers; FLAG_TABLE 120 of
128, 8 left; 6 findings, the same ones (one line shift of the tear_gun info); files 64 -> 65.

Alerts (3, notes\robz-script-alerts.md section 6.1): robz_module_volume_unknown, robz_module_destroyed_repaired,
robz_hew_lodged_no_half.

Needs a game run [T]:
1. 105 mm HE on a medium front, 20 hits: fittings reports at about the h rate; transmission destroyed now and then;
   a repair truck does not bring it back; no robz_module_destroyed_repaired in game.log.
2. 150 mm HE on a Pz IV turret: ring jammed or bent; a jam repairs, a bend does not.
3. 50 mm HE on a Tiger front at contact, 20 shots: no sp_lodged (band f1 / f2), spall rows as W5.
4. 105 mm HE on a 30 mm rear at contact, no pierce: sp_lodged set, no spall kill_crew lines, pool +3.
5. Engine hits from the rear with 122 / 152 mm HE: engine destroyed, stays destroyed after repair.
6. Near miss 2 m behind a medium with 105 mm HE: count pool steps (see the guard verdict above).

Open questions for the owner: cooling and radio not built (D2). The module chances and the guard were settled by
Set 41 (below).

### Set 41 answers (owner 2026-11-29: "41.1 raise it / 41.2 take them")

- 41.1: the blast guard of the wear pool is now min_energy 3.6 (was 3.5): safety_pool.inc:306 and its header line,
  the comment in safety_rungs.inc, gen.js, the tools/safetygen/lib.js comment (safetygen test 26 passed). Script:
  E:arsenal-tmpwave9w34guard36.js. Effect: the 3.6 ring of the fg / fg_medium presets no longer wears a tank;
  only the core of a shell does (105 mm US HE: the 3.6 layer that passed within 2.51 m now never passes). [T]
- 41.2: the module chances [I] stand for the first game runs.

## 0zze. HE wear pool replaces the old blast counter (W1 + W2); added plates named on the no-shatter side of R1

Owner: the records quote no owner words for this job. The file comments cite owner "31.4 drop" with the plan
decisions O1 (two pools, front and rear), O3, O4 (knocked out = the crew bails as today and the vehicle is dead),
31.1 (penetration_safety, damage_counter and Early Bailing kept) and 31.2 (count once per part); shatter names
under "28.1 do R1 for now is fine" (0zzb).
Status: loose tree only, not run in the game [T]. Records: E:\arsenal-tmp\wave9\w12.records.md; originals in
E:\arsenal-tmp\wave9\w12\orig\ (tank.inc md5 652aa55ebced0202c63239096f265cae = the W5 result), scripts j1.js,
gen.js, w1.js, w2b.js in E:\arsenal-tmp\wave9\w12\.
Builds on 0zzb (shatter R1) and 0zzd (W5, spall; not changed here). Retires the blast counter whose typos 0zzb fixed.

| date       | id    | change                                                                                                                                                                                                                                                        | tag                 |
|------------|-------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------|
| 2026-11-29 | W1+W2 | HE wear pool: two pools (front / rear) of 10 steps per vehicle, bands from the safetygen rung table, step 10 = KO and dead (mp_destroy); old blast counter and blast_safety retired; the pierce KO now also calls mp_destroy; rungs by class median until W13 | [T]                 |
| 2026-11-29 | job 1 | armor1 / armor2 named on the no-shatter side of R1 (tank.inc, small-plate part, after cupola); no roll before or after                                                                                                                                        | none given (record) |

Files (paths under resource/set/interaction_entity/, S = tank/safeties/):

| file                                                                                                              | change                                                                                                                                                                                                             |
|-------------------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| S safety_pool.inc                                                                                                 | NEW, 330 lines, md5 a4799034d6521592d3e9f17faec65241: the pool                                                                                                                                                     |
| S safety_rungs.inc                                                                                                | NEW, 218 lines, md5 812e41da8a862e0568dd1902bc971c31: `safetygen table` output (c 32, robz seed, 22 rungs) + 2 header lines; 2 apostrophes taken out of its comments                                               |
| tank.inc                                                                                                          | md5 644e041aa42d37dfb0cbc8fc672430b0: delay_tag handler (:19-29) a stub with an alert; blast_safety + contact_safety includes replaced by safety_rungs.inc + safety_pool.inc (:46-49); armor1 / armor2 at :284-290 |
| S combat_capable_check.inc                                                                                        | pierce KO gets mp_destroy (delay 7, after the last crew_emit, :27) and the alert robz_pierce_ko_twice (:1-9)                                                                                                       |
| tank/tank_light.inc :1416, tank_medium.inc :1417, tank_heavy.inc :1416, tank_armoredcar.inc :1416                 | first line of {on bullet_hit} is ("robz_pool_direct")                                                                                                                                                              |
| 13 files: blast_safety.inc, combat_capable_check_blast.inc, damage_counter_blast_add1..10.inc, contact_safety.inc | retired header line 1 (`; retired 2026-11-29, see notes/robz-safety-redesign-plan.md Part 4 W1 ...`); not included anywhere; contact_safety.inc was 0 bytes                                                        |

All CRLF, ASCII, no bare LF [V counted]. Kept: penetration_safety, damage_counter, Early Bailing (31.1).

How the pool works (safety_pool.inc):
- Two pools per vehicle: pf_1..pf_10 (front), pr_1..pr_10 (rear), one tag per pool, swapped up; hull, turret,
  mantlet group and engine share them (O1). Step 10 = KO (O4): crew_emit x4 as today, then mp_destroy at 7 s;
  on-screen "Knocked Out From Armor Wear".
- Feed 1, robz_pool_direct (HE only: stuff "fg" tested first, as AP has the same size tags): hit_side front -> front
  pool (sg_hit_front); back / left / right / top / bottom -> rear pool (sg_hit_rear).
- Feed 2, {on blast_hit}: per volume (body / turret / engine / mantlet group by volume or component; mantlet_gun =
  gun group, no pool). Ring guard (plan 2.5): only min_energy 3.5 or a direct-hit mark (sg_dh). hit_side front ->
  front pool (sg_blast_front), back -> rear (sg_blast_rear); a blast has only front / back.
- 31.2 count once per part: the direct feed sets sg_dh + sg_dh_<part> for 0.1 s; the first blast_hit on that part
  in that time is the own burst: skipped, and it clears the mark. Other parts in the burst do count.

| band (tag sg_b_*) | steps         | ceiling |
|-------------------|---------------|---------|
| d                 | 3             | 10      |
| h                 | 2             | 10      |
| l2                | 1             | 9       |
| l1                | 1 at rand 0.5 | 9       |
| f3                | 1 at 0.3      | 8       |
| f2                | 1 at 0.15     | 8       |
| f1                | 1 at 0.05     | 8       |

Ceilings 10 / 9 / 8 come from the safetygen table header; all sg_b_* are removed after each use.

Rung fallback until W13 (no def tags yet): the first hit looks up sgf_ / sgr_ (22 rungs), else by class (class
medians of `safetygen list`, 387 defs), else the alert robz_pool_rung_tag_missing, once per unit:

| class (test)     | front sgf_ (mm) | rear sgr_ (mm) |
|------------------|-----------------|----------------|
| tag armored_car  | 16              | 10             |
| flag heavy_tank  | 90              | 60             |
| flag medium_tank | 50              | 30             |
| flag light_tank  | 20              | 16             |

Tag names as the tool gives them: sgf_<mm> / sgr_<mm>, sg_b_d/h/l2/l1/f3/f2/f1, defines sg_blast_front,
sg_blast_rear, sg_hit_front, sg_hit_rear. Own scratch tags: sg_okf / sg_okr, sg_fb, sg_p_*, sg_dh*, sg_own, sg_go,
sg_h_front / sg_h_rear. No flag name.

Job 1, shatter names (0zzb): `else volume "armor1"` / `else volume "armor2"` -> robz_shatter_none, after cupola.
They have no tags in the model (cromwell_mk_vi.mdl:721-730: box on bone body, name only) [V]; before, they already
fell to the final else (no roll). Named so a later body tag cannot make them roll (small first). The R1 list is now
71 names + the part tag. Already covered (no edit): cupola, zip1, detail1-7, detail2_1, shield1, shieldl1, shieldr1,
shieldl2, shieldr2 (no roll); mantled with mantlet and mantlet_gun (roll). robz_shatter_volume_no_rule cannot fire:
withdrawn with its macro in R1.

What it does to play [T]: HE wear no longer uses the old per-face blast counter and blast safety but a hidden wear
pool, one for the front and one for the rear of each vehicle; side, roof and rear hits wear the rear pool. A vehicle
worn through is knocked out: the crew bails out and the vehicle is destroyed ("Knocked Out From Armor Wear").
"Knocked Out From Total Damage" (pierce counter) now also destroys the vehicle after the crew has left. Until the
unit rung tags arrive (W13) every tank uses the median armour of its class. The old Armor Fatigue knock-out and the
two blast-counter fixes of 0zzb no longer run.

Decided in the job:
- D1 The direct feed is a define, not {on bullet_hit}: the tank block already has {on bullet_hit} from the com_mode
  define (vehicle.inc:90, used at general_scripts_defines.inc:114); a second one is INT_EVENT_DUP (ialint found it on
  the first run). Called first in the 4 class files instead (4 files more than the plan).
- D2 Two include lines, safety_rungs.inc then safety_pool.inc, both from tank.inc (nested include paths not
  verified).
- D3 delay_tag: the whole chain is out, the old Armor Fatigue KO too (only retired files called it, grep over
  resource/set); a stub handler with the alert robz_blast_counter_retired_call stays. The define delay_tag stays.
- D4 Band h spall and fittings not built (W3 / W6). The fallback lives in safety_pool.inc, so safety_rungs.inc stays
  pure tool output for W13 to regenerate.
- D5 Rung lookup once per unit (sg_okf / sg_okr): a unit given a def tag later needs a fresh spawn.
- D6 A blast with sg_dh on but on another part counts as a contact burst (ring guard passes), per plan 2.5.

Proof [V]: ialint with --game, before / after (E:\arsenal-tmp\wave9\w12\ia_before.txt, ia_after.txt), exit 0 both:
STATS 120 flag names (unchanged), 6 able, handlers 413 -> 414 (robz_pool_ko); FLAG_TABLE 120 of 128, 8 left.
Findings 15 -> 6: the 9 INT_HITSIDE_NOBULLET of blast_safety.inc are gone (no longer included); the rest unchanged
(one line shift of the tear_gun info). The retired files are not read.

Alerts: new robz_pool_rung_tag_missing, robz_pool_half_unknown, robz_pool_ko_twice, robz_blast_counter_retired_call,
robz_pierce_ko_twice. Retired: the blast halves of robz_damage_counter_no_row and robz_damage_check_no_total; the
blast_safety place of robz_ring_guard_sourced (the ring guard now lives in safety_pool.inc blast_hit).

Not checked / risks:
- [T] Order of bullet_hit and the blast_hit of the same shell: if blast_hit comes first, that shell counts twice on
  its part, and the mark may skip an unrelated blast within 0.1 s.
- [T] mp_destroy 7 s after the KO (pool and pierce): crew out first, engine counts it dead.
- [T] Units with the tank block but no class block (super_heavy_tank is never set) get no direct feed; the blast
  feed still runs and alerts once.
- `safetygen --check` and safetygen write not run (no def tags until W13).
- Typo seen, not this job's: bullet114_fin.fg.ammo has "shell_verybigfg" (missing space), so its fg tag is missing.

Needs a game run [T]:
1. 152 mm HE on a Tiger front and on a Pz IV side: front vs rear pool steps (pf_ / pr_ tags), no double count.
2. 105 mm HE near miss at 2-5 m: ring guard, no wear below E 3.5.
3. Ten 75 mm HE on a T-34 side: the rear pool climbs to its ceiling, KO only through bands h / d.
4. A pool KO: "Knocked Out From Armor Wear", crew bails, at 7 s the body is destroyed; bots switch target.
5. Pierce KO "Total Damage": the same mp_destroy check; no robz_pierce_ko_twice in game.log normally.
6. game.log: no robz_pool_rung_tag_missing for any tank class; robz_blast_counter_retired_call never.
7. Two clients: pf_ / pr_ tags equal after the same hits (no desync).

## 0zzd. Spall only on hits that do not go through; the old armour-hit ladder and pool spall rows removed

Owner, 2026-11-29: "31.4 drop" (the old armour-hit ladder in tank.inc, 1st hit report, 2nd body break, 3rd dead,
goes with the old spall rows; penetrations follow only the new rules; its flag names are freed) and "31.1 keep"
(pierce counter untouched). Package W5 of the safety rework, stage 2 (plan robz-safety-redesign-plan.md "### W5",
A6, A7, F18, F19, P4.3, P4.5; RULES.md Set 31).
Status: loose tree only, not run in the game [T]. Records: E:\arsenal-tmp\wave9\w5.records.md; edit script, original
and lint in E:\arsenal-tmp\wave9\w5\ (orig\tank.inc md5 e0786e603c9d65169ccbee1f124c19be; after W5 md5
652aa55ebced0202c63239096f265cae, 5093 lines, CRLF, 0 bare LF).
Builds on 0zzb (shatter, rule R1 unchanged) and changes 0zq (spall gate) and 0zt section 1 (mantlet job): see
"What no longer holds" below. 0zze (W12) later edits the same tank.inc without touching spall; it shifts the lines.

One file written: resource/set/interaction_entity/tank.inc. Lines as W5 left them; "now" = after 0zze (W12).

| W5 lines                        | now                     | change                                                                                                                                                                                                                                                                                                                                                                                          |
|---------------------------------|-------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| 66-77                           | 30-44                   | NEW handler {on "robz_spall_watch"} in the {"tank"} block: one {delay 1} for all captures; alert robz_spall_pend_stuck; clears every sp_* tag 1 s after the last capture                                                                                                                                                                                                                        |
| 169-177                         | 134-142                 | damage_process_pierce, before the class test and the shatter roll: {if tagged "sp_pend"} remove it, add pc_once, {delay 0} remove pc_once                                                                                                                                                                                                                                                       |
| 475, 680, 698, 710, 722         | 447, 652, 670, 682, 694 | damage_process_pierce: the dead sets of armor_heavydamage, turretarmor_spall and turretarmor_heavydamage (x3) became comments (read only by the old ladder)                                                                                                                                                                                                                                     |
| 958-965                         | 930-                    | damage_process_bullet_hit: the macros "armor_spall" and "turret_armor_spall" (old 937-1023, the ladder) removed, comment left                                                                                                                                                                                                                                                                   |
| 1093-1096, 1115-1118, 1122-1125 | 1065-, 1087-, 1094-     | the old pool spall rows of highvel_big, shell_verybig and shell_maximum (old 1151-1182, 1201-1232, 1236-1267: light / medium / heavy / super_heavy / other, body and turret-or-mantlet rolls into the ladder plus crew_shock) removed, comment left                                                                                                                                             |
| 1165-1205                       | 1137-1177               | spall gate: tag capture. Clear all sp_*, add sp_pend sp_due, sp_v_* by volume (mantlet group -> turret), sp_c_* by class chain, sp_c_fg, sp_f_* by hit_side (6 sides), call robz_spall_watch                                                                                                                                                                                                    |
| 1206-1484                       | 1178-1456               | the roll: {delay 0 {tags remove "sp_due"} {if tagged "sp_pend" alerts, then the old seat-kill and "Internal spalling" rows}}. Command tests translated: stuff "fg" -> tagged sp_c_fg (4), hit_side front / back -> tagged sp_f_front / sp_f_back, stuff "shell_verybig" / "shell_maximum" -> tagged sp_c_verybig / sp_c_maximum (3 + 6). Chances, seats, ammo rows and Knocked out as they were |
| 1496, 1499, 1530, 1533          | 1468, 1471, 1502, 1505  | direct-hit rows: the dead sets of armor_spall, armor_heavydamage, turretarmor_spall, turretarmor_heavydamage became comments; mp_destroy, breaks and destroys stay                                                                                                                                                                                                                              |

| key                                                                        | before                                                                                                                                                       | after                                                              | basis                             |
|----------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------|--------------------------------------------------------------------|-----------------------------------|
| spall rows ("Internal spalling", seat kills, ammo rows, spall Knocked out) | roll at bullet_hit, any hit of the class on a gated volume                                                                                                   | roll one tick later ({delay 0}), only if no pierce removed sp_pend | eBullet.cpp:835 / :876 / :888-890 |
| armour-hit ladder (armor_spall, turret_armor_spall)                        | 1st pool hit report, 2nd body or turret break, 3rd seat kills, ammo roll and mp_destroy (hull) or turret destroy                                             | removed                                                            | owner "31.4 drop"                 |
| pool spall rows highvel_big, shell_verybig, shell_maximum                  | hull light 0.3-0.6 / medium 0.15-0.3 / heavy 0.05-0.2 / super heavy 0.01-0.05, turret similar, with crew_shock (e.g. light 0.6 hull / 0.7 turret for 150 mm) | removed                                                            | owner "31.4 drop"                 |
| pierce rows, pierce counter, Early Bailing                                 | as they were                                                                                                                                                 | unchanged                                                          | owner "31.1 keep"                 |
| ialint flag names (mod files only)                                         | 102                                                                                                                                                          | 95                                                                 | lint.before / lint.after          |
| FLAG_TABLE with --game                                                     | 127 of 128, WARN_FLAG_TABLE_NEAR                                                                                                                             | 120 of 128, 8 left, no warning                                     | lintg.before / lintg.after        |
| handler names / able names                                                 | 338 / 6                                                                                                                                                      | 339 / 6                                                            | robz_spall_watch added            |

Freed flag names (7): armor_damage armor_heavydamage armor_spall turretarmor_damage turretarmor_heavydamage
turretarmor_spall armor_hit. None is in the base game, no other mod file uses them [V rg over set, properties,
entity]. Tags used instead (23 + pc_once, no flag name): sp_pend sp_due sp_v_body sp_v_turret sp_v_engine sp_v_ok
sp_c_maximum sp_c_verybig sp_c_big sp_c_hv_verybig sp_c_hv_big sp_c_hv_medium sp_c_hv_small sp_c_fg sp_c_ok
sp_f_front sp_f_back sp_f_left sp_f_right sp_f_top sp_f_bottom sp_f_ok pc_once.

Basis [V]: bullet_hit runs at eBullet.cpp:835, the armour test at :876 and pierce at :890 in the same call, so the
pierce has removed sp_pend before any timer runs; timers run later, on the owner's handler update
(eInteractionEntity.cpp:152-170). `tags add|remove` takes a space list (eIA_GameEntity.cpp:772-778). The only row
left in damage_process_bullet_hit that rolls at the hit is the direct-hit part rows (body explosive, engine and body
break, turret and gun break, hit_body__body_destroy -> mp_destroy): not spall, not W5.

Shattered shell: it went through the plate, so pierce fired [V eBullet.cpp:888-890]; damage_process_pierce removes
sp_pend first, before the shatter chain (0zzb), so the {delay 0} roll finds no sp_pend: no spall, no seat kill (plan
A6 skip row, robz-safety-redesign-plan.md :1292). Ricochets cannot be told apart in a script and count as
non-penetrating hits, as before [I]. Canister and bullet classes are on no bullet_hit class line; no bullet_hit line
carries a HEAT class [V], so a failed HEAT gives no spall already.

Decided in the job (owner to confirm where asked):
- D1 The rolls do not clear the tags: one class file calls damage_process_bullet_hit several times and more than one
  line can match one shell (stuff is "contains all", eIA_If.cpp:331-345; e.g. tank_heavy.inc staff(highvel_medium)
  at :1574 and :1603). Each matching line keeps its own roll. Tags clear at the next capture and in
  robz_spall_watch, 1 s after the last capture (plan A6 step 3 said "roll, then clear all sp_*").
- D2 The stuck alert reads sp_due (removed by every roll), not sp_pend (left on after a non-penetrating roll, D1).
  A delay timer restarts when run again [V eInteractionEntity.cpp:57-75], so one handler delay serves every call.
- D3 The spall "Knocked out" row (F19) and the seat-kill chances kept; dropping them is the A1 / W6 redesign (Q1).
- D4 The sp_pend removal is unconditional (a guard would leave sp_pend on for a second shell piercing in the same
  tick); pc_once only feeds robz_spall_after_pierce.
- D5 The sp_v capture is its own chain, so robz_spall_wrong_volume catches it drifting from the spall_zone chain.
  The face tag covers 6 sides; the roll still tells only front, back and the rest.
- D6 The dead flag sets in damage_process_pierce (5) and the direct-hit rows (4) removed too (only the ladder read
  them).
- D7 Sound rows `{delay 0.1 {if not "penetrated"` untouched: flags are entity state, readable in a delay [V].

What it does to play [T]: a shell that goes through no longer rolls spall, the HE seat kills or the spall Knocked out
on top of its own pierce rows; spall and its crew losses come only from hits that stay outside. The old armour-hit
steps are gone with their extra spall rolls and crew_shock for 100 mm and bigger shells; the "Internal spalling" rows
keep their own crew_shock. Edge [I]: two shells on one vehicle in one tick share the tags; if one goes through and
one does not, the second may lose its spall roll or roll with the first's face (robz_spall_after_pierce shows one
case).

What no longer holds in older topics (they stay as written; this topic is the current state):
- 0zq: the "turret_armor_spall" rows (3 classes, older pool rows with crew shock) on every mantlet, and the per-class
  "armor_spall" pool rows gated by volume body: removed. Its gated rows ("Internal spalling", fg seat kills) now
  also need a hit that does not go through. The flag count in its test 4 is now 120.
- 0zt section 1: the spall_turret blocks with the mantlet_gun test (tank.inc :977 / :1027 / :1062, :979) are gone;
  "pierce a mantlet on an untagged tank: spalling ... as before" is no longer so (a pierce rolls no spall). Still
  true: mantlet_gun leaves the spall gate, gun break only.

Proof [V]: findings the same 32 (mod only); with --game 16 -> 15, only WARN_FLAG_TABLE_NEAR gone; normalized diffs
empty. Braces: file total +4, as the original. Parentheses balanced on every W5 line (one comment fixed by
fixparen.js). No apostrophes. No stuff, hit_side, volume or component word left inside the delay. No other file
needed (human.inc, dummy.inc, safeties includes).

Plan lines that did not fit: `delay` runs with an empty command, `delay_ex` keeps a copy (eIA_Generic.cpp:104-120),
not used (the bullet may be gone [I]); "break_armor from sender pierce" not built (BreakArmor only in the pierced
branch, eBullet.cpp:885-896; W4); tag estimate "about 16" became 23 + pc_once; the shell_maximum pool rows
(:1236-1267, not named in the plan) were removed too (31.4 "with the old spall rows").

Alerts (4, notes\robz-script-alerts.md section 6.1): robz_spall_pend_stuck, robz_spall_no_class,
robz_spall_wrong_volume, robz_spall_after_pierce.

Needs a game run [T]:
1. 122 mm AP (IS-2) on a Tiger I front, 10 shots going through (close) and 10 not (far), -console: non-penetrating
   gives "Internal spalling" and crew losses as before; penetrating gives no "Internal spalling", losses only from
   the pierce rows; no "component/armor_*" reports at all.
2. Internal-damage share, about 0.68 non-penetrating against 0.75 penetrating, before vs after (spec 9 test 12).
3. 5 non-penetrating 150 mm HE on a Panzer IV hull: no "armor_damage", "armor_heavydamage" or "armor_spall" report,
   no body break from the 2nd hit, no mp_destroy from the 3rd.
4. An uncapped AP that shatters on a body plate: "shell_shatter" and no "Internal spalling".
5. game.log: no ROBZ-ALERT robz_spall_* line in tests 1-4; two guns on one tank at once: at most rare
   robz_spall_after_pierce lines.
6. Tag dump 2 s after a hit: no sp_* tag and no pc_once left.
7. The game loads with the mod, no "flag" table error (120 of 128).

Open questions for the owner:
- Q1 The spall "Knocked out" (F19, a second permanent KO path) and the HE seat kills now run only on non-penetrating
  hits. Drop the spall Knocked out as A6 says, or keep it? Recommend: keep it until W6.
- Q2 A round that matches two class lines of one vehicle still rolls spall once per line, as before (D1). Keep it?

## 0zzc. Multiplayer set-up audit fixes: missing name texts, roster entries, vehicle figures, name capitals

Owner, 2026-11-29: answers 33.1-33.4 of the multiplayer set-up audit (notes/robz-mp-setup-audit.md); the record
quotes no owner words. Status: loose tree only, not run in the game [T]. Records: E:\arsenal-tmp\wave9\mpfix.records.md;
scratch E:\arsenal-tmp\wave9\mpfix (fix.js applied the edits; orig\ holds the files as they were). Each changed line
carries a dated "2026-11-29 audit F<n>" comment. Paths: set/multiplayer/units/ unless named.

What was wrong and what was done:
- F1 / F2: 147 soldier types and 4 vehicles on buyable cards had no name line. Names added in
  localization/desc/mod/human/<side>.inc (vehicles: entity / hero entity parts), wording from the same role on the
  same side, every word capitalised. Guessed wording is tagged [I] (table at the end).
- F3: 4 misspelt soldier roster names corrected in soldiers.set (eng_elite_tankman -> elite_tankman,
  jap_elite_vehicle_supporter -> elite_vehicle_supporter, axm_rom_vet_tankman2_single ->
  axm_rom_vet_tankcommander_single, axm_hun_tankmancommander_single -> axm_hun_tankcommander_single); the
  years_soldiers.set copy of mp/eng/elite_tankman commented out (same macro, figures unchanged). 6 soldier entries
  added in soldiers.set; ger/flamer and ger_ss/vehicle_supporter written into units_44-45.set (that list does not
  read years_soldiers.set).
- F4: 10 vehicle set-up entries added with the figures of a twin (vehicles_x.set 6, rus/vehicles_43.set 2,
  rus/vehicles_44-45.set 1, ger/vehicles_44.set and ger/vehicles_45.set 1 each).
- F5: capitals fixed so card CP and score totals find the members (the engine compares exactly): Botond
  (axis_minor/squads.set:21), Resita (axis_minor/vehicles.set:154), axm_ita_tankCommander (axis_minor/vehicles.set
  74, 76, 79, 81), ger_pzgren_mg42Assist (ger/squads_44.set:223). No file rename needed.

Figures added (sc = score, cw = capture weight, cp = command points):

| unit                                | figure                       | twin                                  |
|-------------------------------------|------------------------------|---------------------------------------|
| fiat35                              | sc 100 cw 0 cp 8             | fiat626_inf [I]                       |
| guzzi-sa500                         | sc 105 cw 0 cp 2             | r12 (1944) [I]                        |
| k50_tractor                         | sc 100 cw 0 cp 3             | ss-ki [I]                             |
| gmc_inf                             | sc 50 cw 0 cp 0              | gmc                                   |
| pak40                               | sc 400 cw 2 cp 10            | np_pak40                              |
| type4_200mm_elite                   | sc 600 cw 0 cp 15            | type4_200mm                           |
| m3 (rus 44-45, 45)                  | sc 200 cw 0 cp 0             | m3 card rus/vehicles_43               |
| m3_rus_single (43)                  | sc 184 cw 0 cp 5             | m3_rus_single card rus/vehicles_44-45 |
| t34m_single (43)                    | sc 300 cw 0 cp 5             | t34m_single card rus/vehicles_44-45   |
| sdkfz251_1 (44-45, 45)              | sc 150 cw 0 cp 0             | sdkfz251_1 card ger/vehicles_43       |
| mp/rus_guard/elite_tankman          | macro tankman cw 1 cp 0 sc 0 | guard_elite_tankman                   |
| mp/rus_guard/elite_tankman2         | macro tankman cw 1 cp 0 sc 0 | guard_elite_tankcommander             |
| mp/usa/elite_tankman                | macro tankman cw 1 cp 0 sc 0 | other sides elite tankman [I]         |
| mp/usa/elite_tankman2               | macro tankman cw 1 cp 0 sc 0 | other sides elite commander [I]       |
| mp/rus/rus_tankman2_single          | macro level_197              | rus_tankman_single                    |
| mp/jap/elite_ig1h                   | macro level_55               | elite_ig1h_ammo / _asst               |
| mp/ger/flamer (44-45)               | cp 1.0 score 1.00 cw 1.0     | its own years_soldiers entry          |
| mp/ger_ss/vehicle_supporter (44-45) | cp 0.50 score 2.00 cw 0.25   | its own years_soldiers entry          |

What it does to play [T]: cards that bring these vehicles and men now add their score, capture weight and command
points to the card totals and the player's counts (before, a unit with no set-up entry, or a name with the wrong
case, added nothing). The buy panel and the unit show a name text in place of a raw key for 151 more units. Card
prices are not changed.

Proof: the record names no recheck script. Each added F4 line names its twin and where it is; orig\ holds the files
as they were. Nothing was run in the game.

Needs a game run [T]: one card per side shows the new soldier and vehicle names; card CP / score totals for the F5
cards (Motorized_Hungarian_Rifles, static_defence_hero, m1139 / m7518 sequences, stormtrooper6) count every member.

Open questions: the [I] twins (fiat35, guzzi-sa500, k50_tractor, usa elite tankman / commander) and the [I] name
wordings are guesses; owner to confirm or replace.

Added names (key, the name text as it now stands in the file, the key the wording came from; [I] = guessed). The
letters ae oe ue ss stand for the umlauts and sharp s; the game files hold the real letters (UTF-8). A hyphenated
second word is capitalised in the file (MG-Schuetze, KeiKikanju-Te) since the names case pass of the same day.

| #   | key                                         | name text (file)                                                  | wording from                  | tag |
|-----|---------------------------------------------|-------------------------------------------------------------------|-------------------------------|-----|
| 1   | axis_minor/axm_rom_vet_tankcommander_single | Comandant De Tanc [Veteran]                                       | axm_rom_tankcommander         | [I] |
| 2   | eng/eng_paratroopr_em2                      | Paratrooper                                                       | eng_paratrooper_carbine       | -   |
| 3   | eng/para                                    | Paratrooper                                                       | eng_paratrooper_smg           | -   |
| 4   | eng/para_2ic                                | Paratrooper Section 2IC [Cpl]                                     | eng_paratrooper_sic           | -   |
| 5   | eng/para_cpl                                | Paratrooper Section Leader [Sgt]                                  | eng_paratrooper_cpl_smg       | -   |
| 6   | eng/para_mortar                             | Paratrooper 2-inch Mortarman                                      | eng_paratrooper_lightmortar   | -   |
| 7   | eng/para2                                   | Paratrooper Bren Gunner                                           | eng_paratrooper_bren          | -   |
| 8   | eng/para4                                   | Paratrooper                                                       | eng_paratrooper_carbine       | -   |
| 9   | eng/elite_40                                | Commando                                                          | eng_commando_silencesmg       | -   |
| 10  | eng/elite_cpl                               | Commando Section Leader [Cpl]                                     | eng_commando_cpl_smg          | -   |
| 11  | eng/elite2_40                               | Commando                                                          | eng_commando_silence_carbine  | -   |
| 12  | eng/mgun_scot                               | Scottish Highlander Bren Gunner                                   | eng_mgun_scot                 | -   |
| 13  | eng/rifle_scot                              | Scottish Highlander                                               | eng_rifle_scot                | -   |
| 14  | eng/squadleader_can                         | Canadian Section Leader [Cpl]                                     | eng_squadleader_can           | -   |
| 15  | eng/squadleader_scot                        | Scottish Highlander Section Leader [Cpl]                          | eng_squadleader_scot          | -   |
| 16  | eng/sturmovik_cpl                           | SAS Section Leader [Sgt]                                          | eng_sas_cpl                   | -   |
| 17  | ger_ss/grenadier_mg                         | SS-Grenadier MG-Schuetze                                          | ss_grenadier_mg               | -   |
| 18  | ger_ss/grenadier_mg_asst                    | SS-Grenadier MG Asst.                                             | ss_grenadier_mg_asst          | -   |
| 19  | ger_ss/grenadier_pzfst                      | SS-Grenadier                                                      | ss_grenadier_pzfst            | -   |
| 20  | ger_ss/grenadier_rifle_grenadier            | SS-Grenadier Gewehrgranat-Schuetze                                | ss_grenadier_rifle_grenadier3 | -   |
| 21  | ger_ss/grenadier_sa                         | SS-Grenadier                                                      | ss_grenadier_sa               | -   |
| 22  | ger_ss/grenadier_sl                         | SS-Grenadier Gruppenfuehrer [Unterscharfuehrer]                   | ss_grenadier_sl               | -   |
| 23  | ger_ss/grenadier_stg                        | SS-Grenadier                                                      | ss_grenadier_stg              | -   |
| 24  | ger_ss/sniper2                              | SS-Scharfschuetze [Veteran]                                       | sniper2_early                 | -   |
| 25  | ger_ss/ap_miner                             | SS-Pionier (AP Mines)                                             | ss_ap_miner                   | -   |
| 26  | ger_ss/at_miner                             | SS-Pionier (AT Mines)                                             | ss_at_miner                   | -   |
| 27  | ger_ss/at_rifle                             | SS-Panzerbuechse Schuetze                                         | ss_at_rifle                   | -   |
| 28  | ger_ss/at_rifle2                            | SS-Panzerbuechse Schuetze Asst.                                   | ss_at_rifleassist             | -   |
| 29  | ger_ss/bazooker                             | SS-Panzerschreck Schuetze                                         | ss_panzershreck               | -   |
| 30  | ger_ss/bazooker2                            | SS-Panzerschreck Schuetze Asst.                                   | ss_panzershreckassist         | -   |
| 31  | ger_ss/flamer                               | SS-Flammenwerfer Schuetze                                         | ss_flamer                     | -   |
| 32  | ger_ss/flamer2                              | SS-Flammenwerfer Schuetze Asst.                                   | ss_flamerassist               | -   |
| 33  | ger_ss/gebirgs_mg                           | SS-Gebirgsjaeger MG-Schuetze 'Prinz Eugen'                        | ss_gebirgs_mg                 | -   |
| 34  | ger_ss/gebirgs_mg_asst                      | SS-Gebirgsjaeger MG Asst. 'Prinz Eugen'                           | ss_gebirgs_mg_asst            | -   |
| 35  | ger_ss/gebirgs_rifle                        | SS-Gebirgsjaeger 'Prinz Eugen'                                    | ss_gebirgs_rifle              | -   |
| 36  | ger_ss/gebirgs_sl                           | SS-Gebirgsjaeger Gruppenfuehrer 'Prinz Eugen' [Unterscharfuehrer] | ss_gebirgs_sl                 | -   |
| 37  | ger_ss/gebirgs_sl_asst                      | SS-Gebirgsjaeger SL Asst. 'Prinz Eugen' [Rottenfuehrer]           | ss_gebirgs_sl_asst            | -   |
| 38  | ger_ss/gebirgs_smg                          | SS-Gebirgsjaeger 'Prinz Eugen'                                    | ss_gebirgs_smg                | -   |
| 39  | ger_ss/grenadier_mg_39                      | SS-Grenadier MG-Schuetze                                          | ss_grenadier_mg_39            | -   |
| 40  | ger_ss/grenadier_rifle                      | SS-Grenadier                                                      | ss_grenadier_rifle            | -   |
| 41  | ger_ss/grenadier_smg                        | SS-Grenadier                                                      | ss_grenadier_smg              | -   |
| 42  | ger_ss/lssah_pzgren_at                      | SS-Panzergrenadier Panzerschreck Schuetze 'LSSAH'                 | ss_lssah_pzgren_at            | -   |
| 43  | ger_ss/lssah_pzgren_at2                     | SS-Panzergrenadier Panzerschreck Schuetze Asst. 'LSSAH'           | ss_lssah_pzgren_at2           | -   |
| 44  | ger_ss/lssah_pzgren_mg                      | SS-Panzergrenadier MG-Schuetze 'LSSAH'                            | ss_lssah_pzgren_mg            | -   |
| 45  | ger_ss/lssah_pzgren_mg_39                   | SS-Panzergrenadier MG-Schuetze 'LSSAH'                            | ss_lssah_pzgren_mg_39         | -   |
| 46  | ger_ss/lssah_pzgren_mg_asst                 | SS-Panzergrenadier MG Asst. 'LSSAH'                               | ss_lssah_pzgren_mg_asst       | -   |
| 47  | ger_ss/lssah_pzgren_sl_asst_sa              | SS-Panzergrenadier SL Asst. 'LSSAH' [Rottenfuehrer]               | ss_lssah_pzgren_sl_asst_sa    | -   |
| 48  | ger_ss/oficer                               | Hauptsturmfuehrer                                                 | ss_officer                    | -   |
| 49  | ger_ss/pzgren_mg                            | SS-Panzergrenadier MG-Schuetze                                    | ss_pzgren_mg                  | -   |
| 50  | ger_ss/pzgren_mg_asst                       | SS-Panzergrenadier MG Asst.                                       | ss_pzgren_mg_asst             | -   |
| 51  | ger_ss/saper                                | SS-Pionier                                                        | ss_saper                      | -   |
| 52  | ger_ss/sniper                               | SS-Scharfschuetze                                                 | ss_sniper_mauser              | -   |
| 53  | ger_ss/sniper3                              | SS-Scharfschuetze                                                 | ss_g43scope_sniper            | -   |
| 54  | ger_ss/ssvt_mg                              | Waffen-SS MG-Schuetze 'SS-VT'                                     | ss_ssvt_mg                    | -   |
| 55  | ger_ss/ssvt_mg_asst                         | Waffen-SS MG Asst. 'SS-VT'                                        | ss_ssvt_mg_asst               | -   |
| 56  | ger_ss/ssvt_rifle                           | Waffen-SS Schuetze 'SS-VT'                                        | ss_ssvt_rifle                 | -   |
| 57  | ger_ss/ssvt_sl                              | Waffen-SS Gruppenfuehrer 'SS-VT'                                  | ss_ssvt_sl                    | -   |
| 58  | ger_ss/ssvt_sl_asst                         | Waffen-SS SL Asst. 'SS-VT'                                        | ss_ssvt_sl_asst               | -   |
| 59  | ger_ss/tk_pzgren_mg                         | SS-Panzergrenadier MG-Schuetze 'Totenkopf'                        | ss_tk_pzgren_mg               | -   |
| 60  | ger_ss/tk_pzgren_mg_39                      | SS-Panzergrenadier MG-Schuetze 'Totenkopf'                        | ss_tk_pzgren_mg_39            | -   |
| 61  | ger_ss/tk_pzgren_mg_asst                    | SS-Panzergrenadier MG Asst. 'Totenkopf'                           | ss_tk_pzgren_mg_asst          | -   |
| 62  | ger_ss/tk_pzgren_rifle                      | SS-Panzergrenadier 'Totenkopf'                                    | ss_tk_pzgren_rifle            | -   |
| 63  | ger_ss/tk_pzgren_sa                         | SS-Panzergrenadier 'Totenkopf'                                    | ss_tk_pzgren_sa               | -   |
| 64  | ger_ss/tk_pzgren_sl                         | SS-Panzergrenadier Gruppenfuehrer 'Totenkopf' [Unterscharfuehrer] | ss_tk_pzgren_sl               | -   |
| 65  | ger_ss/tk_pzgren_sl_asst                    | SS-Panzergrenadier SL Asst. 'Totenkopf' [Rottenfuehrer]           | ss_tk_pzgren_sl_asst          | -   |
| 66  | ger/ger_pzgren_mg34assist                   | Panzergrenadier MG Asst.                                          | ger_pzgren_mg42assist         | [I] |
| 67  | ger/fallschirm_fg_43                        | Fallschirmjaeger                                                  | ger_fallschirm_fg_43          | -   |
| 68  | ger/fallschirm_grenadier                    | Fallschirmjaeger Gewehrgranat-Schuetze                            | ger_fallschirm_grenadier      | -   |
| 69  | ger/fallschirm_mg                           | Fallschirmjaeger MG-Schuetze                                      | ger_fallschirm_mg             | -   |
| 70  | ger/fallschirm_mg_39                        | Fallschirmjaeger MG-Schuetze                                      | ger_fallschirm_mg_39          | -   |
| 71  | ger/fallschirm_mg_asst                      | Fallschirmjaeger MG Asst.                                         | ger_fallschirm_mg_asst        | -   |
| 72  | ger/fallschirm_mg_asst_39                   | Fallschirmjaeger MG Asst.                                         | ger_fallschirm_mg_asst_39     | -   |
| 73  | ger/fallschirm_rifle                        | Fallschirmjaeger                                                  | ger_fallschirm_rifle          | -   |
| 74  | ger/fallschirm_sl_asst_smg                  | Fallschirmjaeger SL Asst. [Obergefreiter]                         | fallschirm_sl_asst_fg_42      | -   |
| 75  | ger/fallschirm_sniper                       | Fallschirmjaeger Scharfschuetze                                   | ger_fallschirm_sniper         | -   |
| 76  | ger/fusilier_mg                             | Fusilier MG-Schuetze                                              | ger_fusilier_mg               | -   |
| 77  | ger/fusilier_mg_asst                        | Fusilier MG Asst.                                                 | ger_fusilier_mg_asst          | -   |
| 78  | ger/fusilier_sa                             | Fusilier                                                          | ger_fusilier_sa               | -   |
| 79  | ger/fusilier_sl                             | Fusilier Gruppenfuehrer [Unteroffizier]                           | ger_fusilier_sl               | -   |
| 80  | ger/fusilier_sl_asst                        | Fusilier SL Asst. [Obergefreiter]                                 | ger_fusilier_sl_asst          | -   |
| 81  | ger/gd_pzgren_mg                            | Panzergrenadier MG-Schuetze 'Grossdeutschland'                    | ger_gd_pzgren_mg              | -   |
| 82  | ger/gd_pzgren_mg_asst                       | Panzergrenadier MG Asst. 'Grossdeutschland'                       | ger_gd_pzgren_mg_asst         | -   |
| 83  | ger/gd_pzgren_sa_scope                      | Panzergrenadier Scharfschuetze 'Grossdeutschland'                 | ger_gd_pzgren_sa_scope        | -   |
| 84  | ger/gebirgsjager_mg                         | Gebirgsjaeger MG-Schuetze                                         | ger_gebirgsjager_mg           | -   |
| 85  | ger/gebirgsjager_mg_asst                    | Gebirgsjaeger MG Asst.                                            | ger_gebirgsjager_mg_asst      | -   |
| 86  | ger/gebirgsjager_smg                        | Gebirgsjaeger                                                     | ger_gebirgsjager_smg          | -   |
| 87  | ger/grenadier_mg                            | Grenadier MG-Schuetze [Oberschuetze]                              | ger_grenadier_mg              | -   |
| 88  | ger/grenadier_mg_39                         | Grenadier MG-Schuetze [Oberschuetze]                              | ger_grenadier_mg_39           | -   |
| 89  | ger/grenadier_mg_asst                       | Grenadier MG Asst.                                                | ger_grenadier_mg_asst         | -   |
| 90  | ger/grenadier_rifle                         | Grenadier                                                         | ger_grenadier_rifle_44        | -   |
| 91  | ger/grenadier_rifle_grenadier               | Grenadier Gewehrgranat-Schuetze                                   | ger_grenadier_rifle_grenadier | -   |
| 92  | ger/grenadier_sa                            | Grenadier                                                         | ger_grenadier_sa_44           | -   |
| 93  | ger/grenadier_smg                           | Grenadier                                                         | ger_grenadier_smg             | -   |
| 94  | ger/jager_mg                                | Jaeger MG-Schuetze                                                | ger_jager_mg                  | -   |
| 95  | ger/jager_mg_asst                           | Jaeger MG Asst.                                                   | ger_jager_mg_asst             | -   |
| 96  | ger/jager_sa                                | Jaeger                                                            | ger_jager_sa                  | -   |
| 97  | ger/jager_smg                               | Jaeger                                                            | ger_jager_smg                 | -   |
| 98  | ger/radioman_mortar                         | Funker                                                            | ger_radioman_mortar           | -   |
| 99  | ger/sniper3                                 | Scharfschuetze                                                    | ger_sniper_g43                | -   |
| 100 | ger/sturmovik_sl_asst                       | Panzergrenadier SL Asst. [Obergefreiter]                          | ger_pzgren2ic                 | [I] |
| 101 | ger/sturmovik6_39                           | Panzergrenadier MG-Schuetze                                       | ger_pzgren_mg34               | -   |
| 102 | jap/jap_snlf_mg_type99                      | Yokosuka SNLF Kutei KeiKikanju-Te                                 | jap_snlf_mg                   | -   |
| 103 | jap/light_mortar_asst                       | Tekidanto-Te Asst.                                                | jap_light_mortar              | [I] |
| 104 | jap/mgun_ammo                               | Hohei Ammo                                                        | mgun2_ammo                    | [I] |
| 105 | jap/charger_rifle                           | Kirikomi Tai                                                      | jap_charger_rifle             | -   |
| 106 | jap/charger_smg                             | Kirikomi Tai                                                      | jap_charger_smg_type100       | -   |
| 107 | jap/elite_ig1                               | Konoe Shidan                                                      | jap_kanoeshidan_type99rifle   | -   |
| 108 | jap/elite_ig1b                              | Konoe Shidan                                                      | jap_kanoeshidan_type38rifle   | -   |
| 109 | jap/elite_ig2                               | Konoe Shidan KeiKikanju-Te                                        | jap_kanoeshidan_mg            | -   |
| 110 | jap/elite_ig4                               | Konoe Shidan                                                      | jap_kanoeshidan_at            | -   |
| 111 | jap/elite_takasago_lmg                      | Takasago Giyutai KeiKikanju-Te                                    | jap_elite_takasago_lmg        | -   |
| 112 | jap/elite_takasago_rifle                    | Takasago Giyutai                                                  | jap_elite_takasago_rifle      | -   |
| 113 | jap/elite_takasago_rifle2                   | Takasago Giyutai                                                  | jap_elite_takasago_rifle2     | -   |
| 114 | jap/light_mortar                            | Tekidanto-Te                                                      | jap_light_mortar              | -   |
| 115 | jap/mgun2                                   | Hohei KeiKikanju-Te                                               | jap_mgun2                     | -   |
| 116 | jap/mgun3                                   | Hohei KeiKikanju-Te                                               | jap_mgun3                     | -   |
| 117 | jap/rifle2b                                 | Totsugeki Hohei                                                   | jap_rifle2b                   | -   |
| 118 | jap/rifleb                                  | Hohei                                                             | jap_rifleb                    | -   |
| 119 | jap/smg3                                    | Hohei                                                             | jap_smg3                      | -   |
| 120 | jap/sniper2                                 | Senbatsu Shashu                                                   | jap_sniper_type97             | -   |
| 121 | rus/elite_40                                | Morskaya Pekhota                                                  | rus_marine_rifle              | -   |
| 122 | rus/elite_mg_asst                           | Morskaya Pekhota Pulemetchik Asst.                                | rus_marine_mgassist           | -   |
| 123 | rus/elite2_40                               | Morskaya Pekhota                                                  | rus_marine_svt                | -   |
| 124 | rus/home_guard_mg                           | Partisan                                                          | rus_partisan_mg               | -   |
| 125 | rus/home_guard3                             | Partisan                                                          | rus_partisan_smg              | -   |
| 126 | rus/radioman_mortar                         | Radist                                                            | rus_radioman_mortar           | -   |
| 127 | rus/rifle_sa                                | Strelok                                                           | rus_rifle_sa                  | -   |
| 128 | rus/sniper3                                 | Snayper                                                           | rus_sniper_svtscoped          | -   |
| 129 | usa/devil_brigade_demo                      | Devil's Brigade Demolitions                                       | usa_devil_brigade_demo        | -   |
| 130 | usa/devil_brigade_grenadier                 | Devil's Brigade Grenadier                                         | usa_devil_brigade_grenadier   | -   |
| 131 | usa/devil_brigade_mg                        | Devil's Brigade Automatic Rifleman                                | usa_devil_brigade_mg          | -   |
| 132 | usa/devil_brigade_radio                     | Devil's Brigade Radio Operator                                    | usa_devil_brigade_radio       | -   |
| 133 | usa/devil_brigade_rifle                     | Devil's Brigade                                                   | usa_devil_brigade_rifle       | -   |
| 134 | usa/devil_brigade_sl                        | Devil's Brigade Squad Leader [SSgt]                               | usa_devil_brigade_sl          | -   |
| 135 | usa/elite_sgt                               | Airborne Squad Leader [SSgt]                                      | usa_elite_sgt                 | -   |
| 136 | usa/elite3b                                 | Airborne Machine Gunner                                           | usa_82ndairborne_mg           | -   |
| 137 | usa/elite4_sgt                              | U.S. Marine Squad Leader [Sgt]                                    | usa_marine_sgt                | -   |
| 138 | usa/eliteb                                  | Airborne                                                          | usa_82ndairborne_rifle        | -   |
| 139 | usa/elitec                                  | Airborne Marksman                                                 | usa_82ndairborne_sniper       | -   |
| 140 | usa/paramarine                              | Paramarine                                                        | usa_paramarine                | -   |
| 141 | usa/paramarine_sgt                          | Paramarine Squad Leader [Sgt]                                     | usa_paramarine_sgt            | -   |
| 142 | usa/paramarine2                             | Paramarine                                                        | usa_paramarine2               | -   |
| 143 | usa/paramarine3                             | Paramarine Automatic Rifleman                                     | usa_paramarine3               | -   |
| 144 | usa/paramarineb                             | Paramarine                                                        | usa_paramarineb               | -   |
| 145 | usa/radioman_mortar                         | Radio Operator                                                    | usa_radioman_mortar           | -   |
| 146 | usa/rifle3                                  | Armored Rifleman                                                  | usa_rifle3                    | -   |
| 147 | usa/sturmovik_sgt                           | Ranger Squad Leader [SSgt]                                        | usa_ranger_sgt                | -   |
| 148 | entity/mg42_lafette_ss                      | MG 42 Lafette                                                     | mg42_lafette                  | -   |
| 149 | entity/mg34_lafette_ger2                    | MG 34 Lafette                                                     | mg34_lafette                  | -   |
| 150 | entity/mg42_lafette_ger2                    | MG 42 Lafette                                                     | mg42_lafette                  | -   |
| 151 | entity/m149_vet                             | Semovente Da 149/40 [Veteran]                                     | m149                          | [I] |

## 0zzb. Blast counter typos A and B fixed; shell shatter only on the main plates (rule R1)

Owner, 2026-11-29: "fix" (blast counter typos A and B, items 1 and 2); "the shatter chance only happens to uncapped,
and only thick plates" (item 3) and "28.1 do R1 for now is fine" (shell shatter rule R1).
Status: loose tree only, not run in the game [T]. Records: E:\arsenal-tmp\wave8\shatter.records.md; scripts and proof
in E:\arsenal-tmp\wave8\shatter\ (originals in orig\).
Changed later the same day: 0zze (W12, wear pool) retires the whole blast counter (blast_safety.inc,
combat_capable_check_blast.inc, damage_counter_blast_add1..10.inc are no longer included), so the two typo fixes below
stay in the files but no longer run; the Armor Fatigue knock-out of hand trace 2 is gone with it. 0zze also adds
armor1 / armor2 to the no-shatter list. 0zzd (W5) removes the armor_spall / turret_armor_spall readers of
"penetrated" (section "penetrated" below) and moves the shatter chain down; line numbers below are those of this job.

Paths under set/interaction_entity/ (S = tank/safeties/).

| file                                  | key           | before                | after                | basis                            |
|---------------------------------------|---------------|-----------------------|----------------------|----------------------------------|
| S damage_counter_blast_add1.inc :9    | row 3 remove  | "1_dam_b 3_dam_b_b"   | "1_dam_b 3_dam_b"    | nothing adds 3_dam_b_b           |
| S damage_counter_blast_add8.inc :23   | double 8 test | "8_2_dam_b"           | "8_dam_b_2"          | blast_safety adds it (12 places) |
| blast total, +1 on a face at 3        | total after   | 4 + stray 3           | 4                    | hand trace 1                     |
| medium tank, 8 + 8 same face          | result        | 80 %, alert           | 16: knocked out      | hand trace 2                     |
| tank.inc damage_process_pierce        | shatter roll  | every pierced volume  | 7 main plate volumes | R1                               |
| shatter on small plates, tracks       | roll          | 0.025-0.15 per plate  | none                 | 69 names + part tag              |
| shatter on engine, gun, other         | roll          | 0.025-0.15 per volume | none                 | R1                               |
| 75 mm uncapped AP via skirt into hull | chance        | 14.4 %                | 7.5 %                | 1 - 0.925^2                      |
| 75 mm uncapped AP via engine deck     | chance        | 7.5 %                 | 0                    | engine not main                  |

Since W12 (0zze, retired header line 1) the two typo lines read :10 in add1 and :24 in add8.

Item 1, typo A [V]: the add1 row for an old total of 3 removed "1_dam_b 3_dam_b_b", a tag no script adds (scan over
the 12 blast files), so 3_dam_b stayed beside the new 4_dam_b. Every row of the ten add files was checked (rows.js):

| file:line                                  | what it names                | kind                                | done                                                                                    |
|--------------------------------------------|------------------------------|-------------------------------------|-----------------------------------------------------------------------------------------|
| damage_counter_blast_add1.inc:9            | remove "3_dam_b_b"           | remove of a tag nothing adds (typo) | fixed (item 1)                                                                          |
| damage_counter_blast_add8.inc:23           | tagged "8_2_dam_b"           | test of a tag nothing adds (typo)   | fixed (item 2)                                                                          |
| damage_counter_blast_add7.inc:20, :21, :57 | 7_dam_b_2                    | test / remove of a tag nothing adds | not changed: add7 is never called (0 calls in blast_safety.inc), the whole file is dead |
| damage_counter_blast_add1..10.inc:1        | remove "0_dam_b"             | remove of a tag nothing adds        | not changed: a reset line, harmless                                                     |
| combat_capable_check_blast.inc:631, :677   | tagged "0_dam_b", "22_dam_b" | test of a tag nothing adds          | listed only; highest total made is 21 (add10 row 11)                                    |

No fortify copy of the blast rows exists and no file outside the 12 blast files uses `_dam_b` [V].

Hand trace 1 (heavy tank, body front at total 3, one 85-class blast) [V by reading; T in the game]:

| step                               | before the fix                                                                                                           | after the fix                                                              |
|------------------------------------|--------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------|
| blast_safety :26-28                | 3_dam_b_body_front -> 3_dam_b                                                                                            | same                                                                       |
| blast_safety :141-142              | + 1_dam_b                                                                                                                | same                                                                       |
| add1 :8-10 (row 3)                 | remove 1_dam_b (3_dam_b_b absent); + 4_dam_b. Tags: 3_dam_b, 4_dam_b                                                     | remove 1_dam_b, 3_dam_b; + 4_dam_b. Tags: 4_dam_b                          |
| combat check                       | 4_dam_b found first -> 4_dam_b_body_front "40%"; 3_dam_b stays, plain                                                    | 4_dam_b -> 4_dam_b_body_front "40%"                                        |
| total, body front                  | 4, plus a stray plain 3_dam_b                                                                                            | 4                                                                          |
| next +1 blast, body front          | 4_dam_b_body_front -> 4_dam_b, + 1_dam_b; add1 meets row 3 first (stray): removes 1_dam_b, adds 4_dam_b again -> stays 4 | row 4: 4 + 1 = 5 ("50%")                                                   |
| next +1 blast, body back (total 0) | + 1_dam_b; add1 row 3 (stray) -> 4_dam_b -> body back "40%" on its first hit                                             | + 1_dam_b; no row (first counted hit, quiet branch) -> body back 1 ("10%") |
| next +6 blast, any face (add6)     | row 3 (stray) takes it: 6 + 3 = 9 on that face, the stray is used up                                                     | that face's own total + 6                                                  |

Item 2, typo B [V]: the whole system spells the double tags N_dam_b_2; blast_safety.inc adds 8_dam_b_2 at 12 places
(:303, :360, :921, :978, :1330, :1387, :1948, :2005, :2357, :2414, :2975, :3032), add8 tests it at :57 (tail) and
removes it at :24; nothing adds 8_2_dam_b. One word changed on add8 :23; the tail row :57 can no longer be reached
for this case (left as is, harmless).

Hand trace 2 (medium tank, body back at total 8, one 122-class blast) [V by reading; T in the game]:

| step                  | before the fix                                                                                             | after the fix                                                                                   |
|-----------------------|------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------|
| blast_safety :222-224 | 8_dam_b_body_back -> 8_dam_b                                                                               | same                                                                                            |
| blast_safety :299-303 | 8_dam_b present -> + 8_dam_b_2                                                                             | same                                                                                            |
| add8 :23              | tests 8_2_dam_b: no                                                                                        | tests 8_dam_b_2: yes -> remove 8_dam_b 8_dam_b_2, + 16_dam_b                                    |
| add8 tail :57         | 8_dam_b_2 -> dam_no_row: "Damage Counter: No Row For This Total" and ROBZ-ALERT robz_damage_counter_no_row | not reached                                                                                     |
| combat check          | 8_dam_b -> 8_dam_b_body_back "80%"; 8_dam_b_2 stays, stray                                                 | 16_dam_b (:653) -> delay cumulative_damage_blast_to_armor                                       |
| result                | total 8 (should be 16); each later add8 step that finds no row logs the alert again                        | tank.inc:43-: "Knocked Out From Armor Fatigue", select off, repair off, tag destroyed, crew out |

Item 3, shell shatter. How %shell_shatter is handed out [V]: one damage_process_pierce block per round class inside
`{on pierce}` of tank_armoredcar.inc, tank_light.inc, tank_medium.inc, tank_heavy.inc, the same figure per class at
the same line in all four; no entity file passes it. Before this job the roll ran on every pierced volume (one pierce
event per volume passed, game/entity/eBullet.cpp:888-891), before any volume test; capped rounds never roll.

| round class (staff)               | what                                       | chance per roll | line in each class file     |
|-----------------------------------|--------------------------------------------|-----------------|-----------------------------|
| bullet, ptr, 20mm                 | small arms, AT rifles, 20 mm               | 0               | :47, :108, :169             |
| shell_minimum                     | 37-47 mm                                   | 0.15            | :230                        |
| shell_small_no_filler             | 50-57 mm, no HE filler                     | 0.10            | :291                        |
| shell_small_apcr                  | 50-57 mm APCR / HVAP / APDS                | 0               | :352 (not in tank_light)    |
| shell_small                       | 50-57 mm                                   | 0.10            | :413                        |
| shell_medium_no_filler            | 75-76 mm, no HE filler                     | 0.075           | :474                        |
| shell_medium_apcr                 | 75-76 mm APCR                              | 0               | :535                        |
| shell_medium                      | 75-76 mm                                   | 0.075           | :596                        |
| heat_small, heat_medium, heat_big | HEAT                                       | 0               | :657, :904, :1026           |
| shell_big_no_filler               | 85-105 mm, no HE filler                    | 0.025           | :721                        |
| shell_big_apcr                    | 85-105 mm APCR                             | 0               | :782 (tank_light: :782 too) |
| shell_big                         | 85-105 mm                                  | 0.025           | :843                        |
| shell_verybig, shell_maximum      | 122-128, 150-152 mm                        | 0               | :965, :1087                 |
| cumulative_*                      | rifle grenades, Panzerschreck, Panzerfaust | 0               | :1150-:1396                 |

No present rule tied the chance to plate thickness; it falls only with the round class [V]. No condition word reads
the volume thickness, the calibre or the pierce energy; at a pierce `min_energy` tests the hit side index
(eBullet.cpp:818, eIA_If.cpp:390-406). Words that see the hit: volume "t", component "t", material, volume_armored,
volume_bone_level, hit_side, stuff (eIA_If.cpp:189-1161); tag tests are exact (gem/core/eTags.h:177). So "thick" is
carried by volume names and tags.

What was built [V by reading, T in the game]: tank.inc macro damage_process_pierce, inside `{if not stuff "capped"}`:
1. Small plates, no roll (robz_shatter_none): `volume "shield"`, `component "shield"`, and 68 more volume names
   (shield01, shield1-13, shield21, shield31, shield_flamml/r, shield_front/left/right, shieldl1-10, shieldr1-10,
   mgun_shield, mgun_shield1/2, detail1-7, detail2_1/2_2, zip1/2, zipl1-3, zipr1-3, cupola, track, trackleft,
   trackright, trackl, trackr, tracklright): 69 names + the part tag. Small first: a cupola tagged turret and the M7
   shields tagged body still count as small. (The first records said "75 names": a miscount.)
2. Main plates, roll (robz_shatter_roll chance(%shell_shatter)): body, body2, body3, turret, mantlet, mantlet_gun,
   mantled.
3. Final `else` (engine, gun and every other volume): robz_shatter_none, no roll.
robz_shatter_roll = the old roll block unchanged (shell_shattered tag, bullet_detonate, report; else "penetrated" 1,
back to 0 after 0.2 s); robz_shatter_none = that else part alone. No flag name, no new entity tag.

"penetrated" [V by reading]: the later block of damage_process_pierce sets it on every normal pierce anyway; only in
the 0.1 s after an earlier shatter (shell_shattered on) did the roll's else part alone set it. Every no-roll branch
calls robz_shatter_none, so that set is kept; nothing but the shatter roll itself changed.

Example chances, one roll per pierced volume [V by reading]:

| shot                                                                        | original             | after step c              | after R1 |
|-----------------------------------------------------------------------------|----------------------|---------------------------|----------|
| uncapped 75 mm AP through the engine deck into the engine (volume "engine") | 7.5 %                | 7.5 % (engine still main) | 0        |
| same through a 5 mm skirt into the Pz IV H hull side (shield, then body)    | 1 - 0.925^2 = 14.4 % | 7.5 %                     | 7.5 %    |
| 37 mm uncapped AP into the gun barrel (volume "gun")                        | 15 %                 | 15 %                      | 0        |
| 37 mm uncapped AP into the hull front (body)                                | 15 %                 | 15 %                      | 15 %     |

If the engine-deck shot goes on into a body volume, that body volume still rolls (7.5 %).

"Thick" on the main plates, the choices given; owner picked R1 "for now":

| rule                     | thick when                                                  | what it needs                                  | status           |
|--------------------------|-------------------------------------------------------------|------------------------------------------------|------------------|
| R1 main tags only        | body, body2, body3, turret, mantlet, mantlet_gun, mantled   | chain edit only                                | BUILT 2026-11-29 |
| R2 plate >= calibre band | hit face >= floor of the round class (37 / 50 / 75 / 85 mm) | per-face volume tags in each def, tool-written | the later rule   |
| R3 plate >= fixed mm     | hit face >= X mm                                            | one tag per face in each def                   | not picked       |
| R4 fronts only           | hit_side front on body / turret / mantlet                   | chain edit only                                | not picked       |

R1 still rolls on thin hull sides, rear and roofs of the main volumes; that is what R2 is for.

What it does to play [T]: a medium tank that takes a second 122-class blast on the same face is knocked out (16 is
past 10) instead of staying at 80 % with a stray tag and an alert; per-face blast totals add up. (Both no longer
apply since 0zze retired the blast counter.) Uncapped rounds roll shatter only on hull body, turret and mantlet
volumes; skirts, spare tracks, stowage bins, MG shields, cupolas, tracks, engine decks, gun barrels and all other
volumes cost only their millimetres.

Alert: robz_shatter_volume_no_rule (first pass, final `else` of the chain) is WITHDRAWN: never merged into
notes\robz-script-alerts.md, and its macro was removed in the R1 pass. No new alert in this job.

Proof [V]: ialint STATS "102 flag names, 6 able names, 338 handler names" before, after the first pass and after R1,
findings identical with line numbers stripped. tank.inc, add1, add8: i/lf w/crlf, 0 bare LF. Before R1 a diff
against orig\tank.inc showed only this job's hunks.

Needs a game run [T]: blast a medium tank twice on one face with a 122-class HE (expect the knock-out); blast a heavy
tank body front three times with 85-class then once more (expect 4 then 5, no "No Row" line); fire uncapped 37-75 mm
AP at skirts, engine decks and gun barrels (expect no "shell_shatter" report) and at hull fronts (expect it at about
the class chance). The two blast tests no longer apply after 0zze.

Open:
- R2 later: per-face volume tags by calibre band in the vehicle defs (a tool job), then the macro tests hit_side +
  tag per round class.
- New cupola and plate boxes of the armour job: under R1 they get no roll unless tagged body, body2, body3, turret,
  mantlet, mantlet_gun or mantled; if so, add their names to the small-plate list (0zze added armor1 / armor2).
- damage_counter_blast_add7.inc is never called; combat_capable_check_blast.inc tests 0_dam_b and 22_dam_b that
  nothing adds. Listed, not changed.

## 0zza. Japanese HE rifle grenade: Type 99 grenade from the Type 100 discharger

Owner (2026-11-29): "use mace as reference".
Status: loose tree only, not run in the game. Records: E:\arsenal-tmp\wave8\jgrenade.records.md; scripts, MACE
extracts and undo copies in E:\arsenal-tmp\wave8\jgrenade\ (mace\, undo\, undo\held\). Paths under
resource/set/stuff/ unless given. MACE (GoH Workshop 2905667604) is reference only; nothing copied.

| file                              | key              | before  | after                           | basis                                       |
|-----------------------------------|------------------|---------|---------------------------------|---------------------------------------------|
| ammo/type99_grenade.fg.ammo       | new file         | -       | mass 0.3, 1.0 @3.3-6.3          | 300 g, 58 g picric; blast of type99.grenade |
| rifle/type99rifle_he              | new file         | -       | range 95, mass 4.7              | real max 95 m (Type 99 rifle); 3.8 + 0.9 kg |
| rifle/type99rifle_he              | speed etc.       | -       | s(75), gravity 2, spreading 9   | HE peers k98_gewehrgranat / garand_grenade  |
| properties/robz/range_scale.rules | grenade          | -       | + type99rifle_he                | tier "rifle grenade" 95                     |
| breed/mp/jap/rifle_grenadier_he   | new file         | -       | Type 99 + 6 HE (fg)             | MACE norm_riflegren; RobZ German peer 6 fg  |
| mp units/jap/squads_42-43.set:16  | riflemans_t96_42 | rifle:4 | rifle:3, + rifle_grenadier_he:1 | squad_5 -> squad_6; size 15, cost 160 kept  |
| mp units/jap/squads_42-43.set:19  | riflemans_42     | rifle:4 | rifle:3, + rifle_grenadier_he:1 | squad_5 -> squad_6; size 15, cost 160 kept  |
| mp units/years_soldiers.set       | roster key       | -       | vet_3 side(jap)                 | as mp/jap/rifle                             |

Real figures and sources:

| figure                        | value                                                          | source                                                      | tag             |
|-------------------------------|----------------------------------------------------------------|-------------------------------------------------------------|-----------------|
| Type 99 grenade mass          | 300 g; about 10 oz (283 g)                                     | Wikipedia "Type 99 grenade"; TM-E 30-480 via lonesentry.com | [V]             |
| Type 99 filler                | 58 g cast picric acid (MACE hand grenade: 60 g TNT)            | Wikipedia; RobZ audit cites Valour GoH 58 g                 | [V]             |
| Type 99 grenade year          | 1939                                                           | Wikipedia                                                   | [V]             |
| Type 100 discharger           | 1939 (Wikipedia), "Model 100 (1940)" (bulletin)                | Wikipedia; Intelligence Bulletin Dec 1944, lonesentry.com   | [V]             |
| Type 100 range, Type 99 rifle | 104 yd = 95 m at 40 deg; max 95 m (Type 38 rifle 82 yd / 75 m) | Intelligence Bulletin; quartermastersection.com             | [V]             |
| Type 100 effective range      | about 100 yd (91 m)                                            | Wikipedia                                                   | [V]             |
| Type 100 launcher mass        | 0.9 kg                                                         | quartermastersection.com                                    | [V, one source] |
| muzzle velocity               | not found                                                      | -                                                           | -               |

RobZ values and basis:

| key            | value                                                           | basis                                                                                                                                                         |
|----------------|-----------------------------------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------|
| ammo mass      | 0.3                                                             | real 300 g [V]                                                                                                                                                |
| blast          | 1.0 @3.3-6.3                                                    | frag rifle grenades copy the hand grenade they are built on (notes/robz-filler-audit-grenades.md): grenade/01 grenade_ap/type99.grenade 1.0 @3.3-6.3 [V rule] |
| fragments      | metal 0.242 kg                                                  | 0.300 - 0.058; under the 0.5 kg ring floor, no ring, as k98_grenade.fg 0.209 [V rule]; no fragment block (none of the peers has one)                          |
| ammo form      | pattern riflegrenade_ammo, tag "fg grenade", inventory 20 / 2x1 | as both HE peers                                                                                                                                              |
| ammo look      | em_mk3_ammo                                                     | reused, as m1garand_grenade.fg [I]                                                                                                                            |
| type name      | fg                                                              | RobZ HE type of the peers                                                                                                                                     |
| weapon range   | 95 95                                                           | real max 95 m x 1; group "grenade" tier "rifle grenade" 95; not above the real range [V figures, I scale]                                                     |
| weapon mass    | 4.7                                                             | Type 99 rifle 3.8 + Type 100 0.9 [I]                                                                                                                          |
| speed, gravity | s(75), gravity 2                                                | as both HE peers; no real MV found, gravity not touched [I]                                                                                                   |
| spreading      | 9                                                               | garand_grenade HE (k98 10, type99rifle_at 5.5) [I]                                                                                                            |
| inventory      | 5x2, gun_back, fsm smg, weight 10                               | as type99rifle_at                                                                                                                                             |
| look           | type99rifle_g                                                   | reused Type 99 rifle with the Type 2 cup; no Type 100 model in the mod [I]                                                                                    |
| calibre        | 50                                                              | as all three peers                                                                                                                                            |

Basis, carriers: MACE's regular rifle squad (squad_rifle_improved_late_con, squad_rifle_late2_off) carries one HE
rifle grenadier (norm_riflegren:1); its HEAT Type 2 grenadiers are separate AT men [V]. MACE has three HE rifle
grenades (Type 99, Type 91, Type 3) on one shared template ({mass 0.58}, blast 1.25 @0.85-8.5) [I]; only the Type 99
from the Type 100 discharger (the regular-army choice, the item in the audit row) is built. Years: Type 99 1939,
Type 100 1939/1940, so every RobZ card year 41-45 fits [V]; RobZ Japanese squad cards start at 42 (tags 42 43).
The new breed carries 6 HE rounds (RobZ German rifle grenadier peer), not MACE's 15 [I]. The 1942-43 breeds are keyed
in years_soldiers.set with ("vet_N" side(jap)), so the new roster key went there (after mp/jap/rifle2b).
Other new lines: desc rifle.inc {"type99rifle_he" "Type 99 Arisaka w/ Type 100 Grenade Discharger"}, ammo.inc
{"type99_grenade fg" "Type 99 Grenade (HE)"}, human/jap.inc {"rifle_grenadier_he" ...Hohei}; the mod has English
desc parts only.

What it does to play [T]: the two 1942-43 Japanese rifle squads get one HE rifle grenadier in place of a rifleman,
with the Type 99 hand grenade's blast out to 95 m. Squad size and cost unchanged. The 1944-45 squads keep the
Type 2 HEAT grenadier.

Proof (static):
- Price: pricecalc members 163.17 / cost 163 for both cards, the price lines already there (lines 15 and 18);
  card cost 160 kept. The tool prices rifle_grenadier_he as a rifleman (type99rifle, mp 9.05) [V tool, I model].
- rangescale check: type99rifle_he grenade ok 95/95, diff 0; totals ok 470, exception 32, off 4 (unchanged), noreal
  98 [V]. Tools seed tools/rangescale/rules/robz.seed.inc has type99rifle_he; rangescale test 137 passed, 0 failed.
- sdlx strict read: type99_grenade.fg.ammo 0 errors; type99rifle_he 2 notes for undefined macros "speed" /
  "accuracy_boost" without the .presets defines, as the peer k98_gewehrgranat [V]. Breed strict parse: 8 notes, the
  same 8 as jap_rifle_grenadier. Both cards squad_6, slots 1-6, size 15, every member breed file exists.
- Name clash: no "type99_grenade" or "type99rifle_he" in the mod tree or vanilla gamelogic.pak [V].
- git ls-files --eol: new files w/crlf; changed files i/lf w/crlf; 0 bare LF. check.js --fast: 71 findings, none in
  the new or changed files.

Needs a game run [T]: reaching 95 m with speed 75; the reused looks (a dropped grenade box picks up as "ammo
rifle_grenade", a dropped launcher as type99rifle_at).

Left, and why:
- Type 91 and Type 3 rifle grenades and WP rounds not built (one weapon asked).
- Looks reused (em_mk3_ammo, type99rifle_g); an own entity def pair would be the clean fix (no new model rule).
- fillingVisible "type99_grenade fg" follows the HE peers; type99rifle_g has no such bones, so nothing shows [V].
- Card description texts of riflemans_42 / riflemans_t96_42 not updated (not asked).
- pricecalc plan's own pending rewrites (squads_42-43.set 6 lines, years_soldiers.set 329 define rows) not applied.

Open questions for the owner:
- 1944-45 rifle squads: keep the Type 2 HEAT grenadier, or swap to the HE man as MACE does?
- Range 95 (real max at scale 1) or 75, to match the Japanese HEAT launcher on the same rifle (group says 95,
  RS_OFF) [I]?

## 0zz. Blast values after the corrected fillers; Japanese 37 mm one ring; three fillers from the mods

Owner (2026-11-29, fragment inputs 21.1 to 21.3): "yes" / "one ring" / "take the mods".
Status: loose tree only, not run in the game. Records: E:\arsenal-tmp\wave8\fraginputs.records.md; scripts, logs and
originals in E:\arsenal-tmp\wave8\fraginputs\ (apply.js, seed.js, orig\). Follows 0zk ("Fragment inputs (wave 6)":
the five values left for a later pass are set here) and 0zf (the lines). Paths under resource/set/stuff/.
Rule: 0zf lines, value = tier line of the real filler kg, 0.1 steps: fg_minimum_low 1.59 + 5.34 x kg, fg 3.58 +
2.11 x kg, fg_medium 4.64 + 0.79 x kg (also the _v2 / _v3 mortars), fg_heavy 3.31 + 1.72 x kg; 1.06-2.03 kg gap
along 5.7-6.2 (0zf L6, L7). Small inline mortar blocks (0zf L11): areas of the 82 mm O-832 (0.41 kg, fg_minimum 2.9:
1.2@3.95-7.11, 0.1@8.69) x cube root (kg / 0.41). No macro was changed.

| file                                  | key            | before         | after              | basis                 |
|---------------------------------------|----------------|----------------|--------------------|-----------------------|
| shell/bullet120.jap.fg                | fg_medium      | 7.3            | 6.7                | 2.64 kg, MACE         |
| shell/bullet150.jap.fg                | fg_heavy       | 11.9           | 14.2               | 6.35 kg, MACE; shared |
| shell/bullet37.jap.fg                 | fg_minimum_low | 1.8            | 1.9                | 0.058 kg, MACE he2    |
| reactive/5cm_grenade.fg               | layers         | 1.0@3-6        | 1.2@2.8-5, 0.1@6.1 | 0.141 kg [H]; L11     |
| reactive/mortar120/mortar120.rus.hefg | fg_minimum     | 4.0            | 6.8                | 2.789 kg, GoH         |
| shell/bullet105.japl.fg               | fg_medium      | 6.5            | 6.6                | 2.52 kg, MACE         |
| reactive/mortar90/mortar90.fg         | fg_v3          | 5.7            | 5.9                | 1.5 kg, MACE; gap     |
| reactive/mortar150.fg                 | fg_medium_v2   | 7.9            | 10.2               | 7.0 kg, MACE          |
| shell/bullet120/150.jap.fg            | {mass} note    | proj 20.4/36.3 | proj 13/31.3       | mass kept             |

Per round (fillers, metal, arithmetic, soldier kill radius of the frag ring [I]):

| round                                          | owner item | filler old -> new (kg)         | source                                                           | metal kg | arithmetic                                      | kill radius m (fit)                |
|------------------------------------------------|------------|--------------------------------|------------------------------------------------------------------|----------|-------------------------------------------------|------------------------------------|
| bullet120.jap.fg (12 cm short gun HE)          | 21.1       | 3.83 -> 2.64                   | MACE shell/bulletjap_120_ASS.he:11 weight(13) [V]                | 10.36    | 4.64 + 0.79 x 2.64 = 6.73                       | 11.6 -> 11.0 (11.0)                |
| bullet150.jap.fg (15 cm Type 96 / 38, Type 89) | 21.1       | 5 -> 6.35                      | MACE shell/bulletjap_150_type96.he:11 weight(31.3) [V]           | 24.95    | 3.31 + 1.72 x 6.35 = 14.23                      | 16.0 -> 18.1 (14.8)                |
| bullet37.jap.fg (37 mm Type 94 HE)             | 21.1, 21.2 | 0.1 (seed; mod 0.075) -> 0.058 | MACE shell/bulletjap_37.he2.ammo:13 weight(0.595) [V]            | 0.537    | 1.59 + 5.34 x 0.058 = 1.90                      | 3.27 -> 3.33 (3.1)                 |
| 5cm_grenade.fg (50 mm Model 89, Type 89)       | 21.1       | 0.25 -> 0.141                  | ww2sources JapaneseMortarsAndGrenadeDischargers1944, 0.31 lb [H] | 0.653    | f = 0.7006: 2.77, 4.98, 6.09                    | 4.2 -> 3.9 (4.15; mortar60.us 4.0) |
| mortar120.rus.hefg (120 mm OF-843A)            | 21.1       | 1.58 -> 2.789                  | GoH mortar/mortarrus_120.he.ammo:14 weight(15.8) [V]             | 13.011   | 4.64 + 0.79 x 2.789 = 6.84 (= mortar120.rus.fg) | inner 6.3 -> 8.3, add ring 14      |
| bullet105.japl.fg (105 mm Ho-Ri HE)            | 21.3       | 2.3 -> 2.52                    | MACE shell/bulletjap_105.he.ammo:11 weight(16) [V]               | 13.48    | 4.64 + 0.79 x 2.52 = 6.63                       | 10.8 -> 10.9 (10.9)                |
| mortar90.fg (90 mm Type 94 / 97)               | 21.3       | 1.0 -> 1.5                     | MACE mortar/mortarjap_90.he:14 weight(5.2) [V]                   | 3.7      | gap 5.7 + 0.44 x 0.5 / 0.97 = 5.93              | 7.5 -> 7.7 (9.1)                   |
| mortar150.fg (15 cm Type 97)                   | 21.3       | 4.07 -> 7.0                    | MACE mortar/mortarjap_150.he:14 weight(25.6) [V]                 | 18.6     | 4.64 + 0.79 x 7.0 = 10.17                       | 12.2 -> 14.3 (15.2)                |

Basis:
- Sources: MACE (GoH Workshop 2905667604) resource/gamelogic.pak, read with tools/lib/pak.js [V]. Kill radius
  (player soldier, E > 0.59, frag ring only, core layers ignored) and the fit 7.97 x kg^(1/3) are computed, not seen
  [I].
- Fragment rings (seed only, the system is not built): ring class N-03, metal = projectile - filler; none < 0.5 kg,
  one ring 0.5-2 kg, three rings >= 2 kg. Japanese 37 mm HE metal 0.537 kg (0.595 - 0.058), one ring like its peers
  (owner "one ring"); the other MACE file (bulletjap_37.he:13, filler 0.1) gives 0.495 (none). All other rows keep
  three rings.
- Seed E:\arsenal-tmp\wave1\redesign\rules.tsv (old: E:\arsenal-tmp\wave8\fraginputs\orig\rules.pre-wave8.tsv): the
  8 rows now carry the mod's value_now; filler, filler_tag (GM) and metal changed on the 4 rows of 21.2 and 21.3; old
  values in the reason column ("wave8 2026-11-29 ..."). Ring census (199 rows): none 9, one ring 34, three rings
  132, no figure 24 (before: none 10, one ring 33; the 37 mm moved).
- Before this job the mod values of the 5 rows of 21.1 were built on the pre-wave6 fillers (3.83, 5, 0.075, 0.25,
  1.58 kg) while the seed held the wave6 fillers.

What it does to play [T]: the Japanese 12 cm and the 5 cm grenade blast a little smaller; the Japanese 15 cm gun
and howitzers, the 15 cm mortar and the Soviet OF-843A blast wider; the 105 mm, 90 mm mortar and 37 mm barely change.

Proof (static): apply.js (latin1, exact, every replacement counted 1, CRLF kept; log apply.write.txt); seed.js (log
seed.write.txt). Not run in the game: every blast change is [T].

Open:
- The 15 cm mortar's 7.0 kg sits in the fg_heavy tier by mass (tier 4.9-8.6 kg; line 15.4, kill about 19 m);
  fg_medium_v2 kept, the fg_medium line extended.
- bullet150.jap is shared: the Type 38 / 96 howitzers now carry 14.2 too (0zf L3 held them at 11.9 on 5.0 kg;
  that question is still open).
- mortar120.rus.hefg: the hand ring 1@12-17 (built on 1.58 kg) kept; it is the round's frag ring, which the
  fragment system will replace.
- {mass 22} of the 12 cm round: a 13 kg projectile leaves 9 kg for case and charge; value kept, to be read again.
- Seen, not changed: reactive/mortar120/mortar120.rus.fg.ammo seed value_now 7.7, mod 6.8 (0zf L5 changed the mod;
  the seed row was not updated). The seed's tier and status columns for these 8 rows read "auto" / "gen", not "gap".

## 0zy. QF 3.7-inch rows from Gates of Hell, KwK 30 speed, Nebelwerfer 41 and Ha-To masses, Littlejohn price

Owner (2026-11-29): 9.2 "use gohs"; Set 25 (3.7-inch solid shot from Gates of Hell too) "yes"; 12.1 "yes"; 13.1
"set 1130", crew and reload "Keep"; 13.3 "yes"; 11.1 "match its price to staghound 1".
Status: loose tree only, not run in the game. Records: E:\arsenal-tmp\wave8\gundata.records.md; scripts and
originals in E:\arsenal-tmp\wave8\gundata\. Follows 0zn (3.7-inch rows, AA speeds), 0zg (Nebelwerfer 41, Ha-To
mass) and 0zl (Littlejohn Daimler). Paths under resource/set/stuff/, entity/-vehicle/ or set/multiplayer/units/.

| file                                   | key                        | before             | after               | basis                         |
|----------------------------------------|----------------------------|--------------------|---------------------|-------------------------------|
| gun/93mm_vickers                       | aphe row (SAP)             | 135 117 101 87 77  | 153 136 117 101 87  | GoH SAP Shot Mk.I-V, x 1.0    |
| gun/93mm_vickers                       | damage_215 (AP shot)       | 150 137 123 109 97 | 170 159 143 126 110 | GoH AP Shot Mk.II-V, x 1.0    |
| gun/93mm_vickers                       | projectileDamage           | 150                | 170                 | = new at20 (real 100 m)       |
| gun/20mm_kwk30                         | speed                      | 780                | 800                 | 20x138B AP-T, as 20mm_flak38  |
| cannon/nebelwerfer42/nebelwerfer42.def | mass                       | 800                | 1130                | real empty; crew, reload kept |
| btr/ha-to/ha-to.def                    | mass                       | 24000              | 14300               | real 14.3 t; nothing derived  |
| eng/vehicles_43-44.set :69             | mk2daimler_lj score / cost | 210                | 250                 | = staghound_seq (Staghound I) |
| eng/vehicles_45.set :71                | mk2daimler_lj score / cost | 250                | 300                 | = staghound (Staghound I)     |

QF 3.7-inch, cell placement (both rows from GoH 94mm_qf3_7_aa [V read]):

| cell  | real m | GoH SAP | SAP was | GoH AP shot | shot was (wwiitanks.co.uk I=26, 0 deg) |
|-------|--------|---------|---------|-------------|----------------------------------------|
| at20  | 100    | a 153   | 135     | a 170       | 150                                    |
| at100 | 500    | b 136   | 117     | b 159       | 137                                    |
| at170 | 1000   | c 117   | 101     | c 143       | 123                                    |
| at215 | 1500   | d 101   | 87      | d 126       | 109                                    |
| at250 | 2000   | e 87    | 77      | e 110       | 97                                     |

Basis:
- 3.7-inch: GoH gun/.presets puts a..e at game 30/100/155/205/250 m ("250 = 2 km real, 1/8th ish"); the a..e
  values are real flat-RHA mm at real 100/500/1000/1500/2000 m (0zl) [V numbers, I reading], so GoH mm x 1.0.
  This file puts at20..at250 at real 100..2000 m (its own comment, "as this mod's 76 mm rows"), so the cells go one
  to one. SAP is now below the shot at every range (153 < 170 ... 87 < 110), as in GoH. The {parameters "aphe"}
  comment now names the GoH SAP figure. projectileDamage follows the old comment "real AP shot at 100 m" = at20.
- KwK 30: same 20x138B rounds as 20mm_flak38 (800, real AP-T MV, Wikipedia 2 cm Flak 30/38) [V read]; as that file,
  only ("speed" s(..)), no per-ammo speed, no gravity key. Preset range_zenite 160 kept (rules group aa_autocannon,
  a preset tier). 20mm_kwk38(l55) is {from "20mm_kwk30"} and now also flies at 800.
- Nebelwerfer 41: real empty weight 1130 kg (0zg), taken as is; crew_2_human and rechargeTime 250 (nebel42.weapon)
  kept.
- Ha-To: real 14.3 t, taken as is. The mass feeds the rigid-body mass, the push ratio with the load
  (eChassisVehicle.cpp:648, 1079; 0zg load check), impulse scripts and `min_mass` conditions [V read, T game]. No
  `min_mass` of 1000 or more in the base gamelogic interaction files or the mod's interaction_entity /
  interaction_terrain, so no threshold sits between 14300 and 24000. Load 9 x 170 = 1530 kg is now 10.7 % of the
  mass (was 6.4 %). Nothing in the def (Locomotion, FuelBag, armour, inventory) was derived from 24000 [V read].
- Littlejohn: score and cost set, fore kept. 1943-44 has no plain Staghound I card; the sequence card staghound_seq
  (line 71, vehicle1(staghound), 250) is used [I]. The old trailing comment (cost of mk2daimler_43 +10) was replaced.

What it does to play [T]: the 3.7-inch AA gun hits harder with both rounds (shot +20 mm at 100 m, +13 mm at 2 km);
the KwK 30 / KwK 38 L/55 fly slightly flatter (arc top 56.7 -> 57.4 m); the Nebelwerfer 41 launcher and the Ha-To
weigh their real figures when towed or pushing; the Littlejohn Daimler costs as much as the Staghound I.

Proof (static):
- Range scale check, three runs: ok 469, exception 32, off 4, noreal 98 (tolerance 10 %); only 20mm_kwk30 and
  20mm_kwk38(l55) differ (top 56.7 -> 57.4 m, both ok at 160); 93mm_vickers ok 230; nebel42 noreal as before.
- Price tool (pricecalc calc and fit, robz.rules.inc): both Littlejohn cards rule "hand", info CARD_HAND_PRICED, as
  staghound, staghound_seq and mk2daimler_43.
- git ls-files --eol: all edited files i/lf w/crlf, no bare LF; ha-to.def keeps its 38 cp1251 comment bytes.

Needs a game run [T]: shot and SAP against plates, KwK 30 arc, launcher towing and pushing, Ha-To pushing.

Left, and why:
- Descriptions not changed: localization/desc/mod/weapon/eng/gun.inc:19 (93mm_vickers) and weapon/unlisted.inc:5
  (93mm_vickers_aa) still say "Penetration APCBC - 151 - 115 mm"; new text would be "AP - 170 - 110 mm" (SAP
  153 - 87). localization/desc/mod/entity/eng/v3.inc:31 comment still says "cost 210 ... (250)".
- APDS row 176 163 149 135 120 kept (no source in the file); it is now only 4-10 mm above the shot.
- 3.7-inch unit cards (how_aa, 3.7_towed; vehicles_x.set:171 sc(525)) are hand priced; no price derived.
- If at20 should stand for real 10 m (the Littlejohn form, 0zl), the 100-500 m line back gives 156.8 for the SAP.
- KwK 38 L/55 follows 800 by inheritance; its real MV not checked. Littlejohn fore in 1943-44 (-29.0) differs from
  staghound_seq (-41.0); not touched.

Open questions for the owner:
- projectileDamage 150 -> 170 was derived from the shot row: keep, or only the row?
- Update the 3.7-inch weapon descriptions to the new rows?

## 0zx. Small armour plates: study fixes (List A) and new hit boxes

Owner, 2026-11-29: "if they have a hit box and or armor then they need to be in the split" (study 3.1,
notes/robz-small-plates-study.md); cast formula "4.1 As recommended"; new boxes, as the def comments quote it:
"5.1 if they can stop an he shell or affect pen keep them" (wave 8 comments: "if they can stop an he shell or affect
pen keep them"); new cupola boxes count as turret: "yes"; brummbar spare wheels under "keep the shields".
Coordinator's decisions on List A: 1 the Cromwell track-guard ends stay at 10 and the FIX row is dropped; 2 the Gates
of Hell Cromwell armor1/2 go to List B (built in section 6); 3 the pz3n mantlet stays 30 (the 20 is the spaced add-on
plate, a later new box).
Status: loose tree only, not run in the game [T]. Static proof only (armour tables, ray tests, sheets, ialint).
Records: E:\arsenal-tmp\wave7\listA.records.md (with its follow-up), E:\arsenal-tmp\wave7\boxes.records.md (pilot),
E:\arsenal-tmp\wave8\boxes\ pz3, pz4, light, allied, last (each <name>.records.md). Method of every box pass:
E:\arsenal-tmp\wave7\boxes\METHOD.md. Paths are relative to `resource/entity/-vehicle/` unless named otherwise.

How it is done:
- List A (form a, data only): a volume that has a hit box but no armour entry (reads 0), or whose own {thickness} slot
  differs from the study, gets the Gates of Hell figure in its own slot in the def or body .inc. No volume, model,
  .vol or properties file touched in List A. No FIX row came from a macro argument or an area value.
- New hit boxes (form c): a box added to the .mdl with the edit library (vol.add / vol.addFromMesh) on the part's own
  mesh, plus a {volume "name" {thickness ...}} line in the def; no .vol written (all new volumes are boxes). Each new
  Volume block in the .mdl has a ";" comment line above it; each def block a dated 2026-11-29 comment with the
  owner's words and the Gates of Hell source.
- Spare tracks at half the steel value (Gates of Hell shield_track CastSteel 0.5, study 1.5 and 5.4, settled).
- Cast parts: N x min(1, 0.7866 + 0.0016 x N), one decimal (0zt section 18 part A, F 0.8063). Everything else rolled,
  the Gates of Hell nominal taken as it is.
- Cupola box = area-equal square of the ring (side 0.886 x ring diameter) [I]. New names (cupola, detailN, shieldN,
  zipN) fall in no armour area unless named otherwise, so the volume reads its own slots.

### 1. List A fixes of the small plates study (records: wave7 listA, with its follow-up)

Where the wrong figure came from: "no entry" = the volume has a hit box but no armour entry and matches no area
(reads 0); "own" = the volume's own {thickness} in the def or .inc.

| tank (defs)                        | volume  | slot                   | before | after | source                       |
|------------------------------------|---------|------------------------|--------|-------|------------------------------|
| stug3g, stug3g_vet, stug3g_ace     | detail7 | all 6                  | 0      | 10    | [G] stug3g.ext:11, no entry  |
| stuh42, stuh42_vet                 | detail7 | all 6                  | 0      | 10    | [G] stuh42.ext:10, no entry  |
| pz4h, pz4h_ger2, pz4h_vet          | zip1    | all 6                  | 6      | 5     | [G] panzer4h.ext:97-98, own  |
| pz4g, pz4g_42, pz4g_ger2           | zip1    | all 6                  | 6      | 5     | [G] panzer4g.ext:71-72, own  |
| t34_2, t34_2_guard, t34_2_ger      | detail5 | 5 (rear 0.1)           | 15     | 10    | [G] t3476_42.ext:8, own      |
| pz3n, pz3n_ss (body .inc), pz3n_42 | zip1    | 5 (front 0.1)          | 6      | 5     | [G] panzer3n.ext:90-91, own  |
| pz3n, pz3n_ss (body .inc), pz3n_42 | detail6 | all 6                  | 7.5    | 10    | [G] panzer3n.ext:12, own     |
| pz3, pz3_ger2                      | zip1    | 5 (front 0.1)          | 6      | 5     | [G] panzer3j.ext:75-76, own  |
| pz3, pz3_ger2                      | detail6 | all 6                  | 7.5    | 10    | [G] panzer3j.ext:10, own     |
| mk3, mk3_43                        | zipr1   | all 6                  | 6      | 4     | [G] valentine_mk3.ext:95-96  |
| mk2a                               | shield1 | 4 (top, rear 0.1 kept) | 22     | 25    | [G] matilda2_mk3.ext:9, own  |
| mk2a                               | shield2 | same                   | 22     | 25    | [G] matilda2_mk3.ext:10, own |

Matches [I] (place): stug / stuh detail7 sit at the nose centre (stug3g.mdl:475, stuh42.mdl:428); t34_2 detail5 is
commented "track on the nose" in the def; mk2a shield1 / 2 "front hull side screen"; zip / zipr = turret bin.
The 10 for the spare tracks is Gates of Hell shield_track 20 x CastSteel 0.5.

Held (not changed):

| tank                                    | row                              | why held                                                                                                                                                                                                                                                                                                                   |
|-----------------------------------------|----------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| pz6e                                    | zip1 6 -> 5 (FIX)                | Tiger / Panther job owns pz6e (and pz6h, pz6bh, pz5g); done there, section 2                                                                                                                                                                                                                                               |
| cromwell_mk_vi, mk_viii                 | shieldl1-2/r1-2 10 -> 25 (FIX)   | study open point 3 condition fails: RobZ shields sit at the track ends (x +60.7 / -56.9, low, cromwell_mk_vi.mdl:257-276); GoH armor1/2 "Engine Extra Armor" sit on the engine deck sides (engine bone, x about -30, high, cromwell6.mdl:235-240, :801-810). Not the same plate [I]. Coordinator: stay 10, FIX row dropped |
| cromwell_mk_vii, mk_iv                  | shieldl1-4/r1-4 10               | study "check like mk_vi"; same finding, left at 10                                                                                                                                                                                                                                                                         |
| jagdpanzer_iv, _l48                     | (no FIX row)                     | held by the owner's approval gate                                                                                                                                                                                                                                                                                          |
| pz4j, ot34_2, pz3j, pz3_l, pz3_m_flamer | sibling defs in the same folders | not split yet (open items Q-39.3); untouched                                                                                                                                                                                                                                                                               |

Rows that differ from the study, not marked FIX (not changed):

| tank (defs)         | volume                       | reads           | study says / note                                                                                                                        |
|---------------------|------------------------------|-----------------|------------------------------------------------------------------------------------------------------------------------------------------|
| pz3n, _ss, _42      | mantlet                      | 30              | study row "armor_hull, mantlet 20"; 30 is the layered base mantlet, GoH armor_mantlet 20 add-on has no RobZ volume. Coordinator: keep 30 |
| pz4g, _42, _ger2    | detail7                      | 7.5             | not in the study (pz4h has the same RobZ-only row)                                                                                       |
| t34_2, _guard, _ger | zipl1                        | 6               | not in the study                                                                                                                         |
| pz2l                | detail4, zipr1, zipl1, zipl2 | 6               | not in the study (study lists filterl / r only)                                                                                          |
| mk3, mk3_43         | zip1                         | 6               | not in the model; not in the study                                                                                                       |
| mk2a                | shield3, shield4             | 75/20/22/22/0.1 | not in the study                                                                                                                         |
| pz4h, _ger2, _vet   | shieldl61, shieldl62         | 5               | not in the model; study counts shieldl1-6 only                                                                                           |

All other List A rows of these tanks read the study figure: stug3g skirts 5, mgun_shield1 6; stuh42 mgun_shield1 6,
mgun_shield2 5; brummbar (+ early) skirts 5, detail3/4 7.5; pz4h skirts 5, detail7 7.5; hetzer (+ ss, ger2,
flammpz38) skirts 5; pz1 (+ ger2) shield_left / right 6; pz2l filterl / r 10; jagdpanther (+ ss) skirts 5; pz3n
skirts and shieldl7 5, armor_hull 20; pz3_m (+ ss) skirts 5, armor_turret / armor_hull 20; cromwell zips 6; m5a1
(+ eng) shieldl1 / r1 5; mk2a shieldl1 / r1 18.1 / 34 (nominal 22 / 40 through the cast formula, defpass A).
No row needed a properties/*.ext change. 21 files, 26 replacements, each with a dated comment line (owner's words,
[G] file:line, was N).

Follow-up, cast values the formula pass (0zt section 18 part A) missed. castscan.js reads every {volume} block of the
mapped Gates of Hell unit .ext (paks read in place) carrying {CastSteel F} (F 0.5 spare tracks left out) and lists
each RobZ value V = round(N x F, 1) in the 73 + 14 def-pass files with no formula phrase on its line; each candidate
was checked against its block, volume to volume.

| file                            | volume / slot | before | after | GoH cast volume (nominal, F)                                                            |
|---------------------------------|---------------|--------|-------|-----------------------------------------------------------------------------------------|
| t34_2/t34_2.def :130            | turret2 top   | 12.1   | 12.2  | [G] t3476_42.ext:88-94 turret2 top 15, 0.8063                                           |
| t34_2/t34_2_guard.def :130      | turret2 top   | 12.1   | 12.2  | same                                                                                    |
| t34_2_ger/t34_2_ger.def :130    | turret2 top   | 12.1   | 12.2  | same                                                                                    |
| hetzer_ger2/hetzer_ger2.def :68 | mantlet rear  | 48.4   | 53.0  | [G] hetzer.ext:86-109 mantlet1-4 60, 0.8063; base slot already 53.0 by the formula pass |

15 x 0.8106 = 12.159 -> 12.2; 60 x 0.8826 = 52.956 -> 53.0. Each fix has a lone comment line above it in the standard
phrase ("cast: nominal N mm x F2 (Gates of Hell cast-steel formula at a 75 mm shell: ...) = V2"), dated, "was V". The
older "was ... top 12.1" and "entered 48.4 on every slot" texts are history and stay.
Rejected candidates (coincidence, not a flat-factor cast value): cromwell_mk_vi / mk_viii / mk_vii body1 top 30
(glacis roof, GoH 30 not cast, outline 21-22; it only equals 38 x 0.79); cromwell_mk_iv / mk_vii an ammo count of 34
and maxSpeedAtMaxTurn 5 (not armour); mk2a body1 rear, body2 right, body3 base 62.9 (already formula values,
70 x 0.8986; they only equal 78 x 0.8063). The other job's tanks (pz6e, pz6h, pz6bh, pz5g and the defs sharing them,
report only): castscan.js --others found 0 flat-factor values (tiger1e, tiger1h, tiger2h, panzer5g cast volumes).
Limit [I]: the scan only finds values whose nominal is a slot of a Gates of Hell cast volume in the mapped unit; a
cast part with a nominal from another source (book, other version) would not be caught.

Proof (static; scratch E:\arsenal-tmp\wave7\listA\): tablediff.js 156 expected slots changed, 0 unexpected, 0 FAIL,
28 (unit, volume) pairs, 46 units (23 touched, 23 controls incl. the unsplit siblings). 114 turret_drive slots -> 0
filed EXTERNAL: properties/tank_unarmed.ext was rewritten by the shared macro job between the before tables and the
edit; they change the same way in units this pass did not touch (owner "3.2 0", defpass part C). check.js after: 46
units, 0 unset slots under a zeroed side. Follow-up: tables before2 / after2 4 intended slots changed, 0 unexpected
(tablediff2.txt); the one changed ialint finding is a human.inc :1918 -> :1919 line shift from another job's set/
edit. ialint STATS 102 flag names, 6 able names, 338 handler names, identical before / after; all files w/crlf, no
lone LF, braces balanced, cp1251 comment bytes identical to orig\ / orig2\.

### 2. Pilot: Tiger I E, Tiger I H, Tiger II H, Panther G (records: wave7 boxes)

Defs: pz6e x5 = pz6e, pz6e_ger2, pz6e_hungarian, pz6e_ace, veteran_tiger; pz6bh x5 = pz6bh, pz6bh_ss (pz6bh_body.inc),
pz6bh_ger2, pz6bh_ace, pz6bh_vet; pz5g x5 = pz5g, pz5g_ger2, panther5g_hungarian, pz5g_ace, pz5g_veteran. Not touched:
pz6e_hun / pz6e_hun_vet (own .mdl), pz5a (own .mdl), x/ wreck models. Slots F/T/L/R/Rr/B; c = cast.

| tank          | volume             | kind  | mm                                           | before                       | source                |
|---------------|--------------------|-------|----------------------------------------------|------------------------------|-----------------------|
| pz6e x5 defs  | zip1 (turret bin)  | fixed | 5 all                                        | 6 all                        | tiger1e.ext:97        |
| pz6e x5 defs  | cupola             | new   | 73.2 / 34.0 top                              | no volume                    | tiger1e.ext:87-92 c   |
| pz6e x5 defs  | shieldl7, r7       | new   | 4 all (shield area)                          | no volume                    | tiger1e.ext:23-37     |
| pz6h          | zip1 (was turret2) | fixed | 5 all                                        | 100 / 26 / 82 / 82 / 82 / 26 | tiger1h.ext:96        |
| pz6h          | shieldl4           | fixed | 4, bone shieldr4 -> shieldl4 (left side now) | 4, wrong side                | tiger1h.ext:23-37     |
| pz6h          | cupola             | new   | 73.2 / 21.5 top                              | no volume                    | tiger1h.ext:87-92 c   |
| pz6h          | shieldl1 r1 l6 r6  | new   | 4 all (shield area)                          | mesh, no volume              | tiger1h.ext:23-37     |
| pz6h          | shieldl7, r7       | new   | 4 all (shield area)                          | no volume                    | tiger1h.ext:23-37     |
| pz6bh x5 defs | cupola             | new   | 150.0 / 34.0 top / 20.7 bottom               | no volume                    | tiger2h.ext:103-110 c |
| pz5g x5 defs  | cupola             | new   | 80 / 16 top (rolled)                         | no volume                    | panzer5g.ext:100-104  |

The study's 64.5 / 120.9 cupola figures used the old flat factor. pz6h.def also: ("vol_turret_part" name(turret2))
commented out; components shieldl7 / shieldr7 declared. shieldl7 / r7 are the exhaust guards on the rear plate.
Not built (no visible part on the RobZ mesh): pz6e detail1 nose spare track, detail2 turret spare track (crop empty;
views checked); pz6h detail12 front spare track (crop empty); pz6bh shield1-8 turret side tracks (RobZ turret has
the hangers only, no track links); pz5g detail5-7 rear side spare tracks (hull edge only at y 24..28, no links).
Proof (static): tablediff2.txt 16 units, fails 0, unexpected 0, only the rows above differ, no new slot under 1 mm;
raytest (26 dirs x 48 x 48) first-hit rays per new box: pz6e cupola 460, shieldl7 636, shieldr7 636; pz6h cupola 607,
l7 609, r7 614, l1 403, r1 440, l6 430, r6 403; pz6bh cupola 423; pz5g cupola 535; swallowed faces none; sheets
looked at (cupola on each turret roof); 23 of 23 files w/crlf, braces balanced, cp1251 bytes kept; ialint STATS
102 / 6 / 338 (same).

### 3. Panzer III family, StuG III G, StuH 42 (records: wave8 boxes pz3)

Defs: stug3g x3 (stug3g, stug3g_vet, stug3g_ace), stuh42 x2 (stuh42, stuh42_vet), pz3 (Panzer III J, study 2.26: pz3,
pz3_ger2), pz3n x3 (pz3n, pz3n_ss, pz3n_42), pz3_m x2 (pz3_m, pz3_m_ss). Not touched: pz3j, pz3_l, pz3_m_flamer (own
models), x/ wrecks.

| tank           | volume                       | kind | mm                      | before          | source             |
|----------------|------------------------------|------|-------------------------|-----------------|--------------------|
| stug3g x3 defs | cupola (body bone, tag body) | new  | 30 / 10 top             | no volume       | stug3g.ext:77-81   |
| stuh42 x2 defs | cupola (body bone, tag body) | new  | 30 / 10 top             | no volume       | stuh42.ext:67-71   |
| pz3, pz3_ger2  | cupola (turret, tag turret)  | new  | 50 / 10 top             | no volume       | panzer3j.ext:69-73 |
| pz3n x3 defs   | cupola (turret, tag turret)  | new  | 50 / 10 top             | no volume       | panzer3n.ext:85-89 |
| pz3_m x2 defs  | cupola (turret, tag turret)  | new  | 50 / 10 top             | no volume       | panzer3m.ext:82-86 |
| pz3_m x2 defs  | zip1 (turret bin)            | new  | 5 all                   | mesh, no volume | panzer3m.ext:87-89 |
| pz3_m x2 defs  | detail6 (nose spare track)   | new  | 10 all (20 x 0.5 track) | mesh, no volume | panzer3m.ext:13    |

All figures rolled (no CastSteel line in these Gates of Hell files). List A rows of these tanks (section 1) checked,
nothing re-fixed. Boxes (model units): stug / stuh cupola 14.7 x 14.7 x 3.94 on body; pz3 cupola 13.4 x 13.4 x 5.7 on
turret; pz3_m zip1 13.8 x 18.7 x 8.46 on turret; pz3_m detail6 35 x 1.02 x 7 on bone detail6 (copy of pz3n.mdl
detail6). The casemate cupola is tagged body: no turret (props "-turret"), a turret tag would run the turret tear /
destroy rows on a casemate; the record's own reading of the owner's "cupola = turret" rule [I] [T]. pz3_m zip1 is 5
on every side (pz3n zip1 keeps front 0.1), chosen to add no slot under 1 mm [I].
Not built: stug3g / stuh42 GoH shield1 (spare track, casemate front right) and shield2 (casemate rear wall), no track
links on the RobZ mesh; pz3 / pz3n / pz3_m GoH shield3 glacis spare track; pz3 / pz3n GoH shieldw1 (engine deck
stowage box) and shieldw2 (tube on the left fender).
Proof (static): tdiff 12 units, only the new rows, rows lost 0, changed rows 0, no new slot under 1 mm; raytest
(26 dirs x 64 x 64) first hits: stug3g cupola 1003 (ace same), stuh42 1037, pz3 1269, pz3n 1378, pz3_m cupola 1290,
zip1 667, detail6 1063; swallowed faces none; sheets looked at; 16 of 16 files w/crlf, only added lines; ialint
102 / 6 / 338 (same).

### 4. Panzer IV H, Panzer IV G, Brummbar (records: wave8 boxes pz4)

Defs: pz4h x3 (pz4h, pz4h_ger2, pz4h_vet), pz4g x3 (pz4g, pz4g_42, pz4g_ger2), brummbar (tank_heavy/brummbar). Not
touched: pz4j, pz4j_vet (own model), brummbar_early (own model, section 7), jagdpanzer_iv*, x/ wrecks.

| tank         | volume     | kind | mm                         | before    | source                       |
|--------------|------------|------|----------------------------|-----------|------------------------------|
| pz4h x3 defs | cupola     | new  | 50 / 8 top (rolled)        | no volume | panzer4h.ext:93-97           |
| pz4h x3 defs | detail4    | new  | 20 all (spare road wheels) | no volume | panzer4h.ext:11-12 shield1/2 |
| pz4g x3 defs | cupola     | new  | 50 / 8 top / 5 bottom      | no volume | panzer4g.ext:65-70           |
| brummbar     | detail1, 2 | new  | 20 all (spare road wheels) | no volume | sturmpanzer4.ext:10-11 [I]   |

Boxes (world units, 20 per metre):

| model    | volume  | bone    | size x y z         | world bounds                              |
|----------|---------|---------|--------------------|-------------------------------------------|
| pz4h     | cupola  | turret  | 13.1 x 13.1 x 5.45 | x -20.8..-7.7 y -7.8..5.3 z 46.85..52.30  |
| pz4h     | detail4 | detail4 | 18.6 x 4.27 x 9.57 | x -11.2..7.4 y -27.7..-23.4 z 25.3..34.8  |
| pz4g     | cupola  | turret  | 13.1 x 13.1 x 5.68 | x -20.8..-7.7 y -7.8..5.3 z 46.85..52.53  |
| brummbar | detail1 | detail1 | 4.43 x 9.1 x 9.87  | x -52.7..-48.3 y -17.4..-8.3 z 26.7..36.5 |
| brummbar | detail2 | detail2 | 4.43 x 9.1 x 9.87  | x -52.7..-48.3 y 8.9..18.0 z 26.7..36.5   |

All rolled (shield1/2 use the plain "shield" macro, not shield_track). detail* boxes: own names, no armour area, no
"shield" tag. Cupola side = 0.886 x 14.8, bottom on the turret roof volume top. List A rows checked, nothing to fix.
Decision of this pass [I]: brummbar shield1 / shield2 = spare road wheels: GoH sturmpanzer4.ext:10-11 are the same two
lines as panzer4h.ext:11-12, two road-wheel cylinders (r 0.24 m) in panzer4h.mdl; the RobZ brummbar shows two road
wheels on the rear plate (detail1 / detail2 meshes and bones, no volume). Built at 20 under the owner's "keep the
shields"; if the owner meant only side plates: remove the two boxes and the def lines. The base-game .ply files made
vol.addFromMesh refuse, so the wheel boxes are the vertex bounds of each part's mesh, axis aligned, on its own bone.
Not built: brummbar mgun_shield1 / 2 (6, sturmpanzer4.ext:77-82; the RobZ roof has none, a hull ball MG in the
casemate front instead, covered by the body volumes); pz4h shieldt-t10 turret skirts (already RobZ shieldl6, 5).
Proof (static): tablediff8.txt 9 units (7 touched + controls brummbar_early, pz4j) fails 0, unexpected 0, no row
lost, no new slot under 1 mm; raytest (26 dirs x 48 x 48): pz4h cupola 509, detail4 95 (behind the skirts); pz4g
cupola 549; brummbar detail1 265, detail2 243; swallowed faces none; sheets looked at; 10 of 10 w/crlf, 0 lines
removed; ialint 102 / 6 / 338 (same).

### 5. Panzer I B, Panzer II F, Luchs, 38(t) B, Jagdpanther (records: wave8 boxes light)

Defs: pz1b x2 (pz1b, pz1b_ger2), pz2f, pz2l, pzkpfw38t_b, jagdpanther x3 (jagdpanther, jagdpanther_ss via
jagdpanther_body.inc; jagdpanther_vet). pz1 / pz1_ger2 checked, nothing built. Not touched: pzkpfw38t_aufk (own
model), hetzer, Marders, x/ wrecks.

| tank                | volume                             | kind | mm                     | before          | source             |
|---------------------|------------------------------------|------|------------------------|-----------------|--------------------|
| pz1b, pz1b_ger2     | detail1 (glacis track, body)       | new  | 7.5 all (15 x 0.5)     | mesh, no volume | panzer1b.ext:9-10  |
| pz2f                | cupola (turret, tag turret)        | new  | 15 / 10 top / 5 bottom | no volume       | panzer2f.ext:63-67 |
| pz2l                | shield1 (front spaced plate, body) | new  | 20 all                 | mesh, no volume | panzer2l.ext:10    |
| pzkpfw38t_b         | cupola (turret, tag turret)        | new  | 15 / 8 top             | no volume       | pz38t_a.ext:83-87  |
| jagdpanther x3 defs | detail1 (left side tracks)         | new  | 10 all (20 x 0.5)      | mesh, no vol.   | jagdpanther.ext:11 |
| jagdpanther x3 defs | detail2 (right side tracks)        | new  | 10 all (20 x 0.5)      | mesh, no vol.   | jagdpanther.ext:12 |

Cupolas and pz2l shield1 rolled; spare tracks at half the steel value. List A rows checked, all right already (pz2l
filterr right slot 0.1, inner wall, kept). Boxes (model units): pz1b detail1 6.14 x 21.85 x 1.84 on body (20 deg
glacis); pz2f cupola 11.5 x 11.5 x 2.58; pz2l shield1 3 x 28.37 x 10.1 on body; pz38t cupola 12.4 x 12.4 x 4.33;
jagdpanther detail1 41.49 x 6.48 x 1.17 and detail2 27.49 x 6.48 x 1.17 on body (59 deg rear side slope).
Names [I]: the jagdpanther tracks are detail1 / detail2, not shield1 / 2, as ("shield" args 5) would make a shield*
name read 5 instead of 10. pz2l shield1 reads its own 20 because the pz2l "shield" area (from tank.ext) is 0; a later
pz2l ("shield" args N) would make it read N [I]. pz2l shield1 is an axis-aligned box round a plate that leans back
(x 39.3 at the bottom, 42.2 at the top), 3 units deep: rays from ahead now meet shield1 before body1 front (1565 ->
493 first hits) [I] [T].
Not built: pz1 GoH shield1 / 2 spare tracks (glacis and nose plain); pz1b second track row (one band on the RobZ
mesh, detail1 covers it); pz2f GoH nose plate (glacis plain) and shieldw1 / 2 logs (outside the RobZ fender); 38(t) B
shieldL1 / R1 / L2 spare tracks (none on glacis or nose), shieldw1 log (RobZ detail3 there is a thin pole, a
cleaning rod [I]), shieldw2 engine deck box (nothing there), detail1 shovel and detail2 fender box (not armour);
jagdpanther third track run on the right (the RobZ right side holds 2, detail2 covers them).
Proof (static): tablediff2 10 units, only the new rows, rows lost 0, fails 0, no new slot under 1 mm, pz1 / pz1_ger2
unchanged; raytest (26 dirs x 64 x 64): pz1b detail1 904, pz2f cupola 790, pz2l shield1 2011, pz38t cupola 1672,
jagdpanther detail1 576, detail2 385; swallowed faces none; sheets looked at; 12 of 12 w/crlf; ialint 102 / 6 / 338.

### 6. T-34/76, IS-2, Cromwell, Tetrarch, Matilda II (records: wave8 boxes allied)

Defs: t34_2 x3 (t34_2, t34_2_guard, t34_2_ger), is2 x6 (is2, is2_44, is2_elite, is2_elite_44, is2_guard,
is2_guard_44), cromwell_mk_vi x2 (cromwell_mk_vi, cromwell_mk_viii), cromwell_mk_vii x2 (cromwell_mk_vii,
cromwell_mk_iv), mk7 x2 (mk7, mk7_43), mk2a. Nothing built: t60, mk3 / mk3_43. Not touched: ot34_2 (section 7).

| tank               | volume                                            | kind  | mm               | before    | source                     |
|--------------------|---------------------------------------------------|-------|------------------|-----------|----------------------------|
| t34_2 x3 defs      | shieldl1, shieldr1 (front fenders)                | new   | 5 all            | no volume | t3476_42.ext:9-12          |
| t34_2 x3 defs      | shieldl2, shieldr2 (rear fenders)                 | new   | 5 all            | no volume | t3476_42.ext:9-12          |
| t34_2 x3 defs      | detail6, detail7, detail2_1 (fuel tanks)          | new   | 5 all            | no volume | t3476_42.ext:13-15         |
| is2 x6 defs        | detail5, detail6, detail7, detail2_1 (fuel tanks) | new   | 5 all            | no volume | is2_43.ext:9-12            |
| is2 x6 defs        | cupola                                            | new   | 83.8 / 25.0 top  | no volume | is2_43.ext:81-87 c         |
| cromwell_mk_vi x2  | armor1, armor2 (engine side plates)               | new   | 14 F / 25 / 32 B | no volume | cromwell6:115-128          |
| cromwell_mk_vii x2 | armor1, armor2 (engine side plates)               | new   | 14 F / 25 / 32 B | no volume | cromwell7:123-136          |
| mk7 x2 defs        | zipl1, zipr1 (track guards)                       | fixed | 4 all            | 6 all     | tetrarch_mk7.ext:95-100    |
| mk7 x2 defs        | detail1 (tail fuel tank)                          | new   | 4 all            | no volume | tetrarch_mk7.ext:101-103   |
| mk2a               | cupola                                            | new   | 68.0 / 14.7 top  | no volume | matilda2_mk3.ext:105-110 c |

c = cast: 90 x 0.9306 = 83.8, 30 x 0.8346 = 25.0, 75 x 0.9066 = 68.0, 18 x 0.8154 = 14.7. Everything else rolled.
Cromwell track-guard ends stay 10 (section 1). t34 defs also declare components shieldl1 / r1 / l2 / r2 {tags
"shield"}; the t34 fenders read their own 5 (rule own).
Boxes (world units, 20 per metre): t34-76.mdl (t34_2 and t34_2_ger copies, identical) shieldl1/r1 bone body x
43..60.6 |y| 17.7..29.4 z 19..23.5, shieldl2/r2 bone body x -59.8..-51 z 19..23.8, detail6 / detail7 / detail2_1 bone
detail4 = bounds of the three tank meshes (x -26.0..-6.6 right, -46.4..-27.0 right and left; |y| 21.05..28.9; z
24.9..32.9); is2.mdl detail5/6/7/2_1 bone detail5, 20.06 x 6.3 x 7.26 each, cupola bone turret 14.6 x 14.6 x 6.6 at
x 0 y -7.0, z 46.1..52.7; cromwell_mk_vi.mdl, cromwell_mk_vii.mdl armor1 / armor2 bone body, oriented boxes 46.1 x
1.2 x 6.07 on the sloped side face of body6 (37 deg from vertical), outer face 0.2 outside it, x -52.35..-6.25, z
25.4..30.27; mk7.mdl detail1 bone body x -47.1..-42.55 y -9.6..10.7 z 22.4..29.4 (behind body4); mk2a.mdl cupola
bone turret 12.4 x 12.4 x 6.24 at x -4.26 y -7.1, z 42.96..49.2.
Decisions of this pass [I]: mk7 zipl1 / zipr1 6 -> 4, they sit where GoH armor3 / armor4 (track guards 4) sit. The
Cromwell armor1 / armor2 cover the whole sloped side of body6 (38), as Gates of Hell lays them over engine2 (38), so
the raytest marks body6:left / right swallowed; kept on purpose (record: "Gates of Hell is taken as right").
Not built: t60 (GoH t60 has no small plates); mk3 / mk3_43 detail1 external tank and basket turret bin (nothing on
the RobZ mesh; RobZ zipr1 (4, List A) is a right fender box, not the turret bin [I], left as it is); cromwell_mk_vi
shield1-7 spare tracks (only bolts), detail8 / detail11 round items (no mesh), armor3 / armor4 = RobZ zips (6),
armor5 rear intake 25 = RobZ body7 (rear 25); cromwell_mk_vii shield1 nose track (hooks and lights only), detail3 /
detail4 (no mesh), armor5 / armor6 turret bins (none on the RobZ turret), armor3 / armor4 = zips (6), armor7 = body7;
mk7 armor1 / armor2 (16) lie inside RobZ body1 (front 16); mk2a armor3 external tank (exhaust only on the RobZ rear),
armor1 / armor2 = shieldl1 / shieldr1 (List A, 18.1 / 34.0).
Proof (static): tablediff3.txt 20 units (16 changed + controls mk3, mk3_43, t60, ot34_2) fails 0, unexpected 0, no
row lost, no new slot under 1 mm; only added lines except the two mk7 "{thickness 6}" lines; raytest (26 dirs x 48 x
48): t34_2 shieldl1 391, r1 398, l2 227, r2 228, detail6 423, detail7 505, detail2_1 560; is2 detail5 305, detail6
305, detail7 303, detail2_1 305, cupola 522; cromwell_mk_vi armor1 532, armor2 532; cromwell_mk_vii armor1 521,
armor2 523; mk7 detail1 1151; mk2a cupola 758; swallowed faces none except Cromwell body6:left / right (305 -> 0, by
design); sheets looked at; 23 of 23 w/crlf, no new non-ASCII byte; ialint 102 / 6 / 338 (same).

### 7. OT-34, Hetzer family, ISU-122, M5A1, Brummbar early (records: wave8 boxes last)

Scope: ot34_2; hetzer fam. (3) = hetzer, hetzer_ss (hetzer_body.inc) and flammpz38; hetzer_ger2; isu122 x4 (isu122,
isu122_44, isu122_guard, isu122_guard_44); m5a1, m5a1_eng (nothing to add); brummbar_early. Each new volume reads the
figure on all six slots. No cast plate and no cupola in this group.

| unit(s)         | volume      | part                              | mm  | source                                   |
|-----------------|-------------|-----------------------------------|-----|------------------------------------------|
| ot34_2          | shieldl1/r1 | front fenders                     | 5   | GoH t3476_42.ext:9-12 shield 5           |
| ot34_2          | shieldl2/r2 | rear fenders                      | 5   | GoH t3476_42.ext:9-12 shield 5           |
| ot34_2          | detail6/7   | right fuel tanks (front, rear)    | 5   | GoH t3476_42.ext:14-15 5                 |
| ot34_2          | detail2_1   | left fuel tank                    | 5   | GoH t3476_42.ext:13 5                    |
| hetzer fam. (3) | detail5     | roof MG shield (plate + wings)    | 10  | GoH hetzer.ext:21-22 shield4/5 10        |
| hetzer_ger2     | detail2     | spare track, engine deck          | 7.5 | GoH hetzer.ext:18 shield_track 15 / 2    |
| hetzer_ger2     | detail3/4   | spare tracks, rear plate R / L    | 7.5 | GoH hetzer.ext:19-20 shield_track 15 / 2 |
| hetzer_ger2     | detail5     | roof MG shield                    | 10  | GoH hetzer.ext:21-22 10                  |
| isu122 x4       | detail5/6   | right fuel tanks (rear, front)    | 5   | GoH isu122s.ext:26-29 shield_tear 5      |
| isu122 x4       | detail7/2_1 | left fuel tanks (front, rear)     | 5   | GoH isu122s.ext:26-29 shield_tear 5      |
| isu122 x4       | zipl1/zipr1 | front mud guards                  | 4   | GoH isu122s.ext:30,32 shield_tear 4      |
| brummbar_early  | detail5/7   | spare road wheels, rear plate L/R | 20  | GoH sturmpanzer4.ext:10-11 shield 20     |
| brummbar_early  | detail4     | spare track, nose plate           | 7.5 | no GoH row; tank_heavy/brummbar 7.5 [I]  |

Boxes (bone, world centre, size in model units): ot34.mdl shieldl1/r1 body [51.8,-/+23.55,21.25] 17.6x11.7x4.5,
shieldl2/r2 body [-55.4,-/+23.55,21.4] 8.8x11.7x4.8, detail6 detail4 [-16.325,24.975,28.895], detail7
[-36.725,24.975,28.895], detail2_1 [-36.725,-24.975,28.895], each 19.41x7.85x7.99 (as t34-76.mdl); hetzer/hetzer.mdl
detail5 mgun_turret [-0.28,-10.415,39.225] 8.54x6.39x4.45; hetzer_ger2/hetzer.mdl detail2 detail1
[-21.29,-0.5,33.37] 14.1x5.68x6.94, detail3 detail1 [-45.175,11.55,18.035] 3.35x5.68x7.45, detail4 detail1
[-46.475,-8.43,12.255] 3.35x5.68x7.45, detail5 mantlet (MG mesh bone) [-2.64,-11.13,39.14] 9.9x8.66x4.58; isu122.mdl
detail5/6/7/detail2_1 detail4 [-38.48|-17.71, +/-28.51, 29.79] 20.06x6.3x7.26, zipl1/r1 body [58.305,-/+24.545,22.65]
15.95x11.17x5.3; brummbar_early/brummbar.mdl detail5 detail8 [-50.6,-14.71,30.87] 4.6x9.08x10.08, detail7 detail7
[-50.6,15.05,30.87] same size, detail4 detail4 [54.03,0,15.105] 3.48x18.52x7.43.
Names (own decisions): isu122 mud guards are zipl1 / zipr1, not shieldN, as the def sets ("shield" args 20), which
would hide an own 4; brummbar_early left wheels are volume detail5 with {component "detail8"} (detail8 is not on the
no-shatter list); the hetzer_ger2 MG shield sits on bone mantlet (the MG mesh bone of this model), named detail5. All
new names are shieldN, detailN or zipN, all on the tank.inc no-shatter list; no new collider names.
Not built: hetzer.mdl (hetzer, hetzer_ss, flammpz38) spare tracks (GoH shield1-3; no links on deck or rear plate);
isu122 nose spare tracks (GoH detail1-3 shield_track 30; the RobZ nose has tow hooks only, its detail1-3 meshes are
side tools) and rear mud guards (GoH shieldl2 / r2; no part above the track [I]); m5a1, m5a1_eng (sand shields
already shieldl1 / r1 5 over the full length); brummbar_early side tool items (detail2/3/6) and a roof MG shield
(none on the mesh, no GoH armour row).
Proof (static): snapshot md5 checked before every write (14 files matched), each def anchor matched once; 0 lines
removed, bare LF 0, w/crlf, no new non-ASCII byte; tablediff4.txt fails 0, unexpected 0, controls m5a1, m5a1_eng,
t34_2, brummbar unchanged; ray tests (grid 48, 59904 rays) every new box first on 112..563 rays, swallowed faces none
except isu122 body2:left / right (7 rays each), now behind the 4 mm mud guards, layering as Gates of Hell does it
[I]; sheets looked at; ialint STATS 95 flag names, 6 able names (unchanged), handler names 339 -> 340 (tank.inc job,
not this one); model lint WARN_EXP_DUP_BONE visor2 in brummbar.mdl was in the original.

### What it does to play

- Small parts that had a mesh but no armour (nose spare tracks of StuG / StuH, cupolas, fenders, fuel tanks, mud
  guards, spare wheels, MG shields, engine side plates) now stop or slow a shot at their Gates of Hell figure before
  it reaches the plate behind [T].
- Turret bins and spare tracks read their Gates of Hell figures (bins 5 or 4; spare tracks 10 or 7.5 = half the steel
  value) [T].
- A cupola hit on a turreted tank runs the turret hit rows (tag turret, owner "yes"); on the StuG III G and StuH 42 it
  counts as body [I] [T]. The pz6h zip1 (was turret2) is a bin now, so a hit there is no longer a turret hit [I] [T].
- The Cromwell engine-side plates (25, front 14, bottom 32) sit over body6, which no outside ray now meets first [T].
- New components with no bone of that name (exhaust guards shieldl7 / r7 and others): a cut finds no bone and does
  nothing ([V code], pilot) [T].

### Needs a game run [T]

Every figure and every new box in this topic: not run in the game. Main checks: cupola hits on turret and casemate
tanks, the pz6h zip1 hit, Cromwell armor1 / 2 against body6 (does a shell go on into body6 after the 25 mm plate),
pz2l shield1 in front of body1, no "Incorrect thickness" and no robz_shatter_volume_no_rule noise in game.log.

### Open questions

- pz4g has the same spare road wheel mesh (detail4) as pz4h, but GoH panzer4g has no volume for it and the study has
  no row: not built. Recommendation of the record: build it as pz4h (20) [owner].
- brummbar shield1 / 2 read as spare road wheels [I]: if the owner meant side plates only, remove the boxes.
- Cromwell armor1 / armor2 swallow body6: keep (Gates of Hell layout), or lower the box top to about z 29.6 to leave
  a strip of body6 [coordinator] [I].
- Cromwell armor1 / armor2 are not on the tank.inc shatter list: they roll as unlisted and log
  robz_shatter_volume_no_rule; for the tank.inc / shatter job, add them (rolling shatter is right for 25 mm plate) [I].
- brummbar_early nose track 7.5 has no GoH row (taken from the later Brummbar) [I]; isu122 rear mud guards left out
  (no part above the track) [I].
- Cupola boxes are area-equal squares [I]; GoH cupola Quality "large_flaw" (Tiger) and HighHardness (is2) not
  carried. Round fuel tanks and spare wheels as boxes add a little corner area (wheels about 21 %) [I]; no fuel link
  added. T-34 fender boxes stop at z 19 at the front (mesh to z 16, GoH 14.9), so the nose track front is not covered
  [I].
- pz3n mantlet: the GoH armor_mantlet 20 spaced add-on plate has no RobZ volume (a later new box).

## 0zw. Card data faults: phantom members dropped, misspelt breed names fixed, owner picks for six hero cards

Owner, 2026-11-29, first pass: "Just fix the mod data reader and we will regenerate them later". Second pass, per
card: "its multiple volks grens plus a pznershreck" (Volksgrenadier Sturm platoon); "they should be tank crew"
(Beutepanzer T-34/85); "wasp should just have to the two tank crew" (Wasp, both year files); "it should just be rifle
men, riflegrenadiers, and the rifle grenadier assts. I dont know the specifics" (AT rifle grenade squad); "it should
be one with a ptrs, 2 with a ptrd, and 3 assistants" (PTR detachment); "check the historical toe" (24.4), then
"27.1 go with 34 men, increase its price by 1" and "29.1 yes" (Paratrooper platoon, both year files).
Status: loose tree only, not run in the game [T]. Records: E:\arsenal-tmp\wave7\cardfix.records.md; scripts, logs and
proof in E:\arsenal-tmp\wave7\cardfix\ (applied.tsv, applied3.tsv; recheck.js 186 PASS 0 FAIL, recheck3.js 71 PASS 0
FAIL). Every changed line ends with a dated comment that quotes the owner and gives the old text.
Paths: set/multiplayer/units/.

### What was wrong

91 card faults (source list problems.at-start.tsv), all data faults: the game builds the same broken name
(eSDLParser.cpp:352-369; game.log "Can't preload the 'mp/ger_ss/9007' entity"). First pass fixed 84 (all 75
CD_CARD_UNREAD and 9 of 16 CD_BREED_MISSING); 7 rows on 6 cards were held for the owner (2 or more candidates, or
none); the second pass settled all 6 cards. 0 reader faults, 0 unsure.
Engine facts [V, code read]: a missing breed gives no actor (mp_player.cpp:200-205); count 0 spawns nobody; no count
= 1; tokens split on spaces only. So dropping a phantom token changes no spawn.

### First pass: macro swaps (same men, phantom slot gone)

Same parameters, the macro with one slot less; it expands the same minus the phantom token.

| file                   | line    | before -> after                                                   | why                      |
|------------------------|---------|-------------------------------------------------------------------|--------------------------|
| usa/squads_43-45.set   | 5       | squad_with4types -> squad_with3types                              | c4 unset: mp/usa/04      |
| usa/vehicles_43-45.set | 131     | "v1" -> "v0"                                                      | n2 unset: mp/usa/%n2     |
| usa/vehicles_43-45.set | 135     | "v1" -> "v0"                                                      | n2 unset: mp/usa/%n2     |
| ger/squads_44.set      | 109     | squad_with7types_vehicle -> squad_with6types_vehicle              | c7 unset: mp/ger_ss/9007 |
| ger/vehicles_44.set    | 149     | "v1" -> "v0"                                                      | n2 unset: mp/ger/%n2     |
| ger2/vehicles_all.set  | 131     | "i2" -> "i1"                                                      | n2 unset: mp/ger2/%n2    |
| jap/vehicles_all.set   | 105-169 | i_seq_with3types -> i_seq_with1types (31 Banzai lines)            | c2 c3 unset: 302 303     |
| rus/squads_43-45.set   | 22      | squad_with4types_vehicle -> squad_with3types_vehicle              | c4 unset: mp/rus/604     |
| rus/squads_43-45.set   | 53      | squad_with7types_vehicle -> squad_with6types_vehicle              | c7 unset: mp/rus/607     |
| rus/squads_43-45.set   | 61      | squad_with6types_vehicle -> squad_with5types_vehicle              | c6 unset: mp/rus/606     |
| rus/squads_43-45.set   | 77      | squad_with7types -> squad_with6types                              | c7 unset: mp/rus/3607    |
| rus/squads_43-45.set   | 79      | squad_with7types_vehicle -> squad_with6types_vehicle              | c7 unset: mp/rus/9007    |
| jap/vehicles_all.set   | 184     | squad_with6types c1 c3-c6 -> squad_with5types c1-c5 (renumbered)  | c2 unset: 3002           |
| jap/squads_42-43.set   | 33      | squad_6_vehicle m5(a:0) m6(a:0) -> squad_with4types_vehicle c1-c4 | no breed a               |

Banzai lines: 105 108 110 113 115 117 119 122 124 126 128 130 132 134 136 139 141 143 145 147 149 151 153 155 157 159
161 163 165 167 169. i_seq_with1types = the later define at squads.set:151 (the later define wins).

### First pass: breed name fixes and one typo

The breed file the card names does not exist; the same name with or without the side prefix exists in the same side
folder, one candidate each. The wrong names were in the mod since "Start".

| file                       | line | before -> after                                            | why                      |
|----------------------------|------|------------------------------------------------------------|--------------------------|
| usa/squads_42.set          | 138  | radioman_105:1 -> usa_radioman_105:1                       | as squads_43-45.set:164  |
| usa/squads_42.set          | 139  | radioman_155:1 -> usa_radioman_155:1                       | as squads_43-45.set:166  |
| usa/vehicles_43-45.set     | 147  | elite_101st_para3_asst:1 -> usa_elite_101st_para3_asst:1   | roster key has usa_      |
| axis_minor/vehicles.set    | 134  | axm_bersaglieri_mgun:0 -> axm_ita_bersaglieri_mgun:0       | as Bersaglieri_Mot       |
| eng/vehicles_43-44.set     | 127  | eng_elite_tankman:1 -> elite_tankman:1                     | eng/elite_tankman.set    |
| eng/vehicles_43-44.set     | 128  | eng_elite_tankman:1 -> elite_tankman:1                     | eng/elite_tankman.set    |
| jap/vehicles_all.set       | 195  | jap_elite_vehicle_supporter:2 -> elite_vehicle_supporter:2 | jap/ has it              |
| jap/vehicles_all.set       | 199  | jap_elite_vehicle_supporter:2 -> elite_vehicle_supporter:2 | jap/ has it              |
| vehicles.set (define v229) | 1764 | mp/%s/%9) x2 -> mp/%s/%n9) x2                              | n9 set, %9 never set     |
| ger/vehicles_44.set        | 171  | n9(ger_pzgren_pio_at) -> n9(ger_pzgren_pio_at:1)           | ")" glued: needs a count |

v229 has one live caller (sturmkampfgruppe_hero). Without a count the engine reads "..pio_at)" as the name; with
":1)" atoi gives 1 (eTextParse.cpp:17), the same way n1 "vehicle_supporter:2)" already works.

### First pass: cards that now bring men they did not bring before

| card (side)                                  | file:line                  | now brings in addition                      |
|----------------------------------------------|----------------------------|---------------------------------------------|
| radioman_105 (usa, 1942)                     | usa/squads_42.set:138      | 1 usa_radioman_105 (card was empty)         |
| radioman_155 (usa, 1942)                     | usa/squads_42.set:139      | 1 usa_radioman_155 (card was empty)         |
| veteran_m4a3e2_76_w_jumbo_hero (usa)         | usa/vehicles_43-45.set:147 | 1 usa_elite_101st_para3_asst [T] 6 in Jumbo |
| sturmkampfgruppe_hero (ger)                  | ger/vehicles_44.set:171    | 2 ger_pzgren_pio_at (1 per halftrack)       |
| cometa34_elite_gun (eng)                     | eng/vehicles_43-44.set:127 | 1 elite_tankman (crew 3 -> 4)               |
| achilles_elite_gun (eng)                     | eng/vehicles_43-44.set:128 | 1 elite_tankman (crew 4 -> 5)               |
| elite_200mm_rocket_hero (jap)                | jap/vehicles_all.set:195   | 2 elite_vehicle_supporter (rocket had none) |
| 2x_elite_type_4_75mm_aa_gun_crews_hero (jap) | jap/vehicles_all.set:199   | 8 elite_vehicle_supporter, 2 per vehicle    |

Weapons come with the breeds. elite_resita_hero: count 0, no change. Costs not changed. The price comments ({price
...} "no breed file, not in the sum") are stale for these cards until pricecalc is run again.
Roster keys [I]: mp/jap/elite_vehicle_supporter had none (soldier.set is included nowhere), mp/eng/elite_tankman was
only in years_soldiers.set (not in units_44-45.set). Spawn needs only the breed file (mp_player.cpp:200); the key
only adds cp / score, and the keys these replaced give cp 0 score 0 (vehicle_support, tankman). (Topic 0zzc since
corrected both roster names in soldiers.set.)

### Second pass: owner picks for the held cards (final values; "was" = the first-pass hold and its proposal)

| card (side)                             | file:line                  | was (first pass, held)                                                                                 | now (second pass)                                                                                               | owner                                                                                                    |
|-----------------------------------------|----------------------------|--------------------------------------------------------------------------------------------------------|-----------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------|
| volksgrenadier_sturm_platoon_hero (ger) | ger/vehicles_44.set:159    | 30 volks + volksgren_at:1 volksgren_at2:1 (no files); proposal ger_volksgren_pzfst + pzfst2            | same 30 volks + ger_panzerschreck:1 + ger_panzerschreckassist:1                                                 | "its multiple volks grens plus a pznershreck"                                                            |
| beutepanzer_t_34_85_hero (ger2)         | ger2/vehicles_all.set:143  | t34_3_ger2 + tankman:3 tankman2:1 + ost_rifle:4 (no file); proposal ost_rifle2 [I]                     | t34_3_ger2 + tankman:3 tankman2:1, macro unit_vehicle_members_sided                                             | "they should be tank crew"                                                                               |
| universal_carrier_wasp_hero (eng)       | eng/vehicles_43-44.set:139 | wasp + vehicle_supporter:2 + eng_saper1:0 (no file, count 0); proposal eng_saper:0 or drop             | wasp + vehicle_supporter:2, macro unit_vehicle_members_sided_vehicles1_members1                                 | "wasp should just have to the two tank crew"                                                             |
| universal_carrier_wasp_hero (eng)       | eng/vehicles_45.set:135    | wasp + vehicle_supporter:2 + saper3:0 (count 0)                                                        | wasp + vehicle_supporter:2, same macro (coordinator add-on, apply4.js)                                          | same answer                                                                                              |
| at_riflegrenade_squad_hero (jap)        | jap/vehicles_all.set:99    | jap__type99_at:4 (no file) + jap_rifle:8 = 8 spawned; proposal: owner picks                            | jap_rifle_grenadier:4 + jap_rifle_grenadier_asst:4 (new) + jap_rifle:4 = 12, macro unit_infantry_sided_members3 | "it should just be rifle men, riflegrenadiers, and the rifle grenadier assts. I dont know the specifics" |
| ptr_anti_tank_detachment_hero (rus)     | rus/vehicles_44-45.set:128 | rus_at_rifle:1 rus_at_rifleassist:1 rus_at_rifle_ptrs:2 (no file) = 2 spawned; proposal rus_at_rifle:2 | rus_at_rifle:2 (PTRD) rus_at_rifleassist:3 rus_at_rifle_ptrs:1 (new, PTRS) = 6                                  | "it should be one with a ptrs, 2 with a ptrd, and 3 assistants"                                          |
| paratrooper_platoon_hero (eng)          | eng/vehicles_45.set:142    | para_cpl:3 para_2ic:3 para2:9 para4:12 para5:3 (no file) = 27, cost(6); proposal para:3                | para_cpl:4 para_2ic:3 para2:4 para4:20 para_mortar:3 = 34, cost(7)                                              | "27.1 go with 34 men, increase its price by 1"                                                           |
| paratrooper_platoon_hero (eng)          | eng/vehicles_43-44.set:168 | squad_5 cpl_smg:3 sic:3 bren:9 carbine:12 em2:3 = 30, cost(7.0)                                        | squad_6 cpl_smg:4 sic:3 bren:4 carbine:17 em2:3 lightmortar:3 = 34, cost(7.0)                                   | "29.1 yes"                                                                                               |

Men brought, before -> now (prices not changed except the Paratrooper platoon of vehicles_45.set):

| card                                          | before                    | now                         | price note stale |
|-----------------------------------------------|---------------------------|-----------------------------|------------------|
| volksgrenadier_sturm_platoon_hero             | 30 volks (2 dead slots)   | 30 volks + schreck + assist | yes              |
| beutepanzer_t_34_85_hero                      | T-34-85 + 4 crew (4 dead) | T-34-85 + 4 crew            | yes (text)       |
| universal_carrier_wasp_hero (both files)      | Wasp + 2 crew             | Wasp + 2 crew               | no               |
| at_riflegrenade_squad_hero                    | 8 riflemen                | 4 rgren + 4 asst + 4 rifle  | yes              |
| ptr_anti_tank_detachment_hero                 | 1 PTRD + 1 asst           | 1 PTRS + 2 PTRD + 3 asst    | yes              |
| paratrooper_platoon_hero (vehicles_45.set)    | 27 men, cost 6            | 34 men, cost 7              | yes              |
| paratrooper_platoon_hero (vehicles_43-44.set) | 30 men, cost 7.0          | 34 men, cost 7.0            | yes              |

Basis, second pass:
- Volksgrenadier: the pair as in the card bazookers (ger/squads_44.set:189). No Volks Panzerschreck file exists; both
  men wear Heer skins [I].
- Beutepanzer: def seats crew_4_human_extended (4 crew), as t34_2_ger at line 87 (tankman 3 + tankman2 1): the crew
  was already full. The 4 rider seats stay empty.
- AT rifle grenade squad: the 4 / 4 / 4 split is [I]; no source found giving the 1944 section count.
- PTR detachment: the assistant file is the one the at_rifles(rus) cards use.
- Paratrooper platoon, choice B: 3 sections of 10 + HQ 4; no officer file, so a sergeant leads (para_cpl:1); HQ also
  para4:2 and a reserve Bren para2:1. Section = sgt Sten, 4 rifles, sniper, 2-inch mortar man, cpl 2IC, Bren No.1,
  Bren No.2 rifle; PIAT none in the platoon (3 at company HQ). Org: battleorder.org/uk-paras-1944, one site [I];
  britishmilitaryhistory.co.uk chart agrees on 1+3 HQ and 3 x 10. para_2ic keeps the Sten (no NCO rifle file) [I].
  No score field on the card. vehicles_43-44.set: riflemen 20 = carbine 17 + em2 3; carbine = SMLE No.1 Mk.III* +
  112 Bren rounds, so it also serves as Bren No.2; smg (Sten private) not used. em2 is not the post-war EM-2: it is
  "Lee-Enfield No.1 Mk.III* (T)" (stuff/rifle/sniper/em2_vet), the sniper role. Cost, charge, tags and fore kept.

New files and keys (second pass):
- breed/mp/rus/rus_at_rifle_ptrs.set: rus_at_rifle.set with ptrd -> ptrs; "ammo ptr" 25 kept (guard_at_rifle
  carries 35) [I]. Roster key soldiers.set after rus_at_rifle (level_26_v2); text key rus.inc "Broneboyshik (PTRS)".
- breed/mp/jap/jap_rifle_grenadier_asst.set: no assistant file existed on any side; copy of jap_rifle.set plus
  {item "ammo rifle_grenade_at" 6} (the grenadier's own load) [I]; inventory fit [T]. Roster key after
  jap_rifle_grenadier (level_16_v2); text key jap.inc "Hohei". No HE rifle grenade given (other job).
- The new roster keys have no ";{price ...}" line above them; the price tool makes those [I].

What it does to play [T]: the listed cards spawn every man they name, and no phantom "mp/..." entity is asked for.
Two US 1942 radioman cards that spawned nobody now bring their radioman; the Jumbo hero gets its sixth man; the
Sturmkampfgruppe halftracks each carry a Panzerschreck pioneer; the Cometa and Achilles elite cards get a fourth /
fifth crewman; the Japanese 20 cm rocket and Type 4 75 mm AA hero guns get crews. The second pass changes the men of
six hero cards as in the table above; only the 1945 Paratrooper platoon changes price (6 -> 7).

Proof: recheck.js 186 PASS 0 FAIL, recheck3.js 71 PASS 0 FAIL; apply.js and apply2.js refuse a second run (tested).

Needs a game run [T]: no "Can't preload the 'mp/" lines for these cards in game.log; Jumbo hero seats 6; v229
halftracks each carry a pio_at; Japanese AA and rocket guns crewed; the five second-pass cards spawn as listed.

Tags: [I] the name-prefix fixes (eng elite_tankman, jap elite_vehicle_supporter, usa para3_asst) are the only
candidate by name, not proven intent; the eng tank crew role of the added man is not checked.

Open questions for the owner:
- Imperial guard defensive squad (jap): c2 was never set (since "Start"); fixed to spawn the same men. Was a sixth
  member type meant at c2? (owner: "probably not"; unchanged.)
- 47 defines glue ")" to the last member (e.g. v229 "mp/%s/%n1) %c1 ("). The engine then never closes the group, so
  in multi-group cards a later vehicle may be linked as cargo of the earlier one (mp_player.cpp:175-215) [I].
  Proposal: game-run sturmkampfgruppe_hero first, then add spaces before ")". Held.
- Beutepanzer T-34/85: if riders were wanted too, add tankman:4 or Ost riders; the 4 rider seats are empty now.
- Price comments of the changed hero cards are stale (notes/robz-hero-names.md section 6); pricecalc to be run again.

## 0zv. Shrapnel rounds, stage 1 (Soviet 76 mm, Italian, Japanese 75 / 105 mm); KT-28 speeds; canister follow-ups

Owner, 2026-11-29, word for word as the records give them:
- Loads: S1 "yes" (by year). Head pierce: S8 "use the penetration you made for the canister balls" (as quoted in the
  gun file comments). BT-7A load 10: S6 (no wording in the record).
- KT-28 speed: "use goh".
- A, regimental canister: "add canister data". B, canister speed: "use hortens speed". C, men lying down: "same".
  D, 105mm_type91_2 stage-1 round: "yes".
- 30.4 canister loads: "as reccomended".
- Set 32: "32.1 drop canister off of it / 32.2 drop the zis then / 32.3 recommended / 32.4 drop it".
Records: E:\arsenal-tmp\wave7\shrapnel.records.md (stage 1 build, held loads, KT-28 speed, answers A-F, wave 7
follow-up 30.1-30.4 and Set 32, coordinator follow-up on supply and ring raise). Design: notes/robz-shrapnel-design.md
(sections 9 and 10). Status: loose tree only, not run in the game. Every behaviour is [T].
Where a later follow-up changed an earlier figure, the table shows the value now, with "was".
Changed later by 0zzi (T-49): the 8 shrapnel_tail_* files lose {speed 0} and get {radius 0.01}.

How it works: every round has a fixed time fuze. The shell is a real bullet (head pierce 3 mm, healthDamage 500); its
tail fx emits an invisible carrier at the muzzle, 100 m/s along the launch line, on the shell's arc. At 0.892 s
(89.17 m game) the carrier bursts: 19 rings x 2 layers of chance blasts (the canister ring handlers) to the last ring
at 139.8 m; the carrier is deleted at 1.45 s. Zone 89.2-180 m: Z = 45 + 275 / 6 = 90.8 m (range_scale group
"shrapnel" {aim zone}; field guns 275 m = 300 yd real lethal depth). Head pierce {0 3} {16 2} {32 1} (S8).

Rounds:

| round item                 | gun file(s)                                                 | shell                           | years      | mass | balls               | burst | zone     | pierce | tags                |
|----------------------------|-------------------------------------------------------------|---------------------------------|------------|------|---------------------|-------|----------|--------|---------------------|
| bullet76 rus shrapnel      | 76mm_zis3, _zis3_vet, _f32, _f34, _f34_vet, _zis5_vet, _l11 | Sh-354 (6.5 kg)                 | by unit    | 8.2  | 260 x 11 g          | 89.2  | 89.2-180 | 3      | balls [R], mass [I] |
| bullet76 rusreg shrapnel   | 76mm_kt26, 76mm_m43                                         | Sh-354, regimental              | one / 1943 | 8.2  | 260 [I]             | 89.2  | 89.2-180 | 3      | round [I]           |
| bullet76_rus shrapnel      | 76mm_1909                                                   | Sh-354 (USh-352)                | one        | 8.2  | 260 x 11 g          | 89.2  | 89.2-180 | 3      | [R] [I]             |
| bullet75_ita shrapnel      | 75mm_m75_27                                                 | granata a pallette              | one        | 8    | 260 x 12 g          | 89.2  | 89.2-180 | 3 [I]  | balls [R]           |
| bullet75 jap shrapnel      | 75mm_type90                                                 | 75 mm shrapnel                  | one        | 9    | 260 [I]             | 89.2  | 89.2-180 | 3 [I]  | listed [R]          |
| bullet105 jap shrapnel (D) | 105mm_type91_2                                              | 105 mm shrapnel, name not found | one        | 20.1 | 260 [I] (76 mm set) | 89.2  | 89.2-180 | 3      | mass, tags [I]      |

75 mm pierce: no 75 mm canister exists; taken as the 76 mm ball (same ball class, similar speed; study 9.3 starts 45
and 76 mm at 3) [I]. Rings and chances [I].

Gun blocks {parameters "shrapnel"} (range and speed = the gun's HE values; gravity = the HE gravity of the gun's
preset; carrier G = 9.81 x gravity x (100 / speed)^2, the shell's arc at 100 m/s):

| gun file                                   | range | speed            | gravity                          | carrier                  | carrier G            | ring raise                                   |
|--------------------------------------------|-------|------------------|----------------------------------|--------------------------|----------------------|----------------------------------------------|
| 76mm_zis3, 76mm_f32, 76mm_f34              | 180   | 680              | 1.5 (range_short; was 10)        | shrapnel_carrier_76      | 0.3182 (was 2.1215)  | 1 m = offset 0 0 20 (was 0 0 1 = 5 cm)       |
| 76mm_zis3_vet, 76mm_f34_vet, 76mm_zis5_vet | 190   | 680              | 1.5 (was 10)                     | shrapnel_carrier_76      | 0.3182 (was 2.1215)  | 1 m (was 5 cm)                               |
| 76mm_l11                                   | 180   | 615              | 1.5 (was 10)                     | shrapnel_carrier_76l11   | 0.3891 (was 2.5937)  | 1 m (was 5 cm)                               |
| 76mm_kt26                                  | 180   | 370 (GoH Sh-353) | 4 (range_light_howitzer; was 10) | shrapnel_carrier_76reg   | 2.8663 (was 7.1658)  | 0.5 m = offset 0 0 10 (was 0 0 0.5 = 2.5 cm) |
| 76mm_m43                                   | 180   | 262              | 4 (was 10)                       | shrapnel_carrier_76reg43 | 5.7165 (was 14.2911) | none                                         |
| 76mm_1909                                  | 180   | 385              | 1 (its file sets 1.0)            | shrapnel_carrier_76mtn   | 0.6618               | 1 m (was 5 cm)                               |
| 75mm_m75_27                                | 180   | 502              | 1.5 (was 10)                     | shrapnel_carrier_75ita   | 0.5839 (was 3.8928)  | 1 m (was 5 cm)                               |
| 75mm_type90                                | 180   | 680              | 1.5 (range_medium; was 10)       | shrapnel_carrier_75jap   | 0.3182 (was 2.1215)  | 1 m (was 5 cm)                               |
| 105mm_type91_2 (D)                         | 190   | 546              | 4 (range_grazing_howitzer)       | shrapnel_carrier_105jap  | 1.3163               | 0.5 m = offset 0 0 10                        |

Gravity "was 10": the stage-1 build took 10 as the HE gravity; the guns' HE gravity is their preset's (eBullet.cpp:
303-311, eStuffWeapon.cpp:504-505); fixed in the KT-28 pass. Ring raise "was": the offset is in engine units of
1/20 m (eIA_GameEntity.cpp:362-365); fixed in the coordinator follow-up (266 ring lines). Burst point unchanged.

Loads (shrapnel and canister out of HE, every total kept; HE before = after the canister build of 0zp):

| unit def (entity/-vehicle/)                     | year    | HE before -> now                                        | shrapnel | canister now  | total     |
|-------------------------------------------------|---------|---------------------------------------------------------|----------|---------------|-----------|
| cannon/zis3/zis3_41                             | 1941    | 3 -> 4 (was 1; +3 back from canister, Set 32)           | 2        | 0 (was 3)     | 6         |
| cannon/zis3/zis3, zis3_42, zis3_guard           | 1942-43 | 3 / 6 / 3 -> 5 / 8 / 5 (was 2 / 5 / 2; +3 each, Set 32) | 1 each   | 0 (was 3)     | 6 / 9 / 6 |
| tank_light/su76/su76, su76_guard                | 1942-43 | 22 -> 22 (was 19; +3, Set 32)                           | 3 each   | 0 (was 3)     | 25        |
| tank_medium/t34_0, t34_41                       | 1940-41 | 55 -> 51                                                | 4 each   | 2             | 57        |
| tank_medium/t34_42/t34_42, t34_42m              | 1942    | 71 -> 69                                                | 2 each   | 4             | 75        |
| tank_medium/t34_2/ot34_2                        | 1943    | 61 -> 60                                                | 1        | 4             | 65        |
| tank_medium/t34_2/t34_2 (held, then done)       | 1943    | 61 -> 60                                                | 1        | 4             | 65        |
| tank_medium/t34_2/t34_2_guard (held, then done) | 1943    | 57 -> 56                                                | 1        | 4             | 61        |
| tank_heavy/kv1_41/kv1_40, kv1_41                | 1940-41 | 78 -> 74                                                | 4 each   | 2             | 80        |
| kv1/kv1, kv1_42, kv1_41/kv1s, kv1s_42           | 1941-42 | 77 -> 75                                                | 2 each   | 4             | 81        |
| kv1/kv1_guard, kv1_41/kv1s_guard                | 1941-42 | 73 -> 71                                                | 2 each   | 4             | 77        |
| tank_light/bt7a/bt7a (rusreg)                   | one     | 75 -> 61 (was 65; 4 to canister, 30.4)                  | 10 (S6)  | 4 (new, 30.4) | 75        |
| cannon/m37/m43 (rusreg)                         | 1943    | 6 -> 4 (30.4 took 2 to canister, 32.1 gave them back)   | 2        | 0 (was 2)     | 6         |
| cannon/76mm_m1909/76mm_m1909_fin                | one     | 100 -> 98                                               | 2        | -             | 100       |
| cannon/cannone7527/cannone7527                  | one     | 35 -> 33                                                | 2        | -             | 35        |
| cannon/t90_75m/t90_75m                          | one     | 5 -> 3                                                  | 2        | -             | 5         |
| tank_light/ho-ni/ho-ni1                         | one     | 25 -> 22                                                | 3        | -             | 25        |
| tank_light/ho-ni/ho-ni2 (D, 105 mm)             | one     | 30 -> 27                                                | 3        | -             | 30        |
| cannon/t91_105m/t91_105m (D, 105 mm)            | one     | 8 -> 6                                                  | 2 [I]    | -             | 8         |

The barrage gun 105mm_type91 (filling "bullet105 jap fg") cannot load the 105 mm round.

Resupply (properties/resupply_generic.inc), 12 rows:

| table                                     | item                                            | max    | value |
|-------------------------------------------|-------------------------------------------------|--------|-------|
| truck_ammo_rus_art                        | bullet76 rus shrapnel, bullet76 rusreg shrapnel | 10     | 4     |
| box_ammo_rus_art                          | bullet76 rus shrapnel, bullet76 rusreg shrapnel | 2      | 4     |
| truck_ammo_rus_art / box_ammo_rus_art (A) | bullet76 rusreg canister                        | 10 / 2 | 4     |
| truck_ammo_axm_art, box_ammo_axm_art      | bullet75_ita shrapnel                           | 3      | 2     |
| truck_ammo_jap_art / box_ammo_jap_art     | bullet75 jap shrapnel                           | 10 / 2 | 4     |
| truck_ammo_jap_art / box_ammo_jap_art (D) | bullet105 jap shrapnel                          | 10 / 2 | 6     |

No Finnish rows: bullet76_rus has no resupply rows at all.
Targeting: set/target/ammo.set:433-434 {"shrapnel" {ready_for_shot}} and {"shrapnel" {charging}} after the canister
rules: a gun keeps the round once loaded by hand against men in the open; no plain rule loads it (the brain has no
per-ammo distance test).

### KT-28 speed (owner "use goh")

Gates of Hell set/stuff/gun/76mm_kt26 (used by bt7a and t28): ("velocity m/s" ap(370) apcr(1) he(390) heat(290)); the
ap slot is the Sh-353 shrapnel. GoH writes real m/s, played at 0.75 x; RobZ direct_lowvel takes the real MV x 1.
Gravity keeps the 45 degree range: R45 = 370^2 / (9.81 x 4.0) = 3488.8 m; range 180 kept.

| file                   | key                            | before           | after                                                | source              |
|------------------------|--------------------------------|------------------|------------------------------------------------------|---------------------|
| 76mm_kt26              | speed (all rounds)             | ("speed" s(370)) | ("speed_all" speed(390) apcr(390) fg(390) heat(290)) | GoH 76mm_kt26, real |
| 76mm_kt26              | gravity top level (HE)         | 4.0 (preset)     | 4.4441                                               | keeps R45 3489 m    |
| 76mm_kt26              | heat block gravity             | 4.0 (inherited)  | 2.4573                                               | keeps R45 3489 m    |
| 76mm_kt26              | shrapnel block speed / gravity | 370 / 10         | 370 / 4                                              | GoH Sh-353 370      |
| shrapnel_carrier_76reg | script gravity G               | 7.1658           | 2.8663 (9.81 x 4 x (100/370)^2)                      | follows the block   |

Compare: HE 390 vs M1943 262 and old 370; HEAT 290 vs M1943 311 and old 370.

### Canister follow-ups (changes figures of 0zp)

| gun file                       | canister block                               | speed now                | range                                                           | basis                                                                    |
|--------------------------------|----------------------------------------------|--------------------------|-----------------------------------------------------------------|--------------------------------------------------------------------------|
| 76mm_f32, 76mm_f34             | kept                                         | 680 (was 550)            | 95                                                              | 30.1: v = v_HE x (m_HE / m_canister)^0.25, masses near equal -> HE speed |
| 76mm_f34_vet, 76mm_zis5_vet    | parent block re-listed at the end (+9 lines) | 680 (was 550)            | 95 (before the re-list: 200 and the vet AP table) [V code read] | follow-up job 3, then 30.1                                               |
| 76mm_zis5 (no mod file)        | by {from} the f34 chain                      | 680 [I]                  | 95                                                              | inheritance                                                              |
| 76mm_l11                       | kept                                         | 615 (was 550)            | 95                                                              | 30.2, its HE speed                                                       |
| 76mm_kt26 (A)                  | new                                          | 390 [I] (gun's HE speed) | 95                                                              | "add canister data"; no regimental MV found                              |
| 76mm_m43 (A, then 32.1)        | added, then removed                          | - (was 262 [I])          | -                                                               | 32.1 "drop canister off of it"                                           |
| 76mm_zis3                      | removed                                      | - (was 550)              | - (was 95)                                                      | 32.2 "drop the zis then"                                                 |
| 76mm_zis3_vet                  | re-listed copy removed                       | - (was 550)              | -                                                               | 32.2                                                                     |
| 37mm_l40                       | old block removed                            | -                        | - (was range 100 only)                                          | 32.4 "drop it"                                                           |
| 45mm_20k (_at, _vet by {from}) | kept                                         | 640 (was 550)            | 86.7                                                            | 32.3: AP rule x 0.862                                                    |
| 45mm_m42                       | kept                                         | 735 (was 550)            | 86.7                                                            | 32.3                                                                     |

- New set/stuff/shell/bullet76.rusreg.canister.ammo (A), mass 8.2 as the regimental HE round [I]: the regimental
  filling "bullet76 rusreg" cannot load the divisional "bullet76 rus canister". Carriers fly 100 m/s with gravity 0
  whatever the shell speed, so no ring time changes. Alternative for the owner (A): 550 / 680 x HE = 316 (KT-28),
  212 (M1943).
- B (Horten's Frontline speed) not applied: its canister_shot_18 30 m/s as written (real 40 m/s) is a ball-spray
  tuning, not a muzzle velocity, and the later top-level speed would overwrite the block under AS64 key order [I].
  B's question (take each gun's HE speed) was settled for 76 mm by 30.1 / 30.2 and for 45 mm by 32.3 (AP rule).
- US 37 mm supply fix: set/stuff/shell/bullet37.canister.ammo renamed bullet37.us.canister.ammo, text key
  "bullet37 canister" -> "bullet37 us canister" (usa/shell.inc). A supply zone gives an item only when its file-name
  words hold the weapon's filling words (eSupplyZoneExtender.cpp:330, :391) [V code]; the old name had no "us", so
  the US 37 mm guns (M3, Stuart, Grant, Greyhound, WC-55) were never refilled. Now refilled up to each unit's stowage.
- Supply vs removed canister (was an open item): ZiS-3 and M1943 get no canister from supply, since they are the main
  gun of all 9 units that mount them and those defs hold no canister (the main gun takes at most the def's own stock,
  eActorWeaponry.cpp:173-182, :394-400) [V code]. unitcheck: 47 units, 0 load fails, 0 canister that can reach a gun
  without a block. No change.

### Test set 30.3 (blast test range sub-mod only; no RobZ file)

Edits only E:\RobZ Realism\robz blast test range\. Build script build\fuze_test.js (plan / --write, idempotent).
New stuffs cumulative_launcher, cumulative_charge, robz_test_pierce; rounds bullet37.us.robz_test_{air,trace,steep,dud};
tails, carriers, pierce entity and pointer; set/interaction_entity/robz_test_fuze.inc; entity.set. Edited 37mm_m3 (+4
robz_test_ blocks), the 0.mi start trigger (+16 inventory adds, 5 of each round per lane gun), build/post.js.
Test sheet notes/robz-shrapnel-fuze-test.md. Risk: dud none; air (T1) lower, owner from the generator [I]; trace /
steep (T2) higher, the script-spawned pierce entity has no owner (null-owner paths guarded by code read [I]).

What it does to play [T]: Soviet 76 mm divisional, tank and regimental guns, the Finnish 76 K/02, the Italian 75/27,
the Japanese Type 90 and the Ho-Ni I / II and Type 91 direct-fire 105 mm get a few shrapnel rounds by year, out of HE.
Loaded by hand, the round bursts 89 m out and kills men in the zone up to 180 m; aimed under 89 m it gives no rings
(only the head). The KT-28 fires HE at 390 and HEAT at 290 m/s (was 370 for all) and carries 4 canister. ZiS-3,
SU-76, M1943 and 37/40 no longer have canister; the 76 mm long guns' canister leaves at the HE speed; 45 mm canister
640 / 735 m/s; US 37 mm guns refill canister from supply.

Proof (scratch, not in game): shrapnel check.js PASS (13 gun blocks incl. 105mm_type91_2, the arc check: shrapnel
gravity = HE gravity x (shrapnel speed / HE speed)^2, 71 files CRLF and balanced braces, unit totals against git
HEAD); unitcheck PASS; rangescale check exit 0 (canister rows ok at 95 / 86.7 / 78.3; 76mm_kt26 and 76mm_m43 ok;
105mm_type91_2 direct_lowvel ok at 190); ialint RobZ exit 0, STATS 95 / 6 / 339 (the change from 102 / 6 / 338 came
from another job's tank.inc edit); tools rangescale test/run.sh 137 passed.

Needs a game run [T]: the tail's first emission tick and the carrier's speed after spawn (a tick of 20-65 ms moves a
ring 2-6.5 m); the carrier arc against the shell; the AI aim of the KT-28 at the base speed 390; the ring raise of
76reg (0.5 m) and 76reg43 (none), set for the old g 10 arc (the arc now tops at about 1.2 m and 2.3 m over a 180 m
aim) [I, T]; the range_grazing_howitzer {curve "gun_medium"} may bend the 105 mm shell away from the carrier's
parabola [I, T]; the vehicle brain weighs 4 ammo types per gun, the ZiS-3 had 7 at the build (canister
removed since, 32.2) [T]; fuze test lanes (30.3).

Open questions and limits:
- Head pierce: literal S8 drops to 1 mm past 32 m, so the head reaching the zone pierces 1 mm; owner may want a flat 3.
- Prone men (S3): was open; closed by C "same": rings hit lying men with the canister blast shield factor.
- The air puff (design 3.3) is not built: no Color-key pattern for a delayed show was found [T].
- robz_shrapnel_carrier_stopped_before_burst fires on every shot aimed under 89 m (normal, but noisy).
- Guns that load a shrapnel round with no block (head only, no rings; no unit gives them the item): 75mm_m75_18,
  _m75_32, _m75_34, 75mm_type3, np_76mm_f22 (static check in check.js).
- E / F (pseudo time fuze by traced-back vector, pierce entity at the burst point): findings, not built. The pierce
  needs eDamageCumulative.cpp:32-57 and is unsafe four ways (no moving spawn, one bullet on the axis, no inflictor on
  a script spawn [I, crash risk], stuffs cumulative_launcher / cumulative_charge missing in AS2 data, null deref
  :37-39). Next step: one in-game probe (the 30.3 test set). Historical burst settings [I, not fetched]: about 50 m
  real interval, height about 3 thousandths of the range.
- Stage 2 (howitzers): not built (design section 10).
- No unit carries the regimental canister except the KT-28; the divisional canister on other units comes through
  resupply (study 10).
- MCP text tools/mcp/tools/mod.js rsCalcText prints "Game range -" for a zone group (tools repo).
- Ring kills credit nobody and hit own men (as the canister rings, 0zp).

## 0zu. Calliope rocket ranked below its 75 mm AP against armour; Goliath charge gets the class shell_maximum

Owner, 2026-11-29: "lower calliope rocket below its ap specifically" (Q-01); "fit it into where it would fit" (Q-30,
Goliath). Records: E:\arsenal-tmp\wave7\smalla.records.md; scripts and proof in E:\arsenal-tmp\wave7\smalla\
(originals in orig\). Status: loose tree only, not run in the game [T].

| file | key | before | after | basis |
|-|
| set/target/ammo.set :940 | armoredcar, row 1 | (none) | {"calliope" {disable}} | break to 2nd block [V] |
| set/target/ammo.set :1221 | light_tank, row 1 | (none) | {"calliope" {disable}} | same |
| set/target/ammo.set :1500 | tank, row 1 | (none) | {"calliope" {disable}} | same |
| set/target/ammo.set :1796-1806 | new blocks armoredcar, light_tank, tank | (none) | {"calliope"} | priority 0 |
| Calliope rocket vs tank | priority ready / charging / idle | 212 / 170 / 128 | 0 / 0 / 0 | ammorank.js |
| Calliope rocket vs light_tank | same | 205 / 173 / 140 | 0 / 0 / 0 | ammorank.js |
| Calliope rocket vs armoredcar | same | 208 / 172 / 136 | 0 / 0 / 0 | ammorank.js |
| 75 mm M61 APCBC (unchanged) | tank / light_tank / armoredcar | 197-111 / 200-135 / 201-131 | same | ammorank.js |
| 75 mm HE (unchanged) | tank / light_tank / armoredcar | 87 / 111 / 107 | same | ammorank.js |
| set/stuff/reactive/goliath.ammo :3 | {tag} (added) | no class | {tag "shell_maximum"} | 100 kg, Sd.Kfz. 303b |
| Goliath vs tank | ammo.set priority ready / charging / idle | 87 (shell fg) | 213 / 171 / 129 | ammorank.js |

Basis, Calliope: eTargetSelectAmmo.cpp:39-111 (first matching rule of a block wins; {disable} = break out of the
block, the next block of the same class is tried), :121-183 (priority = rows from the end of the block, catch-all
-1); eVehicleBrain.cpp:375-428 (highest priority over all weapons wins). The tag "calliope" comes from the file name
(eStuffs.cpp:194); only reactive/calliope.ammo and calliope.weapon carry it (mod tree and vanilla gamelogic.pak).
Basis, Goliath: the mod's unit is sdkfz303 with {mass 100}, the 100 kg load (owner, 0zo "Use the 100 kg Goliath
load"; Gates of Hell goliath.100kg mass 100 [G, per 0zo]); Sd.Kfz. 303b carried 100 kg, 303a 75 kg, 302 60 kg [K,
Wikipedia "Goliath tracked mine", high]. Any of these is far above the filler of a 150 mm HE shell, so the charge
fits the top class shell_maximum, as the 150 mm+ HE shells and rockets (0zs sections 2 and 4) and the bomb-tagged
rockets (sturmtiger, 20cm / 30cm rockets, panzerwerfer42). Tag only; no flag name added.

What it does to play [T]:
- The Sherman Calliope fires AP (and HE) at tanks, light tanks and armoured cars first; the rockets only when the gun
  has no usable round or is busy. Other rockets, and the Calliope against men, cars and guns, are unchanged.
- A Goliath direct hit on a vehicle runs the shell_maximum fg blocks (armoured car and light tank destroyed, medium /
  heavy tank spall, crew, fire rolls), the tank.inc spall cook-off rows and the cannon.inc turret tear; the AI ranks
  it with "shell_maximum fg" against armour. Blast and mass unchanged.

Static checks (scratch E:\arsenal-tmp\wave7\smalla):
- ammorank.js (guard robz_ammorank_parse): all 489 ammo files (mod + vanilla) x 7 classes x 3 states, before / after:
  only the Calliope rows differ (rank.before.txt / rank.after.txt).
- edit_ammoset.js (robz_calliope_edit_anchor), fix_cite.js (robz_calliope_cite_count), edit_goliath.js
  (robz_goliath_edit_anchor): exact anchors counted, CRLF and brace checks. These four names are guards in the scratch
  scripts, not ROBZ-ALERT lines in the mod.
- ialint STATS 102 flag names, 6 able names, 338 handler names, output identical before / after.
- git ls-files --eol: both files i/lf w/crlf; no lone LF; no byte above 127 in ammo.set.

## 0zt. Armour split into the real plates from Gates of Hell; cast factor, mantlets, gun barrel and track pass

Owner, 2026-11-29, the governing words (word for word, as the records give them):
- "split them, give me some outlines of specific models if you aren't 100 percent sure" (in short: "split them").
- "Assume goh is right" (a Gates of Hell plate figure wins over book figures and over today's mod value).
- "If versions are different and the only option in robz then just bring the info over and note it".
- "Spaced plates are their own thing."
- "Build the cast factor in but comment it".
- Mantlet, first rule: "The mantlet should assume the full thickness over both sections. Otherwise things like heat
  over perform. This should be noted where the mantlet gains thickness".
- Mantlet, later the same day (changes the first rule): "Okay if heat is not an issue  and there is a plate behind
  the mantlet then use layered plates and move the mantlet to gun group , remove it from the spalling."
- Tiger II veteran and ace: "3 split them". Gun barrel pass: "4 change it".
- Later the same day (defpass, sections 17 and 18): cast formula "As recommended"; turret_drive "3.2 0" and "0 for
  now store otherwise"; Brummbar mantlet "3.3 as the rules declared"; tracks "5.2 change to gates"; T-60 rear
  "5.5 rec"; inner walls "5.9 remove inner wall if pen is the same". Mantlets with no plate behind: "3.1 it should be
  treated as turret" (decided; built later the same day, Wave 7b, section 19).
Status: loose tree only, not run in the game [T]. Static proof only (armour tables, check scripts, ialint).
Commits: the wave 5 parts (panther, tiger1, t34, pz4hetzer) and the panther wave 6 follow-up are in the mod repo
commit 9bb03fde2. The wave 6 parts and the gun barrel pass (tank_unarmed.ext) are in the loose tree, not committed.

Changed later the same day (the sections below stay as written; these are the current state):
- Section 19 (Wave 7b): decision 3.1 built (no-plate mantlets tagged turret), turret_drive on its own 0 mm area in
  all 241 defs (supersedes the part C description in section 18), damage counter case (b) only. mantletB: the four
  "mantled" mantlets 45 / 30 and gun group, pz6e_hun pair 129.3, per-unit tracks (section 17); Q1 and Q2 of the
  mantlet job closed.
- 0zx (small plates): t34_2 turret2 top 12.1 -> 12.2 (all 3 defs; sections 3 and 18); pz6h turret2 is now zip1, 5
  all (was 100 / 26 / 82 / 82 / 82 / 26); cupolas built: pz6e 73.2 / 34.0 top, pz6h 73.2 / 21.5 top, pz6bh 150.0 /
  34.0 top / 20.7 bottom, is2 83.8 / 25.0; pz2l shield1 20 built; mk7 zipl1 / zipr1 6 -> 4 and a new detail1 4; mk3
  zipr1 6 -> 4; mk2a shield1 / shield2 22 -> 25; Cromwell armor1 / armor2 built on all four; Brummbar shield1/2 built
  as spare road wheels at 20 [I]; ot34_2 has fenders and fuel tanks; hetzer_ger2 mantlet rear went 15 -> 48.4 ->
  53.0 (the file matches the glance row now).
- 0zzd (W5): the spall_turret blocks with the mantlet_gun test (tank.inc :977 / :1027 / :1062, :979) are gone, and
  "pierce a mantlet on an untagged tank: spalling ... as before" no longer holds (a pierce rolls no spall). Still
  true: mantlet_gun leaves the spall gate, gun break only.
- 0zze (W12): tank/safeties/blast_safety.inc is no longer included, so the blast_safety.inc:1030 turret test cited
  here no longer runs.
- mantlet_gun is treated three ways in the records: gun group for spall (here, 0zzd), a main plate for the shatter
  roll (0zzb rule R1), no wear pool (0zze). Flagged for the owner, not changed.
- 0zzh (wave 11 splits, owner "40.1 approved"; IS-2 "46.1 a" 2026-11-30): section 14 pz3_m (pz3_m_body.inc) macro
  body 50 30 50 0 -> 50 0 50 0; body1 right (rear overhang floor) 16, body1 bottom and body2 top (inner faces) 22 ->
  0.1, body2 right (glacis) 30 -> 25 by form b (pz3_m__body1/2.vol, 8 SIDE bytes each); pz3j, pz3_l and pz3_m_flamer
  (other models, not changed in section 14) are now split. Section 15: is2 (6) body1 right 117.4 -> 94.7 (straight
  nose glacis, cast 100); isu122 (4) macro front 90 -> 0, so body5 front 65 and body3 front 20 (own was 10) are read;
  is1 / is122 and isu152 (not covered in section 15) are now split, isu152 mantlet 60 -> 94.7 (layered).
- 0zzh also splits jagdpanzer_iv_l48 (layered mantlet 80 -> 68.0), pz6e_hun / pz6e_hun_vet (hull and turret to the
  pz6e figures) and pzkpfw38t_aufk; 0zzg moves the is122.mdl hull, turret and mantlet volumes to the IS-1 places and
  gives pzkpfw38t_aufk a real barrel volume.

How it is done:
- Figures: [G] = the Gates of Hell .ext of the same tank (or the named other version), real nominal mm entered 1:1.
- Cast: a part Gates of Hell marks `{CastSteel F}` was first entered as nominal x F, one decimal (F = 0.8063 almost
  everywhere; the Cromwell volumes carry their own F). Comment form, so a script can recompute it:
  `cast: nominal 130 mm x 0.8063 (Gates of Hell cast-steel factor) = 104.8`. Since defpass part A (owner: "As
  recommended", section 18) it is N x min(1, (F - 0.0197) + 0.0016 x N), one decimal (the Gates of Hell cast factor
  at a 75 mm shell): 130 -> 129.3. The cast figures in sections 1-15 are the new ones, the flat-factor one as "was".
- Form (a), data only: the class macro's side (and top) argument set to 0 in the def, so the volume's own {thickness}
  slots (the Godny per-volume blocks) are read. Form (b): .vol SIDE bytes re-tagged to a free slot through the repo
  model core (vol.volSides), or a volume renamed (vol.rename). Form (c): a new thin volume; not built in this topic.
- Macro 0 is proven [V]: E:\arsenal-tmp\wave5\armour\MACRO0.md (ePenetration::GetThickness
  eGameEntityArmor.cpp:89-141: the own slot is replaced only "if (area != 0.0f)"; side arg = left and right, top
  arg = top and bottom). Not copied here.
- Internal boxes: turret_drive (Box, tank_unarmed.ext:252) matches "turret*" and reads 0 once that side is zeroed;
  every part pinned it in the def at what it read before. Each part's check script proves no slot under a zeroed
  side is unset. Superseded by part C (section 18): turret_drive own slots 0 on 38 defs / incs, the old value kept
  in the line comment; the "pinned" turret_drive rows in sections 1-15 show the state before part C.
- Every changed block carries a dated comment: `; 2026-11-29 (owner: "split them", armour split; "Assume goh is
  right"): <plate>, <what>, [G] <goh file:line>; was <old>`.
- Proof in every part: ialint "STATS 102 flag names, 6 able names, 338 handler names" before and after; all files
  CRLF kept, no lone LF, braces and parens balanced, cp1251 bytes identical.
- Gun rows: where a part's before / after tables show gun 35 -> 25 or 45 -> 30, that is the gun barrel pass
  (section 16) in the shared class macros, not the part.
- Paths in the tables are relative to `resource/entity/-vehicle/` unless named otherwise.

Records merged (15): E:\arsenal-tmp\wave5\armour\ panther, tiger1, t34, pz4hetzer; E:\arsenal-tmp\wave6\armour\
jpz4, pz2, uslight, stug, brit, pz1, cromwell, pz4b, czsov, pz3, is (each <name>.records.md). Shared brief:
E:\arsenal-tmp\wave6\BRIEF.md. Outlines: notes\robz-armour-split-outlines.md.
Records merged later (2): E:\arsenal-tmp\wave6\mantlet.records.md (mantlet job, section 1),
E:\arsenal-tmp\wave7\defpass.records.md (parts A-F: A in place in sections 1-15, D in section 17, B C E F in 18).

### 1. Panther G, Jagdpanther, Tiger II H (records: panther, wave 5 and its wave 6 follow-up)

Defs: P5 = tank_medium/pz5g/pz5g.def, pz5g_ger2.def, tank_medium/pz5g_veteran/panther5g_hungarian.def, pz5g_ace.def,
pz5g_veteran.def (5); JP = tank_medium/jagdpanther/jagdpanther_body.inc (jagdpanther, jagdpanther_ss),
jagdpanther_vet.def (3); T2 = tank_heavy/pz6bh/pz6bh_body.inc (pz6bh, pz6bh_ss), pz6bh_ger2.def (3); wave 6 adds
tank_heavy/pz6bh_vet/pz6bh_vet.def, pz6bh_ace.def. Same versions in Gates of Hell (panzer5g, jagdpanther, tiger2h).

| file                 | key (volume slot = plate)              | before                                                     | after                                                       | basis                                                        |
|----------------------|----------------------------------------|------------------------------------------------------------|-------------------------------------------------------------|--------------------------------------------------------------|
| P5                   | armor_heavy_advanced call              | body_mm(82 50 40 17) body2(82 40 40 17) body3(62 40 40 25) | body_mm(82 0 40 0) body2(82 0 40 17) body3(62 0 40 0)       | form a, MACRO0.md                                            |
| P5                   | body1 left = lower hull side           | 50                                                         | 40                                                          | [G] panzer5g.ext:42 body1 base 40                            |
| P5                   | body1 right = lower glacis             | 50                                                         | 52                                                          | [G] panzer5g.ext:43 "Lower Nose"; own 62 -> 52               |
| P5                   | body1 bottom = belly                   | 17                                                         | 25                                                          | [G] panzer5g.ext:46 (rear belly 16 :65 shares); own 30 -> 25 |
| P5                   | body1 top (inner face, 0 % exposed)    | 17                                                         | 0.1                                                         | Godny own value, "inner wall"                                |
| P5                   | body2 left / right = upper side        | 40                                                         | 50                                                          | [G] panzer5g.ext:50 body2 base 50                            |
| P5                   | body3 left / right = rear upper side   | 40                                                         | 50                                                          | [G] panzer5g.ext:69 engine2 base 50                          |
| P5                   | body3 top = engine deck roof           | 25                                                         | 16                                                          | [G] panzer5g.ext:71; own 17 -> 16                            |
| P5                   | body3 bottom (inner face)              | 25                                                         | 17                                                          | Godny own value                                              |
| P5                   | armor_mantlet t, all slots, CAST       | 110                                                        | 105.9 (was 88.7)                                            | [G] panzer5g.ext:89-90 nominal 110, cast formula             |
| P5                   | shield* (Schuerzen, fenders)           | 8                                                          | 5                                                           | [G] panzer5g.ext:7, :15-26                                   |
| JP                   | armor_spa_heavy armor()                | 80 50 40 25                                                | 80 0 40 0                                                   | form a, MACRO0.md                                            |
| JP                   | body1 left = lower hull side           | 50                                                         | 40                                                          | [G] jagdpanther.ext:39 body1 base 40                         |
| JP                   | body1 right = lower glacis             | 50                                                         | 50                                                          | [G] :40 (own 60 -> 50, now shown)                            |
| JP                   | body1 bottom = belly                   | 25                                                         | 25                                                          | [G] :43 (own 30 -> 25, now shown)                            |
| JP                   | body3 top = engine deck roof           | 25                                                         | 25                                                          | [G] :69 (own 17 -> 25, now shown)                            |
| JP                   | body1 top, body2 right, body2/3 bottom | 25/50/25/25                                                | 0.1/10/17/17                                                | inner faces, Godny own values                                |
| JP                   | shield* (Schuerzen)                    | 10                                                         | 5                                                           | [G] jagdpanther.ext:7, :14-23                                |
| T2                   | armor_heavy_advanced call              | turret(185 80 80 40) body_mm(150 80 80 40)                 | turret(185 0 80 40) body_mm(150 0 80 0)                     | form a, MACRO0.md                                            |
| T2                   | body1 right = lower glacis             | 80                                                         | 100                                                         | [G] tiger2h.ext:45 "Lower Nose"; own 120 -> 100              |
| T2                   | body1 bottom = belly                   | 40                                                         | 25                                                          | [G] tiger2h.ext:48 (engine1 :66 also 25); own 40 -> 25       |
| T2                   | body1 top (inner face)                 | 40                                                         | 0.1                                                         | Godny own value                                              |
| T2                   | turret right = turret front roof       | 80                                                         | 40                                                          | [G] tiger2h.ext:82 turret1 top 40                            |
| T2                   | shield* (skirts, fenders; body.inc)    | 8                                                          | 5                                                           | [G] tiger2h.ext:7, :20-29                                    |
| pz6bh_ger2.def       | shield args                            | 8                                                          | 5                                                           | [G] tiger2h.ext:20-29 (missed in wave 5)                     |
| pz6bh, _ss, _ger2    | turret_drive (own block)               | read 0 left / right after wave 5                           | 80 {front 185} {top 40} {bottom 40}                         | pinned at the before reading 185/40/80/80/80/40              |
| pz6bh_vet, pz6bh_ace | body3 own block, macro body3()         | body3(100 80 80 40)                                        | body3(100 80 80 0); own 80 {front 100} {top 40} {bottom 25} | "3 split them"; face map faces.tsv                           |
| pz6bh_vet, pz6bh_ace | belly                                  | 40                                                         | 25                                                          | [G] tiger2h.ext:48                                           |
| pz6bh_vet, pz6bh_ace | skirts (shield args)                   | 8                                                          | 5                                                           | [G] tiger2h.ext:20-29                                        |

Unchanged because today already equals [G]: pz5g glacis 82, turret 100/45/30; jagdpanther glacis and casemate front
80, casemate side 50, roof 25, rear 40; Tiger II glacis 150, sides 80, rear 80, turret front 185. Gates of Hell cast
parts with no RobZ volume: pz5g mantlet2 100 (gun cylinder), pz6bh cupola 150 / top 40, pz6bh mg_port 150.

Mantlets, first rule (wave 6 follow-up A; owner: "The mantlet should assume the full thickness over both sections.
Otherwise things like heat over perform."):

| model              | Gates of Hell base / full                                         | entered                              | was | files                                                                          |
|--------------------|-------------------------------------------------------------------|--------------------------------------|-----|--------------------------------------------------------------------------------|
| jagdpanther        | 120 / 250, rolled [G] jagdpanther.ext:73-77                       | 250                                  | 100 | jagdpanther_body.inc (jagdpanther, jagdpanther_ss), jagdpanther_vet.def        |
| pz6bh (Tiger II H) | 110 / 200, cast [G] tiger2h.ext:96-102                            | 161.3 (200 x 0.8063)                 | 150 | pz6bh_body.inc (pz6bh, pz6bh_ss), pz6bh_ger2.def, pz6bh_vet.def, pz6bh_ace.def |
| pz5g (Panther G)   | 110 one figure, cast [G] panzer5g.ext:88-93 (mantlet2 100 :94-99) | 88.7, no change (105.9 since part A) | -   | none                                                                           |

Status of the rows above: superseded the same day by the layered mantlet rule; see the rows of the mantlet job below
Plates behind the mantlet in Gates of Hell (not added together): Panther G turret front 100 (:76-81) and turret2
front 110 "Behind mantlet hole" (:82-87); Tiger II turret1 front 185 (:79-86); Jagdpanther casemate front (body2
front 80, :46-52).

Mantlet job, layered rule (records: E:\arsenal-tmp\wave6\mantlet.records.md). Owner 2026-11-29: "Okay if heat is not
an issue  and there is a plate behind the mantlet then use layered plates and move the mantlet to gun group , remove
it from the spalling." Not run in the game. Originals: E:\arsenal-tmp\wave6\mantlet\orig\ (67 files, paths under
resource\).
How "plate behind" was decided: E:\arsenal-tmp\wave6\mantlet\behind.js, 7 x 7 rays over the frontal outline of every
mantlet volume, fired from the front along the forward axis (gun at rest). For each ray that enters the mantlet, the
first volume entered after it with >= 1 mm on the struck side (not gun, track, shield, inner volume, other mantlet) is
the plate behind. Output: E:\arsenal-tmp\wave6\mantlet\behind\*.txt. Every built model with a mantlet volume has a
plate behind (78-100 % of rays).

| unit / def                  | volume            | change                                                     | source                                 |
|-----------------------------|-------------------|------------------------------------------------------------|----------------------------------------|
| jagdpanther (3 defs)        | mantlet           | 250 -> 120, layered, gun group                             | [G] jagdpanther.ext:73-77              |
| pz6bh (5 defs)              | mantlet           | 161.3 -> 88.7 (110 x 0.8063 cast), gun; 105.9 since part A | [G] tiger2h.ext:96-102, CastSteel :101 |
| stug3g (3), stuh42 (2)      | mantlet, mantlet1 | 80 -> 50, gun group                                        | [G] stug3g.ext:66-75, stuh42.ext:56-66 |
| 55 other defs (table below) | mantlet           | figure kept, gun group (tag mantlet_gun)                   | model ray check behind\*.txt           |
| tank.inc                    | -                 | mantlet_gun: no spall, gun break only                      | owner 2026-11-29                       |

Rule change (also noted in 0zq): a mantlet with a plate behind it keeps its own Gates of Hell figure (layered) and
counts as gun, out of the spalling; a mantlet with no plate behind keeps the full-thickness rule and stays turret.

Model table (figures as the mantlet job left them; "now" = after defpass parts A and B, section 18):

| model (defs)                                                           | mantlet vol       | plate behind (share)                  | figure before -> after | now       | group              |
|------------------------------------------------------------------------|-------------------|---------------------------------------|------------------------|-----------|--------------------|
| jagdpanther x3                                                         | mantlet           | yes, body2 front 80 (84 %)            | 250 -> 120             | 120       | gun                |
| pz6bh (Tiger II) x5                                                    | mantlet           | yes, turret front 185 (100 %)         | 161.3 -> 88.7          | 105.9 (A) | gun                |
| stug3g x3, stuh42 x2                                                   | mantlet, mantlet1 | yes, body2 front 80 (100 %)           | 80 -> 50 (both)        | 50        | gun                |
| pz6e group x5                                                          | mantlet           | yes, turret front 100                 | 104.8 (kept)           | 129.3 (A) | gun                |
| pz6e_hun, pz6e_hun_vet                                                 | mantlet           | yes, turret1 front 100                | 120 (kept, see Q2)     | 120       | gun                |
| pz6h                                                                   | mantlet           | yes, turret1 front 130                | 104.8 (kept)           | 129.3 (A) | gun (-turret)      |
| pz5g x5                                                                | mantlet           | yes, turret2 front 100                | 88.7 (kept)            | 105.9 (A) | gun                |
| pz4h x3                                                                | mantlet           | yes, turret1 front 50                 | 50 (kept)              | 50        | gun                |
| hetzer, flammpz38, hetzer_ger2                                         | mantlet           | yes, body3 / body front 60            | 48.4 (kept)            | 53.0 (A)  | gun                |
| t34_2 x3                                                               | mantlet           | yes, turret front 42.7 (46.2 since A) | 45 (kept)              | 45        | gun                |
| jagdpanzer_iv x3                                                       | mantlet           | yes, body5 front 75                   | 60.5 (kept)            | 68.0 (A)  | gun                |
| pz2l                                                                   | mantlet           | yes, turret1 front 30                 | 30 (kept)              | 30        | gun                |
| m5a1 x2                                                                | mantlet           | yes, turret1 front 44.4               | 50.8 (kept)            | 50.8      | gun                |
| mk7 x2                                                                 | mantlet           | yes, turret front 16                  | 16 (kept)              | 16        | gun                |
| mk3 x2                                                                 | mantlet           | yes, turret front 65                  | 52.4 (kept)            | 57.9 (A)  | gun                |
| mk2a                                                                   | mantlet           | yes, turret front 60.5 (68.0 since A) | 60.5 (kept)            | 68.0 (A)  | gun                |
| is2 x6                                                                 | mantlet           | yes, turret front 80.6 (94.7 since A) | 100 (kept)             | 100       | gun                |
| isu122 x4                                                              | mantlet           | yes, body5 front 65 (100 %)           | 80.6 (kept)            | 94.7 (A)  | gun                |
| brummbar                                                               | mantlet           | yes, body6 front 100 (97 %)           | 88.7 (kept)            | 250.0 (B) | gun                |
| brummbar_early                                                         | mantlet           | yes, body2 front 100 (78 %)           | 88.7 (kept)            | 250.0 (B) | gun                |
| pz3, pz3_ger2, pz3n x3                                                 | mantlet           | yes, turret1 front 50                 | 30 (kept)              | 30        | gun                |
| pz3_m, pz3_m_ss                                                        | mantled           | yes, turret front 50                  | 30 (kept)              | 30        | gun                |
| pz4g x3                                                                | mantlet           | yes, turret1 front 50                 | 50 (kept)              | 50        | gun                |
| pzkpfw38t_b                                                            | mantlet           | yes, turret front 25 (3 rays)         | 25 (kept)              | 25        | gun                |
| t60                                                                    | mantlet           | yes, turret2 front 15                 | 20 (kept)              | 20        | gun                |
| ot34_2, pz3j, pz3_l, pz3_m_flamer                                      | mantled           | yes                                   | 0 (not edited, Q1)     | 0         | turret (untouched) |
| pz2f, pz1, pz1_ger2, pz1b, pz1b_ger2, cromwell mk_iv / vi / vii / viii | none              | -                                     | -                      | -         | -                  |

Mechanism:
- Volume tags: `{volume "<vol>" {tags "-turret mantlet_gun"}}` after the armour line in each def (stug3g / stuh42
  mantlet1 and pz3_m mantled also get "mantlet"). eTags.cpp:77-104 / :128-137 append tags and remove "-x". The armour
  area is matched on the first tag only (eGameEntityArmor.cpp:480), so armour is unchanged. No new flag name.
- tank.inc damage_process_pierce: report :142-155, gun_hit :162, chain from :164; "turret" :387 is not reached (no
  turret tag); "mantlet" :582 = gun destroy / gun break + fake smoke only. Hetzer mantlets carry tag "gun", so they
  take the `else volume "gun"` branch: also gun only.
- tank.inc damage_process_bullet_hit: spall_turret blocks :977 / :1027 / :1062 now `{if volume "mantlet_gun" {tags
  remove "spall_turret"}` first; spall gate :1092 removes spall_zone (rows from :1117 skipped); per-volume hit row
  :1432 `else volume "mantlet_gun"` = gun break only, before the mantlet turret rows :1439.
- cannon.inc:148 / :219 / :258, penetration_safety.inc, blast_safety.inc:1030 test volume "turret": no longer match.
- A mantlet without mantlet_gun (every other tank in the game) runs as before: :1099 spall_zone, :979 spall_turret,
  :1439.
- Alerts (notes\robz-script-alerts.md section 6.1): robz_mantlet_gun_turret_tag (tank.inc :1095),
  robz_mantlet_gun_no_mantlet_tag (tank.inc :1098).
Proof: applym.write.txt RESULT ok, 67 files; lone LF, braces, parens, cp1251 bytes checked per file; CRLF / high bytes
compared with orig\: 67 files, 0 bad. ialint before / after: STATS 102 flag names, 6 able names, 338 handler names
both; only diff is a line shift of the existing tank.inc "tear_gun" INT_CALL_UNDEFINED (:1648 -> :1676). tablediff
(mantlet\tablediff.txt): 108 slots changed, all mantlet rows of jagdpanther x3, pz6bh x5, stug3g x3, stuh42 x2; 58
units no change; no slot fell to 0, no row added or lost. The first after table of pz6e_ger2 was a bad read (material
default); a rerun matches and is used (bad copy: mantlet\pz6e_ger2.firstrun.json).
Needs a game run [T]: pierce a tagged mantlet (Tiger E, Jagdpanther, StuG G): gun broken / destroyed only; no
"Internal spalling", no crew kill, no turret break; game.log free of unknown condition / tag errors; neither
ROBZ-ALERT line appears. Pierce a mantlet on an untagged tank (e.g. pz4j): spalling and turret rows as before.
Questions (recommendations from the record):
- Q1: ot34_2, pz3j, pz3_l, pz3_m_flamer volume "mantled" reads 0 mm (outside the mantlet area). Recommend: own figure
  (ot34_2 45, pz3 family 30) plus the same gun tag, in a follow-up.
- Q2: pz6e_hun / pz6e_hun_vet mantlet 120 (not split); Gates of Hell base 104.8 (the old cast figure; 129.3 by the
  cast formula, part A). Recommend the same figure as on the other Tiger E defs.
- Q3: stug mantlet1: Gates of Hell has mantlet1 50 with an 80 face not used; base 50 used. Recommend keep 50.
- Q4: out of scope, untouched: pz4j, pz4j_vet, pz5a, jagdpanzer_iv_l48_body.inc (t(80)). Recommend the same check next.

Owner decision 3.1 (2026-11-29), DECIDED, build pending: on mantlets with no plate behind: "3.1 it should be treated
as turret" (hit report line, crew hit, cook-off, turret damage, not the gun path). Today an untagged mantlet carries
only the tag "mantlet" (macro armor_mantlet, properties/tank_unarmed.ext:525-528; armor_spa_mantlet :551-554 and
tank_addon.ext:771-774). Its pierce takes the gun branch tank.inc:582, its hit report is "Hit: Mantlet" :871, its hit
rows are :1439; only the spall rows treat it as turret. Not built: the interaction condition `volume` tests one tag
and `if` has no "or" (eIA_If.cpp:123-170, :202-213), and volume tags cannot change at run time. Ways:
- A (data, recommended): add "turret" to the tags of the three mantlet macros ({tags "mantlet turret"}). Every turret
  test (tank.inc :148 / :387 / :856 / :1411 / :1877-2361, cannon.inc :148 / :219 / :258, penetration_safety.inc x23,
  blast_safety.inc:1030) then runs on it, as pz6h's mantlet ran before this job. The gun-group defs already carry
  "-turret", so they stay gun. Edits shared class macros: needs the coordinator's leave. Check before: that each
  def's "-turret" block is read after the macro, and that mantlet2 / mantled / hole_man volumes on other tanks get the
  same tag per def.
- B (scripts only): an entity tag "hit_turret" set at the top of each handler and every `volume "turret"` test above
  changed to `tagged "hit_turret"`: about 35 edits in 4 shared scripts; the tag may not hold over delayed rows or other
  entities (cannon.inc). Not recommended.
- C: copy the turret branches into the mantlet branches (about 220 lines). Not recommended: the copies drift.
Needs a game run after A: pierce an untagged mantlet (e.g. pz4j): "Hit: Turret ..." line, turret crew / ammo / tear
rows, spall as before.

Engine read behind the rule (follow-up D, report only): eBullet.cpp:666-720 tests every volume a shell meets, nearest
first; :893 takes the armour used from the energy, so the plate behind is tested with what remains; HEAT sets its
reach on the first hit (:800-806) and the jet (eDamageCumulative.cpp:33-57) passes volumes with the same loss.

Left: pz5a.def (other model), wrecks x/pz5g_veteran_x(_xx), x/jagdpanther_x(_xx), x/pz6bh_vet_x(_xx) (no armour
macro). Gun volumes 45 in the shared armor_heavy_advanced body (Gates of Hell 25): the gun barrel pass, section 16.
Belly: one RobZ slot spans Gates of Hell front belly 25 and rear belly 16 (pz5g, jagdpanther); the front figure was
entered. The wave 5 "left as is" for pz6bh_vet / ace and its mantlet questions 1 and 2 are closed by the follow-up.

### 2. Tiger I E and Tiger I H (records: tiger1)

Defs: pz6e = tank_heavy/pz6e/pz6e.def, pz6e_ger2.def, pz6e_hungarian.def, pz6e_ace/pz6e_ace.def,
veteran_tiger/veteran_tiger.def (5, identical edits); pz6h = tank_heavy/pz6h/pz6h.def. [G] tiger1e.ext (E) for
pz6e, tiger1h.ext (H) for pz6h. pz6e: macro sides 0 + own slots; pz6h: macro arguments + turret front 0 with own fronts.

| file     | key                                                   | before                                                   | after                                           | basis                                                                     |
|----------|-------------------------------------------------------|----------------------------------------------------------|-------------------------------------------------|---------------------------------------------------------------------------|
| pz6e (5) | armor_heavy_advanced turret / body_mm / body2 / body3 | 102 82 82 25 / 102 82 82 25 / 62 62 82 25 / 102 62 82 25 | 0 0 82 0 / 102 0 82 25 / 0 0 82 0 / 102 0 82 25 | sides 0 so own slots show [V MACRO0]                                      |
| pz6e (5) | body1 left = lower hull side + glacis                 | 82                                                       | 62                                              | [G] tiger1e.ext:42-44 (base 62, glacis 62)                                |
| pz6e (5) | body1 right = lower nose plate (65 deg)               | 82                                                       | 82                                              | [G] tiger1h.ext:44 "Lower Nose" 82, a different version (H); own 80 -> 82 |
| pz6e (5) | body1 front / rear / belly                            | 102/82/25                                                | same                                            | [G] tiger1e.ext:43, :60, :46                                              |
| pz6e (5) | body2 front = driver plate (9 deg)                    | 62                                                       | 102                                             | [G] tiger1e.ext:51; own 100 -> 102                                        |
| pz6e (5) | body2 left / right = upper side (small)               | 62                                                       | 82                                              | [G] tiger1e.ext:50 base                                                   |
| pz6e (5) | body2 top / bottom = hull roof / -                    | 25/25                                                    | 26/25                                           | [G] tiger1e.ext:52, :54; own 28/28 -> 26/25                               |
| pz6e (5) | body3 left / right = upper hull side                  | 62                                                       | 82                                              | [G] tiger1e.ext:50 (own base 82 now shown)                                |
| pz6e (5) | body4 top = hull roof                                 | 20                                                       | 26                                              | [G] tiger1e.ext:68                                                        |
| pz6e (5) | turret front                                          | 102                                                      | 100                                             | [G] tiger1e.ext:74 (own 100 now shown)                                    |
| pz6e (5) | turret left = turret side                             | 82                                                       | 82                                              | [G] tiger1e.ext:73 base                                                   |
| pz6e (5) | turret right = turret front roof (83 deg)             | 82                                                       | 40                                              | [G] tiger1e.ext:75 roof 40 (late E); own 80 -> 40                         |
| pz6e (5) | turret top / bottom                                   | 25/25                                                    | 40/25                                           | [G] tiger1e.ext:75; own 28/20 -> 40/25                                    |
| pz6e (5) | turret_drive (internal box)                           | 102/25/82/82/82/25                                       | same                                            | pinned in the def                                                         |
| pz6e (5) | armor_mantlet t, CAST                                 | 130                                                      | 129.3 (was 104.8)                               | [G] tiger1e.ext:82-83: nominal 130, cast formula                          |
| pz6e (5) | shield args (mud guards)                              | 8                                                        | 4                                               | [G] tiger1e.ext:7 "mud guards 4mm"                                        |
| pz6h.def | armor_heavy_advanced turret                           | 100 80 80 25                                             | 0 82 82 26                                      | [G] tiger1h.ext:72-75 sides 82, roof 26                                   |
| pz6h.def | turret1 own front (new block)                         | 100                                                      | 130                                             | [G] tiger1h.ext:74                                                        |
| pz6h.def | turret2 / turret_drive own front                      | 100                                                      | 100                                             | kept: turret2 front face is inside; turret_drive internal                 |
| pz6h.def | body_mm (body1: driver plate, upper side)             | 100 80 80 25                                             | 102 82 80 25                                    | [G] tiger1h.ext:50-51                                                     |
| pz6h.def | body2 (glacis, lower side, rear)                      | 60 60 80 25                                              | 62 62 82 25                                     | [G] tiger1h.ext:41, :43, :60                                              |
| pz6h.def | body3 (nose, lower side, rear)                        | 100 60 80 25                                             | 102 62 82 25                                    | [G] tiger1h.ext:41-42, :60                                                |
| pz6h.def | armor_engine t (deck, sides, rear)                    | 10 80 80 25                                              | 10 82 82 26                                     | [G] tiger1h.ext:66-68, :60                                                |
| pz6h.def | armor_mantlet t, CAST                                 | 120                                                      | 129.3 (was 104.8)                               | [G] tiger1h.ext:82-83: nominal 130, cast formula                          |
| pz6h.def | shield args (mud guards)                              | 8                                                        | 4                                               | [G] tiger1h.ext:6                                                         |

Mantlet: Gates of Hell gives ONE figure (130, cast, tiger1e.ext:81-86, tiger1h.ext:81-86), so the full-thickness rule
changes no value; the cast comment on all 6 defs was brought to the exact brief form (comment only). A separate turret
front plate sits behind it (pz6e 100, pz6h 130): not added up. Spaced plates: none (mud guards are own volumes).
Left: pz6h lower nose plate (body3 front, 65 deg face) reads 102, Gates of Hell 82 (tiger1h.ext:44): needs form b.
pz6e_hun.def, pz6e_hun_vet.def (own model pz6e_hun.mdl, no Godny block): not mapped. Wrecks x/pz6e_ace_x(_xx),
pz6h_x(_xx): no armour macro. Tracks 6 (Gates of Hell 30) in the shared macro (30 since section 17). Engine box: no
exposed face. Gates of Hell cast parts with no RobZ volume: cupola 80, hatch 40 (E), hull MG port 100; driver visor 130
(rolled).

### 3. T-34/76 1942 (records: t34)

Defs: tank_medium/t34_2/t34_2.def, t34_2_guard.def, tank_medium/t34_2_ger/t34_2_ger.def (3, identical blocks, all on
t34-76.mdl). [G] -vehicle/ussr/tank_medium/t3476_42/t3476_42.ext (same model year). Gates of Hell's 1942 turret is
cast; the RobZ mesh was not checked for cast or welded [I].

| file   | key                                                    | before (effective)                    | after                                                                                 | basis                             |
|--------|--------------------------------------------------------|---------------------------------------|---------------------------------------------------------------------------------------|-----------------------------------|
| 3 defs | armor_medium args                                      | turret(70 52 52 20) body(45 45 45 20) | turret(0 0 0 0) body(0 0 0 0)                                                         | own plates read, Armor.cpp:135    |
| 3 defs | body1 front (glacis, nose) / left (lower side)         | 45 / 45                               | 45 / 45 (own base)                                                                    | [G] :32, :31                      |
| 3 defs | body1 right (nose beam), CAST                          | 45                                    | 94.7 (was 80.6)                                                                       | [G] :49,53 nominal 100            |
| 3 defs | body1 rear (lower+upper)                               | 45                                    | 40                                                                                    | [G] :70                           |
| 3 defs | body1 top (inner wall) / bottom (belly)                | 20 / 20                               | 0.1 (Godny own) / 20                                                                  | inner face; [G] :34               |
| 3 defs | body2 left/right (upper side)                          | 45                                    | 40                                                                                    | [G] :39                           |
| 3 defs | body2 top (hull roof) / rear (inner bulkhead) / bottom | 20 / 45 / 20                          | 16 / 10 / 16                                                                          | [G] :41, :42, :43                 |
| 3 defs | body3 left/right (engine side) / rear (upper rear)     | 45 / 45                               | 40 / 40                                                                               | [G] :76, :70                      |
| 3 defs | body3 top (engine deck) / front (bulkhead) / bottom    | 20 / 45 / 20                          | 16 / 10 / 13                                                                          | [G] :78, :69,77, :79              |
| 3 defs | body4 (driver hatch) front/sides/top/bottom, CAST      | 45 / 45 / 20 / 20                     | 68.0 (was 60.5)                                                                       | [G] :63-65 nominal 75             |
| 3 defs | body4 rear (inner wall)                                | 45                                    | 0.1 (Godny own)                                                                       | inner face, kept                  |
| 3 defs | turret front/sides/rear, CAST                          | 70 / 52 / 52                          | 46.2 (was 42.7)                                                                       | [G] :89,94 nominal 53             |
| 3 defs | turret top (roof), CAST                                | 20                                    | 12.2 (was 12.1)                                                                       | [G] :90 nominal 15                |
| 3 defs | turret bottom (ring floor), CAST                       | 20                                    | 46.2 (was 42.7)                                                                       | [G] :91 nominal 53                |
| 3 defs | turret1 (ring) front/sides/rear/bottom, CAST; top      | 70 / 52 / 52 / 20; 20                 | 46.2 (was 42.7); 0.1 (Godny own)                                                      | [G] :83-86 nominal 53; inner face |
| 3 defs | turret2, turret_drive (no shape / module)              | 70 / 52 / 52 / 20                     | turret2 46.2 (was 42.7), top 12.1 (the file; part A left it); turret_drive 0 (part C) | same as turret shell              |
| 3 defs | armor_mantlet                                          | 45                                    | 45 unchanged                                                                          | [G] :102, rolled                  |

Cast parts (cast formula, part A; "was" = flat 0.8063): nose beam 100 -> 94.7 (was 80.6); driver hatch 75 -> 68.0
(was 60.5); turret 53 -> 46.2 (was 42.7); turret roof 15 -> 12.2 (was 12.1; turret2 top is still 12.1 in the file);
turret ring 53 -> 46.2 (was 42.7). Gates of Hell's own engine does not use 0.8063 flat (min(1, cs + 0.001238 T -
0.0002628 C + 0.02706 T/C), gohweb GHDMG-39); part A uses the Gates of Hell factor at a 75 mm shell.
Mantlet: [G] t3476_42.ext:101-104 one figure 45, not cast; barrel2 (:105-110) larger face also 45: no change, no
comment. The wave 5 cast comments were brought to the exact brief form (comment text only).
Left: belly rear 13 ([G] engine1 :71) shares the one belly slot (form b/c). Hull MG port ([G] body4 :55-61, 60 / front
70, cast 53.0 / 62.9 by the formula, was 48.4 / 56.4): no volume, form c. Engine area t(45 45 45 20): no Gates of Hell
figure. Mantlet own values (52, rear 15) stay hidden by armor_mantlet 45. Not covered: ot34_2.def (other model
ot34.mdl); wrecks x/t34_2_*.

### 4. Panzer IV H and Hetzer (records: pz4hetzer)

Defs: tank_medium/pz4h.def, pz4h_ger2.def, pz4h_vet.def; hetzer_body.inc (hetzer.def, hetzer_ss.def), flammpz38.def;
hetzer_ger2.def. [G] panzer4h.ext, hetzer.ext (same versions). No class macro or shared file changed.

| file                           | key                                               | before                                | after                                       | basis                                                                           |
|--------------------------------|---------------------------------------------------|---------------------------------------|---------------------------------------------|---------------------------------------------------------------------------------|
| pz4h (3)                       | armor_medium call                                 | turret(50 30 30 10) body(80 30 20 22) | turret(50 30 30 0) body(80 0 20 0)          | macro 0 so own slots count                                                      |
| pz4h (3)                       | body1 side (left/right base)                      | 30 (area)                             | 30                                          | [G] panzer4h.ext:48 body1 base 30                                               |
| pz4h (3)                       | body1 glacis (right slot in the model)            | 30 (area)                             | 20                                          | [G] panzer4h.ext:50 top 20 "Glacis"                                             |
| pz4h (3)                       | body1 belly (bottom)                              | 22 (area)                             | 10                                          | [G] panzer4h.ext:52 bottom 10                                                   |
| pz4h (3)                       | body1 top (hidden join)                           | 22 (area; own 0.1)                    | 22                                          | kept today's value                                                              |
| pz4h (3)                       | body1.vol tris 8,9 lower front 60 deg             | left (30)                             | front (80)                                  | [G] panzer4h.ext:49 front 80; form b                                            |
| pz4h (3)                       | body1.vol tris 2,3 rear belly edge 72 deg         | rear (20)                             | bottom (10)                                 | [G] panzer4h.ext:52; form b                                                     |
| pz4h (3)                       | body2 top (superstructure roof) / bottom (hidden) | 22 (area; own 10) / 22                | 12 / 22                                     | [G] panzer4h.ext:58 top 12; kept                                                |
| pz4h (3)                       | body3 top (engine deck) / sides / bottom (hidden) | 22 (own 8) / 30 / 22                  | 10 / 20 / 22                                | [G] panzer4h.ext:72, :70 engine2; kept                                          |
| pz4h (3)                       | turret / turret1 top                              | 10 (area)                             | 16                                          | [G] panzer4h.ext:79 top 16                                                      |
| pz4h (3)                       | turret_drive (internal box) top/bottom            | 10 (area)                             | 10 own                                      | pinned at the old value (else 0)                                                |
| pz4h (3)                       | shield args (hull + turret skirts)                | 10                                    | 5                                           | [G] panzer4h.ext:7,14-23 spaced, own volumes                                    |
| pz4h (3)                       | mantlet                                           | 50 all slots (area)                   | 50                                          | [G] panzer4h.ext:83-92 mantlet 50, mantlet1 front 50: full rule changes nothing |
| hetzer_body.inc, flammpz38.def | armor_spa_light                                   | armor(60 15 15 6)                     | armor(0 0 0 0)                              | macro 0                                                                         |
| same                           | body2 lower hull sides, CAST                      | 15                                    | 16.4 (was 16.1)                             | [G] hetzer.ext:40,47 cast 20                                                    |
| same                           | body2 front / rear                                | 60 / 15                               | 60 / 20                                     | [G] hetzer.ext:35-36 rolled 60; :71 engine1 base 20                             |
| same                           | body2 belly, CAST / top (hidden join)             | 6 / 6                                 | 8.0 (was 8.1) / 6                           | [G] hetzer.ext:44,47 cast 10; kept                                              |
| same                           | body superstructure sides, CAST                   | 15                                    | 16.4 (was 16.1)                             | [G] hetzer.ext:57,64 cast 20                                                    |
| same                           | body front (upper glacis)                         | 60                                    | 60                                          | [G] hetzer.ext:51 rolled 60                                                     |
| same                           | body roof, CAST                                   | 6                                     | 6.4 (was 6.5)                               | [G] hetzer.ext:59,64 cast 8                                                     |
| same                           | body rear = engine deck slope                     | 15 (as top 6)                         | 8                                           | [G] hetzer.ext:81 engine2 top 8; body.vol tris 4,5 top -> rear (form b)         |
| same                           | body bottom (hidden join)                         | 6                                     | 6                                           | kept                                                                            |
| same                           | body3 gun mount, CAST                             | 60/6/15                               | 53.0 (was 48.4), rear 15 (hidden join)      | [G] hetzer.ext:66-68 body5 cast 60                                              |
| same                           | mantlet t() / own, CAST                           | 60                                    | 53.0 (was 48.4) all slots                   | [G] hetzer.ext:86-109 cast 60                                                   |
| same                           | shield args                                       | 10                                    | 5                                           | [G] hetzer.ext:11-16 "Schurzen"                                                 |
| hetzer_ger2.def                | armor_spa_light                                   | armor(60 15 15 6)                     | armor(0 0 0 0)                              | macro 0                                                                         |
| hetzer_ger2.def                | body1 base / top / bottom                         | 15 area (own 20 / 0.1 / 10)           | 16.4 / 6 / 8.0 (was 16.1 / 6 / 8.1)         | [G] hetzer.ext:40,44,47 cast; top hidden join                                   |
| hetzer_ger2.def                | body2 base / top / bottom / rear                  | 15 area (own 20 / 8 / 10 / 8)         | 16.4 / 6.4 / 6 / 8 (was 16.1 / 6.5 / 6 / 8) | [G] hetzer.ext:57,59,64,81                                                      |
| hetzer_ger2.def                | body3 base / rear                                 | 60 / 15 area (own 0.1)                | 53.0 (was 48.4) / 15                        | [G] hetzer.ext:66-68 cast; rear hidden join                                     |
| hetzer_ger2.def                | mantlet                                           | 70, rear 15                           | 53.0 every slot (was 48.4)                  | [G] hetzer.ext:86-109 cast 60; full-thickness rule (rear 15 -> 53.0)            |

pz4h: Gates of Hell panzer4h.ext has no CastSteel, nothing cast.
Left: tracks 6 (Gates of Hell 20 pz4h, 15 hetzer; 20 / 15 since section 17) and engine 20 in the shared macros. Mixed
slots (larger area wins): hetzer sides cast 16.4 vs the rolled 20 engine part; belly cast 8.0 vs engine1 10; pz4h turret
roof 16 vs the Gates of Hell flat rear roof part 25. Hidden join faces kept at today's values. [T] in game: pz4h glacis
/ belly / lower front shots, hetzer side 16.4, turret_drive def block accepted, no "Incorrect thickness" in game.log.

### 5. Jagdpanzer IV (records: jpz4)

Defs: jagdpanzer_iv.def, jagdpanzer_iv_ss.def, jagdpanzer_iv_vet.def (model jagdpanzer_iv.mdl, byte-identical
blocks). [G] jagdpanzer4_l48.ext (late L/48, 80 front); the early vehicle (jagdpanzer4_l48_early.ext, 60) is named in
the version note. Values are front / top / sides / rear / bottom; "A" = was the body area value.

| file   | key                     | before                     | after                             | basis                          |
|--------|-------------------------|----------------------------|-----------------------------------|--------------------------------|
| 3 defs | armor_spa_heavy armor() | 80 40 20 22                | 0 0 0 0                           | form a, MACRO0.md              |
| 3 defs | body1 casemate upper    | 80 / 22 / 40 / 20 / 22 (A) | 80 / 20 / 40 / 30 / 20            | [G] :54-59 (own base 30->40)   |
| 3 defs | body2 casemate strip    | 80 / 22 / 40 / 20 / 22 (A) | 80 / 0.1 / 30 / 30 / 0.1          | [G] :48-50; inner walls Godny  |
| 3 defs | body3 upper hull        | 80 / 22 / 40 / 20 / 22 (A) | 80 / 20 / 30 / 22 / 20            | [G] :40-43 (own front 60->80)  |
| 3 defs | body4 lower hull        | 80 / 22 / 40 / 20 / 22 (A) | 50 / 20 / 30 / 22 / 20            | [G] :44 lower nose 50, :45     |
| 3 defs | body5 gun housing       | 80 / 22 / 40 / 20 / 22 (A) | 75 (rear 0.1 inner)               | [G] :62-63 body4 "gun tower"   |
| 3 defs | body6 engine upper      | 80 / 22 / 40 / 20 / 22 (A) | 10 / 20 / 30 / 22 / 10            | [G] :76-80 (own top 10->20)    |
| 3 defs | body7 engine lower      | 80 / 22 / 40 / 20 / 22 (A) | 10 / 20 / 30 / 22 / 20            | [G] :69-73 (own bottom 10->20) |
| 3 defs | armor_mantlet t(), CAST | 80                         | 68.0 (was 60.5; cast 75, formula) | [G] :83-85 CastSteel 0.8063    |
| 3 defs | shield args (skirts)    | 10                         | 5                                 | [G] :11-26                     |

Inner faces (0 % exposed) keep the Godny own values; they read 20-22 before through the area.
Left: jagdpanzer_iv_l48 (other model jpz4l48.mdl), wrecks x/jagdpanzer_iv_x(_xx). Gates of Hell body5 "around gun
tower" 100 (20+80, :65-67) has no RobZ volume. Gun 25 / tracks 20 live in shared macros.

### 6. Panzer II F and Luchs (records: pz2)

Defs: tank_light/pz2f/pz2f.def (F), tank_light/pz2l/pz2l.def (L); one def per model. [G] panzer2f.ext, panzer2l.ext
(same versions). No part is cast in Gates of Hell. 2-float turret thickness = front, rest, so turret(0 0) zeroes all
four (eGameEntityArmor.cpp:434-447).

| file | key (volume slot = plate)                 | before                          | after                     | basis                                           |
|------|-------------------------------------------|---------------------------------|---------------------------|-------------------------------------------------|
| F    | armor_light call                          | turret(35 15) body(35 20 15 15) | turret(0 0) body(0 0 0 0) | form a                                          |
| F    | body1 left = hull side / right = glacis   | 20                              | 14.5                      | [G] panzer2f.ext:24 base 14.5, :26 top "Glacis" |
| F    | body1 top = hull roof / deck              | 15                              | 10                        | [G] panzer2f.ext:34 (body2 top 10)              |
| F    | body1 rear = rear plate + belly chamfer   | 15                              | 14.5                      | [G] panzer2f.ext:39 engine1 base 14.5           |
| F    | body1 bottom = belly                      | 15                              | 5                         | [G] panzer2f.ext:28                             |
| F    | body2 front = superstructure front        | 35                              | 30                        | [G] panzer2f.ext:33                             |
| F    | body2 left/right/rear                     | 20/20/15                        | 14.5                      | [G] panzer2f.ext:32 base 14.5                   |
| F    | body2 top / bottom                        | 15/15                           | 10/5                      | [G] panzer2f.ext:34-35                          |
| F    | body3 left/right/rear                     | 20/20/15                        | 14.5                      | [G] panzer2f.ext:46 engine2 base                |
| F    | body3 top = engine deck                   | 15                              | 10                        | [G] panzer2f.ext:48                             |
| F    | body3 front / bottom (inner, 0 % exposed) | 35/15                           | 0.1                       | Godny own value "inner wall"                    |
| F    | turret front                              | 35                              | 30                        | [G] panzer2f.ext:54, turret2 :60 30             |
| F    | turret left / rear                        | 15                              | 14.5                      | [G] panzer2f.ext:53 base 14.5                   |
| F    | turret right = front roof, top = roof     | 15                              | 10                        | [G] panzer2f.ext:55                             |
| F    | turret bottom (hidden)                    | 15                              | 6                         | Godny own value                                 |
| F    | turret_drive (internal)                   | 35/15                           | same                      | pinned in the def                               |
| L    | armor_light call                          | turret(30 15) body(30 15 15 8)  | turret(0 0) body(0 0 0 0) | form a                                          |
| L    | body1 left = side, right = glacis         | 15                              | 20                        | [G] panzer2l.ext:23, :25                        |
| L    | body1 bottom = belly                      | 8                               | 5.5                       | [G] panzer2l.ext:27                             |
| L    | body1 rear = lower front belly slope      | 15                              | 5.5                       | [G] :27 belly figure, mapping [I]               |
| L    | body1 top (inner, 0 %)                    | 8                               | 0.1                       | Godny own value                                 |
| L    | body2 left/right                          | 15                              | 20                        | [G] panzer2l.ext:31 base 20                     |
| L    | body2 top / bottom                        | 8/8                             | 10/5.5                    | [G] panzer2l.ext:33-34                          |
| L    | body2 rear (inner, 0 %)                   | 15                              | 0.1                       | Godny own value                                 |
| L    | body3 left/right, rear = engine rear      | 15                              | 20                        | [G] panzer2l.ext:38 engine base 20              |
| L    | body3 top = engine deck                   | 8                               | 10                        | [G] panzer2l.ext:40                             |
| L    | body3 bottom / inner front                | 8/30                            | 5.5                       | [G] panzer2l.ext:39, :41                        |
| L    | turret left / rear                        | 15                              | 20                        | [G] panzer2l.ext:45 base 20                     |
| L    | turret top, right = front roof            | 15                              | 10                        | [G] panzer2l.ext:47                             |
| L    | turret bottom (hidden)                    | 15                              | 5.5                       | [G] panzer2l.ext:48                             |
| L    | turret1 (trunnion box) top / bottom       | 15                              | 10/5.5                    | [G] :47-48; front kept 30 (turret2 :52 [I])     |
| L    | turret1 left/right 20, rear 0.1 (hidden)  | 15                              | 20/0.1                    | Godny own values                                |
| L    | turret_drive (internal)                   | 30/15                           | same                      | pinned in the def                               |

Unchanged (already = [G]): F body1 front 35, gun 15; L nose 30, superstructure front 30, turret front 30, mantlet 30
(own volume, panzer2l.ext:54-55), gun 15. F ("armor_mantlet" t(30)) unchanged: the pz2f model has no mantlet volume
(Gates of Hell has none either). pz2l: one Gates of Hell mantlet figure (30) with the turret front (30) behind it:
not added up.
Left: pz2l hull front spaced shield, 20 mm (Gates of Hell panzer2l.ext:6, :10, "shield1" 20): no RobZ volume; form c
(new thin body-tagged box) not built.

### 7. M5A1 Stuart and Tetrarch (records: uslight)

Defs: tank_light/m5a1/m5a1.def, m5a1_eng.def; tank_light/mk7/mk7.def, mk7_43.def (identical edits per model).
[G] m5a1_stuart.ext, tetrarch_mk7.ext. No part cast in Gates of Hell. M5A1 lower front: owner decided 63.5.

| file     | key (plate)                                                  | before                    | after                 | basis                                                            |
|----------|--------------------------------------------------------------|---------------------------|-----------------------|------------------------------------------------------------------|
| m5a1 (2) | armor_medium turret / body                                   | 38 32 25 38 / 29 25 25 29 | 0 0 0 0 / 0 0 0 0     | sides 0 so own slots show [V MACRO0]                             |
| m5a1 (2) | body1 front = lower front (37 deg)                           | 29                        | 63.5                  | owner decided; [G] m5a1_stuart.ext:28                            |
| m5a1 (2) | body1 right = glacis (48 deg)                                | 25                        | 28.5                  | [G] :27 (body1 top "front upper")                                |
| m5a1 (2) | body1 left = hull side                                       | 25                        | 28.5                  | [G] :26                                                          |
| m5a1 (2) | body1 rear = lower rear                                      | 25                        | 25.4                  | [G] :49 (engine1 rear)                                           |
| m5a1 (2) | body1 bottom / top = belly / joint                           | 29 / 29                   | 12.7 / 0.1            | [G] :30; joint kept 0.1                                          |
| m5a1 (2) | body2 front / sides = upper glacis (48 deg) / upper side     | 29 / 25                   | 28.5 / 28.5           | [G] :34, :36                                                     |
| m5a1 (2) | body2 top / bottom / rear = hull roof / inner floor / joint  | 29 / 29 / 25              | 12.7 / 13 / 0.1       | [G] :35; floor is Godny inner face                               |
| m5a1 (2) | body3 sides / rear = engine upper side / upper rear          | 25 / 25                   | 28.5 / 25.4           | [G] :53, :49                                                     |
| m5a1 (2) | body3 top / bottom / front = engine deck / floor / joint     | 29 / 29 / 29              | 12.7 / 12.7 / 0.1     | [G] :55, :54                                                     |
| m5a1 (2) | body4 (barbette) front, sides, rear / top / bottom           | 29, 25, 25 / 29 / 29      | 28.5 / 12.7 / 0.1     | [G] :41-42 (body3 turret ring)                                   |
| m5a1 (2) | turret sides / rear                                          | 32 / 25                   | 31.8 / 31.8           | [G] :64                                                          |
| m5a1 (2) | turret top / bottom = roof / floor at ring                   | 38 / 38                   | 12.7 / 31.8           | [G] :65, :70 (turret2 ring)                                      |
| m5a1 (2) | turret front (Godny inner face behind plate + mantlet)       | 38                        | 10                    | Godny own value, 0 % exposed                                     |
| m5a1 (2) | turret1 (front plate) front, top, sides, bottom / rear       | 38, 38, 32, 38 / 25       | 44.4 / 0.1            | [G] :66, :73 (turret3 front ring)                                |
| m5a1 (2) | armor_mantlet t (all slots)                                  | 51                        | 50.8                  | [G] :75-78, one figure, not cast                                 |
| m5a1 (2) | shieldl1, shieldr1 (sand shields, spaced, own volumes)       | 2.5                       | 5                     | [G] :9-14 shield_tear 5                                          |
| m5a1 (2) | turret_drive (internal box)                                  | 38 32 25 38               | same (pinned)         | keeps what it read                                               |
| mk7 (2)  | armor_light turret / body                                    | 16 16 14 8 / 16 16 14 8   | 0 0 0 0 / 0 0 0 0     | sides 0 so own slots show [V MACRO0]                             |
| mk7 (2)  | body1 sides / glacis (top slot) / belly / rear joint         | 16 / 8 / 8 / 14           | 14 / 10 / 6 / 0.1     | [G] tetrarch_mk7.ext:19, :30, :22                                |
| mk7 (2)  | body2 sides / roof / rear, floor joints                      | 16 / 8 / 14, 8            | 14 / 7 / 0.1, 0.1     | [G] :26, :28                                                     |
| mk7 (2)  | body3 (driver cab) sides / roof / rear, floor joints         | 16 / 8 / 14, 8            | 14 / 7 / 0.1, 0.1     | [G] :41-43; own top 5 -> 7                                       |
| mk7 (2)  | body4 (engine bay) sides / deck / rear / belly / front joint | 16 / 8 / 14 / 8 / 16      | 14 / 7 / 10 / 6 / 0.1 | [G] :47, :55, :50, :49; own top 5 -> 7                           |
| mk7 (2)  | turret sides / roof / rear / floor at ring                   | 16 / 8 / 14 / 8           | 14 / 7 / 10 / 14      | [G] :62, :63, :65, :69 (turret2); own top 8 -> 7, bottom 4 -> 14 |
| mk7 (2)  | turret front (behind the mantlet)                            | 16                        | 16                    | [G] :64                                                          |
| mk7 (2)  | mantlet (own 16, rear 10, no area)                           | 16 / 10                   | unchanged             | [G] :80-81                                                       |
| mk7 (2)  | turret_drive (internal box)                                  | 16 16 14 8                | same (pinned)         | keeps what it read                                               |

Left: gun (m5a1 35, mk7 15; Gates of Hell 20) and tracks (6; Gates of Hell 15; 20 / 15 since section 17) in the shared
macros. Engine boxes internal. m5a1: Gates of Hell has 3 sand shields per side, RobZ one full-length shield per side
(set to 5). m5a1 mantlet own value 51 stays hidden by armor_mantlet 50.8. mk7: Gates of Hell track guards armor3-5 (4
mm, tetrarch_mk7.ext:95-103) have no RobZ volume (form c not built); zipl1 / zipr1 (6 mm stowage bins) not changed;
Gates of Hell armor1/armor2 16 and turret6 75 (:86-94) not identified in the RobZ model. Wrecks x/m5a1_x(_xx),
mk7_x(_xx).

### 8. StuG III G and StuH 42 (records: stug)

Defs: tank_medium/stug3g/stug3g.def, stug3g_vet.def, stug3g_ace/stug3g_ace.def (stug3g.mdl); tank_medium/stuh42/
stuh42.def, stuh42_vet.def (stuh42.mdl); same hull geometry. [G] stug3g.ext / stuh42.ext. No cast part. Body area of
armor_spa_light set to armor(80 0 0 0): the front arg stays 80.

| file            | key                                                                                                   | before      | after                               | basis                                                                                      |
|-----------------|-------------------------------------------------------------------------------------------------------|-------------|-------------------------------------|--------------------------------------------------------------------------------------------|
| 5 defs          | armor_spa_light body area front side rear top                                                         | 80 30 30 30 | 80 0 0 0                            | sides/rear/roof 0 so own slots show [V MACRO0]                                             |
| 5 defs          | body1 bottom = belly                                                                                  | 30          | 15                                  | [G] stug3g.ext:36 / stuh42.ext:26; own 10 -> 15                                            |
| 5 defs          | body1 right = glacis (deck in front of casemate)                                                      | 30          | 25                                  | [G] stug3g.ext:34 "Glacis" 25 (Godny own 25)                                               |
| 5 defs          | body1 rear = lower rear plate                                                                         | 30          | 50                                  | [G] stug3g.ext:62 engine rear 50 (Godny own 50)                                            |
| 5 defs          | body1 left = hull side + belly edge                                                                   | 30          | 30                                  | [G] base 30 :32                                                                            |
| 5 defs          | body1 top, body2 top/bottom, body3 bottom, body5/6 rear/bottom, body7 left, body8 right (inner walls) | 30          | 0.1                                 | Godny inner walls, 0 % exposed                                                             |
| 5 defs          | body2 left/right/rear = casemate lip, inner side, rear wall                                           | 30          | 30                                  | [G] body2 base 30 :40                                                                      |
| 5 defs          | body3 top = casemate roof                                                                             | 30          | 10                                  | [G] stug3g.ext:47 body3 base 10 (Godny own 10)                                             |
| 5 defs          | body3 rear = casemate roof rear lip                                                                   | 30          | 30                                  | [G] stug3g.ext:49 rear 30                                                                  |
| 5 defs          | body4 top = engine deck                                                                               | 30          | 16                                  | [G] stug3g.ext:61 engine top 16 (Godny own 16)                                             |
| 5 defs          | body4 rear = upper rear plate                                                                         | 30          | 50                                  | [G] stug3g.ext:62 engine rear 50 (Godny own 50)                                            |
| 5 defs          | body4 bottom = underside of the rear deck overhang                                                    | 30          | 15                                  | [G] stug3g.ext:63 engine bottom 15; own 16 -> 15                                           |
| 5 defs          | body4 left/right = rear hull side                                                                     | 30          | 30                                  | [G] base 30                                                                                |
| 5 defs          | body5/6 top/left/right = pannier box sloped top, sides                                                | 30          | 30                                  | [G] body4 base 30 :53                                                                      |
| 5 defs          | body7/8 top = casemate roof edge (50 % exposed)                                                       | 30          | 10                                  | [G] stug3g.ext:47 body3 base; own 0.1 -> 10                                                |
| 5 defs          | body7/8 bottom = pannier floor over the track                                                         | 30          | 19                                  | [G] stug3g.ext:42 body2 right 19 "Overhang (above tracks)"; own 15 -> 19 [I] mapping       |
| 5 defs          | body7/8 right/left, rear = casemate side, rear                                                        | 30          | 30                                  | [G] base 30 :40                                                                            |
| 5 defs          | all body front = nose, casemate front, pannier fronts                                                 | 80          | 80                                  | front arg kept 80 [G] :33, :54                                                             |
| 5 defs          | mgun_shield1 (MG shield)                                                                              | 5           | 6                                   | [G] stug3g.ext:82-83 / stuh42.ext:72-73                                                    |
| stug3g (3 defs) | shield args (side skirts shieldl1-5, shieldr1-5, own volumes)                                         | 8           | 5                                   | [G] stug3g.ext:7, :14-21                                                                   |
| 5 defs          | mantlet / mantlet1                                                                                    | 80          | 50 (mantlet job; this pass kept 80) | [G] base 50, full 80 (:66-72): full figure first; layered 50 by the mantlet job, section 1 |

Left: body3 front (casemate roof front lip, 0.18 m2) reads 80, Gates of Hell 50 (:48): front arg kept 80, not split.
body7/8 front (50 deg corner face) reads 80, Godny own 30, plate not identified. Engine box keeps armor_engine t(30 30
30 17): a deck shot meets 16 + 17. stuh42: no skirt volumes in either game, its "shield" args 8 are inert, unchanged;
stuh42 mgun_shield2 (5) kept. Tracks 6 (Gates of Hell 20) in the shared macro (20 since section 17). Wrecks under x/ (6
defs) not changed. Mantlet: the stug record gives base 50 / full 80, entered 80 (the full figure); it names no plate
behind it. The mantlet job found one (body2 front 80, 100 % of rays) and set mantlet and mantlet1 to 50, gun group
(section 1).

### 9. Valentine III and Matilda II (records: brit)

Defs: tank_medium/mk3/mk3.def, mk3_43.def (mk3.mdl; the 1943-45 year copy, changed the same way); tank_medium/mk2a/
mk2a.def (mk2a.mdl). [G] valentine_mk3.ext, matilda2_mk3.ext. No armor_mantlet call in either def: the def's own
{volume "mantlet"} is the value.

| file     | key                                                          | before (read)                         | after                                         | basis                         |
|----------|--------------------------------------------------------------|---------------------------------------|-----------------------------------------------|-------------------------------|
| mk3 (2)  | armor_medium                                                 | turret(65 60 65 20) body(60 60 60 22) | turret(0 0 0 0) body(0 0 0 0)                 | MACRO0.md, Armor.cpp:135-137  |
| mk3 (2)  | body1 sides (base) / roof / belly                            | 60 / 22 / 22                          | 50 / 20 / 20                                  | [G] :31-32, :34, :36          |
| mk3 (2)  | body1 front joint / bulkhead                                 | 60 / 60                               | 0.1 / 10 (Godny own)                          | inner faces                   |
| mk3 (2)  | body2 lower sides (base) / driver front plate                | 60 / 60                               | 50 / 60                                       | [G] :23-24, :25               |
| mk3 (2)  | body2 upper sloped sides (right)                             | 60                                    | 30                                            | [G] :27                       |
| mk3 (2)  | body2 roof / rear joint                                      | 22 / 60                               | 20 / 0.1                                      | [G] :26; inner face           |
| mk3 (2)  | body3 nose sides (base) / lower nose / glacis                | 60 / 60 / 22                          | 50 / 60 / 30                                  | [G] :16-17, :18, :19          |
| mk3 (2)  | body3 belly front / rear joint                               | 22 / 60                               | 20 / 0.1                                      | [G] :20; inner face           |
| mk3 (2)  | body4 sides + lower rear (left)                              | 60                                    | 50 (rear plate 60 in slot)                    | [G] :40,48; :50               |
| mk3 (2)  | body4 upper rear / sloped side                               | 60 / 60                               | 17 / 30                                       | [G] :58, :43                  |
| mk3 (2)  | body4 deck / belly / bulkhead                                | 22 / 22 / 60                          | 20 / 20 / 10                                  | [G] :42,57 / :44,51; inner    |
| mk3 (2)  | turret front / sides / rear                                  | 65 / 60 / 65                          | 65 / 60 / 65 (own)                            | [G] :61-63, :75-76 (not cast) |
| mk3 (2)  | turret roof / floor / bustle wall                            | 20 / 20 / 60                          | 15 / 16 / 0.1                                 | [G] :64, :65; inner face      |
| mk3 (2)  | turret1 bustle sides, rear                                   | 60 / 65                               | 65 / 65                                       | [G] :75-86                    |
| mk3 (2)  | turret1 roof / bottom / front wall                           | 20 / 20 / 65                          | 15 / 20 / 0.1                                 | [G] :77,85; kept; inner       |
| mk3 (2)  | mantlet, all but rear, CAST                                  | 65                                    | 57.9 (was 52.4; 65 cast)                      | [G] :68-73 turret2            |
| mk3 (2)  | turret_drive (pinned in the def)                             | 65 / 60 / 65 / 20                     | same                                          | keeps today's values          |
| mk2a.def | armor_medium                                                 | turret(75 75 75 20) body(78 70 55 22) | turret(0 0 0 0) body(0 0 0 0)                 | MACRO0.md                     |
| mk2a.def | body1 nose, CAST                                             | 78                                    | 71.1 (78; was 62.9)                           | [G] :24,28                    |
| mk2a.def | body1 glacis (right), CAST                                   | 70                                    | 40.5 (47; was 37.9)                           | [G] :25                       |
| mk2a.def | body1 lower side (base, left), CAST                          | 70                                    | 34.0 (40; was 32.3)                           | [G] :23                       |
| mk2a.def | body1 rear slot: front part of side + lower rear plate, CAST | 55                                    | 62.9 (70; was 56.4); rear plate 55 reads 62.9 | [G] :40,61; :57               |
| mk2a.def | body1 belly, CAST / top joint                                | 22 / 22                               | 16.4 (20; was 16.1) / 0.1                     | [G] :34,37; inner face        |
| mk2a.def | body2 sides / front, CAST                                    | 70 / 78                               | 34.0 / 68.0 (40 / 75; was 32.3 / 60.5)        | [G] :31-32                    |
| mk2a.def | body2 cheek bevels (right), CAST                             | 70                                    | 62.9 (70; was 56.4)                           | [G] :40                       |
| mk2a.def | body2 rear deck slope / rear                                 | 22 / 55                               | 20 / 55                                       | [G] :71, :57 (not cast)       |
| mk2a.def | body3 upper sides / front, CAST                              | 70 / 78                               | 62.9 / 68.0 (was 56.4 / 60.5)                 | [G] :40-41                    |
| mk2a.def | body3 roof / underside, CAST                                 | 22 / 22                               | 16.4 / 16.4 (20; was 16.1 / 16.1)             | [G] :42, :44                  |
| mk2a.def | body3 rear deck                                              | 55                                    | 55                                            | [G] :70 (not cast)            |
| mk2a.def | turret front, sides, rear, CAST                              | 75                                    | 68.0 (75; was 60.5)                           | [G] :75-79                    |
| mk2a.def | turret roof, CAST / floor                                    | 20 / 20                               | 14.7 (18; was 14.5) / 10 (own)                | [G] :77; inner floor          |
| mk2a.def | turret1 ring (cylinder), CAST                                | 75 / 20                               | 53.0 (60; was 48.4); top 0.1, bottom 10 kept  | [G] :81-85                    |
| mk2a.def | mantlet, all but rear, CAST                                  | 75                                    | 68.0 (75; was 60.5)                           | [G] :93-96 turret4            |
| mk2a.def | shieldl1 / shieldr1 skirt edges (base), CAST                 | 25                                    | 18.1 (22; was 17.7)                           | [G] :111-122 armor1/2         |
| mk2a.def | shieldl1 / shieldr1 skirt outer face (left), CAST            | 25                                    | 34.0 (40; was 32.3)                           | [G] :113, :119                |
| mk2a.def | turret_drive (pinned in the def)                             | 75 / 75 / 75 / 20                     | same                                          | keeps today's values          |

Left: mk3 body5, body6 (no shape in mk3.mdl), zip1, zipr1 (6), engine (25), gun, tracks unchanged. mk3 body2 bottom
reads 50 (base) but body2.vol has no bottom triangles (cannot be hit). mk2a shield1-4 (front corner screens 22 / 75,
no Gates of Hell counterpart identified; Gates of Hell shield1/2 25 at :9-10 not placed), engine / engine1 / engine2
(engine area t(30 70 55 22)), gun, tracks unchanged. Wrecks x/mk3_x, x/mk3_xx (no armour).

### 10. Panzer I B and Panzer I (records: pz1)

Defs: tank_light/pz1b/pz1b.def, pz1b_ger2.def, tank_light/pz1/pz1.def, pz1_ger2.def. [G] panzer1b.ext. No cast parts.
pz1 is the Flakpanzer I on the Ausf A hull; the Panzer I B figures are brought over with a version note.

| file            | key                                                          | before (read)                | after (read)              | basis                                         |
|-----------------|--------------------------------------------------------------|------------------------------|---------------------------|-----------------------------------------------|
| pz1b, pz1b_ger2 | armor_light                                                  | turret(15) body(13 10 10 6)  | turret(0) body(0 0 0 0)   | form a, MACRO0.md                             |
| pz1b defs       | hull sides (body1-5 l/r)                                     | 10                           | 13                        | [G] panzer1b.ext:17, :24, :38                 |
| pz1b defs       | glacis body1 right                                           | 10                           | 8                         | [G] :18                                       |
| pz1b defs       | upper glacis body3 front                                     | 13                           | 8                         | [G] :32                                       |
| pz1b defs       | belly body1/body4 bottom                                     | 6                            | 5                         | [G] :20, :41                                  |
| pz1b defs       | superstructure front body2                                   | 13 (own 18)                  | 13 (own 13)               | [G] :24                                       |
| pz1b defs       | superstructure roof body2/body5 top                          | 6                            | 5                         | [G] :25                                       |
| pz1b defs       | engine deck body4 top                                        | 6                            | 8                         | [G] :47                                       |
| pz1b defs       | hull rear body4 rear                                         | 10                           | 13                        | [G] :38                                       |
| pz1b defs       | superstructure rear body5 rear                               | 10                           | 8                         | [G] :26                                       |
| pz1b defs       | firewall body4 front (hidden)                                | 13                           | 5                         | [G] :39                                       |
| pz1b defs       | inner walls body1 top/rear, body2/3 rear, body5 front/bottom | 6-13                         | 0.1                       | Godny inner-wall value                        |
| pz1b defs       | hidden floors body2/3 bottom                                 | 6                            | 5                         | [G] :27, :34                                  |
| pz1b defs       | turret sides / rear                                          | 15                           | 13                        | [G] :52                                       |
| pz1b defs       | turret roof                                                  | 15                           | 8                         | [G] :54                                       |
| pz1b defs       | turret floor                                                 | 15                           | 5                         | [G] :55                                       |
| pz1b defs       | turret front (mantlet)                                       | 15                           | 15                        | [G] mantlet :59; front plate 14 :53 not added |
| pz1b defs       | turret_drive                                                 | 15 (area)                    | 15 (own)                  | kept as read before                           |
| pz1, pz1_ger2   | armor_light                                                  | turret(8 6) body(13 13 13 6) | turret(8 6) body(0 0 0 0) | form a, version note                          |
| pz1 defs        | glacis body1 right                                           | 13                           | 8                         | [G] :18 (Ausf B)                              |
| pz1 defs        | upper glacis body3 REAR slot                                 | 13                           | 8                         | [G] :32 (faces carry the rear byte)           |
| pz1 defs        | belly body1/body4 bottom                                     | 6                            | 5                         | [G] :20, :41                                  |
| pz1 defs        | roof body1/body2 top                                         | 6                            | 5                         | [G] :25                                       |
| pz1 defs        | engine deck body4 top                                        | 6                            | 8                         | [G] :47                                       |
| pz1 defs        | firewall body4 front                                         | 13                           | 5                         | [G] :39                                       |
| pz1 defs        | inner walls body1/body2 rear                                 | 13                           | 0.1                       | Godny inner-wall value                        |
| pz1 defs        | hidden floors body2/3 bottom                                 | 6                            | 5                         | [G] :27, :34                                  |
| pz1 defs        | superstructure front body2                                   | 13 (own 18)                  | 13 (own 13)               | [G] :24                                       |
| pz1 defs        | sides, nose, hull rear                                       | 13                           | 13                        | [G] :17, :38 (unchanged)                      |
| pz1 defs        | turret (Flak 38 mount), shields                              | 8/6, 6                       | 8/6, 6                    | left: not a Panzer I B turret (question)      |

Left: pz1 turret (Flak 38 mount) and shields as they were (not a Panzer I B turret; question). Wrecks x/pz1b_x(_xx),
x/sturmpz1_x(_xx) (own models). Gun unchanged.

### 11. Cromwell IV, VI, VII, VIII (records: cromwell)

Defs: tank_medium/cromwell_mk_vi/cromwell_mk_vi.def (cromwell_mk_vi.mdl, [G] cromwell6.ext), cromwell_mk_viii.def
(cromwell_mk_vi.mdl, [G] cromwell8.ext = cromwell7.ext, byte-identical), tank_medium/cromwell_mk_vii/
cromwell_mk_vii.def (cromwell_mk_vii.mdl, [G] cromwell7.ext), cromwell_mk_iv.def (cromwell_mk_vii.mdl, [G]
cromwell4.ext). Version notes in the data comments: Mk VIII on the Mk VI model, Mk IV on the Mk VII model. Cromwell
sides DECIDED by the owner: 39 lower, 44 / 46 upper. Cast / layered parts take the factor the Gates of Hell volume's
own comment names (0.85 turret, 0.77 / 0.81 VII front, 0.87 Mk IV upper sides), nominal x F, one decimal; since
part A the cast formula with that F (section 18), "was" = nominal x F.

| file (defs)        | key                                                                                 | before (read)                                | after                                | basis                                |
|--------------------|-------------------------------------------------------------------------------------|----------------------------------------------|--------------------------------------|--------------------------------------|
| all 4              | armor_medium                                                                        | turret(76 64 57 20) body(64 or 102 44 32 14) | turret(0 0 0 0) body(0 0 0 0)        | MACRO0, own plates read              |
| VI, IV             | body1 front (nose)                                                                  | 64                                           | 57                                   | [G] body1 :32                        |
| VII, VIII          | body1 front (nose)                                                                  | 102                                          | 76.0 (was 66.7) cast 82.4, F 0.81    | [G] cromwell7 body6 :62-65           |
| VI, VII, VIII / IV | body1 top (glacis)                                                                  | 14                                           | 30 / 25                              | [G] :33, :27 / cromwell4 :33         |
| all 4              | body1 bottom (belly front)                                                          | 14                                           | 25.4                                 | [G] body1 :34 / :28                  |
| VI, VII, VIII / IV | body1, body2 sides (lower side)                                                     | 44                                           | 39 / 36                              | DECIDED 39; cromwell4 :31            |
| VI, IV             | body2, body3 front (driver plate)                                                   | 64                                           | 63.5                                 | [G] body2 :40                        |
| VII, VIII          | body2, body3 front (driver plate)                                                   | 102                                          | 93.2 (was 78.5) cast 102, F 0.77     | [G] cromwell7 body5 :57-61           |
| VI, VII, VIII / IV | body2 bottom (belly)                                                                | 14                                           | 10 / 14.35                           | [G] :50, :44 / cromwell4 :50         |
| all 4              | body2 top, body3 top, body4 top (roof)                                              | 14                                           | 20                                   | [G] body2 roof :41 / :35             |
| VI, VII, VIII / IV | body3 sides                                                                         | 44                                           | 44 / 46                              | [G] body2 :39, :33 / c4 :39          |
| VI, VII, VIII      | body4 sides (upper)                                                                 | 44                                           | 46                                   | DECIDED 46; [G] body3 :47, :41       |
| IV                 | body4 sides (upper)                                                                 | 44                                           | 42.5 (was 40.0) cast 46, F 0.87      | [G] cromwell4 body6 :66-74           |
| all 4              | body5 sides (engine)                                                                | 44                                           | 39                                   | [G] engine1 base                     |
| all 4              | body5 front, body6 front (bulkhead)                                                 | 64 / 102                                     | 25                                   | [G] engine1/2 front                  |
| VI, VII, VIII / IV | body5 rear (hull rear)                                                              | 32                                           | 38 / 32                              | [G] engine1 rear :71, :74 / :80      |
| all 4              | body5, body6 top                                                                    | 14                                           | 14                                   | [G] engine top                       |
| VI, VII, VIII / IV | body5 bottom                                                                        | 14                                           | 10 / 6.35                            | [G] engine1 bottom                   |
| VI, VII, VIII / IV | body6 sides (upper engine, sloped)                                                  | 44                                           | 38 / 35.6 (was 33.9) cast 39, F 0.87 | [G] engine2 :75, :78 / :83-91        |
| all 4              | body6 rear (upper rear)                                                             | 32                                           | 20                                   | [G] engine2 rear                     |
| all 4              | body7 sides, rear                                                                   | 44 / 32                                      | 25 (own base)                        | [G] armor5 :135 / armor7 :149        |
| all 4              | body7 top / bottom                                                                  | 14                                           | 14.3 / 6.35 (Godny own)              | no Gates of Hell figure for the slot |
| all 4              | inner walls (body1-4 rear, body4 front/bottom, body6 and body3 bottom, body7 front) | 64/102, 32, 14                               | 0.1 (Godny own)                      | inner faces, not plates              |
| VI, IV             | turret front                                                                        | 76                                           | 73.1 (was 65.2) cast 76.7, F 0.85    | [G] turret1 :93 / c4 :103            |
| VII, VIII          | turret front                                                                        | 76                                           | 100.6 (was 86.2) cast 101.4, F 0.85  | [G] cromwell7 turret1 :96            |
| all 4              | turret sides                                                                        | 64                                           | 59.4 (was 54.1) cast 63.7, F 0.85    | [G] turret1 base                     |
| all 4              | turret rear                                                                         | 57                                           | 52.2 (was 48.2) cast 56.7, F 0.85    | [G] turret1 rear                     |
| all 4              | turret top / bottom                                                                 | 20 / 20                                      | 20 / 19 (not cast)                   | [G] turret4 "not layered"            |
| all 4              | turret_drive (module box)                                                           | 76/64/57/20                                  | own 76/64/57/20, same                | MACRO0 item 7                        |

armor_medium passes only body and turret to armor_tank; its body2 / body3 arguments are unused
(tank_unarmed.ext:927-930) and were left as they were.
Left: mantlet: the RobZ models have no mantlet volume (gun cylinder in the shared gun area); Gates of Hell turret3
mantlet 88.9, not cast (cromwell6 :104-106, cromwell7 :107-109, cromwell4 :114-116) sits in front of turret1: needs
form c or armor_mantlet with a model volume; not built. VII / VIII turret5 (front add-on, 101.4 x 0.76 = 77.1,
cromwell7 :118-122): no RobZ volume; whether Gates of Hell means turret1 and turret5 in series is open [T]. VII / VIII
hull front: Gates of Hell body5 / body6 are layered arrays ("64+38mm", "57+25.4mm"); the array figure went on the
existing front slots (93.2, 76.0; was 78.5, 66.7); as own boxes (form c) the front slots would go back to 63.5 / 57.
Side spaced arrays (Gates of Hell body4 46 x 0.79 = 36.3, Mk IV 43 x 0.79 = 34.0; engine3 39 x 0.79 = 30.8) and armor1 /
armor2 "Engine Extra Armor" (25, front 14, bottom 32): form c, not entered. Hull MG mount (76): form c. Track guards
shield* (args 10) unchanged: Gates of Hell shield_track 20 x CastSteel 0.5 gives 10 too, matching not done [I]. Boxes
zipl1 / zipr1 / zipr2 6 = Gates of Hell armor3 / armor4: unchanged. Engine area not zeroed. Wrecks under x/ not covered.

### 12. Brummbar (two models) and Panzer IV G (records: pz4b)

Defs: pz4g.mdl: pz4g.def, pz4g_ger2.def, pz4g_42.def; tank_heavy/brummbar/brummbar.mdl: brummbar.def (Godny 8-volume
hull); tank_medium/brummbar_early/brummbar.mdl: brummbar_early.def (2-volume hull). [G] sturmpanzer4.ext, panzer4g.ext.
Mantlets under the layered rule.

| file                          | key                                                           | before                                | after                              | basis                                                                     |
|-------------------------------|---------------------------------------------------------------|---------------------------------------|------------------------------------|---------------------------------------------------------------------------|
| pz4g.def, pz4g_ger2.def       | armor_medium                                                  | turret(50 30 30 10) body(80 30 20 22) | turret(50 30 30 0) body(80 0 20 0) | MACRO0, form a                                                            |
| pz4g_42.def                   | armor_medium                                                  | body(50 30 20 22)                     | body(50 0 20 0)                    | 1942 year copy keeps 50 front                                             |
| pz4g (3 defs)                 | body1 glacis (right) / belly                                  | 30 / 22 (area)                        | 20 / 10                            | [G] panzer4g.ext:23, :25                                                  |
| pz4g (3 defs)                 | body1 top (hidden join)                                       | 0.1 own, 22 read                      | 22                                 | today's value kept                                                        |
| pz4g (3 defs)                 | body2 roof / bottom (join)                                    | 22 (area)                             | 12 / 22                            | [G] :31                                                                   |
| pz4g (3 defs)                 | body3 engine deck / sides                                     | 22 / 30 (area)                        | 10 / 20                            | [G] :45, :43 (engine2)                                                    |
| pz4g (3 defs)                 | turret, turret1 roof                                          | 10 (area)                             | 16                                 | [G] :52                                                                   |
| pz4g (3 defs)                 | turret_drive (new block)                                      | macro 50/30/30/10                     | own 30, front 50, top/bot 10       | same values as before                                                     |
| pz4g/body1.vol                | tris 8,9 left->front; 2,3 rear->bottom                        | lower nose 30, belly edge 20          | 80 / 10                            | [G] :22, :25, form b                                                      |
| pz4g (3 defs)                 | mantlet                                                       | 50                                    | 50 (comment only)                  | layered, [G] :55-61                                                       |
| brummbar.def                  | armor_heavy body                                              | (100 50 30 20)                        | (0 0 0 0)                          | MACRO0, form a                                                            |
| brummbar.def                  | body1 nose+lower nose / side / glacis / belly / rear          | 100 / 50 / 50 / 20 / 30               | 80 / 30 / 20 / 10 / 20             | [G] sturmpanzer4.ext:34-39, :61                                           |
| brummbar.def                  | body2, body4 casemate                                         | 100/50/30/20, floor 20                | 100/50/30/20, floor 25             | [G] :43-48                                                                |
| brummbar.def                  | body3 engine top side / deck                                  | 50 / 20                               | 30 / 10                            | [G] :66, :68                                                              |
| brummbar.def                  | body7 driver box side / roof                                  | 50 / 20                               | 40 / 25                            | [G] :52, :54                                                              |
| brummbar.def                  | body5, body6, body8, inner walls                              | area values                           | same values as own                 | today's value kept                                                        |
| brummbar.def                  | mantlet (own volume), CAST                                    | 100 (rear 15)                         | 250.0 (rear 15; was 88.7)          | layered; part B: nominal 250 [G] sturmpanzer4.ext:73-75, cast capped at 1 |
| brummbar.def                  | shield args                                                   | 10                                    | 5                                  | [G] :6, :13-22                                                            |
| tank_heavy/brummbar/body1.vol | tris 8,9 left->front; 2,3 rear->bottom                        | 50 / 30                               | 80 / 10                            | form b                                                                    |
| tank_heavy/brummbar/body4.vol | tris 0,1 right->front                                         | 50 (side)                             | 100                                | casemate front piece, form b                                              |
| brummbar_early.def            | body1, body2                                                  | vol_body_plate_lower 30               | own blocks (rows below)            | [G] :33-48                                                                |
| brummbar_early.def            | armor_spa_heavy                                               | armor(100 50 30 10)                   | armor(0 0 0 0)                     | MACRO0                                                                    |
| brummbar_early.def            | body1 nose / side / glacis / deck / rear / belly              | 100/50/50/10/30/10                    | 80/30/20/10/20/10                  | [G] :34-39, :61, :68                                                      |
| brummbar_early.def            | body2 front / side / roof / rear / floor                      | 100/50/10/30/10                       | 100/50/20/30/25                    | [G] :43-48                                                                |
| brummbar_early.def            | armor_mantlet, CAST                                           | t(110)                                | t(250.0) (was t(88.7))             | layered; part B: nominal 250, cast capped at 1                            |
| brummbar_early.def            | armor_engine (box roof = side)                                | t(10 45 45 20)                        | t(10 10 45 20)                     | [G] :68                                                                   |
| brummbar_early.def            | shield args                                                   | 10                                    | 5                                  | [G] :6, :13-22                                                            |
| brummbar_early/body1.vol      | tris 4-7 right->left, 12,13 front->right, 18,19 bottom->front | glacis 100, lower nose 10             | 20 / 80                            | form b                                                                    |

Left: Brummbar casemate front cheeks 60 ([G] :45) share the side slots with the 50 sides (both models). Brummbar
lower nose ([G] 60) on the nose slot (80), as pz4h. Brummbar engine sloped rear deck 15 ([G] :60), brummbar_early
engine box rear 45 ([G] 20): not identified on the box. Brummbar shield1/2 20 ([G] :10-11): not identified; Gates of
Hell mgun_shield 6: no RobZ volume. pz4g 30 mm add-on on the 50 front: Gates of Hell itself sums it into 80 (file
note :6), no form c. Hidden inner walls / joins keep today's area value, not 0.1 (owner question; answered by part F,
section 18: 14 brummbar faces and pz4g x3 body1 top to 0.1). Wrecks
x/brummbar_early_x(_xx), x/pz4g_x(_xx) not touched.

### 13. 38(t) B and T-60 (records: czsov)

Defs: tank_light/pzkpfw38t_b/pzkpfw38t_b.def (+ body2.vol), tank_light/t60/t60.def. Layered mantlets.

| file                  | key                                     | before         | after             | basis                                       |
|-----------------------|-----------------------------------------|----------------|-------------------|---------------------------------------------|
| pzkpfw38t_b.def       | armor_light body (front side rear top)  | 30 15 15 8     | 25 15 15 0        | [G] pz38t_a.ext:29,37 front 25; top side 0  |
| pzkpfw38t_b.def       | body1 own top / bottom (superstructure) | (8 / 8 area)   | 8 / 8             | [G] pz38t_a.ext:38-39                       |
| pzkpfw38t_b.def       | body2 own top (glacis, after form b)    | 30 (front)     | 12                | [G] pz38t_a.ext:30 body1 top "Glacis"       |
| pzkpfw38t_b.def       | body2 own bottom (belly + belly front)  | 30 / 8         | 8                 | [G] pz38t_a.ext:32                          |
| pzkpfw38t_b/body2.vol | SIDE tris 0,1 / 8,9                     | front / front  | top / bottom      | form b, vol.volSides, 4 bytes               |
| pzkpfw38t_b.def       | body3, body4 own top / bottom           | (8 / 8 area)   | 8 / 8             | not in the model; pinned at the old read    |
| pzkpfw38t_b.def       | armor_light turret                      | 25 15 15 10    | 25 15 15 8        | [G] pz38t_a.ext:58-73 roof 8                |
| pzkpfw38t_b.def       | armor_engine (new call, def only)       | 12 all (en 12) | 8 15 15 10        | [G] pz38t_a.ext:42-55                       |
| pzkpfw38t_b.def       | mantlet own thickness                   | none (read 0)  | 25                | [G] pz38t_a.ext:77-82; layered on turret 25 |
| t60/t60.def           | armor_light body                        | 20 15 25 10    | 20 15 25 0        | top side 0                                  |
| t60/t60.def           | body1 own top (roof)                    | 15 (read 10)   | 13                | [G] t60.ext:19                              |
| t60/t60.def           | body1 own bottom (belly + rear deck)    | 10             | 10 (now read)     | [G] t60.ext:21, :36                         |
| t60/t60.def           | body2 own top (driver plate roof)       | none (read 10) | 13                | [G] t60.ext:27                              |
| t60/t60.def           | body2 own bottom (inner face)           | 0.1 (read 10)  | 10                | kept at what it read; Gates of Hell 5       |
| t60/t60.def           | armor_mantlet t                         | 20             | 20 (comment only) | [G] t60.ext:61-67; layered on turret2 15    |

Version note: the 38(t) figures come from the Gates of Hell 38(t) Ausf A (pz38t_a.ext), not the Ausf F the brief
named: the outlines note says no earlier version exists, but pz38t_a.ext does, and the A has the B's plates (25 front,
15 side). The F figures (front 50, upper side 30, turret front 50, turret rear 25, roof 12; pz38t_f.ext:28-82) are in
the def comment.
Left: pzkpfw38t_aufk (own copy of pz38t.mdl, other turret, own 50/30 values): not changed, for the owner. Wrecks
x/pzkpfw38t_b_x(_xx). tacam_t60: other model. t60 rear 25 kept here (Gates of Hell body1 rear 5 / engine1 rear 15,
mapping unclear); part E set it to 15, section 18. t60 body3/body4 (not in the model) now read 15 top/bottom. pz38t
turret_drive follows the turret area (roof 10 -> 8), no side zeroed. t60 extra args body2..body4 of armor_light are
unused by the macro.

### 14. Panzer III N, M, J (records: pz3)

Defs: pz3n.mdl: tank_medium/pz3n/pz3n_body.inc (pz3n.def, pz3n_ss.def), pz3n_42.def; pz3_m.mdl: pz3n/pz3_m_body.inc
(pz3_m.def, pz3_m_ss.def); pz3j.mdl: tank_medium/pz3/pz3.def, pz3_ger2.def (7 units). [G] panzer3n.ext, panzer3m.ext,
panzer3j.ext. No Panzer III part is cast in Gates of Hell. One volume renamed in pz3n.mdl (vol.rename). Layered
mantlets.

| file                                              | key                                 | before      | after       | basis                                                                                                 |
|---------------------------------------------------|-------------------------------------|-------------|-------------|-------------------------------------------------------------------------------------------------------|
| pz3n_body.inc, pz3n_42.def, pz3.def, pz3_ger2.def | armor_medium body                   | 50 30 50 22 | 50 0 50 0   | side, top 0 so own slots show [V MACRO0]                                                              |
| N and J defs                                      | body1 right (glacis, 84 deg)        | 30          | 25          | [G] panzer3n.ext:49 / panzer3j.ext:27                                                                 |
| N and J defs                                      | body1 bottom (belly)                | 22          | 16 N / 15 J | [G] panzer3n.ext:51 / panzer3j.ext:29                                                                 |
| N and J defs                                      | body1 top (inner wall, 0 % exposed) | 22          | 0.1         | Godny inner wall value now read                                                                       |
| N and J defs                                      | body1/2/3 left, right (sides)       | 30          | 30          | own base 30 now read, [G] base 30                                                                     |
| N and J defs                                      | body2 top (hull roof)               | 22          | 16          | [G] panzer3n.ext:57 / panzer3j.ext:36                                                                 |
| N and J defs                                      | body2 bottom (inner floor)          | 22          | 0.1         | Godny inner wall value now read                                                                       |
| N and J defs                                      | body3 top (engine deck)             | 22          | 16          | [G] panzer3n.ext:64 / panzer3j.ext:44                                                                 |
| N and J defs                                      | body3 bottom (rear overhang floor)  | 22          | 16 N / 15 J | [G] panzer3n.ext:66 / panzer3j.ext:46                                                                 |
| N and J defs                                      | armor_mantlet t (mantlet)           | 50          | 30          | layered: mantlet 30 in front of turret1 / turret front 50, [G] panzer3n.ext:78-84, panzer3j.ext:61-67 |
| pz3n.mdl                                          | volume "shieldr8" -> "armor_hull"   | 8 (shield)  | 20 (own)    | spaced driver plate, [G] panzer3n.ext:97-101; same box as pz3_m armor_hull                            |
| pz3n_body.inc, pz3n_42.def                        | shield args (skirts)                | 8           | 5           | [G] panzer3n.ext:17-35                                                                                |
| pz3_m_body.inc                                    | armor_medium body                   | 50 30 50 22 | 50 30 50 0  | top 0 so own top / bottom show                                                                        |
| pz3_m_body.inc                                    | body1 top (upper hull roof)         | 22          | 16          | [G] panzer3m.ext:54                                                                                   |
| pz3_m_body.inc                                    | body1 bottom (floor over tracks)    | 22          | 22          | kept (10 % exposed, no own Gates of Hell figure)                                                      |
| pz3_m_body.inc                                    | body2 top (inner wall)              | 22          | 22          | kept (0 % exposed)                                                                                    |
| pz3_m_body.inc                                    | body2 bottom (belly)                | 22          | 16          | [G] panzer3m.ext:48                                                                                   |
| pz3_m_body.inc                                    | volume "mantled" (the mantlet)      | 0 (no area) | 30 own      | it had no armour; layered: mantlet 30 in front of turret front 50, [G] panzer3m.ext:75-81             |
| pz3_m_body.inc                                    | armor_mantlet t                     | 50          | 30          | no "mantlet" volume in this model; kept equal                                                         |
| pz3_m_body.inc                                    | shield args (skirts)                | 8           | 5           | [G] panzer3m.ext:14-32                                                                                |
| pz3_m_body.inc                                    | armor_hull, armor_turret            | 20, 20      | 20, 20      | kept, [G] panzer3m.ext:90-98                                                                          |

Unchanged on purpose: turret area 50 30 30 10 (= Gates of Hell turret base 30, front 50, roof 10), hull front 50 and
rear 50 (area), engine box, tracks and gun (shared macro).
Left: pz3n / pz3 (J) body1 left slot holds the hull side and the belly edge (70 deg, 1.39 m2) at 30, Gates of Hell
belly 16: form b, not done. pz3_m body2 left holds the side and the glacis (82 deg, 1.14 m2) at 30, Gates of Hell 25:
form b, not done. pz3n has no spaced mantlet plate volume (Gates of Hell armor_mantlet 20, panzer3n.ext:93-96); pz3_m
has it as armor_turret: form c in pz3n.mdl not done. shieldl8, shieldr7, shieldr9 (small front pieces at the nose, not
identified) share the shield area and now read 5 (were 8). pz3n_body.inc / pz3n_42.def list {component "armor_hull"}
where pz3n.mdl's bone is still "shieldr8" (as before; cut / tear scripts unchanged). pz3_m_flamer.def, pz3j.def
(pz3j_kwk38.mdl), pz3_l.def: other models, not changed.

### 15. IS-2 and ISU-122 (records: is)

Defs: tank_heavy/is2/ is2.def, is2_44.def, is2_elite.def, is2_elite_44.def, is2_guard.def, is2_guard_44.def
(6, is2.mdl); tank_heavy/isu122/ isu122.def, isu122_44.def, isu122_guard.def, isu122_guard_44.def (4, isu122.mdl)
+ isu122/body2.vol (form b, 2 SIDE bytes, size 208 unchanged). [G] is2_43.ext (IS-2 1943, the stepped-nose
hull) and isu122s.ext (ISU-122S: other version, same hull and casemate; the mantlet is the S part, version note).
Layered mantlets.

| file             | key                                       | before (effective)                      | after                              | basis                                           |
|------------------|-------------------------------------------|-----------------------------------------|------------------------------------|-------------------------------------------------|
| is2 (6)          | armor_heavy args                          | turret(100 90 90 30) body(100 90 60 30) | turret(0 0 0 0) body(0 0 60 0)     | own slots read, MACRO0.md; rear 60 = [G] :49,58 |
| is2 (6)          | body1 front (lower nose), CAST            | 100                                     | 94.7 (100; was 80.6)               | [G] :28                                         |
| is2 (6)          | body1 left (lower side), CAST             | 90                                      | 83.8 (90; was 72.6)                | [G] :27                                         |
| is2 (6)          | body1 right (stepped upper nose), CAST    | 90                                      | 117.4 (120; was 96.8)              | [G] :36-37 body2 120                            |
| is2 (6)          | body1 bottom (belly), CAST                | 30                                      | 16.4 (20; was 16.1)                | [G] :31                                         |
| is2 (6)          | body1 top (inner face)                    | 30                                      | 0.1 (Godny own)                    | inside body2/body3 (world)                      |
| is2 (6)          | body2 left + right (upper side), CAST     | 90                                      | 117.4 (120; was 96.8)              | [G] :37 DECIDED                                 |
| is2 (6)          | body2 front, CAST                         | 100                                     | 117.4 (120; was 96.8)              | [G] :37                                         |
| is2 (6)          | body2 top (hull roof), CAST               | 30                                      | 25.0 (30; was 24.2)                | [G] :38                                         |
| is2 (6)          | body2 bottom (inner floor), CAST          | 30                                      | 20.7 (25; was 20.2)                | [G] :40                                         |
| is2 (6)          | body3 front (inner bulkhead)              | 100                                     | 20                                 | [G] :56 engine2                                 |
| is2 (6)          | body3 sides / roof / bottom               | 90 / 30 / 30                            | 90 / 30 / 25                       | [G] :55-59 (own, now shown)                     |
| is2 (6)          | turret front / sides / rear, CAST         | 100 / 90 / 90                           | 94.7 (100; was 80.6)               | [G] :63-74                                      |
| is2 (6)          | turret top / bottom (ring floor)          | 30 / 30                                 | 25.0 / 94.7 cast (was 24.2 / 80.6) | [G] :65, base :64                               |
| is2 (6)          | turret_drive (def box, no own)            | 100/90/90/30                            | same, own values                   | pinned                                          |
| is2 (6)          | armor_mantlet                             | t(100)                                  | t(100) unchanged                   | layered, [G] :75-77 base 100                    |
| isu122 (4)       | armor_spa_heavy armor                     | (90 75 60 30)                           | (90 0 60 0)                        | own slots read, MACRO0.md                       |
| isu122 (4)       | body1 sides (lower hull) / bottom (belly) | 75 / 30                                 | 90 / 20                            | [G] :36, :39                                    |
| isu122 (4)       | body1 top (inner face)                    | 30                                      | 0.1 (Godny own)                    | under body3/body4 (world)                       |
| isu122 (4)       | body2 top (upper nose, 57-60 deg)         | 30                                      | 60                                 | [G] :38 DECIDED                                 |
| isu122 (4)       | body2 bottom (roof strip, form b)         | 30 (was in top slot)                    | 30                                 | [G] :46                                         |
| isu122 (4)       | body2 sides                               | 75                                      | 90                                 | [G] :36                                         |
| isu122 (4)       | body3 sides (upper, over engine) / bottom | 75 / 30                                 | 75 (own) / 20                      | [G] :63, :66                                    |
| isu122 (4)       | body4 bottom                              | 30                                      | 20                                 | [G] :47                                         |
| isu122 (4)       | body5 sides / top / bottom                | 75 / 30 / 30                            | 65                                 | [G] :52 body3 65                                |
| isu122/body2.vol | SIDE of triangles 6, 7                    | 2 (top)                                 | 6 (bottom)                         | vol.volSides, 2 bytes                           |
| isu122 (4)       | armor_mantlet, CAST                       | t(60)                                   | t(94.7) cast 100 (was t(80.6))     | [G] :70-72, version note                        |

Mantlets (layered rule): is2 mantlet (base 100, face 110, not cast) has the turret front (94.7, was 80.6; cast 100)
behind it: base 100 entered, not the full 110 (a first pass had entered 110; changed). isu122 mantlet (100 cast = 94.7,
was 80.6; one figure) has the gun mount body5 (own 65; its front reads the macro 90) and the casemate front body4 (90)
behind it: 94.7 entered (was 80.6), not added. Spaced plates: none on these models.
Left: isu122 body5 front 65 and body3 front 10 stay hidden by the body front 90 (front not zeroed). is2 body2 rear 0.1,
isu122 body2/body5 rear 0.1 stay hidden by the rear 60 (inner faces). Mantlet own values (is2 115 / rear 15, isu122
100 / rear 15) stay hidden by armor_mantlet. is2 body4, body5, turret1-3 (def volumes not in is2.mdl) now read 0:
cannot be hit. Gates of Hell cupola, hatches, rear MG turret2 (is2) and armor1 40 cast (isu122s): no RobZ volume, form
c not done. Not covered: is1/is122.def (is122.mdl), isu152 (own model), wrecks x/is2_x*, x/isu122_x*.

### 16. Gun barrel pass (owner: "4 change it"; "Assume goh is right")

One shared file: `robz realism mod 1.31.0/resource/properties/tank_unarmed.ext`, class macros only, 12 lines; only
the gun barrel number changed (tracks, engine and all else stay; tracks changed later, section 17), each line with a
dated 2026-11-29 comment. Before / after read from `git diff` against commit 9bb03fde2 (the file is changed in the loose
tree, not committed). Figure = the most common Gates of Hell barrel ("gun" repair(30) thickness(N)) of the class's
counterparts (records: t34). Line numbers below are from before the track pass. With its 13 comment lines (section 17)
the 12 gun lines are now :910, :931, :953, :974, :995, :1017, :1037, :1113, :1226, :1353, :1498, :1634 (same order).

| file:line             | class (defs)                   | before | after | basis [G]                                                                                              |
|-----------------------|--------------------------------|--------|-------|--------------------------------------------------------------------------------------------------------|
| tank_unarmed.ext:908  | armor_light_custom (1, zis_30) | 15     | 25    | zis30.ext:12                                                                                           |
| tank_unarmed.ext:928  | armor_medium (291)             | 35     | 25    | t3476_42.ext:18, panzer4h.ext:38, panzer4g.ext:11, panzer3n.ext:38, cromwell6.ext:10, cromwell7.ext:10 |
| tank_unarmed.ext:949  | armor_medium_advanced (17)     | 35     | 25    | m4a3_75w.ext:10, m4a3_76w.ext:10, m4a3_105.ext:10, m10_gmc.ext:12, achilles_mk2.ext:13                 |
| tank_unarmed.ext:969  | armor_medium_custom (4)        | 35     | 20    | grant.ext:23, m3_lee.ext:10                                                                            |
| tank_unarmed.ext:989  | armor_heavy (202)              | 45     | 30    | is2_43.ext:15                                                                                          |
| tank_unarmed.ext:1010 | armor_heavy_advanced (27)      | 45     | 30    | tiger1e.ext:12, tiger1h.ext:11, tiger2h.ext:32                                                         |
| tank_unarmed.ext:1029 | armor_heavy_custom (1)         | 45     | 25    | churchill_mk7.ext:32 (a different version: Mk VII for the Mk IX)                                       |
| tank_unarmed.ext:1104 | armor_spa_light (34)           | 35     | 25    | stug3g.ext:24, hetzer.ext:25                                                                           |
| tank_unarmed.ext:1216 | armor_spa_heavy (26)           | 45     | 30    | sturmpanzer4.ext:25, jagdpanther.ext:26, isu122s.ext:12                                                |
| tank_unarmed.ext:1342 | armor_spa_heavy_advanced (2)   | 45     | 35    | jagdtiger.ext:36                                                                                       |
| tank_unarmed.ext:1486 | armor_spa_heavy_sturmtiger (1) | 45     | 80    | sturmtiger.ext:20                                                                                      |
| tank_unarmed.ext:1621 | armor_jagdpanzer (1)           | 35     | 25    | jagdpanzer4_l48.ext:29                                                                                 |

Unchanged: armor_light (tank_unarmed.ext:889, 206 defs) 15 = pz38t_f, panzer2f, panzer2l, t60 15.
Counterparts whose Gates of Hell barrel differs from their class value (named in the comments, no per-def override):
armor_light: tetrarch_mk7 20 (mk7); armor_medium: panzer3m, panzer3j, m5a1_stuart, valentine_mk3, matilda2_mk3 20
(pz3_m, pz3, m5a1, mk3, mk2a); armor_medium_advanced: m36_gmc 30 (m36); armor_medium_custom: marder3m 25 (marder_3h,
marder_3m); armor_heavy_advanced: panzer5g 25 (pz5g); armor_spa_light: stuh42 30; armor_spa_heavy: jagdpanzer4_l48 25
(jagdpanzer_iv). No figure: panzer1b (pz1, pz1b: no gun).
Not changed: armor_light_tank_v2 (spawner.ext:222, gun 15, 4 airdrop spawner defs); macros with 0 defs (tank_unarmed
armor_spa_medium; tank_addon.ext and tank_multyturret.ext armour macros); armoredcar and cannon classes.

### 17. TRACKS ON EVERY TANK IN THE MOD (track pass, defpass part D; owner: "5.2 change to gates")

This changes the track rows of every unit in the mod that uses these class macros, not only the split tanks above.
One shared file: `robz realism mod 1.31.0/resource/properties/tank_unarmed.ext`, 13 class macros, the "armor_tank"
track_mm / track_b value only (gun, engine and all else stay). Records: E:\arsenal-tmp\wave7\defpass.records.md part D.
Figure = the "tracks" thickness most Gates of Hell counterparts of the macro's RobZ users carry; a unit whose own
Gates of Hell figure differs is named in the comment; per-def override since wave 8 (table below).
Each changed line has a new comment
line above it: `; 2026-11-29 (owner: "5.2 change to gates", track pass; "Assume goh is right"): tracks N, [G] ...;
was 6`. Line = that comment line in the file now (the macro line is the next one). Not run in the game.

| line                  | class macro                | before | after | basis [G]                                                                                                                 | Gates of Hell figure differs (per-def override since wave 8: table below)                                                              |
|-----------------------|----------------------------|--------|-------|---------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------|
| tank_unarmed.ext:889  | armor_light                | 6      | 15    | t60.ext:9, t70.ext:14, panzer1b.ext:11, panzer2f.ext:14, panzer2l.ext:12, pz38t_f.ext:17, tetrarch_mk7.ext:16, bt7.ext:20 | -                                                                                                                                      |
| tank_unarmed.ext:909  | armor_light_custom         | 6      | 15    | zis30.ext:11                                                                                                              | -                                                                                                                                      |
| tank_unarmed.ext:930  | armor_medium               | 6      | 20    | t3476_42.ext:17, panzer4h.ext:37, panzer4g.ext:10, panzer3n.ext:37, cromwell6.ext:9                                       | 15: m5a1 (m5a1_stuart.ext:16), m24 (m24_chaffee.ext:20), mk6 (vickers_mk6.ext:11), matildamk1 (matilda1.ext:12), lvt4 (lvt4.ext:12)    |
| tank_unarmed.ext:952  | armor_medium_advanced      | 6      | 20    | m4a3_75w.ext:9, m4a3_76w.ext:9, m10_gmc.ext:11, m36_gmc.ext:20, achilles_mk2.ext:12                                       | -                                                                                                                                      |
| tank_unarmed.ext:973  | armor_medium_custom        | 6      | 20    | grant.ext:22, m3_lee.ext:9                                                                                                | 15: marder_3h, marder_3m_body (marder3m.ext:22)                                                                                        |
| tank_unarmed.ext:994  | armor_heavy                | 6      | 30    | is2_43.ext:14, kv85.ext:10, churchill_mk7.ext:31, m26_pershing.ext:19                                                     | 20: kv1 family, kv2, kv8_41 (kv1_41.ext:28, kv2_40.ext:9, kv8.ext:10), pzkpfw756 (pz756r.ext:12)                                       |
| tank_unarmed.ext:1016 | armor_heavy_advanced       | 6      | 30    | tiger1e.ext:11, tiger2h.ext:31, is1_43.ext:14                                                                             | 20: pz5 family (panzer5g.ext:28), m4a3e2_jumbo family (m4a3e2_75.ext:9)                                                                |
| tank_unarmed.ext:1036 | armor_heavy_custom         | 6      | 30    | churchill_mk7.ext:31 (Mk VII for the Mk IX)                                                                               | -                                                                                                                                      |
| tank_unarmed.ext:1062 | armor_spa_light            | 6      | 20    | stug3g.ext:23, stuh42.ext:13, su85.ext:20, su100.ext:20, archer.ext:35                                                    | 15: hetzer_body, hetzer_ger2 (hetzer.ext:24), su76 (su76.ext:15), wespe (wespe.ext:19)                                                 |
| tank_unarmed.ext:1174 | armor_spa_heavy            | 6      | 20    | jagdpanther.ext:25, jagdpanzer4_l48.ext:28, hummel.ext:24, nashorn.ext:27, m7_hmc.ext:15                                  | 30: isu122 x4, isu152 x2, su152 (isu122s.ext:11, isu152.ext:18, su152.ext:15), elefant x2 (ferdinand.ext:9); 15: sig33b (sig33b.ext:8) |
| tank_unarmed.ext:1267 | armor_spa_heavy_advanced   | 6      | 30    | jagdtiger.ext:35                                                                                                          | -                                                                                                                                      |
| tank_unarmed.ext:1395 | armor_spa_heavy_sturmtiger | 6      | 30    | sturmtiger.ext:19                                                                                                         | -                                                                                                                                      |
| tank_unarmed.ext:1574 | armor_jagdpanzer           | 6      | 20    | jagdpanzer4_l48.ext:28                                                                                                    | -                                                                                                                                      |

Not changed: armor_spa_medium (no users; it passes t(8) instead of track_mm, so its track thickness is unset).
Proof: tablediff D 936 slots, 0 unexpected (defpass tablediff.txt); ialint unchanged; the file keeps CRLF.
What it does to play: tracks were 6 mm on every tank; now 15 (light), 20 (medium, most assault guns) or 30 (heavy,
heavy tank destroyers), so rounds that pierced 6 mm may no longer break a track [I]. Not run in the game [T].

Per-unit figures since wave 8 (owner 2026-11-29: "yes"; records E:\arsenal-tmp\wave8\mantletB.records.md part B): a
def-level {armor {setting "track" {thickness N}}} after the class macro line (same-name area merge,
eGameEntityArmor.cpp:316-329; the later {thickness} replaces front, side, rear, top, :433-448). An own
{thickness} on trackleft / trackright would stay hidden behind the non-zero track area (:135-137, trial F1), so the
area merge (F2) is used; no macro changed. track_b (track blast threshold) kept at the class value [I]. 41 files
(45 defs through two .inc files); wrecks carry no armour macro and are not changed.

| units (defs)                              | before | after | basis [G]                                   |
|-------------------------------------------|--------|-------|---------------------------------------------|
| m5a1 (2), m24                             | 20     | 15    | m5a1_stuart.ext:16, m24_chaffee.ext:20      |
| marder_3h, marder_3m (2)                  | 20     | 15    | marder3m.ext:22                             |
| su76 (2), wespe (2)                       | 20     | 15    | su76.ext:15, wespe.ext:19                   |
| hetzer, hetzer_ss, flammpz38, hetzer_ger2 | 20     | 15    | hetzer.ext:24                               |
| kv1 (2), kv1_42, kv1_40, kv1_41           | 30     | 20    | kv1_40.ext:10, kv1_42.ext:10, kv1_41.ext:28 |
| kv1s (3), kv8_41, kv2                     | 30     | 20    | kv1s.ext:15, kv8.ext:10, kv2_40.ext:9       |
| pz5a, pz5d, pz5g (5)                      | 30     | 20    | panzer5a.ext:43, 5d.ext:32, 5g.ext:28       |
| m4a3e2_jumbo, m4a3e2_jumbo_76 (2)         | 30     | 20    | m4a3e2_75.ext:9, m4a3e2_76.ext:9            |
| isu122 (4), isu152 (2)                    | 20     | 30    | isu122s.ext:11, isu152.ext:18               |
| su152, elefant (2)                        | 20     | 30    | su152.ext:15, ferdinand.ext:9               |

Nearest Gates of Hell version used [I] ("If versions are different and the only option in robz then just bring the
info over and note it"): marder_3h (Marder III M), flammpz38 (Hetzer chassis), isu122 (ISU-122S), elefant
(Ferdinand). Tigers and kv85: the Gates of Hell figure equals the class figure, no per-def line. Not run in the
game [T].

### 18. Pass over the split tanks: cast formula, Brummbar mantlet, turret_drive, T-60 rear, inner walls (defpass)

Records: E:\arsenal-tmp\wave7\defpass.records.md parts A, B, C, E, F (D is section 17). Scripts and proof:
E:\arsenal-tmp\wave7\defpass\, originals defpass\orig\. Not run in the game.

A, cast formula (owner 2026-11-29: "As recommended"): V2 = N x min(1, (F - 0.0197) + 0.0016 x N), one decimal (the
Gates of Hell cast factor at a 75 mm shell). 43 files, 188 values, 188 phrases, 93 comment figures; full list in
defpass\A.write.txt. The figures are changed in place in sections 1-15 ("was" = the flat-factor figure). Old -> new:

| nominal x F  | was   | now   | nominal x F  | was  | now   |
|--------------|-------|-------|--------------|------|-------|
| 250 x 0.8063 | 201.6 | 250.0 | 47 x 0.8063  | 37.9 | 40.5  |
| 130 x 0.8063 | 104.8 | 129.3 | 40 x 0.8063  | 32.3 | 34.0  |
| 120 x 0.8063 | 96.8  | 117.4 | 30 x 0.8063  | 24.2 | 25.0  |
| 110 x 0.8063 | 88.7  | 105.9 | 25 x 0.8063  | 20.2 | 20.7  |
| 100 x 0.8063 | 80.6  | 94.7  | 22 x 0.8063  | 17.7 | 18.1  |
| 90 x 0.8063  | 72.6  | 83.8  | 20 x 0.8063  | 16.1 | 16.4  |
| 78 x 0.8063  | 62.9  | 71.1  | 18 x 0.8063  | 14.5 | 14.7  |
| 75 x 0.8063  | 60.5  | 68.0  | 15 x 0.8063  | 12.1 | 12.2  |
| 70 x 0.8063  | 56.4  | 62.9  | 10 x 0.8063  | 8.1  | 8.0   |
| 65 x 0.8063  | 52.4  | 57.9  | 8 x 0.8063   | 6.5  | 6.4   |
| 60 x 0.8063  | 48.4  | 53.0  | 101.4 x 0.85 | 86.2 | 100.6 |
| 53 x 0.8063  | 42.7  | 46.2  | 76.7 x 0.85  | 65.2 | 73.1  |
| 102 x 0.77   | 78.5  | 93.2  | 63.7 x 0.85  | 54.1 | 59.4  |
| 82.4 x 0.81  | 66.7  | 76.0  | 56.7 x 0.85  | 48.2 | 52.2  |
| 46 x 0.87    | 40.0  | 42.5  | 39 x 0.87    | 33.9 | 35.6  |

Files: brummbar, brummbar_early, is2 x6, isu122 x4, pz6bh_body.inc, pz6bh_ger2, pz6bh_vet, pz6bh_ace, pz6e x3,
pz6e_ace, pz6h, veteran_tiger, cromwell_mk_vi / viii / iv / vii, hetzer_body.inc, flammpz38, hetzer_ger2,
jagdpanzer_iv x3, mk2a, mk3 x2, pz5g x5, t34_2 x3. Also the mk2a.def :20 prose "rear plate +1.4" -> "+7.9" (applyA2.js).
The Brummbar 201.6 -> 250.0 rows are the part B mantlet after its first entry at 250 x 0.8063.
Not converted: t34_2.def turret2 `{thickness 46.2 {top 12.1}}` keeps top 12.1 (the turret top is 12.2).
Converted later the same day (0zx): turret2 top 12.2 in all 3 defs.

B, Brummbar mantlet (owner, asked "Keep 88.7, or 250 x 0.8063 = 201.6?": "3.3 as the rules declared"; coordinator's
reading: "Assume goh is right" + the cast factor + layered):

| file                              | key                                               | before       | after         | basis                                                                          |
|-----------------------------------|---------------------------------------------------|--------------|---------------|--------------------------------------------------------------------------------|
| brummbar/brummbar.def             | mantlet thickness (all outer slots; rear 15 kept) | 88.7         | 250.0         | nominal 250, [G] sturmpanzer4.ext:73-75 ({CastSteel 0.8063}), cast capped at 1 |
| brummbar_early/brummbar_early.def | ("armor_mantlet" t())                             | 88.7         | 250.0         | same                                                                           |
| both                              | layered: comment                                  | mantlet 88.7 | mantlet 250.0 | in front of the casemate front 100                                             |

C, turret_drive own slots 0 (owner, asked "The turret drive is an internal box that reads turret armour (up to 102).
Set it to 0 like other internal modules?": "3.2 0"; then "0 for now store otherwise"): every turret_drive line keeps
its old value in a trailing "; was N...; internal part, owner 2026-11-29: "0 for now store otherwise"" (applyC2.js),
so one script can put it back. Sides whose turret area value is not 0 still read the area (area wins).
Superseded later the same day by Wave 7b part 2 (section 19): a new {setting "turret_drive"} area at 0 mm, so all 241
defs with turret_drive read 0 on all six sides; the table below is the part C state.

| defs / incs (38)                         | before                                   | after                                                               |
|------------------------------------------|------------------------------------------|---------------------------------------------------------------------|
| is2 x6                                   | 90, front 100, top 30, bottom 30         | 0                                                                   |
| pz6bh_body.inc, pz6bh_ger2               | 80, front 185, top 40, bottom 40         | 0 (front, top, rear, bottom still read the area)                    |
| pz6e x3, pz6e_ace, veteran_tiger         | 82, front 102, top 25, bottom 25         | 0 (area: rear 82)                                                   |
| pz6h                                     | 100                                      | 0 (area: top / left / right / rear / bottom 26 / 82 / 82 / 82 / 26) |
| m5a1, m5a1_eng                           | 32, front 38, rear 25, top 38, bottom 38 | 0                                                                   |
| mk7, mk7_43                              | 16, rear 14, top 8, bottom 8             | 0                                                                   |
| pz1b, pz1b_ger2                          | 15                                       | 0                                                                   |
| pz2f / pz2l                              | 15, front 35 / 15, front 30              | 0                                                                   |
| cromwell_mk_vi, _viii, _iv, _vii         | 64, front 76, rear 57, top 20, bottom 20 | 0                                                                   |
| mk2a                                     | 75, top 20, bottom 20                    | 0                                                                   |
| mk3, mk3_43                              | 60, front 65, rear 65, top 20, bottom 20 | 0                                                                   |
| pz4g x3, pz4h x3                         | 30, front 50, top 10, bottom 10          | 0 (area: front / left / right / rear 50 / 30 / 30 / ...)            |
| t34_2 x3 (t34_2, t34_2_guard, t34_2_ger) | 42.7, top 12.1                           | 0                                                                   |

E, T-60 hull rear (owner: "5.5 rec"; [G] t60.ext:33-37, engine1 rear 15 at :37):

| file        | key                                  | before | after     | basis                           |
|-------------|--------------------------------------|--------|-----------|---------------------------------|
| t60/t60.def | body1 own {rear}                     | 25     | 15        | [G] t60.ext:37                  |
| t60/t60.def | ("armor_light" body()) rear arg      | 25     | 15        | body area rear, body1-4 read it |
| t60/t60.def | ("armor_engine" t(30 15 25 10)) rear | 25     | 25 (kept) | internal engine box; question   |

F, hidden inner walls to 0.1 (owner: "5.9 remove inner wall if pen is the same"; coordinator's reading: 0.1 only
where no outside ray meets the face first). faces.js: 26 directions x 40 x 40 = 41600 rays per unit (faces\<unit>.txt).
Kept (met first from outside): brummbar body3 bottom (40), body6 left (17); brummbar_early body1 top (194), body2
bottom (454), so no change on brummbar_early; pz4g x3 body2 bottom (272), body3 bottom (68).

| file                                      | faces to 0.1 (was)                                                                                                                                                                                                                      | rays met first from outside |
|-------------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|-----------------------------|
| brummbar/brummbar.def                     | body1 top (20); body2 right, body4 right (50); body3 front, body8 front (100); body5 rear, body6 rear, body7 rear (30); body5 bottom, body6 bottom, body7 bottom, body8 bottom (20); body6 top (20); body6 right (base 50, no own slot) | 0 of 41600 for each face    |
| pz4g/pz4g.def, pz4g_42.def, pz4g_ger2.def | body1 top (22)                                                                                                                                                                                                                          | 0 of 41600                  |

Proof (all parts): tablediff A 434, B 11, C 188, D 936, E 4, F 17 slots, 0 unexpected, 0 FAIL; check.after.txt 82
units, 0 unset slots under a zeroed side, 188 turret_drive slots at 0 (allowed, part C); ialint before / after STATS
102 flag names, 6 able names, 338 handler names, identical; verify.js 59 changed files, 0 bad (no lone LF, braces
unchanged, cp1251 byte runs unchanged), all w/crlf; every apply script refuses a second run.
Needs a game run [T]: every part (the record names no test of its own).
Open: T-60 armor_engine rear 25 (kept, internal engine box: question in the record).

### 19. Later the same day: untagged mantlets as turret, turret_drive area, counter case (b) (Wave 7b); mantletB

Records: E:\arsenal-tmp\wave6\mantlet.records.md section "Wave 7b" (scratch E:\arsenal-tmp\wave7\mantlet31\,
originals in orig\) and E:\arsenal-tmp\wave8\mantletB.records.md (scratch E:\arsenal-tmp\wave8\mantletB\, originals
in orig\). Not run in the game [T].

Wave 7b part 1, owner "3.1 it should be treated as turret" (built):
- properties/tank_unarmed.ext (2 mantlet macros) and properties/tank_addon.ext (1): {tags "mantlet"} ->
  {tags "mantlet turret"}, with a dated comment.
- Order proof [V code + static trace]: a volume block with a name already seen reuses the same desc
  (eGameEntitySerialize.cpp:390-405); blocks are read in expanded text order; "-x" removes tag x (eTags.cpp Read /
  Apply). All 76 gun-group mantlet_gun volumes end with "mantlet mantlet_gun" and no turret (60 read the macro block
  first: 57 macro#0 / def#1, 3 macro#1 / def#2; 16 have no macro block).
- alldiff over 2120 vehicle defs / 26077 volume rows: 140 macro-built mantlets gained "turret"; 0 other tag changes;
  0 mantlet_gun volumes with turret.
- Not covered (keep the gun path): 194 model-only "mantlet" volumes (no area, no def tags: btr 20, tank_heavy 36,
  tank_light 40, tank_medium 107), m12gmc mantlet1 / mantlet3, sturmtiger gun2 (Wave 7b Q2).

| tag test (file:line, as at Wave 7b)                                | gun-group mantlet         | turret-treated mantlet: before -> after                                                                        |
|--------------------------------------------------------------------|---------------------------|----------------------------------------------------------------------------------------------------------------|
| tank.inc :142-155 pierce report                                    | same                      | "Penetration" via :154 -> via :148 (same text)                                                                 |
| tank.inc :164 pierce chain                                         | same (:582)               | :582 gun destroy / break -> :387 turret rows (fire, explosive, tear, crew :517-521, gun drive, turret destroy) |
| tank.inc :856 "Hit: Turret <side>"                                 | same (none)               | none -> shown                                                                                                  |
| tank.inc :871 "Hit: Mantlet"                                       | same                      | still shown, so two lines (Wave 7b Q1)                                                                         |
| tank.inc :977 / :1027 / :1062 spall_turret                         | same                      | added via :979 -> via :978 (same)                                                                              |
| tank.inc :1092 spall gate, alerts :1095 / :1098                    | same                      | :1099 spall_zone (same); alerts unchanged                                                                      |
| tank.inc :1380 hit rows                                            | same                      | :1439 mantlet rows -> :1411 turret rows                                                                        |
| tank.inc :1877 / :1889 / :2187 / :2194 / :2354 / :2361 tear_turret | same (no)                 | no -> yes                                                                                                      |
| penetration_safety.inc 23 turret tests                             | same (no)                 | not counted -> counted as a turret hit                                                                         |
| blast_safety.inc :1030 turret faces                                | same (no)                 | not counted -> counted                                                                                         |
| cannon.inc :148 / :219 / :258                                      | not used by tank defs [I] | same                                                                                                           |

Changed later the same day: the spall_turret rows of this table are gone with W5 (0zzd), and blast_safety.inc is no
longer included since W12 (0zze); tank.inc line numbers moved with both.

Wave 7b part 2, owner "3.2 0" and "0 for now store otherwise" (built; supersedes the part C description in section
18):
- Engine [V code]: GetArea takes the first area whose pattern matches the volume's first tag
  (eGameEntityArmor.cpp:477-487, MatchWildcard eGameEntityArmor.h:103-112); areas keep first-named order
  (:314-328); a non-zero area value replaces the own slot (:135-137).
- All 241 defs with turret_drive took the "turret" area (pattern turret*) of components_tank in tank_unarmed.ext;
  own slots 0 on all six sides (tdsrc.txt); 200 read non-zero (e.g. is1 100/30/90/90/90/30).
- Change: new {setting "turret_drive"} (thickness 0, volumes "turret_drive", durability / threshold as "turret")
  right before {setting "turret"}. Old values: comment in the file and tdold.txt (all 241 defs).
- alldiff: 241 turret_drive rows all 0; 0 other armour changes. A later dump (after3) also shows 28 changes on
  detail / zip / shield rows written meanwhile by the small plates job (0zx); none on turret*, turret_drive or
  mantlet.
- [I]: the durability pierce koef and threshold blast koef of the armor_tank macros (:635 / :733) are not copied;
  meaningless at 0 mm.

Wave 7b part 3, owner "2.3 yes" (built): damage counter case (b) only.
- Files: tank/safeties/damage_counter.inc (10 sections), fortify/damage_counter_fortify.inc (10),
  tank/safeties/damage_counter_blast_add1..10.inc (1 each): 30 edits.
- Each final else split: case (b) = new `else tagged` rows for every total with no row in that step (pierce /
  fortify 1..31, blast 1..21) plus the step's double tag -> entity tag "dam_no_row"; case (a) = the final else,
  quiet. After the chain {if tagged "dam_no_row"} removes the tag, shows the same report and logs the alert. No
  counter tag changes in any new branch: totals unchanged.
- Found, not changed (Wave 7b Q3): blast_add1 row 3_dam_b removes "1_dam_b 3_dam_b_b" (typo); blast_add8 tests
  "8_2_dam_b" but blast_safety adds "8_dam_b_2". Fixed later by 0zzb; the blast counter was then retired by 0zze.
- [I]: blast totals are moved to face tags by the combat check and restored later, so a blast case (a) can recur.

| area           | change                                                                    | owner                                |
|----------------|---------------------------------------------------------------------------|--------------------------------------|
| mantlet macros | no-plate mantlet tagged turret: turret pierce, hit, tear and counter rows | "3.1 it should be treated as turret" |
| turret_drive   | 0 on six sides, all 241 defs; old values tdold.txt                        | "3.2 0", "0 for now store otherwise" |

Wave 7b alerts: none added (data only); robz_damage_counter_no_row now means case (b) only (notes
robz-script-alerts.md). Proof: ialint before / after identical, STATS 102 flag names, 6 able names, 338 handler
names (true at the time); git ls-files --eol: all 14 files i/lf w/crlf; braces balanced, lone LF 0, high bytes
same.
Needs a game run [T]: pierce an untagged mantlet (pz4j): turret rows, "Hit: Turret ..."; pierce a gun-group
mantlet: gun path, no alert; hit the turret drive box: 0 mm; first pierce on a fresh tank: no
robz_damage_counter_no_row in game.log, total 1.
Wave 7b questions: Q1 both "Hit: Turret" and "Hit: Mantlet" show (recommend keeping both, or skip :871 when tagged
turret); Q2 model-only mantlets: run behind.js over them, then tag per def (recommend yes); Q3 the blast typos (done
by 0zzb, see above).

mantletB (wave 8), owner 2026-11-29: part A mantlets "fix it"; Hungarian Tiger E "yes" (bring in line); part B
per-unit tracks "yes" (section 17); pz4j / pz4j_vet / pz5a / jagdpanzer_iv_l48 plate-behind check when split "yes"
(noted only, not built).
- The four models ot34_2, pz3j, pz3_l, pz3_m_flamer name their mantlet volume "mantled"; its first tag is the model
  name, so the "mantlet*" area (eGameEntityArmor.cpp:477-487) does not cover it: 0 mm on every side. Plate behind
  (behind.js, 7 x 7 rays from the front): ot34_2 42 of 49 (86 %), turret2 front 70; pz3j, pz3_l, pz3_m_flamer 49 of
  49, turret front 50 (pz3_m as a control: 49 of 49). Each def gets its own block after the ("armor_mantlet" ...)
  line: {volume "mantled" {tags "mantlet"} {component "mantlet"} {thickness N}} and {volume "mantled" {tags
  "-turret mantlet mantlet_gun"}}, with the dated comment.

| unit / def             | volume  | change                                    | source [G]                      |
|------------------------|---------|-------------------------------------------|---------------------------------|
| ot34_2                 | mantled | 0 -> 45, own block, gun group             | t3476_42.ext:101-102, not cast  |
| pz3j                   | mantled | 0 -> 30, own block, gun group             | panzer3j.ext:61-67              |
| pz3_l                  | mantled | 0 -> 30, own block, gun group             | panzer3l.ext:54-60              |
| pz3_m_flamer           | mantled | 0 -> 30, own block, gun group             | panzer3_flamm.ext:54-60         |
| pz6e_hun, pz6e_hun_vet | mantlet | 120 -> 129.3 (130 cast, as other Tiger E) | tiger1e.ext:82-83, cast formula |

- [I]: the first tag stays "mantled" (model name) so no area covers it and the own 30 / 45 is read, as for pz3_m
  today. The Hungarian Tiger E mantlet keeps its gun group block (tags "-turret mantlet_gun", wave 6).
- This closes Q1 ("mantled" mantlets) and Q2 (Hungarian Tiger E) of the mantlet job (section 1).
- Proof: 47 files, 47 edits (one exact anchor per file), CRLF kept, braces balanced, cp1251 bytes identical, git
  ls-files --eol 47 i/lf w/crlf. Armour table: 61 units (49 changed defs + 12 controls), 552 slots changed, 0 rows
  added or lost: mantled 0 -> 45 / 30 on all 6 sides, pz6e_hun pair 120 -> 129.3, trackleft / trackright 86 rows
  (section 17); the 12 controls (Tigers, Tiger II, kv85) no change.
- Needs a game run [T]: pierce the mantled mantlet of ot34_2 / pz3j: gun broken only, no spall, no
  robz_mantlet_gun_* alert in game.log; track hits on an M24 (15) and an ISU-152 (30).

### Mantlets at a glance (after the mantlet job and defpass parts A / B; mantletB rows 2026-11-29)

| model                                     | mantlet now                                           | plate behind it                            | rule used                                                     |
|-------------------------------------------|-------------------------------------------------------|--------------------------------------------|---------------------------------------------------------------|
| pz5g                                      | 105.9 (110 cast; was 88.7)                            | turret front 100, turret2 front 110        | one figure; gun group                                         |
| jagdpanther                               | 120 (was 250, full-thickness rule)                    | casemate front 80                          | layered; gun group                                            |
| pz6bh (5 defs)                            | 105.9 (110 cast; was 161.3, then 88.7)                | turret1 front 185                          | layered; gun group                                            |
| pz6e, pz6h                                | 129.3 (130 cast; was 104.8)                           | turret front 100 / 130                     | one figure, not added up; gun group                           |
| pz6e_hun, pz6e_hun_vet                    | 129.3 (130 cast; was 120, mantletB)                   | turret1 front 100                          | cast; gun group                                               |
| t34_2                                     | 45                                                    | turret front 46.2                          | one figure; gun group                                         |
| pz4h                                      | 50                                                    | turret1 front 50                           | full rule changes nothing; gun group                          |
| hetzer, hetzer_ss, flammpz38, hetzer_ger2 | 53.0 (60 cast; was 48.4); hetzer_ger2 rear 15 -> 53.0 | body3 / body front 60                      | cast; full-thickness rule on hetzer_ger2; gun group           |
| jagdpanzer_iv                             | 68.0 (75 cast; was 60.5)                              | body5 front 75                             | cast; gun group                                               |
| pz2l / pz2f                               | 30 / no mantlet volume                                | turret front 30                            | not added up; pz2l gun group                                  |
| m5a1 / mk7                                | 50.8 / 16 unchanged                                   | turret1 front plate 44.4 / turret front 16 | one figure; gun group                                         |
| stug3g, stuh42                            | 50 (was 80, the full figure)                          | body2 front 80                             | layered; gun group                                            |
| mk3 / mk2a                                | 57.9 (65 cast; was 52.4) / 68.0 (75 cast; was 60.5)   | turret front 65 / 68.0                     | own volume; gun group                                         |
| pz1b                                      | 15                                                    | turret front plate 14                      | not added (the mantlet job lists pz1b with no mantlet volume) |
| cromwell (4)                              | no mantlet volume                                     | turret1                                    | left (form c)                                                 |
| pz4g                                      | 50 (comment only)                                     | turret1 front 50                           | layered; gun group                                            |
| brummbar, brummbar_early                  | 250.0 (nominal 250, cast capped at 1; was 88.7)       | body6 / body2 front 100                    | layered; gun group                                            |
| pzkpfw38t_b / t60                         | 25 (read 0 before) / 20                               | turret 25 / turret2 15                     | layered; gun group                                            |
| pz3n, pz3_m, pz3                          | 30                                                    | turret front 50                            | layered; gun group                                            |
| ot34_2, pz3j, pz3_l, pz3_m_flamer         | 45 / 30 (volume "mantled"; was 0, mantletB)           | turret2 front 70 / turret front 50         | layered; gun group                                            |
| is2 / isu122                              | 100 / 94.7 (100 cast; was 80.6)                       | turret front 94.7 / body5 front 65         | layered; gun group                                            |

"gun group" = volume tag mantlet_gun (mantlet job, section 1): a pierce breaks the gun only, no spall, no turret
rows. Every other mantlet in the game stays turret for spall (0zq); owner decision 3.1 makes it turret everywhere,
built later the same day (Wave 7b part 1, section 19; 194 model-only mantlets not covered).

### What it does to play

- Shots now meet the plate they hit: thin roofs, bellies, engine decks and rear plates read their real figures (many
  went down: 22 -> 16, 30 -> 15), and some fronts and sides went up (pz6e driver plate 62 -> 102, M5A1 lower front 29
  -> 63.5, is2 upper nose 117.4, was 96.8 before the cast formula).
- Cast parts follow the cast formula (part A): heavy cast plates read close to their nominal figure (130 -> 129.3,
  250 -> 250.0), thin ones about a fifth below it (8 -> 6.4).
- Inner walls (0 % exposed faces) mostly no longer count as armour (0.1), except where a record kept today's value;
  part F took 17 more hidden faces to 0.1. turret_drive (an internal box) reads 0 on its own slots (part C).
- Mantlets with a plate behind them are layered (Jagdpanther 120, Tiger II 105.9, StuG 50) and count as gun: a pierce
  breaks the gun, with no spalling and no crew loss.
- Skirts and mud guards drop to the Gates of Hell figures (mostly 8 or 10 -> 5; Tiger I 4); spaced plates stay their
  own volumes.
- Gun barrels are thinner on most tank classes (35 -> 25, 45 -> 30), thicker on the Sturmtiger (80): barrel hits
  break the gun more easily. Tracks on every tank go from 6 to 15 / 20 / 30 (section 17). All of this is [T], not run
  in the game.
- Later the same day (section 19) [T]: mantlets with no plate behind them count as turret (turret rows, tear, counter);
  the turret drive box reads 0 mm; the four "mantled" mantlets read 45 / 30 and count as gun; tracks follow Gates of
  Hell per unit where it differs (15 / 20 / 30). Not run in the game.

### Open questions for the owner

- Mantlets: Q1 and Q2 of the mantlet job closed by mantletB (section 19); Q3-Q4 as in section 1. Decision 3.1 built
  (Wave 7b, section 19). Wave 7b's own Q1 (two hit lines) and Q2 (194 model-only mantlets) are open; its Q3 (blast
  typos) was done by 0zzb, then the blast counter was retired by 0zze.
- pz4j, pz4j_vet, pz5a, jagdpanzer_iv_l48: run the plate-behind check when each is split (owner "yes"; noted, not
  built). jagdpanzer_iv_l48: done in 0zzh (plate behind, layered, 68.0).
- mantlet_gun is treated three ways (gun group for spall, main plate for the shatter roll R1, no wear pool): for the
  owner.
- Stacked plates: models with one Gates of Hell mantlet figure and a separate plate behind it were not added up
  (pz6e, pz6h, pz2l, pz1b).
- T-60 armor_engine rear 25 kept (part E question).
- Hidden inner walls and joins: part F answered it for brummbar and pz4g (0.1 only where no outside ray meets the face
  first); other kept area values (pz4hetzer, pz3_m) not checked.
- pz1 turret (Flak 38 mount): not a Panzer I B turret, left. pzkpfw38t_aufk: split later (0zzh), barrel volume (0zzg).
- Form b / c work listed under "Left" in each section (pz6h lower nose, pz3 belly edges, Cromwell mantlet and spaced
  arrays, mk7 track guards, pz2l front shield, t34 hull MG port and belly rear): not done.
  Later the same day: mk7 track guards and pz2l front shield built (0zx).

## 0zs. Class tags for the classless rounds; HE of 183 mm and up and HE rockets get classes; AZh ampoule fire only

Owner, 2026-11-29: "2 yes" (to "Give the 8 classless rounds their proper class tags?"). Then, word for word: "Big he
set / 1 Add as needed / 2 it's fire only". Rockets pass: "Rockets are added to the classrrs" (classes).
Status: loose tree only, not run in the game. What each round does after a pierce, and what the classes do on a
rocket hit, is [T]. Final state below; the
AZh ampoule got shell_minimum first and lost it again the same day.

Rule read from the mod's own data (tab of 301 shell-tagged ammo files, E:\arsenal-tmp\wave4\classtags\tab.tsv):

| round type         | calibre | class (files)                                                            |
|--------------------|---------|--------------------------------------------------------------------------|
| AP / APC / APHE    | 20      | 20mm (7)                                                                 |
| AP / APC / APHE    | 20-47   | shell_minimum (22)                                                       |
| AP / APC / APHE    | 50-57   | shell_small (4), solid shot shell_small_no_filler (5)                    |
| AP / APC / APHE    | 75-77   | shell_medium (19), solid shot shell_medium_no_filler (9)                 |
| AP / APC / APHE    | 85-105  | shell_big (13), solid shot shell_big_no_filler (2)                       |
| AP / APC / APHE    | 122-128 | shell_verybig (4)                                                        |
| AP / APC / APHE    | 152-155 | shell_maximum (3)                                                        |
| APCR / APDS / HVAP | 20-28   | 20mm (2)                                                                 |
| APCR / APDS / HVAP | 37-45   | shell_minimum (3); 2 carry shell_minimum_apcr, a name nothing reads      |
| APCR / APDS / HVAP | 50-57   | shell_small_apcr (5)                                                     |
| APCR / APDS / HVAP | 75-77   | shell_medium_apcr (9)                                                    |
| APCR / APDS / HVAP | 85-90   | shell_big_apcr (5)                                                       |
| HE (fg)            | <85     | none (78), a few heat / cumulative                                       |
| HE (fg)            | 85-170  | none (21), shell_big (10), shell_verybig (5), shell_maximum (13)         |
| HE (fg)            | >=180   | none (6 of 6: 183, 203, 203.us, 210, 290, 600 light) (before this topic) |

Sub-calibre is not uniform at the smallest size (3 files shell_minimum, 2 plus bullet30 an unread name); the working
majority, shell_minimum, is followed.

### 1. The classless rounds and two more APCR rounds

| file                                     | key   | before                                        | after                                        | basis                                                      |
|------------------------------------------|-------|-----------------------------------------------|----------------------------------------------|------------------------------------------------------------|
| set/stuff/shell/bullet94.eng.apds.ammo   | {tag} | "big" "size_small" "shell_big_apds" "pierce"  | "big" "size_small" "shell_big_apcr" "pierce" | 3.7-inch APDS; 85-90 mm sub-calibre class; old name unread |
| set/stuff/shell/bullet30.ger.zenite.apcr | {tag} | ... stackable shell_minimum_apcr pierce shell | ... stackable shell_minimum pierce shell     | 30 mm APCR; as bullet30 ap and 37-45 mm APCR; unread name  |
| set/stuff/shell/bullet37.ger.apcr.ammo   | {tag} | "size_minimum" "shell_minimum_apcr" "pierce"  | "size_minimum" "shell_minimum" "pierce"      | 37 mm Pak 35/36 APCR; as bullet37_fin.apcr (addendum)      |
| set/stuff/shell/bullet40lj.eng.apcr.ammo | {tag} | "size_minimum" "shell_minimum_apcr" "pierce"  | "size_minimum" "shell_minimum" "pierce"      | 2-pdr Littlejohn APCR; as bullet40_hun.apcr (addendum)     |
| set/stuff/shell/bullet210_ita.ammo       | {tag} | "big" "size_maximum"                          | "big" "size_maximum" "fg"                    | 210/22 HE; HE type tag as bullet210 and all 183-290 mm HE  |
| set/stuff/shell/bullet280.f674.ammo      | {tag} | "... shell big size_maximum f674"             | "... shell big size_maximum f674 fg"         | Br-5 F-674 HE; as bullet203 / bullet210                    |
| set/stuff/shell/bullet280.f674k.ammo     | {tag} | "... shell big size_maximum f674k"            | "... shell big size_maximum f674k fg"        | Br-5 F-674K HE; as bullet203 / bullet210                   |
| set/stuff/shell/bullet600.60cm_heavy     | {tag} | "ammo shell itemin2hands 203to600 60cm_heavy" | "... 203to600 60cm_heavy fg"                 | Karl heavy shell; as bullet600.60cm_light (pattern fg)     |

The addendum (coordinator follow-up under the owner's "2 yes"): bullet37.ger.apcr and bullet40lj.eng.apcr carried the
unread name shell_minimum_apcr; their pattern apcr resolves only to vanilla gamelogic.pak set/stuff/shell/apcr.pattern
("ammo shell apcr itemin2hands", no chain class), so they reached the no-class report on a pierce. The static check
missed them for that reason.

What each round now does after penetrating [T]:
- bullet94.eng.apds: the shell_big_apcr pierce block of each tank file, plus its generic.inc metal-hit effect.
- bullet30.ger.zenite.apcr, bullet37.ger.apcr, bullet40lj.eng.apcr: the shell_minimum pierce block, as the other
  37-45 mm sub-calibre rounds.
- bullet210_ita, bullet280.f674 / f674k, bullet600.60cm_heavy: treated as HE (fg) like their siblings: HE terrain
  effects, AI picks them as "shell fg", the spall gate's fg crew kills; and the top class below.

### 2. Top damage class for HE of 183 mm and up (owner: "1 Add as needed")

What shell_maximum switches on for an HE (fg) round [V read, effects T]:
- tank/tank_{armoredcar,light,medium,heavy}.inc:1423/1429 staff(shell_maximum fg) direct-hit block: armoured car and
  light tank body destroy 1 and tank destroy 1 (light also turret destroy 0.8); medium tank spall 0.9, crew kill 0.4
  each, engine burn 0.3, ammo fire 0.165 / 0.132, turret brake 0.6; heavy tank spall 0.75, crew 0.3, engine burn 0.66,
  ammo fire 0.099 / 0.066, turret brake 0.462.
- tank.inc:1040 shell_maximum armour-spall / crew-shock rows; tank.inc:1133, 1145, 1217, 1229, 1301, 1313 ammo cook-off
  in the spall gate (medium and heavy tanks only cook off from verybig / maximum).
- tank/safeties/penetration_safety.inc:479 the chain row shell_maximum (a pierce no longer reaches the no-class report).
- tank_*.inc:1044 staff(shell_maximum) pierce block; cannon.inc:152-176 turret tear 0.8 on pierce;
  new/tank_sounds_year.inc:105 body break on pierce for that unit.
- set/target/ammo.set (24 rows, e.g. 939, 1215, 1489): the AI prefers "shell_maximum fg" against armoured cars and tanks.
- Nothing in car.inc, buildings or fortify reads the class.

| file                                 | key           | before   | after                 | basis                                |
|--------------------------------------|---------------|----------|-----------------------|--------------------------------------|
| set/stuff/shell/bullet183.ammo       | {tag} (added) | no class | {tag "shell_maximum"} | 7.2-inch HE; as the 150-170 mm HE    |
| set/stuff/shell/bullet203.ammo       | {tag} (added) | no class | {tag "shell_maximum"} | B-4 203 mm HE                        |
| set/stuff/shell/bullet203.us.ammo    | {tag} (added) | no class | {tag "shell_maximum"} | 8-inch M1 HE                         |
| set/stuff/shell/bullet210.ammo       | {tag} (added) | no class | {tag "shell_maximum"} | 21 cm Mrs 18 HE                      |
| set/stuff/shell/bullet210_ita.ammo   | {tag} (added) | no class | {tag "shell_maximum"} | 210/22 HE                            |
| set/stuff/shell/bullet280.f674.ammo  | {tag} (added) | no class | {tag "shell_maximum"} | Br-5 F-674 HE                        |
| set/stuff/shell/bullet280.f674k.ammo | {tag} (added) | no class | {tag "shell_maximum"} | Br-5 F-674K HE                       |
| set/stuff/shell/bullet290.ammo       | {tag} (added) | no class | {tag "shell_maximum"} | AVRE 290 mm petard (spigot-fired HE) |
| set/stuff/shell/bullet600.60cm_light | {tag} (added) | no class | {tag "shell_maximum"} | Karl 60 cm light shell               |
| set/stuff/shell/bullet600.60cm_heavy | {tag} (added) | no class | {tag "shell_maximum"} | Karl 60 cm heavy shell               |

### 3. AZh ampoule: fire only (owner: "2 it's fire only")

| file                       | key                   | before                                                                                      | after                   | basis                                              |
|----------------------------|-----------------------|---------------------------------------------------------------------------------------------|-------------------------|----------------------------------------------------|
| set/stuff/ammo/bullet_azh1 | {tag}                 | "ammo shell mortar_flame itemin2hands ic ap" (then "... ic ap shell_minimum" earlier today) | "... ic ap no_ricochet" | class taken out; burst where it hits               |
| set/stuff/ammo/bullet_azh1 | {detonationThickness} | 2                                                                                           | 0                       | any pierced plate stops it before the pierce event |

How: in eBullet.cpp:879-887 a round whose consumed energy reaches detonationThickness is "stopped": no pierce event,
and no wound without applyProjectile. With 0 every pierced plate stops it, so the pierce chain never runs. With
no_ricochet (eBullet.cpp:737, 913) it bursts at the plate or the ground instead of bouncing on, so its {damage fire}
lands where it hits. Kept: tag ap (the only target rows that pick it are "shell ap" for car / cannon / armoredcar /
light_tank / tank / airborne in set/target/ammo.set; "mortar ic" needs the tag mortar it lacks), the gun
125mm_ampulomet and its projectileDamage 27 (unchanged; with no pierce event it only feeds the engine's own hit test).
No reader of no_ricochet in set/ or properties/ outside set/stuff.

### 4. HE rockets (owner: "Rockets are added to the classrrs")

Rule, as for the HE shells: 150 mm and up = shell_maximum; below 150 mm the class HE shells of that calibre carry
today (76-94 mm: none, 95-105: shell_big, 114-128: shell_verybig). Every rocket below already carries fg, so no fg
was added.

Census (set/stuff/reactive, launcher rockets and rocket-assisted heavy rounds):

| file                | round                         | calibre | type tags           | class before  | class after   |
|---------------------|-------------------------------|---------|---------------------|---------------|---------------|
| 20cm_rocket.ammo    | Type 4 20 cm rocket           | 203     | shell fg bomb       | none          | shell_maximum |
| 30cm_rocket.ammo    | Type 3 300 mm mortar bomb     | 300     | shell fg bomb       | none          | shell_maximum |
| m31.ammo            | M-31                          | 300     | shell fg            | none          | shell_maximum |
| nebel.fg.ammo       | 28 cm Wurfkoerper Spreng      | 280     | shell fg            | none          | shell_maximum |
| nebel41.fg.ammo     | 15 cm Wurfgranate 41          | 158     | shell fg            | none          | shell_maximum |
| nebel42.ammo        | 21 cm Wurfgranate 42          | 210     | shell fg            | none          | shell_maximum |
| panzerwerfer42.ammo | 15 cm Wgr 41 (Panzerwerfer)   | 158     | shell fg bomb nebel | none          | shell_maximum |
| sturmtiger.ammo     | 38 cm R Sprgr 4581            | 380     | shell fg bomb       | none          | shell_maximum |
| calliope.ammo       | 4.5-inch M8                   | 114     | shell fg            | none          | shell_verybig |
| katusha.ammo        | M-13                          | 132     | shell fg bomb       | none          | shell_verybig |
| bm8.ammo            | RS-82                         | 82      | shell fg            | none          | none (kept)   |
| lm_ammo.ammo        | Land Mattress 3-inch          | 76      | shell fg            | none          | none (kept)   |
| tulip.ammo          | RP-3 60 lb                    | 76/152  | shell fg            | shell_verybig | shell_verybig |
| nebel.incendiary    | 32 cm Wurfkoerper Flamm (oil) | 320     | shell incendiary    | none          | none (not HE) |

| file                                   | key           | before   | after                 | basis                               |
|----------------------------------------|---------------|----------|-----------------------|-------------------------------------|
| set/stuff/reactive/20cm_rocket.ammo    | {tag} (added) | no class | {tag "shell_maximum"} | 203 mm; HE shells of 150 mm and up  |
| set/stuff/reactive/30cm_rocket.ammo    | {tag} (added) | no class | {tag "shell_maximum"} | 300 mm                              |
| set/stuff/reactive/m31.ammo            | {tag} (added) | no class | {tag "shell_maximum"} | 300 mm                              |
| set/stuff/reactive/nebel.fg.ammo       | {tag} (added) | no class | {tag "shell_maximum"} | 280 mm                              |
| set/stuff/reactive/nebel41.fg.ammo     | {tag} (added) | no class | {tag "shell_maximum"} | 158 mm                              |
| set/stuff/reactive/nebel42.ammo        | {tag} (added) | no class | {tag "shell_maximum"} | 210 mm                              |
| set/stuff/reactive/panzerwerfer42.ammo | {tag} (added) | no class | {tag "shell_maximum"} | 158 mm                              |
| set/stuff/reactive/sturmtiger.ammo     | {tag} (added) | no class | {tag "shell_maximum"} | 380 mm                              |
| set/stuff/reactive/calliope.ammo       | {tag} (added) | no class | {tag "shell_verybig"} | 114 mm; as bullet114.eng.fg         |
| set/stuff/reactive/katusha.ammo        | {tag} (added) | no class | {tag "shell_verybig"} | 132 mm; as the 122-128 mm HE shells |

What the classes switch on for a rocket. Rockets are {bullet} stuff fired by bullet launchers, so they take the same
tag-keyed handlers as shells [I]:
- Direct hit: staff(shell_maximum fg) at tank_armoredcar.inc:1423 and tank_light / medium / heavy.inc:1429 (armoured
  car and light tank destroyed; medium and heavy tanks: spall, crew, engine burn, ammo fire, turret brake);
  staff(shell_verybig fg) at tank_armoredcar.inc:1452 and tank_light / medium / heavy.inc:1458; tank.inc:982 and 1040
  spall rows; the spall gate's cook-off rows at tank.inc:1094-1313.
- Pierce: penetration_safety.inc:423 / 479, tank_*.inc pierce blocks, cannon.inc:152-176 turret tear,
  new/tank_sounds_year.inc:105. With detonationThickness 1 (nebel41.fg: 2) a rocket that pierces a plate is stopped
  before the pierce event (eBullet.cpp:879-887), so these almost never run for rockets [I].
- AI (set/target/ammo.set): before, rockets matched only the last row "shell fg" in armoredcar / light_tank / tank
  (1052, 1321, 1638). Now they match the "shell_maximum fg" / "shell_verybig fg" rows at the top of those sections
  (939-945, 1215-1219, 1489-1492, 980...), above "shell ap" (1521). A unit with both a gun and rockets (the Calliope
  Sherman) may now open on tanks with the rocket salvo before its AP [T]. Single-weapon launchers just rank vehicles
  higher as targets. The human / car / cannon rows are unchanged.

Not in the rockets pass: bm8 and lm_ammo (the 76-94 mm HE shells carry no class), tulip (already had a class), the
Goliath, nebel41.sm (smoke), the bazooka / PIAT HEAT rockets and the airstrike flare.
Checks: static.js "S2/S3 ammo files read: 487, tagged shell: 323, both: 0, none: 0, from not resolved: 4, from a
vanilla pattern: 22" (same before and after); ialint STATS "102 flag names, 6 able names, 338 handler names", 32
findings, same before and after; git w/crlf on all 10 files.

What it does to play: the 3.7-inch APDS and four small APCR rounds now use their proper pierce odds instead of the
no-class report; the heaviest HE shells (183 mm to 60 cm) hit vehicles like a 15 cm HE does and the AI prefers them
against armour; HE rockets hit vehicles like an HE shell of their calibre; the AZh ampoule bursts and burns where it hits (radius 2, heating 0.5, 0.5 s), no penetration, no
class odds [T]; its direct-hit projectile damage on soldiers may also be gone [T].

Left, and why:
- mortar120.rus.inc.ammo: unchanged. It is an incendiary bomb; its type tag is "incendiary_med" (read by terrain and
  entity interactions), which the static check does not list. Its siblings (the PM-38 and 12 cm Gr.W. 42 HE rounds)
  carry no chain class. Adding "incendiary" would make it match the resupply item "nebel incendiary ammo" and the
  "nebel incendiary" effect branches (it already carries "nebel").
- The Goliath charge: not a fired round; its own blast blocks do the job. (The rockets, first left out here, have
  their classes since the rockets pass, section 4.)
- Still carried, read by no chain row (no change; terrain effects read shell_big_mortar): shell_big_mortar (7 mortar
  HE files: mortar107 eng/us fg, mortar120 / ger / rus fg, mortar150.fg, mortar81.us.fg.heavy), shell_verybigfg
  (shell/bullet114_fin.fg).

Open questions for the owner:
- The Calliope Sherman (gun and rockets) may now open on tanks with the rocket salvo before its AP [T]: accepted?
- A direct shell_maximum rocket hit now destroys an armoured car or a light tank outright, as a 15 cm HE shell does
  [T]: accepted for rockets too?

## 0zr. Named error alerts in scripts

Owner, 2026-11-29: "Also add to rules and for this to add error alerts to any scripts where something unexpected
could happened. All named and described, be thorough."
Status: loose tree only, not run in the game. Every alert is [T] until a run shows its ROBZ-ALERT line in game.log.

No number changed. The alerts sit only in branches that the expected cases never reach; what the scripts do in the
expected cases is unchanged. No flag name added (ialint STATS: 127 flag, unchanged).
Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128 (check: ialint <mod> --game <AS2 install>; it warns at
126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6 able names.
Paths under resource/set/interaction_entity/.

| file                                 | key                                      | before                                               | after                                                                                                | basis                                                                                       |
|--------------------------------------|------------------------------------------|------------------------------------------------------|------------------------------------------------------------------------------------------------------|---------------------------------------------------------------------------------------------|
| human.inc                            | {on "canister_ring"} final else          | none (energy 0.0001-0.0001025 fell through silently) | else {con "ROBZ-ALERT robz_canister_ring_no_band: ..."}                                              | eIA_Generic.cpp:223-234 (con), eConsoleWriter.cpp:19, :91-92 (game.log)                     |
| tank/safeties/penetration_safety.inc | {on pierce} final else (was ERROR 2)     | on-screen ERROR 2 only                               | on screen "Hit Check: Round Has No Damage Class" + {con "ROBZ-ALERT robz_pierce_class_missing: ..."} | the same; the report shows only to the vehicle's own player (eIA_Actor.cpp:987-991)         |
| tank.inc (spall gate, 0zq)           | damage_process_bullet_hit, no hit volume | none                                                 | {con "ROBZ-ALERT robz_spallgate_no_volume: ..."}                                                     | added after the spall limit landed; bullet_hit always passes a volume (eBullet.cpp:815-834) |

- Mechanism: `{con "ROBZ-ALERT <name>: ..."}` writes a game.log line on both games (vanilla car.inc uses con), shows on
  the console with `con_debugs 1`, costs nothing on the normal path, no desync, no flag name.
- Rule, mechanism, naming, tester use and the full list: notes/robz-script-alerts.md (new; later updated with the
  cost rule, the rename table and the planned alerts).

Second pass (wave 4, alerts2). Owner: "1 yes" (alerts that cost a little) and "3 yes but give them more appropriate
names" (the damage-check reports). No game behaviour changed: every addition is a con line, a test or a timer
around it, or an on-screen text rename; no chance, damage, range or price changed.

| file                                                         | alert or report                                                                           | cost                                | what it catches                                                                             |
|--------------------------------------------------------------|-------------------------------------------------------------------------------------------|-------------------------------------|---------------------------------------------------------------------------------------------|
| dummy.inc (3 carriers)                                       | robz_canister_carrier_not_deleted                                                         | one timer per shot                  | a canister carrier that does not delete itself                                              |
| human.inc (blast_hit dispatcher)                             | robz_canister_ring_with_source                                                            | one test per sourced blast on a man | a ring-coded blast that has a source                                                        |
| human.inc (canister_ring top band)                           | robz_canister_ring_code_above_band                                                        | one test per top-band hit           | a ring energy above the top band                                                            |
| cannon, dummy x3, flora x2, fortify, blast_safety (8 guards) | robz_ring_guard_sourced                                                                   | one test per weak blast             | a sourced blast inside the ring-energy guard                                                |
| tank/safeties/penetration_safety.inc                         | robz_pierce_class_both_big                                                                | one test per no-filler big pierce   | a round with both shell_big and shell_big_no_filler                                         |
| combat_capable_check.inc and 2 more files                    | ERROR 1 -> "Damage Check: No Total Damage Tag" + robz_damage_check_no_total               | none (final else)                   | no total-damage tag 0_dam to 30_dam on the vehicle                                          |
| tank/safeties/penetration_safety.inc                         | ERROR 2 -> "Hit Check: Round Has No Damage Class" (log robz_pierce_class_missing, wave 3) | none (final else)                   | a piercing round with no class                                                              |
| 30 places in 12 files                                        | ERROR 3 -> "Damage Counter: No Row For This Total" + robz_damage_counter_no_row           | none (final else)                   | a counter total with no row                                                                 |
| E:\arsenal-tmp\wave3\alerts\static.js                        | robz_static_canister_chain (S4, new)                                                      | static                              | path arguments, vanilla patterns as fallback, incendiary_med and ic counted as non-piercing |

- robz_damage_counter_no_row also fires on the first counted hit of every counter step (the design reaches the final
  else then) [V read]: one game.log line per vehicle per first hit is expected.
- Each renamed report line keeps `was "ERROR n: Report" (ERROR n)` in its comment.

Alert names now in the scripts (10): robz_canister_ring_no_band, robz_canister_ring_with_source,
robz_canister_ring_code_above_band, robz_canister_carrier_not_deleted, robz_ring_guard_sourced,
robz_pierce_class_missing, robz_pierce_class_both_big, robz_damage_check_no_total, robz_damage_counter_no_row,
robz_spallgate_no_volume; static checks (4): robz_static_canister_code_off_band, robz_static_pierce_class_both,
robz_static_pierce_class_none, robz_static_canister_chain (S4, new). Still to do: the static check
robz_static_spall_no_gated_volume (the spall census).
Planned for systems not built yet (notes section 8, not in any script): robz_injury_state_unknown,
robz_injury_on_dead, robz_ring_no_band, robz_static_ring_code_off_band, robz_ring_carrier_not_deleted,
robz_blast_wear_class_missing.

Static checks (E:\arsenal-tmp\wave3\alerts\static.js, read-only), results 2026-11-29:

| name                               | result                                                                                                                                                                                              |
|------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| robz_static_canister_code_off_band | 104 carrier blastwaves, 0 off the 19 ring codes                                                                                                                                                     |
| robz_static_pierce_class_both      | 487 ammo files, 0 with a class and its no-filler class                                                                                                                                              |
| robz_static_pierce_class_none      | 8 rounds with no class: bullet94.eng.apds, bullet30.ger.zenite.apcr, bullet210_ita, bullet280.f674, bullet280.f674k, bullet600.60cm_heavy, bullet_azh1, mortar120.rus.inc (fixed in 0zs, except mortar120.rus.inc) |

Left, and why (details in notes/robz-script-alerts.md section 7, revised): the first pass left sourced ring energy,
the top ring band, both big classes at run time, a carrier that does not delete itself and the ring-energy guards;
the second pass covers each of them with a low-cost alert (table above). Section 2.4 (AS64 engine alerts) is marked
not to be built: the AS64 engine changes are dropped and rings are sourceless on both games.

## 0zq. Spall and shell-hit crew kills only on body, turret and engine hits

Changed later the same day: 0zzd (W5) removed the "turret_armor_spall" rows on every mantlet and the per-class
"armor_spall" pool rows gated by volume body; the gated rows ("Internal spalling", fg seat kills) now also need a hit
that does not go through. 0zze (W12): tank/safeties/blast_safety.inc, "not touched" here, is no longer included. Flag
table now 120 of 128 (test 4 below gives the count at the time).

Owner (2026-11-29): "Spall should be limited to body, engine, and turret hits". Later the same day: "For the mantlet
set / 1 yes", answering "Should a hit on the gun mantlet count as a turret hit for spall? ... I recommend counting it
as turret, since it is the turret's front armour. Choices: count as turret, or keep excluded everywhere." Then (wave 4):
"The mantlet is not excluded it should be always considered the turret"
Status: loose tree only, not run in the game. Final state below: a mantlet hit counts as a turret hit, for the gated
rows and for the older turret spall rows.
Changed later the same day (0zt section 1, mantlet job; owner: "... there is a plate behind the mantlet then use
layered plates and move the mantlet to gun group , remove it from the spalling."): a mantlet with a plate behind it
carries the volume tag mantlet_gun (jagdpanther, pz6bh, stug3g, stuh42 and 55 other defs) and is out of the spall gate
and the spall_turret rows; a pierce breaks the gun only. The final state below holds for every other mantlet. Owner
decision 3.1 ("3.1 it should be treated as turret") makes those turret everywhere: decided, build pending.

| file                                     | key                                                                                                                                              | before                                                                      | after                                                           | basis                               |
|------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------|-----------------------------------------------------------------------------|-----------------------------------------------------------------|-------------------------------------|
| resource/set/interaction_entity/tank.inc | damage_process_bullet_hit: fg seat kills (0.7 x rate)                                                                                            | any hit of the row's class, any volume                                      | only on a body / turret (mantlet included) / engine volume      | owner                               |
| resource/set/interaction_entity/tank.inc | damage_process_bullet_hit: "Internal spalling" (front x0.7, rear x1.2, other x1.0) with its crew kills, ammo rolls, crew shock, fg "Knocked out" | any hit of the row's class, any volume                                      | only on a body / turret (mantlet included) / engine volume      | owner                               |
| same                                     | spall gate: mantlet, mantlet2, mantled, hole_man                                                                                                 | left out even when tagged turret (earlier the same day)                     | count, whatever their own tag is                                | owner "For the mantlet set / 1 yes" |
| resource/set/interaction_entity/tank.inc | damage_process_bullet_hit: "turret_armor_spall" rows, 3 classes (the older pool rows, with their crew shock)                                     | on volume "turret" only (a mantlet only where it is tagged turret: 13 defs) | on turret, mantlet, mantlet2, mantled, hole_man (every mantlet) | owner (wave 4)                      |
| same                                     | chances                                                                                                                                          | unchanged                                                                   | unchanged                                                       | brief                               |

The gate (one block around the rows, entity tag "spall_zone", no flag name):
- counts: the mantlet volumes mantlet, mantlet2, mantled and hole_man (mantlet holes), whatever their own tag is (a
  mantlet hit is a turret hit); volume tagged or named body / turret / engine; else a volume whose component is body /
  turret / engine (KV-1 family body2 and body3, M19 turret1-8, hull and turret holes hole_bod / hole_tur, Ho-Ro crew
  and inventory).
- does not count: gun, tracks, wheels, skirts (shieldl / shieldr), spaced plates (armor_hull / armor_turret of the
  Pz III), IS-1 armorf, inner volumes (inbody, inturret, incasemate), inventory.
- census over 301 tank-class defs (6132 volumes): every def keeps at least one gated volume.
- a hit with no volume at all logs the alert robz_spallgate_no_volume (0zr).

What it does to play: tracks, wheels, gun, skirts and spaced plates no longer kill crew through spall or the HE seat
kills; hull, turret (mantlet included) and engine hits do, at the same chances as before. A mantlet hit now gets every
spall row a turret hit gets.

Left as it was, and why:
- the per-class "armor_spall" pool rows (highvel_big, shell_verybig, shell_maximum) stay gated by volume body. The
  three "turret_armor_spall" blocks now run on every mantlet (entity tag "spall_turret", set and cleared there), not
  only on the 13 defs whose mantlet is tagged turret (wave 4); chances unchanged.
- not changed on a mantlet hit: the hit report and the gun and mantlet damage rows.
- ricochets and non-penetrations on a body / turret / engine plate still roll spall: bullet_hit runs before the armour
  test (engine eBullet.cpp:834 vs :876), so the script cannot tell a ricochet there. Needs the tag-capture design (C1).
- fg seat kills not removed or re-rated (finding 1: wait for the injury design).
- tank/safeties/blast_safety.inc not touched.

In-game test (not run): blast test range or any skirmish map with -console; target crewed, enemy side, not moving.
1. 152 mm HE (shell_maximum, e.g. ISU-152) at a Pz IV H: 10 hits on the tracks only: no "Internal spalling", no crew
   deaths, no "Knocked out", "Hit: Track left/right" shown; 10 hits on the mantlet: "Internal spalling" and the
   turret spall rows (with their crew shock) may show, on every tank, tagged or not; 10 hits on the gun barrel: no
   "Internal spalling"; 10 hits on the hull front: spalling and crew deaths at about
   today's rate (about 2 of 5 crew per hit).
2. 37 mm AP (highvel_small) at a kv1_41 lower hull (body2): spall can still appear.
3. Same AP at Sherman skirts / Pz III N spaced plate (armor_hull): no "Internal spalling".
4. game.log after: no "unknown condition", no error near tank.inc; 127 flag names unchanged (ialint).
   (Since W5, 0zzd, 2026-11-29: 120 of 128.)

## 0zp. Canister rounds: US 37 mm, Soviet 45 mm and 76 mm (design C: carrier and chance rings)

Changed later the same day by 0zv (canister follow-ups): canister speeds per gun (76 mm F-32, F-34, F-34 vet, ZiS-5
(vet) 680, L-11 615, KT-28 390 new, ZiS-3 removed; 45 mm 45mm_20k 640, 45mm_m42 735; were 550 m/s); new loads for the
ZiS-3 guns, SU-76, T-34 and KV groups; bt7a carries 4 bullet76 rusreg canister; the 37mm_l40 old canister block and the
76mm_zis3 {parameters "canister"} block removed (f34_vet, zis5_vet carry a re-listed block); bullet37.canister.ammo
renamed bullet37.us.canister.ammo; resupply adds bullet76 rusreg canister. Tables in 0zv.
Changed later by 0zzi (T-49): canister_tail_37 / 45 / 76 lose {speed 0} and get {radius 0.01} (one carrier, on the
line).

Owner (2026-11-29): the first words are under 0zk (canister study); targeting: "Do all for the canister also needs
worked into the targeting system" (quoted in the set/target/ammo.set comment); decision: canister rings duck tank
commanders and break windows on purpose; no guard there.
Status: loose tree only, not run in the game. Every behaviour is [T] until the blast test range lanes pass.

How it works: the shell is a real bullet (pierce 3-4 mm, kills the man it strikes); its tail spawns one invisible
carrier that flies the bore line and fires timed two-layer chance rings sized to the real ball pattern, ending at the
canister range. Walls, sandbags, trees and vehicles stop the carrier.

| item / key                       | value                                                                        | basis                                                                                                           |
|----------------------------------|------------------------------------------------------------------------------|-----------------------------------------------------------------------------------------------------------------|
| game range, 37 mm Canister M2    | 78.3 m (real 200 m)                                                          | range_scale group "canister": 45 + real / 6, the small-arms line (smg 70 = real 150, carbine 95 = real 300) [I] |
| game range, 45 mm Shch-240       | 86.7 m (real 250 m)                                                          | same line; real 200-300 m, 250 taken (study 5.1) [I]                                                            |
| game range, 76 mm Shch-350       | 95 m (real 300 m)                                                            | same line; "not over 300 m" (study 5.1) [I]                                                                     |
| real m -> game m along the shot  | x 0.3917 / 0.3467 / 0.3167                                                   | game range / real range; the rings end at the game range                                                        |
| speed                            | 762 / 550 / 550 m/s                                                          | 37 mm ball v0 762 (study 9.1); 45 / 76 assumed, MV not documented [I]                                           |
| pierce (projectileDamage, table) | 37: 4, {0 4}{20 2}{39 1}; 45: 3, {0 3}{17 2}{35 1}; 76: 3, {0 3}{16 2}{32 1} | study 9.3 real 0/50/100 m x the mapping                                                                         |
| shell direct hit on a man        | healthDamage 500                                                             | one ball strike = a kill (human.inc effector canister 500)                                                      |
| ring kill                        | health_damage_count 500                                                      | the same as a ball strike                                                                                       |
| rings per shot                   | 37: 19 rings (38 blasts), 45: 18 (36), 76: 16 (32)                           | ringcalc.js: first ring 8 game m, spacing 0.5, inner 0.9 -> 0.7 w, outer 1.6 w                                  |

Hit chance c / e at real 25 / 50 / 100 m (ringcalc.js fit to study 12.4 [I]; real figures in brackets):

| gun   | 25 m                  | 50 m                  | 100 m                 |
|-------|-----------------------|-----------------------|-----------------------|
| 37 mm | 0.98/0.64 (1.00/0.98) | 0.84/0.84 (0.95/0.63) | 0.46/0.23 (0.53/0.22) |
| 45 mm | 1.00/0.65 (1.00/0.97) | 0.95/0.51 (0.94/0.60) | 0.66/0.19 (0.50/0.21) |
| 76 mm | 0.98/0.98 (1.00/1.00) | 0.96/0.96 (1.00/0.92) | 0.85/0.40 (0.85/0.47) |

A man outside the pattern (1.5 w), 37 mm: 0.45 / 0.30 / 0.10 at real 25 / 50 / 100 m (real 0) [I]: the outer layer
is 1.6 w.

Unit loads (canister taken out of the HE count; every total kept):

| unit (entity/-vehicle/...)                         | HE before -> after                            | canister |
|----------------------------------------------------|-----------------------------------------------|----------|
| cannon/m3cannon                                    | 5 -> 4                                        | 1        |
| tank_light/m5a1, m5a1_eng                          | 68 -> 54                                      | 14       |
| car/dodgewc55                                      | 60 -> 52                                      | 8        |
| btr/m8grayhound                                    | 40 -> 32                                      | 8        |
| tank_medium/m3grant (37 mm)                        | 27 -> 21                                      | 6        |
| tank_light/t26                                     | 30 -> 27                                      | 3        |
| tank_light/t70, t70_guard                          | 45 -> 42                                      | 3        |
| btr/ba11, tank_heavy/kv8_41                        | 50 -> 47                                      | 3        |
| tank_light/bt5                                     | 65 -> 62                                      | 3        |
| tank_light/bt7_35 / bt7_35k / bt7_37_0 / bt7_37_1  | 92 -> 89 / 78 -> 75 / 108 -> 105 / 108 -> 105 | 3        |
| cannon/m37, m42, m42_guard                         | 5 -> 3                                        | 2        |
| cannon/zis3, zis3_41, zis3_guard                   | 6 -> 3                                        | 3        |
| cannon/zis3_42                                     | 9 -> 6                                        | 3        |
| tank_light/su76, su76_guard                        | 25 -> 22                                      | 3        |
| t34_0, t34_41 / kv1_40, kv1_41                     | 57 -> 55 / 80 -> 78                           | 2        |
| t34_42, t34_42m / t34_2, ot34_2 / t34_2_guard      | 75 -> 71 / 65 -> 61 / 61 -> 57                | 4        |
| kv1, kv1_42, kv1s, kv1s_42 / kv1_guard, kv1s_guard | 81 -> 77 / 77 -> 73                           | 4        |

Left without the round: 76mm_m43 (OB-25 gun, m43.def), bt7a (76mm_kt26; both now fire the regimental rounds, 0zn),
t34_2_ger, tacam_r2, tacam_t60, staghound, staghound_e1, np_sdkfz250_10, np_sdkfz251_10 (both trees), 37mm_l40
(Italian; its old "canister" block kept).

Resupply (properties/resupply_generic.inc): one canister row under the HE row of its calibre: trucks {max 10}, boxes
and halftracks {max 2}, value as the HE row.
- US 37 mm: truck_ammo_us_art, box_ammo_us_art, truck_ammo_us_inf, halftrack_ammo_us_inf, box_ammo_us_inf.
- Soviet 45 mm: truck_ammo_rus_art, box_ammo_rus_art, truck_ammo_rus_inf, halftrack_ammo_rus_inf, box_ammo_rus_inf.
- Soviet 76 mm: truck_ammo_rus_art, box_ammo_rus_art. Not added: eng and axm tables (no listed unit draws from them).

Files: new entity/service/slicer/canister_carrier_{37,45,76}.def, entity/fx/weapon/canister_tail_{37,45,76}.def,
set/stuff/shell/bullet45.rus.canister.ammo, bullet76.rus.canister.ammo. Changed: bullet37.canister.ammo (+ us tag,
detonationThickness 1), {parameters "canister"} in 37mm_m3 (replaces the old 100 m dummy), 37mm_m5, 45mm_20k,
45mm_m42, 76mm_zis3, 76mm_f32, 76mm_l11, 76mm_f34 (vet guns, 37mm_m6, 45mm_20k_at and the base ZiS-5 inherit by
{from}). human.inc: blast_hit is now a dispatcher; the old handler is "blast_hit_main", unchanged for every blast with
a source; new handlers "canister_ring" (19 energy bands = kill chances) and "canister_kill". dummy.inc: the three
carrier scripts. Range scale: per-ammo group "canister" in range_scale.rules.inc and the tools seed, macro
scale_canister in range_scale.inc, 8 "@canister" rows in notes/robz-weapon-scales-real.tsv.

Ring-energy guard (review 2026-11-29): `{if min_energy 0.0002 ... }` around the whole handler, so rings skip it:
tank/safeties/blast_safety.inc {on blast_hit} (the blasted_* locks), fortify.inc "trench" {on blast_hit}, cannon.inc
longtom_script {on blast_hit}, dummy.inc "flesh part" {on blast}, "small part" and "medium part" {on blast_hit},
flora.inc "tree" {on blast} (crown) and "cabbage" {on blast_hit}. No new flag name. No guard for tank commanders or
windows: rings duck commanders and break windows on purpose (owner).

Targeting (set/target/ammo.set, plain {human} block): {"canister" {ready_for_shot}} (priority 75) and {"canister"
{charging}} (74) after {"shell fg" {charging}}. A gun with canister loaded keeps it against men in the open or in
bushes, swaps to HE for men in cover and to AP / HE for any vehicle. It never loads canister by itself; bots never
use it. With canister loaded and men only beyond canister range, the gun waits [T] (engine gap: no per-ammo range
test in the vehicle brain; ALERT-TODO canister_beyond_range in the comment).

What it does to play: a short-range anti-infantry round for these guns, a few per load; it kills men in the real ball
pattern along the line of fire up to 78 / 87 / 95 m.

Known limits: ring kills credit nobody (no veterancy); ring kills hit own men too (sourceless blast, no side) [T];
men behind another man on a ray are shielded (accepted); ring blasts nudge debris along the line [T].
Test: blast test range README "Canister lanes" (25 / 50 / 100 m real, brick-wall case, friendly fire at 5, 15 and
30 m, targeting lane c25 plus a light vehicle).
AS64 engine change (ring owner / kill credit, per-ammo range test): NOT in the engine. Owner: "drop the as64 engine
changes. Only describe them broadly for jow". Canister rings are sourceless on both games; the ideas are described
broadly in notes/robz-as64-engine-ideas.md.


## 0zo. Masses of shells, ammunition and weapons; Goliath 100 kg blast

Owner: "Use the 100 kg Goliath load", "Fill correct shell masses" (earlier: "Correct wrong shell masses").
Owner (2026-11-29), word for word: "3 handle ALL weapon and ammo masses to the best of your ability through the
established pipe". Goliath kill radius: owner 2026-11-29 "1 yes" to holding it until the blast rework.
Status: loose tree only, not run in the game.

What {mass} does [V]: inventory load (soldier stamina bands, human.ext {load 0 10 30 75}), vehicle and gun body mass,
the mass of a dropped item, and the 110 kg ground-pickup limit (eInventoryOperationsStd.cpp:31, check at :735). An
item's mass is (stuff mass + filling count x filling mass) x stack count (eStuffObject.cpp:82-90); a box's mass is
the sum of its items (eInventoryBox.cpp:148). It does not set ballistics, how many rounds fit ({inventory {weight}} =
cell room, eInventoryBox.cpp:200, not changed) or throw range. Mounted weapons [V]: a {weapon} in a vehicle or gun
Weaponry place has no box (eWeaponPlace.cpp:486-494), so its mass adds to nothing; only the Library text shows it.

Convention [I]: {mass} = the complete round as carried (as GoH and the engine load use it); magazine / clip / belt
items = one inventory unit = one cartridge; grenades and charges as thrown; launchers and weapons empty as carried,
with what is fixed to them (bipod, sight, shield).

Counts:
| pass                                 | files                | lines                 | tags                                                         |
|--------------------------------------|----------------------|-----------------------|--------------------------------------------------------------|
| 1, shells, mortars, rockets (masses) | 225 {mass} lines set | -                     | GoH base, Wikipedia for the Japanese 47 mm; [I] where marked |
| 2, all ammunition (masses-ammo)      | 213                  | 188 changed, 25 added | V 29, K 2, I 182                                             |
| 3, weapons (masses-weapons)          | 173                  | 47 set, 126 added     | 53 [V], 77 [K], 43 [I]                                       |
Tags of pass 3: [V] read in a Gates of Hell base file; [K] the standard published service figure, recalled, not opened
this session (check against a manual before relying on it); [I] inferred, rule in the basis.
Every row with its basis: notes/robz-shell-masses.tsv (ammunition) and notes/robz-weapon-masses.tsv (weapons).
One file is in two passes: shell/bullet25_fra.ap.ammo 1.6 -> 0.32 (pass 1) -> 0.7 (pass 2: GoH 0.32 is the shot
only).

Goliath: soldier kill radius (E > 0.59, linear falloff) held at 31.1 m. Layers 3 and 4 keep their earlier values; the
cubic rule would have given 1.2@39.5-55.5 and 0.1@63.5 = 47.6 m.

| file                  | key           | before                              | after                                     | basis                                                     |
|-----------------------|---------------|-------------------------------------|-------------------------------------------|-----------------------------------------------------------|
| reactive/goliath.ammo | blastwave 1-4 | 47@5-10 18.6@15-20 1.5@25-35 0.1@45 | 63.5@5-12.5 28.6@12.5-24 1.5@25-35 0.1@45 | spec curve 100 kg K 2 (spec 12.6) [I]; cubic rule f 1.587 |
| reactive/goliath.ammo | mass          | 100                                 | 100 (kept)                                | 100 kg charge, GoH goliath.100kg 100                      |

The largest corrections (paths under resource/set/stuff/):

| file                                                                      | key  | before       | after  | basis                                                                                           |
|---------------------------------------------------------------------------|------|--------------|--------|-------------------------------------------------------------------------------------------------|
| shell/bullet600.60cm_heavy.ammo                                           | mass | 1500         | 2170   | GoH bulletger_600.he                                                                            |
| shell/bullet600.60cm_light.ammo                                           | mass | 1500         | 1700   | GoH bulletger_600.he2                                                                           |
| reactive/sturmtiger.ammo                                                  | mass | 150          | 376    | GoH 380mm_rw61; Wikipedia Sturmtiger: rounds "up to 376 kg", 125 kg filling                     |
| shell/bullet280.f674.ammo, f674k                                          | mass | 50           | 270    | [I] Br-5: F-674 shell about 246 kg + charge about 24 (GoH 446 is a copy of its 305)             |
| shell/bullet290.ammo                                                      | mass | 120          | 18.14  | [V] GoH bulleteng_230.he, AVRE petard 40 lb                                                     |
| reactive/20cm_rocket.ammo                                                 | mass | 10           | 92     | [K] Wikipedia Type 4 20 cm rocket launcher: 92 kg (Ness 2014), 90.8-92.6 (Chamberlain & Gander) |
| reactive/nebel42.ammo                                                     | mass | 36.05        | 109.6  | [V] GoH 210mm_nebelwerfer                                                                       |
| shell/bullet210.ammo                                                      | mass | 50           | 118.01 | [V] GoH bulletger_210.he                                                                        |
| shell/bullet203.ammo                                                      | mass | 50           | 115.5  | [V] GoH bulletrus_203.he (B-4)                                                                  |
| shell/bullet210_ita.ammo                                                  | mass | 50           | 110    | [I] 210/22 howitzer: projectile about 101 + charge                                              |
| shell/bullet203.us.ammo                                                   | mass | 50           | 104.26 | [V] GoH bulletusa_203.he                                                                        |
| reactive/m31.ammo                                                         | mass | 42           | 94.8   | [V] GoH 300mm_bm30                                                                              |
| shell/bullet183.ammo                                                      | mass | 50           | 102.39 | [V] GoH bulleteng_183.he                                                                        |
| shell/bullet170.ger.fg.ammo                                               | mass | 63           | 84     | [V] GoH bulletger_170.he                                                                        |
| rifle/ptr/type_97_antitank                                                | mass | 18           | 59     | added line; Type 97 20 mm AT rifle with bipod and shield [K]                                    |
| reactive/bm8.ammo                                                         | mass | 36.05        | 6.8    | GoH 82mm_bm8                                                                                    |
| missile/buzoganyveto215.ammo                                              | mass | 30           | 4.2    | [I] 44M rocket with 215 mm head about 4.2 kg (was 30)                                           |
| shell/bullet152.rusl.aphebc.ammo                                          | mass | 36           | 61.78  | GoH bulletrus_152.aphebc                                                                        |
| shell/bullet152.rusl.fg.ammo                                              | mass | 38           | 59.88  | GoH bulletrus_152.he                                                                            |
| reactive/mortar150.fg.ammo                                                | mass | 2            | 25.8   | [I] Type 97 15 cm mortar bomb about 25.8 kg (same class as GoH mortarger_200.he 21.27 scaled)   |
| shell/bullet155.us.sm.ammo                                                | mass | 37           | 59.06  | GoH bullet_155.usa.sm [I]                                                                       |
| reactive/tulip.ammo                                                       | mass | 27           | 44.6   | GoH 76mm_rp3.he                                                                                 |
| shell/bullet122.rusl.aphe.ammo, aphebc                                    | mass | 22           | 39.32  | GoH bulletrus_122_l48.aphe / .aphebc                                                            |
| shell/bullet128.ger.apc.ammo, apcbc                                       | mass | 24           | 39.2   | GoH bulletger_128.apcbche ([I] on apc)                                                          |
| shell/bullet100.rus.aphe, aphebc, fg                                      | mass | 19 / 19 / 20 | 30     | GoH bulletrus_100.aphe / .aphebc / .he                                                          |
| bazooka/m18recoilless.weapon                                              | mass | 6.1          | 20.2   | added line; M18 57 mm recoilless rifle 44.5 lb; GoH base recoilless_m18 20.1 [K]                |
| reactive/mortar120/ (7 files: rus fg, hefg, inc, wp, ger sm, s843, tr843) | mass | 2            | 16     | GoH mortarrus_120.he / .ic / .sm ([I] on 5)                                                     |
| grenade/02 grenade_at/type99at.grenade                                    | mass | 15           | 1.25   | [I] Type 99 magnetic mine about 1.25 kg (was 15)                                                |

What it does to play (side effects, numbers from the records):
- 110 kg pickup line crossed (one man can no longer lift the round from the ground): bullet203 115.5, bullet210
  118.01, bullet280 f674 / f674k 270, bullet210_ita 110 (at the line), sturmtiger 376 (already). 80-110 now: bullet170
  84, bullet183 102.39, bullet203.us 104.26, m31 94.8, nebel42 109.6, 20cm_rocket 92. No weapon crosses it alone; the
  dropped Type 97 AT rifle (59 kg) can no longer be picked up by a soldier who already carries more than 51 kg.
- Stamina 10 kg band, one round: 75 mm Japanese / Italian / Hungarian rounds 11.9-12 -> 7.4-9 (below),
  bullet75_hun.ap 6.8 -> 11.52 (above), 76 mm wp / canister rounds 12-13 -> 6.1-8.2, type99at 15 -> 1.25, bullet_azh1
  12 -> 1.5, mortar150 2 -> 25.8, 8cm rocket 20.3 -> 6.9. Soldier-carried: mortar50 bombs 2 -> 0.91-1.02, 5cm_grenade
  -> 0.8, rifle grenades -> 0.25-0.71, hand grenades 1 -> 0.2-0.6 (they had the pattern's 1 kg; 25 files got a line).
- Weapons over 1187 breed sets (kit macros expanded): 1155 sets change load; 44 cross a stamina band: 14 up (10 -> 30:
  10 sets, Japanese Type 4 and AT squads, Romanian bazooker, panzershreck assistant, guard AT rifle; 0 -> 10: 4
  leaders), 30 down (30 -> 10: 13 sets, US / Soviet bazooka men, PIAT, Boys and PzB 39 men; 10 -> 0: 17 rifle and SMG
  men just over 10 kg). Largest: Japanese Type 97 AT rifle men 33 -> 74 kg (just under the 75 band); M18 recoilless
  crews +10 kg. Already over 75 kg before and after: rus/flamer3 81.5, five AT miner sets 76.7 to 84.6.
- Vehicle loads (resupply_generic.inc max counts): nebel42 x30 +2.2 t, 20cm_rocket x10 +0.82 t, bullet280 f674 + f674k
  3+3 +1.32 t, bullet210 x3 +0.2 t, bullet203 x3 +0.2 t, bullet290 (AVRE) -0.1 t per round; mission 0.mi stocks
  20cm_rocket x8 +0.66 t (05_jap-skirmish). Weapons in vehicle boxes: 224 entity files, largest +9 kg (sdkfz301wanze,
  body 3500 kg), all < 1 %.
- reactive/nebel42.ammo is the orphan 21 cm rocket (see 0zg); its new mass counts only in the resupply loads.

Left as they are, and why (full lists in the two tables):
- Kept as right: katusha 42, 30cm_rocket 170 (0zg), goliath 100, bullet114_fin.heat 12.79, bullet75.gers.sm 6.16,
  sturmtiger 376, antitank.mine 8, dynamite 2, dynamite_ladung 3, .50 BMG and 15 mm BESA cartridges, magazines already
  one real cartridge.
- No gun fires them: bullet89.fg 16, bullet93.fg 18. Owned by other parts: bullet40_hun.ap / apcr (merge),
  bullet76.rusreg.* (merge, 0zn).
- Not real objects or no effect: flare / beam / helper items, bombing/* (off-map), capacity/ammo_box_small_* 50
  (contents not defined, no breed carries them: open point), gun/ (287 files) and vehicle-only mgun / flame / smokegun
  items (mounted: no effect), patterns (no item reaches them now).
- Unknown, kept: rifle/sniper/m3_carbine 16 (infrared set, battery pack in or out not settled), rifle/scottix 4.5,
  mgun/gebauer 12, mgun/breda_safat88 12, bazooka/lunge_mine.weapon 5, smokegun/*.
- flame/ tanks (balloon 14) and lances: in the range of the real sets [I]; fuel is a filling of 0.8 kg per unit, so a
  filled tank weighs 14 + 0.8 x fuel. packs/ 3 kg and signal pistols 1 kg [I].

Checks (pass 2, real output): verify2.js "files 216, unbalanced 0, bare LF 0, lines added 25, mass not at target 0";
mod checker same codes and counts as before (68 groups).

Open questions for the owner:
- capacity/ammo_box_small_* (50 kg, contents not defined): set a mass or leave?
- The heavy rounds over 110 kg can no longer be lifted by one man: accepted?

## 0zn. Duplicate rounds merged, AA speeds, short Soviet 76 mm own rounds, QF 3.7-inch solid shot and SAP

Changed later the same day: 0zy sets the QF 3.7-inch rows from Gates of Hell (projectileDamage 150 -> 170; AP shot 170
159 143 126 110; aphe 153 136 117 101 87) and 20mm_kwk30 780 -> 800 (owner "yes"). 0zv sets 76mm_kt26 to 390 for HE /
APCR / fg, 290 HEAT, shrapnel 370 (gravity 4.4441, heat 2.4573) and gives bt7a fg 61, shrapnel 10, canister 4; the open
question on a KT-28 shrapnel round is answered (S6, 10 rounds); m43 still has no canister.

Owner (2026-11-29): "Merge the rounds if they are the exact same gun and rounds"; "Is there no reason to merge the
m42a1 shells?"; "No continue the mod wide search"; "Do as suggested for the guns changes ... the gun changes were the
shell mergers and such"; "For the little John and other remember goh used its own scales". Then: "1 whatever actual /
2 it probably had its own rounds check goh / 3 whatever actual"; then "3.7-inch APCBC to solid and semi then".
Status: loose tree only, not run in the game. Scripts (preview first, then --write) in E:\arsenal-tmp\wave1\merge\.
Removed files are moved (not deleted) to E:\arsenal-tmp\wave1\merge\removed\. Plan and evidence:
notes/robz-duplicate-rounds.md. Paths under resource/set/stuff/ or entity/ (defs).

### Duplicate rounds and ammo strings

| file                                        | key                       | before                         | after                                          | basis                                                              |
|---------------------------------------------|---------------------------|--------------------------------|------------------------------------------------|--------------------------------------------------------------------|
| shell/bullet40.zenite.ap.ammo               | file                      | present                        | removed (twin bullet40.us.zenite.ap)           | same Bofors L/60 shot, no unit carried it                          |
| shell/bullet40.zenite.fg.ammo               | file                      | present                        | removed (twin bullet40.us.zenite.fg)           | byte-identical twin                                                |
| shell/bullet20.zenite.ap.ammo               | file                      | present                        | removed (twin bullet20.ger.zenite.ap)          | same 20x138B Flak 38 round, no gun fired it                        |
| shell/bullet20.zenite.fg.ammo               | file                      | present                        | removed (twin bullet20.ger.zenite.fg)          | same                                                               |
| shell/bullet37.zenite.fg.ammo               | file                      | present                        | removed (twin bullet37.ger.zenite.fg)          | same values as the Flak 36 HE, no gun fired it                     |
| pz1.def:76                                  | {item}                    | "bullet20 zenite" 320          | "bullet20 ger zenite" 320                      | 20mm_flak38 takes only "bullet20 ger zenite"                       |
| fg_20mm_zenite.def:5                        | {item}                    | "bullet20 zenite fg"           | "bullet20 ger zenite fg"                       | pick-up item of the ground model                                   |
| loc ammo usa/ger shell.inc                  | 5 keys (20/40/37 zenite)  | present                        | parked in _dropped/desc.inc                    | localization README "Dropped keys"                                 |
| gun/40mm_bofors_36m                         | ("speed" s())             | 1150                           | 881                                            | 36M = licence L/60, real MV 850-880 m/s (Wikipedia), = 40mm_bofors |
| shell/bullet40_hun.zenite.ammo              | {damage blastwave}        | energy 0.5, area 3 4           | commented out                                  | solid AP shot, as bullet40.us.zenite.ap                            |
| gun/76mm_m5 (towed 3-inch M5)               | {filling}                 | "bullet76 us"                  | "bullet76 us3inch"                             | 76x585R case, the M7 family                                        |
| gun/76mm_m1a2, 76mm_m1a2_fury               | {filling}                 | (from 76mm_m5)                 | "bullet76 us" set in the file                  | 76 mm M1 keeps its 76x539R family                                  |
| np_m5cannon.def, _43.def                    | {item} / {weapon} filling | bullet76 us ap/apcbc/fg/hvap   | bullet76 us3inch ...                           | same counts; all four us3inch files exist                          |
| resupply_generic.inc box_ammo_small_us_76mm | resupply rows             | us ap/apcbc/fg                 | + us3inch ap/apcbc/fg                          | same counts ({max 7}{value 1})                                     |
| loc usa/common/eng shell.inc                | card text                 | "(M1A2/M5)", "(3-inch M7)", T4 | "(76mm M1)", "(3-inch M5/M7)", M93             | names follow the guns                                              |
| gun/76mm_m5 hvap (M1 family via from)       | damage_170 at20..at250    | 223 182 149 122 99 (T4)        | 239 208 175 147 124                            | real M93 RHA 0 deg at 100/500/1000/1500/2000 m                     |
| gun/76mm_m1a2_vet hvap                      | damage_170 ... max(210)   | 223 182 149 122 99             | 239 208 175 147 124                            | same                                                               |
| gun/76mm_m1a2_fury hvap                     | damage_215 ... max(220)   | 223 182 149 122 99             | 239 208 175 147 124                            | same                                                               |
| gun/76mm_m7 hvap                            | damage_170 ... max(200)   | 239 208 175 147 124            | unchanged, basis comment added                 | same                                                               |
| gun/76mm_kt26                               | {filling}                 | "bullet76 fg"                  | "bullet76 rus" (then "bullet76 rusreg", below) | BT-7A carries "bullet76 rus fg"                                    |
| np_t48_en.def / np_t48_us.def               | {item} / {weapon} filling | "ammo bullet57 ap/fg/apcr"     | "ammo bullet57 us-eng eng|us X"                | 57mm_oqf takes only "bullet57 us-eng"                              |
| 155gpf.def                                  | {item} / {weapon} filling | "bullet155 fg"                 | "bullet155 us fg"                              | 155mm_gpf takes only "bullet155 us"                                |

M93 row, how it is placed (GoH-scales rule): this mod's 76 mm rows hold the real 0 deg RHA figures at 100 / 500 /
1000 / 1500 / 2000 m in the cells at20 / at100 / at170 / at215 / at250 (M79: mod 155 133 110 90 74, real 154 131 107
88 72; Wikipedia "3-inch gun M5", US/UK 50 pct criteria). The real M93 (1036 m/s) on the same table: 239 227 208 191
175 160 147 135 124 at 100..2000 m, so the row is 239 208 175 147 124; muzzle cell at20 = 239. The numbers equal the
old GoH-copied row; the basis is now the real table.

### AA speeds at the real AP muzzle velocity

| file                              | key           | before                                       | after                                                | basis                                                                                                        |
|-----------------------------------|---------------|----------------------------------------------|------------------------------------------------------|--------------------------------------------------------------------------------------------------------------|
| gun/20mm_flak38                   | ("speed" s()) | 780                                          | 800                                                  | real AP-T MV 800 m/s, 148 g, 20x138B (Wikipedia 2 cm Flak 30/38); AA group v = AP MV                         |
| gun/20mm_flak38_x4                | speed (from)  | 780                                          | 800                                                  | follows 20mm_flak38                                                                                          |
| gun/20mm_type2                    | ("speed" s()) | 829                                          | 830                                                  | same barrel and 20x142 rounds as the Type 98 (Taki, AA Weapons); Type 98 MV 830 (Johnson 1944 via Wikipedia) |
| gun/20mm_scotti_x4                | ("speed" s()) | 780 (from 20mm_flak38)                       | 830                                                  | Scotti 20/77 MV 830 m/s (Wikipedia; 125 g HE, no AP figure), as 20mm_Scotti                                  |
| notes/robz-weapon-scales-real.tsv | 5 rows        | type2, 36M, scotti_x4 empty; flak38 file 780 | real rows filled, file_speed and speed_scale updated | sources in the rows                                                                                          |

- Type 2: Taki gives 950 m/s for both the Type 98 and Type 2 without naming the round; Wikipedia (Type 98, Johnson
  1944) gives 830 m/s and 890 m/s for the Type 100 HE-T. The AA group takes the AP MV, so 830 [I].
- 20mm_kwk30 (780) fires the same 20x138B rounds; not asked, not changed (real AP 800 would apply).

### Short Soviet 76 mm: own regimental rounds (tag rusreg)

| file                                     | key                   | before                    | after                                                             | basis                                                                                                |
|------------------------------------------|-----------------------|---------------------------|-------------------------------------------------------------------|------------------------------------------------------------------------------------------------------|
| shell/bullet76.rusreg.fg.ammo            | new file              | -                         | OF-350 HE, mass 8.2                                               | 76.2x167R regimental round (Wikipedia M1927); shell as bullet76.rus.fg.art; mass GoH bulletrus_76.he |
| shell/bullet76.rusreg.heat.ammo          | new file              | -                         | BP-350M HEAT, mass 5.72                                           | same; shell as bullet76.rus.heat; mass GoH bulletrus_76.heat                                         |
| gun/76mm_kt26                            | {filling}             | "bullet76 rus"            | "bullet76 rusreg"                                                 | KT-28 = tank form of the 1927 regimental gun                                                         |
| gun/76mm_kt26                            | {parameters "heat"}   | none                      | damage_heat 87 max(180)                                           | the HEAT block of 76mm_m43                                                                           |
| gun/76mm_m43                             | {filling}             | "bullet76 rus"            | "bullet76 rusreg"                                                 | 1943 regimental gun, same rounds                                                                     |
| gun/76mm_m43_2                           | {filling}             | "bullet76 rus fg" 6       | "bullet76 rusreg fg" 6                                            | same                                                                                                 |
| tank_light/bt7a/bt7a.def                 | item / weapon filling | "ammo bullet76 rus fg" 75 | "ammo bullet76 rusreg fg" 75                                      | count kept                                                                                           |
| cannon/m37/m43.def                       | items / filling       | rus fg 6, rus heat 5      | rusreg fg 6, rusreg heat 5                                        | counts kept                                                                                          |
| properties/resupply_generic.inc          | 5 rows added          | -                         | rusreg fg under 4 rus fg rows, rusreg heat under the rus heat row | same counts                                                                                          |
| localization/desc/mod/ammo/rus/shell.inc | 2 keys added          | -                         | "bullet76 rusreg fg", "bullet76 rusreg heat"                      | -                                                                                                    |
| notes/robz-shell-masses.tsv              | 2 rows added          | -                         | rusreg fg 8.2, heat 5.72                                          | tag I                                                                                                |

Matching round files now: 76mm_kt26 and 76mm_m43 "bullet76 rusreg" -> bullet76.rusreg.fg, bullet76.rusreg.heat;
76mm_m43_2 "bullet76 rusreg fg" -> bullet76.rusreg.fg. Neither gun matches bullet76.rus.canister or a divisional
file: they no longer take divisional AP, APCR, WP or canister rounds.

### QF 3.7-inch: APCBC replaced by the solid AP shot and a SAP round

| file                                  | key                  | before                       | after                                                                | basis                                                             |
|---------------------------------------|----------------------|------------------------------|----------------------------------------------------------------------|-------------------------------------------------------------------|
| shell/bullet94.eng.apcbc.ammo         | file                 | present                      | removed (merge\removed\)                                             | no source for a 3.7-inch APCBC                                    |
| shell/bullet94.eng.aphe.ammo          | new file             | -                            | SAP, tags big size_small highvel_medium shell_big pierce, mass 22.68 | GoH bulleteng_94_l50.aphe mass, burster 254 g (GoH gun filler)    |
| gun/93mm_vickers                      | projectileDamage     | 151                          | 150                                                                  | real AP shot at 100 m                                             |
| gun/93mm_vickers                      | damage_215 (AP shot) | 151 143 134 125 115          | 150 137 123 109 97                                                   | wwiitanks.co.uk I=26, 0 deg, at real 100/500/1000/1500/2000 m [K] |
| gun/93mm_vickers                      | {parameters "aphe"}  | none                         | 135 117 101 87 77                                                    | no real SAP figure: shot x GoH SAP/AP ratio per cell [I]          |
| cannon/vickers/vickers.def            | load                 | apcbc 5                      | ap 3 + aphe 2                                                        | no document: half and half, odd round to the shot                 |
| resupply_generic.inc (2 tables)       | rows                 | apcbc 2 {max 40} / 2 {max 7} | ap 1 {max 20} + aphe 1 {max 20} / ap 1 {max 4} + aphe 1 {max 3}      | totals kept                                                       |
| loc eng/shell.inc, weapon/eng/gun.inc | key / comment        | bullet94 eng apcbc           | bullet94 eng aphe "3.7-inch SAP Shell (semi-AP)"                     | -                                                                 |
| _dropped/desc.inc, dead-keys.tsv      | bullet94 eng apcbc   | kept                         | parked, dead                                                         | -                                                                 |
| notes/robz-shell-masses.tsv           | row                  | -                            | bullet94.eng.aphe 22.68, filler 0.254                                | GoH                                                               |

What it does to play: no duplicate round files; the towed 3-inch M5 fires the 3-inch rounds; the KT-28 and the 1943
regimental gun fire only short-case HE and HEAT; the 3.7-inch AA gun has a solid shot at the real figures and a
weaker SAP with a burster; Flak 38 and Japanese / Italian 20 mm AA at the real speed.

Left and why:
- US 76 mm M1 (bullet76.us) and 3-inch M7 (bullet76.us3inch): two families stay (other cartridge case).
- Not narrowed: 203mm_gun "bullet203" / 203b4 "ammo bullet203" (no tag set separates them from bullet203.us);
  37mm_m3/m5/m6 "bullet37 us" handed to the canister part (0zp). ap_37mm_zenite.def keeps "bullet37 zenite" (the
  base-game AP file).
- No BR-350A regimental file: no unit carries one (GoH: "not issued to T-28"; the M1927 late load and this mod's
  M1943 load are HE + HEAT), and no real regimental penetration row was sourced.
- No shrapnel round for the BT-7A (owner has not decided). No canister round for bt7a or m43.
- Speeds kept: 76mm_kt26 370 for all rounds (no sourced KT-28 MV); 76mm_m43 262 / heat 311 (Wikipedia M1927).
- Complete-round masses of the rusreg rounds are GoH's single bulletrus_76 values; the real short-case round is
  lighter (not found). Pick-up models of the new rounds are the divisional ones (shell_fg_76_zis3,
  shell_heat_76_obr27) [T].
- 3.7-inch: speed (793) and ranges unchanged, so no range-scale change. The old masses row of bullet94.eng.apcbc is
  left for the masses job (file now removed).

Open questions for the owner:
- BT-7A: a shrapnel round for the KT-28?

## 0zm. Big-calibre solid shot: class tag shell_big_no_filler

Owner, 2026-11-29: "Add the big caliber no filler and fit it in design".
Status: loose tree only, not run in the game. The odds are [T].

New class `shell_big_no_filler` for 85-105 mm solid shot. Its odds are the 85-105 block of each tank file times that
file's own 75-76 no-filler step. The safety counter goes one step below the filled class (7 -> 6), the same way the
small (4 -> 3) and medium (5 -> 4) classes do.

Medium tank (tank_medium.inc), filled -> no filler:

| file                   | key                       | before (shell_big) | after (shell_big_no_filler) | basis                         |
|------------------------|---------------------------|--------------------|-----------------------------|-------------------------------|
| tank_medium.inc        | pierce_internal_damage    | 0.75               | 0.68                        | x 0.90 (75-76 step 0.45/0.50) |
| tank_medium.inc        | pierce_crew_bail          | 0.75               | 0.69                        | x 0.92 (0.55/0.60)            |
| tank_medium.inc        | pierce_body__ammo_fire    | 0.18               | 0.14                        | x 0.77 (0.10/0.13)            |
| tank_medium.inc        | pierce_body__body_destroy | 0.15               | 0.075                       | x 0.50 (0.05/0.10)            |
| tank_medium.inc        | pierce_engine__fuel_leak  | 0.90               | 0.64                        | x 0.71 (0.50/0.70)            |
| tank_medium.inc        | pierce_turret__tear       | 0.10               | 0                           | 0 in every no-filler block    |
| penetration_safety.inc | counter step              | 7                  | 6                           | small 4 -> 3, medium 5 -> 4   |

The armoured-car, light-tank and heavy-tank blocks follow the same rule; the list is in
E:\arsenal-tmp\wave1\nofiller\odds_big_nf.json. The hit effect goes in generic.inc; the size readers (turret tear in
cannon.inc, cut_shield_part in tank.inc, pierce body break in new/tank_sounds_year.inc) treat it like shell_big.

Rounds that change class:

| file                                 | key   | before                                  | after                                             | basis                                             |
|--------------------------------------|-------|-----------------------------------------|---------------------------------------------------|---------------------------------------------------|
| set/stuff/shell/bullet88.eng.ap.ammo | {tag} | "big" "size_small" "shell_big" "pierce" | "big" "size_small" "shell_big_no_filler" "pierce" | 25-pdr AP shot; GoH base 88mm_qf25_mk1 filler 0   |
| set/stuff/shell/bullet94.eng.ap.ammo | {tag} | "big" "size_small" "shell_big" "pierce" | "big" "size_small" "shell_big_no_filler" "pierce" | 3.7-inch AP shot; GoH base 94mm_qf3_7_aa filler 0 |

What it does to play: the 25-pdr and 3.7-inch AP shot cause less internal damage, fewer fires and bail-outs and no
turret tear after a pierce than the filled 85-105 mm rounds.

Left, and why:
- bullet94.eng.apcbc: no mod and no GoH file has an APCBC for the 3.7-inch. Later the same day the file was removed
  and its SAP successor bullet94.eng.aphe (burster 254 g) carries shell_big (0zn).
- 10 other files keep shell_big because their filler is confirmed or the round is APHE by name: 85 rus aphe/aphebc,
  88 ger/gerl apcbc, 88 jap aphe, 90 us/usl apcbc, 90_ita ap (an Italian mod gives 0.180 kg), 100 rus aphe/aphebc,
  105 ger apc, 105 japl aphe.
- No verybig or maximum no-filler tag was added, because no solid shot is confirmed in those classes (152.rus.ap is
  still to check).

## 0zl. Rounds audit follow-up: Littlejohn Daimler, 1944 hero cards, Italian EP, KwK 37 smoke, Gates of Hell scales

Changed later the same day: 0zy prices the Littlejohn Daimler (mk2daimler_lj) as the Staghound I, 250 / 300 (was 210 /
250); the line "vehicle cards step 10 (Littlejohn +10 ...)" is superseded. Open (0zy): this topic reads RobZ at20 as
real 10 m, the 93mm_vickers rows put at20 at real 100 m.

Owner's words (2026-11-29), Allied side: on the Littlejohn "Add a new little John armored car"; on the hero cards
that still carried BR-471B in 1944 "yes and add a duplicate for 44 with slightly adjusted pricing". Axis side: on the
75/18 EP value "check historical"; on KwK 37 smoke "add"; on the broken t34_3_fin_vet "fix"; captured = "only if it
uses historically enemy ammunition like the ost t34". Both sides, third round: "For the little John and other
remember goh used its own scales".
Status: loose tree only, not run in the game. Follows 0zh (Allied side) and 0zi (Axis side).

### Allied side: Littlejohn Daimler and the 1944 hero cards

| file                                           | key                      | before     | after                                                                       | basis                                   |
|------------------------------------------------|--------------------------|------------|-----------------------------------------------------------------------------|-----------------------------------------|
| entity btr/mk2daimler/mk2daimler_lj.def (new)  | 2-pdr load               | -          | APSV Mk II 52 (Daimler total), no HE, no AP                                 | GoH daimler_mk2_lj: apcr2 only (51 + 1) |
| set/stuff/gun/40mm_oqf2pdr_lj (new)            | speed / damage_170       | -          | 1189 m/s; 124 / 103 / 86 / 71 / 59 at 20..250 m (at20 first 120, see below) | GoH 40mm_qf2_littlejohn APSV Mk II row  |
| set/stuff/shell/bullet40lj.eng.apcr.ammo (new) | APSV Mk II shot          | -          | pattern apcr, mass 3.6 as the mod's 40 mm shells                            | GoH bulleteng_40.littlejohn.apcr2       |
| eng/vehicles_43-44.set, vehicles_45.set        | card mk2daimler_lj       | -          | tags(all 44 45), cost 210 / 250                                             | mk2daimler_43 200 / 240 + 10            |
| rus/vehicles_44-45.set                         | isu_122_hero             | tags 44 45 | tags 45 (BR-471B)                                                           | BR-471B from 1945                       |
| rus/vehicles_44-45.set                         | isu_122_hero_44 (new)    | -          | vehicle isu122_44 (BR-471, same count), cost 7.0                            | 8.0 - 1.0 SP                            |
| rus_guard/vehicles_43-45.set                   | elite_is_2_hero          | tags 44 45 | tags 45 (BR-471B)                                                           | BR-471B from 1945                       |
| rus_guard/vehicles_43-45.set                   | elite_is_2_hero_44 (new) | -          | vehicle is2_elite_44 (BR-471 9), cost 19.0                                  | 20.0 - 1.0 SP                           |
| properties/resupply_generic.inc                | restock                  | -          | +5 "bullet40lj" "eng" "apcr" lines                                          | as the 2-pdr APCBC lines                |

- "No HE, no plain AP" is made by the filling: the Littlejohn gun fills "bullet40lj eng" and the plain 2-pdr fills
  "bullet40 eng", so neither loads the other's rounds. Wikipedia "Littlejohn adaptor" gives APSV Mk II 1,143 m/s and
  Mk I 88 mm at 450 m / 30 degrees.
- Prices: the price tool prices these vehicle and hero cards by hand (rule "hand"), so it gives no difference for a
  round. Chosen by hand in the mod's own steps: vehicle cards step 10 (Littlejohn +10: much more armour piercing, no
  HE); hero cards step 1.0 SP (1944 copies -1.0: the weaker AP). Hero limits, groups, charge, crews and fore unchanged.
- New supporting lines: unit.reg structure (mk2daimler_lj -> mk2daimler, is2_elite_44 -> is2), icons, wreck defs,
  vehicles_x extra line for is2_elite_44, bot.units.lua line for mk2daimler_lj, desc / info texts.

### Allied side, third round: the Littlejohn 2-pdr on the RobZ scales

The two scales:
- Gates of Hell (gamelogic.pak set/stuff/gun/.presets): `penetration_short/medium/long` put a..e at game 30 / 100 /
  155 / 205 / 250 m; the comment on `penetration` says game 250 m stands for 2 km real ("1/8th ish Scale"). The a..e
  values are real penetration at 100 / 500 / 1000 / 1500 / 2000 m, flat RHA (88 mm KwK 36 row 162/151/138/126/116 =
  the 30-degree table 120/110/100/91/84 x 1.35-1.38) [V numbers, I reading]. `mps()` takes the real muzzle velocity;
  the game speed is 0.75 x that ("global velocity"). Gun ranges are fixed presets (range_160 ... range_220).
- RobZ: damage_170 / damage_100 / damage_215 put at20 / at100 / at170 / at215 / at250 at game 20 / 100 / 170 / 215 /
  250 m, standing for real 10 / 500 / 1000 / 1500 / 2000 m (gun/.presets "IRL range"). Direct-fire guns are in rules
  group direct_hv (range_scale.rules.inc), a preset tier group, about 1/8 of the real effective range: minimum 170,
  short 190, medium 200, long 230, maximum 250. Speed = the real AP muzzle velocity (speed scale 1). Gravity 1.5.

Is the plain 2-pdr a match? Real AP Mk I at 30 degrees is 53 / 47 / 40 / 34 mm at 91 / 460 / 910 / 1400 m (Wikipedia
"Ordnance QF 2-pounder"; the table is tagged "failed verification").

| source      | real distances (m)             | AP penetration (mm)    |
|-------------|--------------------------------|------------------------|
| GoH AP Mk I | 100 / 500 / 1000 / 1500 / 2000 | 70 / 59 / 45 / 34 / 26 |
| GoH APHV    | 100 / 500 / 1000 / 1500 / 2000 | 74 / 64 / 50 / 38 / 29 |
| RobZ AP     | 10 / 500 / 1000 / 1500 / 2000  | 82 / 63 / 46 / 34 / 24 |

At 500-2000 m the rows stand for the same real distances and agree within 4 mm. The first point differs (GoH 100 m,
RobZ 10 m); the RobZ APCR row 101/78/55/39/26 against GoH 99/75/54/38/27 is the same case. What does not match is the
game placement: GoH puts 1000 m at game 155 m, RobZ at 170 m.

| file                                     | key               | before               | after                               | basis                                   |
|------------------------------------------|-------------------|----------------------|-------------------------------------|-----------------------------------------|
| set/stuff/gun/40mm_oqf2pdr_lj            | {range}           | hand {range 170 170} | none: ("range_minimum") tier 170    | direct_hv, as the plain 2-pdr           |
| set/stuff/gun/40mm_oqf2pdr_lj            | speed             | 1189 (GoH)           | 1189 real APSV Mk II                | Wikipedia QF 2-pdr 1189 m/s = GoH input |
| set/stuff/gun/40mm_oqf2pdr_lj            | damage_170 at20   | 120 (GoH a = 100 m)  | 124 (10 m, 100-500 m line back) [I] | RobZ at20 = real 10 m                   |
| set/stuff/gun/40mm_oqf2pdr_lj            | at100..at250      | 103 / 86 / 71 / 59   | same                                | GoH b..e = real 500..2000 m             |
| properties/robz/range_scale.rules.inc    | direct_hv members | -                    | + 40mm_oqf2pdr_lj, 2 comment lines  | rangescale rule                         |
| tools/rangescale/rules/robz.seed.inc     | direct_hv members | -                    | the same line                       | seed kept in line                       |
| notes/robz-weapon-scales-real.tsv        | row               | -                    | 40mm_oqf2pdr_lj, MV 1189            | real data                               |
| localization/desc/mod/weapon/eng/gun.inc | 40mm_oqf2pdr_lj   | "120 - 59 mm"        | "124 - 59 mm"                       | the new at20                            |

Max range 170 does not exceed the scaled real figure: 1/8 of the 2-pdr's 1400 m real effective range is 175. The
calibre x MV fit would give 190; it is not used.

Audit of the numbers rounds 1 and 2 took over that a scale touches (Allied side):

| file                         | key                 | value written                           | came from              | scale-safe |
|------------------------------|---------------------|-----------------------------------------|------------------------|------------|
| 40mm_oqf2pdr_lj              | range               | 170                                     | GoH range_170          | no, fixed  |
| 40mm_oqf2pdr_lj              | speed               | 1189                                    | GoH mps (a real input) | yes        |
| 40mm_oqf2pdr_lj              | damage at20         | 120                                     | GoH a (100 m)          | no, fixed  |
| 40mm_oqf2pdr_lj              | damage at100..at250 | 103/86/71/59                            | GoH b..e               | yes        |
| bullet40.eng.fg.ammo         | 2-pdr HE            | copy of the mod's bullet40.fg           | the mod                | yes        |
| bullet95.eng.sm.ammo         | 95 mm smoke         | the mod's 95 mm style, no speed / range | the mod                | yes        |
| bullet40lj.eng.apcr.ammo     | APSV shell          | mod 40 mm style                         | the mod                | yes        |
| M61 / M62 / BR-471 / BR-471B | rounds              | existing mod ammo files, counts only    | the mod                | yes        |

### Axis side: Italian EP, KwK 37 smoke, t34_3_fin_vet

| file                                 | key                          | before                  | after                       | basis                                                              |
|--------------------------------------|------------------------------|-------------------------|-----------------------------|--------------------------------------------------------------------|
| gun/75mm_m75_34                      | "cu" (EP) penetration        | 72 flat to 200 m        | 70 flat to 200 m            | Pignato via Cappellano 70 mm (the one Italian-sourced figure)      |
| gun/75mm_m75_32                      | "cu" (EP) penetration        | 70                      | 70 (comment only)           | same                                                               |
| gun/75mm_m75_18                      | "cu" (EP) penetration        | 70                      | 70 (unchanged)              | same                                                               |
| gun/47mm_m47_32 (47/40 inherits)     | "cu" (EP) penetration        | 60                      | 60 (comment only)           | no Italian figure; 55 calc (wwiitanks) / 112 table (unsourced)     |
| shell/bullet75.gers.sm.ammo (new)    | 7.5 cm Nbgr KwK smoke        | -                       | medium_smoke, 6.16 kg       | GoH base bulletger_75_l24.sm                                       |
| pz3n_body.inc (pz3n, pz3n_ss)        | HE / smoke                   | 31 / 0                  | 28 / 3                      | GoH panzer3n sm 4 of 79                                            |
| pz3n_42.def                          | HE / smoke                   | 31 / 0                  | 28 / 3                      | same                                                               |
| pz4d.def                             | HE / smoke                   | 40 / 0                  | 36 / 4                      | GoH panzer4d sm 4 of 79                                            |
| pz4e.def                             | HE / smoke                   | 40 / 0                  | 36 / 4                      | same                                                               |
| stug3e.def                           | HE / smoke                   | 24 / 0                  | 20 / 4                      | GoH stug3a sm 4 of 43                                              |
| sdkfz234_3.def                       | HE / smoke                   | 50 / 0                  | 44 / 6                      | GoH sdkfz234_3 sm 5 of 49                                          |
| resupply_generic.inc (first ger box) | bullet75 gers sm             | -                       | 1 per step, max 6           | as the 105 smoke row                                               |
| t34_3_fin_vet.def                    | AP / HE / rare / gun filling | bullet85_rus ap/fg/apcr | bullet85 rus aphebc/fg/apcr | no shell file carries bullet85_rus; tags as t34_3_fin; counts kept |

### Axis side, third round: Gates of Hell scales audit, 57mm_type2 in the range rules

What the Gates of Hell scales stand for [V]:
- GoH `gl/set/stuff/gun/.presets`, define "penetration": breakpoints 10/30/100/155/205/250 game m; its comment says
  250 m = 2 km real, about 1/8. So 30 = ~240 m, 100 = ~800 m, 155 = ~1240 m, 205 = ~1640 m real.
- GoH "global velocity" (.presets:7) = `{speed (* 0.75 %gv)}`: real m/s written, played at 0.75 x.
- Mod "damage" define (resource/set/stuff/gun/.presets:84): 20/100/170/215/250, also 1/8 with 250 = 2 km; direct_hv
  speed = 1 x real AP muzzle velocity. The breakpoints differ, so a GoH table or GoH speed can not be copied 1:1;
  flat values (damage_heat) have no breakpoints.

| file                         | key                 | value written | came from                                   | scale-safe                  |
|------------------------------|---------------------|---------------|---------------------------------------------|-----------------------------|
| gun/47mm_m47_32 (cu)         | damage_heat / max   | 60 / 200      | author value; max = gun range 200           | yes                         |
| gun/47mm_m47_32 (cu)         | speed               | 450 (kept)    | pre-existing author value                   | unverified                  |
| gun/75mm_m75_18 (cu)         | damage_heat / max   | 70 / 190      | Pignato; max = gun range 190                | yes                         |
| gun/75mm_m75_32 (cu)         | damage_heat / max   | 70 / 200      | Pignato; max = gun range 200                | yes                         |
| gun/75mm_m75_34 (cu)         | damage_heat / max   | 70 / 200      | Pignato; max = gun range 200                | yes                         |
| gun/qf45 (heat)              | damage_heat / max   | 115 / 180     | GoH flat mm value; max = mod range, not 170 | yes                         |
| gun/qf45 (heat)              | speed               | gun speed 370 | mod exception; GoH heat 280 not copied      | yes                         |
| bullet114_fin.heat.ammo      | heat_dmg / mass     | 6.5 / 12.79   | mod sister blast; GoH mass (allowed)        | yes                         |
| Grille, sdkfz138_1, bt42     | load counts         | -             | no scale key                                | yes                         |
| 20 mm HE, X5 fills, 75 smoke | no range/speed keys | -             | blast copies only                           | yes                         |
| gun/57mm_type2               | range / speed       | 190 / 900     | inherited base AS2 57mm_type1, not GoH      | was in no rule; fixed below |

| file                                           | key                  | before        | after                         | basis                            |
|------------------------------------------------|----------------------|---------------|-------------------------------|----------------------------------|
| resource/properties/robz/range_scale.rules.inc | direct_hv members    | no 57mm_type2 | 57mm_type2 added              | tier rule, 830 m/s gives 190 [I] |
| resource/properties/robz/range_scale.rules.inc | exception 57mm_type2 | none          | exception line with why       | no real MV or range found        |
| tools/rangescale/rules/robz.seed.inc (C:\dev)  | same two lines       | none          | same as above                 | seed mirrors rules               |
| notes/robz-weapon-scales-real.tsv              | 57mm_type2 row       | none          | row 190/190, 900, gravity 1.5 | base AS2 values [V]              |

No game value changed in the Axis third round.

What it does to play: a Littlejohn Daimler for 1944-45 with a strong AP shot and no HE; the 1944 hero IS-2 and
ISU-122 one SP cheaper with BR-471; Italian 75/34 EP 2 mm weaker; German short 75 mm tanks carry 3-6 smoke rounds in
place of HE.

Left, and why:
- Tetrarch Mk VII with Littlejohn (GoH tetrarch_mk7_littlejohn, APSV Mk II 50, 1944 airborne) is a clear second case;
  not built (reported only).
- The Littlejohn Daimler uses the plain Daimler model; the adaptor is not shown [T]. The real APSV shot mass is not
  in the source read; the mod's 40 mm value 3.6 is kept [I]. The Mk II penetration has no historical table; the GoH
  data row is used [I].
- 47 mm EP figure: no Italian source found; the author's 60 is kept. 47mm_m47_32 cu speed 450: real EP muzzle
  velocity not found; author value kept.
- Years: EP base fuze M41 -> 1941-42 [I]; EPS M42 1942 [I]; no dated issue order found. One file per calibre, no year
  split.
- t34_3_fin_vet is in no units set (t34_3_fin's card is commented out in axis_minor/vehicles.set:90).
- Some web pages refused the fetch (Battlefront forum 403), so that source was not read.
- 57mm_type2: no real MV or range found for the experimental Type 2; base values stay, exception documents it.
- qf45 heat 115 mm is a GoH flat figure taken as mm armour [I]; mod 105 mm heat sister is 110.
- 150mm_sig33a (barrage) has no heat block, same as the towed sig33; pre-existing.

Open questions for the owner:
- Build the Tetrarch Mk VII with the Littlejohn adaptor as well?

## 0zk. Blast test range sub-mod, blast redesign spec and canister study (no mod data changed)

Changed later the same day: 0zz recomputes all 5 mod values of the "Fragment inputs (wave 6)" block below:
bullet120.jap.fg 7.3 -> 6.7; mortar120.rus.hefg 4.0 -> 6.8 (ring 1@12-17 kept); 5cm_grenade.fg 1.0 @3-6 -> 1.2 @2.8-5.0
plus 0.1 @6.1; bullet37.jap.fg 1.8 -> 1.9 (the seed filler is now 0.058, owner "one ring"); bullet150.jap.fg 11.9 ->
14.2. 0zv adds the fuze test set to the blast test range sub-mod (no 0zk figure changes).

Followed by 0zp (2026-11-29): the canister rounds are built (design C) after this study.

Owner (2026-11-29, answers to the blast proposals): "For the redesign 1-4 make sense" / "Think further on how to
handle the fragmentation question in 5" / "8 yes" (the blast test range). Canister: "Not sure how to add canister to
mowas2 without tanking performance. Although hortens mod had it working good in gates of hell. Would also add the
effect to the shotgun, 45 Russian and 76 Russian scaled appropriately. Think about if it's translate able."
Status: no RobZ data file changed. The test range is a new sub-mod beside the mod, untested (not run in the game).

| file                                                                       | key                   | before | after                                              | basis                                  |
|----------------------------------------------------------------------------|-----------------------|--------|----------------------------------------------------|----------------------------------------|
| robz blast test range/mod.info                                             | Mod                   | none   | 3.262-3.262, Require robz realism mod 1.31.0       | skill mow-robz submod rules            |
| robz blast test range/resource/map/multi/robz_blast_range/                 | flat 500 m map        | none   | tools/testmap output                               | testmap map loads in game [V tool]     |
| robz blast test range/resource/map/single/robz_blast_test/blast_range/0.mi | units, start trigger  | none   | 118 units, crews board, HE added, hold fire, Fog 0 | spmis scaffold + build/post.js         |
| robz blast test range/resource/map/single/robz_blast_test/blast_range/map  | static props          | none   | 22 targets, 571 props incl. distance ladders       | notes robz-blast-units s5-6, -world s8 |
| robz blast test range/README.md                                            | how to use, lane plan | none   | tier table with blank column "seen"                | the three blast notes                  |

- Test range (`E:\RobZ Realism\robz blast test range\`): one single-player mission on a tool-made flat map. Lanes of
  soldiers (player and AI, plain and elite, 2-30 m), vehicles, world objects and crewed guns with distance ladders; a
  player gun line with one gun per tier (37, 75, 88, 105, 150, 203 mm, 12 cm mortar, 28 cm rocket) and pioneers with
  grenades and satchels. The README has the expected break distances from the blast notes.
- Left out of the range: no scripted "spawn this ammo's blast" trigger (the AS2 mission commands have none [V engine];
  actor_fire {attack position} fires the loaded round only); delivery is manual attack ground [T]. No respawn: restart
  the mission between tiers. No 150 mm v14 / v18 shells: no gun on the gun line carries them (sFH 18 with v12 only).
- Redesign spec: `notes/robz-blast-redesign-spec.md`, plan only, being revised after the owner's third answers
  (D1-D9). No mod data and no tool code changed.
- Canister study: `notes/robz-canister-study.md`, read-only study and design proposal; nothing changed.

Fragment inputs (wave 6, 2026-11-29; records: E:\arsenal-tmp\wave6\masses.records.md). Owner: "Fragment inputs 1
reference goh 2 warhead only". No mod file changed: the corrected projectile masses, fillers and warhead cases are
written only in the planning seed E:\arsenal-tmp\wave1\redesign\rules.tsv (old copy: rules.pre-wave6.tsv), as the
fragment inputs. No BALANCE rows, no CHANGES bullet. Mod values built on the old
fillers, left as they are for a later pass:

| file                                       | key                     | value now    | built on | new filler |
|--------------------------------------------|-------------------------|--------------|----------|------------|
| shell/bullet120.jap.fg.ammo                | "fg_medium" args        | 7.3          | 3.83 kg  | 2.64 kg    |
| reactive/mortar120/mortar120.rus.hefg.ammo | "fg_minimum" args, ring | 4.0, 1@12-17 | 1.58 kg  | 2.789 kg   |
| reactive/5cm_grenade.fg.ammo               | blastwave               | 1.0 @3-6     | 0.25 kg  | 0.141 kg   |
| shell/bullet37.jap.fg.ammo                 | "fg_minimum_low" args   | 1.8          | 0.075 kg | 0.1 kg     |
| shell/bullet150.jap.fg.ammo                | "fg_heavy" args         | 11.9         | 5 kg     | 6.35 kg    |

Open questions for the owner:
- Range: is manual attack ground enough to deliver each tier, or is a scripted delivery wanted later?

## 0zj. Captured equipment: one rare round

Corrected by 0zl: in t34_3_fin_vet the strings "bullet85_rus ..." are now "bullet85 rus aphebc / fg / apcr" (no shell
file carried bullet85_rus); counts kept.

Owner (2026-11-29): "Limit all captured equipment to 50 percent chance of one rare round."
Status: loose tree only, not run in the game.

Done: the safe half. Every captured unit that carried a rare round now carries ONE, through one shared macro
(`properties/robz/captured.inc`, define `captured_rare`). The rounds taken off went to the unit's plain AP count,
so each stowage total is unchanged. The 50 % chance is NOT in: the engine has no way to give or take one item of
a vehicle's load by chance (no chance field on an inventory item, no script action that adds or removes one item,
no random pick in the MP unit sets). The reasons and code lines are in the include's header.

Rule used: a unit is captured when its GUN is enemy-built and taken by capture. A captured gun on a home or bought
chassis counts (TACAM R-2); a home gun on a captured chassis does not (PzKpfw 756(r)). Lend-lease, licence builds,
purchases and supply between allies do not count.

| file (entity/-vehicle/...)              | key                      | before | after | basis                                      |
|-----------------------------------------|--------------------------|--------|-------|--------------------------------------------|
| tank_light/tacam_t60/tacam_t60.def      | bullet76 rus apcr        | 5      | 1     | captured Soviet 76 mm, Romanian TACAM T-60 |
| tank_light/tacam_t60/tacam_t60.def      | bullet76 rus br350b      | 27     | 31    | +4 from the rare round, total 64 kept      |
| tank_light/tacam_r2/tacam_r2.def        | bullet76 rus apcr        | 5      | 1     | captured Soviet ZiS-3 on the R-2 chassis   |
| tank_light/tacam_r2/tacam_r2.def        | bullet76 rus br350b      | 27     | 31    | +4, total 64 kept                          |
| tank_medium/t34_3_fin/t34_3_fin.def     | ammo bullet85 rus apcr   | 5      | 1     | Finnish captured T-34-85                   |
| tank_medium/t34_3_fin/t34_3_fin.def     | ammo bullet85 rus aphebc | 14     | 18    | +4, total 55 kept                          |
| tank_medium/t34_3_fin/t34_3_fin_vet.def | ammo bullet85_rus apcr   | 5      | 1     | Finnish captured T-34-85, veteran          |
| tank_medium/t34_3_fin/t34_3_fin_vet.def | ammo bullet85_rus ap     | 30     | 34    | +4, total 61 kept                          |
| properties/robz/captured.inc (new)      | captured_rare count      | -      | 1     | one place to change the count              |

Captured and already without a rare round (no change): t34_2_ger, t34_3_ger2 (Beutepanzer T-34/85 hero),
76mm_m1909_fin (76 K/02).

Left, and why:
- The 50 % chance: no engine mechanism (see the include). A later engine-side action, or two defs plus a picker,
  would be needed.
- pzkpfw756 (KV-1 with a German 7.5 cm KwK 40, apcr 4): German gun, so not counted.
- bt42 (QF 4.5 in howitzer bought from Britain, on a captured BT-7): not counted; it has no rare round anyway.
- skoda_75mm_gebirgskanone (Italian, WWI reparation, heat 5): not counted; owner's call.
- 37mm_bofors (Finnish, bought, apcr 5), 155mm_mle1917 (bought / aid): not captured.
- t34_3_fin and t34_3_fin_vet are in no MP unit set now (the line in axis_minor/vehicles.set:90 is commented out);
  they were changed anyway for maps and later use.
- Resupply: a supply truck fills a vehicle's main gun up to the def's own count, so it gives back at most the one
  round [V code, T in a match]. A player can still drag rare rounds by hand from a crate or another vehicle [I].

Open questions for the owner:
- The 50 % chance: wait for an engine-side action, or make two defs per unit plus a picker?
- Does the Skoda 75 mm mountain gun (WWI reparation, heat 5) count as captured?

## 0zi. Rounds audit, Axis side: missing rounds added, early rounds taken out, units split by year

Corrected by 0zl: 75mm_m75_34 EP 72 -> 70; KwK 37 smoke now added on six units; 57mm_type2 now in the range scale rules.

Owner (2026-11-29): "Add the other shells. Gates of hell base is a great reference to what shells were available at
what time. If there are differences then split the model by year." / "Nimrod had a heat round" (kept as it was).
Status: loose tree only, not run in the game.
Reference table: E:\arsenal-tmp\wave1\rounds-axis\reference-table.md. Audit: notes/robz-rounds-audit-axis.md.
Paths under resource/set/stuff/ or resource/entity/ (defs).

| file                                        | key                           | before                | after                  | basis                                                        |
|---------------------------------------------|-------------------------------|-----------------------|------------------------|--------------------------------------------------------------|
| shell/bullet20_ita.zenite.fg.ammo           | new 20 mm HE (Breda / Scotti) | -                     | copy of 20x138B HE     | GoH Finnish 20 ItK/35 Breda ap+he; Valour 20mm_m35 ap+he     |
| shell/bullet20_hun.zenite.fg.ammo           | new 20 mm HE (Solothurn 36M)  | -                     | copy of 20x138B HE     | same cartridge [I]; coordinator S15                          |
| shell/bullet20_pol.zenite.fg.ammo           | new 20 mm HE (FK-A wz.38)     | -                     | copy of 20x138B HE     | coordinator S15; no unit carries it                          |
| 20mm_breda_1935.def                         | AP / HE                       | 150 / 0               | 75 / 75                | GoH Breda units about 1:1                                    |
| ab41.def                                    | AP / HE                       | 456 / 0               | 228 / 228              | same                                                         |
| 22.def (Scotti 20 mm)                       | AP / HE                       | 108 / 0               | 54 / 54                | same                                                         |
| fiataa35.def                                | AP / HE                       | 480 / 0               | 240 / 240              | same                                                         |
| m15_contraereo.def                          | AP / HE                       | 1600 ("bullet20_ita") | 800 / 800              | same                                                         |
| csaba39m.def                                | AP / HE                       | 1350 / 0              | 675 / 675              | same                                                         |
| l335c.def                                   | AP / HE                       | 400 / 0               | 200 / 200              | same                                                         |
| toldi1.def                                  | AP / HE                       | 320 / 0               | 160 / 160              | same                                                         |
| shell/bullet47_ita.cu.ammo                  | new 47 mm EP HEAT             | -                     | heat_dmg 2.2, 6.5 kg   | Valour bullet47_ita.heat; miniatures.de table                |
| shell/bullet75_ita.cu.ammo                  | new 75 mm EP HEAT             | - (p40 loaded it)     | heat_dmg 3.5, 11.9 kg  | Valour EPS M42; US TTT Feb 1943                              |
| gun/47mm_m47_32 (47/40 inherits)            | "cu" penetration              | 60 at 0-100 m, then 0 | 60 flat to 200 m       | author value; HEAT is flat with range                        |
| gun/75mm_m75_32                             | "cu" penetration              | 70 at 0-100 m, then 0 | 70 flat to 200 m       | author value                                                 |
| gun/75mm_m75_34                             | "cu" penetration              | 72 at 0-100 m, then 0 | 72 flat to 200 m       | author value                                                 |
| gun/75mm_m75_18                             | "cu" penetration              | none                  | 70 flat to 190 m       | Pignato 70 mm; Valour 100, table 120 (lower one taken)       |
| m7518.def (Semovente 75/18)                 | AP / EP / HE                  | 16 / 0 / 20           | 11 / 5 / 20            | stug3e HEAT share 14 %                                       |
| as423.def (AS42 47/40)                      | AP / EP / HE                  | 20 / 0 / 20           | 18 / 2 / 20            | GoH pak36_late HEAT share 5 %                                |
| p40.def                                     | EP                            | 6 (no file)           | 6 (file now exists)    | unchanged                                                    |
| shell/bullet114_fin.heat.ammo               | new 114 mm HEAT (BT-42)       | -                     | heat_dmg 6.5, 12.79 kg | GoH bt42 heat; Project Realism; 1944                         |
| gun/qf45                                    | "heat" penetration            | none                  | 115 flat to 180 m      | GoH 114mm_psvh18 heat 115                                    |
| bt42.def                                    | HE / HEAT                     | 24 / 0                | 21 / 3                 | GoH bt42 6 of 49                                             |
| grille.def                                  | HE / HEAT / smoke             | 9 / 0 / 6             | 6 / 3 / 6              | sig33b HEAT share; I Gr 39 Hl/A 1943 [I]                     |
| sdkfz138_1.def (Grille M)                   | HE / HEAT / smoke             | 9 / 0 / 6             | 6 / 3 / 6              | same                                                         |
| 37mm_bofors.def (Finnish)                   | AP / HE / APCR                | 42 / 58 / 5           | 47 / 58 / 0            | GoH base, Project Realism, Horten: AP + HE only              |
| gun/20mm_flak38_x4                          | filling                       | "bullet20 zenite"     | "bullet20 ger zenite"  | X5: any nation's 20 mm could be reloaded                     |
| gun/20mm_type2                              | filling                       | "bullet20 zenite"     | "bullet20 jap zenite"  | X5                                                           |
| gun/47mm_type1                              | filling                       | "bullet47"            | "bullet47 jap"         | X5                                                           |
| gun/57mm_type2 (new mod file)               | filling                       | base "bullet57"       | "bullet57 jap"         | X5 (base file copied as a from-line + filling)               |
| cannon/pak36/pak36_41.def (new)             | AP / HE / APCR / Stielgr. 41  | (pak36) 6 / 5 / 5 / 5 | 11 / 5 / 5 / 0         | X7: Stielgranate 41 issued 1942; GoH heat only on pak36_late |
| ger/vehicles_41.set, ger_ss/vehicles_41.set | 1941 PaK 36 card / vehicle    | pak36                 | pak36_41               | X7; 1942 cards keep pak36                                    |

Left, and why:
- X4 (37 mm PaK / KwK filling "bullet37 ger" also takes the Flak 37x263B rounds): no tag change possible without
  renaming files; every item already resolves to the PaK file by read order. Only box reloads can pick a Flak round.
- X6 (Brixia infantry round): no soldier carries brixia45_m35; left.
- N12 (sFH 18 Gr 39 Hl/A): no troop use found; GoH has it in the gun list only, no GoH unit loads it.
- Open: PaK 38 HEAT date, leFH 18 PzGr, Hungarian 40 mm and 75 mm rows (Valour only), Japanese 90 mm mortar smoke
  (MACE only), KwK 37 smoke (GoH yes, no mod file), prototypes, captured units (part "captured", 0zj).
- vehicles_40.set (included by no units list) still names pak36.

Open questions for the owner:
- PaK 38 HEAT date, leFH 18 PzGr, Hungarian 40 mm and 75 mm rows, Japanese 90 mm mortar smoke, KwK 37 smoke: which
  source settles them, as GoH does not?
- Should vehicles_40.set (included by no units list) move to pak36_41 as well?

## 0zh. Rounds audit, Allied side: missing rounds added, early rounds taken out, units split by year

Corrected by 0zl: the Littlejohn Daimler is built (mk2daimler_lj); isu_122_hero and elite_is_2_hero are 1945 only,
with new 1944 copies on BR-471.

Owner (2026-11-29): "Add the other shells. Gates of hell base is a great reference to what shells were available at
what time. If there are differences then split the model by year." "Did these small guns have the he?" "Do the 2lb he
then"
Status: loose tree only, not run in the game.

Load counts keep each unit's total. Splits use the mod's own ratio on a sister unit (m4a3_75 28 M61 : 10 M72,
m4a3e2_jumbo_76 32 M62 : 10 M79), GoH churchill_mk5 (23 HE : 23 smoke) or the author's commented 2-pdr line (AP : 27 HE).
Reference table: E:\arsenal-tmp\wave1\rounds-allies\reference-table.md.

| file (entity/-vehicle/...)               | key                              | before                | after                                       | basis                                                      |
|------------------------------------------|----------------------------------|-----------------------|---------------------------------------------|------------------------------------------------------------|
| cromwell_mk_vii/cromwell_mk_iv.def       | 75 mm AP                         | M72 29                | M61 21 + M72 8                              | N1, GoH M61 1942, m4a3_75 ratio                            |
| churchill_mk_vii/churchill_mk_vii.def    | 75 mm AP                         | M72 30                | M61 22 + M72 8                              | N1                                                         |
| churchill_crocodile.def                  | 75 mm AP                         | M72 30                | M61 22 + M72 8                              | N1                                                         |
| staghound_mk3.def                        | 75 mm AP                         | M72 39                | M61 29 + M72 10                             | N1                                                         |
| m4a1_eng.def                             | 75 mm AP                         | M72 37                | M61 27 + M72 10                             | N1                                                         |
| m4a2.def                                 | 75 mm AP                         | M72 52                | M61 38 + M72 14                             | N1                                                         |
| m4/m4sherman.def                         | 75 mm AP                         | M72 36                | M61 27 + M72 9                              | N1                                                         |
| m4a1.def                                 | 75 mm AP                         | M72 37                | M61 27 + M72 10                             | N1                                                         |
| m4a1_76w_eng.def, m4a2_76w.def           | 76 mm AP                         | M79 28                | M62 21 + M79 7                              | N2, jumbo_76 ratio                                         |
| cromwell_mk_vi.def, cromwell_mk_viii.def | 95 mm HE                         | HE 54                 | HE 27 + smoke 27                            | N4, GoH churchill_mk5                                      |
| churchill_mk_v_cs.def                    | 95 mm HE                         | HE 41                 | HE 21 + smoke 20                            | N4                                                         |
| m114.def, m114_vet.def                   | 155 mm                           | M112 AP 3, HE 6       | no AP, HE 9                                 | X1, M112 is the Long Tom shell                             |
| zis3_42.def                              | 76 mm (1942 set)                 | HEAT 5, AP 6, HE 6    | no HEAT, AP 8, HE 9                         | X8, BP-350M May 1943                                       |
| kv1_42.def, kv1s_42.def (new, 1942)      | 76 mm                            | APCR 4, HEAT 5, AP 18 | AP 27                                       | X9, GoH kv1_42                                             |
| is2_44, is2_guard_44 (new, 1944)         | 122 mm AP                        | BR-471B               | BR-471 (same count)                         | X10, BR-471B 1945 (source over GoH)                        |
| isu122_44, isu122_guard_44 (new, 1944)   | 122 mm AP                        | BR-471B               | BR-471 (same count)                         | X10                                                        |
| m30_1938_41 (new, 1941-42 how_b card)    | 122 mm                           | HEAT 4, HE 8          | no HEAT, HE 12                              | X11, BP-460A 1943                                          |
| mk2daimler_43 (new, 1943-45)             | 2-pdr                            | AP 52                 | APCBC 34 + HE 18                            | N5, GoH daimler_mk2 late war                               |
| mk7_43 (new, 1943-45)                    | 2-pdr                            | AP 50                 | APCBC 32 + HE 18                            | N5, GoH tetrarch_mk7 late war                              |
| mk3_43 (new, 1943-45)                    | 2-pdr                            | AP 61                 | APCBC 61, no HE                             | N5, GoH valentine7                                         |
| set/stuff/shell (new files)              | bullet40.eng.fg, bullet95.eng.sm | -                     | 2-pdr HE (copy of bullet40.fg), 95 mm smoke | the 2-pdr filling "bullet40 eng" does not load bullet40.fg |
| properties/resupply_generic.inc          | restock lines                    | -                     | +5 2-pdr HE, +2 95 mm smoke                 | same values as the sister line                             |

Card lines: rus 41/42 how_b -> m30_1938_41; rus 42 kv1/kv1s -> *_42; rus 44-45 and rus_guard 43-45 is2 / isu122
(and _guard) -> old line 1945 only, new *_44 line for 1944; eng 43-44 and 45 mk7 / mk2daimler / mk3 -> *_43. The 1941-42
cards keep the old units. New units carry unit.reg structure lines, icons (.ebm frames of the parent; is2_44 uses the
vanilla is2_44 icon), wreck defs, bot.units.lua lines and desc / special texts.

Left, and why:
- Littlejohn: it fired only its own APCNR (no HE, no plain AP), so it needs its own unit; not made (owner's call).
- Captured units: rare rounds are part `captured`'s work (0zj); no Allied captured unit found in this part.
- Matilda APCBC, 6-pdr HE 1942, 17-pdr HE, 105 mm M67, M10 (eng) M62, 57 mm APDS, BR-412B, 57 / 45 mm APCR dates,
  203 / 280 mm concrete rounds, 3.7 in APDS, qf2 towed 2-pdr HE, 37 mm M51: GoH does not settle them; open.
- Hero cards isu_122_hero and elite_is_2_hero keep BR-471B in 1944 (hero units, not split).
- M114 can still restock M112 from the boxes (filling "bullet155 us"); Soviet boxes hold no US 75 / 76 mm rounds for the
  lend-lease M4A2 (this was so before).
- info/entity long texts for the new units are not written (zis3_42 has none either); bot.units.lua is generated by
  gen_botdata.ps1, so the next run must keep the new lines.

Open questions for the owner:
- Littlejohn: make its own unit with the APCNR only?
- The rows GoH does not settle (Matilda APCBC to 37 mm M51, listed above): which source decides them?
- Should the hero cards isu_122_hero and elite_is_2_hero be split by year as well?

## 0zg. "Nebelwerfer 42" is the 28/32 cm Nebelwerfer 41; Ha-To muzzle blast and bomb mass

Changed later the same day: 0zy sets nebelwerfer42.def mass 800 -> 1130 (crew 2, rechargeTime 250 kept; owner "set
1130", "Keep") and the Ha-To def mass 24000 -> 14300 (the 1530 kg load is now 10.7 %); the open questions on both are
answered.

Owner (2026-11-29): "Nebelwerfer 42 is actually the 28/32 so change it and its name and local as such." For the
Ha-To: "Muzzle blast no smoke"; "Correct wrong shell masses".
Status: loose tree only, not run in the game.

| file                                              | key                       | before                            | after                                   | basis                                                      |
|---------------------------------------------------|---------------------------|-----------------------------------|-----------------------------------------|------------------------------------------------------------|
| set/stuff/reactive/nebel42.weapon                 | speed                     | 105.6                             | 47.85                                   | 0.33 x real MV 145 m/s of the 28/32 cm Wurfkoerper         |
| set/stuff/reactive/nebel42.weapon                 | gravity                   | 3.34541                           | 0.686887                                | rocket group arc 100 3: 3 x (47.85/100)^2, as wurfrahmen40 |
| set/stuff/reactive/nebel42.weapon                 | range                     | 250 250                           | 230 230                                 | rocket line 204 + 14.6 x 1.925 km = 232.1, round 5; < 250  |
| properties/robz/range_scale.rules.inc             | rocket exception nebel42  | 21 cm NbW 42, 7.85 km, range 250  | (none; comment line)                    | now on the group values                                    |
| tools/rangescale/rules/robz.seed.inc (tools repo) | rocket exception nebel42  | as above                          | (none; comment line)                    | seed kept in line                                          |
| notes/robz-weapon-scales-real.tsv                 | nebel42 row               | 21 cm NbW 42, 320 m/s, 7850 m     | 28/32 cm NbW 41, 145 m/s, 1925 m        | Wikipedia 28/32 cm Nebelwerfer 41                          |
| localization desc/mod/entity/ger/v22.inc          | nebelwerfer42             | 280/320mm Nebelwerfer 41          | 28/32 cm Nebelwerfer 41                 | owner                                                      |
| localization desc/mod/squad/unlisted.inc          | nebelwerfer42_ss(ger_ss)  | 280/320mm Nebelwerfer 41          | 28/32 cm Nebelwerfer 41                 | owner                                                      |
| localization desc/mod/weapon/common/reactive.inc  | nebel42                   | 280/320mm Nebelwerfer 41 rockets  | 28/32 cm Nebelwerfer 41 rockets         | owner                                                      |
| localization info (vanilla -> mod ger/v22)        | info/entity/nebelwerfer42 | vanilla text: 300mm rockets, 1944 | 28/32 cm NbW 41 text (2 sentences)      | vanilla text described another launcher                    |
| entity/-vehicle/btr/ha-to/ha-to.def               | props                     | ... "nebelwerfer" ...             | ... "muzzle_maximum_nodust" ...         | the Karl's heavy-mortar muzzle blast; no startsmoke        |
| set/interaction_entity/tank.inc                   | "ha-to tank" block        | sound + burn only                 | + death blast handlers of "nebelwerfer" | death blast kept (explosive 50: 2 blastwaves, crater)      |
| set/stuff/reactive/30cm_rocket.ammo               | mass                      | 60                                | 170                                     | 170 kg bomb of the Type 3 300 mm mortar                    |

- The rocket group uses 1925 m (28 cm Spreng) for the Wurfrahmen 40, swg41 and nebel; nebel42 follows it (32 cm Flamm
  2200 m would give 236.1 -> 235). Identifiers and file names stay (nebel42, nebelwerfer42); comments say they are
  historical.
- Ha-To load check: box 8 x 10 cells, cell weight 15000 (tank_unarmed.ext); bomb inventory size 6 2, weight 80; ammo
  stacks (same stuff), so 9 bombs fit in one stack (room 187). Load 9 x 170 = 1530 kg (was 540) on mass 24000. A
  vehicle's load only enters the push ratio (eChassisVehicle.cpp:648, 1079); there is no load limit and no slow-down
  when not pushing.

Left, and why:
- wurfrahmen40, nebel, swg41 keep range 250 (rule 230, inside the 10 % tolerance). Same rounds as nebel42 at 230 now.
- nebelwerfer42.def: mass 800 kg vs real 1130 kg empty; crew 2 (real crew not on the source page); rechargeTime 250
  (real reload not on the page). Not changed: not clear-cut. Barrels 6 = six frames, matches.
- reactive/nebel42.ammo (21 cm rocket) and panzerwerfer42.ammo: no weapon fires them in the mod (vanilla nebel42.weapon
  and panzerwerfer42.weapon did); still listed in resupply_generic.inc (nebel42 lines 97, 325, 2738; panzerwerfer42 line
  2736) and in base gamelogic.pak resupply_generic.inc 145/147. Not in any def, set or map (mod, base map paks). Kept.
- desc/ammo/nebel42 "280mm Nebelwerfer 42 rocket" (the orphan ammo) left as is.
- Ha-To: bomb weight 80 and the blast block and view line of 30cm_rocket.ammo untouched; Ha-To def mass 24000 vs real
  14.3 t.

Open questions for the owner:
- Should wurfrahmen40, nebel and swg41 also go from 250 to the rule's 230, as nebel42 did?
- nebelwerfer42.def: set mass 1130 kg, and which crew and reload, from which source?
- Ha-To def mass 24000 against the real 14.3 t: change it?

## 0zf. Blast values by filler: proposal fixes, tier fixes, grenades, large blocks on the cube-root curve

Changed later the same day: 0zz puts bullet150.jap.fg on 14.2 (fg_heavy line, was 11.9), so L3 (Type 89 gun held at 11.9
on the shared filling) now reads 14.2 through the shared file; its open question stands. 0zz also moves
bullet120.jap.fg, bullet37.jap.fg, mortar120.rus.hefg, 5cm_grenade.fg, bullet105.japl.fg, mortar90.fg and mortar150.fg
(table in 0zz).

Corrected by 0zo: goliath.ammo layers 1-2 are now 63.5@5-12.5 / 28.6@12.5-24 (100 kg charge); layers 3-4 kept, soldier
kill radius held at 31.1 m.

Owner (2026-11-29): "The lunge mine should only have its anti infantry blast. 30 seems wrong give. The size of the
heat warhead. Recoiless also seems high." / "Change the Goliath to 47 and such." / "I don't understand why the storm
tiger question is a thing." / "I don't understand the m42a1 question" / "The bursting charge is mostly used for
internal damage odds" / "Adjust" (marginal rows) / "12 per item". Later the same day: "For sturmtiger and others
adjust to fit cubic then".
Status: loose tree only, not run in the game. Source: notes/robz-blast-proposals.md sections 2-6 and the filler
audit notes. Lines: fg_minimum 2.10 + 2.06 x kg, fg_minimum_low 1.59 + 5.34 x kg, fg 3.58 + 2.11 x kg,
fg_medium 4.64 + 0.79 x kg, fg_heavy 3.31 + 1.72 x kg, fg_maximum between the author's points, 1.06-2.03 kg gap
along the tier ends (5.7 - 6.2); charges 10 per kg; values in 0.1 steps.
Paths under resource/set/stuff/ unless given.

| file                                           | key           | before                                       | after                                                    | basis                                                                                                   |
|------------------------------------------------|---------------|----------------------------------------------|----------------------------------------------------------|---------------------------------------------------------------------------------------------------------|
| reactive/8cm_wurfgranate.ammo                  | blast macro   | fg_rocket_medium 5.0                         | fg_minimum 3.2                                           | R1: 0.6 kg, M-8 point (3.78 x cube root kg)                                                             |
| reactive/tulip.ammo                            | first energy  | 9                                            | 13.1                                                     | R2: 5.45 kg x 2.41 (M-13 point)                                                                         |
| reactive/nebel.incendiary.ammo                 | blast layers  | 25@1.5-4, 15.5@4-8, 1.2@12-18                | 1.2@4-8 (burster only)                                   | R3: oil is not explosive; shape of mortar120.rus.inc; fire kept                                         |
| reactive/20cm_rocket.ammo                      | 4 layers      | 25 / 12.5@7.4-12.5 / 1.2@19.25-28.5 / 0.1@35 | 27.5@2-5.5, 12.4@5.5-10.5, 1.2@17-24, 0.1@27.5           | R4: first set to 13 / 6.5@4.4-7.5 / 1.2@11.6-17.1 / 0.1@21, then refitted to the cube root the same day |
| reactive/goliath.ammo                          | layers 1, 2   | 30, 15                                       | 47, 18.6                                                 | R6 / owner Q1; outer layers kept (still wider)                                                          |
| shell/bullet20x105b_hun.fg, bullet25_fra.fg    | macro         | fg 0.8 / 0.9                                 | fg_minimum_low 0.8 / 0.9                                 | S1                                                                                                      |
| shell/bullet37_fin, 37_ita, 40_hun, 47_ita .fg | macro         | fg 1.8/1.8/1.9/2.2                           | fg_minimum_low, values kept                              | S2                                                                                                      |
| shell/bullet75_hun, 75_ita, 76_rus .fg         | macro         | fg 3.5/3.5/3.8                               | fg_minimum, values kept                                  | S3 (macro only)                                                                                         |
| shell/bullet76.us.fg                           | macro, value  | fg_minimum_low 3.0                           | fg_minimum 2.0                                           | S4 / owner Q4: author's row M42A1 0.39 kg 2.0                                                           |
| shell/bullet76.us3inch.fg                      | value         | fg_minimum 2.0                               | 2.0 (comment only)                                       | S6 / owner Q4                                                                                           |
| shell/bullet76.rus.fg.art                      | value         | fg_minimum 3.8                               | 3.4                                                      | S5: 0.621 kg -> 3.38                                                                                    |
| shell/bullet50.ger, 50.gerl, 50 .fg            | value         | fg_minimum_low 2.2                           | 2.5                                                      | S7: 0.166 kg = 0.17 kg anchor (line 2.48)                                                               |
| shell/bullet47.jap.fg, bullet47.fg             | value         | fg_minimum_low 2.1                           | 2.5                                                      | S8: 0.18 kg at the anchor (line 2.55)                                                                   |
| shell/bullet75.japl.fg                         | value         | fg_minimum 3.5                               | 3.1                                                      | S9: 0.49 kg -> 3.11                                                                                     |
| shell/bullet37.ger.heat                        | blast ring    | 1.2@4-6                                      | 1.2@4.6-9.3                                              | S10: 2.42 kg -> 6.6 (fg_medium); heat_dmg area ring only, no core                                       |
| shell/bullet75.usm8.heat                       | heat_dmg      | 3.5                                          | 3.1                                                      | S11: 0.4788 kg -> 3.09 [I]                                                                              |
| shell/bullet75.ger/gerlg/gerp/gers.heatb       | heat_dmg      | 3.5                                          | 3.9                                                      | S12: 0.894 kg -> 3.94 [I]                                                                               |
| shell/bullet57.us-eng.us.apcbc                 | tag           | shell_small                                  | shell_small_no_filler                                    | S13: solid shot, as the other 57 mm eng/us shot                                                         |
| shell/bullet75_hun.apcr                        | tag           | shell_medium                                 | shell_medium_apcr                                        | S14: as bullet75.ger/gerl/gerp.apcr, 76.rus.apcr                                                        |
| shell/bullet85.rus.fg                          | fg            | 4.5                                          | 5.2                                                      | L1: author's row 0.78 kg 5.2                                                                            |
| shell/bullet150.ger.fg                         | fg_heavy      | 12                                           | 10.7                                                     | L2: 4.29 kg -> 10.71                                                                                    |
| shell/bullet210_ita                            | layers        | 1@12-18 then 16@7-12                         | 27.2@2-5.5, 12.2@5.5-10, 1.2@17-24                       | L4: first set to 24.7@1-2, 16@7-12, 1@12-18, then refitted to the cube root the same day                |
| reactive/mortar120/mortar120.rus.fg            | fg_medium_v3  | 7.7                                          | 6.8                                                      | L5: 2.789 kg -> 6.85 (proposal 6.9 recomputed)                                                          |
| shell/bullet114.eng.fg                         | fg_medium     | 6.8                                          | 6.1                                                      | L6 / owner "Adjust": 1.8 kg -> 6.08                                                                     |
| shell/bullet105.ger.fg                         | fg_medium     | 6.5                                          | 5.9                                                      | L7 / owner "Adjust": 1.38 kg -> 5.87                                                                    |
| shell/bullet114_fin.fg                         | macro         | fg_heavy 6.5                                 | fg_medium 6.5                                            | L8 (value within 5 % of the line's 6.2)                                                                 |
| shell/bullet122.rus.heat                       | heat_dmg      | 7.5                                          | 6.0                                                      | L9: 1.682 kg -> 6.02                                                                                    |
| shell/bullet120.jap.heat                       | heat_dmg      | 7.3                                          | 6.5                                                      | L10: 2.4 kg -> 6.54                                                                                     |
| reactive/mortar50/mortar50.eng.fg              | areas         | 1.2@2-4.5, 0.1@5.5                           | 1.2@3.6-6.4, 0.1@7.8                                     | L11: 0.3 kg; O-832 0.41 kg areas x cube root                                                            |
| reactive/mortar60/mortar60.us.fg               | areas         | 1.2@2.5-5.5, 0.1@6.5                         | 1.2@2.8-5.1, 0.1@6.2                                     | L11: 0.15 kg                                                                                            |
| reactive/mortar50/mortar50.ger.fg              | areas         | 1.2@2-4.5, 0.1@5.5                           | 1.2@2.5-4.6, 0.1@5.6                                     | L11: 0.1 kg                                                                                             |
| grenade/01 grenade_ap/oto_mod35, breda35       | first energy  | 1.3                                          | 1.0                                                      | G1, G2: 36 g / 63 g on the author's grenade table                                                       |
| grenade/01 grenade_ap/hungarian_36m, _42m      | first energy  | 1.3                                          | 1.1                                                      | G3: 85 g                                                                                                |
| grenade/kasapanos_2kg.grenade                  | whole file    | from "grenade rpg40" (5.0 + 2.0@2-8)         | own: 20@0.4, 1@3.2-5.6, RPG-40 throw and cumulative kept | G4: 2 kg x 10                                                                                           |
| grenade/kasapanos_4kg.grenade                  | first energy  | 20                                           | 40                                                       | G5: 4 kg x 10                                                                                           |
| grenade/02 grenade_at/n73at                    | core layer    | 5.0 (pattern)                                | 16@0.2-0.4                                               | G6: 1.6 kg x 10                                                                                         |
| grenade/02 grenade_at/type3at (new mod copy)   | core energy   | 16 (base game)                               | 5.0                                                      | G7: one value with type3at_a                                                                            |
| grenade/02 grenade_at/hohlladung               | first energy  | 4.0                                          | 6.3                                                      | G8: RPG-40 0.76 kg 5.0 x cube root (1.5/0.76)                                                           |
| explosive/antitank.mine (new mod copy)         | first energy  | 6.1 (base game)                              | 40                                                       | G11: about 4 kg TNT x 10 (inside 28-55)                                                                 |
| reactive/mortar120/mortar120.rus.hefg          | ring block    | damage blastwave                             | damage add blastwave                                     | M1: no longer replaces the AT layer                                                                     |
| shell/bullet100.rus.fg                         | macro, value  | fg 6.5                                       | fg_medium 6.3                                            | M2: 2.16 kg -> 6.35                                                                                     |
| shell/bullet95.eng.fg, bullet95.fg             | macro         | fg 6.0                                       | fg_medium 6.0                                            | M2: 1.7 kg -> 5.98                                                                                      |
| shell/.presets us/rus/ger_apcr                 | first layer   | v@0-0 (replaced by next)                     | deleted                                                  | M4: no effect (DMG-13)                                                                                  |
| shell/.presets, reactive/.presets              | design tables | -                                            | one dated line under each                                | M5                                                                                                      |
| properties/construction_generic.inc            | 4 comments    | "57mm fg protection", "2-3 / 3-4 hits"       | real energies and hits                                   | M6 (comments only)                                                                                      |

Large hand-set blocks on the cube-root curve (owner: "adjust to fit cubic then"), from the 28 cm block (50 kg: 40 @3-8,
18 @8-15, 1.2 @25-35, 0.1 @40): energies of the two inner layers x f, every radius x f, f = (kg/50)^(1/3); ring energy
1.2 as in the anchor; energies 0.1 steps, radii 0.5 m. The 20 cm rocket (R4) and 210 mm ita (L4) rows above carry the
same final values; R7 (Sturmtiger) and R9 (240 mm) are set here only. Soldier kill radius = player soldier
(E > 0.59), checked against the fit 7.97 x kg^(1/3).

| file                                 | kg    | before (E@r0-r1)                                         | after                                          | kill before -> after (fit) | change |
|--------------------------------------|-------|----------------------------------------------------------|------------------------------------------------|----------------------------|--------|
| reactive/sturmtiger.ammo             | 125   | 50@8-12, 18.9@16-25, 1.5@45-60, 0.1@80                   | 54.3@4-11, 24.4@11-20.5, 1.2@34-47.5, 0.1@54.5 | 54.1 -> 40.9 m (39.9)      | -24 %  |
| shell/bullet600.60cm_light.ammo      | 220   | 60@14-18, 20@22-30, 1.5@70-85, 0.1@105                   | 65.5@5-13, 29.5@13-24.5, 1.2@41-57.5, 0.1@65.5 | 79.1 -> 49.4 m (48.1)      | -38 %  |
| shell/bullet600.60cm_heavy.ammo      | 289   | 65@18-25, 20@30-38, 1.5@85-100, 0.1@120                  | 71.8@5.5-14.5, 32.3@14.5-27, 1.2@45-63, 0.1@72 | 94.1 -> 54.1 m (52.7)      | -42 %  |
| reactive/m31.ammo                    | 28.9  | 23@3-8, 10@8-12, 1.2@15-25, 0.1@30                       | 33.3@2.5-6.5, 15@6.5-12.5, 1.2@21-29, 0.1@33.5 | 20.1 -> 25.1 m (24.5)      | +25 %  |
| reactive/20cm_rocket.ammo            | 16.2  | HEAD 25@1.875-2.5, 12.5@7.4-12.5, 1.2@19.25-28.5, 0.1@35 | 27.5@2-5.5, 12.4@5.5-10.5, 1.2@17-24, 0.1@27.5 | 24.0 -> 20.6 m (20.2)      | -14 %  |
| shell/bullet210_ita.ammo             | 15.7  | HEAD 1@12-18, 16@7-12 (no near layer)                    | 27.2@2-5.5, 12.2@5.5-10, 1.2@17-24             | 14.5 -> 20.6 m (20.0)      | +42 %  |
| shell/bullet290.ammo (Petard)        | 12    | 25@1-2, 10@7-12, 1@15-20                                 | 24.9@2-5, 11.2@5-9.5, 1.2@15.5-22              | 17.1 -> 18.8 m (18.2)      | +10 %  |
| bombing/artillery_explosion_240.ammo | 24.52 | 16@2-3, 16@8-13, 1.5@16-22                               | 31.5@2.5-6.5, 14.2@6.5-12, 1.2@19.5-27.5       | 19.6 -> 23.6 m (23.2)      | +20 %  |

- Over 30 %: both 60 cm Karl shells (-38 %, -42 %) and the 210 mm ita (+42 %), applied as ordered.
- Left by the cubic rule: nebel*, 30cm_rocket (anchor), goliath (47 / 18.6 as ordered), tulip (5.45 kg, a 60 lb head,
  not a large charge), small charges 2-4 kg (satchel, dynamite, Geballte Ladung, Kasapanos: they keep 10 per kg).
- Large blocks left because the filler is not known: bombing/artillery_explosion_mega.ammo (15),
  missile/buzoganyveto215.ammo (HEAT, 15), base game dynamite_clockwork (50, orphan), mine_antitank_jap (50 + 50, orphan).

Left, and why:
- R5 M18 HE: real round M306, 0.27 kg TNT (GoH, Wikipedia). Rules disagree: 57 mm calibre step 2.4, fitted low
  line 3.0 (25 %). The raw layer 1@3.5-7 already kills to about 3.5 m, more than fg_minimum_low at 3.0 (2.8 m); it
  lacks only an AT core. No change.
- R7, R9: in the cube-root table above. R8, R10: given to the Nebelwerfer part; 0zg does not change them.
- The two US 76 mm HE files stay two files (76 mm M1 and 3-inch M7 cartridge families), both fg_minimum 2.0.
- L3 Type 89 gun: the gun fires "bullet150 jap" by filling (prefix), shared with both howitzers and with unit boxes;
  a new file needs a new filling or def change, both out of bounds. Left at 11.9 (its 6.285 kg gives 14.1).
- L12 (AP bursters) and M3, M7, M8: redesign wave. G9 Lunge mine: unchanged. G10 RG-42 x3: rules disagree.
  G12 orphans: unchanged. M4 ap/us/rus/ger/jap 2v@0-0 and bullet75.gerl.fg 1.5@0-0: kept (see the open questions).

Open questions for the owner:
- R5 M18 recoilless HE: keep the raw layer as it is, or give it an AT core?
- L3 Type 89 15 cm: a new filling or def change so it can carry its own 14.1?
- G10 RG-42: which of the disagreeing rules counts?
- The four large blocks with no known filler (mega, Buzogany 215, dynamite_clockwork, mine_antitank_jap): filler
  figures, or leave them?
- M4: remove the dead 0-0 layers of ap/us/rus/ger/jap and bullet75.gerl.fg as well?

## 0ze. Type 4 Ha-To: real muzzle velocity and range, heavy mortar instead of rocket

Owner (2026-11-29): "Also update the hato with the following real information to be converted
- Muzzle Velocity. 189.3 m/s (621 ft/s) - Maximum Range. 3,000-3,145 meters. It was also a heavy mortar not a rocket"
Status: loose tree only, not run in the game.

| File                                   | Key                         | Before                           | After                          | Basis                                                          |
|----------------------------------------|-----------------------------|----------------------------------|--------------------------------|----------------------------------------------------------------|
| set/stuff/reactive/t4_30cm.weapon      | {range}                     | 265 265                          | 265 265                        | heavy-mortar line: 226.5 + 12.33 x 3.145 km = 265.3, round 5 m |
| set/stuff/reactive/t4_30cm.weapon      | {speed}                     | 100                              | 62.469                         | 0.33 x real MV 189.3 m/s, as the Karl mortar and howitzers     |
| set/stuff/reactive/t4_30cm.weapon      | {gravity}                   | 3.84275                          | 1.49959                        | fit45: 265 m reached at 45 deg (9.82)                          |
| set/stuff/reactive/t4_30cm.weapon      | {fireSound}                 | reactive/katyusha_burst          | reactive/mortar_heavy          | heavy mortar shot of the 15 cm Type 97 (mortar150)             |
| set/stuff/reactive/30cm_rocket.ammo    | {view} child                | {tail "rocket_smoke_st" "tail"}  | none                           | mortar bombs carry no trail (the 120 and 150 mm bombs)         |
| properties/robz/range_scale.rules.inc  | mortar_direct range         | x 0.088333 (file range kept)     | 226.5 + 0.01233 x real m       | the heavy-mortar line of group mortar_heavy                    |
| properties/robz/range_scale.rules.inc  | mortar_direct speed         | 100 (fixed)                      | speed_scale 0.33               | as the barrage, howitzer and rocket groups                     |
| properties/robz/range_scale.inc        | macro scale_mortar_direct   | range from real_m, speed 100     | range, speed, gravity          | regenerated by tools/rangescale                                |
| notes/robz-weapon-scales-real.tsv      | t4_30cm real MV, max range  | 150 m/s, 3000 m                  | 189.3 m/s, 3145 m              | owner's figures                                                |
| localization desc/weapon/t4_30cm       | name                        | 300mm Type 4 rocket              | 300mm Type 3 heavy mortar      | a mortar, not a rocket                                         |
| localization desc/ammo/30cm_rocket     | name                        | 300mm Type 4 rocket              | 300mm Type 3 mortar bomb       | same                                                           |
| localization info/special/ha-to        | class line                  | heavy rocket artillery           | heavy self-propelled mortar    | same                                                           |
| localization info/squad/ha-to          | card text, first part       | Ha-To rocket artillery - heavy rocket system | Ha-To heavy mortar carrier - 300mm self-propelled mortar | same |

- Range: unchanged at 265 m. The owner's rule is that max ranges never increase; 265 is what the heavy-mortar line gives
  for the real 3145 m (the top of the 3000-3145 m span), so the group now has a class rule in place of "the file's range".
- Flight: launch 45 deg at full range, arc top about 66 m (range / 4), the same arc shape as before, so no new sky box
  risk (rangescale calc: worst spread roll top 108.2 m, margin 91.6 m under 204.8 - 5). Flight time at full range
  about 3.7 s -> about 5.9 s.
- The weapon carries hand values with a comment (as the Karl `600mm_gun`), not the macro call.
- Names `t4_30cm`, `30cm_rocket`, `30cm_rocket_ammo` are historical and kept: the entity, resupply and maps refer to them.
- Texts: the mod has one language (English); the four keys above moved from the vanilla parts to the mod parts
  (`localization/desc/mod/weapon/common/reactive.inc`, `desc/mod/ammo/common/reactive.inc`, `info/mod/special.inc`,
  `info/mod/squad/jap/v22.inc`).

Left as they were, and why:
- Weapon tag `mrl`: every crew mortar of the mod and of vanilla carries `{tag "mrl gun"}` (mortar150, 12 cm, 81 mm and
  the rest), so it is the mortar tag as much as the rocket one. The only reader found is the vanilla
  `set/registry/hitpoints.reg` AI threat row `"weapon mrl"` {Human 1} {Tank 1}; the Ha-To also has `weapon` and `gun`,
  so the row `"weapon gun"` above it fits as well [I which row the engine takes]. No script, bot file, sound or
  interface file reads it.
- `{fillingVisible "rocket"}`: the model part name; every mortar of the mod uses the same name.
- `{mass 60}` (real bomb about 170 kg): mass is carried load (inventory mass of the vehicle or of a soldier who holds a
  round: vehicle physics, soldier stamina, the load shown in the panel), not flight. The mod's large rounds are not
  consistent (21 cm 50 for 113 kg real, Sturmtiger 150, 28 cm Wurfkoerper 83, 60 cm 1500), so it is left for an owner pick.
  Since 2026-11-29 (later): mass 170 (the real bomb); see 0zg.
- Ammo tags `big size_maximum shell fg bomb`: they choose the impact effect (the terrain scripts take the first match,
  "shell size_maximum"); the Sturmtiger round carries the same; nothing in them is rocket-only.
- Def prop `nebelwerfer` (entity/-vehicle/btr/ha-to/ha-to.def): on firing it spawns "startsmoke", the same effect as the
  mod's `truck_mortar` prop of the 15 cm Type 97 mortar, and a big blast on death with 50 or more of explosive aboard.
  The Karl uses `muzzle_maximum_nodust` (cannon flash, distant cannon sound, muzzle blast) instead: an owner pick.
  Since 2026-11-29 (later): the def uses `muzzle_maximum_nodust`; the death blast is kept in tank.inc; see 0zg.
- Interaction block `"ha-to tank"` (set/interaction_entity/tank.inc): movement sound and engine fire only. Reload
  (rechargeTime 150), crew animation, `abm_howitzer` and the brain are not rocket-like.

## 0zd. Blast values of two rockets: Calliope on the heavier rocket, Ha-To at 50 kg of filler

Owner: "use the heavier rocket for the calliope. Ha-to is to be 50kg of filler."
Status: loose tree only, not run in the game. Found by the filler audit of 2026-11-29 (notes\robz-filler-audit-other.md).

| Weapon                      | File (set/stuff/reactive) | Line                        | Before | After | Basis                                                        |
|-----------------------------|---------------------------|-----------------------------|--------|-------|--------------------------------------------------------------|
| T34 Calliope, 4.5-in rocket | calliope.ammo             | "fg_rocket_medium" value    | 5.0    | 5.9   | M8A3 with 2.31 kg of filler; 5.0 was the plain M8, 1.95 kg   |
| Type 4 Ha-To, 30 cm         | 30cm_rocket.ammo          | anti-tank layer energy      | 35     | 40    | 50 kg of filler: the author's own point for 49.9 kg (28 cm)  |
| Type 4 Ha-To, 30 cm         | 30cm_rocket.ammo          | anti-building layer energy  | 16     | 18    | same point (28 cm Wurfkoerper: 40 and 18)                    |

- Calliope: the value follows the mod's own rate for this macro (about 2.56 per kg: 1.95 kg = 5.0, so 2.31 kg = 5.9).
  With "fg_rocket_medium" the outer rings grow with the value, so the rocket's reach against soldiers grows by about 9 %.
  `{mass 20.3}` is unchanged.
- Ha-To: only the two energies changed. The four radii (3-3.5, 10-17, 26-36, 45) are as before; they were already as
  large as those of the 28 cm rocket, which has the same filler. Whether they should grow as well is left to the
  blast zone assessment (notes\robz-blast-structure.md, when written).
- The author's design tables in `set/stuff/reactive/.presets` (copied as written) still say "4.5-in HE M8 = 1,95kg 5.0"
  and "300mm rocket = ~30kg? 35"; the two ammo files carry a comment with the new basis.
- Not changed: `8cm_wurfgranate.ammo`, which is a copy of the old Calliope line (5.0) for a 0.6 kg rocket; it is on
  the audit's off list.

## 0zc. Weapon jam blocks only the jammed gun model; legs stay free; clearing keeps its progress

Owner: "Allow soldiers to do things but prevent them from firing that exact weapon until it's fixed resume from where they left off." Resume: "Both". Then: "per gun model, only still with jammed gun in hand".
Files: `set/interaction_entity/human.inc` (changed), `set/interaction_entity/human_jam_models.inc` (new, generated by `notes/tools/jam-models-gen.js`). Undo tag jamweapon-20261128; to undo, put the undo copy of human.inc back and delete human_jam_models.inc.
Status: loose tree only, not run in the game.

Undo tag: jamweapon-20261128 (grep it in set\interaction_entity\human.inc; undo copy in
<mod>.arsenal-undo\jamweapon-20261128\). Not run in the game.

| What                          | Old                                              | New                                                        | Why                                   |
|-------------------------------|--------------------------------------------------|------------------------------------------------------------|---------------------------------------|
| Legs during a jam             | locked (chassis_work 0) for 3.7-15 s             | never locked                                               | jammed men froze under fire and died  |
| What a jam blocks             | the hand place: every weapon in the hand         | only the jammed gun model; other guns, grenades work       | owner: block only that weapon         |
| Clearing animation            | random squat / prone LOOP from 3.5 s             | fits the stance, runs only while he works, stops at once on move / gun change / seat / knock-down / death / fixed | no wrong-stance or stuck pose |
| Clearing loop                 | engine loop, held the man in place               | the script starts the 1.6 s one-shot again every 2 work seconds; never an engine loop | owner: show the jam, never hold him |
| Text at the jam               | "jammed" 1.6 s after the jam                     | "jammed" + a dry click at once                             | owner: show the jam                   |
| Text while jammed             | none                                             | "jammed" when he draws the jammed gun; "jammed - keep still to clear" every 3 s while it is in hand and he cannot work; "clearing jam" when work starts or resumes | owner: show the jam |
| Marker above the head         | none                                             | none: no marker that means a jam exists (a new one needs a marker .def + sprite) | owner to decide on new art |
| Clearing time                 | 3.7-15 s wall clock, mean about 8.6 s            | 4-15 WORK seconds, same chances, mean about 8.6 s          | same length when he stands still      |
| When clearing runs            | always (he could not move)                       | only standing still, jammed gun in hand, awake, not in a vehicle / gun seat, not swimming | free soldier; progress kept |
| Interrupted clearing          | could leave gun and legs off for good            | pauses, then goes on from the same step                    | defect fixed                          |
| fixed tag                     | could stay stuck and stop every later jam        | gone                                                       | defect fixed                          |
| Flamethrower, grenade, bazooka| kept the last gun's jammable tag, could jam      | never jam                                                  | defect fixed                          |
| Jam chance per shot           | pistol/smg 0.0007, rifle/sniper 0.0009, shotgun/mgun 0.001, prone terrain extras | unchanged                 | owner: chances stay                   |
| Hangfire, winter, terrain, jamca / jamre / jamfi | as set in gun_jam_mod_menu    | unchanged; hangfire end no longer switches a jammed gun on | -                                     |
| cant_move switch              | 1                                                | gone (nothing read it); its flag slot holds jam_loop_animation | legs never locked; 127 of 128 flag names stay in use |
| jam_loop_animation switch     | -                                                | 1 = animation keeps going while he works; 0 = one-shot     | mod menu, next to jam_fix_animations  |
| "jam fixed" bonus rolls       | with attack_save / attack_load                   | same 10 / 10 / 5 % rolls, attack_save / load dropped       | they only moved kill credit           |
The 127 of 128 in this table is the count at the time. Flag table now (2026-11-29, after W5, BALANCE 0zzd): 120 of 128
(check: ialint <mod> --game <AS2 install>; it warns at 126-127 and fails at 128); mod-only ialint STATS 95 flag names, 6
able names.

### Limits of per-model binding (said plainly)

- The jam belongs to the SOLDIER and the gun MODEL, not to the gun he holds. The script cannot
  reach the gun item (no script action does).
- A jammed gun that is dropped works at once for the next man who picks it up.
- A second gun of the same model (picked up) is blocked too until the jam is cleared.
- Two different jammed models share one countdown: the gun in hand takes the progress; the other
  starts a new countdown later.
- With an empty hand (gun dropped, binoculars, medkit) the script still sees the last gun and may
  "clear" it.
- Guns not in human_jam_models.inc (vanilla-only, another mod) share one key "other": all of them
  count as one model.
- The order is not given back: a man ordered to attack a target may not fire at it again by
  himself after clearing. The player clicks the target again. AI men pick targets by themselves.
  Only an engine change could fix this.
- Anti-tank rifles (PTRD, PTRS, PzB 39) match the rifle class first, so they can jam like a
  rifle, as before. Unchanged on purpose.
- Re-run jam-models-gen.js when hand weapons are added or renamed, or new guns fall under "other".

## 0zb. Every breed carries at least 5 bandages

Owner: "All breeds should have at least 5 bandages".
Files: 695 breed files under `set/breed/` and the include `set/breed/mp/ger/_body/jager_rifle.inc`. Undo tag bandage5-20261128.
Status: loose tree only, not run in the game.

Owner ruling 2026-11-28: "All breeds should have at least 5 bandages".
Undo tag: `bandage5-20261128` (copies in `robz realism mod 1.31.0.arsenal-undo\bandage5-20261128\`).
Script: `E:\arsenal-tmp\bandage5\bandage5.js` (`--dry` shows the plan). List of files: `changed-files.tsv`.

### What changed

| Group of breeds                                   | Breeds | Old -> new | How                                         |
|---------------------------------------------------|-------:|------------|---------------------------------------------|
| No bandage: tankmen, tank crew, tank commanders   |     46 | 0 -> 5     | new line `{item "bandage" 5}`, last in kit  |
| No bandage: sappers, engineers, pioneers          |     20 | 0 -> 5     | new line                                    |
| No bandage: AP and AT miners                      |     14 | 0 -> 5     | new line                                    |
| No bandage: flamers                               |     12 | 0 -> 5     | new line                                    |
| No bandage: officers                              |     12 | 0 -> 5     | new line                                    |
| No bandage: kamikaze (lunge mine), AT riflemen    |      4 | 0 -> 5     | new line                                    |
| No bandage: other (axm_rom_squadleader)           |      1 | 0 -> 5     | new line                                    |
| Two bandages                                      |     20 | 2 -> 5     | count raised on the existing line           |
| Three bandages                                    |    541 | 3 -> 5     | count raised (2 of them through the shared  |
|                                                   |        |            | include mp/ger/_body/jager_rifle.inc)       |
| Four bandages                                     |     27 | 4 -> 5     | count raised                                |
| Total                                             |    697 |            | 696 files (695 breed files + 1 include)     |

Untouched: 486 breeds with 5 and 6 with more (7, 6, and ger_officer with 3 + 5 = 8). Medics keep theirs.

### Counts of the 1189 breeds (resource\set\breed, all multiplayer; the mod ships no other breed files)

| Bandages | 0   | 1 | 2  | 3   | 4  | 5    | >5 |
|----------|----:|--:|---:|----:|---:|-----:|---:|
| Before   | 109 | 0 | 20 | 541 | 27 | 486  | 6  |
| After    | 0   | 0 | 0  | 0   | 0  | 1183 | 6  |

(The bleeding plan's "111 with none" was an older count; the script finds 109.)

### Effects found

- What counts as a bandage: only stuff `med/bandage` (vanilla, not overridden by the mod); the heal looks for the
  tag `bandage` (eInventoryManager.cpp:345, eHumanState::HasBandage). The medkit is not a bandage. [V code]
- Fit: bandage is 2x1 cells, weight 20, stackable; the soldier box is 6 x 10 cells, cell weight 100, so one stack
  holds 5 [T]. Raised breeds keep one stack (no new cells). The 109 new lines need 2 free cells; estimated use of
  those breeds is at most 48 of 60 cells [I, kitfit.js estimate], so they fit. Items that do not fit are deleted
  without a message (eInventoryBox.cpp:528 -> eItemCursor::PutWhole, eInventoryLocation.cpp:277), so the new line
  is placed last in the kit: if anything were lost it would be the bandages, not the kit.
- Load: bandage mass 0.3 kg. +0.3 to +0.9 kg for raised breeds, +1.5 kg for the 109 new ones. Stamina rate is
  interpolated between the load points 0 / 10 / 30 / 75 kg (human.ext), so there is no step. Largest effect: men
  at 30-75 kg (86 changed breeds, estimated) lose up to 1.2 stamina/s more when running fast (+1.5 kg x 0.78);
  at 10-30 kg up to 0.2/s. 29 breeds pass a load point (10 or 30 kg) by estimate. [I, mass estimate]
- Price: the price model prices `bandage` at 0 (price_model.inc group "bandage" {price 0}); pricecalc calc
  before and after is identical (0 lines differ). No card cost or score moves. [V tool]

Not run in the game.

## 0za. Bleeding: shows at once, stops when the man keeps still, heal stops it at once; fire mode kept after crew shock

Owner: "if soldier is still, has not fired, and is not hit then bleeding will stop."
Files: `set/interaction_entity/human.inc` (undo tag bleedfix-20261128), `set/interaction_entity/tank/general_scripts_defines.inc` (undo tag gunmodefix-20261128).
Status: loose tree only, not run in the game.

Mod     : RobZ Realism 1.31.0, loose tree
Files   : resource/set/interaction_entity/human.inc                         (undo tag bleedfix-20261128)
          resource/set/interaction_entity/tank/general_scripts_defines.inc  (undo tag gunmodefix-20261128)
Undo    : E:\RobZ Realism\robz realism mod 1.31.0.arsenal-undo\<undo tag>\resource\set\interaction_entity\...
Status  : not run in the game

### Rows

| Unit             | Field                                   | Old -> New                                          | Why                                                        | Undo tag             |
|------------------|-----------------------------------------|-----------------------------------------------------|------------------------------------------------------------|----------------------|
| all soldiers     | bleed start damage                      | 0 HP -> 7 HP once, at the hit                       | puts a man at full health under the 95 % Heal gate at once | bleedfix-20261128    |
| all soldiers     | bleed tick                              | 10 HP / 5 s -> 10 HP / 5 s (unchanged)              | owner: drain stays                                         | bleedfix-20261128    |
| all soldiers     | first bleed sign                        | 5 s after the hit -> at the hit (report + voice)    | player sees the wound at once                              | bleedfix-20261128    |
| all soldiers     | new bleed roll on a bleeding man        | restarted the 5 s tick -> no effect on the tick     | ticks no longer pushed back under steady fire              | bleedfix-20261128    |
| all soldiers     | bandage (heal start) to bleed stop      | 5 s -> at once                                      | no extra tick after the bandage                            | bleedfix-20261128    |
| all soldiers     | new wound within 5 s after a bandage    | wiped by the pending removal -> bleeds normally     | the old 5 s delay removed the new wound's tag              | bleedfix-20261128    |
| all soldiers     | self-stop                               | never -> after 6 s still, not firing, not hit       | owner's rule; no bandage used, no health given back        | bleedfix-20261128    |
| all soldiers     | quiet time                              | (new) 6 s, one number in {on "bleed_quiet_reset"}   | owner may tune it                                          | bleedfix-20261128    |
| AI soldiers      | bleeding                                | none -> none (unchanged)                            | keep                                                       | bleedfix-20261128    |
| men in vehicles  | bleeding                                | stops at next tick -> stops at boarding (or tick)   | keep, now at once                                          | bleedfix-20261128    |
| SP guns (_art)   | fire mode after crew shock              | always "gun" -> the mode the player chose           | variable test where a tag test was meant                   | gunmodefix-20261128  |
| cannons (gun_mode_unit) | fire mode after crew shock (this define) | always "gun" -> the mode the player chose  | same                                                       | gunmodefix-20261128  |

### What it does to play

- A man hit once and then left alone (still, not firing, not hit again) loses 7 HP at the hit,
  10 HP at 5 s, and stops bleeding at 6 s: 17 HP in all, minus regen. Before: 10 HP every 5 s
  until bandaged or dead (from 100 HP about 55 s to death).
- A man who keeps fighting, moving or being hit keeps bleeding at the old rate until he is
  bandaged, gets quiet for 6 s, boards a vehicle or dies. Under steady fire he now bleeds a
  little faster than in 1.31.0, because new bleed rolls no longer push the next tick back.
- Lying down is not needed: any stance counts as still. Men who take cover and hold fire live
  far more often; men who keep shooting still need a bandage.
- The Heal order is offered for every bleeding man from the first moment (95 % gate).
- Sappers, tankmen and other breeds without bandages can now survive bleeding by keeping still.
- SP guns keep their chosen fire mode after crew shock instead of falling back to "gun".

## 0z. Small shovel: name, tooltip line and mass

Owner, 2026-11-28: "replace the small_shovel entity with this model, localize it, set mass to 1kg." Text, mass and model are done. The model is the spade `inf_spade_rus` of GodnyMod (author Igetfer), which the owner pointed at: `mods/godnymod/resource/entity/entity.pak`, `inventory/inf_spade_rus/`. Not run in the game.

| unit (file)                                                                               | field                                        | old -> new                                                    | why                                                                                    | undo tag        |
|-------------------------------------------------------------------------------------------|----------------------------------------------|---------------------------------------------------------------|----------------------------------------------------------------------------------------|-----------------|
| small shovel (`set/stuff/special/small_shovel`, line 8)                                   | `{mass}` in kg (added to the soldier's load) | 16 -> 1                                                       | owner: "set mass to 1kg"; 16 was copied from the vanilla sandbag kit (shovel and bags) | shovel-20261128 |
| small shovel (`localization/desc/mod/stuff/special.inc`, line 13; path from the mod root) | text key `desc/stuff/small_shovel`           | none (raw key on screen) -> "Small shovel" + one tooltip line | owner: "localize it"                                                                   | shovel-20261128 |

- What the mass does: the stuff `{mass}` is added to the soldier's carried load, which sets the stamina band. `{inventory {weight 100}}` is not a mass: it is the stack size per cell (100 = one per cell). Left at 100.
- Effect: each of the 844 breed files that carries the shovel is 15 kg lighter.
- Price: none changed. The shovel is free in the price model (group `scrape_shovel`, price 0) and nothing in the calculator reads an item's mass.
- Which item: the breeds and the scrape action use the stuff `small_shovel`. Its model was the vanilla `sandbag_kit2` (shovel and sandbags); the entity folder `entity/inventory/-equipment/tools/small_shovel` held a copy of that kit model and pointed at an item `small_inf_shovel` that does not exist, so it never showed.
- Model swap (same undo tag; no balance value changes, listed so the undo is complete):

| file                                                            | old -> new                                                                                                             |
|-----------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------|
| `set/stuff/special/small_shovel`, `{entity}`                    | `sandbag_kit2` -> `small_shovel`                                                                                       |
| `entity/inventory/-equipment/tools/small_shovel/small_shovel.def` | `{Extension "sandbag_kit.mdl"}` -> `"small_shovel.mdl"`; `{item "small_inf_shovel"}` -> `"small_shovel"`             |
| same folder, new files                                          | `small_shovel.mdl` (was `inf_spade_rus.mdl`, one comment line added), `infantry_spade.ply`, `base.mtl`, `spade_inv.dds` |
| same folder, removed files                                      | `sandbag_kit.mdl`, `sandbag_kit.mtl`, `sandbag_kit.ply`, `sandbag_kit_lod1.ply`, `basis.mtl`, `saper.dds`, `shovel.dds`, `shovel_sp.dds` |

  The new model has the root bone `infantry_spade`, the child bone `handle` (for the hand), the volumes `body` and `select`, and its own preview cameras; 48 faces, one mesh, no LOD. The texture `spade_inv.dds` sits in the entity folder (GodnyMod kept it under `texture/common/inventory/`), so `base.mtl` now names it without a path. Model tool: every file it names is found.
- One breed, `set/breed/mp/axis_minor/axm_fin_sissi_squadleader.set:18`, carries `small_inf_shovel` (gives nothing). Not changed.
- Tooltip text: "Small shovel" and, on a second line, "Infantry entrenching tool, 1 kg. Digs a shallow scrape to lie in." English only, as every RobZ item. Whether the two-line form looks right in the inventory tooltip is not seen yet [T].

## 0y. Gun elevation at the real limits of the gun on its mount: M7, Grille (two entities), 76 mm M1943, Skoda 75 mm

Owner, 2026-11-28: "Yes, all four" (set the M7, the Grille, the 76 mm M1943 and the Skoda 75 mm to their historical elevation limits). The second Grille entity (`tank_light/grille`, "Grille Ausf. M" in the game) was not one of the four; it is the same vehicle and gun, was found in the same check and was set the same way; owner, same day, asked whether it stays: "Keep it". Computed with the gun-axis tool, not run in the game.
Changed later by 0zzl (Set 54.3, 2026-11-30): skoda_75mm_gebirgskanone_2 speed 349 -> 115.17 m/s, gravity 49.6134 ->
5.40290, range 250 kept; it now needs up to 45 deg and about 3 s to 250 m.

What changed: only gun elevation limits (`{limits}` in the def's bone blocks). No range, speed, gravity, damage, spread, price or traverse change. Elevation = the whole aim chain (barrel plus aim bone), in degrees, + = up. Paths in the table are relative to `robz realism mod 1.31.0/resource/entity/-vehicle/`.

| unit (file under entity/-vehicle/)                                                 | field                        | old -> new                                       | why (source)                                                                                                | undo tag          |
|------------------------------------------------------------------------------------|------------------------------|--------------------------------------------------|-------------------------------------------------------------------------------------------------------------|-------------------|
| M7 Priest (tank_medium/m7/m7.def:232, m7_eng.def:231)                              | gun_rot limits (barrel)      | -5 50 -> -5 35 (barrel -5/+50 -> -5/+35)         | 105 mm M2A1 on Mount M4: -5/+35 (afvdatabase.com, Wikipedia, army.mil)                                      | elevhist-20261128 |
| M7 Priest (tank_medium/m7/m7.def:228, m7_eng.def:227)                              | foresight1 limits (aim bone) | -15 15 -> 0 0 (shot -20/+65 -> -5/+35)           | the aim bone turned on the barrel's axis and added +-15 deg to the shot; now fixed                          | elevhist-20261128 |
| Grille, SdKfz 138/1 (tank_medium/sdkfz138_1/sdkfz138_1.def:194)                    | gun_rot limits, new line     | -3 42 (mdl) -> 0 73                              | Grille Ausf. M/K: 0/+73 (Quartermaster Section; sIG 33 0/+73, Wikipedia)                                    | elevhist-20261128 |
| Grille Ausf. M (tank_light/grille/grille.def:93)                                   | gun_rot limits, new line     | -60 5 (mdl) -> -73 0 (shot -5/+60 -> 0/+73)      | same gun and mount as above; sign flipped on this model; not one of the four named, found in the same check | elevhist-20261128 |
| 76 mm regimental gun M1943 (cannon/m37/m43.def:83)                                 | gun_rot limits               | -28 8 -> -25 8 (shot -8/+28 -> -8/+25)           | OB-25: -8/+25 (Wikipedia, Quartermaster Section); sign flipped on this model                                | elevhist-20261128 |
| Skoda 75 mm M.15 (cannon/skoda_75mm_gebirgskanone/skoda_75mm_gebirgskanone.def:91) | gun_rot limits, new line     | -20 20 (mdl) -> -45 15 (shot -15/+25 -> -10/+50) | M.15: -10/+50 (Wikipedia, bulgarianartillery.it); + on this joint = gun down, barrel built 5 deg up         | elevhist-20261128 |

Skoda: the first line written was `{limits -15 45}`, which gave -40/+20 on the shot (on this model + on the joint lowers the gun). Corrected the same day to `{limits -45 15}`; the gun-axis tool then reads -10/+50.

Reach at the file range (flat ground, launch height ignored; reachable = 45 deg range x sin(2 x top elevation)):

| unit        | place  | file range | launch angle needed | top elevation before | top elevation after | reaches      |   reachable | hull tilt needed |
|-------------|--------|-----------:|--------------------:|---------------------:|--------------------:|--------------|------------:|-----------------:|
| M7, M7 eng  | gun    |      380 m |            43.7 deg |               65 deg |              35 deg | no (was yes) | about 357 m |          8.7 deg |
| M7, M7 eng  | gun1_2 |      190 m |             1.0 deg |               65 deg |              35 deg | yes          |       190 m |                0 |
| SdKfz 138/1 | gun    |      280 m |            43.7 deg |               42 deg |              73 deg | yes (was no) |       280 m |                0 |
| SdKfz 138/1 | gun1_2 |      190 m |             3.7 deg |               42 deg |              73 deg | yes          |       190 m |                0 |
| Grille      | gun    |      280 m |            43.7 deg |               60 deg |              73 deg | yes          |       280 m |                0 |
| Grille      | gun1_2 |      190 m |             3.7 deg |               60 deg |              73 deg | yes          |       190 m |                0 |
| M1943       | gun    |      180 m |             3.0 deg |               28 deg |              25 deg | yes          |       180 m |                0 |
| M1943       | gun1_2 |      265 m |            43.7 deg |               28 deg |              25 deg | no (was no)  | about 203 m |         18.7 deg |
| Skoda M.15  | gun    |      180 m |             1.4 deg |               25 deg |              50 deg | yes          |       180 m |                0 |
| Skoda M.15  | gun1_2 |      250 m |            43.7 deg |               25 deg |              50 deg | yes (was no) |       250 m |                0 |

This replaces the list "Units that cannot reach full range" in 0x. As it stands now: M7 and M7 eng (35 deg, about 357 of 380 m; 8.7 deg of hull tilt gives the rest), 76 mm M1943 (25 deg, about 203 of 265 m), Hummel (42 deg, about 438 of 440 m, not changed: its -3/+42 is the real limit). The SdKfz 138/1 and the Skoda now reach their file range. Ranges were left as they are (owner rule: limits historical, range = the 45 deg range including tilting the vehicle).

Depression is now 0 deg on both Grilles: a target at 20 m that needs -0.8 to -3.2 deg is out of reach (the real limit).

Not looked at: whether a barrel mesh clips the hull or the trail at the new top angles (Grilles +73, Skoda +50). Sources and the full check: `notes/robz-elevation-history.md`.

## 0x. Every adaptive-aim weapon now on direct aim (howitzers, infantry guns, Type 4 30 cm mortar)

Owner words of 2026-11-28: "make all of the adaptive aim howitzers direct", and for the infantry guns and the Type 4 30 cm mortar: "Yes they should be direct as well". Computed, not run in the game.

What changed: 41 weapon files left adaptive aim (launch angle = 45 deg x distance / aim range, speed scaled by the engine) for direct aim (the engine solves the low ballistic arc at the file's own speed), the same aim the barrage mode of the field guns uses. Groups in `properties/robz/range_scale.rules.inc`:
- `howitzer` (34 files): aim direct, `speed_scale` 0.33 x the real muzzle velocity, gravity fitted so the range is reached at 45 deg. The range of every file stays as it was.
- `infantry_gun` (6 files): aim direct, speed stays 1 x the real muzzle velocity, gravity fitted to 45 deg. Range scale stays 1/15.
- `mortar_direct` (new group, 1 file): the Type 4 Ha-To 30 cm mortar (`t4_30cm`), out of `mortar_heavy` (curved aim). Range 265 and speed 100 kept, gravity fitted to 45 deg, so at full range it flies the same 45 deg arc (top = range / 4) the adaptive aim gave it.
  Since 2026-11-29: speed 62.469 (0.33 x the real 189.3 m/s), gravity 1.49959, the heavy-mortar range line; see 0ze.
- `scale_howitzer`, `scale_infantry_gun` and the new `scale_mortar_direct` in `range_scale.inc` regenerated. The five howitzer presets in `set/stuff/gun/.presets`: `{aimtype adaptive}` -> `{aimtype direct}` (every caller is direct now; each file sets its own speed and gravity).
- Each weapon file: the old `{range A R}`, `{speed}`, `{gravity}`, `("speed" s(N))`, `{aimtype adaptive}`, the old SKYFIX comment lines and the SKYFIX per-ammo aimRange pins removed; one block written in their place: a "DIRECT 2026-11-28" comment with the old values, `{aimtype direct}`, `{range R R}`, `{speed}`, `{gravity}`.
- Left as they were: range, elevation limits, damage, spread, price. Adaptive-aim weapon files left in the mod: 0 (tools/rangescale check: 0 of 586; tools/gunaxis: 0 adaptive).

How it works in the engine (read in the code, not run in the game):
- Direct aim solves the ballistic arc at the file speed and takes the low solution. Range at 45 deg = speed x speed / (9.82 x gravity). With the 9.82 of the fit the full range is reached at 43.71 deg, the same as the barrage group.
- Spread is the same code for both aims (an offset around the aim point, re-solved at the launch speed). On the ground a flatter descent stretches the spread along the line of fire, and direct aim is flatter at short range. Launch angle at 25 / 50 / 100 % of the range: direct 7.23 / 14.98 / 43.71 deg, adaptive was 11.25 / 22.5 / 45 deg (same for every gun on the 45 deg fit). A sky box gun, 155 mm Long Tom: direct 6.65 / 13.7 / 33.49 deg. So short shots now land flatter and their spread is a little longer along the line of fire.
- The minimum range does not change. Below 4 m every aim is point blank.
- Per-ammo aimRange pins only set the adaptive angle, the range marks, the AI range and the damage falloff; with direct aim and `{range R R}` they are not needed and were removed.
- The definition side does not read the aim type (`abm_howitzer` is only accuracy by motion), so no unit file needed a change.

Sky box guns (the shell ceiling is 204.8 m, limits row AI-28): 149 mm obice (and vet), 150 mm Type 89, 155 mm Long Tom (and vet), 155 mm M12 (and vet), 17 cm Kanone 18 get a gravity below the 45 deg fit so the worst spread roll stays under 199.8 m; they reach their full range at 32.9 to 35.3 deg. Nine guns that were sky box exceptions before now fit at 45 deg and are back on the rule (114 mm BL 4.5, 152 mm ML-20, 155 mm M114 and vet, 203 mm gun, 203 mm M115 and vet, 210 mm gun, 21 cm Moerser 18).

Units that cannot reach full range with their elevation limit (direct needs 43.71 deg; computed shortfall):
- 105 mm M2A1 on m7 and m7_eng: limit 42.75 deg, about 380 -> 379 m.
- 15 cm sFH 18 on the Hummel: limit 42 deg, about 440 -> 438 m.
- 15 cm sIG 33 on sdkfz138_1: limit 42 deg, about 280 -> 279 m.
- 76 mm M43 (`76mm_m43_2`) on cannon/m37/m43: limit 28 deg, about 265 -> 220 m (the adaptive aim reached only about 165 m).
- Skoda 75 mm Gebirgskanone (`skoda_75mm_gebirgskanone_2`): limit 25 deg, about 250 -> 192 m.
Direct aim never needs more elevation than adaptive aim at the same distance, so no unit lost reach.
Later the same day four of these units got their historical elevation limits; the list as it stands now is in 0y. The "42.75 deg" of the M7 above was the window of its aim bone only; the shot could reach +65.

Gaps: `m149_40` has no row in the real-data table; its muzzle velocity 800 m/s is taken from the 149 mm obice row (same gun, Cannone da 149/40) [I]; no unit fires it. The elevation limit of the Ha-To (`t4_30cm`) was not read [T]. The infantry guns keep 1 x MV, so their gravities are high (17.96 to 49.61) and their flights short (1 to 1.7 s at full range).

| unit (weapon file)                         | group         | field                          | old -> new                                                                                                     | why                                                                                                                                                                                                                     | undo tag           |
|--------------------------------------------|---------------|--------------------------------|----------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|--------------------|
| `set/stuff/gun/105mm_l31`                  | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 350 350} -> {range 350 350}; speed 450 (unused) -> 155.1 m/s; gravity 5 -> 6.99913  | 0.33 x real MV 470 m/s; fitted: range reached at 43.71 deg, arc top 83.6 m; flight at full range 3.78 -> 3.12 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/105mm_m2a1`                 | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 380 380} -> {range 380 380}; speed 450 (unused) -> 155.76 m/s; gravity 5 -> 6.50155 | 0.33 x real MV 472 m/s; fitted: range reached at 43.71 deg, arc top 90.8 m; flight at full range 3.94 -> 3.37 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/105mm_m2a1_vet`             | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 380 380} -> {range 380 380}; speed 450 (unused) -> 155.76 m/s; gravity 5 -> 6.50155 | 0.33 x real MV 472 m/s; fitted: range reached at 43.71 deg, arc top 90.8 m; flight at full range 3.94 -> 3.37 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/105mm_type91`               | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 360 360} -> {range 360 360}; speed 450 (unused) -> 179.85 m/s; gravity 5 -> 9.1497  | 0.33 x real MV 545 m/s; fitted: range reached at 43.71 deg, arc top 86 m; flight at full range 3.83 -> 2.77 s                                                                                                           | howdirect-20261128 |
| `set/stuff/gun/114mm_bl45`                 | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 770 600} -> {range 600 600}; speed 450 (unused) -> 226.38 m/s; gravity 5 -> 8.69788 | 0.33 x real MV 686 m/s; fitted: range reached at 43.71 deg, arc top 143.4 m; flight at full range 4.95 -> 3.67 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/122mm_m30`                  | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 390 390} -> {range 390 390}; speed 450 (unused) -> 169.95 m/s; gravity 5 -> 7.54165 | 0.33 x real MV 515 m/s; fitted: range reached at 43.71 deg, arc top 93.2 m; flight at full range 3.99 -> 3.17 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/149mm_obice`                | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 945 710} -> {range 710 710}; speed 450 (unused) -> 264 m/s; gravity 5 -> 9.336      | 0.33 x real MV 800 m/s; sky box: gravity below the 45 deg fit, range reached at 34.45 deg, worst roll top 199.8 m; flight at full range 5.38 -> 3.26 s                                                                  | howdirect-20261128 |
| `set/stuff/gun/149mm_obice_vet`            | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 945 710} -> {range 710 710}; speed 450 (unused) -> 264 m/s; gravity 5 -> 9.336      | 0.33 x real MV 800 m/s; sky box: gravity below the 45 deg fit, range reached at 34.45 deg, worst roll top 199.8 m; flight at full range 5.38 -> 3.26 s; inherits these values from its parent file (not written itself) | howdirect-20261128 |
| `set/stuff/gun/150mm_sfh18`                | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 440 440} -> {range 440 440}; speed 450 (unused) -> 171.6 m/s; gravity 5 -> 6.81507  | 0.33 x real MV 520 m/s; fitted: range reached at 43.71 deg, arc top 105.1 m; flight at full range 4.24 -> 3.55 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/150mm_type96`               | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 400 400} -> {range 400 400}; speed 540 (unused) -> 178.2 m/s; gravity 5 -> 8.08433  | 0.33 x real MV 540 m/s; fitted: range reached at 43.71 deg, arc top 95.6 m; flight at full range 4.04 -> 3.11 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/150mm_type_89`              | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 870 670} -> {range 670 670}; speed 450 (unused) -> 242.55 m/s; gravity 5 -> 8.418   | 0.33 x real MV 735 m/s; sky box: gravity below the 45 deg fit, range reached at 35.07 deg, worst roll top 199.8 m; flight at full range 5.23 -> 3.37 s                                                                  | howdirect-20261128 |
| `set/stuff/gun/152mm_bl6`                  | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 350 350} -> {range 350 350}; speed 450 (unused) -> 141.57 m/s; gravity 5 -> 5.83127 | 0.33 x real MV 429 m/s; fitted: range reached at 43.71 deg, arc top 83.6 m; flight at full range 3.78 -> 3.42 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/152mm_d1`                   | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 410 410} -> {range 410 410}; speed 450 (unused) -> 167.64 m/s; gravity 5 -> 6.98007 | 0.33 x real MV 508 m/s; fitted: range reached at 43.71 deg, arc top 98 m; flight at full range 4.09 -> 3.38 s                                                                                                           | howdirect-20261128 |
| `set/stuff/gun/152mm_ml20`                 | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 740 580} -> {range 580 580}; speed 450 (unused) -> 216.15 m/s; gravity 5 -> 8.20297 | 0.33 x real MV 655 m/s; fitted: range reached at 43.71 deg, arc top 138.6 m; flight at full range 4.86 -> 3.71 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/155mm_c17s`                 | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 400 400} -> {range 400 400}; speed 450 (unused) -> 148.5 m/s; gravity 5 -> 5.61412  | 0.33 x real MV 450 m/s; fitted: range reached at 43.71 deg, arc top 95.6 m; flight at full range 4.04 -> 3.73 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/155mm_gpf`                  | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 565 500} -> {range 500 500}; speed 450 (unused) -> 242.55 m/s; gravity 5 -> 11.9818 | 0.33 x real MV 735 m/s; fitted: range reached at 43.71 deg, arc top 119.5 m; flight at full range 4.52 -> 2.85 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/155mm_longtom`              | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 1040 760} -> {range 760 760}; speed 450 (unused) -> 281.49 m/s; gravity 5 -> 9.781  | 0.33 x real MV 853 m/s; sky box: gravity below the 45 deg fit, range reached at 33.49 deg, worst roll top 199.8 m; flight at full range 5.57 -> 3.24 s                                                                  | howdirect-20261128 |
| `set/stuff/gun/155mm_longtom_vet`          | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 1105 790} -> {range 790 790}; speed 450 (unused) -> 281.49 m/s; gravity 5 -> 9.318  | 0.33 x real MV 853 m/s; sky box: gravity below the 45 deg fit, range reached at 32.85 deg, worst roll top 199.8 m; flight at full range 5.68 -> 3.34 s                                                                  | howdirect-20261128 |
| `set/stuff/gun/155mm_m114`                 | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 565 500} -> {range 500 500}; speed 450 (unused) -> 185.79 m/s; gravity 5 -> 7.03013 | 0.33 x real MV 563 m/s; fitted: range reached at 43.71 deg, arc top 119.5 m; flight at full range 4.52 -> 3.72 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/155mm_m114_vet`             | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 565 500} -> {range 500 500}; speed 450 (unused) -> 185.79 m/s; gravity 5 -> 7.03013 | 0.33 x real MV 563 m/s; fitted: range reached at 43.71 deg, arc top 119.5 m; flight at full range 4.52 -> 3.72 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/155mm_m12`                  | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 840 650} -> {range 650 650}; speed 450 (unused) -> 242.55 m/s; gravity 5 -> 8.701   | 0.33 x real MV 735 m/s; sky box: gravity below the 45 deg fit, range reached at 35.29 deg, worst roll top 199.7 m; flight at full range 5.15 -> 3.28 s                                                                  | howdirect-20261128 |
| `set/stuff/gun/155mm_m12_vet`              | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 840 650} -> {range 650 650}; speed 450 (unused) -> 242.55 m/s; gravity 5 -> 8.701   | 0.33 x real MV 735 m/s; sky box: gravity below the 45 deg fit, range reached at 35.29 deg, worst roll top 199.7 m; flight at full range 5.15 -> 3.28 s                                                                  | howdirect-20261128 |
| `set/stuff/gun/170mm_kanone_18`            | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 1040 760} -> {range 760 760}; speed 450 (unused) -> 305.25 m/s; gravity 5 -> 11.502 | 0.33 x real MV 925 m/s; sky box: gravity below the 45 deg fit, range reached at 33.49 deg, worst roll top 199.8 m; flight at full range 5.57 -> 2.99 s                                                                  | howdirect-20261128 |
| `set/stuff/gun/183mm_bl72`                 | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 770 600} -> {range 600 600}; speed 450 (unused) -> 170.94 m/s; gravity 5 -> 4.95935 | 0.33 x real MV 518 m/s; fitted: range reached at 43.71 deg, arc top 143.4 m; flight at full range 4.95 -> 4.86 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/203mm_gun`                  | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 770 600} -> {range 600 600}; speed 450 (unused) -> 200.31 m/s; gravity 5 -> 6.80993 | 0.33 x real MV 607 m/s; fitted: range reached at 43.71 deg, arc top 143.4 m; flight at full range 4.95 -> 4.14 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/203mm_m115`                 | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 630 560} -> {range 560 560}; speed 450 (unused) -> 193.71 m/s; gravity 5 -> 6.82346 | 0.33 x real MV 587 m/s; fitted: range reached at 43.71 deg, arc top 133.8 m; flight at full range 4.78 -> 4 s                                                                                                           | howdirect-20261128 |
| `set/stuff/gun/203mm_m115_vet`             | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 630 560} -> {range 560 560}; speed 450 (unused) -> 193.71 m/s; gravity 5 -> 6.82346 | 0.33 x real MV 587 m/s; fitted: range reached at 43.71 deg, arc top 133.8 m; flight at full range 4.78 -> 4 s                                                                                                           | howdirect-20261128 |
| `set/stuff/gun/210mm_gun`                  | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 630 560} -> {range 560 560}; speed 450 (unused) -> 184.8 m/s; gravity 5 -> 6.21018  | 0.33 x real MV 560 m/s; fitted: range reached at 43.71 deg, arc top 133.8 m; flight at full range 4.78 -> 4.19 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/210mm_mrs18`                | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 630 560} -> {range 560 560}; speed 450 (unused) -> 186.45 m/s; gravity 5 -> 6.32157 | 0.33 x real MV 565 m/s; fitted: range reached at 43.71 deg, arc top 133.8 m; flight at full range 4.78 -> 4.15 s                                                                                                        | howdirect-20261128 |
| `set/stuff/gun/280mm_gun`                  | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 370 370} -> {range 370 370}; speed 420 (unused) -> 117.48 m/s; gravity 5 -> 3.79852 | 0.33 x real MV 356 m/s; fitted: range reached at 43.71 deg, arc top 88.4 m; flight at full range 3.88 -> 4.36 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/600mm_gun`                  | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 310 310} -> {range 310 310}; speed 283 (unused) -> 72.6 m/s; gravity 5 -> 1.73141   | 0.33 x real MV 220 m/s; fitted: range reached at 43.71 deg, arc top 74.1 m; flight at full range 3.56 -> 5.91 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/88mm_oqfmk2`                | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 410 410} -> {range 410 410}; speed 450 (unused) -> 175.56 m/s; gravity 5 -> 7.65519 | 0.33 x real MV 532 m/s; fitted: range reached at 43.71 deg, arc top 98 m; flight at full range 4.09 -> 3.23 s                                                                                                           | howdirect-20261128 |
| `set/stuff/gun/88mm_oqfmk2_vet`            | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 410 410} -> {range 410 410}; speed 450 (unused) -> 175.56 m/s; gravity 5 -> 7.65519 | 0.33 x real MV 532 m/s; fitted: range reached at 43.71 deg, arc top 98 m; flight at full range 4.09 -> 3.23 s; inherits these values from its parent file (not written itself)                                          | howdirect-20261128 |
| `set/stuff/gun/m149_40`                    | howitzer      | aimtype; range; speed; gravity | adaptive -> direct; {range 350 350} -> {range 350 350}; speed 450 (unused) -> 264 m/s; gravity 5 -> 20.2781    | 0.33 x real MV 800 m/s; fitted: range reached at 43.71 deg, arc top 83.6 m; flight at full range 3.78 -> 1.83 s                                                                                                         | howdirect-20261128 |
| `set/stuff/gun/150mm_sig33_2`              | infantry_gun  | aimtype; range; speed; gravity | adaptive -> direct; {range 280 280} -> {range 280 280}; speed 240 (unused) -> 240 m/s; gravity 5 -> 20.9485    | 1 x real MV 240 m/s (group rule kept); fitted: range reached at 43.71 deg, arc top 66.9 m; flight at full range 3.38 -> 1.61 s                                                                                          | howdirect-20261128 |
| `set/stuff/gun/150mm_sig33a`               | infantry_gun  | aimtype; range; speed; gravity | adaptive -> direct; {range 280 280} -> {range 280 280}; speed 240 (unused) -> 240 m/s; gravity 5 -> 20.9485    | 1 x real MV 240 m/s (group rule kept); fitted: range reached at 43.71 deg, arc top 66.9 m; flight at full range 3.38 -> 1.61 s                                                                                          | howdirect-20261128 |
| `set/stuff/gun/150mm_type38_2`             | infantry_gun  | aimtype; range; speed; gravity | adaptive -> direct; {range 290 290} -> {range 290 290}; speed 290 (unused) -> 290 m/s; gravity 5 -> 29.5316    | 1 x real MV 290 m/s (group rule kept); fitted: range reached at 43.71 deg, arc top 69.3 m; flight at full range 3.44 -> 1.38 s                                                                                          | howdirect-20261128 |
| `set/stuff/gun/75mm_leig18_2`              | infantry_gun  | aimtype; range; speed; gravity | adaptive -> direct; {range 250 250} -> {range 250 250}; speed 210 (unused) -> 210 m/s; gravity 6 -> 17.9633    | 1 x real MV 210 m/s (group rule kept); fitted: range reached at 43.71 deg, arc top 59.7 m; flight at full range 2.91 -> 1.65 s                                                                                          | howdirect-20261128 |
| `set/stuff/gun/76mm_m43_2`                 | infantry_gun  | aimtype; range; speed; gravity | adaptive -> direct; {range 265 265} -> {range 265 265}; speed 262 (unused) -> 262 m/s; gravity 6 -> 26.3782    | 1 x real MV 262 m/s (group rule kept); fitted: range reached at 43.71 deg, arc top 63.3 m; flight at full range 3.00 -> 1.4 s                                                                                           | howdirect-20261128 |
| `set/stuff/gun/skoda_75mm_gebirgskanone_2` | infantry_gun  | aimtype; range; speed; gravity | adaptive -> direct; {range 250 250} -> {range 250 250}; speed 210 (unused) -> 349 m/s; gravity 6 -> 49.6134    | 1 x real MV 349 m/s (group rule kept); fitted: range reached at 43.71 deg, arc top 59.7 m; flight at full range 2.91 -> 0.99 s                                                                                          | howdirect-20261128 |
| `set/stuff/reactive/t4_30cm.weapon`        | mortar_direct | aimtype; range; speed; gravity | adaptive -> direct; {range 265 265} -> {range 265 265}; speed 100 (unused) -> 100 m/s; gravity 1 -> 3.84275    | speed 100 kept; fitted: range reached at 43.71 deg, arc top 63.3 m; flight at full range 7.35 -> 3.67 s                                                                                                                 | howdirect-20261128 |

Proof per weapon and per unit place (speed, gravity, launch angle, arc top, worst roll top, flight time, elevation limit, reach): computed by a script, the table is not kept in the mod. tools/rangescale check after the change: howitzer 22 ok, 11 exception, 1 no real data (m149_40); infantry_gun 1 ok, 5 exception; mortar_direct 1 ok; no new findings.

## 0w. Rocket artillery at one third of the real muzzle velocity

Owner words of 2026-11-28: "the rocket artillery feels really fast" and "Okay set them to 1/3 for the rocket artillery". The barrage mode of the field guns already flies at 0.33 x the real muzzle velocity; the rockets now do the same. Computed, not run in the game.

How the gravity was set: the same rule as in 0r. The range at 45 degrees is speed x speed / (9.82 x gravity); gravity multiplied by (new speed / old speed) squared = 0.33 x 0.33 keeps that range, the launch angle to every distance and the top of the arc. Only the flight time changes: 1 / 0.33 = 3.03 times as long (at full range 0.73 to 1.88 s before, 2.20 to 5.71 s now; flat ground, launch height left out). Each weapon keeps the arc it had, the five exceptions of the rules file included. No `range`, damage, spread or price changed. Rule: group `rocket` in `properties/robz/range_scale.rules.inc`, `speed_scale` 1 -> 0.33 (`scale_rocket` in `range_scale.inc` regenerated). Only the rocket artillery group: the AT launchers (bazooka, Panzerschreck, Raketenwerfer 43, PIAT ...) keep the real muzzle velocity.

| unit (weapon file)                                                              | field          | old -> new                                          | why                                                                                                | undo tag             |
|---------------------------------------------------------------------------------|----------------|-----------------------------------------------------|----------------------------------------------------------------------------------------------------|----------------------|
| Sturmtiger 38 cm RW 61 (`set/stuff/reactive/380mm_rw61.weapon`)                 | speed; gravity | speed 250 -> 82.5 m/s; gravity 9.375 -> 1.02094     | 0.33 x real MV; arc of 100 / 1.5 kept: range 180 m, 7.680 deg, top 6.07 m; flight 0.73 -> 2.20 s   | rocketthird-20261128 |
| Sturmtiger 38 cm RW 61 (second file) (`set/stuff/reactive/380mm_rw61_2.weapon`) | speed; gravity | speed 250 -> 82.5 m/s; gravity 18.75 -> 2.04187     | 0.33 x real MV; arc of 100 / 3 kept: range 310 m, 32.915 deg, top 50.16 m; flight 1.48 -> 4.48 s   | rocketthird-20261128 |
| 8 cm Raketen-Vielfachwerfer (`set/stuff/reactive/8cm_wurfgranate_48.weapon`)    | speed; gravity | speed 290 -> 95.7 m/s; gravity 25.23 -> 2.74755     | 0.33 x real MV; arc of 100 / 3 kept: range 300 m, 30.997 deg, top 45.06 m; flight 1.21 -> 3.66 s   | rocketthird-20261128 |
| BM-31-12 (`set/stuff/reactive/bm31.weapon`)                                     | speed; gravity | speed 245 -> 80.85 m/s; gravity 18.0075 -> 1.96102  | 0.33 x real MV; arc of 100 / 3 kept: range 280 m, 27.746 deg, top 36.82 m; flight 1.29 -> 3.91 s   | rocketthird-20261128 |
| BM-8-24 (`set/stuff/reactive/bm8.weapon`)                                       | speed; gravity | speed 315 -> 103.95 m/s; gravity 29.7675 -> 3.24168 | 0.33 x real MV; arc of 100 / 3 kept: range 295 m, 30.124 deg, top 42.79 m; flight 1.08 -> 3.28 s   | rocketthird-20261128 |
| BM-8-48 (`set/stuff/reactive/bm8_48.weapon`)                                    | speed; gravity | speed 315 -> 103.95 m/s; gravity 29.7675 -> 3.24168 | 0.33 x real MV; arc of 100 / 3 kept: range 295 m, 30.124 deg, top 42.79 m; flight 1.08 -> 3.28 s   | rocketthird-20261128 |
| T34 Calliope (`set/stuff/reactive/calliope.weapon`)                             | speed; gravity | speed 270 -> 89.1 m/s; gravity 21.87 -> 2.38164     | 0.33 x real MV; arc of 100 / 3 kept: range 280 m, 27.746 deg, top 36.82 m; flight 1.17 -> 3.55 s   | rocketthird-20261128 |
| BM-13 Katyusha (`set/stuff/reactive/katusha.weapon`)                            | speed; gravity | speed 355 -> 117.15 m/s; gravity 37.8075 -> 4.11724 | 0.33 x real MV; arc of 100 / 3 kept: range 330 m, 38.107 deg, top 64.70 m; flight 1.18 -> 3.58 s   | rocketthird-20261128 |
| Land Mattress (`set/stuff/reactive/lm.weapon`)                                  | speed; gravity | speed 353 -> 116.49 m/s; gravity 37.3827 -> 4.07098 | 0.33 x real MV; arc of 100 / 3 kept: range 315 m, 33.989 deg, top 53.10 m; flight 1.08 -> 3.26 s   | rocketthird-20261128 |
| Wurfrahmen 40 on np_sdkfz251_1w (`set/stuff/reactive/nebel.weapon`)             | speed; gravity | speed 145 -> 47.85 m/s; gravity 6.3075 -> 0.686887  | 0.33 x real MV; arc of 100 / 3 kept: range 250 m, 23.685 deg, top 27.42 m; flight 1.88 -> 5.71 s   | rocketthird-20261128 |
| 15 cm Nebelwerfer 41 (`set/stuff/reactive/nebel41.weapon`)                      | speed; gravity | speed 342 -> 112.86 m/s; gravity 35.0892 -> 3.82121 | 0.33 x real MV; arc of 100 / 3 kept: range 310 m, 32.915 deg, top 50.17 m; flight 1.08 -> 3.27 s   | rocketthird-20261128 |
| 21 cm Nebelwerfer 42 (`set/stuff/reactive/nebel42.weapon`)                      | speed; gravity | speed 320 -> 105.6 m/s; gravity 30.72 -> 3.34541    | 0.33 x real MV; arc of 100 / 3 kept: range 250 m, 23.685 deg, top 27.42 m; flight 0.85 -> 2.59 s   | rocketthird-20261128 |
| Panzerwerfer 42 (`set/stuff/reactive/panzerwerfer42.weapon`)                    | speed; gravity | speed 342 -> 112.86 m/s; gravity 35.0892 -> 3.82121 | 0.33 x real MV; arc of 100 / 3 kept: range 310 m, 32.915 deg, top 50.17 m; flight 1.08 -> 3.27 s   | rocketthird-20261128 |
| schweres Wurfgeraet 41 (`set/stuff/reactive/swg41.weapon`)                      | speed; gravity | speed 145 -> 47.85 m/s; gravity 6.3075 -> 0.686887  | 0.33 x real MV; arc of 100 / 3 kept: range 250 m, 23.685 deg, top 27.42 m; flight 1.88 -> 5.71 s   | rocketthird-20261128 |
| Type 4 20 cm rocket (`set/stuff/reactive/t4_20cm.weapon`)                       | speed; gravity | speed 175 -> 57.75 m/s; gravity 10.6337 -> 1.15801  | 0.33 x real MV; arc of 60 / 1.25 kept: range 255 m, 30.148 deg, top 37.03 m; flight 1.69 -> 5.11 s | rocketthird-20261128 |
| Type 4 20 cm rocket (elite) (`set/stuff/reactive/t4_20cm_elite.weapon`)         | speed; gravity | speed 175 -> 57.75 m/s; gravity 10.6337 -> 1.15801  | 0.33 x real MV; arc of 60 / 1.25 kept: range 255 m, 30.148 deg, top 37.03 m; flight 1.69 -> 5.11 s | rocketthird-20261128 |
| Tulip rockets (RP-3) (`set/stuff/reactive/tulip.weapon`)                        | speed; gravity | speed 230 -> 75.9 m/s; gravity 3.9675 -> 0.432061   | 0.33 x real MV; arc of 200 / 3 kept: range 180 m, 3.805 deg, top 2.99 m; flight 0.78 -> 2.38 s     | rocketthird-20261128 |
| Tulip rockets (RP-3), second file (`set/stuff/reactive/tulip1.weapon`)          | speed; gravity | speed 230 -> 75.9 m/s; gravity 3.9675 -> 0.432061   | 0.33 x real MV; arc of 200 / 3 kept: range 180 m, 3.805 deg, top 2.99 m; flight 0.78 -> 2.38 s     | rocketthird-20261128 |
| Wurfrahmen 40 (sdkfz251_1_stuka) (`set/stuff/reactive/wurfrahmen40.weapon`)     | speed; gravity | speed 145 -> 47.85 m/s; gravity 6.3075 -> 0.686887  | 0.33 x real MV; arc of 100 / 3 kept: range 250 m, 23.685 deg, top 27.42 m; flight 1.88 -> 5.71 s   | rocketthird-20261128 |

Proof per weapon (range, speed, gravity, launch angle, arc top and flight time before and after): computed by a script, the table is not kept in the mod. tools/rangescale check after the change: every member on its group speed and gravity (diff 0), 0 findings.

Since 2026-11-29: the 21 cm Nebelwerfer 42 row is now the 28/32 cm Nebelwerfer 41 (speed 47.85, gravity 0.686887,
range 230); see 0zg.

## 0v. Cannons: a fixed traverse arc, no carriage turning in place

Owner order of 2026-11-28: "No 'cannon' should rotate in place on its own, it should hold a fixed arc. Adapt from related weapons." Only traverse changed: no elevation limit, range, muzzle velocity, damage, spread or price. Code read, not run in the game. Details and the survey: notes/robz-cannon-traverse.md.

How to read the arc: `rotate_ik_Limit N` in the cannon extender gives the rotate bone (`basis` unless the def names another) the limits -N..+N in fire mode; without it the engine takes the limits off that bone, so the whole gun turns under the aim (game/entity/eCannonExtender.cpp:221, :582). `(mod "mp" ...)` = multiplayer only, the form of the mod's field and AT guns; plain = every mode, the form of its mortars and AA guns.

| unit (file)                                                                                       | field                                                          | old -> new                                                                                                     | why                                                                                                                                                                        | undo tag           |
|---------------------------------------------------------------------------------------------------|----------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------|--------------------|
| 21 cm Moerser 18 (`entity/-vehicle/cannon/morser18/morser18.def`)                                 | cannon extender `rotate_ik_Limit` (mp); place `gun` `{Rotate}` | none (basis free, 360 deg) -> `(mod "mp" {rotate_ik_Limit 10})` = basis +-10 deg; `{Rotate}` added             | basis is the only yaw joint; arc of the sFH 18 / leFH 18 (turret +-10 deg, carriage locked in mp). `{Rotate}` lets the crew re-lay for the howitzer place as on the sFH 18 | cannonarc-20261128 |
| 17 cm Kanone 18 (`entity/-vehicle/cannon/morser18/17cm_kanone.def`)                               | same                                                           | same                                                                                                           | same model and family as the Moerser                                                                                                                                       | cannonarc-20261128 |
| 25-pdr (`entity/-vehicle/cannon/pdr25/pdr25.def`)                                                 | cannon extender `rotate_ik_Limit` (mp)                         | none (rotate bone `turret` free, 360 deg) -> `(mod "mp" {rotate_ik_Limit 10})` = turret +-10 deg               | arc of the mod's other howitzers (sFH 18, leFH 18, M2A1, M114, BL 6 inch: +-10 deg)                                                                                        | cannonarc-20261128 |
| 25-pdr veteran (`entity/-vehicle/cannon/pdr25/pdr25_vet.def`)                                     | same                                                           | same                                                                                                           | same                                                                                                                                                                       | cannonarc-20261128 |
| Land Mattress (`entity/-vehicle/cannon/land_mattress/land_mattress.def`)                          | cannon extender `rotate_ik_Limit` (mp); place `gun` `{Rotate}` | none (basis free) -> `(mod "mp" {rotate_ik_Limit 30})` = basis +-30 deg; `{Rotate}` added                      | basis is the only yaw joint; +-30 deg as the Raketenwerfer 43 (turret) and Type 4 20 cm (def basis); the other rocket launchers have `{Rotate}`                            | cannonarc-20261128 |
| Nebelwerfer 41 (`entity/-vehicle/cannon/nebelwerfer41/nebelwerfer41.def`)                         | cannon extender `rotate_ik_Limit` (mp)                         | none (basis free) -> `(mod "mp" {rotate_ik_Limit 0})`; arc = its turret +-27 deg                               | carriage locked the way the mod's field guns are; own turret arc kept                                                                                                      | cannonarc-20261128 |
| Nebelwerfer 41, second def (`entity/-vehicle/cannon/nebelwerfer41/nebelwerfer41_2.def`, not sold) | same                                                           | same                                                                                                           | same                                                                                                                                                                       | cannonarc-20261128 |
| Raketenwerfer 43 (`entity/-vehicle/cannon/raketenwerfer/raketenwerfer.def`)                       | cannon extender `rotate_ik_Limit` (mp)                         | none (basis free) -> `(mod "mp" {rotate_ik_Limit 0})`; arc = its turret +-30 deg                               | same as Nebelwerfer 41                                                                                                                                                     | cannonarc-20261128 |
| Nebelwerfer 42 (`entity/-vehicle/cannon/nebelwerfer42/nebelwerfer42.def`)                         | cannon extender `rotate_ik_Limit` (mp)                         | none (basis free) -> `(mod "mp" {rotate_ik_Limit 27})` = basis +-27 deg                                        | basis is the only yaw joint (its `turret` is the elevation joint); arc of the Nebelwerfer 41                                                                               | cannonarc-20261128 |
| sWG 41 (`entity/-vehicle/cannon/swg41/swg41.def`)                                                 | cannon extender `rotate_ik_Limit` (mp)                         | none (basis free) -> `(mod "mp" {rotate_ik_Limit 27})` = basis +-27 deg                                        | same as Nebelwerfer 42                                                                                                                                                     | cannonarc-20261128 |
| Type 4 20 cm rocket launcher (`entity/-vehicle/cannon/type4_200mm/type4_200mm.def`)               | cannon extender `rotate_ik_Limit` (mp)                         | none (def basis limits -30 30 were cleared in fire mode) -> `(mod "mp" {rotate_ik_Limit 30})` = basis +-30 deg | the def's own basis limits, now held in fire mode; same as the Raketenwerfer 43                                                                                            | cannonarc-20261128 |
| Type 4 20 cm, elite (`entity/-vehicle/cannon/type4_200mm/type4_200mm_elite.def`)                  | same                                                           | same                                                                                                           | same                                                                                                                                                                       | cannonarc-20261128 |
| Brixia 45 mm mortar (`entity/-vehicle/cannon/Brixia45/brixia45.def`)                              | cannon extender `rotate_ik_Limit` (all modes)                  | none (basis free) -> `{rotate_ik_Limit 25}` = basis +-25 deg                                                   | the mod's other mortars hold +-25 deg in every mode (81 mm Brandt, BM-37, sGrW 34, 3 inch, 4.2 inch)                                                                       | cannonarc-20261128 |
| 40 mm Bofors AA (`entity/-vehicle/cannon/bofors/bofors.def`)                                      | cannon extender `rotate_ik_Limit` (all modes)                  | none (basis free) -> `{rotate_ik_Limit 0}`; mount turret keeps 360 deg                                         | the mod's other AA guns have a fixed carriage in every mode (2 cm Flak 38, 61-K, 8.8 cm Flak, 52-K): only the mount turns                                                  | cannonarc-20261128 |
| 3.7 cm Flak 36 (`entity/-vehicle/cannon/37mm_flak_36/37mm_flak_36.def`)                           | same                                                           | same                                                                                                           | same                                                                                                                                                                       | cannonarc-20261128 |
| 20 mm Breda 35 (`entity/-vehicle/cannon/20mm_breda_1935/20mm_breda_1935.def`, not sold)           | same                                                           | same                                                                                                           | same                                                                                                                                                                       | cannonarc-20261128 |
| 2 cm Flak 38 on wheels (`entity/-vehicle/cannon/flak38_wheeled/flak38_wheeled.def`, not sold)     | cannon extender `rotate_ik_Limit` (all modes)                  | none (basis free) -> `{rotate_ik_Limit 0}`; arc = its turret +-30 deg (model)                                  | same as Bofors; the model gives this turret only +-30 deg                                                                                                                  | cannonarc-20261128 |
| Type 98/2 20 mm on wheels (`entity/-vehicle/cannon/type2_20mm/type2_20mm.def`, not sold)          | same                                                           | same                                                                                                           | same; the def had the lock commented out (`;(mod "mp" {rotate_ik_Limit 0})`), left as a comment                                                                            | cannonarc-20261128 |
| Solothurn S18-100 (`entity/-vehicle/cannon/solothurn_hun/solothurn_hun.def`, not sold)            | cannon extender `rotate_ik_Limit` (mp)                         | none (basis free) -> `(mod "mp" {rotate_ik_Limit 0})`; arc = its turret +-20 deg                               | carriage locked the way the mod's AT guns are (PaK 36 / 38 / 40)                                                                                                           | cannonarc-20261128 |
| 37 mm Bofors AT (`entity/-vehicle/cannon/37mm_bofors/37mm_bofors.def`, not sold)                  | same                                                           | none (basis free) -> `(mod "mp" {rotate_ik_Limit 0})`; arc = its turret +-25 deg                               | same                                                                                                                                                                       | cannonarc-20261128 |

Left as they are: 76 mm M1909 (3 defs, not sold; carriage locked in mp with no other yaw joint, so its arc is 0 and the crew re-lays for every shot), the 203 mm B-4 and 280 mm Br-5 and the Karl (tracked, they aim by turning on their tracks like an SPG), and 38 guns with a 360 deg mount on a fixed carriage (AA guns, MG stands, PaK 44, QF 2-pdr, 52-K). In single player and coop 76 cannons still turn in place: their lock is `(mod "mp" ...)` as in the stock game. Not changed. Owner decision 2026-11-28: the lock stays multiplayer only.

### 0v, second pass: the carriage stays still, the gun turns on a new joint (undo tag cannonarc2-20261128)

Owner, 2026-11-28: lock "Multiplayer only"; "Make the model changes required. Light mortars can rotate 360."
Where the arc sat on `basis` the whole carriage swung inside it. These models got a new vertical bone `traverse` above the carriage; `basis` is locked at 0 in multiplayer. No mesh edited; elevation limits and muzzle line unchanged (gun-axis tool, before and after). Code read, not run in the game.

Taken back: Brixia 45 mm mortar (`entity/-vehicle/cannon/Brixia45/brixia45.def`): `{rotate_ik_Limit 25}` removed again, basis free (360 deg) as before the first pass. Why: light mortars may turn 360 deg.

Tube guns (files under `entity/-vehicle/cannon/`):

| unit (file)                                                   | field                              | old -> new                                                       | why                                                        | undo tag            |
|---------------------------------------------------------------|------------------------------------|------------------------------------------------------------------|------------------------------------------------------------|---------------------|
| 21 cm Moerser 18 (morser18/morser18.def)                      | mp rotate_ik_Limit on basis        | 10 deg -> 0 deg (carriage locked in mp)                          | the carriage no longer swings; the arc moved to traverse   | cannonarc2-20261128 |
| 21 cm Moerser 18 (morser18/morser18.def)                      | bone traverse (new)                | none -> limits -10 10 deg, speed 0.0005                          | top carriage traverses +-10 deg, as sFH 18 / leFH 18       | cannonarc2-20261128 |
| 17 cm Kanone 18 (morser18/17cm_kanone.def)                    | mp rotate_ik_Limit on basis        | 10 deg -> 0 deg (carriage locked in mp)                          | same model as the Moerser                                  | cannonarc2-20261128 |
| 17 cm Kanone 18 (morser18/17cm_kanone.def)                    | bone traverse (new)                | none -> limits -10 10 deg, speed 0.0005                          | top carriage traverses +-10 deg, as sFH 18 / leFH 18       | cannonarc2-20261128 |
| Moerser 18 + 17 cm K 18 model (morser18/morser.mdl)           | bone tree                          | new revolute bone traverse between stand and gun_stand           | yaw joint above the bottom carriage, pivot -1.09 0.00 1.47 m | cannonarc2-20261128 |
| Moerser 18 + 17 cm K 18 anims (morser18/recoil.anm, gun_r.anm)| gun_stand track                    | re-based on traverse (same world motion)                         | gun_stand has a new parent                                 | cannonarc2-20261128 |
| 7.5 cm leIG 18 (75mm_leig18/75mm_leig18.def)                  | mp rotate_ik_Limit on basis        | 12 deg -> 0 deg (carriage locked in mp)                          | the carriage no longer swings; the arc moved to traverse   | cannonarc2-20261128 |
| 7.5 cm leIG 18 (75mm_leig18/75mm_leig18.def)                  | bone traverse (new)                | none -> limits -12 12 deg, speed 0.0005                          | shield + cradle traverse +-12 deg (its arc before)         | cannonarc2-20261128 |
| 7.5 cm leIG 18 model (75mm_leig18/75mm_leig18.mdl)            | bone tree                          | new revolute bone traverse between body and turret               | yaw joint above the trail, pivot -0.02 -0.01 0.64 m        | cannonarc2-20261128 |
| 7.5 cm leIG 18 anims (close.anm, recoil.anm, turret_r.anm)    | turret track                       | re-based on traverse (same world motion)                         | turret has a new parent                                    | cannonarc2-20261128 |
| Type 41 mountain gun (type41_mountaingun/type41_mountaingun.def) | mp rotate_ik_Limit on basis     | 15 deg -> 0 deg (carriage locked in mp)                          | the carriage no longer swings; the arc moved to traverse   | cannonarc2-20261128 |
| Type 41 mountain gun (type41_mountaingun/type41_mountaingun.def) | bone traverse (new)             | none -> limits -15 15 deg, speed 0.0007                          | the arc the gun had on basis before (15 deg)               | cannonarc2-20261128 |
| Type 41 mountain gun model (type41_mountaingun/gun42.mdl)     | bone tree                          | new revolute bone traverse under Body, holds Turret and gun_rot  | yaw joint above the trail, pivot 0.02 0.18 0.66 m          | cannonarc2-20261128 |
| 76 mm M1909, _bul (76mm_m1909/76mm_m1909_body.inc)            | bone traverse (new)                | none -> limits -12 12 deg, speed 0.0005 (mp lock 0 was already there) | gun had no traverse in mp; arc from Skoda 75 mm M.15  | cannonarc2-20261128 |
| 76 mm M1909 Finnish (76mm_m1909/76mm_m1909_fin.def)           | bone traverse (new)                | none -> limits -12 12 deg, speed 0.0005 (mp lock 0 was already there) | as above                                              | cannonarc2-20261128 |
| 76 mm M1909 model (76mm_m1909/76mm_m1909.mdl)                 | bone tree                          | new revolute bone traverse under turret (the carriage), holds shield, gun_rot, pricel | yaw joint above the trail, pivot 0.01 0.00 0.69 m | cannonarc2-20261128 |
| 76 mm M1909 anim (76mm_m1909/close.anm)                       | gun_rot track                      | re-based on traverse (same world motion)                         | gun_rot has a new parent                                   | cannonarc2-20261128 |
| Skoda 75 mm Gebirgskanone (skoda_75mm_gebirgskanone)          | -                                  | not changed (still +-12 deg on basis in mp)                      | shield + top carriage are in body.ply with the trail       | -                   |

Rocket launchers (files under `entity/-vehicle/cannon/<folder of the same name>/`):

| unit (file)                              | field                                         | old -> new                                                    | why                                                                 | undo tag            |
|------------------------------------------|-----------------------------------------------|---------------------------------------------------------------|---------------------------------------------------------------------|---------------------|
| Land Mattress (land_mattress.def)        | extender cannon (mod "mp" {rotate_ik_Limit})  | 30 -> 0 deg (basis locked in fire mode, mp only)              | the arc moves from the whole trailer to the new traverse joint      | cannonarc2-20261128 |
| Land Mattress (land_mattress.def)        | {bone "traverse" {speed}}                     | none -> 0.001 (new block)                                     | speed of the new yaw joint, as the turret of nebelwerfer41          | cannonarc2-20261128 |
| Land Mattress (land_mattress.mdl)        | new bone revolute "traverse" (body > turret)  | none -> limits -30..+30 deg, speed 0.01, pivot at turret      | projector frame turns, carriage, trail and wheels stay              | cannonarc2-20261128 |
| Land Mattress (land_mattress.mdl)        | bone "turret" {Position}                      | -12.9979 0 0 -> 0 0 0 (offset now on "traverse")              | same rest position in the world (checked: 0 units difference)       | cannonarc2-20261128 |
| Nebelwerfer 42 (nebelwerfer42.def)       | extender cannon (mod "mp" {rotate_ik_Limit})  | 27 -> 0 deg (basis locked in fire mode, mp only)              | the arc moves from the whole carriage to the new traverse joint     | cannonarc2-20261128 |
| Nebelwerfer 42 (nebelwerfer42.def)       | {bone "traverse" {speed}}                     | none -> 0.001 (new block)                                     | speed of the new yaw joint, as the turret of nebelwerfer41          | cannonarc2-20261128 |
| Nebelwerfer 42 (nebelwerfer42.mdl)       | new bone revolute "traverse" (body > turret)  | none -> limits -27..+27 deg, speed 0.01, pivot at turret      | tube cluster turns, carriage, trail and wheels stay                 | cannonarc2-20261128 |
| Nebelwerfer 42 (nebelwerfer42.mdl)       | bone "turret" {Matrix34} translation row      | -6.97864 0.227705 2.7142 -> 0 0 0 (offset now on "traverse")  | same rest position in the world (checked: 0 units difference)       | cannonarc2-20261128 |
| sWG 41 (swg41.def)                       | extender cannon (mod "mp" {rotate_ik_Limit})  | 27 -> 0 deg (basis locked in fire mode, mp only)              | the arc moves from the whole frame to the new traverse joint        | cannonarc2-20261128 |
| sWG 41 (swg41.def)                       | {bone "traverse" {speed}}                     | none -> 0.001 (new block)                                     | speed of the new yaw joint, as the turret of nebelwerfer41          | cannonarc2-20261128 |
| sWG 41 (swg41.mdl)                       | new bone revolute "traverse" (body > turret)  | none -> limits -27..+27 deg, speed 0.01, pivot at turret      | OWNER CALL: the real frame had no traverse; Nebelwerfer 42 setup    | cannonarc2-20261128 |
| sWG 41 (swg41.mdl)                       | bone "turret" {Matrix34} translation row      | -6.97864 0.227705 2.7142 -> 0 0 0 (offset now on "traverse")  | same rest position in the world (checked: 0 units difference)       | cannonarc2-20261128 |
| Type 4 20 cm (type4_200mm.def, _elite)   | none (left as it is)                          | basis -30..+30 deg in mp stays                                | stand legs and wheels hang under the tube bone and are animated     | -                   |

Still swinging the whole carriage inside the arc (multiplayer): Skoda 75 mm Gebirgskanone (+-12 deg; needs a mesh split of body.ply) and Type 4 20 cm (+-30 deg; needs two animations rebuilt). Open owner call: sWG 41, the real frame had no traverse.

## 0u. 17 cm Kanone and 21 cm Moerser: barrel tube in line with the shot

Owner order of 2026-11-28: "fix 1 and 2"; this is cause 1 of notes/robz-gunaxis.md, section "The 17 cm Kanone on the Moerser model". A change to how the model looks, no value of a weapon changed. Not run in the game.

| unit (file) | field | old -> new | why | undo tag |
|---|---|---|---|---|
| 17 cm Kanone 18 and 21 cm Moerser 18, shared model (`entity/-vehicle/cannon/morser18/morser.mdl`) | `gun` bone matrix; its children `foresight1`, `fx_210invers`, `visor`; volumes `gun2`, `gun`, `gunback` | yaw of 0.00115 rad (0.066 deg) in `gun`, undone by the children -> `gun` square, children without the counter turn, positions recomputed | Measured on the mesh: the front tube pointed 0.0659 deg (+-0.0001) to the side of the shot line, 0.44 m at 380 m and 0.87 m at 760 m. After the change 0.0001 deg. The shot line (`foresight1` in the world) and every volume stay where they were (moved less than 5e-7 units). | gunline-20261128 |
| same model (`recoil.anm`, `gun_r.anm`) | keys of the `gun` bone (17 and 6) | re-keyed with the same correction | Without it the tube would jump by 0.066 deg when the animation plays. Every other bone and every volume stays within 3.4e-5 units through all frames. The files grew (954 -> 1134 and 314 -> 362 bytes): every `gun` key now carries its rotation. | gunline-20261128 |

Trade-off: the rear jacket of `gun.ply` was exported square and now sits 0.066 deg off in yaw; the kink between jacket and tube is the same size as before and now sits on the rear part. The cradle keeps a pitch of 0.066 deg.
Check: tools/gunaxis shows miss 0 and the same flags for both weapons of both defs before and after.

## 0t. Howitzer presets: the fixed upward tilt of every shot removed

Owner order of 2026-11-28: "fix 1 and 2" of the three causes in notes/robz-gunaxis.md, section "The 17 cm Kanone on the Moerser model". This is cause 2. Not run in the game.

| unit (weapon file) | field | old -> new | why | undo tag |
|---|---|---|---|---|
| 38 weapons on the five presets `range_small_howitzer`, `range_medium_howitzer`, `range_medium_howitzer_us_vet`, `range_heavy_howitzer`, `range_heavy_howitzer_us_vet` (`set/stuff/gun/.presets`) | `SpreadYadjust` in `{spreading}` | 0.5 -> 0 | The engine tilts every shot up by this angle on top of the aim solution (game/entity/eWeaponShooterBullet.cpp:441); it is a constant offset, not a random one, so every shell landed long of the aim point. The stock game has the same 0.5 in its two howitzer presets. | spreadtilt-20261128 |

Size of the old offset on flat ground, from range proportional to sin(2 x launch angle) [computed, not measured]: 17 cm Kanone 5.8 m long at 760 m (launch 32.9 deg) and 10 m long at 380 m (16.5 deg); 21 cm Moerser 1.6 m long at 560 m (40.1 deg) and 5.8 m long at 280 m (20.0 deg). The lower the launch angle, the larger the offset; at exactly 45 degrees it is nil.

Weapons on these presets: 105mm_l31, 105mm_m2a1, 105mm_m2a1_vet, 105mm_type91, 114mm_bl45, 122mm_m30, 149mm_obice, 150mm_sfh18, 150mm_sig33a, 150mm_sig33_2, 150mm_type38_2, 150mm_type96, 150mm_type_89, 152mm_bl6, 152mm_d1, 152mm_ml20, 155mm_c17s, 155mm_gpf, 155mm_longtom, 155mm_longtom_vet, 155mm_m114, 155mm_m114_vet, 155mm_m12, 155mm_m12_vet, 170mm_kanone_18, 183mm_bl72, 203mm_gun, 203mm_m115, 203mm_m115_vet, 210mm_gun, 210mm_mrs18, 280mm_gun, 600mm_gun, 75mm_leig18_2, 76mm_m43_2, 88mm_oqfmk2, m149_40, skoda_75mm_gebirgskanone_2.

Not changed: the size and shape of the random spread (`SpreadPower`, the accuracy curves). No weapon in the mod sets `SpreadXYRatio`, so the pattern stays round.

## 0r. Rockets and launchers at their real muzzle velocity, three weapon fixes, PIAT arc

Owner order of 2026-11-28: "Fix the 3. Drop the unused. Give rockets their real muzzle velocity speed, adjust gravity as needed to keep the scale. Except reduce the piat arc by say half the difference in arc between it and the bazooka". Not run in the game.

How the gravity was set: the range at 45 degrees is speed x speed / (9.82 x gravity). With gravity multiplied by (new speed / old speed) squared that range, the launch angle to every distance and the top of the arc stay exactly what they were; only the flight time changes (a Katyusha salvo now lands after about 1.2 s, before about 4.2 s). No `range` value changed for a rocket or a launcher.

### Rocket launchers (group `rocket`)

| unit (weapon file) | field | old -> new | why | undo tag |
|---|---|---|---|---|
| Sturmtiger 38 cm RW 61 (`set/stuff/reactive/380mm_rw61.weapon`) | speed | 100 -> 250 | real muzzle velocity | rocketmv-20261128 |
| Sturmtiger 38 cm RW 61 (`set/stuff/reactive/380mm_rw61.weapon`) | gravity | 1.5 -> 9.375 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Sturmtiger 38 cm RW 61 (second file) (`set/stuff/reactive/380mm_rw61_2.weapon`) | speed | 100 -> 250 | real muzzle velocity | rocketmv-20261128 |
| Sturmtiger 38 cm RW 61 (second file) (`set/stuff/reactive/380mm_rw61_2.weapon`) | gravity | 3 -> 18.75 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| 8 cm Raketen-Vielfachwerfer (`set/stuff/reactive/8cm_wurfgranate_48.weapon`) | speed | 100 -> 290 | real muzzle velocity | rocketmv-20261128 |
| 8 cm Raketen-Vielfachwerfer (`set/stuff/reactive/8cm_wurfgranate_48.weapon`) | gravity | 3 -> 25.23 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| BM-31-12 (`set/stuff/reactive/bm31.weapon`) | speed | 100 -> 245 | real muzzle velocity | rocketmv-20261128 |
| BM-31-12 (`set/stuff/reactive/bm31.weapon`) | gravity | 3 -> 18.0075 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| BM-8-24 (`set/stuff/reactive/bm8.weapon`) | speed | 100 -> 315 | real muzzle velocity | rocketmv-20261128 |
| BM-8-24 (`set/stuff/reactive/bm8.weapon`) | gravity | 3 -> 29.7675 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| BM-8-48 (`set/stuff/reactive/bm8_48.weapon`) | speed | 100 -> 315 | real muzzle velocity | rocketmv-20261128 |
| BM-8-48 (`set/stuff/reactive/bm8_48.weapon`) | gravity | 3 -> 29.7675 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| T34 Calliope (`set/stuff/reactive/calliope.weapon`) | speed | 100 -> 270 | real muzzle velocity | rocketmv-20261128 |
| T34 Calliope (`set/stuff/reactive/calliope.weapon`) | gravity | 2.5 -> 21.87 | group value 3, then scaled to keep the arc | rocketmv-20261128 |
| BM-13 Katyusha (`set/stuff/reactive/katusha.weapon`) | speed | 100 -> 355 | real muzzle velocity | rocketmv-20261128 |
| BM-13 Katyusha (`set/stuff/reactive/katusha.weapon`) | gravity | 3 -> 37.8075 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Land Mattress (`set/stuff/reactive/lm.weapon`) | speed | 100 -> 353 | real muzzle velocity | rocketmv-20261128 |
| Land Mattress (`set/stuff/reactive/lm.weapon`) | gravity | 3 -> 37.3827 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Wurfrahmen 40 on np_sdkfz251_1w (`set/stuff/reactive/nebel.weapon`) | speed | 100 -> 145 | real muzzle velocity | rocketmv-20261128 |
| Wurfrahmen 40 on np_sdkfz251_1w (`set/stuff/reactive/nebel.weapon`) | gravity | 3.5 -> 6.3075 | group value 3, then scaled to keep the arc | rocketmv-20261128 |
| 15 cm Nebelwerfer 41 (`set/stuff/reactive/nebel41.weapon`) | speed | 100 -> 342 | real muzzle velocity | rocketmv-20261128 |
| 15 cm Nebelwerfer 41 (`set/stuff/reactive/nebel41.weapon`) | gravity | 3 -> 35.0892 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| 21 cm Nebelwerfer 42 (`set/stuff/reactive/nebel42.weapon`) | speed | 100 -> 320 | real muzzle velocity | rocketmv-20261128 |
| 21 cm Nebelwerfer 42 (`set/stuff/reactive/nebel42.weapon`) | gravity | 3 -> 30.72 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Panzerwerfer 42 (`set/stuff/reactive/panzerwerfer42.weapon`) | speed | 100 -> 342 | real muzzle velocity | rocketmv-20261128 |
| Panzerwerfer 42 (`set/stuff/reactive/panzerwerfer42.weapon`) | gravity | 3 -> 35.0892 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| schweres Wurfgeraet 41 (`set/stuff/reactive/swg41.weapon`) | speed | 100 -> 145 | real muzzle velocity | rocketmv-20261128 |
| schweres Wurfgeraet 41 (`set/stuff/reactive/swg41.weapon`) | gravity | 3 -> 6.3075 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Wurfrahmen 40 (sdkfz251_1_stuka) (`set/stuff/reactive/wurfrahmen40.weapon`) | speed | 100 -> 145 | real muzzle velocity | rocketmv-20261128 |
| Wurfrahmen 40 (sdkfz251_1_stuka) (`set/stuff/reactive/wurfrahmen40.weapon`) | gravity | 3 -> 6.3075 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Type 4 20 cm rocket (`set/stuff/reactive/t4_20cm.weapon`) | speed | 60 -> 175 | real muzzle velocity | rocketmv-20261128 |
| Type 4 20 cm rocket (`set/stuff/reactive/t4_20cm.weapon`) | gravity | 1.25 -> 10.6337 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Type 4 20 cm rocket (elite) (`set/stuff/reactive/t4_20cm_elite.weapon`) | speed | 60 -> 175 | real muzzle velocity | rocketmv-20261128 |
| Type 4 20 cm rocket (elite) (`set/stuff/reactive/t4_20cm_elite.weapon`) | gravity | 1.25 -> 10.6337 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Tulip rockets (RP-3) (`set/stuff/reactive/tulip.weapon`) | speed | 200 -> 230 | real muzzle velocity | rocketmv-20261128 |
| Tulip rockets (RP-3) (`set/stuff/reactive/tulip.weapon`) | gravity | 3 -> 3.9675 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Tulip rockets (RP-3), second file (`set/stuff/reactive/tulip1.weapon`) | speed | 200 -> 230 | real muzzle velocity | rocketmv-20261128 |
| Tulip rockets (RP-3), second file (`set/stuff/reactive/tulip1.weapon`) | gravity | 3 -> 3.9675 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |

calliope and nebel had a gravity off the group value (2.5 and 3.5 against 3); they were first put on 3 and then scaled like the others. Both ranges stay (280 and 250).

### Anti-tank launchers (group `at_launcher`)

| unit (weapon file) | field | old -> new | why | undo tag |
|---|---|---|---|---|
| Bazooka (bazooka_m9 and doublebazooka follow) (`set/stuff/bazooka/bazooka.weapon`) | speed | 105 -> 81 | real muzzle velocity | rocketmv-20261128 |
| Bazooka (bazooka_m9 and doublebazooka follow) (`set/stuff/bazooka/bazooka.weapon`) | gravity | 1 -> 0.5951 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Panzerschreck (`set/stuff/bazooka/panzershreck.weapon`) | speed | 130 -> 110 | real muzzle velocity | rocketmv-20261128 |
| Panzerschreck (`set/stuff/bazooka/panzershreck.weapon`) | gravity | 1 -> 0.716 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Raketenwerfer 43 (`set/stuff/bazooka/raketenwerfer43.weapon`) | speed | 130 -> 140 | real muzzle velocity | rocketmv-20261128 |
| Raketenwerfer 43 (`set/stuff/bazooka/raketenwerfer43.weapon`) | gravity | 1 -> 1.1598 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Type 4 70 mm AT launcher (`set/stuff/bazooka/type_4at.weapon`) | speed | 120 -> 160 | real muzzle velocity | rocketmv-20261128 |
| Type 4 70 mm AT launcher (`set/stuff/bazooka/type_4at.weapon`) | gravity | 1 -> 1.7778 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| Faustpatrone 30 (`set/stuff/bazooka/faustpatrone_30.weapon`) | speed | 30 -> 28 | real muzzle velocity | rocketmv-20261128 |
| Faustpatrone 30 (`set/stuff/bazooka/faustpatrone_30.weapon`) | gravity | 0.8 -> 0.6969 | scaled by (new speed / old speed)^2, same arc | rocketmv-20261128 |
| PIAT, a new file in the mod, a copy of the stock file (`set/stuff/bazooka/piatrocket.weapon`) | gravity | 2.5 -> 1.5246 | arc lowered by half the difference to the bazooka | none: delete the new file (the stock file then loads again) |

Not changed, the speed already is the real value: panzerfaust_30 (30), panzerfaust_60 (45), panzerfaust (60), m18recoilless (370).
PIAT: the mod had no file for it, the game loaded the stock `piatrocket.weapon` (speed 76, the real value, gravity 2.5) on top of the mod's `rpg_weapon.pattern` (range 75). Its launch angle at 75 m was 9.29 degrees against 1.92 for the bazooka; the new gravity gives 5.60 degrees, the middle of the two. The top of the arc at 75 m goes from 3.1 m to 1.8 m.

### Zrinyi II gun

| unit (weapon file) | field | old -> new | why | undo tag |
|---|---|---|---|---|
| Zrinyi II gun (`set/stuff/gun/105mm_40_43m`) | range | 220 240 -> 190 190 | the file was the 10.5 cm K 18; real howitzer 448 m/s | rocketmv-20261128 |
| Zrinyi II gun (`set/stuff/gun/105mm_40_43m`) | speed | 835 -> 448 | the file was the 10.5 cm K 18; real howitzer 448 m/s | rocketmv-20261128 |
| Zrinyi II gun (`set/stuff/gun/105mm_40_43m`) | projectileDamage | 150 -> 78 | the file was the 10.5 cm K 18; real howitzer 448 m/s | rocketmv-20261128 |
| Zrinyi II gun (`set/stuff/gun/105mm_40_43m`) | armour piercing table | damage_215 at20(206) at100(179) at170(156) at215(136) at250(118) -> damage a(78) b(73) c(67) d(62) e(57) | the file was the 10.5 cm K 18; real howitzer 448 m/s | rocketmv-20261128 |
| Zrinyi II gun (`set/stuff/gun/105mm_40_43m`) | apcr | damage a(91) b(77) c(66) d(55) e(46) -> range 140 140, base table | the file was the 10.5 cm K 18; real howitzer 448 m/s | rocketmv-20261128 |
| Zrinyi II gun (`set/stuff/gun/105mm_40_43m`) | heat | damage 110 to 200 m, range 200 200 -> damage 110 to 190 m | the file was the 10.5 cm K 18; real howitzer 448 m/s | rocketmv-20261128 |
| Zrinyi II gun (`set/stuff/gun/105mm_40_43m`) | fg | range 200 200 -> range 190 (base), gravity 10 from the accuracy preset | the file was the 10.5 cm K 18; real howitzer 448 m/s | rocketmv-20261128 |
| Zrinyi II gun (`set/stuff/gun/105mm_40_43m`) | accuracy | accuracy_maximum -> accuracy_grazinghowitzer_high_anti_far | the file was the 10.5 cm K 18; real howitzer 448 m/s | rocketmv-20261128 |

The file was a copy of `105mm_k18` (the 10.5 cm K 18 long gun: speed 835, 206 mm at 20 m). The real 105 mm MAVAG 40/43M is an L/20.5 howitzer at 448 m/s. The vehicle carries only high explosive (26) and HEAT (10) rounds, so the armour piercing rows matter only if another ammo is added. The damage values are those of `105mm_stuh42` [inferred: no source gives the penetration of the Hungarian shells]. The price of the Zrinyi II was not changed and may need a look.

### Dropped

- `set/stuff/reactive/nebel2.weapon`, `set/stuff/reactive/nebel3.weapon`: named only in two commented-out places of `np_sdkfz251_1w.def`, no unit fires them. Copies: undo tag unused-20261128.

Sources:
- 105 mm MAVAG 40/43M 448 m/s: https://en.wikipedia.org/wiki/105_mm_M%C3%81VAG_40/43M
- M8 rocket (Calliope) 270 m/s: https://en.wikipedia.org/wiki/M8_(rocket)
- 28/32 cm Wurfkoerper 145 m/s: https://en.wikipedia.org/wiki/28/32_cm_Nebelwerfer_41
- M-8 rocket 315 m/s: https://ru.wikipedia.org/wiki/%D0%91%D0%9C-8-48
- M-31 rocket 245 m/s: https://en.missilery.info/node/13310
- Bazooka 265 ft/s (81 m/s): https://en.wikipedia.org/wiki/Bazooka
- Raketenwerfer 43 140 m/s: https://en.wikipedia.org/wiki/8.8_cm_Raketenwerfer_43
- Panzerschreck 110 m/s: https://en.wikipedia.org/wiki/Panzerschreck
- Faustpatrone 28 m/s, Panzerfaust 30/60/100 at 30/45/60 m/s: https://en.wikipedia.org/wiki/Panzerfaust
- PIAT 76 m/s: https://en.wikipedia.org/wiki/PIAT
- the other rocket values: notes/robz-weapon-scales-real.tsv, column source

## 0s. Launch below 45 degrees for the units that hit the sky box

Owner decision of 2026-11-28: "launch angle below 45 degrees only for sky box hitting units". The engine removes a shell above 204.8 m of world height; at a 45 degree launch the top of the arc is a quarter of the range whatever the gravity, so these units reach their max range below 45 degrees. No max range was changed. Not loaded in the game. Undo tag: skyfix-20261128. Every changed line is marked `SKYFIX`; revert list: `notes/robz-skyfix-revert.md`; reasons and numbers: `notes/robz-gunaxis.md`, Finding 2b.

| unit (weapon file) | field | old -> new | why | undo tag |
|---|---|---|---|---|
| Long Tom (`set/stuff/gun/155mm_longtom`) | default aim range (first number of `range`); max range stays 760 | 760 -> 1040 | launch angle at max range 45 -> 32.88 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| Long Tom (vet) (`set/stuff/gun/155mm_longtom_vet`) | default aim range (first number of `range`); max range stays 790 | 790 -> 1105 | launch angle at max range 45 -> 32.17 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| 17 cm Kanone 18 (`set/stuff/gun/170mm_kanone_18`) | default aim range (first number of `range`); max range stays 760 | 760 -> 1040 | launch angle at max range 45 -> 32.88 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| m149 and m149_vet (149mm_obice_vet follows) (`set/stuff/gun/149mm_obice`) | default aim range (first number of `range`); max range stays 710 | 710 -> 945 | launch angle at max range 45 -> 33.81 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| Type 89 15 cm (`set/stuff/gun/150mm_type_89`) | default aim range (first number of `range`); max range stays 670 | 670 -> 870 | launch angle at max range 45 -> 34.66 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| M12 GMC (`set/stuff/gun/155mm_m12`) | default aim range (first number of `range`); max range stays 650 | 650 -> 840 | launch angle at max range 45 -> 34.82 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| M12 GMC (vet) (`set/stuff/gun/155mm_m12_vet`) | default aim range (first number of `range`); max range stays 650 | 650 -> 840 | launch angle at max range 45 -> 34.82 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| B-4 203 mm (`set/stuff/gun/203mm_gun`) | default aim range (first number of `range`); max range stays 600 | 600 -> 770 | launch angle at max range 45 -> 35.06 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| BL 4.5 inch (`set/stuff/gun/114mm_bl45`) | default aim range (first number of `range`); max range stays 600 | 600 -> 770 | launch angle at max range 45 -> 35.06 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| BL 7.2 inch (`set/stuff/gun/183mm_bl72`) | default aim range (first number of `range`); max range stays 600 | 600 -> 770 | launch angle at max range 45 -> 35.06 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| ML-20 (np_ml20) (`set/stuff/gun/152mm_ml20`) | default aim range (first number of `range`); max range stays 580 | 580 -> 740 | launch angle at max range 45 -> 35.27 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| M115 203 mm (`set/stuff/gun/203mm_m115`) | default aim range (first number of `range`); max range stays 560 | 560 -> 630 | launch angle at max range 45 -> 40 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| M115 203 mm (vet) (`set/stuff/gun/203mm_m115_vet`) | default aim range (first number of `range`); max range stays 560 | 560 -> 630 | launch angle at max range 45 -> 40 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| 21 cm Moerser 18 (`set/stuff/gun/210mm_mrs18`) | default aim range (first number of `range`); max range stays 560 | 560 -> 630 | launch angle at max range 45 -> 40 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| obice210 and obice14940 (`set/stuff/gun/210mm_gun`) | default aim range (first number of `range`); max range stays 560 | 560 -> 630 | launch angle at max range 45 -> 40 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| 155 mm GPF (`set/stuff/gun/155mm_gpf`) | default aim range (first number of `range`); max range stays 500 | 500 -> 565 | launch angle at max range 45 -> 39.82 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| M114 155 mm (`set/stuff/gun/155mm_m114`) | default aim range (first number of `range`); max range stays 500 | 500 -> 565 | launch angle at max range 45 -> 39.82 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| M114 155 mm (vet) (`set/stuff/gun/155mm_m114_vet`) | default aim range (first number of `range`); max range stays 500 | 500 -> 565 | launch angle at max range 45 -> 39.82 deg, so the worst spread roll stays under the shell ceiling | skyfix-20261128 |
| the same 18 files | per-ammo aim range (`{parameters "<tag>" {aimRange R}}`) | none -> the old aim range | range marks, AI range and damage falloff keep the old value; only the launch angle follows the new default | skyfix-20261128 |
| pak44,jagdtiger,jagdtiger_ger2 (`set/stuff/gun/128mm_pak44_2`) | gravity; max range stays 800 | 8 -> 9.51 | launch angle at max range 24.1 -> 31.13 deg: the largest that keeps the worst spread roll under the shell ceiling (the 45 degree fit would be 10.74) | skyfix-20261128 |
| t90_75m (`set/stuff/gun/75mm_type90_2`) | gravity; max range stays 500 | 10 -> 10.25 | launch angle at max range 38.5 -> 43.39 deg: the largest that keeps the worst spread roll under the shell ceiling (the 45 degree fit would be 10.26) | skyfix-20261128 |

Effect in play [I]: the howitzers fire flatter at every distance (angle x old / new aim range), shells land at 32 to 40 degrees instead of 45 and fly a little faster (Long Tom at 760 m: 193 -> 202 m/s). Max range, reload, spread table and damage are unchanged. pak44 and jagdtiger fire their barrage higher than before (24.1 -> 31.13 degrees at 800 m); the jagdtiger needs more slope for the far end. Design values behind the numbers: ground under the gun up to 40 m plus 5 m of safety (my assumption); five maps have higher ground.

## 0g. Gravity of the direct barrage guns

Owner ruling of 2026-11-28: a gun reaches its max range at 45 degrees, max ranges do not increase, only gravity is adjusted. Not loaded in the game. Undo tag: gravfit-20261128. Each changed file has one added line marked `GRAVFIT`; revert list: `notes/robz-gravfit-revert.md`; reasons: `notes/robz-gunaxis.md`, Finding 5.

| weapon (units) | field | old -> new | why | undo tag |
|---|---|---|---|---|
| 152mm_ml20a_2 (isu152,su152) | gravity | 8 -> 8.21 | max range 580 m is reached at 45 degrees (the 45 degree range was 595.3 m) | gravfit-20261128 |
| 152mm_ml20a_2_vet (isu152_guard) | gravity | 8 -> 8.21 | max range 580 m is reached at 45 degrees (the 45 degree range was 595.3 m) | gravfit-20261128 |
| 90mm_m3_m36_2 (m36,m36b1) | gravity | 10 -> 12.86 | max range 580 m is reached at 45 degrees (the 45 degree range was 746.4 m) | gravfit-20261128 |
| 90mm_m3_m36_2_vet (m36_vet) | gravity | 10 -> 12.86 | max range 580 m is reached at 45 degrees (the 45 degree range was 746.4 m) | gravfit-20261128 |
| 88mm_flak36_2 (np_sdkfz8_flak,flak36a,flak36a_fin) | gravity | 12 -> 15.23 | max range 490 m is reached at 45 degrees (the 45 degree range was 622 m) | gravfit-20261128 |
| 88mm_flak37_2 (sdkfz8) | gravity | 12 -> 15.23 | max range 490 m is reached at 45 degrees (the 45 degree range was 622 m) | gravfit-20261128 |
| 88mm_flak18_2 (flak18a) | gravity | 12 -> 15.23 | max range 490 m is reached at 45 degrees (the 45 degree range was 622 m) | gravfit-20261128 |
| 88mm_flak36_2_vet (flak36a_vet) | gravity | 12 -> 15.23 | max range 490 m is reached at 45 degrees (the 45 degree range was 622 m) | gravfit-20261128 |
| 76mm_m1a2_2 (m18,m4a1_76w,m4a1_76w_eng,m4a2_76w,m4a3e8,m4a3e8_fury) | gravity | 12 -> 15.78 | max range 450 m is reached at 45 degrees (the 45 degree range was 592 m) | gravfit-20261128 |
| 76mm_m7_2 (m10wolverine,m10wolverine_42,m10wolverine_eng) | gravity | 12 -> 15.78 | max range 450 m is reached at 45 degrees (the 45 degree range was 592 m) | gravfit-20261128 |
| 75mm_dt_2_elite (elite_resita) | gravity | 10 -> 11.66 | max range 440 m is reached at 45 degrees (the 45 degree range was 513.3 m) | gravfit-20261128 |
| 75mm_dt_2 (resita) | gravity | 10 -> 11.66 | max range 440 m is reached at 45 degrees (the 45 degree range was 513.3 m) | gravfit-20261128 |
| 76mm_zis3_2 (zis3,zis3_41,zis3_42,su76) | gravity | 10 -> 11.66 | max range 440 m is reached at 45 degrees (the 45 degree range was 513.3 m) | gravfit-20261128 |
| 76mm_zis3_2_vet (zis3_guard,su76_guard) | gravity | 10 -> 11.66 | max range 440 m is reached at 45 degrees (the 45 degree range was 513.3 m) | gravfit-20261128 |
| 122mm_m30s_2 (su122) | gravity | 8 -> 7.54 | max range 390 m is reached at 45 degrees (the 45 degree range was 368 m) | gravfit-20261128 |
| 105mm_m4a3_2 (m4a3_105) | gravity | 6 -> 6.5 | max range 380 m is reached at 45 degrees (the 45 degree range was 412.2 m) | gravfit-20261128 |
| 75mm_m3_2 (m4sherman,m4a1,m4a1_eng,m4a2,m4a3_75,m4a3_zippo,m4a4,m4a4_tulip) | gravity | 6 -> 6.99 | max range 340 m is reached at 45 degrees (the 45 degree range was 396.6 m) | gravfit-20261128 |
| 75mm_m2_2 (m8_howitzer,lvt4,m8) | gravity | 5 -> 5.17 | max range 310 m is reached at 45 degrees (the 45 degree range was 320.6 m) | gravfit-20261128 |
| 75mm_type41_2 (type41_mountaingun) | gravity | 5 -> 7 | max range 300 m is reached at 45 degrees (the 45 degree range was 420.1 m) | gravfit-20261128 |

Effect in play [I]: range, launch speed, spread and damage are unchanged. Shots at the same distance fly a little higher and slower to land; the far end of the range needs a 45 degree launch, so a unit with a lower elevation limit has to stand on a slope (Sherman about 29 degrees, ZiS-3 34). su122 now reaches its full 390 m (was 368 m).

Not fitted to 45 degrees: 128mm_pak44_2 and 75mm_type90_2 (topic 0s: fitted below 45 because of the shell ceiling); 290mm_mortar (spigot mortar fired direct at 80 m, not a barrage gun, not changed).

## 0. Owner rulings of 2026-11-28

Nothing here has been loaded in the game. Undo tags (folders under `robz realism mod 1.31.0.arsenal-undo/`): pricemodel-20261128, modifiers-20261128 (price_model.inc), vetrifles-20261128, vetcycle-20261128, officers-dups-20261128, cardprice-macro-20261128, seq5-20261128, yearfolders-pilot-20261128.

### 0a. Game data (changes what the game does)

| unit, card or weapon | field | old -> new | why | undo tag |
|---|---|---|---|---|
| 5 SS breeds: ss_pzgren_mg, _mg_asst, _pzfst, _pzfst_sa, _stg | veterancy table | ss start 1 -> standard start 1 (no free rank 1) | owner: SS get no default veterancy bonus; higher start ranks kept | vetrifles-20261128 |
| ss_pzgren_sl_asst_pzfst, ss_pzgren_sl_stg | veterancy table | ss start 1 -> elite start 1 | same | vetrifles-20261128 |
| 17 breeds starting at rank 2, 3 or 5 with a bolt-action main weapon (ger gd_pzgren_mg_asst x2; ger2 ost_mgun_asst, ost_rifle_pzfst, ost_rifle_single, ost_fallschirm_sniper; rus_guard guard_sapper_rifle1-5, vehicle_supporter, vehicle_supporter_single; ger_ss dr_pzgren_sl_asst, ss_tk_pzgren_sl_asst, lssah_pzgren_sl_asst, tk_pzgren_sl_asst) | main rifle | base -> _vet (1.40 s -> 1.05 s per shot) | owner: every bolt-action soldier with a weapon skill pip carries the veteran rifle; vehicle supporters keep it (owner) | vetrifles-20261128 |
| 48 breeds with rifle skill 6 or higher (axis_minor 5, eng 4, ger 10, ger_ss 4, jap 19, rus 3, usa 3) | main rifle | base -> _vet | owner: skill 6 or higher also carry veteran rifles; rifle skill decides, level 6 with rifle skill 5 stays regular (owner) | vetcycle-20261128 |
| mauzer_vet, mosin_vet, mauzer_s_vet, mosin_s_vet, m1903a4_vet | bolt tags | base r140 + r105 -> r105 only | one bolt class per veteran rifle | vetcycle-20261128 |
| em3_vet, em2_vet | bolt tags | r100 + r075 -> r075 only | same | vetcycle-20261128 |
| mosin_s_elite | bolt tags | r140 + r084 -> r084 only | same | vetcycle-20261128 |
| svt40_s_vet | recoveryTime | 0.4 (inherited) -> 0.3 | veteran = base x 0.75; semi-auto, flagged to the owner | vetcycle-20261128 |
| type99rifle_vet, type99rifle_bayonet_vet | new weapon | from base, recoveryTime 1.05, tag r105 | veteran rifles for the skill 6 rule | vetcycle-20261128 |
| mosin_fin_vet, type2rifle_vet, type38rifle_vet, type38rifle_bayonet_vet, m1903_vet | new weapon | from base, recoveryTime 2.20 -> 1.65, bolt class r140 (no 1.65 s class exists) | same | vetcycle-20261128 |
| officers(<side>) cards of 1940-43: eng 40-41, ger and ger_ss 40-43, jap 42-43, rus 41-42, usa 42 (12 cards) | cost | 200 -> 0 | owner: they go to 0, as the 1944-45 officers | officers-dups-20261128 |
| soldiers.set, 21 breeds priced twice | price row | first row of each pair removed; score, cp, cw unchanged (the later row already decided) | owner: fix duplicates | officers-dups-20261128 |
| rus smgs..smgsv5 | cost | 120/106/106/96/96 -> 120/106/106/98/98 | owner: 5 buys, discount averaged over the 5, own list per squad (100/88/88/82/82, factor 0.88) | seq5-20261128 |
| rus riflemans..v5 | cost | 142/138/138/124/124 -> 142/125/125/116/116 | same | seq5-20261128 |
| rus riflemans_rifle..v5 | cost | 132/115/115/103/103 -> 132/116/116/108/108 | same | seq5-20261128 |
| rus at_rifles..v5 (v3-v5 new) | cost | 70/42 -> 70/63/63/56/49 | same; no sheet factor, default list 100/90/90/80/70 | seq5-20261128 |
| jap riflemans_t96.._5 and riflemans.._5 (_5 new; _4 was the mortar squad) | cost and content | 163/145/145/100 -> 163/147/147/130/114, every buy = buy 1's squad | same | seq5-20261128 |
| jap type89mortarinf, x2..x5 (x3-x5 new) | cost and content | 40/40 (second buy 2 men) -> 40/20/20/10/10, one man each | same; factor 0.5, list 100/50/50/25/25 | seq5-20261128 |
| jap type89_section (new stand-alone card) | card | the 10-man Type 89 discharger section, cost 100, out of both rifle sequences; uses light_mortar_asst in place of the missing jap_light_mortar_asst | keep the unit buyable | seq5-20261128 |
| mp/ger/grenadier_stg_43 | breed id | -> mp/ger/43/grenadier_stg_43 (row, card, text follow) | year folder pilot | yearfolders-pilot-20261128 |
| mp/ger/jager_rifle | breed id | -> mp/ger/42/jager_rifle and mp/ger/43/jager_rifle, shared body mp/ger/_body/jager_rifle.inc; 9 refs in map 02_usa-carentan point at the 42 copy | year folder pilot, copy form | yearfolders-pilot-20261128 |
| card_price, card_price_bare (units/_macros.inc) + 3 call lines | new macro | pricing inputs inside (mod "price" ...); both exes should skip them [T] | owner: macros for a later engine function and the GUI | cardprice-macro-20261128 |

### 0b. Price model only (price_model.inc, read by no game exe)

| item | field | old -> new | why |
|---|---|---|---|
| Panzerfaust add-on, tiers low / medium / high | MP tables | quartered (low 0.75..2, medium 1..2.5, high 1.25..3.75) | owner: quarter the Panzerfaust cost |
| fg42_rifle, fg42_sc | tier | auto rifle medium -> new auto rifle high (mp 23..51.5 at skill 3..10) | owner: FG 42 is a high tier auto rifle; table confirmed |
| sg44, mkb42, mp43 | tier | carbines high | owner |
| mg42_inf, mg42_inf_250 | tier | MG high | owner |
| 7 new _vet rifles, m1903a4_vet | tier | added to rifles vet / snipers | new items |
| eng, ger, ger_ss, jap, rus, usa oficer | special | added to officer_1000 | owner: 1940-43 officer cards go to 0 |
| elites, elites_para (ger2) | scale | 0.9 -> 0.8 | owner |
| storm_mech_ost (ger2) | scale and add-on | 0.9, Sd.Kfz. 250 add-on 50 (the 251 price) | owner |
| Soviet partisans and twins | scale | 0.88 | sheet; twins take it (owner) |
| infantry sequences | percent of buy 1 | own list per squad from the sheet factor: buy 1 100, buys 2-3 at the factor, buys 4-5 at 1.5 times the discount [I, rule by Claude, owner to confirm] | owner: own list per squad |
| one-man cards | multiplier | radioman 1.15, tank crew 1.15, elite 1.3 (unchanged) | owner |
| score | rule | score = cost except officer cards; no card call has a score argument today | owner |


## 1. Veteran and elite vehicles and cannons

Date 2026-11-19. Undo tag: vetrules-20261119. Commit 243293645.
Why: the owner's rules for veteran and elite units (audit in `notes/robz-vetaudit.md`):

| Class | Reload | Start time | Gears | Turn time | Turret speed | Gun speed | Stealth |
|---|---|---|---|---|---|---|---|
| Artillery vet | x0.60 | - | - | - | - | - | - |
| AT cannon vet | x0.80 | - | - | x0.90 | +0.003 | +0.003 | +10% |
| AT cannon elite | x0.60 | - | - | x0.80 | +0.006 | +0.006 | +20% |
| Vehicle vet | x0.85 | x0.85 | +0.03 | x0.90 | +0.0001 | +0.0002 | - |
| Vehicle elite | x0.70 | x0.75 | +0.06 | x0.80 | +0.0002 | +0.0004 | - |

Stealth is the unit's vision term (lower = harder to see). "Turn time" on cannons is the `loco_*` macro TurnTime.

### 1a. Units (entity defs)

| Unit | Field | Old -> new |
|---|---|---|
| pak38_elite | vision term | vision_cannon_medium_vet -> vision_cannon_medium_elite |
| pak38_elite | TurnTime (loco macro) | 14.4 -> 12.8 (loco_medium_vet -> loco_medium_elite) |
| pak38_elite | turret / gun bone speed | 0.0075 -> 0.0021 / 0.007 -> 0.0016 |
| pak43_vet | weapon | 88mm_pak43_vet (reload 9.35) -> 88mm_pak43_vet_at (reload 8.8) |
| pdr25_vet | weapon gun1_2 | 88mm_oqfmk2_2 (reload 9.5) -> 88mm_oqfmk2_2_vet (reload 5.7, curve gun_medium) |
| elite_resita | vision term | vision_cannon_medium_vet -> vision_cannon_medium_elite |
| elite_resita | weapon gun1_2 (arty mode) | 75mm_dt_2 (reload 7 / 7) -> 75mm_dt_2_elite (reload 4.2 / 4.2, curve gun_heavy) |
| elite_resita | TurnTime (loco macro) | 14.4 -> 12.8 |
| elite_resita | turret / gun bone speed | 0.0066 -> 0.0012 / 0.0066 -> 0.0012 |
| type4_75mm_elite | vision term | vision_cannon_high_vet -> vision_cannon_high_elite |
| type4_75mm_elite | TurnTime (loco macro) | 22.5 -> 20 (loco_big_vet -> loco_big_elite) |
| type4_75mm_elite | turret / gun bone speed | 0.004 -> 0.0026 / 0.0009 -> 0.0011 |
| m26e4_ace | MaxSpeed | 28 -> 26 |
| m26e4_ace | speed Normal / Slow | 28 / 28 -> 26 / 26 |
| m26e4_ace | TurnTime | 22 -> 20.8 |
| m26e4_ace | Gears | 0.18 0.26 0.36 1.0 -> 0.16 0.24 0.31 1.0 |
| m26e4_ace | turret / gun bone speed | 0.0030 -> 0.0027 / 0.0010 -> 0.0009 |
| pz6e_ace | StartTime | 42 -> 45 |
| stug3g_ace | StartTime | 24.5 -> 26.25 |
| stug4g_vet | TurnTime | 16 -> 17.1 |
| pz6e_hun_vet | StartTime | 36 -> 30.6 |
| pz6e_hun_vet | TurnTime | 24 -> 21.6 |
| pz6e_hun_vet | Gears | 0.1 0.2 0.75 -> 0.13 0.23 0.73 |
| pz6e_hun_vet | turret bone speed | 0.0035 (macro turret_speed_medium_low) -> 0.0021 |
| pz6e_hun_vet | gun_rot bone speed | not set -> 0.0102 |
| m12gmc_vet | StartTime / TurnTime | 30 -> 25.5 / 17 -> 15.3 |
| m12gmc_vet | Gears | 0.1 0.2 0.3 -> 0.13 0.23 0.33 |
| m12gmc_vet | two bone speeds | 0.0005 -> 0.0006 and 0.0005 -> 0.0007 |
| m149_vet | StartTime / TurnTime | 30 -> 25.5 / 17 -> 15.3 |
| m149_vet | Gears | 0.1 0.2 0.3 -> 0.13 0.23 0.33 |
| m149_vet | two bone speeds | 0.0005 -> 0.0006 and 0.0005 -> 0.0007 |
| m9053_vet | StartTime / TurnTime | 30 -> 25.5 / 17 -> 15.3 |
| m9053_vet | Gears | 0.1 0.2 0.3 1 -> 0.13 0.23 0.33 1 |
| m9053_vet | turret / gun_rot bone speed | not set in def -> 0.0041 / 0.0022 |
| t34_3_fin_vet | StartTime / TurnTime | 24 -> 20.4 / 16 -> 14.4 |
| t34_3_fin_vet | Gears | 0.1 0.25 0.75 -> 0.13 0.28 0.655 |
| t34_3_fin_vet | two bone speeds | 0.003 -> 0.0007 and 0.01 -> 0.0044 |
| turan2_vet | MaxSpeed | 32 -> 30 |
| turan2_vet | maxSpeedAtMaxTurn | 11 -> 4 |
| turan2_vet | StartTime / TurnTime | 30 -> 38.25 / 18 -> 17.1 |
| turan2_vet | Gears | 0.1 0.25 0.75 -> 0.13 0.23 0.33 1 |
| turan2_vet | turret bone speed | 0.0045 -> 0.0013 |
| turan2_vet | mantlet bone speed | not set -> 0.0092 |
| turan2_vet | speed Normal / Slow | unchanged 10 / 16 (the audit note says 28 / 28; that is wrong) |
| turan3_vet | StartTime / TurnTime | 45 -> 38.25 / 19 -> 17.1 |
| turan3_vet | Gears | 0.1 0.2 0.3 1 -> 0.13 0.23 0.33 1 |
| turan3_vet | turret bone speed | 0.0045 -> 0.0031 |
| turan3_vet | mantlet bone speed | not set -> 0.0092 |

### 1b. Guns (set/stuff/gun)

| Gun (used by) | Field | Old -> new |
|---|---|---|
| 105mm_m2a1_vet (m7_priest) | rechargeTime / recoveryTime | 9.6 / 9.6 -> 7.2 / 7.2 |
| 105mm_stuh42_vet (stuh42) | rechargeTime | 15.4 -> 13.6 |
| 149mm_obice_vet (obice149a) | rechargeTime / recoveryTime | 13.8 / 13.8 (from 149mm_obice) -> 11.73 / 11.73 |
| 155mm_longtom_vet | rechargeTime / recoveryTime | 13.8 / 13.8 -> 12 / 12 |
| 155mm_m114_vet | rechargeTime / recoveryTime | 13.8 / 13.8 -> 12 / 12 |
| 155mm_m12_vet | rechargeTime / recoveryTime | 13.8 / 13.8 -> 12 / 12 |
| 75mm_41m_vet (turan2_vet) | rechargeTime | 5.5 -> 6.8 (slower; x0.85 of the base gun) |
| 75mm_43m_vet (zrinyi1) | rechargeTime | 6.8 -> 5.95 |
| 75mm_dt_elite (elite_resita AT mode) | rechargeTime | 4 -> 3 |
| 76mm_mk4_2elite | rechargeTime | 8.0 -> 5.6 |
| 76mm_mk4_elite | rechargeTime | 9.5 (from 76mm_mk4) -> 6.65 |
| 77mm_hv_elite (comet) | rechargeTime | 8.8 (from 77mm_hv) -> 6.16 |
| 90mm_m90_53_vet | rechargeTime | 9 -> 7.65 |
| 88mm_pak43_vet_at | new gun | from 88mm_pak43_vet, rechargeTime 8.8 |
| 88mm_oqfmk2_2_vet | new gun | from 88mm_oqfmk2_2, rechargeTime 5.7, curve gun_medium |
| 75mm_dt_2_elite | new gun | from 75mm_dt_2, rechargeTime 4.2, recoveryTime 4.2, curve gun_heavy |

### 1c. Shared terms and macros

| Item | Field | Old -> new |
|---|---|---|
| set/vision/vision_presets.inc cannon_03_elite | new term | base 0.96, firing 1.04, visible 0.96, still 0.96 (vet term: 1.08 / 1.17) |
| set/vision/vision_presets.inc cannon_04_elite | new term | base 1.04, firing 1.12, visible 1.04, still 1.04 (vet term: 1.17 / 1.26) |
| set/vision/settings.set | new actor terms | cannon_03_elite = vision_cannon_medium_elite, cannon_04_elite = vision_cannon_high_elite |
| properties/cannon_armor.ext loco_medium_elite | new macro | as loco_medium_vet, TurnTime 14.4 -> 12.8 |
| properties/cannon_armor.ext loco_big_elite | new macro | as loco_big_vet, TurnTime 22.5 -> 20 |

## 2. Sniper rifles

Date 2026-11-19. Undo tag: sniperfix-20261119. Commit 243293645.

| Weapon | Field | Old -> new | Why |
|---|---|---|---|
| mosin_s | recoveryTime (bolt cycle) | 2.8 -> 1.4 | owner rule: cycle time 1.4 s |
| mosin_s | tag | bolt_r280 -> bolt_r140 | follows the cycle time |
| mosin_s_vet | tags | inherits bolt_r140 from mosin_s (own tag bolt_r105, recovery 1.05 unchanged) | side effect of the line above |
| m1903a4_vet | base | `{from "pattern sniper_rifle"}` -> `{from "m1903a4"}` | bug: the vet rifle had the Mosin model, generic ammo, bullet speed 150 and no fire sound |
| m1903a4_vet | kept own values | PrepareTime 2.5, recoveryTime 1.05, range 150 150, tag bolt_r105 | owner vet rule |
| m1903a4_vet | inherited from m1903a4 | springfield_clip 5, bullet speed 855, fireSound rifle/m1903a4_s, rechargeTime 7.5 | follows the base rifle |

## 3. Price model

Dates 2026-11-19. Undo tags: pricecalc-20261119, pricecalc-20261119b, pricecalc-20261119c, pricemodel-20261119, shovel-20261119, shovelall-20261119, mortar60-20261119, pricecalc-20261119d. Commits 990aa6048, 001f235fb, 2566d233a; the last three tags are not committed yet.

The model work itself changed no real price. It changed only two things:
- `set/multiplayer/units/price_model.inc`. No file includes it. The game does not read it.
- `;{price ...}` comment lines next to soldier rows and squad cards. The game ignores comments.

Real data changed through the price work: the kit changes in 3a and the one price in 3b.

Check: the expanded unit sets are identical before and after (57b45f09b -> 990aa6048 and 990aa6048 -> 001f235fb). All 16 non-comment changed lines of 001f235fb are in price_model.inc. For pricecalc-20261119d: `pricecalc check` passed (comments only, a second apply changes nothing).

Hero cards (button hero, paid in SP) no longer get a computed-MP comment line (pricecalc-20261119d). The calculator cannot price them in MP. The model has no `{point_value}` yet, so these cards get no line at all, and 56 old lines were removed from 15 vehicle card files. Once a point value is set, the line will show the SP cost and what it is worth in MP.

Owner rules written into the model:

| Rule | Old -> new |
|---|---|
| Throwables (grenades): CP per tier | 0.05 -> 0.01; MP stays 0.05 |
| fg42_sc | priced as an auto rifle |
| m3_carbine | priced in the special carbine tier |
| Plain `panzerfaust` | = Panzerfaust 100 = pzf high tier |
| 60 mm mortar call-in | MP 20, CP 5 (the CP 5 -> 2 change made earlier on 2026-11-19 is withdrawn: owner, "the CP should be 5 for the 60 radio"; undo tag mortar60-20261119; a fresh seed from the rules file also gives CP 5) |
| `small_shovel` (digs a scrape; not the sandbag kit) | 8 MP -> free, in its own group `scrape_shovel`. Other spades stay 8 MP; sandbag kits stay priced per kit |
| Panzerfaust add-on | full add-on price -> price x chance of carrying it (`{item "x" 0 1 filled}` = 0.25), never more than once |

Effect on computed (not real) prices, example: card sturmgrens_44 302 -> 168 (real cost 134), sturmgrens_44_mech 358 -> 234 (real cost 223).

### 3a. Real kit change found through the price work

Date 2026-11-19. Undo tags: shovel-20261119, shovelall-20261119. Owner rules: a breed carries one small shovel; "All breeds have small".

| Breed | Item | Old -> new | Why |
|---|---|---|---|
| ger/ger_sturmgren_sl_asst | small_shovel | 2 -> 1 | the breed file listed it twice (already so in the original mod) |
| ger/ger_sturmgren_sg44_pzfst | small_shovel | 2 -> 1 | same |
| 800 breeds (list: undo tag shovelall-20261119, same paths) | small_shovel | 0 -> 1 | owner: every breed carries one small shovel |

Small shovel for every breed (shovelall-20261119):
- Scope: the 849 breeds the price calculator prices (870 `soldiers.set` rows; some breeds have two rows). 844 have a breed file in the mod. 44 already carried one shovel and 800 got one. Now all 844 carry exactly one.
- Line added: `{item "small_shovel" 1}`, put right before the `{in_hands N}` line (the last item of the kit). That is one of the places the 44 older ones use. Adding the item last does not move the `in_hands` index. No other line changed.
- Price: none changed. The shovel is free in the model (group `scrape_shovel`, price 0). The calculator gives the same result before and after on all 870 breed rows and 2440 cards (0 differences).
- Skipped, no breed file in the mod or game: eng/eng_elite_tankman, eng/eng_elite_tankcommander, jap/jap_elite_vehicle_supporter, axis_minor/axm_rom_vet_tankman2_single, axis_minor/axm_hun_tankmancommander_single. Their price rows point to files that do not exist (NO_BREED_FILE).
- Not touched: 344 breed files under `set/breed/mp/` that have no price row, none of them with a shovel: axis_minor 4, eng 45, ger 88, ger_ss 67, jap 47, rus 41, rus_guard 2, usa 50. Most are older or unprefixed versions of priced breeds, for example usa/devil_brigade_radio in the squads_42 card. Full list: `notes/robz-shovel-unpriced-breeds.tsv`. There is no breed folder outside `mp/`.
- No animal, dummy or other non-human breed is in the priced set. Officers, radiomen, crews, jap_kamikaze and jap_charger_throwgun got the shovel like everyone else.
- Inventory room: `GiveItems` (game/entity/eHumanBreed.cpp:83) puts each item with `PutWhole` (game/inventory/eInventoryLocation.cpp:277). That uses `FindPlace` with no rearrange, and an item that finds no place is deleted silently. The breed still loads. The mod's `stuff/special/small_shovel` has no `{size}`, so its size is 0x0 (eInventoryBox.cpp:63). It covers no cell, so it never pushes out another item. It still needs one free cell when it is placed (eInventoryBox.cpp:193-225, 585).
- [T] usa/usa_elite_101st_para4 (6x10 box): at the middle counts its kit covers all 60 cells. The shovel then has no free cell and is dropped silently, unless the random `{item "ammo m18recoilless wp" 1 1}` gives 0 rounds (about 1 time in 4). Next fullest kits (worst-case counts, simulated [I]): usa/usa_ranger_recoiless 2 free cells, eng/eng_pioneer_ap_miner 4, ger/ger_ap_miner 5. Items with no `{size}` (kits, mines, dynamite) were counted as 0x0.
- Found on the way, not changed: three kit items have no stuff in the mod or game, so the game gives nothing. axm_fin_sissi_squadleader has `knife_fin`, `small_inf_shovel` and `ammo_box_inf_fin`. axm_bul_mgun_assist has `ammo mauser_rifle mauser`.

### 3b. Real price change: 60 mm mortar call-in

Date 2026-11-19. Undo tag: mortar60-20261119. Owner: "Sheet is accurate". The sheet's Radio row prices the 60 mm call-in at 20 MP.

| What | File:line | Old -> new |
|---|---|---|
| level_93 score (MP). Its only price row is `mp/usa/usa_devil_brigade_radio` (soldiers.set:1854). The breed carries `mortar_60_flaregun`, the only 60 mm call-in | `set/multiplayer/units/soldiers.set:1848` | 75.0 -> 20.0 |
| Model, radio tier "60", cp | `set/multiplayer/units/price_model.inc:65` | 2 -> 5 (withdrawal, see section 3) |

The 75 and the 20 measure the same thing: the soldier row's `{score}`, which is the soldier's MP value. Model MP for the tier was already 20.
Not changed: the real CP of level_93 is still 2.0 (`soldiers.set:1847`), while the model now says 5. The owner's CP 5 was asked for the model only. The cards with this breed keep their own `cost()`: devils_brigade(usa) in usa/squads_43-45.set:62 costs 255.

## 4. Grenade item names

Date 2026-11-19. Undo tag: grenade-names-20261119. Commit 990aa6048.
Why: one naming form ("grenade X") for all grenade items.

| Old item name | New item name | Breeds | Effect |
|---|---|---|---|
| m24x5 | grenade m24x5 | axm_fin_kaukopartio_mgun_assist, axm_fin_kaukopartio_rifle | see "Not determined" |
| oto_mod35 | grenade oto_mod35 | axm_ita_paratrooper_mgun, axm_ita_paratrooper_mgun_assist, axm_ita_paratrooper_rifle, axm_ita_vehicle_supporter | see "Not determined" |
| molotov_coctail | grenade molotov_coctail | axm_fin_kaukopartio_mgun, axm_fin_kaukopartio_mgun_assist, axm_fin_kaukopartio_rifle, jap/ki_sa | see "Not determined" |
| ccm34smoke | ccm34smoke grenade | axm_ita_alpini_smg, axm_ita_bersaglieri_smg, axm_ita_paratrooper_mgun_assist, axm_ita_paratrooper_rifle, axm_ita_paratrooper_smg, axm_ita_paratrooper_squadleader, axm_ita_vehicle_supporter | see "Not determined" |
| 12 more names (word order only, e.g. "hohlladung grenade" -> "grenade hohlladung", "smoke grenade" -> "grenade smoke") | same words | many | none: item tags ignore word order |

Counts and amounts did not change in any breed (expansion check, 12 breeds differ only in these names).

## 5. Soldier breeds: skill, health and kit remap

Dates 2026-11-18 (commit cf7c41bd5) and 2026-11-19 (commit 57b45f09b). Design: `notes/robz-breed-remap-draft.md`.
Undo tags: soldier-remap-20261118, crew-remap-20261118, held-remap-20261118, charge-remap-20261118, charge2-remap-20261118, charge3-remap-20261118, pass7-remap-20261118, pass8-remap-20261118, fixes-20261118b (kit fixes). cleanup-20261118, pass9-20261119 and pass9b-remap-20261119 changed no values.
Why: owner rules. Every MP breed gets its perks from its role and level:
- Skill tables per level for rifle, smg, mgun and pistol.
- Body per level (health, stamina, tank / cannon perks): line troops vs hardy troops. SS and Japan are hardy.
- Rocket launcher skill 1, except rocket carriers and 1944-45 German / Hungarian non-assistants (level minus 1).
- Squad leaders = squad level + 1. Assistants copy the man they assist.
- Crews on a ladder crew_1..4 and support_1..2; crew health by tier (normal / vet / elite = level 3 / 5 / 7).
- Charge troops use the soldier_charge table. kamikaze, jap_kamikaze and ki_at_stick: level 5, speed 1.1.
- Pass 7 (57b45f09b): squads levelled; tankgun skill moved into the crew tables; veterancy table follows level.
- Pass 8 (57b45f09b): kaukopartio flamer split into its own breed; stamina regeneration 100% for all except charge troops (125%); SS Fallschirmjager levels from the owner's sheet.

Totals (expansion of all 1213 MP breeds, 4460f4dfd -> 001f235fb):
- 1159 breeds changed. 1158 in cf7c41bd5, 42 in 57b45f09b, 12 in 990aa6048 (names only, topic 4). 0 in 001f235fb.
- Field changes in cf7c41bd5: rocketlauncher 748, tank 668, melee 614, health 604, pistol 572, cannon 560, mgun 535, smg 449, rifle 431, stamina 367, speed 105, veterancy 89, vehicle 53, inventory 41, tankgun 38, stamina_regeneration 2.
- Field changes in 57b45f09b: stamina_regeneration 36 (125% -> 100%), 5 SS Fallschirmjager breeds (all skills and body), 1 veterancy, 1 new breed.
- Common value moves: speed 1 -> 0.9 (77 breeds); veterancy 24/60/108/168/240 -> 60/132/216/312/420 (82 breeds).
- New breed: axis_minor/axm_fin_kaukopartio_flamer (57b45f09b), with price row level_4 (cp 0.2, score 40); card "flamers" uses it.
- Removed breeds: jap/mgun3_ammo and jap/mgun3_asst (cf7c41bd5, undo fixes-20261118b), with their price rows. No card used them after the riflemans fix (topic 6).

Kit fixes inside the remap commit (undo fixes-20261118b), all checked in the expansion:

| Breed | Item | Old -> new | Why |
|---|---|---|---|
| axm_bul_officer, axm_fin_pio_flamer, axm_fin_pio_mgun, axm_fin_sissi_mgun, axm_fin_sissi_mgun_vision, axm_rom_bazooker | pistol ammo | ammo 9x19 -> ammo walther_mag (same count) | bug: ammo did not fit the pistol |
| axm_rom_bazooker_assist | pistol ammo | none -> ammo walther_mag 16 | bug: pistol had no ammo |
| jap/jap_mg3_asst | rifle | type99rifle + arisaka7-7_clip 200 -> type38rifle + arisaka6-5_clip 200 | bug: the gun it serves (Type 11) fires 6.5 mm |
| axm_ita_alpini_sniper | 9x17 ammo | 160 -> 35 | count fix |
| ger_ss/ss_kosaken_sl, ss_kosaken_sl_asst, ss_kosaken_smg | ammo ppsh41_mag | 142 -> 140 | count fix |
| axm_fin_tankman | ammo ppsh_mag | 142 -> 160 | count fix |
| axm_ita_vehicle_supporter | ammo mab_38a_mag | 128 -> 120 | count fix |
| axm_hun_smg_ppsh | ammo ppsh_mag | 240 -> 213 | count fix |
| axm_bul_smg | ammo mp40_mag | 120 -> 128 | count fix |
| smg_suomi_m31 kit macro: axm_fin_kaukopartio_squadleader, axm_fin_pio_smg, axm_fin_pio_squadleader, axm_fin_sissi_smg, axm_fin_sissi_smg_vision, axm_fin_sissi_squadleader | ammo ppsh_mag | 210 -> 213 | count fix |

### 5a. Every breed, old -> new

One row per breed and commit. Fields: hp health, sta stamina, sreg stamina regeneration, spd speed, tank / veh / can vehicle perks, pis pistol, smg, mg mgun, rif rifle, rl rocket launcher, mel melee, tg tankgun (numbers = lvl_N), vis vision, vet veterancy points lvl_1..lvl_5, inv inventory items removed (-) and added (+). Item names are shown in sorted word order. Breed folder = side.

#### Breeds: axis_minor (115 rows)

| Breed | Date | Changes (old>new) | Undo tag |
|---|---|---|---|
| axm_bul_at_rifle | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 1>3; rl 2>1 | held-remap-20261118 |
| axm_bul_at_rifle_assist | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 2>3; rl 2>1 | soldier-remap-20261118 |
| axm_bul_mgun | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; mel 2>3 | soldier-remap-20261118 |
| axm_bul_mgun_assist | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; mel 2>3 | soldier-remap-20261118 |
| axm_bul_miner_ap | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; mg 1>2; mel 2>4 | soldier-remap-20261118 |
| axm_bul_miner_at | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; mg 1>2; mel 2>4 | soldier-remap-20261118 |
| axm_bul_officer | 2026-11-18 | hp 300%>200%; sta 100%>150%; spd 1>0.9; tank 1>0.85; can 1>0.9; smg 1>5; mg 1>5; rif 1>5; mel 2>5; inv: -9x19 ammo 40, +ammo walther_mag 40 | fixes-20261118b, soldier-remap-20261118 |
| axm_bul_radioman | 2026-11-18 | hp 300%>150%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| axm_bul_rifle | 2026-11-18 | tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| axm_bul_smg | 2026-11-18 | tank 0.8>0.75; can 1>0.8; mg 1>2; rif 1>2; mel 2>3; inv: -ammo mp40_mag 120, +ammo mp40_mag 128 | fixes-20261118b, soldier-remap-20261118 |
| axm_bul_squadleader | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 3>4; mel 2>4 | soldier-remap-20261118 |
| axm_bul_tankcommander | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_bul_tankman | 2026-11-18 | hp 100%>150%; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_bul_vehicle_supporter | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_bul_vehicle_supporter_single | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_fin_at_rifle | 2026-11-18 | tank 0.8>0.75; can 1>0.8; mg 1>2; mel 2>3 | held-remap-20261118 |
| axm_fin_at_rifleassist | 2026-11-18 | tank 0.8>0.75; can 1>0.8; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| axm_fin_elite_sniper | 2026-11-18 | hp 350%>400%; spd 1>0.9; tank 0.85>0.95; can 0.9>1; pis 2>6; smg 2>6; mg 2>6; rl 2>1; mel 4>6 | held-remap-20261118 |
| axm_fin_kaukopartio_flamer | 2026-11-19 | new breed | pass8-remap-20261118 |
| axm_fin_kaukopartio_mgun | 2026-11-19 | inv: -molotov_coctail 1, +grenade molotov_coctail 1 | grenade-names-20261119 |
| axm_fin_kaukopartio_mgun | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.9>0.95; pis 3>5; smg 3>5; rif 4>5; rl 3>1; mel 3>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_fin_kaukopartio_mgun_assist | 2026-11-19 | inv: -m24x5 1, -molotov_coctail 1, +grenade m24x5 1, +grenade molotov_coctail 1 | grenade-names-20261119 |
| axm_fin_kaukopartio_mgun_assist | 2026-11-18 | hp 250%>350%; sta 150%>200%; tank 0.9>0.95; pis 3>5; smg 3>5; rif 6>5; rl 3>1; mel 3>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_fin_kaukopartio_rifle | 2026-11-19 | inv: -m24x5 1, -molotov_coctail 1, +grenade m24x5 1, +grenade molotov_coctail 1 | grenade-names-20261119 |
| axm_fin_kaukopartio_rifle | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.9>0.95; pis 3>5; smg 3>5; mg 3>5; rl 3>1; mel 3>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_fin_kaukopartio_smg | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.9>0.95; pis 3>5; rl 3>1; mel 3>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_fin_kaukopartio_squadleader | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.9>0.95; pis 3>6; mg 5>6; rif 5>6; rl 3>1; mel 3>6; vet 24/60/108/168/240>60/132/216/312/420; inv: -ammo ppsh_mag 210, +ammo ppsh_mag 213 | soldier-remap-20261118 |
| axm_fin_officer | 2026-11-18 | hp 300%>200%; sta 100%>150%; spd 1>0.9; tank 1>0.85; can 1>0.9; smg 1>5; mg 1>5; rif 1>5; mel 2>5 | soldier-remap-20261118 |
| axm_fin_pio_flamer | 2026-11-18 | hp 250%>150%; tank 0.8>0.75; can 1>0.8; pis 2>4; smg 3>4; rif 4>3; mel 2>4; inv: -9x19 ammo 40, +ammo walther_mag 40 | fixes-20261118b, held-remap-20261118, soldier-remap-20261118 |
| axm_fin_pio_mgun | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 1>4; rif 4>3; mel 2>4; inv: -9x19 ammo 40, +ammo walther_mag 40 | fixes-20261118b, soldier-remap-20261118 |
| axm_fin_pio_rifle | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 1>4; smg 1>3; mg 1>2; mel 2>4 | soldier-remap-20261118 |
| axm_fin_pio_rifle_dynamite | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 1>4; smg 1>3; mg 1>2; mel 2>4 | soldier-remap-20261118 |
| axm_fin_pio_smg | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 1>4; mg 1>2; rif 1>3; mel 2>4; inv: -ammo ppsh_mag 210, +ammo ppsh_mag 213 | soldier-remap-20261118 |
| axm_fin_pio_squadleader | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 1>4; mg 1>3; rif 4>3; mel 2>4; inv: -ammo ppsh_mag 210, +ammo ppsh_mag 213 | soldier-remap-20261118 |
| axm_fin_sissi_mgun | 2026-11-18 | hp 200%>400%; sta 100%>200%; tank 0.8>0.95; pis 1>6; smg 5>6; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420; inv: -9x19 ammo 40, +ammo walther_mag 40 | fixes-20261118b, soldier-remap-20261118 |
| axm_fin_sissi_mgun_assist | 2026-11-18 | hp 200%>400%; sta 100%>200%; tank 0.8>0.95; pis 1>6; smg 1>6; rif 7>6; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_fin_sissi_mgun_assist_vision | 2026-11-18 | hp 200%>400%; sta 100%>200%; spd 1.1>0.9; tank 0.8>0.95; pis 1>6; smg 1>6; rif 7>6; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420 | crew-remap-20261118, soldier-remap-20261118 |
| axm_fin_sissi_mgun_vision | 2026-11-18 | hp 200%>400%; sta 100%>200%; spd 1.1>0.9; tank 0.8>0.95; pis 1>6; smg 1>6; rif 3>6; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420; inv: -9x19 ammo 40, +ammo walther_mag 40 | fixes-20261118b, soldier-remap-20261118 |
| axm_fin_sissi_rifle | 2026-11-18 | hp 150%>400%; sta 100%>200%; tank 0.8>0.95; pis 1>6; smg 5>6; mg 5>6; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_fin_sissi_rifle_vision | 2026-11-18 | hp 150%>400%; sta 100%>200%; spd 1.1>0.9; tank 0.8>0.95; pis 1>6; smg 5>6; mg 5>6; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_fin_sissi_smg | 2026-11-18 | hp 150%>400%; sta 100%>200%; tank 0.8>0.95; pis 2>6; mg 5>6; rif 5>6; rl 3>1; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420; inv: -ammo ppsh_mag 210, +ammo ppsh_mag 213 | soldier-remap-20261118 |
| axm_fin_sissi_smg_vision | 2026-11-18 | hp 150%>400%; sta 100%>200%; spd 1.1>0.9; tank 0.8>0.95; pis 2>6; mg 5>6; rif 5>6; rl 3>1; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420; inv: -ammo ppsh_mag 210, +ammo ppsh_mag 213 | soldier-remap-20261118 |
| axm_fin_sissi_squadleader | 2026-11-18 | hp 200%>400%; sta 100%>200%; tank 0.8>0.95; pis 3>6; mg 5>6; rif 5>6; rl 3>1; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420; inv: -ammo ppsh_mag 210, +ammo ppsh_mag 213 | soldier-remap-20261118 |
| axm_fin_sissi_squadleader_vision | 2026-11-18 | hp 200%>400%; sta 100%>200%; spd 1.1>0.9; tank 0.8>0.95; pis 3>6; mg 5>6; rif 5>6; rl 3>1; mel 2>6; vet 24/60/108/168/240>60/132/216/312/420; inv: -ammo ppsh_mag 210, +ammo ppsh_mag 213 | soldier-remap-20261118 |
| axm_fin_sniper | 2026-11-18 | hp 350%>200%; spd 1>0.9; tank 1>0.85; can 1>0.9; pis 2>4; smg 2>3; mg 1>3; mel 2>4 | held-remap-20261118 |
| axm_fin_tank_commander | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_fin_tankman | 2026-11-18 | hp 100%>150%; rl 2>1; inv: -ammo ppsh_mag 142, +ammo ppsh_mag 160 | crew-remap-20261118, fixes-20261118b, held-remap-20261118 |
| axm_fin_vehicle_supporter | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_ger_vehicle_supporter | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_hun_assualt_flamer | 2026-11-18 | hp 200%>150%; sta 200%>100%; tank 1>0.75; can 1>0.8; mg 4>2; rif 4>3; rl 4>3 | held-remap-20261118 |
| axm_hun_assualt_mgun | 2026-11-18 | hp 200%>150%; sta 200%>100%; tank 1>0.75; can 1>0.8; smg 4>3; rif 4>3; rl 4>3 | soldier-remap-20261118 |
| axm_hun_assualt_mgun_assist | 2026-11-18 | hp 200%>150%; sta 200%>100%; tank 1>0.75; can 1>0.8; smg 4>3; rif 4>3; rl 4>1 | soldier-remap-20261118 |
| axm_hun_assualt_pzf | 2026-11-18 | hp 200%>150%; sta 200%>100%; tank 1>0.75; can 1>0.8; mg 4>2; rif 4>3 | soldier-remap-20261118 |
| axm_hun_assualt_rifle | 2026-11-18 | hp 200%>150%; sta 200%>100%; tank 1>0.75; can 1>0.8; smg 4>3; mg 4>2; rl 4>3 | soldier-remap-20261118 |
| axm_hun_assualt_smg | 2026-11-18 | hp 200%>150%; sta 200%>100%; tank 1>0.75; can 1>0.8; mg 4>2; rif 4>3; rl 4>3 | soldier-remap-20261118 |
| axm_hun_assualt_squadleader | 2026-11-18 | hp 350%>200%; sta 200%>150%; tank 1>0.85; can 1>0.9; mg 4>3; rif 4>3 | soldier-remap-20261118 |
| axm_hun_elite_tankcommander | 2026-11-18 | hp 100%>400%; sta 100%>200%; tank 1.15>1.2; veh 1.15>1.2; can 1>1.1; pis 6>5; smg 2>5; mg 1>6; rif 1>3; mel 2>4; tg 8>10 | crew-remap-20261118, held-remap-20261118 |
| axm_hun_elite_tankman | 2026-11-18 | hp 100%>400%; sta 100%>200%; pis 2>5; smg 2>5; mg 1>5; rif 1>3; mel 2>4; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| axm_hun_rifle | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>1 | soldier-remap-20261118 |
| axm_hun_rifle3 | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>1 | soldier-remap-20261118 |
| axm_hun_smg_danuvia | 2026-11-18 | tank 0.8>0.75; can 1>0.8; smg 3>2 | soldier-remap-20261118 |
| axm_hun_smg_ppsh | 2026-11-18 | tank 0.8>0.75; can 1>0.8; inv: -ammo ppsh_mag 240, +ammo ppsh_mag 213 | fixes-20261118b, soldier-remap-20261118 |
| axm_hun_squadleader_smg | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 3>2; rif 3>2; rl 1>2; mel 2>3 | soldier-remap-20261118 |
| axm_hun_tankcommander | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_hun_tankcommander_single | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_hun_tankman | 2026-11-18 | hp 100%>150%; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_hun_tankman_single | 2026-11-18 | hp 100%>150%; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_hun_vehicle_supporter | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_hun_vet_tankcommander | 2026-11-18 | hp 100%>200%; sta 100%>150%; pis 6>5; smg 2>5; mg 4>5; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| axm_hun_vet_tankman | 2026-11-18 | hp 100%>200%; sta 100%>150%; tank 1.15>1.1; veh 1.15>1; can 1>0.95; pis 2>4; smg 2>4; rif 1>3; mel 2>4; tg 8>4 | crew-remap-20261118, held-remap-20261118 |
| axm_ita_alpini_mgun | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 1>4; smg 1>3; mel 2>4 | soldier-remap-20261118 |
| axm_ita_alpini_mgun_assist | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; rif 4>3; mel 2>4 | soldier-remap-20261118 |
| axm_ita_alpini_rifle | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 2>4; smg 1>3; mg 3>2; mel 2>4 | soldier-remap-20261118 |
| axm_ita_alpini_rifle2 | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; mg 3>2; mel 2>4 | soldier-remap-20261118 |
| axm_ita_alpini_smg | 2026-11-19 | inv: -ccm34smoke 1, +ccm34smoke grenade 1 | grenade-names-20261119 |
| axm_ita_alpini_smg | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; mel 2>4 | soldier-remap-20261118 |
| axm_ita_alpini_sniper | 2026-11-18 | hp 350%>150%; sta 150%>100%; spd 1>0.9; tank 1>0.75; can 1>0.8; pis 2>4; smg 2>3; mg 4>2; rif 5>4; mel 2>4; inv: -9x17 ammo 160, +9x17 ammo 35 | crew-remap-20261118, fixes-20261118b, soldier-remap-20261118 |
| axm_ita_alpini_squadleader | 2026-11-18 | sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 3>4; mg 2>3; mel 2>4 | soldier-remap-20261118 |
| axm_ita_bersaglieri_mgun | 2026-11-18 | sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 1>4; smg 4>3; rif 4>3; mel 2>4 | soldier-remap-20261118 |
| axm_ita_bersaglieri_mgun_assist | 2026-11-18 | sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 1>4; rif 5>3; mel 2>4 | soldier-remap-20261118 |
| axm_ita_bersaglieri_rifle | 2026-11-18 | sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 2>4; smg 4>3; mg 4>3; mel 2>4 | soldier-remap-20261118 |
| axm_ita_bersaglieri_rifle2 | 2026-11-18 | sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 2>4; smg 4>3; mg 4>3; mel 2>4 | soldier-remap-20261118 |
| axm_ita_bersaglieri_smg | 2026-11-19 | inv: -ccm34smoke 2, +ccm34smoke grenade 2 | grenade-names-20261119 |
| axm_ita_bersaglieri_smg | 2026-11-18 | sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 2>4; rif 4>3; mel 2>4 | soldier-remap-20261118 |
| axm_ita_paratrooper_mgun | 2026-11-19 | inv: -oto_mod35 1, +grenade oto_mod35 1 | grenade-names-20261119 |
| axm_ita_paratrooper_mgun | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.9>0.95; pis 3>6; smg 3>6; rif 7>6; rl 3>1; mel 3>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_ita_paratrooper_mgun_assist | 2026-11-19 | inv: -ccm34smoke 2, -oto_mod35 2, +ccm34smoke grenade 2, +grenade oto_mod35 2 | grenade-names-20261119 |
| axm_ita_paratrooper_mgun_assist | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.9>0.95; pis 3>6; smg 3>6; rif 7>6; rl 3>1; mel 3>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_ita_paratrooper_rifle | 2026-11-19 | inv: -ccm34smoke 2, -oto_mod35 2, +ccm34smoke grenade 2, +grenade oto_mod35 2 | grenade-names-20261119 |
| axm_ita_paratrooper_rifle | 2026-11-18 | hp 250%>400%; sta 150%>200%; tank 0.9>0.95; pis 3>6; smg 3>6; mg 5>6; rl 3>1; mel 3>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_ita_paratrooper_smg | 2026-11-19 | inv: -ccm34smoke 2, +ccm34smoke grenade 2 | grenade-names-20261119 |
| axm_ita_paratrooper_smg | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.9>0.95; pis 3>6; mg 4>6; rif 5>6; rl 3>1; mel 3>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_ita_paratrooper_squadleader | 2026-11-19 | inv: -ccm34smoke 4, +ccm34smoke grenade 4 | grenade-names-20261119 |
| axm_ita_paratrooper_squadleader | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.9>0.95; pis 3>6; mg 4>6; rif 7>6; rl 3>1; mel 3>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| axm_ita_tankcommander | 2026-11-18 | pis 2>4; smg 2>4; rif 1>3; mel 2>4; tg 6>4 | crew-remap-20261118, held-remap-20261118 |
| axm_ita_tankman | 2026-11-18 | hp 100%>150%; pis 2>4; smg 2>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| axm_ita_vehicle_supporter | 2026-11-19 | inv: -ccm34smoke 1, -oto_mod35 1, +ccm34smoke grenade 1, +grenade oto_mod35 1 | grenade-names-20261119 |
| axm_ita_vehicle_supporter | 2026-11-18 | rl 2>1; inv: -ammo mab_38a_mag 128, +ammo mab_38a_mag 120 | crew-remap-20261118, fixes-20261118b, held-remap-20261118 |
| axm_ita_vettankcommander | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.1>1.15; veh 1>1.15; can 0.95>1; pis 2>5; smg 2>5; mg 4>5; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| axm_ita_vettankman | 2026-11-18 | hp 100%>200%; sta 100%>150%; tank 1>1.1; can 0.9>0.95; pis 2>4; smg 2>4; rif 1>3; mel 2>4; tg 7>4 | crew-remap-20261118, held-remap-20261118 |
| axm_rom_bazooker | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 3>2; mg 1>2; rif 1>3; mel 2>3; inv: -9x19 ammo 40, +ammo walther_mag 40 | fixes-20261118b, soldier-remap-20261118 |
| axm_rom_bazooker_assist | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 3>2; mg 1>2; rif 1>3; rl 3>1; mel 2>3; inv: +ammo walther_mag 16 | fixes-20261118b, soldier-remap-20261118 |
| axm_rom_elite_vehicle_supporter | 2026-11-18 | hp 100%>400%; sta 100%>200%; spd 0.8>0.9; tank 1.15>1; veh 1.15>1; pis 5>3; smg 5>3; rif 5>3; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_rom_mgun | 2026-11-18 | tank 0.8>0.75; can 1>0.8; smg 1>2; rif 3>2; mel 2>3 | soldier-remap-20261118 |
| axm_rom_mgunassist | 2026-11-18 | tank 0.8>0.75; can 1>0.8; smg 1>2; rif 3>2; mel 2>3 | soldier-remap-20261118 |
| axm_rom_minedisposal | 2026-11-18 | tank 1>0.75; can 1>0.8; pis 4>2; mg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| axm_rom_rifle | 2026-11-18 | tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| axm_rom_smg | 2026-11-18 | tank 0.8>0.75; can 1>0.8; mg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| axm_rom_squadleader | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 3>4; rif 4>3; mel 2>4 | soldier-remap-20261118 |
| axm_rom_tankcommander | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_rom_tankman | 2026-11-18 | hp 100%>150%; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_rom_vehicle_supporter | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_rom_vet_tankcommander | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.2>1.15; veh 1.2>1.15; pis 4>5; mg 6>5; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_rom_vet_tankcommander_single | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.2>1.15; veh 1.2>1.15; pis 4>5; mg 6>5; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| axm_rom_vet_tankman | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.2>1.1; veh 1.2>1; can 1>0.95; smg 5>4; mg 6>4; rl 2>1; tg 7>4 | crew-remap-20261118, held-remap-20261118 |

#### Breeds: eng (129 rows)

| Breed | Date | Changes (old>new) | Undo tag |
|---|---|---|---|
| ap_miner | 2026-11-18 | tank 0.8>0.75; can 1>0.8; mel 2>3 | soldier-remap-20261118 |
| at_miner | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| at_rifle | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>1; smg 3>1; mg 2>1; rif 4>2; rl 2>1; mel 3>2 | crew-remap-20261118, soldier-remap-20261118 |
| at_rifle2 | 2026-11-18 | tank 0.8>0.75; can 1>0.8; mg 2>1; rif 3>1; mel 3>2 | soldier-remap-20261118 |
| elite_40 | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; mg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| elite_cpl | 2026-11-18 | hp 350%>400%; sta 150%>200%; tank 0.9>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| elite_tankman | 2026-11-18 | hp 100%>400%; sta 100%>200%; pis 4>5; smg 4>5; rif 2>3; mel 3>4; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| elite_tankman2 | 2026-11-18 | hp 150%>400%; sta 100%>200%; can 1>1.1; pis 4>5; smg 4>5; mg 7>6; rif 2>3; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| elite2 | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| elite2_40 | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| elite3 | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; smg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_anzac_at_rifle | 2026-11-18 | hp 250%>150%; sta 200%>100%; tank 0.9>0.75; can 1>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| eng_anzac_mg | 2026-11-18 | hp 250%>150%; sta 200%>100%; tank 0.9>0.75; can 1>0.8; pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| eng_anzac_mg_assist | 2026-11-18 | hp 250%>150%; sta 200%>100%; tank 0.9>0.75; can 1>0.8; pis 3>4; rif 4>3; rl 3>1; mel 3>4 | crew-remap-20261118, soldier-remap-20261118 |
| eng_anzac_rifle | 2026-11-18 | hp 250%>150%; sta 200%>100%; tank 0.9>0.75; can 1>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| eng_anzac_rifle_grenadier | 2026-11-18 | hp 250%>150%; sta 200%>100%; tank 0.9>0.75; can 1>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| eng_anzac_sl | 2026-11-18 | hp 250%>200%; sta 200%>150%; tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| eng_anzac_smg | 2026-11-18 | hp 250%>150%; sta 200%>100%; tank 0.9>0.75; can 1>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| eng_anzac_smg_thompson | 2026-11-18 | hp 250%>150%; sta 200%>100%; tank 0.9>0.75; can 1>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| eng_ap_miner | 2026-11-18 | tank 0.8>0.75; can 1>0.8; mel 2>3 | soldier-remap-20261118 |
| eng_at_miner | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| eng_at_rifle | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; rl 2>1; mel 3>4 | held-remap-20261118 |
| eng_at_rifle_assist | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; rif 3>4; mel 3>4 | soldier-remap-20261118 |
| eng_bazooker | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 3>4; rif 2>3; mel 3>4 | soldier-remap-20261118 |
| eng_bazooker_assist | 2026-11-18 | tank 0.8>0.75; can 1>0.8; rl 4>1 | soldier-remap-20261118 |
| eng_commando_bren | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; smg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_commando_bren_assist | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; smg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_commando_carbine | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_commando_cpl_smg | 2026-11-18 | hp 350%>400%; sta 150%>200%; tank 0.9>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| eng_commando_silence_carbine | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_commando_silencesmg | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; mg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_commando_sl | 2026-11-18 | hp 350%>400%; sta 150%>200%; tank 0.9>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| eng_commando_smg | 2026-11-18 | sta 150%>200%; tank 0.9>0.95; pis 6>5; mg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_flamer | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | held-remap-20261118 |
| eng_flamer_assist | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| eng_light_mortar | 2026-11-18 | hp 150%>100%; sta 100%>75%; tank 0.8>0.75; can 1>0.8; pis 2>1; smg 2>1; mg 2>1; rif 5>1; mel 4>2 | soldier-remap-20261118 |
| eng_light_mortar_assist | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 2>4; smg 2>3; mg 2>3 | soldier-remap-20261118 |
| eng_mg_assist_canada | 2026-11-18 | tank 0.8>0.75; can 1>0.8; rif 3>2 | soldier-remap-20261118 |
| eng_mg_canada | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| eng_mgun | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; rif 2>3 | soldier-remap-20261118 |
| eng_mgun_assist_scot | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 3>4; rif 5>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| eng_mgun_asst | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; rif 4>3 | soldier-remap-20261118 |
| eng_mgun_scot | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 3>4; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| eng_officer | 2026-11-18 | hp 250%>200%; spd 1>0.9; tank 1>0.85; can 1>0.9; mg 4>5; rif 4>5; rl 3>1; mel 4>5 | soldier-remap-20261118 |
| eng_paratrooper_bren | 2026-11-18 | hp 400%>350%; tank 1>0.95; pis 6>5; smg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_paratrooper_carbine | 2026-11-18 | hp 400%>350%; tank 1>0.95; pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_paratrooper_cpl_smg | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| eng_paratrooper_lightmortar | 2026-11-18 | hp 400%>350%; tank 1>0.95; pis 6>5; mg 6>5; rif 6>5; mel 6>5 | soldier-remap-20261118 |
| eng_paratrooper_sic | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| eng_paratrooper_smg | 2026-11-18 | hp 400%>350%; tank 1>0.95; pis 6>5; mg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| eng_paratroopr_em2 | 2026-11-18 | hp 400%>350%; tank 1>0.95; pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | held-remap-20261118 |
| eng_pioneer_1trench | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; rl 2>1 | soldier-remap-20261118 |
| eng_pioneer_3trench | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; rl 2>1 | soldier-remap-20261118 |
| eng_pioneer_ap_miner | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; rl 2>1 | soldier-remap-20261118 |
| eng_pioneer_at | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3 | soldier-remap-20261118 |
| eng_pioneer_at_miner | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; rl 2>1 | soldier-remap-20261118 |
| eng_pioneer_flamer | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>4; rif 4>3; rl 2>1 | held-remap-20261118 |
| eng_pioneer_mg | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; rl 2>1 | soldier-remap-20261118 |
| eng_pioneer_minedisposal | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3; rl 2>1 | soldier-remap-20261118 |
| eng_pioneer_sl | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 3>4; rif 4>5; rl 3>1 | soldier-remap-20261118 |
| eng_radioman_airstrike | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| eng_rifle_grenadier | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3 | soldier-remap-20261118 |
| eng_rifle_piat | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3 | soldier-remap-20261118 |
| eng_rifle_scot | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 3>4; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| eng_rifleman | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3 | soldier-remap-20261118 |
| eng_rifleman_canada | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| eng_rifleman_smoke | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; smg 2>3 | soldier-remap-20261118 |
| eng_saper | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| eng_saper2 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| eng_sas_2ic | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| eng_sas_at_rifle | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| eng_sas_bran_assist | 2026-11-18 | tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| eng_sas_bren2 | 2026-11-18 | tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| eng_sas_bren2_assist | 2026-11-18 | tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| eng_sas_cpl | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| eng_sas_piat | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| eng_sas_piat_assist | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| eng_sas_rifle1 | 2026-11-18 | tank 1>0.95; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| eng_smg | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; rif 2>3; mel 3>4 | soldier-remap-20261118 |
| eng_smg_wp | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 2>4; rif 2>3; mel 3>4 | soldier-remap-20261118 |
| eng_sniper | 2026-11-18 | sta 150%>200%; spd 1>0.9; tank 1>0.95; pis 3>5; smg 3>5; mg 3>5; rl 2>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| eng_squadleader | 2026-11-18 | sta 100%>150%; tank 0.8>0.85; can 1>0.9; rif 4>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| eng_squadleader_asst | 2026-11-18 | sta 100%>150%; tank 0.8>0.85; can 1>0.9; smg 4>5; rif 5>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| eng_squadleader_can | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 3>4; smg 4>3; rif 3>4; rl 2>1 | soldier-remap-20261118 |
| eng_squadleader_scot | 2026-11-18 | hp 200%>350%; sta 100%>200%; tank 0.8>0.95; mg 4>5; rif 5>6; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| eng_squadleader2 | 2026-11-18 | sta 100%>150%; tank 0.8>0.85; can 1>0.9; rif 4>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| eng_tankman_single | 2026-11-18 | hp 100%>150%; can 1>0.9; pis 3>4; smg 3>4; rif 2>3; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| eng_tankman2_single | 2026-11-18 | hp 100%>150%; tank 1>1.1; can 1>0.95; pis 3>4; smg 3>4; mg 2>4; rif 2>3; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| eng_vet_tankman2_single | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.2>1.15; veh 1.2>1.15; can 1.1>1; pis 3>5; smg 3>5; mg 4>5; rif 2>3; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| flamer | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | held-remap-20261118 |
| flamer2 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| mgun_40 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| mgun_scot | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 3>4; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| mgun2 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| oficer | 2026-11-18 | hp 250%>200%; spd 1>0.9; tank 1>0.85; can 1>0.9; mg 4>5; rif 4>5; rl 3>1; mel 4>5 | soldier-remap-20261118 |
| para | 2026-11-18 | hp 400%>350%; tank 1>0.95; pis 6>5; mg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| para_2ic | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| para_cpl | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| para_mortar | 2026-11-18 | hp 400%>350%; tank 1>0.95; pis 6>5; mg 6>5; rif 6>5; mel 6>5 | soldier-remap-20261118 |
| para2 | 2026-11-18 | hp 400%>350%; tank 1>0.95; pis 6>5; smg 6>5; rif 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| para4 | 2026-11-18 | hp 400%>350%; tank 1>0.95; pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| rifle_40 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| rifle_scot | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.8>0.85; can 1>0.9; pis 3>4; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| rifle2_40 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| rifle3 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| saper | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| saper2 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| saper3 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| smg_40 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| smg2_40 | 2026-11-18 | tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| sniper | 2026-11-18 | sta 150%>200%; spd 1>0.9; tank 1>0.95; pis 3>5; smg 3>5; mg 3>5; rl 2>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| squadleader_40 | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 3>4; smg 4>3; rif 3>4; rl 2>1 | soldier-remap-20261118 |
| squadleader_can | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 3>4; smg 4>3; rif 3>4; rl 2>1 | soldier-remap-20261118 |
| squadleader_scot | 2026-11-18 | hp 200%>350%; sta 100%>200%; tank 0.8>0.95; mg 4>5; rif 5>6; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| squadleader2_40 | 2026-11-18 | hp 200%>150%; tank 0.8>0.75; can 1>0.8; pis 3>4; mg 3>2; rl 2>1 | soldier-remap-20261118 |
| sturmovik | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| sturmovik_cpl | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| sturmovik2 | 2026-11-18 | tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| sturmovik3 | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| sturmovik4 | 2026-11-18 | tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| sturmovik6 | 2026-11-18 | tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| sturmovik6b | 2026-11-18 | tank 1>0.95; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6; inv: -grenade n77_smoke 0.5 1, +grenade n77_smoke 0.5 0.5 | soldier-remap-20261118 |
| tankman | 2026-11-18 | hp 100%>150%; can 0.8>0.9; pis 3>4; smg 3>4; rif 2>3; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| tankman2 | 2026-11-18 | tank 1>1.1; can 0.8>0.95; pis 3>4; smg 3>4; mg 3>4; rif 2>3; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter | 2026-11-18 | tank 1>0.85; pis 3>2 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter_40 | 2026-11-18 | tank 1>0.85; pis 3>2; mg 3>4; mel 3>4; tg 3>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter_single | 2026-11-18 | tank 1>0.85; pis 3>2 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1>1.1; can 0.8>0.95; pis 3>4; smg 3>4; mg 3>4; rif 2>3; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman2 | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.2>1.15; veh 1.2>1.15; can 1.1>1; pis 3>5; smg 3>5; mg 4>5; rif 2>3; mel 3>4 | crew-remap-20261118, held-remap-20261118 |

#### Breeds: ger (226 rows)

| Breed | Date | Changes (old>new) | Undo tag |
|---|---|---|---|
| ap_miner | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| at_miner | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| at_rifle | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 1>3; rl 2>1 | held-remap-20261118 |
| at_rifle2 | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>5; mg 2>3; rif 5>3; rl 2>1 | soldier-remap-20261118 |
| bazooker | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rif 4>5 | soldier-remap-20261118 |
| bazooker2 | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rif 4>5; rl 5>1 | soldier-remap-20261118 |
| elite_tankman | 2026-11-18 | hp 100%>400%; sta 100%>200%; rl 2>1; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| elite_tankman2 | 2026-11-18 | hp 150%>400%; sta 100%>200%; can 1>1.1; pis 4>5; mg 7>6; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| elite_vehicle_supporter | 2026-11-18 | hp 100%>400%; sta 100%>200%; spd 0.8>0.9; tank 1.15>1; veh 1.15>1; pis 5>3; smg 5>3; rif 5>3; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| fallschirm_fg_42 | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_fg_43 | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_grenadier | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_mg | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_mg_39 | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_mg_asst | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_mg_asst_39 | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_rifle | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_rifle_39 | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_sa | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_sa_41 | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_sl_40 | 2026-11-18 | pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_sl_asst_fg_42 | 2026-11-18 | pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_sl_asst_fg_43 | 2026-11-18 | pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_sl_asst_smg | 2026-11-18 | pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| fallschirm_sniper | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | held-remap-20261118 |
| flamer | 2026-11-18 | rl 2>1 | held-remap-20261118 |
| flamer2 | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| fusilier_mg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; pis 5>4; rif 4>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| fusilier_mg_39 | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; pis 5>4; rif 4>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| fusilier_mg_asst | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| fusilier_rifle | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| fusilier_sa | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| fusilier_sa_41 | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| fusilier_sl | 2026-11-18 | hp 200%>350%; sta 100%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| fusilier_sl_asst | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; smg 4>6; mg 4>5; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| fusilier_smg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| gd_pzgren_mg | 2026-11-18 | rif 5>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| gd_pzgren_mg_asst | 2026-11-18 | rif 5>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| gd_pzgren_rifle | 2026-11-18 | rl 4>1; mel 5>4 | soldier-remap-20261118 |
| gd_pzgren_sa | 2026-11-18 | rl 4>1; mel 5>4 | soldier-remap-20261118 |
| gd_pzgren_sa_scope | 2026-11-18 | rl 4>1; mel 5>4 | soldier-remap-20261118 |
| gd_pzgren_sl_asst | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 3>6; mg 3>5; rl 4>1 | soldier-remap-20261118 |
| gd_pzgren_sl_smg | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 4>1 | soldier-remap-20261118 |
| gebirgsjager_mg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| gebirgsjager_mg | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| gebirgsjager_mg_41 | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| gebirgsjager_mg_41 | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| gebirgsjager_mg_asst | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| gebirgsjager_mg_asst | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| gebirgsjager_rifle | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| gebirgsjager_rifle | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| gebirgsjager_sa | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| gebirgsjager_sa | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| gebirgsjager_sa_41 | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| gebirgsjager_sa_41 | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| gebirgsjager_sl_asst_smg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| gebirgsjager_sl_asst_smg | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| gebirgsjager_sl_smg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| gebirgsjager_sl_smg | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| gebirgsjager_smg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| gebirgsjager_smg | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| ger_ap_miner | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ger_at_miner | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ger_at_rifle | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 1>3; rl 2>4 | held-remap-20261118 |
| ger_at_rifleassist | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 2>3; rl 2>1 | soldier-remap-20261118 |
| ger_elite_tankman | 2026-11-18 | hp 100%>400%; sta 100%>200%; rl 2>1; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| ger_elite_tankman2 | 2026-11-18 | hp 150%>400%; sta 100%>200%; can 1>1.1; pis 4>5; mg 7>6; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| ger_fallschirm_fg_43 | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_grenadier | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_mg | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_mg_39 | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_mg_asst | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_mg_asst_39 | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_pzfst_stg | 2026-11-18 | pis 7>6; mg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_rifle | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_sl | 2026-11-18 | pis 7>6; mg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_sl_asst_fg_44 | 2026-11-18 | pis 7>6; mg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_fallschirm_sniper | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>6; mel 7>6 | held-remap-20261118 |
| ger_flamer | 2026-11-18 | rl 2>1 | held-remap-20261118 |
| ger_flamerassist | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| ger_fusilier_mg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; pis 5>4; rif 4>3; rl 2>4; mel 5>4 | soldier-remap-20261118 |
| ger_fusilier_mg_asst | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| ger_fusilier_pzfst | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; mel 5>4 | soldier-remap-20261118 |
| ger_fusilier_pzfst_sa | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>5; mel 5>4 | soldier-remap-20261118 |
| ger_fusilier_sa | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>4; mel 5>4 | soldier-remap-20261118 |
| ger_fusilier_sl | 2026-11-18 | hp 200%>350%; sta 100%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rl 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ger_fusilier_sl_asst | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; smg 4>6; mg 4>5; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ger_fusilier_stg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>4; mel 5>4 | soldier-remap-20261118 |
| ger_gd_pzgren_mg | 2026-11-18 | rif 5>3; mel 5>4 | soldier-remap-20261118 |
| ger_gd_pzgren_mg_asst | 2026-11-18 | rif 5>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| ger_gd_pzgren_pzfst_sa | 2026-11-18 | mel 5>4 | soldier-remap-20261118 |
| ger_gd_pzgren_pzfst_stg | 2026-11-18 | mel 5>4 | soldier-remap-20261118 |
| ger_gd_pzgren_sa_scope | 2026-11-18 | mel 5>4 | soldier-remap-20261118 |
| ger_gd_pzgren_sl_asst_stg | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 5>6 | soldier-remap-20261118 |
| ger_gd_pzgren_sl_stg | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 4>5 | soldier-remap-20261118 |
| ger_gebirgsjager_mg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ger_gebirgsjager_mg | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; smg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_gebirgsjager_mg_asst | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ger_gebirgsjager_mg_asst | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| ger_gebirgsjager_pzfst_sa | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ger_gebirgsjager_pzfst_sa | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; smg 7>6; mg 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_gebirgsjager_sl_asst_stg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ger_gebirgsjager_sl_asst_stg | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| ger_gebirgsjager_sl_stg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ger_gebirgsjager_sl_stg | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; mg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_gebirgsjager_smg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ger_gebirgsjager_smg | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; mg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_gebirgsjager_stg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ger_gebirgsjager_stg | 2026-11-18 | sta 225%>200%; spd 1>0.9; pis 7>6; mg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ger_grenadier_mg | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ger_grenadier_mg_39 | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ger_grenadier_mg_asst | 2026-11-18 | rif 4>3; rl 2>1 | soldier-remap-20261118 |
| ger_grenadier_ober_44 | 2026-11-18 | sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; pis 5>4; smg 4>3; mg 4>3; rl 3>5; mel 5>4 | soldier-remap-20261118 |
| ger_grenadier_rifle_44 | 2026-11-18 | rl 2>4 | soldier-remap-20261118 |
| ger_grenadier_rifle_grenadier | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ger_grenadier_sa_44 | 2026-11-18 | rl 2>4 | soldier-remap-20261118 |
| ger_grenadier_smg | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ger_grenadier_stg | 2026-11-18 | rl 2>4 | soldier-remap-20261118 |
| ger_jager_mg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; pis 5>4; rif 4>3; rl 2>4; mel 5>4 | soldier-remap-20261118 |
| ger_jager_mg_asst | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| ger_jager_pzfst | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; mel 5>4 | soldier-remap-20261118 |
| ger_jager_sa | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>4; mel 5>4 | soldier-remap-20261118 |
| ger_jager_sl_stg | 2026-11-18 | hp 200%>350%; sta 100%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rl 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ger_jager_sl_stg_asst | 2026-11-18 | hp 200%>350%; sta 100%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ger_jager_smg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>4; mel 5>4 | soldier-remap-20261118 |
| ger_jager_stg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>4; mel 5>4 | soldier-remap-20261118 |
| ger_light_mortar | 2026-11-18 | pis 4>1; smg 3>1; mg 2>1; rif 5>2; mel 4>2 | soldier-remap-20261118 |
| ger_light_mortar_assist | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 2>1 | soldier-remap-20261118 |
| ger_officer | 2026-11-18 | hp 250%>200%; sta 100%>150%; spd 1>0.9; rl 5>4 | soldier-remap-20261118 |
| ger_panzerfaust | 2026-11-18 | rl 5>4 | soldier-remap-20261118 |
| ger_panzerschreck | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rif 4>5 | soldier-remap-20261118 |
| ger_panzerschreckassist | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rif 4>5; rl 5>1 | soldier-remap-20261118 |
| ger_pzgren_g43 | 2026-11-18 | pis 5>4; smg 4>3; mg 4>3; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_g43_2 | 2026-11-18 | pis 5>4; smg 4>3; mg 4>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_mg34 | 2026-11-18 | pis 5>4; smg 4>3; rif 4>3; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_mg34assist | 2026-11-18 | pis 5>4; smg 4>3; rif 4>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_mg42 | 2026-11-18 | pis 5>4; smg 4>3; rif 4>3; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_mg42assist | 2026-11-18 | pis 5>4; smg 4>3; rif 5>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_mp40 | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rif 4>5; rl 6>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ger_pzgren_panzerfaust | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 5>4; smg 5>3; mg 4>2; rl 5>4; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_panzershreck | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; mg 4>5; rif 4>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ger_pzgren_pio_flamer | 2026-11-18 | rl 2>3 | held-remap-20261118 |
| ger_pzgren_pio_mg | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ger_pzgren_pio_mg_asst | 2026-11-18 | rif 4>3; rl 2>1 | soldier-remap-20261118 |
| ger_pzgren_pio_sl | 2026-11-18 | sta 100%>150%; rif 4>3; rl 2>4; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_pio2 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; rl 2>3 | soldier-remap-20261118 |
| ger_pzgren_pio3 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; rl 2>3 | soldier-remap-20261118 |
| ger_pzgren_rifle | 2026-11-18 | pis 5>4; smg 4>3; mg 4>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_sl | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rif 4>5; rl 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ger_pzgren_smg_panzerfaust | 2026-11-18 | pis 5>4; smg 4>5; mg 4>3; rif 5>3; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren_stg_panzerfaust | 2026-11-18 | pis 5>4; mg 4>3; rif 4>3; mel 5>4 | soldier-remap-20261118 |
| ger_pzgren2ic | 2026-11-18 | pis 5>4; smg 4>3; mg 4>3; mel 5>4 | soldier-remap-20261118 |
| ger_radioman_mortar | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ger_saper | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; rl 2>3 | soldier-remap-20261118 |
| ger_sniper_g43 | 2026-11-18 | sta 150%>200%; spd 1>0.9; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>5; mg 2>5; rl 2>5; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ger_sniper_mauzer | 2026-11-18 | sta 150%>200%; spd 1>0.9; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>5; mg 2>5; rl 2>5; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| ger_sniper_vet | 2026-11-18 | hp 350%>400%; spd 1>0.9; tank 0.85>0.95; can 0.9>1; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| ger_squadleader_mp40 | 2026-11-18 | sta 100%>150%; pis 5>4; rif 4>3; rl 2>4; mel 5>4 | soldier-remap-20261118 |
| ger_squadleader_sg44 | 2026-11-18 | sta 100%>150%; pis 5>4; rif 4>3; rl 2>4; mel 5>4 | soldier-remap-20261118 |
| ger_sturmgren_sg44 | 2026-11-18 | rl 2>4 | soldier-remap-20261118 |
| ger_sturmgren_sl_asst | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 2>5 | soldier-remap-20261118 |
| ger_support | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| ger_tankman_single | 2026-11-18 | hp 100%>150%; tank 1.1>1; veh 1.1>1; can 1.05>0.9; pis 5>4; mg 3>2; mel 5>4 | crew-remap-20261118, held-remap-20261118 |
| ger_tankman2_single | 2026-11-18 | tank 1.15>1.1; veh 1.15>1; can 1.1>0.95; pis 5>4; smg 5>4; mg 5>4; mel 5>4 | crew-remap-20261118, held-remap-20261118 |
| ger_vehicle_supporter | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| ger_vehicle_supporter_single | 2026-11-18 | veh 1.05>1; can 1.05>1; pis 3>2; smg 3>2; mg 5>4; rif 3>2; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| ger_vet_tankman2_single | 2026-11-18 | hp 150%>200%; sta 100%>150%; can 1.1>1; mg 6>5; mel 5>4 | crew-remap-20261118, held-remap-20261118 |
| ger_volksgren_grenadier | 2026-11-18 | hp 100%>150%; sta 75%>100%; rl 2>1 | soldier-remap-20261118 |
| ger_volksgren_mg | 2026-11-18 | hp 100%>150%; sta 75%>100%; rl 2>1 | soldier-remap-20261118 |
| ger_volksgren_mg_asst | 2026-11-18 | hp 100%>150%; sta 75%>100%; pis 1>2; rif 2>1 | soldier-remap-20261118 |
| ger_volksgren_mg_asst2 | 2026-11-18 | hp 100%>150%; sta 75%>100%; pis 1>2; smg 2>1 | soldier-remap-20261118 |
| ger_volksgren_mg_asst3 | 2026-11-18 | hp 100%>150%; sta 75%>100%; pis 1>2; rif 2>1 | soldier-remap-20261118 |
| ger_volksgren_pzfst | 2026-11-18 | hp 100%>150%; sta 75%>100% | soldier-remap-20261118 |
| ger_volksgren_pzfst2 | 2026-11-18 | hp 100%>150%; sta 75%>100%; pis 1>2 | soldier-remap-20261118 |
| ger_volksgren_rifle | 2026-11-18 | hp 100%>150%; sta 75%>100% | soldier-remap-20261118 |
| ger_volksgren_sa | 2026-11-18 | hp 100%>150%; sta 75%>100%; rl 1>2 | soldier-remap-20261118 |
| ger_volksgren_sl_asst | 2026-11-18 | hp 100%>150%; sta 75%>100%; pis 1>2; mg 1>2; rl 1>3 | soldier-remap-20261118 |
| ger_volksgren_sl_smg | 2026-11-18 | hp 100%>150%; sta 75%>100%; pis 1>2; mg 1>2; rl 1>2 | soldier-remap-20261118 |
| ger_volksgren_sl_stg | 2026-11-18 | hp 100%>150%; sta 75%>100%; pis 1>2; mg 1>2; rl 1>2 | soldier-remap-20261118 |
| ger_volksgren_smg | 2026-11-18 | hp 100%>150%; sta 75%>100%; pis 1>2; rl 1>2 | soldier-remap-20261118 |
| ger_volksgren_stg44 | 2026-11-18 | hp 100%>150%; sta 75%>100%; pis 1>2; rl 1>2 | soldier-remap-20261118 |
| ger_volkssturm_rifle_faustpatrone | 2026-11-18 | spd 0.8>0.9; veh 0.8>1; rl 2>1 | soldier-remap-20261118 |
| ger_volkssturm_rifle_panzerfaust | 2026-11-18 | spd 0.8>0.9; veh 0.8>1; rl 2>1 | soldier-remap-20261118 |
| ger_volkssturm_smg_faustpatrone | 2026-11-18 | spd 0.8>0.9; veh 0.8>1; rl 2>1 | soldier-remap-20261118 |
| ger_volkssturm_smg_panzerfaust | 2026-11-18 | spd 0.8>0.9; veh 0.8>1; rl 2>1 | soldier-remap-20261118 |
| grenadier_mg | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| grenadier_mg_39 | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| grenadier_mg_asst | 2026-11-18 | rif 4>3; rl 2>1 | soldier-remap-20261118 |
| grenadier_ober | 2026-11-18 | sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; pis 5>4; smg 4>3; mg 4>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| grenadier_rifle | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| grenadier_rifle_grenadier | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| grenadier_sa | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| grenadier_sa_41 | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| grenadier_smg | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| grenadier_stg_42 | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| grenadier_stg_43 | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| jager_mg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; pis 5>4; rif 4>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| jager_mg_asst | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| jager_rifle | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| jager_sa | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| jager_sa_41 | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| jager_sl_smg | 2026-11-18 | hp 200%>350%; sta 100%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| jager_sl_smg_asst | 2026-11-18 | hp 200%>350%; sta 100%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| jager_smg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| oficer | 2026-11-18 | hp 250%>200%; sta 100%>150%; spd 1>0.9; rl 5>1 | soldier-remap-20261118 |
| radioman_mortar | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| saper | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; rl 2>1 | soldier-remap-20261118 |
| sniper | 2026-11-18 | sta 150%>200%; spd 1>0.9; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>5; mg 2>5; rl 2>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| sniper3 | 2026-11-18 | sta 150%>200%; spd 1>0.9; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>5; mg 2>5; rl 2>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| squadleader | 2026-11-18 | sta 100%>150%; pis 5>4; rif 4>3; rl 2>1; mel 5>4 | soldier-remap-20261118 |
| sturmovik_sl_40 | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rif 4>5; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| sturmovik_sl_asst | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; smg 4>6; mg 4>5; rl 4>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| sturmovik2 | 2026-11-18 | pis 5>4; smg 4>3; mg 4>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| sturmovik2_41 | 2026-11-18 | pis 5>4; smg 4>3; mg 4>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| sturmovik4 | 2026-11-18 | pis 5>4; smg 4>3; mg 4>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| sturmovik5 | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; mg 4>5; rif 4>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| sturmovik5b | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rif 4>5; rl 6>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| sturmovik6 | 2026-11-18 | pis 5>4; smg 4>3; rif 4>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| sturmovik6_39 | 2026-11-18 | pis 5>4; smg 4>3; rif 4>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| sturmovik6b | 2026-11-18 | pis 5>4; smg 4>3; mg 5>3; rl 4>1; mel 5>4 | soldier-remap-20261118 |
| tankman | 2026-11-18 | hp 100%>150%; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| tankman2 | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter | 2026-11-18 | rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman | 2026-11-18 | hp 100%>200%; sta 100%>150%; tank 1.15>1.1; veh 1.15>1; can 1>0.95; pis 5>4; smg 5>4; rl 2>1; tg 5>4 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman2 | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.2>1.15; veh 1.2>1.15; pis 4>5; mg 6>5; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| vet_vehicle_supporter | 2026-11-18 | hp 150%>200%; sta 100%>150%; mg 6>5; rif 4>3; rl 2>1; tg 6>8 | crew-remap-20261118, held-remap-20261118 |

#### Breeds: ger2 (82 rows)

| Breed | Date | Changes (old>new) | Undo tag |
|---|---|---|---|
| ost_ap_miner | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ost_at_miner | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ost_at_rifle | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 1>3; rl 2>4 | held-remap-20261118 |
| ost_at_rifle_ptrd | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 1>3; rl 2>4 | held-remap-20261118 |
| ost_at_rifleassist | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 2>3; rl 2>1 | soldier-remap-20261118 |
| ost_elite_tankman | 2026-11-18 | hp 100%>400%; sta 100%>200%; rl 2>1; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| ost_elite_tankman2 | 2026-11-18 | hp 150%>400%; sta 100%>200%; can 1>1.1; pis 4>5; mg 7>6; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| ost_fallschirm_grenadier | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_fallschirm_mg | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_fallschirm_mg_asst | 2026-11-18 | pis 7>6; smg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_fallschirm_pzfst_fg | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_fallschirm_sl | 2026-11-18 | pis 7>6; mg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_fallschirm_sl_asst_fg_44 | 2026-11-18 | pis 7>6; mg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_fallschirm_sniper | 2026-11-18 | pis 7>6; smg 7>6; mg 7>6; rl 7>6; mel 7>6 | held-remap-20261118 |
| ost_flamer | 2026-11-18 | rl 2>3 | held-remap-20261118 |
| ost_flamerassist | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| ost_jager_mg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; pis 5>4; rif 4>3; rl 2>4; mel 5>4; vet -1/0/84/180/288>-1/0/48/120/192 | soldier-remap-20261118 |
| ost_jager_mg_asst | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 2>1; mel 5>4; vet -1/0/84/180/288>-1/0/48/120/192 | soldier-remap-20261118 |
| ost_jager_pzfst | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; mel 5>4; vet -1/0/84/180/288>-1/0/48/120/192 | soldier-remap-20261118 |
| ost_jager_sa | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>5; mel 5>4; vet -1/0/84/180/288>-1/0/48/120/192 | soldier-remap-20261118 |
| ost_jager_sl_stg | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rl 4>5 | soldier-remap-20261118 |
| ost_jager_sl_stg_asst | 2026-11-18 | hp 200%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; smg 5>6; mg 4>5; rl 4>6 | soldier-remap-20261118 |
| ost_jager_smg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>5; mel 5>4; vet -1/0/84/180/288>-1/0/48/120/192 | soldier-remap-20261118 |
| ost_jager_stg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 3>5; mel 5>4; vet -1/0/84/180/288>-1/0/48/120/192 | soldier-remap-20261118 |
| ost_light_mortar | 2026-11-18 | pis 4>1; smg 3>1; mg 2>1; rif 5>2; mel 4>2 | soldier-remap-20261118 |
| ost_light_mortar_assist | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 2>1 | soldier-remap-20261118 |
| ost_mgun | 2026-11-18 | rl 2>3 | soldier-remap-20261118 |
| ost_mgun_asst | 2026-11-18 | rif 4>3; rl 2>1 | soldier-remap-20261118 |
| ost_officer | 2026-11-18 | hp 250%>200%; sta 100%>150%; spd 1>0.9; rl 5>4 | soldier-remap-20261118 |
| ost_officer2 | 2026-11-18 | hp 500%>350%; spd 1>0.9; tank 1>0.95; pis 6>5; mg 6>5; rif 6>5; rl 6>1; mel 6>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ost_panzerfaust | 2026-11-18 | rl 5>4 | soldier-remap-20261118 |
| ost_panzershreck | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rif 4>5 | soldier-remap-20261118 |
| ost_panzershreckassist | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rif 4>5; rl 5>1 | soldier-remap-20261118 |
| ost_pzgren_g43_pzfaust | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_g43_pzfaust | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; smg 7>6; mg 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_pzgren_g43scope | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_g43scope | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; smg 7>6; mg 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_pzgren_mg34 | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_mg34 | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_pzgren_mgassist | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_mgassist | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| ost_pzgren_pzfaust_g43 | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_pzfaust_g43 | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; smg 7>6; mg 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_pzgren_pzfaust_rifle | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_pzfaust_rifle | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; smg 7>6; mg 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_pzgren_sg44_pzfuast | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_sg44_pzfuast | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_pzgren_sl | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_sl | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_pzgren_slassist | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_slassist | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_pzgren_smg_pzfaust | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| ost_pzgren_smg_pzfaust | 2026-11-18 | sta 225%>200%; spd 1>0.9; tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| ost_radioman | 2026-11-18 | rl 2>1 | soldier-remap-20261118 |
| ost_recon_mg | 2026-11-18 | pis 3>2; rif 3>2 | soldier-remap-20261118 |
| ost_recon_pzfst | 2026-11-18 | pis 3>2 | soldier-remap-20261118 |
| ost_recon_rifle | 2026-11-18 | pis 3>2; rl 2>3 | soldier-remap-20261118 |
| ost_recon_sa | 2026-11-18 | pis 3>2; rl 2>3 | soldier-remap-20261118 |
| ost_recon_sl | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; mg 3>2; rl 2>3 | soldier-remap-20261118 |
| ost_recon_sl_stg | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; mg 3>2; rl 2>3 | soldier-remap-20261118 |
| ost_rifle_grenadier | 2026-11-18 | mg 3>2; rl 2>3 | soldier-remap-20261118 |
| ost_rifle_pzfst | 2026-11-18 | mg 3>2 | soldier-remap-20261118 |
| ost_rifle_single | 2026-11-18 | mg 3>2; rl 2>3 | soldier-remap-20261118 |
| ost_rifle2 | 2026-11-18 | mg 3>2; rl 2>4 | soldier-remap-20261118 |
| ost_saper | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; rl 2>3 | soldier-remap-20261118 |
| ost_sl_asst | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 3>5; mg 2>3; rif 4>3; rl 2>5 | soldier-remap-20261118 |
| ost_smg | 2026-11-18 | rl 2>4 | soldier-remap-20261118 |
| ost_smg2 | 2026-11-18 | rl 2>4 | soldier-remap-20261118 |
| ost_smg3 | 2026-11-18 | rl 2>4 | soldier-remap-20261118 |
| ost_sniper | 2026-11-18 | hp 350%>400%; sta 150%>200%; spd 1>0.9; tank 0.75>0.95; can 0.8>1; pis 4>6; smg 4>6; mg 3>6; rl 3>6; mel 5>6 | held-remap-20261118 |
| ost_squadleader | 2026-11-18 | sta 125%>150%; pis 5>4; rif 4>3; rl 2>4; mel 5>4 | soldier-remap-20261118 |
| ost_squadleader2 | 2026-11-18 | sta 125%>150%; pis 5>4; rif 4>3; rl 2>4; mel 5>4 | soldier-remap-20261118 |
| ost_stg | 2026-11-18 | rl 2>4 | soldier-remap-20261118 |
| ost_straf_mauzer | 2026-11-18 | sta 100%>75%; tank 0.9>0.75; can 1>0.8; mel 1>2 | soldier-remap-20261118 |
| ost_straf_mp28 | 2026-11-18 | sta 100%>75%; tank 0.9>0.75; can 1>0.8; mel 1>2 | soldier-remap-20261118 |
| ost_straf_ppsh | 2026-11-18 | sta 100%>75%; tank 0.9>0.75; can 1>0.8; mel 1>2 | soldier-remap-20261118 |
| ost_support | 2026-11-18 | tank 1>0.85; pis 3>2; smg 3>2; mg 6>4; rif 4>2; rl 2>1; tg 6>4 | crew-remap-20261118, held-remap-20261118 |
| ost_tankman | 2026-11-18 | hp 100%>150%; can 0.8>0.9; pis 5>4; smg 5>4; mg 4>2; rl 2>1; tg 5>2 | crew-remap-20261118, held-remap-20261118 |
| ost_tankman2 | 2026-11-18 | tank 1>1.1; can 0.8>0.95; smg 5>4; mg 6>4; rl 2>1; tg 7>4 | crew-remap-20261118, held-remap-20261118 |
| tankman | 2026-11-18 | hp 100%>150%; can 0.8>0.9; pis 5>4; smg 5>4; mg 4>2; rl 2>1; tg 5>2 | crew-remap-20261118, held-remap-20261118 |
| tankman2 | 2026-11-18 | tank 1>1.1; can 0.8>0.95; smg 5>4; mg 6>4; rl 2>1; tg 7>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter | 2026-11-18 | tank 1>0.85; pis 3>2; smg 3>2; mg 6>4; rif 4>2; rl 2>1; tg 6>4 | crew-remap-20261118, held-remap-20261118 |

#### Breeds: ger_ss (196 rows)

| Breed | Date | Changes (old>new) | Undo tag |
|---|---|---|---|
| ap_miner | 2026-11-18 | hp 150%>200%; rl 2>1 | soldier-remap-20261118 |
| at_miner | 2026-11-18 | hp 150%>200%; rl 2>1 | soldier-remap-20261118 |
| at_rifle | 2026-11-18 | hp 150%>300%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 1>3; rl 2>1 | held-remap-20261118 |
| at_rifle2 | 2026-11-18 | hp 150%>300%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>5; mg 2>3; rif 5>3; rl 2>1 | soldier-remap-20261118 |
| bazooker | 2026-11-18 | pis 6>5; smg 3>5; mg 3>5; rif 5>6 | soldier-remap-20261118 |
| bazooker2 | 2026-11-18 | smg 3>5; mg 3>5; rl 6>1 | soldier-remap-20261118 |
| dr_pzgren_mg | 2026-11-18 | hp 200%>300%; rif 5>3 | crew-remap-20261118, soldier-remap-20261118 |
| dr_pzgren_mg_39 | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| dr_pzgren_mg_asst | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | crew-remap-20261118, soldier-remap-20261118 |
| dr_pzgren_pzfst | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| dr_pzgren_pzfst_stg | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| dr_pzgren_pzfst60_sa | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| dr_pzgren_rifle | 2026-11-18 | hp 200%>300% | crew-remap-20261118, soldier-remap-20261118 |
| dr_pzgren_sa | 2026-11-18 | hp 200%>300% | crew-remap-20261118, soldier-remap-20261118 |
| dr_pzgren_sa_41 | 2026-11-18 | hp 200%>300%; rl 4>1 | soldier-remap-20261118 |
| dr_pzgren_sl | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 4>5; mel 4>5 | crew-remap-20261118, soldier-remap-20261118 |
| dr_pzgren_sl_asst | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 3>6; mg 3>5; rl 4>1; mel 4>5 | held-remap-20261118 |
| dr_pzgren_smg | 2026-11-18 | hp 200%>300%; rl 4>1 | soldier-remap-20261118 |
| dr_pzgren_stg | 2026-11-18 | hp 200%>300%; rl 4>1 | soldier-remap-20261118 |
| elite_tankman | 2026-11-18 | hp 100%>450%; sta 100%>200%; tank 1.2>1.15; veh 1.2>1.15; can 1.05>1; pis 7>5; mg 6>5; rif 4>3; mel 6>4; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| elite_tankman2 | 2026-11-18 | hp 150%>450%; sta 100%>200%; tank 1.25>1.2; veh 1.25>1.2; pis 6>5; smg 7>5; mg 7>6; rif 4>3; mel 6>4 | crew-remap-20261118, held-remap-20261118 |
| flamer | 2026-11-18 | hp 150%>200%; rl 2>1 | held-remap-20261118 |
| flamer2 | 2026-11-18 | hp 150%>200%; rl 2>1 | soldier-remap-20261118 |
| gebirgs_mg | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| gebirgs_mg_asst | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| gebirgs_rifle | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| gebirgs_sl | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 4>5; rif 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| gebirgs_sl_asst | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 4>5; rif 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| gebirgs_smg | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| grenadier_mg | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| grenadier_mg_39 | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| grenadier_mg_asst | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| grenadier_pzfst | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| grenadier_rifle | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| grenadier_rifle_grenadier | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| grenadier_sa | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| grenadier_sa_41 | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| grenadier_sl | 2026-11-18 | hp 200%>400%; sta 125%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| grenadier_sl_asst | 2026-11-18 | hp 200%>400%; sta 125%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>6; mg 3>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| grenadier_smg | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| grenadier_stg | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>5 | soldier-remap-20261118 |
| lssah_pzgren_at | 2026-11-18 | hp 200%>300%; tank 0.95>0.85; can 1>0.9; pis 5>4 | soldier-remap-20261118 |
| lssah_pzgren_at2 | 2026-11-18 | hp 200%>300%; tank 0.95>0.85; can 1>0.9; rl 5>1 | soldier-remap-20261118 |
| lssah_pzgren_mg | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| lssah_pzgren_mg_39 | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| lssah_pzgren_mg_asst | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| lssah_pzgren_rifle | 2026-11-18 | hp 200%>300%; rl 4>1 | soldier-remap-20261118 |
| lssah_pzgren_sa | 2026-11-18 | hp 200%>300%; rl 4>1 | soldier-remap-20261118 |
| lssah_pzgren_sa_41 | 2026-11-18 | hp 200%>300%; rl 4>1 | soldier-remap-20261118 |
| lssah_pzgren_sl_asst | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 3>6; mg 3>5; rl 4>1; mel 4>5 | held-remap-20261118 |
| lssah_pzgren_sl_asst_sa | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 3>6; mg 3>5; rl 4>1; mel 4>5 | soldier-remap-20261118 |
| lssah_pzgren_sl_smg | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 5>6; mg 4>5; rif 4>5; rl 4>1; mel 4>5 | soldier-remap-20261118 |
| oficer | 2026-11-18 | hp 250%>300%; sta 100%>150%; spd 1>0.9; rl 5>1 | soldier-remap-20261118 |
| pzgren_mg | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| pzgren_mg_39 | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rl 4>1 | soldier-remap-20261118 |
| pzgren_mg_asst | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| pzgren_rifle | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| pzgren_sa | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| pzgren_sa_41 | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| pzgren_sl_asst | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>6; mg 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| pzgren_sl_smg | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 4>5; rif 3>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| saper | 2026-11-18 | hp 150%>200%; tank 0.85>0.75; can 0.9>0.8; rl 2>1 | soldier-remap-20261118 |
| sniper | 2026-11-18 | hp 350%>400%; sta 150%>200%; spd 1>0.9; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>5; mg 2>5; rl 2>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| sniper2 | 2026-11-18 | hp 350%>450%; spd 1>0.9; tank 0.85>0.95; can 0.9>1; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| sniper2_early | 2026-11-18 | hp 350%>450%; spd 1>0.9; tank 0.85>0.95; can 0.9>1; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| sniper3 | 2026-11-18 | hp 350%>400%; sta 150%>200%; spd 1>0.9; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>5; mg 2>5; rl 2>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ss_ap_miner | 2026-11-18 | hp 150%>200%; rl 2>3 | soldier-remap-20261118 |
| ss_at_miner | 2026-11-18 | hp 150%>200%; rl 2>3 | soldier-remap-20261118 |
| ss_at_rifle | 2026-11-18 | hp 150%>300%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 1>3; rl 2>4 | held-remap-20261118 |
| ss_at_rifleassist | 2026-11-18 | hp 150%>300%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; smg 4>3; mg 2>3; rl 2>1 | soldier-remap-20261118 |
| ss_fallschirm_grenadier | 2026-11-18 | hp 400%>450%; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| ss_fallschirm_mg | 2026-11-19 | hp 200%>450%; sta 100%>200%; tank 0.75>0.95; can 0.8>1; pis 2>6; smg 2>6; mg 3>7; rif 2>6; rl 2>6; mel 3>6 | pass7-remap-20261118, pass8-remap-20261118 |
| ss_fallschirm_mg | 2026-11-18 | hp 250%>200%; sta 150%>100%; pis 3>2; smg 3>2; rif 3>2; rl 3>2 | soldier-remap-20261118 |
| ss_fallschirm_mg_asst | 2026-11-19 | mg 3>2; rif 2>3 | pass7-remap-20261118, pass8-remap-20261118 |
| ss_fallschirm_mg_asst | 2026-11-18 | hp 150%>200%; rif 3>2 | soldier-remap-20261118 |
| ss_fallschirm_pzfst_stg | 2026-11-18 | hp 400%>450%; pis 7>6; mg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| ss_fallschirm_rifle | 2026-11-18 | hp 150%>200%; rl 1>2 | soldier-remap-20261118 |
| ss_fallschirm_sl | 2026-11-19 | hp 200%>450%; sta 100%>200%; tank 0.75>0.95; can 0.8>1; pis 4>6; smg 4>7; mg 2>6; rif 3>6; rl 3>6; mel 4>6 | pass7-remap-20261118, pass8-remap-20261118 |
| ss_fallschirm_sl | 2026-11-18 | hp 250%>200%; sta 150%>100%; mg 4>2; rif 4>3; rl 4>3 | soldier-remap-20261118 |
| ss_fallschirm_sl_asst_smg | 2026-11-19 | hp 200%>400%; sta 100%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 4>6; mg 2>5; rif 3>5; rl 4>6; mel 4>5 | pass7-remap-20261118, pass8-remap-20261118 |
| ss_fallschirm_sl_asst_smg | 2026-11-18 | hp 400%>200%; sta 200%>100%; tank 0.95>0.75; can 1>0.8; pis 3>4; smg 3>4; mg 3>2; rl 3>4; mel 3>4 | soldier-remap-20261118 |
| ss_fallschirm_smg | 2026-11-19 | hp 200%>400%; sta 100%>200%; tank 0.75>0.95; can 0.8>1; pis 2>5; smg 3>6; mg 2>5; rif 2>5; rl 2>5; mel 3>5; vet 24/60/108/168/240>60/132/216/312/420 | pass7-remap-20261118, pass8-remap-20261118 |
| ss_fallschirm_smg | 2026-11-18 | hp 150%>200%; rl 1>2 | soldier-remap-20261118 |
| ss_flamer | 2026-11-18 | hp 150%>200%; rl 2>3 | held-remap-20261118 |
| ss_flamerassist | 2026-11-18 | hp 150%>200%; rl 2>1 | soldier-remap-20261118 |
| ss_g43scope_sniper | 2026-11-18 | hp 350%>400%; sta 150%>200%; spd 1>0.9; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>5; mg 2>5; rl 2>5; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ss_gebirgs_mg | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_gebirgs_mg_asst | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| ss_gebirgs_pzfst | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_gebirgs_pzfst_ber | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rl 4>5 | soldier-remap-20261118 |
| ss_gebirgs_rifle | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_gebirgs_sl | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 4>5; rif 4>5; rl 4>5; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ss_gebirgs_sl_asst | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 4>5; rif 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ss_gebirgs_sl_asst_k98 | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 4>5; rif 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ss_gebirgs_smg | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_grenadier_mg | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_grenadier_mg_39 | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_grenadier_mg_asst | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| ss_grenadier_pzfst | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_grenadier_rifle | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_grenadier_rifle_grenadier3 | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_grenadier_sa | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_grenadier_sa_44 | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>5 | soldier-remap-20261118 |
| ss_grenadier_sl | 2026-11-18 | hp 200%>400%; sta 125%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 4>5; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ss_grenadier_sl_asst_44 | 2026-11-18 | hp 200%>400%; sta 125%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>6; mg 3>5; rl 4>6; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ss_grenadier_smg | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_grenadier_stg | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>5 | soldier-remap-20261118 |
| ss_kosaken_mg | 2026-11-18 | hp 100%>200%; pis 1>2; rif 2>1; mel 1>2 | soldier-remap-20261118 |
| ss_kosaken_mg_asst | 2026-11-18 | hp 100%>200%; pis 1>2; rif 2>1; mel 1>2 | soldier-remap-20261118 |
| ss_kosaken_rifle | 2026-11-18 | hp 100%>200%; mel 1>2 | soldier-remap-20261118 |
| ss_kosaken_sl | 2026-11-18 | hp 100%>200%; rl 1>2; mel 2>3; inv: -ammo ppsh41_mag 142, +ammo ppsh41_mag 140 | fixes-20261118b, soldier-remap-20261118 |
| ss_kosaken_sl_asst | 2026-11-18 | hp 100%>200%; mel 2>3; inv: -ammo ppsh41_mag 142, +ammo ppsh41_mag 140 | fixes-20261118b, soldier-remap-20261118 |
| ss_kosaken_smg | 2026-11-18 | hp 100%>200%; pis 1>2; mel 1>2; inv: -ammo ppsh41_mag 142, +ammo ppsh41_mag 140 | fixes-20261118b, soldier-remap-20261118 |
| ss_light_mortar | 2026-11-18 | hp 150%>200%; pis 4>1; smg 3>1; mg 2>1; rif 5>2; mel 4>2 | soldier-remap-20261118 |
| ss_light_mortar_assist | 2026-11-18 | hp 150%>300%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 2>1 | soldier-remap-20261118 |
| ss_lssah_pzgren_at | 2026-11-18 | hp 200%>300%; tank 0.95>0.85; can 1>0.9; pis 5>4 | soldier-remap-20261118 |
| ss_lssah_pzgren_at2 | 2026-11-18 | hp 200%>300%; tank 0.95>0.85; can 1>0.9; rl 5>4 | soldier-remap-20261118 |
| ss_lssah_pzgren_mg | 2026-11-18 | hp 200%>300%; rif 5>3 | soldier-remap-20261118 |
| ss_lssah_pzgren_mg_39 | 2026-11-18 | hp 200%>300%; rif 5>3 | soldier-remap-20261118 |
| ss_lssah_pzgren_mg_asst | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| ss_lssah_pzgren_pzfst | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| ss_lssah_pzgren_pzfst_stg | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| ss_lssah_pzgren_pzfst60_sa | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| ss_lssah_pzgren_sl_asst_sa | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 3>6; mg 3>5; rl 4>1; mel 4>5 | soldier-remap-20261118 |
| ss_lssah_pzgren_sl_stg | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 5>6; mg 4>5; rif 4>5; rl 4>5; mel 4>5 | soldier-remap-20261118 |
| ss_officer | 2026-11-18 | hp 250%>300%; sta 100%>150%; spd 1>0.9; rl 5>4 | soldier-remap-20261118 |
| ss_panzerfaust | 2026-11-18 | hp 150%>300%; sta 100%>150%; tank 0.75>0.85; can 0.8>0.9; mg 2>3; rl 6>5 | soldier-remap-20261118 |
| ss_panzershreck | 2026-11-18 | pis 6>5; smg 3>5; mg 3>5; rif 5>6 | soldier-remap-20261118 |
| ss_panzershreckassist | 2026-11-18 | smg 3>5; mg 3>5; rl 6>1 | soldier-remap-20261118 |
| ss_pzgren_mg | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_pzgren_mg_asst | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| ss_pzgren_pzfst | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; mg 4>3 | soldier-remap-20261118 |
| ss_pzgren_pzfst_sa | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; mg 4>3 | soldier-remap-20261118 |
| ss_pzgren_sl_asst_pzfst | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>6; mg 4>5; rl 5>6; mel 4>5 | soldier-remap-20261118 |
| ss_pzgren_sl_stg | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 4>5; rif 3>5; mel 4>5 | soldier-remap-20261118 |
| ss_pzgren_stg | 2026-11-18 | hp 200%>300%; tank 0.75>0.85; can 0.8>0.9; mg 4>3 | soldier-remap-20261118 |
| ss_saper | 2026-11-18 | hp 150%>200%; tank 0.85>0.75; can 0.9>0.8; rl 2>3 | soldier-remap-20261118 |
| ss_sniper_mauser | 2026-11-18 | hp 350%>400%; sta 150%>200%; spd 1>0.9; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 3>5; mg 2>5; rl 2>5; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| ss_ss_sturmgren_stg | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>5 | soldier-remap-20261118 |
| ss_ssvt_mg | 2026-11-18 | hp 100%>200% | soldier-remap-20261118 |
| ss_ssvt_mg_asst | 2026-11-18 | hp 100%>200% | soldier-remap-20261118 |
| ss_ssvt_rifle | 2026-11-18 | hp 100%>200% | soldier-remap-20261118 |
| ss_ssvt_sl | 2026-11-18 | hp 150%>200%; sta 125%>100%; mel 2>3 | soldier-remap-20261118 |
| ss_ssvt_sl_asst | 2026-11-18 | hp 150%>200%; sta 125%>100%; smg 2>3; mg 1>2; rif 3>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| ss_sturmgren_mg | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_sturmgren_mg_asst | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; smg 5>3; rl 4>1 | soldier-remap-20261118 |
| ss_sturmgren_sa | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_sturmgren_sa_scope | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>5 | soldier-remap-20261118 |
| ss_sturmgren_sl | 2026-11-18 | hp 200%>400%; sta 125%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 4>5; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ss_sturmgren_sl_asst | 2026-11-18 | hp 200%>400%; sta 125%>200%; tank 0.75>0.95; can 0.8>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 4>6; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ss_sturmgren_smg | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9 | soldier-remap-20261118 |
| ss_sturmgren_stg_pzf | 2026-11-18 | hp 200%>300%; sta 125%>150%; tank 0.75>0.85; can 0.8>0.9; rl 4>5 | soldier-remap-20261118 |
| ss_sturmpio_at | 2026-11-18 | hp 150%>200% | soldier-remap-20261118 |
| ss_sturmpio_flamer | 2026-11-18 | hp 150%>200%; rl 2>3 | held-remap-20261118 |
| ss_sturmpio_mg | 2026-11-18 | hp 150%>200%; rl 2>3 | soldier-remap-20261118 |
| ss_sturmpio_mg_asst | 2026-11-18 | hp 150%>200%; rif 4>3; rl 2>1 | soldier-remap-20261118 |
| ss_sturmpio_sl | 2026-11-18 | hp 200%>300%; sta 100%>150%; rif 4>3; rl 2>4; mel 5>4 | soldier-remap-20261118 |
| ss_sturmpio1 | 2026-11-18 | hp 150%>200% | soldier-remap-20261118 |
| ss_sturmpio2 | 2026-11-18 | hp 150%>200%; tank 0.85>0.75; can 0.9>0.8; rl 2>3 | soldier-remap-20261118 |
| ss_sturmpio3 | 2026-11-18 | hp 150%>200%; tank 0.85>0.75; can 0.9>0.8; rl 2>3 | soldier-remap-20261118 |
| ss_sturmpio4 | 2026-11-18 | hp 150%>200%; rl 2>3 | soldier-remap-20261118 |
| ss_support | 2026-11-18 | hp 150%>200%; veh 1.05>1; can 1.05>1; pis 3>2; smg 3>2; mg 5>4; rif 3>2; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| ss_tankman | 2026-11-18 | hp 100%>200%; tank 1.1>1; veh 1.1>1; can 1.05>0.9; pis 5>4; mg 3>2; mel 5>4; tg 3>2 | crew-remap-20261118, held-remap-20261118 |
| ss_tankman2 | 2026-11-18 | hp 150%>200%; tank 1.15>1.1; veh 1.15>1; can 1.1>0.95; pis 5>4; smg 5>4; mg 5>4; mel 5>4; tg 5>4 | crew-remap-20261118, held-remap-20261118 |
| ss_tk_pzgren_mg | 2026-11-18 | hp 200%>300%; rif 5>3 | soldier-remap-20261118 |
| ss_tk_pzgren_mg_39 | 2026-11-18 | hp 200%>300%; rif 5>3 | soldier-remap-20261118 |
| ss_tk_pzgren_mg_asst | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| ss_tk_pzgren_pzfst | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| ss_tk_pzgren_pzfst_stg | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| ss_tk_pzgren_pzfst60_sa | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| ss_tk_pzgren_rifle | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| ss_tk_pzgren_sa | 2026-11-18 | hp 200%>300% | soldier-remap-20261118 |
| ss_tk_pzgren_sl | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 4>5; mel 4>5 | soldier-remap-20261118 |
| ss_tk_pzgren_sl_asst | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 3>6; mg 3>5; rl 4>1; mel 4>5 | held-remap-20261118 |
| ss_vehicle_supporter | 2026-11-18 | hp 150%>200%; veh 1.05>1; can 1.05>1; pis 3>2; smg 3>2; mg 5>4; rif 3>2; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| ss_vet_sniper | 2026-11-18 | hp 350%>450%; spd 1>0.9; tank 0.85>0.95; can 0.9>1; pis 7>6; smg 7>6; mg 7>6; rl 7>6; mel 7>6; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| ss_vet_tankman2 | 2026-11-18 | hp 150%>300%; sta 100%>150%; can 1.1>1; mg 6>5; mel 5>4 | crew-remap-20261118, held-remap-20261118 |
| ssvt_mg | 2026-11-18 | hp 100%>200% | soldier-remap-20261118 |
| ssvt_mg_asst | 2026-11-18 | hp 100%>200% | soldier-remap-20261118 |
| ssvt_pzfst | 2026-11-18 | hp 100%>200% | soldier-remap-20261118 |
| ssvt_rifle | 2026-11-18 | hp 100%>200% | soldier-remap-20261118 |
| ssvt_sl | 2026-11-18 | hp 150%>200%; sta 125%>100%; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| ssvt_sl_asst | 2026-11-18 | hp 150%>200%; sta 125%>100%; smg 2>3; mg 1>2; rif 3>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| tankman | 2026-11-18 | hp 100%>200%; tank 1.1>1; veh 1.1>1; can 1.05>0.9; pis 5>4; mg 3>2; mel 5>4; tg 3>2 | crew-remap-20261118, held-remap-20261118 |
| tankman2 | 2026-11-18 | hp 150%>200%; tank 1.15>1.1; veh 1.15>1; can 1.1>0.95; pis 5>4; smg 5>4; mg 5>4; mel 5>4; tg 5>4 | crew-remap-20261118, held-remap-20261118 |
| tk_pzgren_mg | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| tk_pzgren_mg_39 | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| tk_pzgren_mg_asst | 2026-11-18 | hp 200%>300%; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| tk_pzgren_rifle | 2026-11-18 | hp 200%>300%; rl 4>1 | soldier-remap-20261118 |
| tk_pzgren_sa | 2026-11-18 | hp 200%>300%; rl 4>1 | soldier-remap-20261118 |
| tk_pzgren_sa_41 | 2026-11-18 | hp 200%>300%; rl 4>1 | soldier-remap-20261118 |
| tk_pzgren_sl | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 5>6; mg 3>5; rif 3>5; rl 4>1; mel 4>5; vet -1/0/48/120/192>-1/0/84/180/288 | soldier-remap-20261118 |
| tk_pzgren_sl_asst | 2026-11-18 | hp 200%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 3>6; mg 3>5; rl 4>1; mel 4>5; vet -1/0/48/120/192>-1/0/84/180/288 | held-remap-20261118 |
| vehicle_supporter | 2026-11-18 | hp 150%>200%; veh 1.05>1; can 1.05>1; pis 3>2; smg 3>2; mg 5>4; rif 3>2; rl 2>1 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman | 2026-11-18 | hp 100%>300%; sta 100%>150%; veh 1.1>1; can 1.05>0.95; pis 5>4; mg 5>4; mel 5>4; tg 5>4 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman2 | 2026-11-18 | hp 150%>300%; sta 100%>150%; can 1.1>1; mg 6>5; mel 5>4 | crew-remap-20261118, held-remap-20261118 |

#### Breeds: jap (155 rows)

| Breed | Date | Changes (old>new) | Undo tag |
|---|---|---|---|
| ap_miner | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| at_miner | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| at_rifle | 2026-11-18 | sta 100%>75%; tank 0.8>0.75; can 1>0.8; pis 2>1; smg 2>1; rif 3>1 | crew-remap-20261118, soldier-remap-20261118 |
| at_rifle2 | 2026-11-18 | sta 100%>75%; tank 0.8>0.75; can 1>0.8; pis 2>1; smg 2>1; rif 3>1 | soldier-remap-20261118 |
| charger_rifle | 2026-11-18 | hp 250%>300%; tank 0.9>0.75; can 1>0.8 | charge-remap-20261118, charge2-remap-20261118, soldier-remap-20261118 |
| charger_smg | 2026-11-18 | hp 250%>300%; tank 0.9>0.75; can 1>0.8 | charge-remap-20261118, charge2-remap-20261118, soldier-remap-20261118 |
| elite | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| elite_ig1 | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig1_ammo | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig1b | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig1h | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig1h_ammo | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig1h_asst | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; mg 5>3; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig2 | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig2_scoped | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig3 | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig3b_type2 | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| elite_ig4 | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; mel 5>4 | soldier-remap-20261118 |
| elite_ig4_type2 | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; mel 5>4 | soldier-remap-20261118 |
| elite_mgun_ammo | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 5>6; smg 5>6; mg 5>6; rl 5>1; mel 7>6 | soldier-remap-20261118 |
| elite_mgun_asst | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| elite_takasago_lmg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| elite_takasago_lmg | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; smg 4>5; rif 4>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| elite_takasago_mgun_ammo | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| elite_takasago_mgun_ammo | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; smg 4>5; mg 4>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| elite_takasago_mgun_asst | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| elite_takasago_mgun_asst | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; smg 4>5; mg 6>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| elite_takasago_rifle | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| elite_takasago_rifle | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; smg 4>5; mg 4>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| elite_takasago_rifle2 | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| elite_takasago_rifle2 | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; smg 4>5; mg 4>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| elite_takasago_smg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| elite_takasago_smg | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; mg 4>5; rif 4>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| elite_vehicle_supporter | 2026-11-18 | hp 150%>450%; sta 100%>200%; pis 2>3; smg 2>3; rif 5>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| elite2 | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| elite3 | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| elite4 | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| flamer | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | held-remap-20261118 |
| flamer2 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| ig_light_mortar | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| ig_light_mortar_asst | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| jap_ap_miner | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| jap_at_miner | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| jap_at_rifle | 2026-11-18 | sta 100%>75%; tank 0.8>0.75; can 1>0.8; pis 2>1; smg 2>1; rif 3>1 | crew-remap-20261118, soldier-remap-20261118 |
| jap_at_rifleassist | 2026-11-18 | sta 100%>75%; tank 0.8>0.75; can 1>0.8; pis 2>1; smg 2>1; rif 3>1 | soldier-remap-20261118 |
| jap_charger_rifle | 2026-11-18 | hp 250%>300%; tank 0.9>0.75; can 1>0.8 | charge-remap-20261118, charge2-remap-20261118, soldier-remap-20261118 |
| jap_charger_smg_type100 | 2026-11-18 | hp 250%>300%; tank 0.9>0.75; can 1>0.8 | charge-remap-20261118, charge2-remap-20261118, soldier-remap-20261118 |
| jap_charger_smg_type100_44 | 2026-11-18 | hp 250%>300%; tank 0.9>0.75; can 1>0.8 | charge-remap-20261118, charge2-remap-20261118, soldier-remap-20261118 |
| jap_charger_throwgun | 2026-11-18 | hp 250%>300%; tank 0.9>0.75; can 1>0.8 | charge-remap-20261118, charge2-remap-20261118, soldier-remap-20261118 |
| jap_elite_takasago_lmg | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| jap_elite_takasago_lmg | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; smg 4>5; rif 4>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| jap_elite_takasago_rifle | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| jap_elite_takasago_rifle | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; smg 4>5; mg 4>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| jap_elite_takasago_rifle2 | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| jap_elite_takasago_rifle2 | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; smg 4>5; mg 4>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| jap_elite_takasago_smg2 | 2026-11-19 | sreg 125%>100% | pass8-remap-20261118 |
| jap_elite_takasago_smg2 | 2026-11-18 | hp 350%>400%; sta 225%>200%; tank 1>0.95; pis 6>5; mg 4>5; rif 4>5; rl 4>1; mel 6>5 | soldier-remap-20261118 |
| jap_flamer | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | held-remap-20261118 |
| jap_flamerassist | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| jap_kamikaze | 2026-11-18 | hp 300%>450%; sreg 150%>125%; tank 0.8>0.85; can 1>0.9; pis 2>5; smg 2>5; mg 1>5; rif 1>5; mel 2>7 | charge-remap-20261118, charge2-remap-20261118, charge3-remap-20261118, soldier-remap-20261118 |
| jap_kanoe_shidan_type38 | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| jap_kanoeshidan_at | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; mel 5>4 | soldier-remap-20261118 |
| jap_kanoeshidan_mg | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| jap_kanoeshidan_rifle_apminer | 2026-11-18 | tank 0.9>0.85; can 1>0.9; smg 4>3; mg 4>3; rl 4>1; mel 6>4 | soldier-remap-20261118 |
| jap_kanoeshidan_type100_44 | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| jap_kanoeshidan_type38rifle | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| jap_kanoeshidan_type99rifle | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| jap_light_mortar | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_mg_asst | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; rif 3>2; mel 2>3 | soldier-remap-20261118 |
| jap_mg3_asst | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; rif 3>2; mel 2>3; inv: -ammo arisaka7-7_clip 200, -type99rifle filled, +ammo arisaka6-5_clip 200, +type38rifle filled | fixes-20261118b, soldier-remap-20261118 |
| jap_mgun | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_mgun2 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_mgun3 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_officer | 2026-11-18 | hp 250%>200%; sta 150%>100%; spd 1>0.9; tank 1>0.75; can 1>0.8; rl 3>1 | soldier-remap-20261118 |
| jap_rifle | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_rifle_grenadier | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_rifle2 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_rifle2b | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_rifleb | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_saper | 2026-11-18 | hp 250%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| jap_smg | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; mg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_smg2 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; mg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_smg2b | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; mg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_smg3 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; mg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_smgb | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; mg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| jap_sniper_type97 | 2026-11-18 | hp 350%>300%; spd 1>0.9; tank 1>0.85; can 1>0.9; pis 2>4; smg 2>3; mg 1>3; mel 2>4 | held-remap-20261118 |
| jap_sniper_type99 | 2026-11-18 | hp 350%>300%; spd 1>0.9; tank 1>0.85; can 1>0.9; pis 2>4; smg 2>3; mg 1>3; mel 2>4 | held-remap-20261118 |
| jap_snlf_at | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| jap_snlf_at2 | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| jap_snlf_atassist | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| jap_snlf_mg | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| jap_snlf_mg_asst | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 5>6; smg 5>6; mg 5>7; rif 7>6; rl 5>1; mel 7>6 | soldier-remap-20261118 |
| jap_snlf_mg_type99 | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| jap_snlf_rifle_type99 | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 5>6; smg 5>6; mg 5>6; rl 5>1; mel 7>6 | soldier-remap-20261118 |
| jap_snlf_type100_44 | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| jap_squadleader | 2026-11-18 | tank 0.8>0.75; can 1>0.8; mg 3>2; rif 4>3; mel 3>4 | soldier-remap-20261118 |
| jap_squadleader2 | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 3>4; mel 2>4 | soldier-remap-20261118 |
| jap_tankman_single | 2026-11-18 | hp 100%>200%; tank 1.1>1; veh 1.1>1; can 1.1>0.9; pis 2>4; smg 2>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| jap_tankman2_single | 2026-11-18 | hp 150%>200%; tank 1.15>1.1; veh 1.15>1; can 1.15>0.95; pis 2>4; smg 2>4; mg 3>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| jap_teishin_mg | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 5>6; smg 5>6; rif 7>6; rl 5>1; mel 7>6 | soldier-remap-20261118 |
| jap_teishin_type100_44_apminer | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 5>6; mg 5>6; rif 5>6; rl 5>1; mel 7>6 | soldier-remap-20261118 |
| jap_teishin_type2rifle | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| jap_teishin_type2rifle_apminer | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 5>6; smg 5>6; mg 5>6; rl 5>1; mel 7>6 | soldier-remap-20261118 |
| jap_type4_atassist | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; rl 3>2 | soldier-remap-20261118 |
| kamikaze | 2026-11-18 | hp 300%>450%; spd 1>1.1; tank 0.8>0.85; can 1>0.9; pis 2>5; smg 2>5; mg 1>5; rif 1>5; mel 2>7 | charge-remap-20261118, charge2-remap-20261118, charge3-remap-20261118, soldier-remap-20261118 |
| ki_at_grenade | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 5>4 | soldier-remap-20261118 |
| ki_at_stick | 2026-11-18 | hp 300%>450%; sta 150%>200%; sreg 100%>125%; spd 0.9>1.1; tank 0.9>0.85; can 1>0.9; pis 3>5; smg 3>5; mg 3>5; rl 3>1; mel 5>7 | charge-remap-20261118, charge2-remap-20261118, soldier-remap-20261118 |
| ki_rifle | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| ki_sa | 2026-11-19 | inv: -molotov_coctail 2, +grenade molotov_coctail 2 | grenade-names-20261119 |
| ki_sa | 2026-11-18 | hp 300%>400%; sta 150%>200%; tank 0.9>0.95; pis 4>5; smg 4>5; mg 4>5; rl 4>1; mel 6>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ki_sl | 2026-11-18 | hp 300%>400%; sta 150%>200%; tank 0.9>0.95; pis 4>5; smg 4>5; mg 4>5; rl 4>1; mel 6>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| ki_smoke | 2026-11-18 | tank 0.9>0.85; can 1>0.9; pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| light_mortar | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| light_mortar_asst | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| mgun | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| mgun_ammo | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>3; rif 3>2; mel 2>3 | soldier-remap-20261118 |
| mgun_asst | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; rif 3>2; mel 2>3 | soldier-remap-20261118 |
| mgun2 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| mgun2_ammo | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>3; rif 3>2; mel 2>3 | soldier-remap-20261118 |
| mgun2_asst | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; rif 3>2; mel 2>3 | soldier-remap-20261118 |
| mgun3 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| mgun3_ammo | 2026-11-18 | breed removed | fixes-20261118b |
| mgun3_asst | 2026-11-18 | breed removed | fixes-20261118b |
| oficer | 2026-11-18 | hp 250%>200%; sta 150%>100%; spd 1>0.9; tank 1>0.75; can 1>0.8; rl 3>1 | soldier-remap-20261118 |
| otsu_mg | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| otsu_mg_ammo | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| otsu_mg_asst | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; mg 3>2; mel 2>3 | soldier-remap-20261118 |
| otsu_rifle | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 1>2; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| otsu_sa | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 3>4; smg 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| otsu_sl | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 3>4; smg 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rifle | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| rifle2 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 2>1 | soldier-remap-20261118 |
| rifle2b | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; pis 2>1 | soldier-remap-20261118 |
| rifleb | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| saper | 2026-11-18 | hp 250%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| smg | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8; mg 1>2; rif 1>2; mel 2>3 | soldier-remap-20261118 |
| smg2 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| smg3 | 2026-11-18 | hp 150%>200%; tank 0.8>0.75; can 1>0.8 | soldier-remap-20261118 |
| sniper | 2026-11-18 | hp 350%>300%; spd 1>0.9; tank 1>0.85; can 1>0.9; pis 2>4; smg 2>3; mg 1>3; mel 2>4 | held-remap-20261118 |
| sniper2 | 2026-11-18 | hp 350%>300%; spd 1>0.9; tank 1>0.85; can 1>0.9; pis 2>4; smg 2>3; mg 1>3; mel 2>4 | held-remap-20261118 |
| squadleader | 2026-11-18 | tank 0.8>0.75; can 1>0.8; mg 3>2; rif 4>3; mel 3>4 | soldier-remap-20261118 |
| squadleader2 | 2026-11-18 | tank 0.8>0.75; can 1>0.8; pis 3>2; rif 3>2; mel 2>3 | soldier-remap-20261118 |
| sturmovik | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| sturmovik2 | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| sturmovik3 | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; mg 7>6; rif 7>6; mel 7>6 | soldier-remap-20261118 |
| sturmovik4 | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| sturmovik6 | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| sturmovik6b | 2026-11-18 | hp 400%>450%; tank 1>0.95; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| super_officer | 2026-11-18 | hp 250%>200%; sta 150%>100%; spd 1>0.9; tank 1>0.75; can 1>0.8; rl 3>1 | soldier-remap-20261118 |
| tankman | 2026-11-18 | hp 100%>200%; tank 1.1>1; veh 1.1>1; can 1.1>0.9; pis 2>4; smg 2>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| tankman2 | 2026-11-18 | hp 150%>200%; tank 1.15>1.1; veh 1.15>1; can 1.15>0.95; pis 2>4; smg 2>4; mg 3>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| teishin_type97_atr | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| teishin_type97_atr_asst | 2026-11-18 | hp 400%>450%; tank 0.9>0.95; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| vehicle_supporter | 2026-11-18 | hp 150%>200%; tank 1>0.85; mg 3>4; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter_single | 2026-11-18 | hp 150%>200%; tank 1>0.85; mg 3>4; mel 2>4 | crew-remap-20261118, held-remap-20261118 |

#### Breeds: rus (100 rows)

| Breed | Date | Changes (old>new) | Undo tag |
|---|---|---|---|
| at_rifle | 2026-11-18 | mg 1>2; mel 2>3 | held-remap-20261118 |
| at_rifle2 | 2026-11-18 | smg 2>3; mg 1>2; rif 3>2; mel 2>3 | soldier-remap-20261118 |
| bazooker | 2026-11-18 | mg 1>2; rif 1>3; mel 2>3 | soldier-remap-20261118 |
| bazooker2 | 2026-11-18 | smg 2>3; mg 1>2; rif 1>2; rl 3>1; mel 2>3 | soldier-remap-20261118 |
| elite | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| elite_40 | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| elite_mg_asst | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; rif 4>3; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| elite2 | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| elite2_40 | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| elite3 | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| elite3_40 | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| flamer | 2026-11-18 | rif 2>1 | held-remap-20261118 |
| flamer2 | 2026-11-18 | rif 2>1 | soldier-remap-20261118 |
| flamer3 | 2026-11-18 | pis 2>4; smg 3>4; mg 1>2; mel 3>4 | held-remap-20261118 |
| home_guard | 2026-11-18 | veh 0.8>1 | soldier-remap-20261118 |
| home_guard_mg | 2026-11-18 | veh 0.8>1 | soldier-remap-20261118 |
| home_guard2 | 2026-11-18 | veh 0.8>1 | soldier-remap-20261118 |
| home_guard3 | 2026-11-18 | veh 0.8>1 | soldier-remap-20261118 |
| mgun_41 | 2026-11-18 | pis 1>2 | soldier-remap-20261118 |
| mgun_asst_41 | 2026-11-18 | rif 2>1 | soldier-remap-20261118 |
| oficer | 2026-11-18 | hp 250%>150%; sta 150%>100%; spd 1>0.9; tank 0.85>0.75; can 0.9>0.8; rl 3>1 | soldier-remap-20261118 |
| rifle_41 | 2026-11-18 | pis 2>1 | soldier-remap-20261118 |
| rifle_sa | 2026-11-18 | smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| rifle3 | 2026-11-18 | pis 2>1 | soldier-remap-20261118 |
| rus_at_rifle | 2026-11-18 | mg 1>2; mel 2>3 | held-remap-20261118 |
| rus_at_rifleassist | 2026-11-18 | mg 1>2; mel 2>3 | soldier-remap-20261118 |
| rus_bazooker | 2026-11-18 | mg 1>2; rif 1>3; mel 2>3 | soldier-remap-20261118 |
| rus_bazookerassist | 2026-11-18 | mg 1>2; rif 1>3; rl 3>1; mel 2>3 | soldier-remap-20261118 |
| rus_bsf_marine | 2026-11-18 | tank 0.85>0.95; can 0.9>1; rl 5>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| rus_bsf_marine_mg_asst | 2026-11-18 | tank 0.85>0.95; can 0.9>1; rif 6>5; rl 5>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| rus_bsf_marine2 | 2026-11-18 | tank 0.85>0.95; can 0.9>1; rl 5>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| rus_bsf_marine3 | 2026-11-18 | tank 0.85>0.95; can 0.9>1; rl 5>1; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| rus_elite_tankcommander | 2026-11-18 | spd 1>0.8; pis 4>5; mg 7>6; rl 3>1 | crew-remap-20261118, held-remap-20261118 |
| rus_elite_tankman | 2026-11-18 | spd 1>0.8; can 1.05>1; pis 3>5; smg 3>5; rl 3>1; mel 3>4; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| rus_flamer | 2026-11-18 | rif 2>1 | held-remap-20261118 |
| rus_flamerassist | 2026-11-18 | rif 2>1 | soldier-remap-20261118 |
| rus_marine_mg | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| rus_marine_mgassist | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; rif 4>3; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| rus_marine_rifle | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| rus_marine_svt | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| rus_mgun_asst | 2026-11-18 | smg 1>2; rif 3>2 | soldier-remap-20261118 |
| rus_officer | 2026-11-18 | hp 250%>150%; sta 150%>100%; spd 1>0.9; tank 0.85>0.75; can 0.9>0.8; rl 3>1 | soldier-remap-20261118 |
| rus_para_mg | 2026-11-18 | tank 0.75>0.95; can 0.8>1; pis 7>6; smg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| rus_para_mg_asst | 2026-11-18 | tank 0.75>0.95; can 0.8>1; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| rus_para_rifle | 2026-11-18 | tank 0.75>0.95; can 0.8>1; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| rus_para_sa | 2026-11-18 | tank 0.75>0.95; can 0.8>1; pis 7>6; smg 7>6; mg 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| rus_para_sl | 2026-11-18 | tank 0.75>0.95; can 0.8>1; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| rus_para_smg3 | 2026-11-18 | tank 0.75>0.95; can 0.8>1; pis 7>6; mg 7>6; rif 7>6; rl 7>1; mel 7>6 | soldier-remap-20261118 |
| rus_partisan_at | 2026-11-18 | veh 0.8>1 | soldier-remap-20261118 |
| rus_partisan_mg | 2026-11-18 | veh 0.8>1 | soldier-remap-20261118 |
| rus_partisan_mp38 | 2026-11-18 | veh 0.8>1 | soldier-remap-20261118 |
| rus_partisan_rifle | 2026-11-18 | veh 0.8>1 | soldier-remap-20261118 |
| rus_partisan_smg | 2026-11-18 | veh 0.8>1 | soldier-remap-20261118 |
| rus_rifle | 2026-11-18 | smg 1>2; mg 1>2 | soldier-remap-20261118 |
| rus_rifle_sa | 2026-11-18 | smg 1>2; mg 1>2; mel 2>3 | soldier-remap-20261118 |
| rus_saper | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8 | soldier-remap-20261118 |
| rus_sapper_rifle1 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| rus_sapper_rifle2 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| rus_sapper_rifle3 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| rus_sapper_rifle4 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| rus_sapper_sl | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; pis 2>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_sapper_smg | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| rus_sapper_smg2 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| rus_shock_flame | 2026-11-18 | hp 200%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | held-remap-20261118 |
| rus_shock_mg | 2026-11-18 | hp 200%>150%; sta 150%>100%; pis 3>4; smg 2>3; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_shock_mg_asst | 2026-11-18 | hp 200%>150%; sta 150%>100%; pis 3>4; smg 2>3; rif 4>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_shock_rifle | 2026-11-18 | hp 200%>150%; sta 150%>100%; pis 3>4; smg 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_shock_sa | 2026-11-18 | hp 200%>150%; sta 150%>100%; pis 3>4; smg 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_shock_sl | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; rif 4>5; rl 3>1 | soldier-remap-20261118 |
| rus_shock_sl_smg | 2026-11-18 | tank 0.75>0.85; can 0.8>0.9; pis 3>4; smg 4>5; mg 2>3; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_shock_smg | 2026-11-18 | hp 200%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_shock_smg2 | 2026-11-18 | hp 200%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_shock_smg3 | 2026-11-18 | hp 200%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_smg | 2026-11-18 | mg 1>2; rif 1>2 | soldier-remap-20261118 |
| rus_smg2 | 2026-11-18 | mg 1>2; rif 1>2 | soldier-remap-20261118 |
| rus_smg2_43 | 2026-11-18 | mg 1>2; rif 1>2 | soldier-remap-20261118 |
| rus_sniper_mosin | 2026-11-18 | hp 350%>200%; spd 1>0.9; tank 0.75>0.85; can 0.8>0.9; pis 2>4; smg 2>3; mg 1>3; mel 2>4 | held-remap-20261118 |
| rus_sniper_svtscoped | 2026-11-18 | hp 350%>200%; spd 1>0.9; tank 0.75>0.85; can 0.8>0.9; pis 2>4; smg 2>3; mg 1>3; mel 2>4 | soldier-remap-20261118 |
| rus_squadleader_smg | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; mg 3>2; rif 4>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_squadleader2_43 | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; mg 3>2; rif 4>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_tankman_single | 2026-11-18 | hp 100%>150%; tank 1.1>1; veh 1.1>1; pis 3>4; smg 3>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| rus_tankman2_single | 2026-11-18 | tank 1.2>1.1; veh 1.1>1; pis 3>4; smg 3>4; mg 3>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| rus_vet_tankman2_single | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.1>1.15; veh 1>1.15; can 0.95>1; pis 4>5; smg 4>5; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| rus_vetsniper | 2026-11-18 | sta 150%>200%; spd 1>0.9; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 4>5; mg 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| saper | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8 | soldier-remap-20261118 |
| smg2 | 2026-11-18 | smg 3>2; mel 3>2 | soldier-remap-20261118 |
| smg3 | 2026-11-18 | hp 250%>150%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| sniper | 2026-11-18 | hp 350%>200%; spd 1>0.9; tank 0.75>0.85; can 0.8>0.9; pis 2>4; smg 2>3; mg 1>3; mel 2>4 | held-remap-20261118 |
| sniper2 | 2026-11-18 | sta 150%>200%; spd 1>0.9; tank 0.85>0.95; can 0.9>1; pis 4>5; smg 4>5; mg 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| sniper3 | 2026-11-18 | hp 350%>200%; spd 1>0.9; tank 0.75>0.85; can 0.8>0.9; pis 2>4; smg 2>3; mg 1>3; mel 2>4 | soldier-remap-20261118 |
| squadleader_41 | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; pis 3>2; smg 3>2; mel 2>3 | soldier-remap-20261118 |
| tankman | 2026-11-18 | hp 100%>150%; tank 1.1>1; veh 1.1>1; pis 3>4; smg 3>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| tankman_41 | 2026-11-18 | hp 100%>150%; pis 2>4; smg 2>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| tankman2 | 2026-11-18 | tank 1.2>1.1; veh 1.1>1; pis 3>4; smg 3>4; mg 3>4; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |
| tankman2_41 | 2026-11-18 | pis 2>4; smg 2>4; mg 2>4; rif 1>3; mel 2>4; tg 3>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter | 2026-11-18 | mg 3>4; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter_41 | 2026-11-18 | mg 2>4; rif 1>2; mel 2>4; tg 3>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter_single | 2026-11-18 | mg 3>4; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman | 2026-11-18 | sta 100%>150%; spd 0.9>0.8; tank 1>1.1; can 0.9>0.95; pis 5>4; smg 5>4; mg 5>4; rif 5>3; rl 5>1; mel 5>4; tg 5>4 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman2 | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.1>1.15; veh 1>1.15; can 0.95>1; pis 4>5; smg 4>5; rif 1>3; mel 2>4 | crew-remap-20261118, held-remap-20261118 |

#### Breeds: rus_guard (69 rows)

| Breed | Date | Changes (old>new) | Undo tag |
|---|---|---|---|
| elite_tankman | 2026-11-18 | spd 1>0.8; can 1.05>1; pis 3>5; smg 3>5; rl 3>1; mel 3>4; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| elite_tankman2 | 2026-11-18 | spd 1>0.8; pis 4>5; mg 7>6; rl 3>1 | crew-remap-20261118, held-remap-20261118 |
| guard_at_rifle | 2026-11-18 | mg 1>2; mel 2>3 | held-remap-20261118 |
| guard_at_rifleassist | 2026-11-18 | mg 1>2; mel 2>3 | soldier-remap-20261118 |
| guard_bazooker | 2026-11-18 | mg 1>2; rif 1>3; mel 2>3 | soldier-remap-20261118 |
| guard_bazookerassist | 2026-11-18 | mg 1>2; rif 1>3; rl 3>1; mel 2>3 | soldier-remap-20261118 |
| guard_elite_guard_mg | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; smg 1>2; rif 3>2 | soldier-remap-20261118 |
| guard_elite_guard_mg_asst | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; smg 1>2; rif 3>2 | soldier-remap-20261118 |
| guard_elite_guard_rifle | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2 | soldier-remap-20261118 |
| guard_elite_guard_sa | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2 | soldier-remap-20261118 |
| guard_elite_guard_sl | 2026-11-18 | hp 250%>150%; sta 125%>100%; tank 0.85>0.75; can 0.9>0.8; pis 2>4; smg 3>4; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_guard_smg | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2 | soldier-remap-20261118 |
| guard_elite_guard_smg2 | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2 | soldier-remap-20261118 |
| guard_elite_guards_shock_flame | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | held-remap-20261118 |
| guard_elite_guards_shock_mg | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_guards_shock_mg_asst | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rif 4>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_guards_shock_mg2 | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_guards_shock_mg2_asst | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rif 4>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_guards_shock_rifle | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_guards_shock_sa | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_guards_shock_sl | 2026-11-18 | hp 250%>200%; tank 0.75>0.85; can 0.8>0.9; rif 4>5; rl 3>1 | soldier-remap-20261118 |
| guard_elite_guards_shock_sl_smg | 2026-11-18 | hp 250%>200%; tank 0.75>0.85; can 0.8>0.9; pis 3>4; smg 4>5; mg 2>3; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_guards_shock_smg2 | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_guards_shock_smg3 | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_elite_tankcommander | 2026-11-18 | spd 1>0.8; pis 4>5; mg 7>6; rl 3>1 | crew-remap-20261118, held-remap-20261118 |
| guard_elite_tankman | 2026-11-18 | spd 1>0.8; can 1.05>1; pis 3>5; smg 3>5; rl 3>1; mel 3>4; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| guard_mg | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; smg 1>2; rif 3>2 | soldier-remap-20261118 |
| guard_mg_asst | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; smg 1>2; rif 3>2 | soldier-remap-20261118 |
| guard_officer | 2026-11-18 | hp 250%>150%; sta 150%>100%; spd 1>0.9; tank 0.85>0.75; can 0.9>0.8; rl 3>1 | soldier-remap-20261118 |
| guard_piat | 2026-11-18 | mg 1>2; rif 1>3; mel 2>3 | soldier-remap-20261118 |
| guard_piatassist | 2026-11-18 | mg 1>2; rif 1>3; rl 3>1; mel 2>3 | soldier-remap-20261118 |
| guard_recon_rifle | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2 | soldier-remap-20261118 |
| guard_recon_sl | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; pis 3>4; rif 2>3; rl 2>1 | soldier-remap-20261118 |
| guard_recon_smg | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2 | soldier-remap-20261118 |
| guard_recon_smg2 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2 | soldier-remap-20261118 |
| guard_rifle | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2 | soldier-remap-20261118 |
| guard_sa | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2 | soldier-remap-20261118 |
| guard_sapper_rifle1 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| guard_sapper_rifle2 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| guard_sapper_rifle3 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| guard_sapper_rifle4 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| guard_sapper_rifle5 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; smg 1>2; mg 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| guard_sapper_sl | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; pis 2>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_sapper_smg | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| guard_sapper_smg2 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2; rl 2>1; mel 2>3 | soldier-remap-20261118 |
| guard_sl | 2026-11-18 | hp 250%>150%; sta 125%>100%; tank 0.85>0.75; can 0.9>0.8; pis 2>4; smg 3>4; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guard_smg | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2 | soldier-remap-20261118 |
| guard_smg2 | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; mg 1>2; rif 1>2 | soldier-remap-20261118 |
| guard_sniper_elite | 2026-11-18 | hp 350%>150%; sta 150%>100%; spd 1>0.9; tank 0.85>0.75; can 0.9>0.8; pis 2>4; smg 2>3; rl 2>1 | held-remap-20261118 |
| guard_sniper_mosin | 2026-11-18 | hp 350%>150%; sta 150%>100%; spd 1>0.9; pis 2>4; smg 2>3; mg 1>2; mel 2>4 | held-remap-20261118 |
| guard_sniper_svtscope | 2026-11-18 | hp 350%>150%; sta 150%>100%; spd 1>0.9; pis 2>4; smg 2>3; mg 1>2; mel 2>4 | soldier-remap-20261118 |
| guards_shock_flame | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | held-remap-20261118 |
| guards_shock_mg | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guards_shock_mg_asst | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rif 4>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guards_shock_rifle | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guards_shock_sa | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; smg 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guards_shock_sl | 2026-11-18 | hp 250%>200%; tank 0.75>0.85; can 0.8>0.9; rif 4>5; rl 3>1 | soldier-remap-20261118 |
| guards_shock_sl_smg | 2026-11-18 | hp 250%>200%; tank 0.75>0.85; can 0.8>0.9; pis 3>4; smg 4>5; mg 2>3; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guards_shock_smg2 | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| guards_shock_smg3 | 2026-11-18 | hp 250%>150%; sta 150%>100%; pis 3>4; rif 2>3; rl 2>1; mel 3>4 | soldier-remap-20261118 |
| rus_guard_tankman_single | 2026-11-18 | spd 0.9>0.8; can 1>0.9; pis 5>4; smg 5>4; mg 3>2; rif 2>3; rl 2>1; mel 5>4; tg 3>2 | crew-remap-20261118, held-remap-20261118 |
| rus_guard_tankman2_single | 2026-11-18 | spd 0.9>0.8; can 1>0.95; pis 5>4; smg 5>4; mg 5>4; rif 5>3; rl 4>1; mel 5>4; tg 5>4 | crew-remap-20261118, held-remap-20261118 |
| rus_guard_vet_tankman2_single | 2026-11-18 | sta 100%>150%; spd 0.9>0.8; tank 1.1>1.15; veh 1>1.15; can 0.95>1; pis 6>5; smg 6>5; mg 6>5; rif 6>3; rl 6>1; mel 6>4 | crew-remap-20261118, held-remap-20261118 |
| tankman | 2026-11-18 | spd 0.9>0.8; can 1>0.9; pis 5>4; smg 5>4; mg 3>2; rif 2>3; rl 2>1; mel 5>4; tg 3>2 | crew-remap-20261118, held-remap-20261118 |
| tankman2 | 2026-11-18 | spd 0.9>0.8; can 1>0.95; pis 5>4; smg 5>4; mg 5>4; rif 5>3; rl 4>1; mel 5>4; tg 5>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter | 2026-11-18 | mg 3>4; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter_single | 2026-11-18 | mg 3>4; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman | 2026-11-18 | sta 100%>150%; spd 0.9>0.8; tank 1>1.1; can 0.9>0.95; pis 5>4; smg 5>4; mg 5>4; rif 5>3; rl 5>1; mel 5>4; tg 5>4 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman2 | 2026-11-18 | sta 100%>150%; spd 0.9>0.8; tank 1.1>1.15; veh 1>1.15; can 0.95>1; pis 6>5; smg 6>5; mg 6>5; rif 6>3; rl 6>1; mel 6>4 | crew-remap-20261118, held-remap-20261118 |

#### Breeds: usa (140 rows)

| Breed | Date | Changes (old>new) | Undo tag |
|---|---|---|---|
| bazooker | 2026-11-18 | rl 4>3 | soldier-remap-20261118 |
| bazooker2 | 2026-11-18 | rl 4>1 | soldier-remap-20261118 |
| devil_brigade_demo | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| devil_brigade_grenadier | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| devil_brigade_mg | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| devil_brigade_radio | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| devil_brigade_rifle | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| devil_brigade_sl | 2026-11-18 | hp 350%>400%; smg 6>7; rl 6>1 | soldier-remap-20261118 |
| elite | 2026-11-18 | hp 250%>200%; smg 4>3; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| elite_sgt | 2026-11-18 | hp 300%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; mg 4>5; rif 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| elite_tankman | 2026-11-18 | hp 100%>400%; sta 100%>200%; can 1.05>1; pis 4>5; smg 4>5; rl 3>1; mel 3>4; tg 8>7 | crew-remap-20261118, held-remap-20261118 |
| elite_tankman2 | 2026-11-18 | hp 150%>400%; sta 100%>200%; pis 4>5; smg 4>5; mg 7>6; rl 3>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| elite3 | 2026-11-18 | hp 250%>200%; smg 4>3; mg 5>3; rl 4>1 | soldier-remap-20261118 |
| elite3b | 2026-11-18 | hp 250%>200%; smg 4>3; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| elite4_sgt | 2026-11-18 | hp 250%>200%; pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| elite5 | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| elite6 | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 4>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| eliteb | 2026-11-18 | hp 250%>200%; smg 4>3; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| elitec | 2026-11-18 | hp 250%>200%; smg 4>3; mg 4>3; rl 4>1 | held-remap-20261118 |
| flamer | 2026-11-18 | pis 3>2 | held-remap-20261118 |
| flamer2 | 2026-11-18 | pis 3>2 | soldier-remap-20261118 |
| mgun | 2026-11-18 | mg 3>2 | soldier-remap-20261118 |
| mgun2 | 2026-11-18 | rif 3>2 | soldier-remap-20261118 |
| oficer | 2026-11-18 | hp 250%>200%; spd 1>0.9; mg 4>5; rif 4>5; rl 3>1; mel 4>5 | soldier-remap-20261118 |
| paramarine | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| paramarine_sgt | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| paramarine2 | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| paramarine3 | 2026-11-18 | mg 6>5; rl 5>1 | soldier-remap-20261118 |
| paramarineb | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| radioman_mortar | 2026-11-18 | pis 3>2 | soldier-remap-20261118 |
| rifle | 2026-11-18 | inv: -grenade m15_smoke 0.25 0.5, +grenade m15_smoke 0 1 | soldier-remap-20261118 |
| rifle2 | 2026-11-18 | inv: -grenade m15_smoke 0.25 0.5, +grenade m15_smoke 0 1 | soldier-remap-20261118 |
| rifle3 | 2026-11-18 | inv: -grenade m15_smoke 0.25 0.5, +grenade m15_smoke 0 1 | soldier-remap-20261118 |
| saper | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8 | soldier-remap-20261118 |
| sniper | 2026-11-18 | hp 350%>150%; sta 150%>100%; spd 1>0.9; pis 3>4; mg 3>2; rl 2>1 | held-remap-20261118 |
| squadleader | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 2>1 | soldier-remap-20261118 |
| squadleader2 | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 2>1 | soldier-remap-20261118 |
| sturmovik | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| sturmovik_sgt | 2026-11-18 | hp 400%>350%; rl 5>1 | soldier-remap-20261118 |
| sturmovik2 | 2026-11-18 | mg 6>5; rl 5>1 | soldier-remap-20261118 |
| sturmovik4 | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| sturmovik5b | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| sturmovik6 | 2026-11-18 | mg 6>5; rl 5>1 | soldier-remap-20261118 |
| sturmovik6b | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| tankman | 2026-11-18 | hp 100%>150%; pis 3>4; smg 3>4; rif 2>3; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| tankman2 | 2026-11-18 | pis 3>4; smg 3>4; mg 3>4; rif 2>3; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| usa_82ndairborne_bar | 2026-11-18 | hp 250%>200%; smg 4>3; mg 5>3; rl 4>1 | soldier-remap-20261118 |
| usa_82ndairborne_barassist | 2026-11-18 | hp 250%>200%; smg 4>3; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| usa_82ndairborne_carbine | 2026-11-18 | hp 250%>200%; smg 4>3; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| usa_82ndairborne_mg | 2026-11-18 | hp 250%>200%; smg 4>3; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| usa_82ndairborne_mgassist | 2026-11-18 | hp 250%>200%; smg 4>3; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| usa_82ndairborne_rifle | 2026-11-18 | hp 250%>200%; smg 4>3; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| usa_82ndairborne_sniper | 2026-11-18 | hp 250%>200%; smg 4>3; mg 4>3; rl 4>1 | held-remap-20261118 |
| usa_armor_mgun | 2026-11-18 | mg 3>2 | soldier-remap-20261118 |
| usa_armor_squadleader | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 2>1 | soldier-remap-20261118 |
| usa_bazooker | 2026-11-18 | rl 4>3 | soldier-remap-20261118 |
| usa_bazookerassist | 2026-11-18 | rl 4>1 | soldier-remap-20261118 |
| usa_devil_brigade_demo | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| usa_devil_brigade_grenadier | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| usa_devil_brigade_mg | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| usa_devil_brigade_radio | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| usa_devil_brigade_rifle | 2026-11-18 | pis 6>5; smg 6>5; mg 6>5; rl 6>1; mel 6>5 | soldier-remap-20261118 |
| usa_devil_brigade_sl | 2026-11-18 | hp 350%>400%; smg 6>7; rl 6>1 | soldier-remap-20261118 |
| usa_elite_101st_para | 2026-11-18 | rl 6>1 | soldier-remap-20261118 |
| usa_elite_101st_para_grenadier | 2026-11-18 | rl 6>1 | soldier-remap-20261118 |
| usa_elite_101st_para_sgt | 2026-11-18 | rl 6>1 | soldier-remap-20261118 |
| usa_elite_101st_para3 | 2026-11-18 | mg 7>6; rl 6>1 | soldier-remap-20261118 |
| usa_elite_101st_para3_asst | 2026-11-18 | rif 7>6; rl 6>1 | soldier-remap-20261118 |
| usa_elite_101st_para3b | 2026-11-18 | rl 6>1 | soldier-remap-20261118 |
| usa_elite_101st_para3b_asst | 2026-11-18 | rif 7>6; rl 6>1 | soldier-remap-20261118 |
| usa_elite_101st_parab | 2026-11-18 | rl 6>1 | soldier-remap-20261118 |
| usa_elite_grenadier | 2026-11-18 | hp 250%>200%; smg 4>3; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| usa_elite_sgt | 2026-11-18 | hp 300%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; mg 4>5; rif 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| usa_engineer | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8 | soldier-remap-20261118 |
| usa_engineer_at | 2026-11-18 | rl 4>3 | soldier-remap-20261118 |
| usa_engineer_flamer | 2026-11-18 | pis 3>2 | held-remap-20261118 |
| usa_engineer_squadleader | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 2>1 | soldier-remap-20261118 |
| usa_engineer2 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8 | soldier-remap-20261118 |
| usa_engineer3 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8 | soldier-remap-20261118 |
| usa_engineer4 | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8 | soldier-remap-20261118 |
| usa_flamer | 2026-11-18 | pis 3>2 | held-remap-20261118 |
| usa_flamerassist | 2026-11-18 | pis 3>2 | soldier-remap-20261118 |
| usa_marine_bar | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 4>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| usa_marine_barassist | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 4>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| usa_marine_grenadier | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| usa_marine_rifle | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| usa_marine_sgt | 2026-11-18 | hp 250%>200%; pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| usa_marine_shotgun | 2026-11-18 | hp 200%>150%; sta 150%>100%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| usa_mgun | 2026-11-18 | mg 3>2 | soldier-remap-20261118 |
| usa_mgun_asst | 2026-11-18 | mg 3>2 | soldier-remap-20261118 |
| usa_mgun2 | 2026-11-18 | rif 3>2 | soldier-remap-20261118 |
| usa_mgun2_asst | 2026-11-18 | rif 3>2 | soldier-remap-20261118 |
| usa_nightfighter_carbine | 2026-11-18 | spd ->0.9; rl 5>1 | crew-remap-20261118 |
| usa_nightfighter_leader | 2026-11-18 | hp 250%>400%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>6; mg 4>6; rif 5>7; rl 4>1; mel 4>6; vet 24/60/108/168/240>60/132/216/312/420 | crew-remap-20261118 |
| usa_officer | 2026-11-18 | hp 250%>200%; spd 1>0.9; mg 4>5; rif 4>5; rl 3>1; mel 4>5 | soldier-remap-20261118 |
| usa_paramarine | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_paramarine_boys | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_paramarine_grenadier | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_paramarine_sgt | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_paramarine2 | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_paramarine3 | 2026-11-18 | mg 6>5; rl 5>1 | soldier-remap-20261118 |
| usa_paramarine3_asst | 2026-11-18 | mg 6>5; rl 5>1 | soldier-remap-20261118 |
| usa_paramarineb | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_radioman_105 | 2026-11-18 | pis 6>2 | soldier-remap-20261118 |
| usa_radioman_155 | 2026-11-18 | pis 3>2 | soldier-remap-20261118 |
| usa_radioman_240 | 2026-11-18 | pis 6>2 | soldier-remap-20261118 |
| usa_radioman_mortar | 2026-11-18 | pis 3>2 | soldier-remap-20261118 |
| usa_raider | 2026-11-18 | hp 250%>200%; smg 4>3; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| usa_raiderasst | 2026-11-18 | hp 250%>200%; smg 4>3; mg 4>3; rl 4>1 | soldier-remap-20261118 |
| usa_raiderbar | 2026-11-18 | hp 250%>200%; smg 4>3; mg 1>3; rl 4>1 | soldier-remap-20261118 |
| usa_raiderchad | 2026-11-18 | hp 250%>350%; sta 150%>200%; tank 0.85>0.95; can 0.9>1; pis 4>5; mg 4>5; rl 4>1; mel 4>5; vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| usa_raiderdemo | 2026-11-18 | hp 250%>200%; mg 4>3; rif 5>3; rl 4>1 | soldier-remap-20261118 |
| usa_raidergren | 2026-11-18 | pis 3>4; rl 3>1; mel 3>4 | soldier-remap-20261118 |
| usa_ranger_bar | 2026-11-18 | mg 6>5; rl 5>1 | soldier-remap-20261118 |
| usa_ranger_bar2 | 2026-11-18 | mg 6>5; rl 5>1 | soldier-remap-20261118 |
| usa_ranger_barassist | 2026-11-18 | mg 6>5; rl 5>1 | soldier-remap-20261118 |
| usa_ranger_bazookaassist | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_ranger_carbine | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_ranger_garand | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_ranger_grenadier | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_ranger_mg | 2026-11-18 | rif 6>5; rl 5>1 | soldier-remap-20261118 |
| usa_ranger_mgassist | 2026-11-18 | mg 5>6; rif 6>5; rl 5>1 | soldier-remap-20261118 |
| usa_ranger_recoiless | 2026-11-18 | vet 24/60/108/168/240>60/132/216/312/420 | soldier-remap-20261118 |
| usa_ranger_sgt | 2026-11-18 | hp 400%>350%; rl 5>1 | soldier-remap-20261118 |
| usa_ranger_sniper | 2026-11-18 | rl 5>1; vet 24/60/108/168/240>60/132/216/312/420 | held-remap-20261118 |
| usa_ranger_springfield | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_ranger_springfield2 | 2026-11-18 | rl 5>1 | soldier-remap-20261118 |
| usa_rifle | 2026-11-18 | inv: -grenade m15_smoke 0.25 0.5, +grenade m15_smoke 0 1 | soldier-remap-20261118 |
| usa_rifle_at | 2026-11-18 | rl 4>3 | soldier-remap-20261118 |
| usa_rifle3 | 2026-11-18 | inv: -grenade m15_smoke 0.25 0.5, +grenade m15_smoke 0 1 | soldier-remap-20261118 |
| usa_saper | 2026-11-18 | tank 0.85>0.75; can 0.9>0.8 | soldier-remap-20261118 |
| usa_sniper | 2026-11-18 | hp 350%>150%; sta 150%>100%; spd 1>0.9; pis 3>4; mg 3>2; rl 2>1 | held-remap-20261118 |
| usa_squadleader | 2026-11-18 | hp 200%>150%; tank 0.85>0.75; can 0.9>0.8; pis 3>4; mg 3>2; rl 2>1 | soldier-remap-20261118 |
| usa_tankman_single | 2026-11-18 | hp 100%>150%; pis 3>4; smg 3>4; rif 2>3; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| usa_tankman2_single | 2026-11-18 | pis 3>4; smg 3>4; mg 3>4; rif 2>3; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| usa_vet_tankman2_single | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.3>1.15; veh 1.2>1.15; can 1.15>1; pis 3>5; smg 3>5; rif 2>3; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter | 2026-11-18 | mg 3>4; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| vehicle_supporter_single | 2026-11-18 | mg 3>4; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman | 2026-11-18 | hp 100%>200%; sta 100%>150%; tank 1.2>1.1; veh 1.2>1; can 1.1>0.95; pis 3>4; smg 3>4; mg 3>4; rif 2>3; rl 2>1; mel 3>4; tg 5>4 | crew-remap-20261118, held-remap-20261118 |
| vet_tankman2 | 2026-11-18 | hp 150%>200%; sta 100%>150%; tank 1.3>1.15; veh 1.2>1.15; can 1.15>1; pis 3>5; smg 3>5; rif 2>3; rl 2>1; mel 3>4 | crew-remap-20261118, held-remap-20261118 |

## 6. Bug fixes in cards, vehicles and props

Date 2026-11-18. Commit cf7c41bd5.

### 6a. Squad cards (set/multiplayer/units)

Undo tag: fixes-20261118b. Costs and sizes did not change unless stated.

| Card (side) | Field | Old -> new | Why |
|---|---|---|---|
| ssvts_44 (ger_ss) | members | extra broken member "mp/ger_ss/1206" -> removed | bug: 6-type card macro used for 5 member types; the charge value became a member |
| elites_44 (ger_ss) | members | extra broken member "mp/ger_ss/607" -> removed | same bug |
| gebirgs_42 (ger_ss) | members | extra broken member "mp/ger_ss/06" -> removed | same bug |
| elite3 (jap) | member | elite_rifle2 -> elite_takasago_rifle2 | bug: wrong breed name |
| Bersaglieri_Mot (axis_minor) | member | axm_bersaglieri_mgun -> axm_ita_bersaglieri_mgun | bug: wrong breed name |
| riflemans, riflemans_2, riflemans_3 (jap, 1944-45) | MG team | jap_mgun2 / jap_mgun2_asst / jap_mgun2_ammo (Type 96) -> jap_mgun / jap_mgun_asst / jap_mgun_ammo (Type 99) | owner rule; costs 163 / 145 / 145 kept |
| soldiers.set price rows | rows | mp/jap/mgun3_ammo and mp/jap/mgun3_asst -> removed (breeds removed too) | unused breeds |

### 6b. Vehicles and props (entity)

| Unit | Field | Old -> new | Why | Undo tag |
|---|---|---|---|---|
| fiat35_art, fiat35_bomb, fiat35_inf | include | missing ammo_ita.inc -> resupply_generic.inc (as fiat626) | bug: the trucks had no resupply | fixes-20261118 |
| properties/resupply_generic.inc | defines | missing -> vanilla para_ammo, truck_ammo, truck_ammo_art restored | bug: undefined macros | fixes-20261118 |
| crate8_art, crate8_inf | resupply extender | none -> "supply_zone": radius 6, resupplyPeriod 3, limit 75 (inf), item maxima as vanilla | side effect of the line above | fixes-20261118 |
| 23 jungle, palm, mangrove and tsuga trees (jungle_lian_*, jungle_new_18..20, mangra_new_03, pacific_palm_new_01..04, palm_jungle_new_001..004, tsuga_new_01..04) | include and prop | missing tree_q.inc -> tree.inc, prop tree_q -> tree (as sibling trees) | bug: missing include | fixes-20261118 |
| sdkfz301wanze | shield extender | `(mod "not_mp" {on})` -> removed | reason not recorded; effect in "Not determined" | git only |
| nimrod | driver boarding path end | seat_sd222_gunner2 -> seat_driver_car | bug: driver path ended in a gunner seat [I] | git only |
| m1139 | one reverse boarding anim end | emit_tank_0 -> emit_tank_2 | reason not recorded; effect in "Not determined" | git only |

The three "git only" edits were in the files before the first macrostd step (its undo copy already has them). They are not covered by the "verify PASS" notes.

## 7. Data fixes made with the localization work

Date 2026-11-18. Commits f6742dc60, 16ef488c9, 353b75b28. Undo: git only (the cardrename-20261118 folder holds the renames).

| Unit / item | Field | Old -> new | Why |
|---|---|---|---|
| t20_fin | MG ammo in box | "ammo 7x54" 500 -> "ammo dt29_mag" 1260 | bug: ammo did not fit the DT |
| t34_3_fin_vet | MG ammo in box | "ammo 7x54" 2000 -> "ammo dt29_mag" 1890 | same |
| fiat35 | ammo box | "ammo_box_inf_ita" 5 -> "ammo_box_inf_axm" 2 | bug: box type; new stuff capacity/ammo_box_small_axm |
| np_sdkfz251_hun | grenades in box | "brandflasche" 10 -> "molotov_coctail" 10 | bug: item name |
| soldiers.set price row | breed path | mp/ger/ss_vet_sniper (no such breed) -> mp/ger_ss/ss_vet_sniper (level_20: cp 4.55, score 100, cw 0.5) | bug: the breed had no price row |
| soldiers.set price row | breed path | mp/jap/light_mortar_assist -> mp/jap/light_mortar_asst (level_29: cp 0.6, score 8) | same |
| soldiers.set price rows | rows | jap__type99_at and "mp/ger/f" -> removed | bogus rows |
| vehicles.set light_mortar_eng | crew | eng_light_mortar_assist:2 -> :1 (cost 170 / 140 unchanged) | team size fix |
| hero7_jap (jap) | member n2 | vehicle_supporter -> jap_elite_vehicle_supporter (type4_200mm_elite crew) | bug: wrong side |
| hero_jap_elite_aa (jap) | member n1 | elite_vehicle_supporter -> jap_elite_vehicle_supporter | same |
| 9 game presets (battle_zones, combat, presets*.inc) | unitLimits | "only-one=1,super_persh=1" -> "only-one=1;super_persh=1" | bug: wrong separator; the super_persh=1 limit likely starts to apply [I] |

Card renames ("(side)" and "hero_" names), the bot script name lists and the localization split changed no values (see the identical section).

## 8. SDK auto fixes

Date 2026-11-17. Commit 19487b2b2 "sdk auto fixes". Undo: git only.

| Item | Field | Old -> new | Why |
|---|---|---|---|
| set/material.set ice, water | ricochet `{angle}` table | {1 2}{10 20}{30 45}{45 60} -> {1 1}{10 10}{30 30}{45 45} | not recorded |
| set/material.set ground | ricochet `{angle}` table | {1 10}{2 15}{3 20}{4 25}{5 30}{10 40}{30 45}{45 60} -> {1 1}..{45 45} (identity) | not recorded |
| map 3v3_brettevillette combat.mi | environment | {Environment "multi/multi_01"} -> removed | not recorded |
| map 4v4_merville captureflag.mi | environment | {Environment "multi/multi_01"} -> removed | not recorded |
| map 6v6_desert_plains test.mi | environment | "multi_desert/multi_05" -> "multi/multi_05" | not recorded |

The rest of this commit changed no values (see the identical section).

## Changes checked as value-identical (no gameplay effect)

Method: each mod snapshot was expanded (macros, includes, `.presets`, mod over vanilla) with tools/macrostd/expand.js and compared token by token, unless stated.

| Change | Undo tag | How identity was checked |
|---|---|---|
| macrostd steps fmt, indent, dead, names, share, params, header, index, volumes, samedef | macrostd-20261118, macrostd-20261119 | macrostd verify PASS per step (notes); my expansion diff 4460f4dfd -> cf7c41bd5 shows only the fixes in topics 5 and 6 plus the three git-only edits in 6b |
| macrostd steps breed, kit, tiers, vet, guns | macrostd-20261118 | as above; all breed differences in that commit are explained by the remap rules or kit fixes |
| macrostd buylist (squad cards to macros) | macrostd-20261118 | card-level diff of the expanded units_4x.set roots: only the card fixes in 6a differ |
| cleanup | cleanup-20261118 | breed expansion before / after: 0 breeds differ |
| pass9, pass9b | pass9-20261119, pass9b-remap-20261119 | breed expansion 57b45f09b -> 990aa6048: only the 12 grenade-name breeds differ |
| vetguns (`{from}` rebuild of vet and elite guns) | vetguns-20261119 | resolver over 1356 stuff files: 8112 fields same, 0 differ |
| grenade names, word order only (12 names) | grenade-names-20261119 | item tags ignore word order (`modweb/refcheck/checker.md:11`) |
| price comment lines and price_model.inc | pricecalc-20261119, pricecalc-20261119b, pricemodel-20261119 | comments only; price_model.inc is included by nothing; unit expansion identical |
| card renames ("(side)", "hero_") and bot name lists | cardrename-20261118 (in `robz realism mod 1.31.0.arsenal-undo/`) | card content identical; bot.data.lua / bot.units.lua lines differ only in the renamed names |
| localization split and text fixes | lngsplit-20261118 (in `robz realism mod 1.31.0.arsenal-undo/`) | text only |
| stray `)` removed (blitz3_6eng, blitz3_6f, np_sdkfz250_1, 150mm_stuh43, 37mm_l40, 7 hero vehicle sets) | fixes-20261118, git only | the reader drops a stray `)` (tools/lib/sdlx.js:385) |
| sdkfz303 duplicate `{vision "tank_driver"}` removed | git only | last vision wins (src/game/entity/eActorVisor.cpp:110-113), "none" both times |
| fx particle lines, thunder sequence_dust, new .mtl files, logo.dds, rifle_cartridge_fra entity, guzzi shadow include | git only, fixes-20261118 | visual only |
| missing item count vs count 1 (e.g. `{item "grenade m24"}` -> `{item "grenade m24" 1}`) | macrostd | treated as the same [I]: the item gives 1 when no count is set |

## Not yet loaded in the game

Nothing in this file has been loaded or tested in the game. No game.log was read for any of these changes. Every entry is checked only against the data (git diffs and macro expansion). The notes say the same for the remap, the vet rules and the price model. The small shovel for every breed and the 60 mm call-in price (3a, 3b) are not loaded in the game either: no spawn test, no buy test.

## Not determined

| Item | What is unknown | What would settle it |
|---|---|---|
| material.set ricochet tables (topic 8) | why they were set to identity, and how much ricochet changes | the owner or the SDK tool log; an in-game shot test on ground, ice and water |
| map environment edits (topic 8) | what the three maps look like now (light, weather) | load each map in the game |
| ss_vet_sniper and light_mortar_asst price (topic 7) | what these two breeds cost before they had a price row | engine code for a breed with no price row, or the buy menu in a game on the old data |
| unitLimits separator (topic 7) | whether the "," form already worked, so whether super_persh=1 is a new limit | the engine parser for unitLimits, or an in-game buy test |
| 4 bare grenade names (topic 4) | whether a vanilla item also carries m24x5, oto_mod35, molotov_coctail or ccm34smoke without the "grenade" tag; in the mod only "X grenade" items carry them | scan vanilla set/stuff for those names |
| mosin_s_vet and m1903a4_vet bolt tags (topic 2) | mosin_s_vet now has bolt_r140 (inherited) and bolt_r105 (own); which one the game uses | engine code for repeated {tag} in a `{from}` chain, or an in-game cycle time check |
| sdkfz301wanze shield (topic 6b) | effect of removing `(mod "not_mp" {on})`: the shield likely no longer starts deployed outside MP [I] | in-game check in single player |
| m1139 boarding animation (topic 6b) | whether emit_tank_2 is the right animation for that exit | in-game boarding test |
| tree include fix (topic 6b) | how the 23 trees behaved with the missing include (props, collision, falling) | in-game check on a jungle map |
| human_full_test.inc closer (fixes-20261118) | nothing in the mod includes this file, so likely no effect; vanilla use not checked | grep vanilla data for human_full_test |
| small shovel in a full kit (topic 3a) [T] | usa_elite_101st_para4 fills its 60 cells, so the shovel is likely dropped silently unless the random wp round count is 0; the fit was worked out from engine code and stuff sizes, not seen in the game | spawn the breed several times and open its inventory |
| level_93 CP (topic 3b) | the model now says CP 5 for the 60 mm call-in; the breed's real CP is still 2.0 | owner: should the game value become 5 too |
| give_chance `-1 2` (pre-existing, not changed) | the 12% kit chance draws a negative count for about 37% of soldiers; what the game does then | in-game spawn test |
| everything in topic 0 (2026-11-28) | not loaded in the game on either exe; the year folder ids and the (mod "price") lines have never run on retail | boot both exes, buy the pilot cards, a sequence six times, an officer card; time a regular against a veteran K98 |
| 1940-43 officer cards at cost 0 | only limit is charge 150, no fore delay, oficer cp -20 against -10 for 1944-45 | owner: bring cooldown, fore and CP in line with 1944-45 or leave |
| type89_section cost 100; knee mortar buy 1 at 40; em3_vet | model says 143; model says 20; em3_vet prices below em3 (16.4 against 18.4) | owner ruling per item |

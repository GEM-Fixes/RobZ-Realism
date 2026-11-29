Last updated: 2026-11-29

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

0zs. Class tags for the classless rounds; HE of 183 mm and up and HE rockets get classes; AZh ampoule fire only (2026-11-29)
0zr. Named error alerts in scripts: three run-time ROBZ-ALERT lines, static checks, a standing rule (2026-11-29)
0zq. Spall and shell-hit crew kills only on body, turret and engine hits; the mantlet counts as turret (2026-11-29)
0zp. Canister rounds, US 37 mm and Soviet 45 / 76 mm: carrier and chance rings, loads, targeting (2026-11-29)
0zo. Masses of shells, ammunition and weapons at real values; Goliath 100 kg blast, kill radius held (2026-11-29)
0zn. Duplicate rounds merged, AA speeds, short Soviet 76 mm own rounds, QF 3.7-inch solid shot and SAP (2026-11-29)
0zm. Big-calibre solid shot: new class shell_big_no_filler for the 25-pdr and 3.7-inch AP shot (2026-11-29)
0zl. Rounds audit follow-up: Littlejohn Daimler, 1944 hero cards, Italian EP 70 mm, KwK 37 smoke, GoH scales (2026-11-29)
0zk. Blast test range sub-mod (untested), blast redesign spec and canister study: no mod data changed (2026-11-29)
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
robz_fire_stowage_missing, robz_blast_wear_class_missing.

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

Owner (2026-11-29): "Spall should be limited to body, engine, and turret hits". Later the same day: "For the mantlet
set / 1 yes", answering "Should a hit on the gun mantlet count as a turret hit for spall? ... I recommend counting it
as turret, since it is the turret's front armour. Choices: count as turret, or keep excluded everywhere." Then (wave 4):
"The mantlet is not excluded it should be always considered the turret"
Status: loose tree only, not run in the game. Final state below: a mantlet hit counts as a turret hit, for the gated
rows and for the older turret spall rows.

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

## 0zp. Canister rounds: US 37 mm, Soviet 45 mm and 76 mm (design C: carrier and chance rings)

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

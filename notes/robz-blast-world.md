# RobZ Realism 1.31.0 - blast destruction of world entities

    Date     2026-11-29
    Scope    every non-unit map entity: buildings and parts, walls, fences, bunkers, field
             fortifications, bridges, railway, trees, bushes, hedges, props, barrels, fuel,
             ammo boxes, mines, sandbags, trenches. Vehicles, guns and soldiers: other note.
    Method   read-only. Engine source (C:\dev\as64\src\game\...) for the receiving model;
             mod files (E:\RobZ Realism\robz realism mod 1.31.0\resource) set against the
             base game files (extracted from gamelogic.pak and entity c1/c2/e1/e2.pak to
             E:\arsenal-tmp\blast\world\base). Roster built with tools/lib/sdlx.js (mod
             first, then base defs the mod does not replace). Distances computed from the
             layer formulas by E:\arsenal-tmp\blast\world\dist.js.
    Status   NOT RUN IN THE GAME. Every distance and break count is computed, not seen.
    Tags     [V] read in a file   [I] inferred   [T] needs a game run
    Uses     robz-filler-audit-guns-small.md and the other filler notes for shell values.

--------------------------------------------------------------------------------------------

## 1. What I found in one screen

- Blast destruction is NOT uniform. The mod lowered the generic building armour default
  (`armor_medium`, also the file default) from T10/D25 to T2.5/D15 but left the house
  macros at T6 and armor_heavy at T6/D20. Result: 1,100+ concrete/steel parts on the
  default (walls, bridges, railway, concrete fences, some bunker ruins) take damage from
  a hand grenade, while 1,465+ concrete house parts on house_*/armor_heavy do not. [V]
- The base order is inverted: base default T10 was harder than house_* T6; mod default
  T2.5 is softer. The base "adjustable" macros (fence_wood T5, post T4, sandbag T4,
  wires T4) were not rescaled, so a wooden fence now starts taking damage later than a
  concrete wall. [V]
- Same kind, different numbers: sandbags (4/15 vs 2.5/15), concrete bunker ruins (2.5/15
  vs 6/20). [V]
- One part per structure per blast: the multi-part branch (`min_energy 350`) is dead
  code, inherited from base. A big shell next to a house still breaks only one part. [V code, T]
- Trench damage ladder (mod-only fortify.inc) is labelled by calibre but each tier sits
  just above that shell's peak energy: 75 mm scores as ";50mm", 105 mm as ";75",
  150 mm (v14) misses ";155", 203 mm reaches ";203 direct hit" only at d < 0.01 m. [V]
- German 150 mm (filler 12) loses its second layer against every 2.5 test (AT mine,
  sandbag heap, armor_heavy, post): it reaches 1.6-1.8 m there, the 105 mm reaches 2.65 m,
  the other 150 mm 5.55 m. [V data, I effect]
- Mod-new mines (S-mine mine_antipersonnel_ger, 12 grenade_mine_*) have no blast reaction
  class, vanilla AP/AT mines do. [V]
- Barrels: 18 explosive_barrel defs on the thickness-1 default break from E >= 0.2
  (grenade at 5.9 m); barrel_fuel bursts with 15 @6-20 m, larger than the 28 cm rocket.
  Base numbers kept. [V]
- Fine: trees (E>2), bushes (E>0.75), windows, vanilla mine chain, nothing reacts to the
  0.1 outer layer, fuel blasts unchanged from base.

--------------------------------------------------------------------------------------------

## 2. Receiving model (engine)

| step                       | rule                                                                 | where                                          | tag |
|----------------------------|----------------------------------------------------------------------|------------------------------------------------|-----|
| layer energy               | E(d) = E for d < r0, linear to 0 at r1; d = distance to volume entry | game/damage/edamageblastwave.cpp:258           | [V] |
| targets                    | only volumes with "able blast"                                       | edamageblastwave.cpp:270                       | [V] |
| shielding                  | volumes sorted along each ray; a volume that does not break absorbs  | edamageblastwave.cpp:160-195                   | [V] |
|                            | all energy, so it fully shields what lies behind it                  |                                                |     |
| events                     | `blast_hit` once per entity per layer, `blast` once per part/volume, | edamageblastwave.cpp:304-345                   | [V] |
|                            | both carry the raw E; `min_energy` is strict "greater than"          |                                                |     |
| armour sees 5E             | g_energyperblastwave = 5                                             | game/damage/edamage.cpp:17,24,48               | [V] |
| threshold                  | nothing if 5E < T, or if disable_damage_acc                          | game/entity/eGameEntityArmor.cpp:171-190       | [V] |
| damage                     | 5E / D (x armorFactor, 1 for non-actors); integrity = 1 - spot dmg   | eGameEntityArmor.cpp:171-190, 200-215          | [V] |
| break                      | damage >= integrity: spot broken, break_armor value = integrity x D  | eGameEntityArmor.cpp:171-190, ~485             | [V] |
|                            | (does not depend on the shell)                                       |                                                |     |
| default T                  | value, else koef x thickness, else 2/3 x thickness                   | eGameEntityArmor.cpp:217-246                   | [V] |
| default D                  | value, else koef x thickness, else thickness x material blast (=1)   | eGameEntityArmor.cpp:248-277, set/material.set | [V] |
| thickness                  | ray_cast_thickness: box length x steel equivalent x 1000 (geometry)  | eGameEntityArmor.cpp:86-140                    | [V] |
| settings                   | same name merges, later value wins; matched by the volume's first    | eGameEntityArmor.cpp:310-420, 477;             | [V] |
|                            | tag, which is the volume name ("roof*" matches roof1)                | eGameEntityVolume.cpp:49                       |     |
| one part per blast         | blast_one on the broken part sets blast_disable on all other parts   | eEntityStructureRoot.cpp:115-120, 235-255      | [V] |
|                            | for 1 s; parts.inc:49 clears blast_one only if value > 350, but the  | parts.inc:44-61                                | [V] |
|                            | value is <= D (max 20 here), so it never fires                       |                                                | [T] |
| cover change               | a broken part swaps model (change_model), its volume and obstacle    | parts.inc:44-61                                | [V] |
|                            | go with it; what stood behind is no longer shielded                  |                                                | [I] |
| class match                | every word of an interaction class must be in props or be the name   | modweb/interaction/machine.md:4                | [V] |

Accumulation: damage stays on the spot, so several small blasts add up when 5E >= T each
time. A grenade that passes T but not D needs 2-6 hits on the same spot. [V code, T count]

### Mod against base, properties/construction_generic.inc

| macro                       | base T/D (body, roof)     | mod T/D (body, roof)   | line (mod) | tag |
|-----------------------------|---------------------------|------------------------|------------|-----|
| armor_medium (file default) | 10/25, 6/10               | 2.5/15, 2.5/10         | 69-91, 270 | [V] |
| armor_heavy                 | 10/40, 6/10               | 6/20, 6/10             | 94-116     | [V] |
| armor_light (pierce only)   | default 10/25             | default 2.5/15         | -          | [V] |
| armor_house_wood            | 6/25                      | 6/15                   | 154-238    | [V] |
| armor_house_concrete(_light)| 6/25                      | 6/15                   | 154-238    | [V] |
| armor_house_wood_heavy      | -                         | 6/20                   | 154-238    | [V] |
| armor_adjustable family     | same as mod               | roof always 6/10       | 138-152    | [V] |
| hedgehog_big / hedgehog     | 40/60 / 20/30             | same                   | 154-238    | [V] |
| sandbag, sandbag_woodbeam   | 4/15                      | same                   | 154-238    | [V] |
| post / wires / fence_wood   | 4/20 / 4/12 / 5/8         | same                   | 154-238    | [V] |
| fabric / stack / glass      | 2/5 / 2/8 / 1/4           | same                   | 154-238    | [V] |

Macro arguments are ignored (`("armor_medium" args(1.0))`). [V]

Interaction scripts changed by the mod (blast relevant):

| file:line                                   | mod                          | base             | tag |
|---------------------------------------------|------------------------------|------------------|-----|
| flora.inc:56-62 tree falls                  | E > 2                        | E > 1 (base :58) | [V] |
| special.inc:99-104 hedge_bump               | E > 7 delete (added)         | -                | [V] |
| construction/dummy.inc                      | base E>3 test removed        | base :408        | [V] |
| fortify.inc (trench)                        | mod-only ladder, see 3       | -                | [V] |
| special.inc:324-370 fuel blasts             | same as base                 | same             | [V] |

--------------------------------------------------------------------------------------------

## 3. The ladder

### 3a. Shell layers (raw E, radius in m)

| shell                   | macro / source             | L1                | L2                | L3                 | outer      |
|-------------------------|----------------------------|-------------------|-------------------|--------------------|------------|
| hand grenade (pattern)  | grenade pattern            | 1.0 @3.25-6.5     | -                 | -                  | 0.1 @8     |
| M24 / F1 / Mk1          | grenade defs               | 1.3 @2-4.5        | 0.5 @3.5-8.5      | (F1 1.1 @4.5-8, Mk1 1.1 @5-9) |  |
| rifle grenade (k98)     | k98_grenade.fg.ammo:8-11   | 1.0 @3-6          | -                 | -                  | [I] pattern|
| 37 mm (v 1.8)           | fg_minimum_low             | 1.44 @0.1-0.2     | 1 @2.32-4.64      | -                  | 0.1 @5.8   |
| 75 mm (v 3.5)           | fg_minimum                 | 4.025 @0.1-0.2    | 1.2 @4.25-7.65    | -                  | 0.1 @9.35  |
| 105 mm (v 6.5)          | fg_medium                  | 7.475 @0.8-1.0    | 3.6 @2.5-3        | 1.5 @8.05-12.65    | 0.1        |
| 150 mm ger (v 12)       | fg_heavy, bullet150.ger.fg | 12 @0-2           | 2.4 @5.5-6        | 1.5 @11.9-18.7     | 0.1        |
| 150 mm (v 14)           | fg_heavy, bullet150.fg     | 14 @0-2           | 2.8 @5.5-6        | 1.5 @13.3-20.9     | 0.1        |
| 203 mm (v 24.1)         | fg_maximum                 | 24.1 @0-2.5       | 10.8 @7.2-12.05   | 1.5 @19.0-27.6     | 0.1        |
| 28 cm rocket            | nebel.fg.ammo              | 40 @3-8           | 18 @8-15          | 1.2 @25-35         | 0.1 @40    |
| base grenade            | base pattern               | 2.0 @0.5-5        | -                 | -                  | -          |
| base 75 mm              | base fg 3.5                | 4.025 @0.2-0.5    | 1.2 @4.25-7.225   | -                  | -          |

Shell macros: shell/.presets, properties/robz/weapon.inc:33 [V]. Grenade values [V],
rifle grenade pattern may add layers [I].

### 3b. Energy tests on world entities (raw E; armour rule converted: E >= T/5)

| E needed      | what                                        | file:line                                     | tag |
|---------------|---------------------------------------------|-----------------------------------------------|-----|
| 0.13          | barrel thickness 1 (T0.67/D1)               | explosive.inc:750-821, eGameEntityArmor:217   | [V] |
| > 0.2         | windows                                     | windows.inc:71                                | [V] |
| 0.2           | glass (T1/D4)                               | construction_generic.inc                      | [V] |
| > 0.25        | dynamite                                    | explosive.inc:127                             | [V] |
| > 0.3         | flesh part, blast_physics, blast_flattern   | dummy.inc:256, 816, 929                       | [V] |
| 0.4           | fabric (T2/D5), stack (T2/D8)               | construction_generic.inc                      | [V] |
| > 0.5         | small part, ammo_box_small, cord_wood,      | dummy.inc:300, 575, 750; explosive.inc:34-55  | [V] |
|               | kamikaze_bomb                               |                                               |     |
| 0.5           | armor_medium / default / light (T2.5)       | construction_generic.inc:69-91                | [V] |
| > 0.75        | bush crown strip, hedge_bush cover off      | flora.inc:205-226, special.inc:105-121        | [V] |
| > 0.8         | delete_after_blast                          | flora.inc:275-281                             | [V] |
| 0.8           | post, sandbag, wires (T4)                   | construction_generic.inc                      | [V] |
| > 1           | medium part, cabbage                        | dummy.inc:339, flora.inc:305-312              | [V] |
| 1.0           | fence_wood (T5)                             | construction_generic.inc                      | [V] |
| 1.2           | house_*, armor_heavy, all roofs (T6)        | construction_generic.inc                      | [V] |
| > 1.5         | vanilla AP mine (not from a mine)           | explosive.inc:69                              | [V] |
| > 2           | tree falls, hedge_bush delete               | flora.inc:61, special.inc:113                 | [V] |
| > 2.5         | AT mine; sandbag heap stage 1               | explosive.inc:79, special.inc:130             | [V] |
| > 4           | trench +1 (normal), +6 (weak)               | fortify.inc:8, 57                             | [V] |
| 4             | hedgehog (T20)                              | construction_generic.inc                      | [V] |
| > 5           | trench_weak break, trench +3, heap stage 2  | fortify.inc:6, 49; special.inc:127            | [V] |
| > 7 / 7.5     | hedge_bump delete / trench +4               | special.inc:101; fortify.inc:41               | [V] |
| > 8 / 8.5     | big part / trench +6                        | dummy.inc:366; fortify.inc:33                 | [V] |
| 8             | hedgehog_big (T40)                          | construction_generic.inc                      | [V] |
| > 14 / > 24   | trench +8 / trench breaks in one            | fortify.inc:25, 23                            | [V] |

Trench breaks at 11 points; "blasted" clears after 0.3 s
(fortify/combat_capable_check_fortify.inc:24-31). [V]

### 3c. Which tier breaks what (one hit, fresh, open ground)

| shell          | breaks by direct hit / close                                           | does not break                                  |
|----------------|------------------------------------------------------------------------|-------------------------------------------------|
| hand grenade   | glass, fabric, barrels, windows, bushes, ammo boxes; damages default   | any T >= 4 part, trees, mines, trenches         |
|                | parts (2.5/15) without breaking them                                   |                                                 |
| M24            | as above + stack; damages house_* and armor_heavy (5 x 1.3 = 6.5 > 6)  | same                                            |
| 37 mm          | fence_wood, stack at 0.13-0.15 m; first damage on default to 3.5 m     | trees, mines, every T6 part                     |
| 75 mm          | every T <= 6 part at 0.13-0.15 m (armor_heavy on a knife edge,         | hedgehogs, trench break, hedge_bump             |
|                | 5 x 4.025 = 20.1 vs D20), trees, AP/AT mine, heap stage 1              |                                                 |
| 105 mm         | T <= 6 to 2.6-2.9 m, hedgehog to 0.8 m, trench_weak, heap stage 2      | hedgehog_big, trench in one hit                 |
| 150 mm         | T <= 6 to 5.6-5.7 m (ger: 1.6-1.8 m for T >= 4/D20 rules)              | trench in one hit                               |
| 203 mm         | T <= 6 to 10.9-11.4 m, hedgehog to 9.4 m, hedgehog_big to 1.7 m        | trench in one hit beyond 0.01 m                 |
| 28 cm rocket   | everything to 10-14.6 m, trench in one hit to 5 m                      | -                                               |

--------------------------------------------------------------------------------------------

## 4. Roster

Counts from roster.json / classified.json (E:\arsenal-tmp\blast\world). [V tool count]

| set                                         | count  |
|---------------------------------------------|--------|
| world defs scanned (inventory excluded)     | 10,065 |
|   base                                      |  8,876 |
|   mod-new                                   |  1,107 |
|   mod replaces base                         |     82 |
|   `_x` debris / ruin stage defs             |  3,928 |
| live entities (not debris)                  |  6,137 |
|   with no blast handler (mostly unbreakable |  1,408 |
|   obstacles and model-only props, by design)|        |
| with disable_damage_acc (blast never breaks)|     72 |

Armour source on body settings (all rows):

| source                          | T/D      | rows  |
|---------------------------------|----------|-------|
| armor_heavy                     | 6/20     | 1,615 |
| armor_medium                    | 2.5/15   | 1,027 |
| no macro (file default)         | 2.5/15   |   823 |
| armor_light                     | 2.5/15   |   325 |
| armor_house_wood                | 6/15     |   202 |
| armor_house_concrete_light      | 6/15     |   171 |
| armor_house_concrete            | 6/15     |   134 |
| thickness default (thk 17)      | 11.33/17 |   446 |
| thickness default (other)       | 2/3 thk  |   146 |

Material against threshold, live building parts:

| kind / material                 | 2.5/15 (grenade damages) | 6/15 or 6/20 (grenade-proof) | tag |
|---------------------------------|--------------------------|------------------------------|-----|
| concrete wall / building parts  | 519                      | 1,185 (6/20) + 280 (6/15)    | [V] |
| concrete bridge parts           | 75                       | -                            | [V] |
| steel railway parts             | 249                      | -                            | [V] |
| concrete fence parts            | 249                      | -                            | [V] |
| concrete bunker ruin parts      | 36                       | mod beton bunkers 6/20       | [V] |
| wooden house parts              | -                        | 6/15 and 6/20                | [V] |

### 4a. Outlier table

| entity                                    | kind         | what it has                       | what its peers have                  | file:line                                        | tag |
|-------------------------------------------|--------------|-----------------------------------|--------------------------------------|--------------------------------------------------|-----|
| concrete walls, bridges, fences (1,100+)  | concrete     | 2.5/15 (default)                  | concrete houses 6/15, 6/20           | properties/construction_generic.inc:69-91, 270   | [V] |
| steel railway parts (249)                 | steel        | 2.5/15, softer than wood houses   | wooden houses 6/15                   | construction_generic.inc:270; railway.inc:32     | [V] |
| fence_wood macro                          | wood fence   | T5/D8                             | concrete fence on default T2.5/D15   | construction_generic.inc:154-238                 | [V] |
| sandbag2, sandbag2_round, bags1, bags2,   | sandbag      | 2.5/15                            | sandbag, sandbag3, woodbeam: 4/15    | entity/construction/... defs (classified.tsv)    | [V] |
| bags_big, bags_big2, dot_sandbags, dot_sack ruins |      |                                   |                                      |                                                  |     |
| dot2_v_ruin                               | bunker ruin  | 2.5/15                            | dot_cannon_ruin, beton bunkers 6/20  | classified.tsv                                   | [V] |
| cover_skirmisher                          | field fort   | armour T4/D2, props trench_weak,  | trench_weak entities break at E>5    | entity/construction/entourage/cover_skirmisher/  | [V] |
|                                           |              | no "trench", no "parts": no break |                                      | cover_skirmisher.def; fortify.inc:4-8            |     |
| base bonfire                              | prop         | has prop "trench" -> trench       | other fire props: none               | base def (classified.tsv); fortify.inc:4         | [V] |
|                                           |              | damage handler                    |                                      |                                                  |     |
| mine_antipersonnel_ger (S-mine, mod-new)  | mine         | no mine_antipersonnel class       | vanilla AP mine E>1.5                | entity/inventory/mine_antipersonnel_ger/*.def;   | [V] |
|                                           |              |                                   |                                      | explosive.inc:57-73                              |     |
| grenade_mine_* (12, mod-new)              | mine/trap    | no blast class                    | vanilla mines react                  | entity/inventory/grenade_mine_*/*.def            | [V] |
| explosive_barrel (18)                     | barrel       | thickness-1 default T0.67/D1      | barrel_fuel on parts 2.5/15          | explosive.inc:750-821                            | [V] |
| barrel_fuel                               | fuel         | bursts 15 @6-20 m                 | barrel_small 7 @3-12, fuel 5 @3-12   | special.inc:324-360                              | [V] |
| massive_building, massive_building_wall   | building     | value > 25 / 40 / 63 tests        | only base entity/service/slicer/     | base building.inc:1-131                          | [V] |
|                                           |              | (value <= D, so >25 needs D > 25) | temple_wall_concrete.def uses it     | (service/ was outside the roster roots)          | [I] |

--------------------------------------------------------------------------------------------

## 5. Faults (one-line fix each, nothing changed)

| #  | fault                                                     | where                                    | why it is wrong                                                   | fix (suggested)                                                       | tag    |
|----|-----------------------------------------------------------|------------------------------------------|-------------------------------------------------------------------|-----------------------------------------------------------------------|--------|
| F1 | default/armor_medium T2.5 below house_* T6                | construction_generic.inc:69-91, 270      | concrete walls/bridges/railway softer than wooden houses          | set armor_medium body threshold to 6 (keep D15), or house_* to 2.5    | [V]    |
| F2 | adjustable macros not rescaled (fence_wood T5, post/      | construction_generic.inc:154-238         | wooden fence harder to start than concrete wall                   | scale them by the same factor as armor_medium (T5 -> 1.25, T4 -> 1)   | [V]    |
|    | sandbag/wires T4)                                         |                                          |                                                                   | or raise F1 so the order holds                                        |        |
| F3 | sandbag variants split 4/15 vs 2.5/15                     | sandbag2*, bags*, dot_sandbags defs      | same kind and material, different threshold                       | add ("armor_adjustable_sandbag") to the 2.5/15 variants               | [V]    |
| F4 | dot2_v_ruin 2.5/15 against 6/20 peers                     | dot2_v_ruin def                          | concrete bunker ruin breaks from a grenade build-up               | give it armor_heavy                                                   | [V]    |
| F5 | multi-part branch dead (`min_energy 350`)                 | parts.inc:49                             | value <= D <= 20, so a big blast breaks one part per second       | test `min_energy 15` (or a fraction of D) instead of 350              | [V][T] |
| F6 | trench ladder one tier low                                | fortify.inc:6-57                         | tiers sit just above the labelled shell's peak E                  | lower each tier below the shell's L1 (5 -> 4, 7.5 -> 7, 14 -> 12,     | [V]    |
|    |                                                           |                                          | (75 mm 4.025 < 5, 105 mm 7.475 < 7.5, 150 mm 14 not > 14)          | 24 -> 23) or fix the comments                                         |        |
| F7 | mod-new mines without blast reaction                      | mine_antipersonnel_ger, grenade_mine_*   | cannot be cleared by shelling; vanilla mines can                  | add "mine_antipersonnel" to their props                               | [V][T] |
| F8 | cover_skirmisher has armour but no break handler          | cover_skirmisher.def                     | never destroyed by blast, unlike every trench_weak peer           | add the "trench" prop (or "parts construction")                       | [V][T] |
| F9 | line comments wrong ("57mm fg protection", "2-3 hits by   | construction_generic.inc:154-238         | 57 mm L1 2.0 x 5 = 10 passes T2.5 and T6; 75 mm breaks in one      | rewrite the comments to the current numbers                          | [V]    |
|    | 75mm")                                                    |                                          | direct hit                                                        |                                                                       |        |
| F10| explosive_barrel on thickness-1 default                   | explosive.inc:750-821, barrel defs       | breaks from E 0.2 (grenade at 5.9 m), far softer than barrel_fuel | give the 18 defs an explicit body threshold (e.g. armor_adjustable    | [V]    |
|    |                                                           |                                          |                                                                   | _stack 2/8)                                                           |        |

## 6. Design questions (one line each)

- D1 German 150 mm (v12) L2 2.4 just under every 2.5 test: intended, or should v be 12.5+?
- D2 75 mm against armor_heavy is 20.1 vs D20: one direct hit breaks it, v 3.4 does not. Keep?
- D3 barrel_fuel bursts 15 @6-20 m, breaking default parts out to about 17 m. Base value; keep?
- D4 bonfire picks up the trench handler through its "trench" prop. Wanted (dig-in fire)?
- D5 Single hand grenades damage default walls (2.5/15) and need 3+ hits on the same spot. Intended
  "grenade chips concrete" or a by-product of F1?
- D6 Tree threshold doubled (E>2, base 1): 75 mm fells trees only on a direct hit (0.15 m). OK?

## 7. What is fine

- Trees E>2, bushes E>0.75, delete_after_blast E>0.8, cabbage E>1: graded, consistent. [V]
- Windows E>0.2: any blast in range breaks glass, as expected. [V]
- Vanilla AP 1.5 / AT 2.5 mines do not chain off each other (mine source excluded). [V]
- Nothing reacts to the 0.1 outer layer (5 x 0.1 = 0.5 < 0.67 lowest T). [V]
- Fuel blasts (barrel_small, barrels_big1, fuel_scaled, fuel, mts-fuel) unchanged from base. [V]
- Hedgehogs 20/30 and 40/60 sit above field shells; only 105+ / 203+ break them. [V]
- Roof setting 6/10 matches roof1, roof2 ... via the name tag. [V]
- railway cistern / tradevan blasts: no def uses them, no effect. [V]

--------------------------------------------------------------------------------------------

## 8. Distance table

Largest distance (m, to the volume entry point, open ground, no shielding, fresh part) at
which ONE detonation breaks the entity ("-" = never). Armour rule: sum of 5E/D over layers
with 5E >= T reaches 1. Event rule: any layer with E > test. Source dist.js / dist.txt.
[V formula, T in game]

| rule                        | Gpat | M24  | 37   | 75   | 105   | 150g  | 150   | 203   | 28cm  | bGren | b75  |
|-----------------------------|------|------|------|------|-------|-------|-------|-------|-------|-------|------|
| A default/medium 2.5/15     | -    | -    | -    | 0.15 | 2.79  | 5.68  | 5.73  | 11.38 | 14.30 | -     | 0.36 |
|   first damage              | 4.87 | 3.53 | 3.48 | 6.23 | 11.10 | 16.40 | 18.40 | 24.70 | 30.80 |       |      |
| B house_* 6/15              | -    | -    | -    | 0.15 | 2.79  | 5.68  | 5.73  | 11.38 | 14.30 |       |      |
|   first damage              | -    | 2.19 | 0.11 | 4.25 |       |       |       |       |       |       |      |
| C armor_heavy 6/20          | -    | -    | -    | 0.13 | 2.65  | 1.79  | 5.55  | 10.93 | 13.91 |       |      |
| D fence_wood 5/8            | -    | -    | 0.13 | 0.17 | 2.86  | 5.79  | 5.82  | 11.60 | 14.61 | 1.40  |      |
| E post 4/20                 | -    | -    | -    | 0.13 | 2.65  | 1.86  | 5.55  | 10.93 | 13.91 |       |      |
| F sandbag 4/15              | -    | -    | -    | 0.15 | 2.79  | 5.68  | 5.73  | 11.38 | 14.30 |       |      |
| H glass 1/4                 | 3.90 | 3.85 | 2.78 | 5.38 | 10.19 | 15.07 | 16.84 | 22.98 | 28.33 |       |      |
| I fabric 2/5                | 3.25 | 3.53 | 2.32 | 4.81 | 9.58  | 14.16 | 15.83 | 21.82 | 26.66 |       |      |
| J stack 2/8                 | -    | 2.38 | 0.15 | 0.19 | 2.94  |       |       |       |       |       |      |
| K hedgehog 20/30            | -    | -    | -    | -    | 0.83  | 1.00  | 1.14  | 9.38  | 12.66 |       |      |
| L hedgehog_big 40/60        | -    | -    | -    | -    | -     | 0.00  | 0.28  | 1.67  | 10.33 |       |      |
| M barrel thk1 0.67/1        | 5.85 | 6.50 | 4.17 | 7.08 | 12.03 | 17.79 | 19.88 | 26.48 | 33.33 |       |      |
| base armor_medium 10/25     | -    | -    | -    | -    | 0.94  | 1.56  | 1.68  | 9.82  | 13.05 |       |      |
| base armor_heavy 10/40      | -    | -    | -    | -    | 0.88  | 1.06  | 1.25  | 8.49  | 11.88 |       |      |
| tree E>2                    | -    | -    | -    | 0.15 | 2.72  | 5.58  | 5.64  | 11.16 | 14.22 |       |      |
| bush E>0.75                 | 4.06 | 3.05 | 2.90 | 5.52 | 10.35 | 15.30 | 17.10 | 23.27 | 28.74 |       |      |
| hedge_bump E>7              | -    | -    | -    | -    | 0.81  | 0.83  | 0.99  | 8.93  | 12.27 |       |      |
| sandbag heap stage 1 E>2.5  | -    | -    | -    | 0.13 | 2.65  | 1.58  | 5.55  | 10.93 | 14.02 |       |      |
| sandbag heap stage 2 E>5    | -    | -    | -    | -    | 0.86  | 1.16  | 1.28  | 9.82  | 13.05 |       |      |
| AP mine E>1.5               | -    | -    | -    | 0.16 | 2.79  | 5.68  | 5.73  | 11.38 | 14.41 | 1.62  |      |
| AT mine E>2.5               | -    | -    | -    | 0.13 | 2.65  | 1.58  | 5.55  | 10.93 | 14.02 |       |      |
| windows E>0.2               | 5.85 | 6.50 | 4.17 | 7.08 | 12.03 | 17.79 | 19.88 | 26.48 | 33.33 |       |      |
| trench damage E>4           | -    | -    | -    | 0.10 | 0.89  | 1.33  | 1.42  | 10.27 | 13.44 |       |      |
| trench_weak break E>5       | -    | -    | -    | -    | 0.86  | 1.16  | 1.28  | 9.82  | 13.05 |       |      |
| trench one-hit E>24         | -    | -    | -    | -    | -     | -     | -     | 0.01  | 5.00  |       |      |

Columns: Gpat = hand grenade pattern 1.0 (rifle grenade 1.0 @3-6 is almost the same),
150g = German 150 mm v12, bGren / b75 = base game grenade and 75 mm for comparison.

Rows that look wrong:

- A vs B vs C: identical break distances but A takes damage from every grenade while B/C
  do not; A holds concrete walls, bridges and railway (F1).
- C, E, AT mine, heap stage 1 under 150g: 1.6-1.9 m, shorter than 105 mm (2.65 m) (D1).
- D fence_wood: breaks from 37 mm and the base grenade, A (concrete) does not (F2).
- M barrel: breaks farther than glass and as far as windows from every shell (F10).
- trench rows: 75 mm only scores at 0.10 m, the one-hit tier is reachable by the 28 cm
  rocket only (F6).
- base armor_medium/heavy rows show how far the mod moved buildings: break distance for
  105 mm grew from 0.9 m to 2.8 m, for 75 mm from none to 0.15 m. [I intent]

--------------------------------------------------------------------------------------------

## 9. Not verified

- Nothing was run in the game. All distances, hit counts and break events are [T].
- One-part-per-blast (F5) read from code; the 1 s blast_disable window not seen. [T]
- Geometry thickness (ray_cast_thickness) rows not converted to numbers; they depend on
  each model's volume box. [I]
- Shielding: the table assumes open ground; a wall in front absorbs everything until it
  breaks. [V code, T]
- Contact triggers of the mod-new mines (F7) not checked; only the blast class is missing. [T]
- Rifle grenade pattern ("pattern riflegrenade_ammo") may add layers; only the ammo file
  was read. [I]
- Kind and material come from def paths and props with a regex classifier; a few rows
  may sit in the wrong kind. [I]

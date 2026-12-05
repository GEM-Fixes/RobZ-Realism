# RobZ gun damage volumes (towed guns and mortars: how they die, and the check of every gun)

Date:    2026-12-05 (job cannonvol)
Trigger: owner, 2026-12-05: "Also check that all cannons have proper volume placement so that they die consistently"
Scope:   RobZ Realism 1.31.0, 138 defs: 121 under resource/entity/-vehicle/cannon, 17 under -vehicle/mortars.
         Left out: wreck defs (/x/) and machine gun stands (bredaM31, browning, vickers_stan, maxim, mg34, mg42,
         dshk, degtyarev, maxson, type1hmg and the like). Tanks are not in scope.
Status:  every in-game effect below is [T]: nothing was run in the game. File reads [V], engine code reads [V code].
Tags:    [V] read in the files or engine source   [I] inferred   [T] needs a game test
Open:    robz-open-items.md N-232. Records: E:/arsenal-tmp/wave23/cannonvol.records.md.
Scratch: E:/arsenal-tmp/wave23/cannonvol. scan.js reads every def with the tools armordiff, armorsim and
         scenecache; fnd.js applies the checks; gen.js writes the table in section 5; fix1.js, fix2.js and
         fix3.js made the edits.


## 1. The rule: how a towed gun dies

### 1.1 Which volume counts as what

| Item             | How it works                                                       | Source                       |
| ---------------- | ------------------------------------------------------------------ | ---------------------------- |
| volume to part   | the part is the volume {component}, else its first tag, which is   | [V code]                     |
|                  | its own name                                                       | eGameEntityVolume.cpp:167    |
| volume test      | {if volume "x"} is an exact tag match: the name, or a tag added    | [V code] eIA_If.cpp:203      |
|                  | with {tags}                                                        |                              |
| armour area      | the first area of armor_cannon whose pattern matches the volume    | [V] cannon_armor.ext         |
|                  | name                                                               |                              |
| areas            | turret*, gun* (0.8 x threshold), shield* (blast durability x 3, no | [V] cannon_armor.ext         |
|                  | pierce wear), wheel*, body*, standl* / standr* / stand* (7 mm)     |                              |
| kill volume      | a volume tagged "body" or "turret" (the name itself counts as a    | [V] cannon.inc               |
|                  | tag)                                                               |                              |
| turret_repair    | able clear for touch, bullet and blast: never hit                  | [V] cannon.ext               |
| tags only        | adding {tags "body"} does not move a volume to another armour area | [V code]                     |
|                  | or thickness                                                       |                              |

### 1.2 What each kind of hit does

| Hit                | On volume                | Outcome                                      | Source                |
| ------------------ | ------------------------ | -------------------------------------------- | --------------------- |
| HE blast breaks    | tagged body or turret    | "explosion": over the robz_nx_check gate the | [V] cannon.inc        |
| armour             |                          | ammunition goes up; under it robz_nx_burnout | do_armor_break,       |
|                    |                          | gives the quiet wreck "Knocked out". Small   | vehicle.inc           |
|                    |                          | guns and mortars stay under the gate.        |                       |
| HE blast breaks    | gun* area                | the gun part breaks: out of action until     | [V] cannon_armor.ext  |
| armour             |                          | repaired                                     |                       |
| HE blast breaks    | any other volume         | nothing beyond the overload effects          | [V]                   |
| armour             |                          |                                              |                       |
| HE blast overload  | whole gun                | shield bones torn, wheels flat or torn,      | [V] cannon.inc on     |
|                    |                          | trail legs torn; upper carriage thrown only  | blast overload        |
|                    |                          | above E 9                                    |                       |
| AP pierce          | standl, standr, wheell,  | nothing (wheels, trail legs, outriggers)     | [V] damage_cannon_    |
|                    | wheelr, numbered legs    |                                              | process_pierce        |
|                    | and wheels, tag wheel,   |                                              |                       |
|                    | the names of fix 3       |                                              |                       |
| AP pierce          | tagged gun               | gun destroyed (gun_brake x 0.5) or broken    | [V]                   |
| AP pierce          | anything else: body,     | smoke, crew kill rolls (0.5 per pair),       | [V]                   |
|                    | turret, shield*, other   | contusion with crew thrown off, gun break    |                       |
|                    | volumes                  | 0.3                                          |                       |
| AT rifle (ptr)     | any                      | all rolls 0                                  | [V]                   |
| crash or ram       | tagged body, over the    | quiet wreck                                  | [V] robz_crash.inc    |
|                    | effector speed           |                                              | robz_crash_hit        |
| bullets            | crew                     | crew hit directly; a shield stops what its   | [V]                   |
|                    |                          | thickness stops                              |                       |
| body part broken   | component body           | vehicle.inc on break: stat_break, the gun    | [V]                   |
|                    |                          | counts as killed                             |                       |

So a gun dies consistently when:
1. a kill volume (tag body or turret) holds the visible carriage, from every side;
2. no kill volume is zero size, empty, or hidden inside another volume;
3. wheels and trail legs do nothing when an AP shot goes through them, whatever the model names them;
4. the barrel has a volume tagged gun, so AP and HE can put the gun out of action;
5. guns that share a model share the same volume set.


## 2. How the check was made

Each def was loaded with its model (scene cache), its armour (armordiff vehicleArmor) and the hit filter
(armorsim). For every volume: role, size, centre, mesh vertices inside, whether another volume swallows it.
For every side (front, left, right, rear, top) a ray was cast at every mesh vertex: what it hits first, whether
a kill volume lies on its path, and whether an HE burst there lands within 1 m of a kill volume (column "he" in
section 5, the lowest side). Checks:

| Code | Rank | Check                                                                                                |
| ---- | ---- | ---------------------------------------------------------------------------------------------------- |
| A2   | a    | every kill volume is zero size, empty or swallowed: the gun cannot be wrecked                        |
| B1   | b/d  | one kill volume is zero size, empty or inside another volume (d when the gun has others)             |
| B2   | b    | one kill volume fills more than a quarter of the whole gun box                                       |
| B3   | b    | a volume holds no mesh: an AP shot through empty air rolls crew deaths                               |
| C1   | c    | wheels tagged wheel with names the AP rule did not skip: AP through them rolled crew deaths          |
| C1s  | c    | trail legs with names the AP rule did not skip                                                       |
| C2   | c    | two defs on one model with different volume figures                                                  |
| C3   | c    | a carriage volume with no kill tag where like guns have one                                          |
| C4   | c    | the gun volume covers less than 60 % of the barrel mesh [I] (the gun bone mesh may hold the cradle)  |
| C5   | c    | no volume tagged gun                                                                                 |
| D1   | d    | a side volume at 0 mm, empty or inside another (inventory, limber, inner parts)                      |
| D2   | d    | a mesh less than half inside any volume: shots there pass through to the next volume                 |


## 3. What was changed (2026-12-05, all [T])

Tags, components and script names only: no thickness, no armour area, no model file changed, so no BALANCE.md
topic. Each line carries a comment dated 2026-12-05 with the owner quote and the old state.

### 3.1 Defs (fix1.js)

| Gun (def)                    | Volume             | Now                          | Why (was: no tag, no component)   |
| ---------------------------- | ------------------ | ---------------------------- | --------------------------------- |
| 20mm_breda_1935              | stanina            | tag body, component body     | base cylinder swallowed the body  |
|                              |                    |                              | slab: no blast could wreck it     |
|                              |                    |                              | (A2)                              |
| 20mm_breda_1935              | turret1_1, _2, _3  | tag turret, component turret | upper carriage plates             |
| 2cm_flak38, 2cm_flak38_fix   | turret2            | tag turret, component turret | upper carriage box, 283 vertices  |
| 2cm_flakvierling38, _fix     | turret1, turret2   | tag turret, component turret | upper carriage, 672 and 284       |
|                              |                    |                              | vertices                          |
| 2cm_flakvierling38, _fix     | body1 .. body4     | component body added         | tagged body but linked to no part |
|                              |                    |                              | (was: tags body, no component)    |
| np_ml20                      | body1, turret2     | body / turret, with          | carriage rod and upper carriage   |
|                              |                    | component                    | box                               |
| raketenwerfer                | body2              | tag body, component body     | carriage box, 205 vertices        |
| skoda_75mm_gebirgskanone     | body1              | tag body, component body     | upper carriage 1.1 x 1.63 x 1.47  |
|                              |                    |                              | m                                 |
| swg41                        | body1              | vol_body_part_lower          | left trail rod, the mirror of     |
|                              |                    |                              | body2                             |

### 3.2 Script: resource/set/interaction_entity/cannon.inc, damage_cannon_process_pierce

fix2.js: new line `else volume "wheel" ;do nothing` after stand_front. 89 guns name their wheels wheelleft and
wheelright (morser18 and 17cm_kanone wheelleft1, wheelright1), all tagged wheel. An AP shot through them fell to
the crew branch (smoke, crew kill rolls, gun break) while guns with wheell / wheelr got nothing. Now every wheel
tagged wheel does nothing on AP, as owner answer 102.2 set for the numbered wheels.

fix3.js: 17 more names that are trail legs, outriggers, mortar legs or cart wheels now do nothing on AP:
standl1_1, standl2_1, standr1_1, standr2_1 (oerlikon), standl1_a, standl2_a, standr1_a, standr2_a (vickers),
support01 .. 03 (20mm_breda_1935), sup1, sup2 (nebelwerfer41, _2), noga_l, noga_r (sgrw_34, _vet,
ml_3_inch_mk_ii), wheelleft, wheelright without the wheel tag (pm_38, pm_38_vet, sgrw_42, sgrw_42_vet). Names
only, no tags added, so the leg tear script and robz_tear_no_bone are not touched.

No alert: the new lines do nothing, so nothing unexpected can happen in them. ialint after both: no finding in
cannon.inc (9 findings in the mod, all in other files, same as before).

### 3.3 Rescan after the fixes

A2 2 -> 1 row, C3 22 -> 8 rows. C1 (89) and C1s (2) are settled by the script; fnd.js still counts them because
it reads names, not the script. One new B2: skoda body1 (section 4.2).


## 4. Listed, not changed

### 4.1 Rank a: cannot be wrecked, or only from one side

| Gun              | Finding                                              | Way out                                    |
| ---------------- | ---------------------------------------------------- | ------------------------------------------ |
| solothurn_hun    | the only kill volume (body, 1.57 x 0.09 x 0.08 m)    | DONE 2026-12-05 (owner: "Yes fix           |
|                  |                                                      | solothurn"): gun volume tagged body [T].   |
|                  | lies inside the gun box: a blast never reaches it    | body. Model: move body out of the gun box. |
|                  | [I]; the gun breaks, the gun never wrecks            |                                            |

### 4.2 Rank b: dies far too easily, or empty hit boxes

| Gun                          | Finding                                            | Way out                          |
| ---------------------------- | -------------------------------------------------- | -------------------------------- |
| np_52k, np_52k_43,           | kill volume body is 4.05 x 0 x 0.35 m (zero        | model (owner question 2). No     |
| np_52k_43_guard              | width); body1 (0.75 m cube, untagged) holds 12     | sure def fix; the turret still   |
|                              | vertices, the body1_left and body1_right meshes    | kills.                           |
|                              | are 0 % covered                                    |                                  |
| 37mm_flak_36, _fix           | turret1 (1 vertex) and turret2 (0) are boxes in    | model (owner question 2). Not    |
|                              | empty air: AP through them rolls crew deaths       | tagged on purpose.               |
| skoda_75mm_gebirgskanone     | body1 (now body) is 30 % of the whole gun box: a   | fits the gun (the upper carriage |
|                              | blast on the upper carriage wrecks it, as on other | is most of a mountain gun); game |
|                              | guns [I]                                           | check                            |

### 4.3 Rank c: like guns behave differently

| Gun                            | Finding                                            | Way out                        |
| ------------------------------ | -------------------------------------------------- | ------------------------------ |
| np_ml20                        | turret1 sits on the shield bone (area turret, 7    | kept: a shield is not a kill   |
|                                | mm), left untagged                                 | volume on any other gun        |
| 2cm_flakvierling38, _fix,      | no volume tagged gun (flakvierling gun_rot1 and    | model (owner question 2); AP   |
| 5_cm_granatwerfer_36           | gun_rot2 sit inside turret1)                       | breaks the gun only by the 0.3 |
|                                |                                                    | roll                           |
| 155gpf / type_89               | same model; barrel 53 / 52 mm, wheels 6 / 0.5 mm   | figures of the armour jobs,    |
|                                |                                                    | not placement: the volume sets |
|                                |                                                    | match                          |
| morser18 / 17cm_kanone         | same model; barrel 67 / 59 mm                      | as above                       |
| 27 defs (C4)                   | gun volume covers under 60 % of the barrel mesh    | model (owner question 2); game |
|                                | [I], in %: type2_20mm_stand 10, pak57 15, leig18   | check on the worst             |
|                                | 17, np_ml20 21, sig33 22, karlthor 29, cannone9053 |                                |
|                                | 31, pak36 family 40, pak44 41, cannone7527 42,     |                                |
|                                | m115 43, longtom 46, skoda 47, breda 49, bofors,   |                                |
|                                | flak18, qf6 family, m1_57mm 54, vickers 57,        |                                |
|                                | flakvierling 0                                     |                                |
| 15_cm_sig33                    | shield volume covers 28 % of the shield mesh; the  | model (owner question 2); it   |
|                                | upper carriage has no kill volume of its own, the  | still dies: a kill volume lies |
|                                | body volume lies low                               | on 23 % of front paths         |

### 4.4 Rank d: cosmetic

| Gun                                          | Finding                                                              |
| -------------------------------------------- | -------------------------------------------------------------------- |
| flak18a, flak36a, _fin, _vet, longtom_155mm, | inventory volume at 0 mm and / or inside body1                       |
| _vet, m115, m115_vet, bl72                   |                                                                      |
| 155mm_mle1917                                | limber volumes peredok, peredok1 at 0 mm                             |
| pak40, np_pak40, pak40_ger2                  | shieldb inside shield                                                |
| pak43, pak43_vet, qf6, qf6_42, qf6_43,       | turret box inside the shield (the gun has other kill volumes)        |
| m1_57mm                                      |                                                                      |
| karlthor                                     | inbody, engine, inturret inside other volumes                        |
| 2cm_flak38, 37mm_flak_36 (and the            | lafet volumes (trailer platform) carry no kill tag; the rear of the  |
| 2cm_flakvierling38 lafet)                    | 37 mm is mostly trailer, HE near a kill volume on 5 % of rear        |
|                                              | points. Kept: a trailer is not the gun                               |
| 72 defs (228 rows)                           | a mesh less than half inside any volume (D2): shots there pass       |
|                                              | through to the next volume                                           |


## 5. Every gun (after the fixes)

Columns: armour = armour class macro; kil = kill volumes; gun = volumes tagged gun; shd = shield volumes;
wheels = wheel naming (wheelleft/right and wheell1.. use the new script lines); he = lowest share, over the five
sides, of mesh points where an HE burst lands within 1 m of a kill volume; findings = codes of section 2 (xN =
rows). C1 and C1s are settled by the script (section 3.2). Fixed in 3.1: 20mm_breda_1935, 2cm_flak38 and _fix,
2cm_flakvierling38 and _fix, np_ml20, raketenwerfer, skoda_75mm_gebirgskanone, swg41.

```
gun (def path under -vehicle/cannon, m/ = mortars)   armour  kil gun shd wheels          he   findings
155gpf/155gpf                                        heavy   2   1   0   wheelleft/right 0.34 C1 C2 D2
155gpf/type_89                                       heavy   2   1   0   wheelleft/right 0.34 C1 C2 D2
155mm_mle1917/155mm_mle1917                          heavy   2   1   3   wheelleft/right 0.55 C1 D1x2
15_cm_sig33/15_cm_sig33                              medium  1   1   1   wheelleft/right 0.65 C1 C4 D2x3
203b4/203b4                                          medium  2   1   2   -               0.84 -
203b4/280br5                                         medium  2   1   0   -               0.80 -
20mm_breda_1935/20mm_breda_1935                      light   5   1   0   wheell/r        0.73 B1 C4 D2
2cm_flak38/2cm_flak38                                medium  3   1   13  wheell/r        0.46 -
2cm_flak38/2cm_flak38_fix                            medium  3   1   13  -               0.84 -
2cm_flakvierling38/2cm_flakvierling38                medium  6   0   9   wheell/r        0.29 C4 C5 D1x2
2cm_flakvierling38/2cm_flakvierling38_fix            medium  6   0   9   -               0.69 C4 C5 D1x2
37mm_bofors/37mm_bofors                              light+light 2   1   0   wheelleft/right 0.72 C1 C4 D2x4
37mm_flak_36/37mm_flak_36                            medium  2   1   0   wheell/r        0.05 B3 C3x2 D1 D2x2
37mm_flak_36/37mm_flak_36_fix                        medium  2   1   0   -               0.55 B3 C3x2 D1 D2x2
44m_buzoganyveto/44m_buzoganyveto                    -       1   2   1   wheelleft/right 0.72 C1
61k/k61                                              medium  3   1   0   wheell1..       0.58 -
75mm_leig18/75mm_leig18                              medium  2   1   0   wheelleft/right 0.72 C1 C4 D2x3
76mm_m1909/76mm_m1909                                -       2   1   10  wheell/r        0.84 -
76mm_m1909/76mm_m1909_bul                            -       2   1   10  wheell/r        0.84 -
76mm_m1909/76mm_m1909_fin                            medium  2   1   10  wheell/r        0.84 -
bl45/bl45                                            medium+medium 2   1   0   wheelleft/right 0.43 C1
bl6/bl6                                              heavy+heavy 7   1   0   wheelleft/right 0.78 C1 D2
bl72/bl72                                            heavy+heavy 3   1   0   wheelleft/right 0.39 C1 D1x2 D2x6
bofors/bofors                                        medium+medium 4   2   0   wheelleft/right 0.62 C1 D2x5
Brixia45/brixia45                                    medium  1   1   0   -               0.59 -
bs3/bs3                                              heavy   2   2   2   wheelleft/right 0.65 C1 D2x2
bs3/bs3_guard                                        heavy   2   2   2   wheelleft/right 0.65 C1 D2x2
cannone7527/cannone7527                              medium  2   1   1   wheelleft/right 0.57 C1 C4
cannone9053/cannone9053                              heavy   5   1   0   wheelleft/right 0.76 C1 C4 D2x3
d1/d1                                                heavy   2   1   1   wheelleft/right 0.49 C1
flak18/flak18                                        medium  5   1   1   wheelleft/right 0.73 C1 C4 D2
flak36a/flak18a                                      heavy   3   1   1   wheelleft/right 0.33 C1 D1 D2x4
flak36a/flak36a                                      -       3   1   1   wheelleft/right 0.33 C1 D1 D2x4
flak36a/flak36a_fin                                  -       3   1   1   wheelleft/right 0.33 C1 D1 D2x4
flak36a/flak36a_vet                                  heavy   3   1   1   wheelleft/right 0.33 C1 D1 D2x4
flak38_wheeled/flak38_wheeled                        medium  2   1   2   wheell/r        0.64 D2
karlthor/karlthor                                    heavy   2   1   0   -               0.78 C4 D1x3
land_mattress/land_mattress                          light+light 4   1   0   wheelleft/right 0.26 C1 D2
lefh18/lefh18                                        medium  2   4   1   wheelleft/right 0.71 C1
lefh18/lefh18_ger2                                   medium  2   4   1   wheelleft/right 0.71 C1
longtom_155mm/longtom_155mm                          heavy   3   1   0   wheelleft/right 0.38 C1 C4 D1x2 D2x6
longtom_155mm/longtom_155mm_vet                      heavy   3   1   0   wheelleft/right 0.38 C1 C4 D1x2 D2x6
longtom_155mm/m115                                   heavy   3   1   0   wheelleft/right 0.38 C1 C4 D1x2 D2x6
longtom_155mm/m115_vet                               heavy   3   1   0   wheelleft/right 0.38 C1 C4 D1x2 D2x6
m114/m114                                            heavy   2   1   2   wheelleft/right 0.60 C1 D2x2
m114/m114_vet                                        heavy   2   1   2   wheelleft/right 0.60 C1 D2x2
m2a1l/m2a1l                                          medium  2   2   1   wheelleft/right 0.68 C1
m2a1l/m2a1l_vet                                      medium  2   2   1   wheelleft/right 0.68 C1
m30_1938/m30_1938                                    medium  2   2   1   wheelleft/right 0.57 C1 D2x6
m30_1938/m30_1938_41                                 medium  2   2   1   wheelleft/right 0.57 C1 D2x6
m37/m37                                              light   2   1   1   wheelleft/right 0.65 C1
m37/m42                                              light   2   1   1   wheelleft/right 0.65 C1
m37/m42_guard                                        light   2   1   1   wheelleft/right 0.65 C1
m37/m43                                              medium  2   1   1   wheelleft/right 0.66 C1
m3cannon/m3cannon                                    light   2   1   1   wheelleft/right 0.62 C1
m8_howitzer/m8_howitzer                              light   2   1   0   wheelleft/right 0.67 C1
morser18/17cm_kanone                                 heavy   6   4   0   wheelleft/right 0.65 C1 C2 D2x2
morser18/morser18                                    heavy   6   4   0   wheelleft/right 0.65 C1 C2 D2x2
nebelwerfer41/nebelwerfer41                          medium  2   1   0   wheelleft/right 0.74 C1
nebelwerfer41/nebelwerfer41_2                        medium  2   1   0   wheelleft/right 0.74 C1
nebelwerfer42/nebelwerfer42                          light   4   1   0   wheelleft/right 0.71 C1
np_52k/np_52k                                        medium  2   1   1   wheelleft/right 0.69 B1 C3 C1 D2x6
np_52k/np_52k_43                                     medium  2   1   1   wheelleft/right 0.69 B1 C3 C1 D2x6
np_52k/np_52k_43_guard                               medium  2   1   1   wheelleft/right 0.69 B1 C3 C1 D2x6
np_m5cannon/np_m5cannon                              medium  5   2   0   wheelleft/right 0.71 C1 D2
np_m5cannon/np_m5cannon_43                           medium  5   2   0   wheelleft/right 0.71 C1 D2
np_ml20/np_ml20                                      heavy   3   1   0   wheelleft/right 0.50 C3 C1 C4 D2x2
np_pak40/np_pak40                                    medium  2   1   3   wheelleft/right 0.62 C1 D1
obice14940/obice14940                                medium  2   1   0   wheelleft/right 0.48 C1 D2
obice210/obice210                                    heavy   2   1   0   wheelleft/right 0.28 C1 D2x3
oerlikon/oerlikon                                    medium+medium 7   10  1   wheelleft/right 0.73 C1 C1s
pak36/pak36                                          light   2   1   1   wheell/r        0.60 C4
pak36/pak36_41                                       light   2   1   1   wheell/r        0.60 C4
pak36/pak36_ger2                                     light   2   1   1   wheell/r        0.60 C4
pak38/pak38                                          medium  2   2   5   wheelleft/right 0.54 C1
pak38/pak38_elite                                    medium  2   2   5   wheelleft/right 0.54 C1
pak38/pak38_ger2                                     medium  2   2   5   wheelleft/right 0.54 C1
pak40/pak40                                          medium  2   1   3   wheelleft/right 0.62 C1 D1
pak40/pak40_ger2                                     medium  2   1   3   wheelleft/right 0.62 C1 D1
pak43/pak43                                          heavy   2   2   2   wheelleft/right 0.53 B1 C1 D2
pak43/pak43_vet                                      heavy   2   2   2   wheelleft/right 0.53 B1 C1 D2
pak44/pak44                                          heavy   7   1   0   wheelleft/right 0.55 C1 C4 D2x3
pak47/pak47                                          light   2   1   1   wheelleft/right 0.61 C1
pak57/pak57                                          medium  2   1   1   wheelleft/right 0.63 C1 C4 D2
pdr25/pdr25                                          medium+medium 5   1   1   wheelleft/right 0.58 C1 D2
pdr25/pdr25_vet                                      medium+medium 5   1   1   wheelleft/right 0.58 C1 D2
qf17/qf17                                            medium+medium 2   1   1   wheelleft/right 0.57 C1
qf17/qf17_43                                         medium+medium 2   1   1   wheelleft/right 0.57 C1
qf2/qf2                                              medium+medium 2   1   1   wheell/r        0.60 -
qf2/qf2_40                                           medium+medium 2   1   1   wheell/r        0.60 -
qf6/m1_57mm                                          medium+medium 2   1   2   wheell/r        0.65 B1 C4 D2x2
qf6/qf6                                              medium+medium 2   1   2   wheell/r        0.65 B1 C4 D2x2
qf6/qf6_42                                           medium+medium 2   1   2   wheell/r        0.65 B1 C4 D2x2
qf6/qf6_43                                           medium+medium 2   1   2   wheell/r        0.65 B1 C4 D2x2
raketenwerfer/raketenwerfer                          medium  3   1   0   wheelleft/right 0.74 C1
resita/elite_resita                                  medium+cannon 2   1   6   wheelleft/right 0.51 C1
resita/resita                                        medium+cannon 2   1   6   wheelleft/right 0.51 C1
Scotti_20mm/22                                       medium  2   1   0   wheell/r        0.60 D2x2
sfh18/sfh18                                          heavy   2   2   0   wheelleft/right 0.55 C1
sfh18/sfh18_ger2                                     heavy   2   2   0   wheelleft/right 0.55 C1
skoda_75mm_gebirgskanone/skoda_75mm_gebirgskanone    medium  2   1   0   wheell/r        0.87 B2 C4 D2
solothurn_hun/solothurn_hun                          light+cannon 1   1   0   -               0.33 A2 B1 D2
swg41/swg41                                          light   4   1   0   wheelleft/right 0.89 C1
t90_75m/t90_75m                                      medium  2   1   1   wheelleft/right 0.63 C1
t91_105m/t91_105m                                    medium  2   2   1   wheelleft/right 0.67 C1
type2_20mm/type2_20mm                                medium  2   1   0   wheelleft/right 0.70 C1
type2_20mm_stand/type2_20mm_stand                    medium  2   1   0   -               0.34 C4 D2x4
type41_mountaingun/type41_mountaingun                medium  3   1   0   wheelleft/right 0.47 C1 D2x2
type4_200mm/type4_200mm                              mortar  1   1   0   wheell/r        0.41 D2x5
type4_200mm/type4_200mm_elite                        mortar  1   1   0   wheell/r        0.41 D2x5
type4_75mm/type4_75mm                                heavy   5   1   0   wheelleft/right 0.66 C1 D2x5
type4_75mm/type4_75mm_elite                          heavy   5   1   0   wheelleft/right 0.66 C1 D2x5
type96_150mm/type96_150mm                            heavy   2   2   1   wheelleft/right 0.60 C1
type_97_150mm/type_97_150mm                          mortar  1   1   0   -               0.32 D2
vickers/vickers                                      heavy+heavy 2   1   0   wheelleft/right 0.57 C1 C1s C4 D2
zis2/zis2                                            medium  2   1   2   wheelleft/right 0.55 C1
zis2/zis2_guard                                      medium  2   1   2   wheelleft/right 0.55 C1
zis3/zis3                                            medium  2   1   2   wheelleft/right 0.52 C1
zis3/zis3_41                                         medium  2   1   2   wheelleft/right 0.52 C1
zis3/zis3_42                                         medium  2   1   2   wheelleft/right 0.52 C1
zis3/zis3_guard                                      medium  2   1   2   wheelleft/right 0.52 C1
m/2_inch_mk_ii/2_inch_mk_ii                          mortar  1   1   0   -               0.95 -
m/4_2_inch_mk_ii/4_2_inch_mk_ii                      mortar  1   1   0   -               0.39 D2x6
m/4_2_inch_mortar_m_2/4_2_inch_mortar_m_2            mortar  1   1   0   -               0.46 D2x3
m/5_cm_granatwerfer_36/5_cm_granatwerfer_36          mortar  1   0   0   -               0.65 C5
m/60mm_brandt/60mm_brandt_usa                        mortar  1   1   0   -               0.42 D2x4
m/81mm_brandt/81mm_brandt_usa                        mortar  1   1   0   -               0.38 D2x4
m/bm_37/bm_37                                        mortar  1   1   0   -               0.33 D2x5
m/bm_37/bm_37_guard                                  mortar  1   1   0   -               0.33 D2x5
m/ml_3_inch_mk_ii/ml_3_inch_mk_ii                    mortar  1   1   0   -               0.66 -
m/pm_38/pm_38                                        cannon+mortar 1   1   0   -               0.15 D2x5
m/pm_38/pm_38_vet                                    cannon+mortar 1   1   0   -               0.15 D2x5
m/pm_38/sgrw_42                                      cannon+mortar 1   1   0   -               0.15 D2x5
m/pm_38/sgrw_42_vet                                  cannon+mortar 1   1   0   -               0.15 D2x5
m/sgrw_34/sgrw_34                                    mortar  1   1   0   -               0.76 -
m/sgrw_34/sgrw_34_vet                                mortar  1   1   0   -               0.76 -
m/type97mortar/type94                                mortar  1   1   0   -               0.38 D2x4
m/type97mortar/type97mortar                          mortar  1   1   0   -               0.38 D2x4
```

Counts: 138 defs. Clean 15, only cosmetic (D) 17. Defs with: C1 89, D2 72, C4 27, D1 18, B1 11, C3 6, C2 4,
C5 3, B3 2, C1s 2, A2 1, B2 1.


## 6. Game checks (all [T])

1. Blast: an HE shell (105 mm or more) beside the carriage of 20mm_breda_1935, 2cm_flak38, 2cm_flakvierling38,
   np_ml20, raketenwerfer, skoda_75mm_gebirgskanone and swg41, from front, side and rear: the gun goes to the
   quiet wreck "Knocked out" (small guns) and never explodes; before the fix the breda never wrecked.
2. AP: a tank fires AP through a wheelleft / wheelright of a pak40-style gun (zis3, 155gpf, m1_57mm): no smoke,
   no crew deaths, no gun break; a tyre hole may start (car.inc wheel rule). Same on a wheell gun (pak40).
3. AP through an oerlikon or vickers trail leg, a breda outrigger, a nebelwerfer support leg, a sgrw_34 leg and
   a pm_38 cart wheel: nothing happens; AP through the shield or upper carriage still rolls crew deaths.
4. Crash: drive a tank into 2cm_flakvierling38 at speed: wreck; at walking pace: no wreck.
5. 2cm_flakvierling38 knocked out by blast now shows "Knocked out" and counts as a kill (component body).
6. game.log clean after loading each changed def and after a few blasts and pierces.
7. Multiplayer: all players need the same build (script and def change).


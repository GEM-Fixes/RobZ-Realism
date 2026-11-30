# RobZ Realism - small plates study (armour split, owner rule 5.1)

Date: 2026-11-29. Read-only study. The game was not started; nothing in the mod was changed.
Tags: [V] read in a file (file:line), [I] inferred, [T] needs a game test.
Paths: engine `src/...` = C:\dev\as64\src. RobZ `set/...`, `properties/...` = RobZ mod folder.
Gates of Hell (GoH) `.ext` = entity/-vehicle/<nation>/<class>/<unit>/ inside the GoH paks (reference only).

Owner sentences (both 2026-11-29, in the order sent):
  1. "if they have a hit box and or armor then they need to be in the split"
  2. "5.1 if they can stop an he shell or affect pen keep them"

How they are used here:
  List A (sentence 1): a small part that already has a volume (hit box) in the RobZ model, or an armour value
    in the RobZ data, is in the split with its own real figure. No test needed. Section 3.1, per tank.
  List B (sentence 2): a part with no RobZ volume today becomes a new volume only if
    (a) it can make an HE shell burst, or
    (b) it changes whether, or how far, a shell gets through what is behind it.
    Section 3.2, per tank.

Short answer:
  - List A: every existing small RobZ volume stays; 13 of them carry a figure to correct [I].
  - List B: every GoH small plate is 4 mm or more and RobZ HE bursts on 2 mm, so test (a) passes for all.
    64 plate rows become new boxes (8 of them only complete a List A set); 2 rows are left out (open point 6).


## 1. The rule in numbers

### 1.1 How the engine decides (all [V])

| Step             | What happens                                                    | Source (src/game/entity/) |
|------------------|-----------------------------------------------------------------|---------------------------|
| Hit order        | hits sorted by distance, tested one by one                      | eBullet.cpp:696, :704-720 |
| Pen at range     | damage = GetDamage(dist) * m_energy; below 1e-5 = missed        | eBullet.cpp:848-849       |
| Slope            | thickness factor = min(1/cos, 10)                               | eBullet.cpp:121, :847     |
| Effective mm     | ((slope-1) * clamp(t/cal * overmatch, 0.2, 1) + 1) * t          | eGameEntityArmor.cpp:280-288 |
| Pierce           | pierced if energy >= effective mm; used = min of the two        | eGameEntityArmor.cpp:143-169 |
| Burst test       | stopped = used mm >= DetonationThickness                        | eBullet.cpp:879           |
| Energy left      | m_energy -= used / damage (first plate linear, later dearer)    | eBullet.cpp:893           |
| Exit faces       | cost nothing (HIT_SPENT)                                        | eBullet.cpp:870-871       |
| Burst point      | 0.3 units in front of the face                                  | eBullet.cpp:126, :713-714 |
| HEAT reach       | ends, no burst, at first-hit distance + cumulative (m)          | eBullet.cpp:542-545, :804-806 |
| No key           | DetonationThickness default 1e38 = never bursts on a plate      | eStuffBullet.cpp:49, :97-100 |

HEAT cumulative is read in metres x g_unitsPerMeter (eStuffBullet.cpp:104-106) [V].

### 1.2 Thinnest plate that bursts each HE class

| Round class               | DetonationThickness  | Thinnest plate (eff. mm) | Source (set/stuff/...)           |
|---------------------------|----------------------|--------------------------|----------------------------------|
| HE (fg), 103 ammo files   | 2                    | 2                        | shell/fg.pattern:3 [V]           |
| Smoke (sm)                | 2                    | 2                        | bullet105.ger.sm.ammo:3 [V]      |
| White phosphorus          | 2                    | 2                        | wp.pattern:3 [V]                 |
| Heavy HE 183-290 mm       | 1 + applyProjectile  | 1                        | bullet183.ammo:13-14 [V]         |
| Canister 37 / 45 / 76     | 1                    | 1                        | bullet37.canister.ammo:10 [V]    |
| AZh-1 fire ampoule        | 0                    | any volume, even 0 mm [I]| ammo/bullet_azh1.ammo:3 [V]      |
| HEAT, AP, APC(BC), APCR   | none                 | never bursts on a plate  | patterns carry no key [V]        |

More sources: smoke also bullet75.gers.sm.ammo:7; heavy HE also the 203/210/280/290 files; canister also
bullet45.rus.canister.ammo:11 and bullet76.rus.canister.ammo:11; APDS and APHE patterns have no key either [V].
RobZ HE carries the gun's full AP penetration table (fg only sets range; 75mm KwK 40 fg = 121 mm at 100 m) [V],
so "used mm" is the plate's full effective thickness. Any plate of 2 mm effective or more bursts every HE.
The GoH base fg.pattern:3 is also 2 [V]. 0 mm marker volumes (highlights_mto) burst nothing except AZh-1 [I].

### 1.3 Thinnest plate that changes a penetration result (weakest guns)

Range points 20 / 100 / 170 / 215 / 250 m unless the row says otherwise.

| Gun              | Penetration (mm)                                   | Source (set/stuff/...)          |
|------------------|----------------------------------------------------|---------------------------------|
| Rifle / MG ball  | 8 at 50 m, 0 at 250 m                              | rifle/rifle.pattern:26 [V]      |
| MG42 "ap"        | 26 / 13 / 8 at 20 / 100 / 150 m                    | mgun/mg42:17-18 [V]             |
| .50 Browning AP  | 30 / 19 / 12 / 8 / 6 at 0 / 62.5 / 125 / 187.5 / 250 m | mgun/browning:25-26 [V]     |
| DShK AP          | 27 / 17 / 11 / 7 / 6 (same points as Browning)     | mgun/dshk:26-27 [V]             |
| AT rifle pattern | 30 / 25 / 20 / 10 / 5                              | rifle/ptr/at_rifle.pattern:32 [V] |
| PTRD             | 45 / 40 / 35 / 20 / 10                             | rifle/ptr/ptrd:7 [V]            |
| 20 mm KwK 30 AP  | 46 / 33 / 23 / 15 / 11 (APCR 64 at 20 m)           | gun/20mm_kwk30:12-14 [V]        |
| 37 mm Pak 36     | 65 / 52 / 40 / 30 / 23 (HEAT 180)                  | gun/37mm_pak36:12-14 [V]        |
| 37 mm M5         | 78 / 69 / 59 / 51 / 43                             | gun/37mm_m5:14 [V]              |
| 45 mm 20K        | 62 / 45 / 35 / 29 / 26                             | gun/45mm_20k:12 [V]             |

MG ball also mgun/mgun.pattern:29 [V].
- 20-45 mm guns lose about 0.11-0.23 mm per metre. So 1 mm of plate = 5-9 m of range, 4-5 mm = 20-45 m,
  7.5-15 mm = 35-130 m [I, from the tables].
- A 10 m shift in the break-even range needs only 1-2.3 mm.
- For MG and rifle AP (8-30 mm), a 4-5 mm plate is a third to a half of the whole penetration.
- Working threshold: **2 mm effective passes both tests**. No GoH small plate is thinner than 4 mm.

### 1.4 Side effects of an early burst (who the hull is spared from)

The HE anti-tank blast layer is short. A burst on a plate spares the hull when the gap is wider than r1.

| HE calibre | Blast macro    | E                 | r0-r1 (m)          | Hull spared if plate is off by |
|------------|----------------|-------------------|--------------------|--------------------------------|
| 20 mm      | own block      | 0.8               | 0.1-0.2            | 0.2 m or more                  |
| 37-57 mm   | fg_minimum_low | 0.8 v (1.8-2.5)   | 0.1-0.2            | 0.2 m or more                  |
| 75-76 mm   | fg_minimum     | 1.15 v (2.0-3.8)  | 0.1-0.2            | 0.2 m or more                  |
| 85-90 mm   | fg             | 1.15 v (5.3-5.8)  | 0.4-0.5            | 0.5 m or more                  |
| 105-128 mm | fg_medium      | 1.15 v (5.9-7.5)  | 0.8-1.0            | about 1 m; mostly still reaches|
| 150-155 mm | fg_heavy       | v (10.7-14)       | 0-2 + 0.2 v at 5.5-6 | never                        |

Sources [V]: 20 mm bullet20.ger.zenite.fg.ammo:10-13; fg_minimum properties/robz/weapon.inc:33-38;
the others set/stuff/shell/.presets:123-130, :146-152, :172-178, :198-207.

- Blast rays are sorted by distance. Each volume absorbs and passes on what is left; an unbroken volume blocks
  everything behind it on that ray (src/game/damage/edamageblastwave.cpp:174-195) [V]. A plate lying on the
  hull (mud guard, fuel tank) shields the hull on the rays that cross it, not on the others [I].
- Skirts (0.3-0.5 m off the hull) make 20-76 mm HE harmless to the hull side and halve 85-90 mm [I].
- HEAT: the 1 m reach starts at the first hit, so a skirt 0.4 m out eats 0.4 m of reach. armorsim, Pz IV H
  side, 75 mm KwK 40 at 100 m: HEAT 100 -> skirt 5 -> track 6 -> hull 30 pierced, then ends [V sim, T game].
- AP: same shot, APCBC 121 -> 109.7 before the hull [V sim].
- Shell shatter: the RobZ pierce chain (set/interaction_entity/tank.inc:122-130) rolls shell_shatter on every
  pierced volume, skirts included, before any volume filter [V]. Chances are 0, 0.025, 0.075, 0.1, 0.15
  (tank_light/medium/heavy.inc) [V]. So every kept plate adds one more shatter roll [I].
- Internal damage only runs for body / turret / mantlet / explosive / engine volumes (tank.inc about :164)
  [V], so a pierced plate itself gives no crew or module damage.

### 1.5 Thickness conversion GoH -> RobZ

| Plate kind                 | Factor                                 | Source                              |
|----------------------------|----------------------------------------|-------------------------------------|
| Rolled plate               | 1:1                                    | outline note [V]                    |
| Spare track (shield_track) | CastSteel 0.5: 15/20/30 -> 7.5/10/15   | GoH properties/vehicle.ext:658-664 [V] |
| Cast cupola / cast parts   | x 0.8063                               | GoH tiger2h.ext:109 [V]; outline 6.6 |
| RobZ `shield` macro        | one thickness for all shield* volumes  | RobZ properties/vehicle.ext:163-170 [V] |

GoH macros: "shield" vehicle.ext:645, "shield_group" :672, "shield_tear" :718 (tags cut_part shield) [V].


## 2. Per-tank tables

Column key:
- Line = line in the GoH unit .ext.
- mm = RobZ mm after section 1.5; GoH mm in brackets when different; "a/b" = sides / top; "c" = cast factor.
- HE "all" = bursts fg, sm, wp, canister, heavy HE and AZh-1. Pen "yes" = moves the weakest guns' break-even
  range by 10 m or more.
- RobZ volume = name in the RobZ model today (List A), or "new box" (List B).
- Inserts (hatches, ports, visors) are not small plates; they are listed under the table only.

### 2.1 pz6e - Tiger E (GoH tiger1e.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shieldl1-7, r1-7 | :23-37 | 4             | mud guards         | all | yes | KEEP    | shieldl1-6/r1-6 + 2 new   |
| detail1          | :38    | 15 (30)       | nose spare track   | all | yes | KEEP    | new box                   |
| detail2          | :39    | 15 (30)       | turret spare track | all | yes | KEEP    | new box                   |
| cupola           | :87-92 | 64.5/32.3 c   | cupola (80/40)     | all | yes | KEEP    | new box                   |
| basket           | :97    | 5             | turret bin         | all | yes | KEEP    | zip1 (6) [I]              |

Inserts: hatch 40 :93, MG port 100 :100, driver visor 130 :107.

### 2.2 stug3g - StuG III G (GoH stug3g.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shield1, shield2 | :11-12 | 10 (20)       | spare tracks       | all | yes | KEEP    | detail7 (0) [I] + 1 new   |
| shieldl1-4, r1-4 | :14-21 | 5             | skirts             | all | yes | KEEP    | shieldl1-5/r1-5 (5)       |
| cupola           | :77    | 30/10         | cupola             | all | yes | KEEP    | new box                   |
| mgunshield       | :82    | 6             | MG shield          | all | yes | KEEP    | mgun_shield1 (6)          |

RobZ detail7 is List A (it has a hit box) but reads 0 mm; its real figure is 10 mm [I].

### 2.3 brummbar - Sturmpanzer IV (GoH sturmpanzer4.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict   | RobZ volume             |
|------------------|--------|---------------|--------------------|-----|-----|-----------|-------------------------|
| shield1, shield2 | :10-11 | 20            | no shape in GoH    | -   | -   | LEAVE OUT | -                       |
| shieldl1-5, r1-5 | :13-22 | 5             | skirts             | all | yes | KEEP      | shieldl1-6/r1-6 (5)     |
| mgun_shield1/2   | :77-80 | 6             | MG shields         | all | yes | KEEP      | new box                 |

shield1/2: the macro is called but the GoH sturmpanzer4.mdl has no such volume [V]. RobZ-only: detail3/4 7.5.

### 2.4 stuh42 - StuH 42 (GoH stuh42.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shield1, shield2 | :10-11 | 10 (20)       | spare tracks       | all | yes | KEEP    | detail7 (0) [I] + 1 new   |
| mgun_shield      | :72    | 6             | MG shield          | all | yes | KEEP    | mgun_shield1 (6)          |
| cupola           | :67    | 30/10         | cupola             | all | yes | KEEP    | new box                   |

RobZ-only: mgun_shield2 5.

### 2.5 pz4h - Panzer IV H (GoH panzer4h.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shield1, shield2 | :11-12 | 20            | spare road wheels  | all | yes | KEEP    | new box                   |
| shieldl1-5, r1-5 | :14-23 | 5             | hull skirts        | all | yes | KEEP    | shieldl1-5/r1-5           |
| shieldt-t10      | :25-35 | 5             | turret skirts      | all | yes | KEEP    | shieldl6 (turret bone)    |
| cupola           | :93    | 50/8          | cupola             | all | yes | KEEP    | new box                   |
| basket           | :98    | 5             | turret bin         | all | yes | KEEP    | zip1 (6)                  |

shield1/2 are cylinders, r 0.24 m: spare road wheels [I]. RobZ-only: detail7 7.5 nose spare track (Godny model).

### 2.6 hetzer - Jagdpanzer 38(t) (GoH hetzer.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shieldl1-3, r1-3 | :12-17 | 5             | skirts             | all | yes | KEEP    | shieldl1-3/r1-3           |
| shield1-3        | :18-20 | 7.5 (15)      | spare tracks       | all | yes | KEEP    | new box                   |
| shield4, shield5 | :21-22 | 10            | roof MG shield     | all | yes | KEEP    | new box                   |

### 2.7 pz5g - Panther G (GoH panzer5g.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| detail5-7        | :11-13 | 10 (20)       | spare tracks       | all | yes | KEEP    | new box                   |
| fenderl, fenderr | :15,:21| 5             | front fenders      | all | yes | KEEP    | shieldl1/r1 [I]           |
| shieldl2-6, r2-6 | :16-26 | 5             | skirts             | all | yes | KEEP    | shieldl2-6/r2-6           |
| cupola           | :100   | 80/16         | cupola             | all | yes | KEEP    | new box                   |

### 2.8 pz1b and pz1 - Panzer I B (GoH panzer1b.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| pz1b shield1/2   | :9-10  | 7.5 (15)      | spare tracks       | all | yes | KEEP    | new box                   |
| pz1 shield1/2    | :9-10  | 7.5 (15)      | spare tracks       | all | yes | KEEP    | new box                   |

RobZ-only on pz1: shield_left / shield_right 6 (Flak mount shields, not in GoH).

### 2.9 pz38t - Panzer 38(t) (GoH pz38t_f.ext; Ausf F stands in for B)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shieldL1/L2/R1   | :11-13 | 7.5 (15)      | spare tracks       | all | yes | KEEP    | new box                   |
| shieldw1/w2      | :14-15 | 15            | wheel shields [I]  | all | yes | KEEP    | new box                   |
| cupola           | :89    | 15/8          | cupola             | all | yes | KEEP    | new box                   |

No RobZ small volumes today.

### 2.10 t34_2 - T-34/76 1942 (GoH t3476_42.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| detail9          | :8     | 10 (20)       | spare track        | all | yes | KEEP    | detail5 (15) [I]          |
| shieldl1/2, r1/2 | :9-12  | 5             | fenders            | all | yes | KEEP    | new box                   |
| detail3/5/6      | :13-15 | 5             | fuel tanks (cyl)   | all | yes | KEEP    | new box                   |

### 2.11 pz2f - Panzer II F (GoH panzer2f.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shield           | :10    | 15            | nose cylinder [I]  | all | yes | KEEP    | new box                   |
| shieldw1/w2      | :11-12 | 15            | wheel shields      | all | yes | KEEP    | new box                   |
| cupola           | :63-67 | 15/10, bot. 5 | cupola             | all | yes | KEEP    | new box                   |

### 2.12 pz2l - Panzer II L Luchs (GoH panzer2l.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shield1          | :10    | 20            | hull front spaced  | all | yes | KEEP    | new box                   |

RobZ-only: filterl / filterr 10.

### 2.13 jagdpanther (GoH jagdpanther.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shield1, shield2 | :11-12 | 10 (20)       | rear side tracks   | all | yes | KEEP    | new box                   |
| shieldl1-5, r1-5 | :14-23 | 5             | skirts             | all | yes | KEEP    | shieldl*/r*               |

Insert: mg_port 80 :81.

### 2.14 pz3n - Panzer III N (GoH panzer3n.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shield3, shield4 | :12-13 | 10 (20)       | spare tracks       | all | yes | KEEP    | detail6 (7.5) [I] + 1 new |
| shieldw1/w2      | :14-15 | 15            | wheel shields      | all | yes | KEEP    | new box                   |
| shieldl1-5, r1-5 | :17-26 | 5             | skirts             | all | yes | KEEP    | shieldl*/r*               |
| shieldt*         | :28-35 | 5             | turret skirts      | all | yes | KEEP    | shieldl7                  |
| cupola           | :85    | 50/10         | cupola             | all | yes | KEEP    | new box                   |
| basket           | :90    | 5             | turret bin         | all | yes | KEEP    | zip1                      |
| armor_mantlet    | :93    | 20            | mantlet add-on     | all | yes | KEEP    | mantlet rule (6.7 / 6.8)  |
| armor_hull       | :97    | 20            | hull add-on        | all | yes | KEEP    | armor_hull                |

### 2.15 pz3_m - Panzer III M (GoH panzer3m.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shield3, shield4 | :12-13 | 10 (20)       | spare tracks       | all | yes | KEEP    | new box                   |
| shieldl1-5, r1-5 | :14-23 | 5             | skirts             | all | yes | KEEP    | shieldl*/r*               |
| shieldt*         | :25-32 | 5             | turret skirts      | all | yes | KEEP    | shieldl7                  |
| cupola           | :82    | 50/10         | cupola             | all | yes | KEEP    | new box                   |
| basket           | :87    | 5             | turret bin         | all | yes | KEEP    | new box                   |
| armor_mantlet    | :90    | 20            | mantlet add-on     | all | yes | KEEP    | armor_turret (20)         |
| armor_hull       | :94    | 20            | hull add-on        | all | yes | KEEP    | armor_hull                |

### 2.16 t60 - T-60

No small plates in the GoH unit. Nothing to do.

### 2.17 jagdpanzer_iv - Jagdpanzer IV L/48 (GoH jagdpanzer4_l48.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict   | RobZ volume             |
|------------------|--------|---------------|--------------------|-----|-----|-----------|-------------------------|
| shield           | :11    | 5             | 2 x 3 cm box       | all | -   | LEAVE OUT | - (open point 6)        |
| shield1          | :12    | 10 (20)       | spare track        | all | yes | KEEP      | new box                 |
| shieldl1-7, r1-7 | :13-26 | 5             | skirts             | all | yes | KEEP      | shieldl1-4/r1-4 + 6 new |
| detail11/12      | :88-91 | 20            | spare wheels       | all | yes | KEEP      | new box                 |

shield is about 0.7 x 1.8 x 3.2 cm [V, GoH .mdl].

### 2.18 is2 - IS-2 1943 (GoH is2_43.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| detail5-8        | :9-12  | 5             | fuel tanks [I]     | all | yes | KEEP    | new box                   |
| cupola           | :81    | 72.6/24.2 c   | cupola (90/30)     | all | yes | KEEP    | new box                   |

### 2.19 isu122 - ISU-122 (GoH isu122s.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| detail1-3        | :23-25 | 15 (30)       | nose spare tracks  | all | yes | KEEP    | new box                   |
| detail4-7        | :26-29 | 5             | fuel tanks [I]     | all | yes | KEEP    | new box                   |
| mud guards       | :30-33 | 4             | mud guards         | all | yes | KEEP    | new box                   |

Inserts / other: hatch_right1/2 30 :75-78, armor1 40 cast :81.

### 2.20 cromwell_mk_vi - Cromwell VI (GoH cromwell6.ext)

| Plate            | Line     | mm          | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|----------|-------------|--------------------|-----|-----|---------|---------------------------|
| shield1-7        | :12-18   | 10 (20)     | nose + turret [I]  | all | yes | KEEP    | new box                   |
| detail8, 11      | :19-20   | 20          | round items [I]    | all | yes | KEEP    | new box                   |
| armor1, armor2   | :115-128 | 25          | engine extra armour| all | yes | KEEP    | shieldl*/r* (10) [I]      |
| armor3, armor4   | :129-134 | 6           | stowage boxes      | all | yes | KEEP    | zips (6)                  |
| armor5           | :135     | 25          | rear intake        | all | yes | KEEP    | new box                   |

armor1/2 are 25 mm with front 14 and bottom 32 [V]; GoH calls them "Engine Extra Armor".

### 2.21 cromwell_mk_vii - Cromwell VII (GoH cromwell7.ext)

| Plate            | Line     | mm          | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|----------|-------------|--------------------|-----|-----|---------|---------------------------|
| shield1          | :12      | 10 (20)     | spare track        | all | yes | KEEP    | new box                   |
| detail3, 4       | :13-14   | 20          | round items [I]    | all | yes | KEEP    | new box                   |
| armor1, armor2   | :123-136 | 25          | engine extra armour| all | yes | KEEP    | existing [I]              |
| armor3-6         | :137-148 | 6           | stowage boxes      | all | yes | KEEP    | 3 zips + 1 new            |
| armor7           | :149     | 25          | rear intake        | all | yes | KEEP    | new box                   |

### 2.22 pz6bh - Tiger II H (GoH tiger2h.ext)

| Plate            | Line     | mm          | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|----------|-------------|--------------------|-----|-----|---------|---------------------------|
| shield1-8        | :11-18   | 15 (30)     | turret side tracks | all | yes | KEEP    | new box                   |
| shieldl1-5, r1-5 | :20-29   | 5           | skirts             | all | yes | KEEP    | shieldl1-7/r1-7           |
| cupola           | :103-109 | 120.9/32.3 c| cupola (150/40)    | all | yes | KEEP    | new box                   |

Cupola bottom 25 -> 20.2 [V, :106]. Insert: mg_port 150.

### 2.23 m5a1 - M5A1 Stuart (GoH m5a1_stuart.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| sand shields     | :9-14  | 5             | track guards       | all | yes | KEEP    | shieldl1/r1 (5)           |

### 2.24 mk3 - Valentine III (GoH valentine_mk3.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| basket           | :95    | 4             | turret bin         | all | yes | KEEP    | zipr1 (6) [I]             |
| detail1          | :98    | 4             | external fuel tank | all | yes | KEEP    | new box                   |

### 2.25 mk7 - Tetrarch (GoH tetrarch_mk7.ext)

| Plate            | Line    | mm           | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|---------|--------------|--------------------|-----|-----|---------|---------------------------|
| armor1, armor2   | :89-94  | 16           | side add-on [I]    | all | yes | KEEP    | new box                   |
| armor3, armor4   | :95-100 | 4            | track guards       | all | yes | KEEP    | new box                   |
| armor5           | :101    | 4            | external tank      | all | yes | KEEP    | new box                   |

### 2.26 pz3 - Panzer III J (GoH panzer3j.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shield3, shield4 | :10-11 | 10 (20)       | spare tracks       | all | yes | KEEP    | detail6 (7.5) [I] + 1 new |
| shieldw1/w2      | :12-13 | 15            | wheel shields      | all | yes | KEEP    | new box                   |
| cupola           | :69    | 50/10         | cupola             | all | yes | KEEP    | new box                   |
| basket           | :75    | 5             | turret bin         | all | yes | KEEP    | zip1                      |

### 2.27 pz4g - Panzer IV G (GoH panzer4g.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| cupola           | :65-69 | 50/8, bot. 5  | cupola             | all | yes | KEEP    | new box                   |
| basket           | :71    | 5             | turret bin         | all | yes | KEEP    | zip1                      |

### 2.28 mk2a - Matilda II (GoH matilda2_mk3.ext)

| Plate            | Line     | mm          | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|----------|-------------|--------------------|-----|-----|---------|---------------------------|
| shield1, shield2 | :9-10    | 25          | side plates [I]    | all | yes | KEEP    | shield1/2 (22) [I]        |
| armor1, armor2   | :111-122 | 22 (L 40) c | skirts             | all | yes | KEEP    | shieldl1/r1               |
| armor3           | :123     | 4           | external tank      | all | yes | KEEP    | new box                   |
| cupola           | :105     | 60.5/14.5 c | cupola (75/18)     | all | yes | KEEP    | new box                   |

### 2.29 pz6h - Tiger H (GoH tiger1h.ext)

| Plate            | Line   | mm            | Where              | HE  | Pen | Verdict | RobZ volume               |
|------------------|--------|---------------|--------------------|-----|-----|---------|---------------------------|
| shieldl1-7, r1-7 | :23-37 | 4             | mud guards         | all | yes | KEEP    | shieldl2-5/r2-5 + 6 new   |
| detail12         | :38    | 15 (30)       | front spare track  | all | yes | KEEP    | new box                   |
| cupola           | :87    | 64.5/21.0 c   | cupola (80/26)     | all | yes | KEEP    | new box                   |
| basket           | :96    | 5             | turret bin         | all | yes | KEEP    | new box                   |

Insert: hatch 26.


## 3. List A and List B

### 3.1 List A - has a hit box or armour today (owner sentence 1: in the split, real figure, no test)

"Today" = RobZ mm read by armorsim from the RobZ model and data. "Real" = GoH figure after section 1.5.
FIX = the two differ. All FIX rows are [I]: they rest on matching a RobZ volume to a GoH plate by place.

| Unit            | RobZ volume(s)           | Today   | Real    | Note                          |
|-----------------|--------------------------|---------|---------|-------------------------------|
| pz6e            | shieldl1-6, shieldr1-6   | 4       | 4       | mud guards                    |
| pz6e            | zip1                     | 6       | 5       | FIX, basket :97               |
| stug3g          | shieldl1-5, shieldr1-5   | 5       | 5       | skirts                        |
| stug3g          | mgun_shield1             | 6       | 6       |                               |
| stug3g          | detail7                  | 0       | 10      | FIX, spare track :11          |
| brummbar        | shieldl1-6, shieldr1-6   | 5       | 5       | skirts                        |
| brummbar        | detail3, detail4         | 7.5     | 7.5     | RobZ-only                     |
| stuh42          | mgun_shield1             | 6       | 6       |                               |
| stuh42          | mgun_shield2             | 5       | 5       | RobZ-only                     |
| stuh42          | detail7                  | 0       | 10      | FIX, spare track :10          |
| pz4h            | shieldl1-6, shieldr1-5   | 5       | 5       | hull + turret skirts          |
| pz4h            | zip1                     | 6       | 5       | FIX, basket :98               |
| pz4h            | detail7                  | 7.5     | 7.5     | RobZ-only nose track          |
| hetzer          | shieldl1-3, shieldr1-3   | 5       | 5       |                               |
| pz5g            | shieldl1-6, shieldr1-6   | 5       | 5       | 1 = front fenders [I]         |
| pz1             | shield_left, shield_right| 6       | 6       | RobZ-only Flak shields        |
| pz2l            | filterl, filterr         | 10      | 10      | RobZ-only                     |
| t34_2           | detail5                  | 15      | 10      | FIX, spare track :8           |
| jagdpanther     | shieldl*, shieldr*       | 5       | 5       |                               |
| pz3n            | detail6                  | 7.5     | 10      | FIX, spare track :12          |
| pz3n            | skirts, shieldl7         | 5       | 5       |                               |
| pz3n            | zip1                     | 6       | 5       | FIX, basket :90               |
| pz3n            | armor_hull, mantlet      | 20      | 20      | mantlet per outline 6.7 / 6.8 |
| pz3_m           | skirts, shieldl7         | 5       | 5       |                               |
| pz3_m           | armor_turret, armor_hull | 20      | 20      |                               |
| jagdpanzer_iv   | shieldl1-4, shieldr1-4   | 5       | 5       |                               |
| cromwell_mk_vi  | shieldl*, shieldr*       | 10      | 25      | FIX, open point 3             |
| cromwell_mk_vi  | zips                     | 6       | 6       |                               |
| cromwell_mk_vii | armor1/2 match           | check   | 25      | check like mk_vi [I]          |
| cromwell_mk_vii | 3 zips                   | 6       | 6       |                               |
| pz6bh           | shieldl1-7, shieldr1-7   | 5       | 5       |                               |
| m5a1            | shieldl1, shieldr1       | 5       | 5       |                               |
| mk3             | zipr1                    | 6       | 4       | FIX, basket :95               |
| pz3             | detail6                  | 7.5     | 10      | FIX, spare track :10          |
| pz3             | zip1                     | 6       | 5       | FIX, basket :75               |
| pz4g            | zip1                     | 6       | 5       | FIX, basket :71               |
| mk2a            | shield1, shield2         | 22      | 25      | FIX, :9-10                    |
| mk2a            | shieldl1, shieldr1       | 22 / 40 | 22 / 40 | cast skirts                   |
| pz6h            | shieldl2-5, shieldr2-5   | 4       | 4       |                               |
| most tanks      | highlights_mto           | 0       | 0       | marker; stays as it is        |

List A: 40 rows, 13 FIX.

### 3.2 List B - no RobZ volume today (owner sentence 2: new volume only if it bursts HE or affects pen)

Every row marked "new box" in section 2. All are 4 mm or more, so all pass test (a) and test (b).

| Unit            | New boxes                                                 | Left out             |
|-----------------|-----------------------------------------------------------|----------------------|
| pz6e            | 2 mud guards, detail1, detail2, cupola                    |                      |
| stug3g          | 1 spare track, cupola                                     |                      |
| brummbar        | mgun_shield1/2                                            | shield1/2 (no shape) |
| stuh42          | 1 spare track, cupola                                     |                      |
| pz4h            | shield1/2 spare wheels, cupola                            |                      |
| hetzer          | shield1-3 spare tracks, shield4/5 MG shield               |                      |
| pz5g            | detail5-7 spare tracks, cupola                            |                      |
| pz1b, pz1       | shield1/2 spare tracks (each)                             |                      |
| pz38t           | spare tracks, wheel shields, cupola                       |                      |
| t34_2           | fenders, fuel tanks                                       |                      |
| pz2f            | nose shield, wheel shields, cupola                        |                      |
| pz2l            | shield1 front spaced plate                                |                      |
| jagdpanther     | shield1/2 spare tracks                                    |                      |
| pz3n            | 1 spare track, wheel shields, cupola                      |                      |
| pz3_m           | shield3/4 spare tracks, cupola, basket                    |                      |
| jagdpanzer_iv   | shield1 spare track, 6 skirts, detail11/12 spare wheels   | shield (2 x 3 cm)    |
| is2             | fuel tanks, cupola                                        |                      |
| isu122          | detail1-3 spare tracks, fuel tanks, mud guards            |                      |
| cromwell_mk_vi  | shield1-7 spare tracks, detail8/11, armor5 intake         |                      |
| cromwell_mk_vii | shield1, detail3/4, 1 stowage box, armor7 intake          |                      |
| pz6bh           | shield1-8 turret spare tracks, cupola                     |                      |
| mk3             | detail1 fuel tank                                         |                      |
| mk7             | armor1/2, armor3/4 track guards, armor5 tank              |                      |
| pz3             | 1 spare track, wheel shields, cupola                      |                      |
| pz4g            | cupola                                                    |                      |
| mk2a            | armor3 tank, cupola                                       |                      |
| pz6h            | 6 mud guards, detail12, cupola, basket                    |                      |

### 3.3 Totals

| Count                                  | Number                                              |
|----------------------------------------|-----------------------------------------------------|
| Tanks studied                          | 30 (t60 has no small plates)                        |
| GoH plate rows in section 2            | 98                                                  |
| List A rows (incl. RobZ-only)          | 40, of which 13 FIX                                 |
| List B rows that become new boxes      | 64 (56 whole rows + 8 that complete a List A set)   |
| List B rows left out                   | 2 (brummbar shield1/2, jagdpanzer_iv shield)        |

The 64 new-box rows: 17 cupolas, 22 spare-track or spare-wheel rows, 6 wheel / nose shields, 19 thin rows
(fenders, mud guards, fuel tanks, baskets, MG shields, boxes, intakes) [counted from section 2].


## 4. Build list for the new-volume pass (List B, most important first)

| Rank | What                                    | Why                                                          |
|------|-----------------------------------------|--------------------------------------------------------------|
| 1    | Cupolas of heavies and mediums          | biggest pen change; covers the commander                     |
| 2    | Nose / glacis spare tracks 15 mm        | most-hit face; burst all HE short of the glacis              |
| 3    | Turret spare tracks 15 mm               | large area on the turret side                                |
| 4    | Pz II L front spaced plate 20 mm        | 20 mm on a ~30 mm front; changes 20-37 mm gun results        |
| 5    | Wheel / nose shields 15, spare wheels 20| front of light tanks; stops MG, AT rifle and HE              |
| 6    | Other spare tracks 7.5-10 mm            | side / rear; 35-90 m of range for small guns                 |
| 7    | Missing skirts and mud guards (4-5 mm)  | completes List A sets; gaps let HE through                   |
| 8    | 16-25 mm add-ons                        | real armour, small area                                      |
| 9    | Thin items 4-6 mm                       | burst HE, little pen effect, small area                      |

Units per rank:
1. pz6bh 120.9, pz6e / pz6h 64.5, is2 72.6, pz5g 80, mk2a 60.5, pz3 / pz3n / pz3_m / pz4g / pz4h 50, then
   stug3g / stuh42 30, pz38t / pz2f 15. Today the shot meets the thin turret roof or nothing [I].
2. pz6e detail1, pz6h detail12, isu122 detail1-3, cromwell_mk_vi shield1-7 (cost 65-130 m of range for small AP).
3. pz6bh shield1-8, pz6e detail2.
4. pz2l shield1.
5. pz2f, pz38t, pz3, pz3n (wheel shields); pz4h, jagdpanzer_iv (spare wheels).
6. stug3g, stuh42, pz5g, hetzer, pz1, pz1b, pz38t, pz3, pz3n, pz3_m, jagdpanther, jagdpanzer_iv, cromwell_mk_vii.
7. jagdpanzer_iv 6 skirts, pz6h 6 mud guards, pz6e 2 mud guards.
8. mk7 armor1/2, cromwell armor5 / armor7, cromwell detail3/4/8/11.
9. t34_2, is2, isu122, mk3, mk7, mk2a, brummbar, hetzer, pz3_m, pz6h, cromwell_mk_vii.


## 5. Open points (with recommendation)

1. mowas_2.exe and DetonationThickness [T]. plan/reports/exe-diff.md:98 lists the key as as64+goh. If the
   32-bit exe ignores it, HE never bursts on any plate there. Recommendation: one in-game shot test on each exe
   (HE at a skirted Pz IV H side) before building new boxes for the 32-bit build.
2. Extra shell-shatter rolls on plate pierce (tank.inc:122-130) [I]. Each kept plate adds a roll of up to 15 %.
   Recommendation: skip the shatter roll for volumes tagged shield / detail / zip, so plates only cost mm.
3. Cromwell armor1/armor2 identity [I]. GoH calls them "Engine Extra Armor" (25 / 14 / 32); the outline note
   calls the RobZ ones track guards at 10. Recommendation: check the bone in the GoH .mdl and set 25 mm if they
   are the hull side plates.
4. Spare tracks at CastSteel 0.5 [V for GoH, I for RobZ]. Recommendation: keep 0.5 (15/20/30 -> 7.5/10/15) so
   RobZ matches GoH; note it in BALANCE.md. This also sets the List A FIX figures for detail5/6/7.
5. Cupola tags in the pierce chain [I]. Internal damage runs only for body / turret / mantlet / explosive /
   engine. Recommendation: give new cupola boxes the tag turret (or a new crew rule for the commander), or a
   pierced cupola does nothing to the crew.
6. Tiny jagdpanzer_iv shield (:11) and the dead brummbar shield1/2 macro (:10-11) [V]. Both are List B (no
   RobZ volume). The jagdpanzer_iv box is 5 mm, so by sentence 2 it could burst HE, but at 2 x 3 cm it is
   almost never hit. brummbar shield1/2 have an armour value in GoH data only and no shape to copy.
   Recommendation: leave both out; owner to confirm; record in the open-items file so a later model check does
   not re-add them.

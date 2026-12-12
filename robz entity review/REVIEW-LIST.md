# RobZ entity review: review list

Made 2026-12-11 by reviewmap.js. Only the pilot mission ran in the game (2026-12-11). One section per mission,
in the order of the campaign. "fault:" under a row = a known RobZ model fault in those cells (README).
Read a mission from the south-west corner: row 1 is the most southern row, column 1 the most western.
Narrow missions hold several strips side by side: strip 1 runs south to north, then strip 2 starts again in
the south, east of strip 1. Row numbers run on through the strips; the "st" column of a table names the strip.
Wooden posts west of each strip: one post on the first row of the strip and on rows 5, 15, 25 ...,
two posts on rows 10, 20, 30 ... Posts along the south edge: one per column position of each strip.
A wrapped row (too wide for the map) goes on in the next line north: "line" in REVIEW-LIST.tsv.
Cell marks in the tables: the column number when the cell is placed, "." when that state does not apply.
"play" columns are set by the start trigger: they show only when the mission is played, not in the editor.

## Column legends

### Vehicles

Groups: Tanks, Half-tracks APCs, Cars trucks, Guns, Mortars, MGs, Aircraft, Boats, Trains

```
col  name              when  what
  1  intact            load  as delivered, no state block
  2  all broken        load  every component with an _x view bone {State broken}; view from <name>_x
  3  all destroyed     load  every component with an _xx view bone {State destroyed}; view from <name>_xx
  4  wreck             load  vanilla wreck set: SkeletonSrc <name>_xx, Able exploded, Chassis Broken, parts destroyed
  5  burned paint      load  TexMod of the burned texture variant
  6  cannon move       load  Extender cannon {state move}
  7  cannon trailing   load  Extender cannon {state trailing} (packed for towing)
  8  hatches open      play  animate each open / door / hatch sequence
  9  burning           play  effect _burn (not for props cannon: RobZ refuses a gun burn)
 10  exploded          play  effect explosion (RobZ sets exploded itself, or burns the vehicle out)
 11  turret torn off   play  ables add exploded, 1 s later effect tear_turret (props turret only)
 12  gun cut           play  effect tear_guns (RobZ has it only for m4calliope)
 13  sunk              play  animate sink
```

### Buildings, fences, walls

Groups: Buildings, Fences walls

```
col  name              when  what
  1  intact            load  as delivered
  2  ruin              load  SkeletonSrc <name>_x (+ structure_bone crushed when the def has it)
  3  burned paint      load  TexMod of the burned texture variant
  4  ruin burned       load  ruin + burned TexMod
  5  windows broken    load  Extender window, every window bone 0
  6  crushed paint     load  TexMod x / crushed variant
  7  lamps on          load  Extender light, every lamp on
  8  lamps broken      load  Extender light, every lamp broken
  9  break 1           play  effect break once (parts: collapse, staged: stage 1)
 10  break 2           play  effect break twice, 3 s apart (staged)
 11  break 3           play  effect break three times (staged)
 12  burned script     play  effect burn_end (roof hidden + burned TexMod, parts buildings)
 13  animation         play  animate the first door / gate / crush / fall sequence
```

### Flora

Groups: Flora

```
col  name              when  what
  1  normal            load  as delivered
  2  burned 1          load  TexMod first burned variant
  3  burned 2          load  TexMod second burned variant
  4  burned 3          load  TexMod third burned variant
  5  crushed           load  TexMod crushed variant
  6  felled            load  PillarFallen + Simulation Able 1 (trees)
  7  x view            load  SkeletonSrc <name>_x
  8  burning           play  effect burn
```

### Soldiers (skins)

Groups: Soldiers

```
col  name              when  what
  1  alive             load  Human mp/ger/rifle with {Skin "<name>"}
  2  dead              load  Extender vitality {Dead}
  3  burned            load  TexMod burned
  4  burned dead       load  TexMod burned + vitality Dead
  5  on fire           play  effect _burn
```

### Other groups

Groups: Landscape, Weapons, Ammo, Equipment, Gore pieces, Service helpers, Other

```
col  name              when  what
  1  as placed         load  as delivered
  2  x view            load  SkeletonSrc <name>_x
```

### Parts missions (vehicles, one part at a time)

Each vehicle has two rows: "<name> broken" (only that part {State broken}) and "<name> destroyed".
Core columns are the parts at least 20 % of the group have, most common first, the same for the whole group.
A row's other parts follow in extra columns after the core; the "parts:" line under each row names them all.
Core order per group:

- Tanks: 1=trackleft 2=trackright 3=body 4=gun 5=engine 6=turret 7=shieldr1 8=shieldl1 9=shieldl2 10=shieldr2
         11=shieldl3 12=shieldr3
- Half-tracks APCs: 1=body 2=engine 3=wheelleft1 4=wheelright1 5=trackleft 6=trackright 7=turret 8=gun 9=wheelright2
                    10=wheelleft2
- Cars trucks: 1=body 2=wheelright1 3=wheelleft1 4=engine 5=wheelleft2 6=wheelright2 7=cabin 8=bodyback
- Guns: 1=body 2=gun 3=turret 4=wheelleft 5=wheelright
- Mortars: 1=body 2=gun 3=wheelleft 4=wheelright
- MGs: 1=body 2=shield
- Aircraft: 1=body 2=wingl2 3=retract_wheell 4=retract_wheelr 5=wingr2 6=body_back 7=wingleft 8=wingright 9=propeller
            10=wingr3
- Boats: 1=cabin 2=body 3=body_1 4=body_2 5=body_3 6=body_4 7=body_5 8=body_6 9=body_7 10=body_8 11=body_front
         12=body_rear
- Trains: 1=body 2=wheelleft1 3=wheelleft2 4=wheelright2 5=engine 6=wheelright1

### Variants missions

One copy per texture variant ({TexMod "<variant>"}); the variant of each column is
listed per row, because entities have different variants.

## Missions

### 000_pilot

Name: 000 Pilot: 12 rows, every column kind (play this first)
Rows 12, placed objects 75, column pitch 410 units (20.5 m), 18 columns per line, 1 strip.

Pilot rows use the legend of their own group (column numbers as in the legends above).

```
row  st  entity                      cells
  1   1  pz4h                        1 2 3 4 . . . 8 9 10 11
  2   1  t34_0                       1 2 3 4 . . . 8 9 10 11
  3   1  pz6e                        1 2 3 4 . . . 8 9 10 11
     fault: F1 [V] columns 3 4 9 10 11: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert failed:
            invalid bounding box", wreck also enumerator bones not found)
  4   1  3ro                         1 2 3 4 . . . 8 9 10
  5   1  pak40                       1 2 3 4 . 6 7 . . 10
     fault: F2 [I] columns 2: PaK 40 pak40_x view: the barrel stands up / tilted in the broken state (picture only)
  6   1  zis3                        1 2 3 4 . 6 7 . . 10
  7   1  115_corner3                 1 2 3 4 5 . . . 9 . . 12
  8   1  bunker_tunn_roof            1 2 3 4 . . . . 9
  9   1  ardenn_trench_baza_wall_01  1 2 3 4 . . . . 9 . . 12
 10   1  acacia_tree                 1 2 . . . 6 . 8
 11   1  eng-can-cpl                 1 2 3 4 5
 12   1  _tank_com_ger               1 2 . . 5
```

### 001_tank_01

Name: 001 Tanks 01: achilles .. chi-ri_2
Rows 25, placed objects 196, column pitch 423.7 units (21.2 m), 18 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  achilles            1 2 3 4 . . . 8 9 10 11
  2   1  achilles_elite_gun  1 2 3 4 . . . 8 9 10 11
  3   1  archer              1 2 3 4 . . . . 9 10 11
  4   1  bishop              1 2 3 4 . . . . 9 10 11
  5   1  black_prince        1 2 3 4 . . . 8 9 10 11
  6   1  bm_8_24             1 2 3 4 . . . 8 9 10 11
  7   1  brummbar            1 2 3 4 . . . 8 9 10
  8   1  brummbar_early      1 2 3 4 . . . 8 9 10 11
  9   1  bt42                1 2 3 4 . . . 8 9 10 11
 10   1  bt5                 1 2 3 4 . . . 8 9 10 11
 11   1  bt7_35              1 2 3 4 . . . 8 9 10 11
 12   1  bt7_35k             1 2 3 4 . . . 8 9 10 11
 13   1  bt7_37_0            1 2 3 4 . . . 8 9 10 11
 14   1  bt7_37_1            1 2 3 4 . . . 8 9 10 11
 15   1  bt7a                1 2 3 4 . . . 8 9 10 11
 16   1  centurion           1 2 3 4 . . . 8 9 10 11
 17   1  challenger_a30      1 2 3 4 . . . 8 9 10 11
 18   1  challenger_a30_43   1 2 3 4 . . . 8 9 10 11
 19   1  chi-ha120           1 2 3 4 . . . 8 9 10 11
 20   1  chi-ha47            1 2 3 4 . . . 8 9 10 11
 21   1  chi-ha57            1 2 3 4 . . . 8 9 10 11
 22   1  chi-he              1 2 3 4 . . . 8 9 10 11
 23   1  chi-nu              1 2 3 4 . . . 8 9 10 11
 24   1  chi-ri              1 2 3 4 . . . 8 9 10 11
 25   1  chi-ri_2            1 . 3 4 . . . 8 9 10 11
```

### 002_tank_02

Name: 002 Tanks 02: chi-to .. ha-go
Rows 26, placed objects 200, column pitch 506.2 units (25.3 m), 15 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  chi-to               1 2 3 4 . . . 8 9 10 11
  2   1  chi-to_2             1 2 3 4 . . . 8 9 10 11
  3   1  churchill_avre       1 2 3 4 . . . 8 9 10 11
  4   1  churchill_crocodile  1 2 3 4 . . . 8 9 10 11
  5   1  churchill_kangaroo   1 2 3 4 . . . 8 9 10
  6   1  churchill_mk_ix      1 2 3 4 . . . 8 9 10 11
  7   1  churchill_mk_v_cs    1 2 3 4 . . . 8 9 10 11
  8   1  churchill_mk_vii     1 2 3 4 . . . 8 9 10 11
  9   1  cometa34             1 2 3 4 . . . 8 9 10 11
 10   1  cometa34_elite_gun   1 2 3 4 . . . 8 9 10 11
 11   1  cromwell_mk_iv       1 2 3 4 . . . 8 9 10 11
 12   1  cromwell_mk_vi       1 2 3 4 . . . 8 9 10 11
 13   1  cromwell_mk_vii      1 2 3 4 . . . 8 9 10 11
 14   1  cromwell_mk_viii     1 2 3 4 . . . 8 9 10 11
 15   1  crusaderaa1          1 2 3 4 . . . . 9 10 11
 16   1  crusaderaa2          1 2 3 4 . . . . 9 10 11
 17   1  crusaderi            1 2 3 4 . . . 8 9 10 11
 18   1  crusaderics          1 2 3 4 . . . 8 9 10 11
 19   1  crusaderii           1 2 3 4 . . . 8 9 10 11
 20   1  elefant              1 2 3 4 . . . 8 9 10
 21   1  elefant_ger2         1 2 3 4 . . . 8 9 10
 22   1  flammpz38            1 2 3 4 . . . 8 9 10
 23   1  grant_m3             1 2 3 4 . . . 8 9 10 11
 24   1  grant_m3r            1 . 3 4 . . . 8 9 10 11
 25   1  grille               1 2 3 4 . . . . 9 10 11
 26   1  ha-go                1 2 3 4 . . . 8 9 10 11
```

### 003_tank_03

Name: 003 Tanks 03: hetzer .. isu152
Rows 27, placed objects 200, column pitch 466.8 units (23.3 m), 16 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  hetzer           1 2 3 4 . . . 8 9 10
  2   1  hetzer_ger2      1 2 3 4 . . . 8 9 10
  3   1  hetzer_ss        1 . 3 4 . . . 8 9 10
  4   1  ho-i             1 2 3 4 . . . 8 9 10 11
  5   1  ho-ni1           1 2 3 4 . . . . 9 10 11
  6   1  ho-ni2           1 2 3 4 . . . . 9 10 11
  7   1  ho-ni_3          1 2 3 4 . . . 8 9 10
  8   1  ho-ri            1 2 3 4 . . . 8 9 10
  9   1  ho-ri_1          1 2 3 4 . . . 8 9 10
 10   1  ho-ro            1 2 3 4 . . . . 9 10 11
 11   1  hummel           1 2 3 4 . . . 8 9 10
 12   1  is1              1 2 3 4 . . . 8 9 10 11
 13   1  is122            1 2 3 4 . . . 8 9 10 11
 14   1  is122_guard      1 2 3 4 . . . 8 9 10 11
 15   1  is1_guard        1 2 3 4 . . . 8 9 10 11
 16   1  is2              1 2 3 4 . . . 8 9 10 11
 17   1  is2_44           1 2 3 4 . . . 8 9 10 11
 18   1  is2_elite        1 2 3 4 . . . 8 9 10 11
 19   1  is2_elite_44     1 2 3 4 . . . 8 9 10 11
 20   1  is2_guard        1 2 3 4 . . . 8 9 10 11
 21   1  is2_guard_44     1 2 3 4 . . . 8 9 10 11
 22   1  is3              1 2 3 4 . . . 8 9 10 11
 23   1  isu122           1 2 3 4 . . . 8 9 10
 24   1  isu122_44        1 2 3 4 . . . 8 9 10
 25   1  isu122_guard     1 2 3 4 . . . 8 9 10
 26   1  isu122_guard_44  1 2 3 4 . . . 8 9 10
 27   1  isu152           1 2 3 4 . . . 8 9 10
```

### 004_tank_04

Name: 004 Tanks 04: isu152_guard .. l335
Rows 26, placed objects 195, column pitch 451.5 units (22.6 m), 17 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  isu152_guard          1 2 3 4 . . . 8 9 10
  2   1  jagdpanther           1 2 3 4 . . . 8 9 10 11
  3   1  jagdpanther_ss        1 . 3 4 . . . 8 9 10 11
  4   1  jagdpanther_vet       1 2 3 4 . . . 8 9 10 11
  5   1  jagdpanzer_iv         1 2 3 4 . . . 8 9 10
  6   1  jagdpanzer_iv_l48     1 2 3 4 . . . 8 9 10
  7   1  jagdpanzer_iv_l48_ss  1 . 3 4 . . . 8 9 10
  8   1  jagdpanzer_iv_ss      1 . 3 4 . . . 8 9 10
  9   1  jagdpanzer_iv_vet     1 2 3 4 . . . 8 9 10
 10   1  jagdtiger             1 2 3 4 . . . 8 9 10
 11   1  jagdtiger_ger2        1 2 3 4 . . . 8 9 10
 12   1  kblitz                1 . 3 4 . . . 8 9 10 11
 13   1  ke-nu                 1 2 3 4 . . . 8 9 10 11
 14   1  kv1                   1 2 3 4 . . . 8 9 10 11
 15   1  kv1_40                1 2 3 4 . . . 8 9 10 11
 16   1  kv1_41                1 2 3 4 . . . 8 9 10 11
 17   1  kv1_42                1 2 3 4 . . . 8 9 10 11
 18   1  kv1_guard             1 2 3 4 . . . 8 9 10 11
 19   1  kv1s                  1 2 3 4 . . . 8 9 10 11
 20   1  kv1s_42               1 2 3 4 . . . 8 9 10 11
 21   1  kv1s_guard            1 2 3 4 . . . 8 9 10 11
 22   1  kv2                   1 2 3 4 . . . 8 9 10 11
 23   1  kv85                  1 2 3 4 . . . 8 9 10 11
 24   1  kv85_guard            1 2 3 4 . . . 8 9 10 11
 25   1  kv8_41                1 2 3 4 . . . 8 9 10 11
 26   1  l335                  1 2 3 4 . . . 8 9 10
```

### 005_tank_05

Name: 005 Tanks 05: l335c .. m4a1
Rows 26, placed objects 196, column pitch 392.7 units (19.6 m), 19 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  l335c             1 2 3 4 . . . 8 9 10
  2   1  l35lf             1 2 3 4 . . . 8 9 10
  3   1  lvt4              1 2 3 4 . . . . 9 10 11
  4   1  m10wolverine      1 2 3 4 . . . 8 9 10 11
  5   1  m10wolverine_42   1 2 3 4 . . . 8 9 10 11
  6   1  m10wolverine_eng  1 2 3 4 . . . 8 9 10 11
  7   1  m1139             1 2 3 4 . . . 8 9 10 11
  8   1  m12gmc            1 2 3 4 . . . 8 9 10
  9   1  m12gmc_vet        1 2 3 4 . . . 8 9 10
 10   1  m149              1 2 3 4 . . . . 9 10 11
 11   1  m149_vet          1 . 3 4 . . . . 9 10 11
 12   1  m15_contraereo    1 2 3 4 . . . . 9 10 11
 13   1  m18               1 2 3 4 5 . . . 9 10 11
 14   1  m19               1 2 3 4 . . . 8 9 10 11
 15   1  m24               1 2 3 4 . . . 8 9 10 11
 16   1  m26_pershing      1 2 3 4 . . . 8 9 10 11
 17   1  m26_pershing_vet  1 2 3 4 . . . 8 9 10 11
 18   1  m26e4             1 2 3 4 . . . 8 9 10 11
 19   1  m26e4_ace         1 . 3 4 . . . 8 9 10 11
 20   1  m36               1 2 3 4 . . . 8 9 10 11
 21   1  m36_vet           1 2 3 4 . . . 8 9 10 11
 22   1  m36b1             1 2 3 4 . . . . 9 10 11
 23   1  m3grant           1 2 3 4 . . . 8 9 10 11
 24   1  m3stuart_early    1 2 3 4 . . . 8 9 10 11
 25   1  m3stuart_eng      1 . 3 4 . . . 8 9 10 11
 26   1  m4a1              1 2 3 4 . . . 8 9 10 11
```

### 006_tank_06

Name: 006 Tanks 06: m4a1_76w .. m5a1
Rows 25, placed objects 198, column pitch 383.4 units (19.2 m), 20 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  m4a1_76w                1 2 3 4 . . . 8 9 10 11
  2   1  m4a1_76w_eng            1 2 3 4 . . . 8 9 10 11
  3   1  m4a1_eng                1 2 3 4 . . . 8 9 10 11
  4   1  m4a2                    1 2 3 4 . . . 8 9 10 11
  5   1  m4a2_76w                1 2 3 4 . . . 8 9 10 11
  6   1  m4a3_105                1 2 3 4 . . . 8 9 10 11
  7   1  m4a3_75                 1 2 3 4 . . . 8 9 10 11
  8   1  m4a3_zippo              1 2 3 4 . . . 8 9 10 11
  9   1  m4a3c                   1 2 3 4 . . . 8 9 10 11 12
 10   1  m4a3e2_jumbo            1 2 3 4 . . . 8 9 10 11
 11   1  m4a3e2_jumbo_76         1 2 3 4 . . . 8 9 10 11
 12   1  m4a3e2_jumbo_76_vet     1 2 3 4 . . . 8 9 10 11
 13   1  m4a3e8                  1 2 3 4 . . . 8 9 10 11
 14   1  m4a3e8_fury             1 2 3 4 . . . 8 9 10 11
 15   1  m4a3m                   1 2 3 4 . . . 8 9 10
 16   1  m4a3m_eng               1 2 3 4 . . . 8 9 10
 17   1  m4a3m_eng_single        1 . 3 4 . . . 8 9 10
 18   1  m4a4                    1 2 3 4 . . . 8 9 10 11
 19   1  m4a4_firefly            1 2 3 4 . . . 8 9 10 11
 20   1  m4a4_firefly_elite_gun  1 2 3 4 . . . 8 9 10 11
 21   1  m4a4_firefly_tulip      1 2 3 4 . . . 8 9 10 11
 22   1  m4a4_firefly_vet        1 2 3 4 . . . 8 9 10 11
 23   1  m4a4_tulip              1 2 3 4 . . . 8 9 10 11 12
 24   1  m4sherman               1 2 3 4 . . . 8 9 10 11
 25   1  m5a1                    1 2 3 4 . . . 8 9 10 11
```

### 007_tank_07

Name: 007 Tanks 07: m5a1_eng .. ostwind_ger2
Rows 27, placed objects 200, column pitch 382.7 units (19.1 m), 20 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  m5a1_eng      1 2 3 4 . . . 8 9 10 11
  2   1  m7            1 2 3 4 . . . . 9 10 11
  3   1  m7518         1 2 3 4 . . . 8 9 10
  4   1  m7_eng        1 2 3 4 . . . . 9 10 11
  5   1  m8            1 2 3 4 . . . . 9 10 11
  6   1  m9053         1 2 3 4 . . . . 9 10 11
  7   1  m9053_vet     1 . 3 4 . . . . 9 10 11
  8   1  marder_3h     1 2 3 4 . . . 8 9 10
  9   1  marder_3m     1 2 3 4 . . . 8 9 10 11
 10   1  marder_3m_ss  1 . 3 4 . . . 8 9 10 11
 11   1  matildamk1    1 2 3 4 . . . 8 9 10 11
 12   1  mk10_single   1 . . . . . . . . 10
 13   1  mk2a          1 2 3 4 . . . 8 9 10 11
 14   1  mk3           1 2 3 4 . . . 8 9 10 11
 15   1  mk3_43        1 2 3 4 . . . 8 9 10 11
 16   1  mk4           1 2 3 4 . . . 8 9 10 11
 17   1  mk4_42        1 2 3 4 . . . 8 9 10 11
 18   1  mk6           1 2 3 4 . . . 8 9 10 11
 19   1  mk6_42        1 2 3 4 . . . 8 9 10 11
 20   1  mk7           1 2 3 4 . . . 8 9 10 11
 21   1  mk7_43        1 2 3 4 . . . 8 9 10 11
 22   1  nashorn       1 2 3 4 . . . 8 9 10 11
 23   1  nashorn_ger2  1 2 3 4 . . . 8 9 10 11
 24   1  nashorn_ss    1 . 3 4 . . . 8 9 10 11
 25   1  nimrod        1 2 3 4 . . . 8 9 10 11
 26   1  ostwind       1 2 3 4 . . . 8 9 10 11
 27   1  ostwind_ger2  1 2 3 4 . . . 8 9 10 11
```

### 008_tank_08

Name: 008 Tanks 08: ot34_2 .. pz3n_ss
Rows 27, placed objects 195, column pitch 530.9 units (26.5 m), 14 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  ot34_2               1 2 3 4 . . . 8 9 10 11
  2   1  ot_t34_3             1 . 3 4 . . . 8 9 10 11
  3   1  p40                  1 2 3 4 . . . 8 9 10 11
  4   1  panther5g_hungarian  1 . 3 4 . . . 8 9 10 11
  5   1  pg1_single           1 . . 4 . . . . 9 10
  6   1  pg1_single_x         1 . . . . . . . 9 10
  7   1  pg1_single_xx        1 . . . . . . . 9 10
  8   1  pz1                  1 2 3 4 . . . . 9 10 11
  9   1  pz1_ger2             1 2 3 4 . . . . 9 10 11
 10   1  pz1b                 1 2 3 4 . . . 8 9 10 11
 11   1  pz1b_ger2            1 2 3 4 . . . 8 9 10 11
 12   1  pz2f                 1 2 3 4 . . . 8 9 10 11
 13   1  pz2l                 1 2 3 4 . . . 8 9 10 11
 14   1  pz3                  1 2 3 4 . . . 8 9 10 11
 15   1  pz3_ger2             1 2 3 4 . . . 8 9 10 11
 16   1  pz3_l                1 2 3 4 . . . 8 9 10 11
 17   1  pz3_m                1 2 3 4 . . . 8 9 10 11
 18   1  pz3_m_flamer         1 2 3 4 . . . 8 9 10 11
 19   1  pz3_m_ss             1 . 3 4 . . . 8 9 10 11
 20   1  pz3e                 1 2 3 4 . . . 8 9 10 11
 21   1  pz3f                 1 2 3 4 . . . 8 9 10 11
 22   1  pz3f_ger2            1 2 3 4 . . . 8 9 10 11
 23   1  pz3j                 1 2 3 4 . . . 8 9 10 11
 24   1  pz3m                 1 2 3 4 . . . 8 9 10
 25   1  pz3n                 1 2 3 4 . . . 8 9 10 11
 26   1  pz3n_42              1 2 3 4 . . . 8 9 10 11
 27   1  pz3n_ss              1 . 3 4 . . . 8 9 10 11
```

### 009_tank_09

Name: 009 Tanks 09: pz4d .. pz6e_ger2
Rows 25, placed objects 199, column pitch 650 units (32.5 m), 11 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  pz4d          1 2 3 4 . . . 8 9 10 11
  2   1  pz4e          1 2 3 4 . . . 8 9 10 11
  3   1  pz4f          1 2 3 4 . . . 8 9 10 11
  4   1  pz4g          1 2 3 4 . . . 8 9 10 11
  5   1  pz4g_42       1 2 3 4 . . . 8 9 10 11
  6   1  pz4g_ger2     1 2 3 4 . . . 8 9 10 11
  7   1  pz4h          1 2 3 4 . . . 8 9 10 11
  8   1  pz4h_ger2     1 2 3 4 . . . 8 9 10 11
  9   1  pz4h_vet      1 2 3 4 . . . 8 9 10 11
 10   1  pz4j          1 2 3 4 . . . 8 9 10 11
 11   1  pz4j_vet      1 2 3 4 . . . 8 9 10 11
 12   1  pz5a          1 2 3 4 . . . 8 9 10 11
 13   1  pz5d          1 2 3 4 . . . 8 9 10 11
 14   1  pz5g          1 2 3 4 . . . 8 9 10 11
 15   1  pz5g_ace      1 2 3 4 . . . 8 9 10 11
 16   1  pz5g_ger2     1 2 3 4 . . . 8 9 10 11
 17   1  pz5g_veteran  1 2 3 4 . . . 8 9 10 11
 18   1  pz6bh         1 2 3 4 . . . 8 9 10 11
 19   1  pz6bh_ace     1 2 3 4 . . . 8 9 10 11
 20   1  pz6bh_ger2    1 2 3 4 . . . 8 9 10 11
 21   1  pz6bh_ss      1 . 3 4 . . . 8 9 10 11
 22   1  pz6bh_vet     1 2 3 4 . . . 8 9 10 11
 23   1  pz6e          1 2 3 4 . . . 8 9 10 11
     fault: F1 [V] columns 3 4 9 10 11: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert failed:
            invalid bounding box", wreck also enumerator bones not found)
 24   1  pz6e_ace      1 2 3 4 . . . 8 9 10 11
 25   1  pz6e_ger2     1 2 3 4 . . . 8 9 10 11
     fault: F1 [V] columns 3 4 9 10 11: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert failed:
            invalid bounding box", wreck also enumerator bones not found)
```

### 010_tank_10

Name: 010 Tanks 10: pz6e_hun .. stug3g_vet
Rows 20, placed objects 138, column pitch 472.7 units (23.6 m), 16 columns per line, 1 strip.

```
row  st  entity          cells
  1   1  pz6e_hun        1 . 3 4 . . . 8 9 10 11
     fault: F1 [V] columns 3 4 9 10 11: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert failed:
            invalid bounding box", wreck also enumerator bones not found)
  2   1  pz6e_hun_vet    1 . 3 4 . . . 8 9 10 11
     fault: F1 [V] columns 3 4 9 10 11: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert failed:
            invalid bounding box", wreck also enumerator bones not found)
  3   1  pz6e_hungarian  1 . 3 4 . . . 8 9 10 11
     fault: F1 [V] columns 3 4 9 10 11: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert failed:
            invalid bounding box", wreck also enumerator bones not found)
  4   1  pz6h            1 2 3 4 . . . 8 9 10 11
  5   1  pzkpfw38t_aufk  1 . 3 4 . . . 8 9 10 11
  6   1  pzkpfw38t_b     1 2 3 4 . . . 8 9 10 11
  7   1  pzkpfw756       1 2 3 4 . . . 8 9 10 11
  8   1  sdkfz138_1      1 2 3 4 . . . 8 9 10
  9   1  sdkfz182b       1 2 3 4 . . . 8 9 10 11
 10   1  sdkfz303        1 . . . . . . . 9 10
 11   1  sig33b          1 2 3 4 . . . 8 9 10
 12   1  ss-d            1 2 3 4 . . . 8 9 10
 13   1  ss-ki           1 . 3 4 . . . 8 9 10
 14   1  ss-ki_single    1 . 3 4 . . . 8 9 10
 15   1  stug3e          1 2 3 4 . . . 8 9 10
 16   1  stug3f          1 2 3 4 . . . 8 9 10
 17   1  stug3f_8        1 2 3 4 . . . 8 9 10
 18   1  stug3g          1 2 3 4 . . . 8 9 10
 19   1  stug3g_ace      1 2 3 4 . . . 8 9 10
 20   1  stug3g_vet      1 2 3 4 . . . 8 9 10
```

### 011_tank_11

Name: 011 Tanks 11: stug4g .. sturmtiger
Rows 5, placed objects 35, column pitch 574.2 units (28.7 m), 13 columns per line, 1 strip.

```
row  st  entity      cells
  1   1  stug4g      1 2 3 4 . . . 8 9 10
  2   1  stug4g_vet  1 2 3 4 . . . 8 9 10
  3   1  stuh42      1 2 3 4 . . . 8 9 10
  4   1  stuh42_vet  1 2 3 4 . . . 8 9 10
  5   1  sturmtiger  1 2 3 4 . . . 8 9 10
```

### 012_tank_12

Name: 012 Tanks 12: su100 .. t34m
Rows 25, placed objects 195, column pitch 644.2 units (32.2 m), 11 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  su100          1 2 3 4 . . . 8 9 10
  2   1  su100_guard    1 2 3 4 . . . 8 9 10
  3   1  su122          1 2 3 4 . . . 8 9 10
  4   1  su152          1 2 3 4 . . . 8 9 10 11
  5   1  su76           1 2 3 4 . . . 8 9 10 11
  6   1  su76_guard     1 2 3 4 . . . 8 9 10 11
  7   1  su85           1 2 3 4 . . . 8 9 10
  8   1  su85_guard     1 2 3 4 . . . 8 9 10
  9   1  t26            1 2 3 4 . . . 8 9 10 11
 10   1  t34_0          1 2 3 4 . . . 8 9 10 11
 11   1  t34_1          1 2 3 4 . . . 8 9 10 11
 12   1  t34_2          1 2 3 4 . . . 8 9 10 11
 13   1  t34_2_ger      1 2 3 4 . . . 8 9 10 11
 14   1  t34_2_guard    1 2 3 4 . . . 8 9 10 11
 15   1  t34_3          1 2 3 4 . . . 8 9 10 11
 16   1  t34_3_43       1 2 3 4 . . . 8 9 10 11
 17   1  t34_3_elite    1 2 3 4 . . . 8 9 10 11
 18   1  t34_3_fin      1 2 3 4 . . . 8 9 10 11
 19   1  t34_3_fin_vet  1 2 3 4 . . . 8 9 10 11
 20   1  t34_3_ger2     1 2 3 4 . . . 8 9 10 11
 21   1  t34_3_guard    1 2 3 4 . . . 8 9 10 11
 22   1  t34_41         1 2 3 4 . . . 8 9 10 11
 23   1  t34_42         1 2 3 4 . . . 8 9 10 11
 24   1  t34_42m        1 2 3 4 . . . 8 9 10 11
 25   1  t34m           1 2 3 4 . . . 8 9 10 11
```

### 013_tank_13

Name: 013 Tanks 13: t34m_single .. zsu37
Rows 23, placed objects 176, column pitch 554.1 units (27.7 m), 13 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  t34m_single    1 . 3 4 . . . 8 9 10 11
  2   1  t60            1 2 3 4 . . . 8 9 10 11
  3   1  t70            1 2 3 4 . . . 8 9 10 11
  4   1  t70_guard      1 2 3 4 . . . 8 9 10 11
  5   1  tacam_r2       1 2 3 4 . . . . 9 10 11
  6   1  tacam_t60      1 2 3 4 . . . 8 9 10 11
  7   1  toldi1         1 2 3 4 . . . 8 9 10 11
  8   1  toldi1_rocket  1 2 3 4 . . . 8 9 10 11
  9   1  toldi2         1 2 3 4 . . . 8 9 10 11
 10   1  turan1         1 2 3 4 . . . 8 9 10 11
 11   1  turan1_44      1 . 3 4 . . . 8 9 10 11
 12   1  turan2         1 2 3 4 . . . 8 9 10 11
 13   1  turan2_vet     1 2 3 4 . . . 8 9 10 11
 14   1  turan3         1 2 3 4 . . . 8 9 10 11
 15   1  turan3_vet     1 2 3 4 . . . 8 9 10 11
 16   1  veteran_tiger  1 2 3 4 . . . 8 9 10 11
 17   1  welberwind     1 2 3 4 . . . 8 9 10 11
 18   1  wespe          1 2 3 4 . . . 8 9 10
 19   1  wespe_ger2     1 2 3 4 . . . 8 9 10
 20   1  zis_30         1 2 3 4 . . . 8 9 10 11
 21   1  zrinyi1        1 2 3 4 . . . 8 9 10
 22   1  zrinyi2        1 2 3 4 . . . 8 9 10
 23   1  zsu37          1 2 3 4 . . . . 9 10 11
```

### 014_btr_01

Name: 014 Half-tracks APCs 01: ab41 .. mk2daimler_lj
Rows 27, placed objects 196, column pitch 607.1 units (30.4 m), 12 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  ab41                1 2 3 4 . . . 8 9 10 11
  2   1  ba11                1 2 3 4 . . . 8 9 10 11
  3   1  ba64                1 2 3 4 . . . 8 9 10 11
  4   1  csaba39m            1 2 3 4 . . . 8 9 10 11
  5   1  csaba40m            1 2 3 4 . . . 8 9 10 11
  6   1  gun_carrier_3_inch  1 2 3 4 . . . . 9 10
  7   1  ha-to               1 2 3 4 . . . 8 9 10 11
  8   1  ho-ha3mgun          1 2 3 4 . . . 8 9 10
  9   1  ho-ha3mgun_single   1 . 3 4 . . . 8 9 10
 10   1  humber              1 2 3 4 . . . 8 9 10 11
 11   1  lancia1zm           1 2 3 4 . . . 8 9 10 11
 12   1  m16                 1 2 3 4 . . . 8 9 10 11
 13   1  m20                 1 2 3 4 . . . 8 9 10
 14   1  m2halftrack_2       1 2 3 4 . . . 8 9 10
 15   1  m3                  1 2 3 4 . . . 8 9 10
 16   1  m3_eng              1 2 3 4 . . . 8 9 10
 17   1  m3_eng_single       1 . 3 4 . . . 8 9 10
 18   1  m3_rus              1 . 3 4 . . . 8 9 10
 19   1  m3_rus_single       1 . 3 4 . . . 8 9 10
 20   1  m3_single           1 . 3 4 . . . 8 9 10
 21   1  m3_usa_single       1 . 3 4 . . . 8 9 10
 22   1  m3a1scout           1 2 3 4 . . . 8 9 10
 23   1  m4halftrack         1 2 3 4 . . . 8 9 10 11
 24   1  m8grayhound         1 2 3 4 . . . 8 9 10 11
 25   1  mk2daimler          1 2 3 4 . . . 8 9 10 11
 26   1  mk2daimler_43       1 2 3 4 . . . 8 9 10 11
 27   1  mk2daimler_lj       1 2 3 4 . . . 8 9 10 11
```

### 015_btr_02

Name: 015 Half-tracks APCs 02: np_m15a1 .. sdkfz222
Rows 26, placed objects 195, column pitch 567.2 units (28.4 m), 13 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  np_m15a1            1 2 3 4 . . . 8 9 10 11
  2   1  np_m5               1 2 3 4 . . . 8 9 10
  3   1  np_sdkfz231         1 2 3 4 . . . 8 9 10 11
  4   1  np_sdkfz234_1       1 2 3 4 . . . 8 9 10 11
  5   1  np_sdkfz234_3       1 2 3 4 . . . 8 9 10
  6   1  np_sdkfz234_4       1 2 3 4 . . . 8 9 10
  7   1  np_sdkfz250_1       1 2 3 4 . . . 8 9 10 11
  8   1  np_sdkfz250_10      1 2 3 4 . . . 8 9 10
  9   1  np_sdkfz250_7       1 2 3 4 . . . 8 9 10
 10   1  np_sdkfz250_9       1 2 3 4 . . . 8 9 10 11
 11   1  np_sdkfz251_1       1 2 3 4 . . . 8 9 10
 12   1  np_sdkfz251_10      1 2 3 4 . . . 8 9 10
 13   1  np_sdkfz251_16      1 2 3 4 . . . . 9 10
 14   1  np_sdkfz251_17      1 2 3 4 . . . 8 9 10 11
 15   1  np_sdkfz251_1_late  1 2 3 4 . . . 8 9 10
 16   1  np_sdkfz251_1w      1 2 3 4 . . . 8 9 10
 17   1  np_sdkfz251_4       1 . 3 4 . . . 8 9 10
 18   1  np_sdkfz251_9       1 2 3 4 . . . 8 9 10 11
 19   1  np_sdkfz8_flak      1 2 3 4 . . . 8 9 10 11
 20   1  np_t15              1 2 3 4 . . . 8 9 10 11
 21   1  np_t19              1 2 3 4 . . . 8 9 10 11
 22   1  np_t48              1 2 3 4 . . . 8 9 10 11
 23   1  np_t48_en           1 2 3 4 . . . 8 9 10 11
 24   1  np_t48_us           1 2 3 4 . . . 8 9 10 11
 25   1  panhard_rom         1 2 3 4 . . . 8 9 10 11
 26   1  sdkfz222            1 2 3 4 . . . 8 9 10 11
```

### 016_btr_03

Name: 016 Half-tracks APCs 03: sdkfz223 .. type93scout
Rows 28, placed objects 198, column pitch 429.6 units (21.5 m), 17 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  sdkfz223                1 2 3 4 . . . 8 9 10 11
  2   1  sdkfz232                1 2 3 4 . . . 8 9 10 11
  3   1  sdkfz234                1 2 3 4 . . . 8 9 10 11
  4   1  sdkfz234_1              1 2 3 4 . . . . 9 10 11
  5   1  sdkfz234_3              1 2 3 4 . . . . 9 10 11
  6   1  sdkfz234_4              1 2 3 4 . . . . 9 10 11
  7   1  sdkfz234_ger2           1 2 3 4 . . . 8 9 10 11
  8   1  sdkfz250_1              1 2 3 4 . . . 8 9 10
  9   1  sdkfz250_11             1 2 3 4 . . . 8 9 10
 10   1  sdkfz250_1_single       1 . 3 4 . . . 8 9 10
 11   1  sdkfz251_1              1 2 3 4 . . . 8 9 10
 12   1  sdkfz251_1_late         1 2 3 4 . . . 8 9 10
 13   1  sdkfz251_1_late_single  1 . 3 4 . . . 8 9 10
 14   1  sdkfz251_1_late_ss      1 . 3 4 . . . 8 9 10
 15   1  sdkfz251_1_single       1 . 3 4 . . . 8 9 10
 16   1  sdkfz251_1_stuka        1 2 3 4 . . . 8 9 10 11
 17   1  sdkfz301wanze           1 2 3 4 . . . . 9 10
 18   1  sdkfz4                  1 2 3 4 . . . . 9 10 11
 19   1  sdkfz7                  1 2 3 4 . . . . 9 10
 20   1  sdkfz7_2                1 2 3 4 . . . 8 9 10
 21   1  sdkfz8                  1 2 3 4 . . . . 9 10
 22   1  staghound               1 2 3 4 . . . 8 9 10 11
 23   1  staghound_e1            1 2 3 4 . . . 8 9 10 11
 24   1  staghound_mk3           1 2 3 4 . . . 8 9 10 11
 25   1  steyr_rso               1 2 3 4 . . . 8 9 10
 26   1  t20                     1 2 3 4 . . . 8 9 10
 27   1  t20_fin                 1 2 3 4 . . . 8 9 10
 28   1  type93scout             1 2 3 4 . . . 8 9 10 11
```

### 017_btr_04

Name: 017 Half-tracks APCs 04: universal_carrier .. zgkw303f
Rows 4, placed objects 24, column pitch 300 units (15 m), 25 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  universal_carrier       1 2 3 4 . . . . 9 10
  2   1  universal_carrier_ptrs  1 . 3 4 . . . . 9 10
  3   1  wasp                    1 2 3 4 . . . . 9 10
  4   1  zgkw303f                1 2 3 4 . . . 8 9 10
```

### 018_car_01

Name: 018 Cars trucks 01: 3ro .. fiat626_art
Rows 28, placed objects 195, column pitch 573.3 units (28.7 m), 13 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  3ro               1 2 3 4 . . . 8 9 10
  2   1  as423             1 2 3 4 . . . . 9 10 11
  3   1  bedford           1 2 3 4 . . . 8 9 10
  4   1  bedford_art       1 2 3 4 . . . 8 9 10
  5   1  bedford_eng       1 2 3 4 . . . 8 9 10
  6   1  bedford_inf       1 2 3 4 . . . 8 9 10
  7   1  blitz3_6          1 2 3 4 . . . 8 9 10
  8   1  blitz3_6_ger2     1 2 3 4 . . . 8 9 10
  9   1  blitz3_6art       1 2 3 4 . . . 8 9 10
 10   1  blitz3_6art_ger2  1 2 3 4 . . . 8 9 10
 11   1  blitz3_6eng       1 2 3 4 . . . 8 9 10
 12   1  blitz3_6eng_ger2  1 2 3 4 . . . 8 9 10
 13   1  blitz3_6f         1 2 3 4 . . . 8 9 10
 14   1  blitz3_6inf       1 2 3 4 . . . 8 9 10
 15   1  blitz3_6m         1 2 3 4 . . . 8 9 10
 16   1  bm13              1 2 3 4 . . . 8 9 10
 17   1  bm8-48            1 2 3 4 . . . 8 9 10
 18   1  botond            1 2 3 4 . . . 8 9 10
 19   1  botond2           1 2 3 4 . . . 8 9 10
 20   1  dodge             1 2 3 4 . . . . 9 10
 21   1  dodgewc55         1 2 3 4 . . . . 9 10 11
 22   1  fiat35            1 2 3 4 . . . 8 9 10
 23   1  fiat35_ai         1 2 3 4 . . . 8 9 10
 24   1  fiat35_art        1 2 3 4 . . . 8 9 10
 25   1  fiat35_bomb       1 2 3 4 . . . 8 9 10
 26   1  fiat35_eng        1 2 3 4 . . . 8 9 10
 27   1  fiat626           1 2 3 4 . . . 8 9 10
 28   1  fiat626_art       1 2 3 4 . . . 8 9 10
```

### 019_car_02

Name: 019 Cars trucks 02: fiataa35 .. np_sdkfz8
Rows 29, placed objects 196, column pitch 374 units (18.7 m), 20 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  fiataa35                   1 2 3 4 . . . 8 9 10 11
  2   1  gaz67                      1 2 3 4 . . . . 9 10
  3   1  gaz67b                     1 2 3 4 . . . . 9 10
  4   1  gazaaa4m                   1 2 3 4 . . . 8 9 10 11
  5   1  gmc_art                    1 2 3 4 . . . 8 9 10
  6   1  gmc_cckw                   1 2 3 4 . . . . 9 10
  7   1  gmc_eng                    1 2 3 4 . . . 8 9 10
  8   1  gmc_fuel                   1 2 3 4 . . . 8 9 10
  9   1  gmc_inf                    1 2 3 4 . . . 8 9 10
 10   1  guzzi-sa500                1 2 3 4 . . . . 9 10
 11   1  hd                         1 2 3 4 . . . . 9 10
 12   1  horch                      1 2 3 4 . . . 8 9 10
 13   1  isuzutx40                  1 2 3 4 . . . 8 9 10
 14   1  isuzutx40_aa               1 2 3 4 . . . 8 9 10 11
 15   1  isuzutx40_eng              1 2 3 4 . . . 8 9 10
 16   1  isuzutx40_inf              1 2 3 4 . . . 8 9 10
 17   1  isuzutx40_mort             1 2 3 4 . . . 8 9 10
 18   1  isuzutx40art               1 2 3 4 . . . 8 9 10
 19   1  k50_tractor                1 2 3 4 . . . . 9 10
 20   1  kfz15                      1 2 3 4 . . . 8 9 10
 21   1  kfz15_gun                  1 2 3 4 . . . 8 9 10
 22   1  kubel                      1 2 3 4 . . . 8 9 10
 23   1  kubel_mgun                 1 2 3 4 . . . 8 9 10
 24   1  kubel_mgun_34              1 . 3 4 . . . 8 9 10
 25   1  m72                        1 2 3 4 . . . . 9 10
 26   1  np_bm31                    1 2 3 4 . . . 8 9 10
 27   1  np_sdkfz251_1_late_single  1 . 3 4 . . . 8 9 10
 28   1  np_sdkfz251_hun            1 2 3 4 . . . 8 9 10
 29   1  np_sdkfz8                  1 2 3 4 . . . . 9 10
```

### 020_car_03

Name: 020 Cars trucks 03: np_sdkfz8_single .. zis5inf
Rows 19, placed objects 115, column pitch 312.7 units (15.6 m), 24 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  np_sdkfz8_single  1 . 3 4 . . . . 9 10
  2   1  np_willys50       1 2 3 4 . . . . 9 10
  3   1  np_willysat       1 2 3 4 . . . . 9 10
  4   1  np_willysmb       1 2 3 4 . . . . 9 10
  5   1  np_willysmb_50    1 . 3 4 . . . . 9 10
  6   1  np_willysmb_en    1 2 3 4 . . . . 9 10
  7   1  r12               1 2 3 4 . . . . 9 10
  8   1  r12_34            1 . 3 4 . . . . 9 10
  9   1  r12_ger2          1 2 3 4 . . . . 9 10
 10   1  schwimmwagen      1 2 3 4 . . . . 9 10
 11   1  type97            1 2 3 4 . . . . 9 10
 12   1  universal         1 2 3 4 . . . . 9 10
 13   1  willysat          1 2 3 4 . . . . 9 10
 14   1  willysmb          1 2 3 4 . . . . 9 10
 15   1  willysmb_eng      1 2 3 4 . . . . 9 10
 16   1  zis5              1 2 3 4 . . . 8 9 10
 17   1  zis5art           1 2 3 4 . . . 8 9 10
 18   1  zis5eng           1 2 3 4 . . . 8 9 10
 19   1  zis5inf           1 2 3 4 . . . 8 9 10
```

### 021_gun_01

Name: 021 Guns 01: 120mm_l50 .. browning_stan_fix
Rows 34, placed objects 200, column pitch 498.9 units (24.9 m), 15 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  120mm_l50               1 2 3 4 . . . . . 10
  2   1  120mm_l50_single        1 2 3 4 . . . . . 10
  3   1  120mm_l50_single_x      1 . . . . . . . 9 10
  4   1  120mm_l50_single_xx     1 . . . . . . . 9 10
  5   1  155gpf                  1 2 3 4 . 6 7 . . 10
  6   1  155mm_mle1917           1 2 3 4 . 6 7 . . 10
  7   1  15_cm_sig33             1 2 3 4 . 6 7 . . 10
  8   1  17cm_kanone             1 . 3 4 . 6 7 . . 10
  9   1  203b4                   1 2 3 4 . . . . 9 10
 10   1  20mm_breda_1935         1 2 3 4 . . . . . 10
 11   1  22                      1 2 3 4 . 6 7 . . 10
 12   1  280br5                  1 2 3 4 . . . . 9 10
 13   1  2cm_flak38              1 2 3 4 . 6 7 . . 10
 14   1  2cm_flak38_fix          1 2 3 4 . . . . . 10
 15   1  2cm_flakvierling38      1 2 3 4 . 6 7 . . 10
 16   1  2cm_flakvierling38_fix  1 2 3 4 . . . . . 10
 17   1  37mm_bofors             1 2 3 4 . 6 7 . . 10
 18   1  37mm_flak_36            1 2 3 4 . 6 7 . . 10
 19   1  37mm_flak_36_fix        1 2 3 4 . . . . . 10
 20   1  44m_buzoganyveto        1 2 3 4 . . . . . 10
 21   1  75mm_leig18             1 2 3 4 . 6 7 . . 10
 22   1  76mm_m1909              1 2 3 4 . . . . . 10
 23   1  76mm_m1909_bul          1 2 3 4 . . . . . 10
 24   1  76mm_m1909_fin          1 2 3 4 . 6 7 . . 10
 25   1  bl45                    1 2 3 4 . 6 7 . . 10
 26   1  bl6                     1 2 3 4 . 6 7 . . 10
 27   1  bl72                    1 2 3 4 . 6 7 . . 10
 28   1  bm37                    1 2 3 4 . 6 7 . . 10
 29   1  bofors                  1 2 3 4 . 6 7 . . 10
 30   1  bredam31                1 . 3 4 . . . . . 10
 31   1  bredasafat77_stan       1 2 3 4 . . . . . 10
 32   1  brixia45                1 2 3 4 . 6 7 . . 10
 33   1  browning_stan           1 2 3 4 . . . . . 10
 34   1  browning_stan_fix       1 2 3 4 . . . . . 10
```

### 022_gun_02

Name: 022 Guns 02: bs3 .. longtom_155mm
Rows 32, placed objects 195, column pitch 439.2 units (22 m), 17 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  bs3                 1 2 3 4 . 6 7 . . 10
  2   1  bs3_guard           1 2 3 4 . 6 7 . . 10
  3   1  cannone7527         1 2 3 4 . 6 7 . . 10
  4   1  cannone9053         1 2 3 4 . 6 7 . . 10
  5   1  d1                  1 2 3 4 . 6 7 . . 10
  6   1  degtyarev_stan      1 2 3 4 . . . . . 10
  7   1  degtyarev_stan_fix  1 2 3 4 . . . . . 10
  8   1  dshk_stan           1 2 3 4 . 6 7 . . 10
  9   1  dshk_stank          1 2 3 4 . 6 7 . . 10
 10   1  dshk_zenit          1 2 3 4 . 6 7 . . 10
 11   1  elite_resita        1 . 3 4 . 6 7 . . 10
 12   1  flak18              1 2 3 4 . 6 7 . . 10
 13   1  flak18a             1 2 3 4 . 6 7 . . 10
 14   1  flak36a             1 2 3 4 . . . . . 10
 15   1  flak36a_fin         1 . 3 4 . . . . . 10
 16   1  flak36a_vet         1 2 3 4 . 6 7 . . 10
 17   1  flak37              1 2 3 4 . 6 7 . . 10
 18   1  flak37_ger2         1 2 3 4 . 6 7 . . 10
 19   1  flak38              1 2 3 4 . . . . . 10
 20   1  flak38_wheeled      1 2 3 4 . 6 7 . . 10
 21   1  flak41              1 2 3 4 . . . . . 10
 22   1  flak41_single       1 2 3 4 . . . . . 10
 23   1  flak41_single_x     1 . . . . . . . 9 10
 24   1  flak41_single_xx    1 . . . . . . . 9 10
 25   1  k18                 1 2 3 4 . . . . . 10
 26   1  k61                 1 2 3 4 . 6 7 . . 10
 27   1  k61_fix             1 2 3 4 . . . . . 10
 28   1  karlthor            1 2 3 4 . . . . 9 10
 29   1  land_mattress       1 2 3 4 . 6 7 . . 10
 30   1  lefh18              1 2 3 4 . 6 7 . . 10
 31   1  lefh18_ger2         1 2 3 4 . 6 7 . . 10
 32   1  longtom_155mm       1 2 3 4 . 6 7 . . 10
```

### 023_gun_03

Name: 023 Guns 03: longtom_155mm_vet .. nebelwerfer41_2
Rows 30, placed objects 194, column pitch 386.6 units (19.3 m), 19 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  longtom_155mm_vet  1 2 3 4 . 6 7 . . 10
  2   1  m114               1 2 3 4 . 6 7 . . 10
  3   1  m114_vet           1 2 3 4 . 6 7 . . 10
  4   1  m115               1 2 3 4 . 6 7 . . 10
  5   1  m115_vet           1 2 3 4 . 6 7 . . 10
  6   1  m1_57mm            1 2 3 4 . 6 7 . . 10
  7   1  m1mortar           1 2 3 4 . 6 7 . . 10
  8   1  m2a1l              1 2 3 4 . 6 7 . . 10
  9   1  m2a1l_vet          1 2 3 4 . 6 7 . . 10
 10   1  m30_1938           1 2 3 4 . 6 7 . . 10
 11   1  m30_1938_41        1 2 3 4 . 6 7 . . 10
 12   1  m37                1 2 3 4 . 6 7 . . 10
 13   1  m3cannon           1 2 3 4 . 6 7 . . 10
 14   1  m42                1 2 3 4 . 6 7 . . 10
 15   1  m42_guard          1 2 3 4 . 6 7 . . 10
 16   1  m43                1 2 3 4 . 6 7 . . 10
 17   1  m5                 1 2 3 4 . 6 7 . . 10
 18   1  m8_howitzer        1 2 3 4 . 6 7 . . 10
 19   1  maxim              1 2 3 4 . . . . . 10
 20   1  maxson             1 2 3 4 . 6 7 . . 10
 21   1  maxson_fix         1 2 3 4 . 6 7 . . 10
 22   1  mg34_stan          1 2 3 4 . . . . . 10
 23   1  mg34_tower         1 2 3 4 . . . . . 10
 24   1  mg42_stan          1 2 3 4 . . . . . 10
 25   1  mg42_stan_fix      1 2 3 4 . . . . . 10
 26   1  mk10               1 . . . . . . . . 10
 27   1  ml3                1 2 3 4 . 6 7 . . 10
 28   1  morser18           1 2 3 4 . 6 7 . . 10
 29   1  nebelwerfer41      1 2 3 4 . 6 7 . . 10
 30   1  nebelwerfer41_2    1 . 3 4 . 6 7 . . 10
```

### 024_gun_04

Name: 024 Guns 04: nebelwerfer42 .. qf17_43
Rows 30, placed objects 198, column pitch 334.4 units (16.7 m), 23 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  nebelwerfer42    1 2 3 4 . 6 7 . . 10
  2   1  np_52k           1 2 3 4 . 6 7 . . 10
  3   1  np_52k_43        1 2 3 4 . 6 7 . . 10
  4   1  np_52k_43_guard  1 2 3 4 . 6 7 . . 10
  5   1  np_m5cannon      1 2 3 4 . 6 7 . . 10
  6   1  np_m5cannon_43   1 2 3 4 . 6 7 . . 10
  7   1  np_ml20          1 2 3 4 . 6 7 . . 10
  8   1  np_pak40         1 2 3 4 . 6 7 . . 10
  9   1  obice14940       1 2 3 4 . 6 7 . . 10
 10   1  obice210         1 2 3 4 . 6 7 . . 10
 11   1  oerlikon         1 2 3 4 . . . . . 10
 12   1  oerlikon_fix     1 2 3 4 . . . . . 10
 13   1  pak36            1 2 3 4 . 6 7 . . 10
 14   1  pak36_41         1 . 3 4 . 6 7 . . 10
 15   1  pak36_ger2       1 2 3 4 . 6 7 . . 10
 16   1  pak38            1 2 3 4 . 6 7 . . 10
 17   1  pak38_elite      1 . 3 4 . 6 7 . . 10
 18   1  pak38_ger2       1 2 3 4 . 6 7 . . 10
 19   1  pak40            1 2 3 4 . 6 7 . . 10
     fault: F2 [I] columns 2: PaK 40 pak40_x view: the barrel stands up / tilted in the broken state (picture only)
 20   1  pak40_ger2       1 2 3 4 . 6 7 . . 10
     fault: F2 [I] columns 2: PaK 40 pak40_x view: the barrel stands up / tilted in the broken state (picture only)
 21   1  pak43            1 2 3 4 . 6 7 . . 10
 22   1  pak43_vet        1 2 3 4 . 6 7 . . 10
 23   1  pak44            1 2 3 4 . 6 7 . . 10
 24   1  pak47            1 2 3 4 . 6 7 . . 10
 25   1  pak57            1 2 3 4 . 6 7 . . 10
 26   1  pdr25            1 2 3 4 . . . . . 10
 27   1  pdr25_vet        1 2 3 4 . . . . . 10
 28   1  pz_turret        1 2 3 4 . . . . . 10
 29   1  qf17             1 2 3 4 . 6 7 . . 10
 30   1  qf17_43          1 2 3 4 . 6 7 . . 10
```

### 025_gun_05

Name: 025 Guns 05: qf2 .. vickers_mgun
Rows 32, placed objects 197, column pitch 350 units (17.5 m), 22 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  qf2                       1 2 3 4 . 6 7 . . 10
  2   1  qf2_40                    1 2 3 4 . 6 7 . . 10
  3   1  qf6                       1 2 3 4 . 6 7 . . 10
  4   1  qf6_42                    1 2 3 4 . 6 7 . . 10
  5   1  qf6_43                    1 2 3 4 . 6 7 . . 10
  6   1  raketenwerfer             1 2 3 4 . 6 7 . . 10
  7   1  resita                    1 2 3 4 . 6 7 . . 10
  8   1  searchlight               1 2 3 4 . . . . 9 10
  9   1  searchlight2              1 2 . 4 . . . . . 10
 10   1  sfh18                     1 2 3 4 . 6 7 . . 10
 11   1  sfh18_ger2                1 2 3 4 . 6 7 . . 10
 12   1  sg_small                  1 . . . . . . . . 10
 13   1  sgrw42                    1 2 3 4 . 6 7 . . 10
 14   1  skoda_75mm_gebirgskanone  1 . 3 4 . 6 7 . . 10
 15   1  solothurn_hun             1 . 3 4 . . . . . 10
 16   1  swg41                     1 2 3 4 . 6 7 . . 10
 17   1  t90_75m                   1 2 3 4 . 6 7 . . 10
 18   1  t91_105m                  1 2 3 4 . 6 7 . . 10
 19   1  type1hmg_stan             1 2 3 4 . . . . . 10
 20   1  type1hmg_stan_fix         1 2 3 4 . . . . . 10
 21   1  type2_20mm                1 2 3 4 . 6 7 . . 10
 22   1  type2_20mm_stand          1 2 3 4 . . . . . 10
 23   1  type41_mountaingun        1 2 3 4 . . . . . 10
 24   1  type4_200mm               1 2 3 4 . 6 7 . . 10
 25   1  type4_200mm_elite         1 . 3 4 . 6 7 . . 10
 26   1  type4_75mm                1 2 3 4 . 6 7 . . 10
 27   1  type4_75mm_elite          1 2 3 4 . 6 7 . . 10
 28   1  type96_150mm              1 2 3 4 . 6 7 . . 10
 29   1  type_89                   1 . 3 4 . 6 7 . . 10
 30   1  type_97_150mm             1 2 3 4 . 6 7 . . 10
 31   1  vickers                   1 2 3 4 . 6 7 . . 10
 32   1  vickers_mgun              1 . . 4 . . . . . 10
```

### 026_gun_06

Name: 026 Guns 06: vickers_stan .. zis3_guard
Rows 8, placed objects 50, column pitch 280 units (14 m), 27 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  vickers_stan      1 2 3 4 . . . . . 10
  2   1  vickers_stan_fix  1 2 3 4 . . . . . 10
  3   1  zis2              1 2 3 4 . 6 7 . . 10
  4   1  zis2_guard        1 2 3 4 . 6 7 . . 10
  5   1  zis3              1 2 3 4 . 6 7 . . 10
  6   1  zis3_41           1 . 3 4 . 6 7 . . 10
  7   1  zis3_42           1 . 3 4 . 6 7 . . 10
  8   1  zis3_guard        1 2 3 4 . 6 7 . . 10
```

### 027_mortar_01

Name: 027 Mortars 01: 2_inch_mk_ii .. type97mortar
Rows 17, placed objects 114, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  2_inch_mk_ii          1 2 3 4 . . . . . 10
  2   1  4_2_inch_mk_ii        1 2 3 4 . 6 7 . . 10
  3   1  4_2_inch_mortar_m_2   1 . 3 4 . 6 7 . . 10
  4   1  5_cm_granatwerfer_36  1 2 3 4 . . . . . 10
  5   1  60mm_brandt_usa       1 2 3 4 . 6 7 . . 10
  6   1  81mm_brandt_usa       1 2 3 4 . 6 7 . . 10
  7   1  bm_37                 1 2 3 4 . 6 7 . . 10
  8   1  bm_37_guard           1 2 3 4 . 6 7 . . 10
  9   1  ml_3_inch_mk_ii       1 2 3 4 . 6 7 . . 10
 10   1  pm_38                 1 2 3 4 . 6 7 . . 10
 11   1  pm_38_vet             1 2 3 4 . 6 7 . . 10
 12   1  sgrw_34               1 2 3 4 . 6 7 . . 10
 13   1  sgrw_34_vet           1 2 3 4 . 6 7 . . 10
 14   1  sgrw_42               1 2 3 4 . 6 7 . . 10
 15   1  sgrw_42_vet           1 2 3 4 . 6 7 . . 10
 16   1  type94                1 2 3 4 . 6 7 . . 10
 17   1  type97mortar          1 2 3 4 . 6 7 . . 10
```

### 028_mg_01

Name: 028 MGs 01: 303_bren_tripod .. zb53_stan
Rows 22, placed objects 107, column pitch 320 units (16 m), 24 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  303_bren_tripod      1 . 3 4 . 6 7 . . 10
  2   1  303_vickers_mki      1 2 3 4 . . . . . 10
  3   1  303_vickers_mkiv     1 2 3 4 . . . . . 10
  4   1  30_browning_m1919a4  1 . 3 4 . 6 7 . . 10
  5   1  50_browning_m2hb     1 . 3 4 . 6 7 . . 10
  6   1  besa_stan            1 2 3 4 . 6 7 . . 10
  7   1  browning_30cal       1 . 3 4 . . . . . 10
  8   1  browning_m2hb        1 . 3 4 . . . . . 10
  9   1  ds39_degtyaryov      1 2 3 4 . . . . . 10
 10   1  maxim_1910_30        1 2 3 4 . . . . . 10
 11   1  mg34_lafette         1 . 3 4 . . . . . 10
 12   1  mg34_lafette_ger2    1 . 3 4 . . . . . 10
 13   1  mg34_lafette_ss      1 . 3 4 . . . . . 10
 14   1  mg42_lafette         1 . 3 4 . . . . . 10
 15   1  mg42_lafette_ger2    1 . 3 4 . . . . . 10
 16   1  mg42_lafette_ss      1 . 3 4 . . . . . 10
 17   1  mg42_lafette_vet     1 . 3 4 . . . . . 10
 18   1  sg43_goryunov        1 2 . 4 . . . . . 10
 19   1  type1_stan           1 2 3 4 . . . . . 10
 20   1  type92_stan          1 2 3 4 . . . . . 10
 21   1  type92_stan_mohpa    1 2 3 4 . . . . . 10
 22   1  zb53_stan            1 2 3 4 . 6 7 . . 10
```

### 029_air_01

Name: 029 Aircraft 01: a6m_m21_86 .. hamilcar
Rows 9, placed objects 47, column pitch 826.9 units (41.3 m), 9 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  a6m_m21_86            1 2 3 4 . . . 8 9 10
  2   1  a6m_m21_86_single     1 2 3 4 . . . 8 9 10
  3   1  a6m_m21_86_single_x   1 . . . . . . . 9 10
  4   1  a6m_m21_86_single_xx  1 . . . . . . . 9 10
  5   1  bf109g                1 2 3 4 . . . 8 9 10
  6   1  bf109g_single         1 2 3 4 . . . 8 9 10
  7   1  bf109g_single_x       1 . . . . . . . 9 10
  8   1  bf109g_single_xx      1 . . . . . . . 9 10
  9   1  hamilcar              1 2 3 4 . . . 8 9 10
```

### 030_air_02

Name: 030 Aircraft 02: il-2 .. ju-52_single_x
Rows 7, placed objects 37, column pitch 951.5 units (47.6 m), 8 columns per line, 1 strip.

```
row  st  entity          cells
  1   1  il-2            1 2 3 4 . . . 8 9 10
  2   1  il-2_single     1 2 3 4 . . . 8 9 10
  3   1  il-2_single_x   1 . . . . . . . 9 10
  4   1  il-2_single_xx  1 . . . . . . . 9 10
  5   1  ju-52           1 2 3 4 . . . 8 9 10
  6   1  ju-52_single    1 2 3 4 . . . 8 9 10
  7   1  ju-52_single_x  1 . . . . . . . 9 10
```

### 031_air_03

Name: 031 Aircraft 03: ju-52_single_xx .. p-51mustang_single_xx
Rows 6, placed objects 30, column pitch 646.8 units (32.3 m), 11 columns per line, 1 strip.

```
row  st  entity                 cells
  1   1  ju-52_single_xx        1 . . . . . . . 9 10
  2   1  ju-87                  1 2 3 4 . . . 8 9 10
  3   1  p-51mustang            1 2 3 4 . . . 8 9 10
  4   1  p-51mustang_single     1 2 3 4 . . . 8 9 10
  5   1  p-51mustang_single_x   1 . . . . . . . 9 10
  6   1  p-51mustang_single_xx  1 . . . . . . . 9 10
```

### 032_boat_01

Name: 032 Boats 01: adn_destroyer .. destroyer_k
Rows 5, placed objects 22, column pitch 1372.7 units (68.6 m), 5 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  adn_destroyer    1 2 . . . . . . 9 10 . . 13
  2   1  air-bag          1 . . 4 . . . . 9 10
  3   1  armor_barge_cs1  1 . 3 4 . . . . 9 10
  4   1  armor_barge_cs2  1 . 3 4 . . . . 9 10
  5   1  destroyer_k      1 . . . . . . . 9 10
```

### 033_boat_02

Name: 033 Boats 02: lci(l) .. s100_k
Rows 4, placed objects 19, column pitch 2195.1 units (109.8 m), 3 columns per line, 1 strip.

```
row  st  entity  cells
  1   1  lci(l)  1 2 . . . . . 8 9 10
  2   1  lcvp    1 2 3 4 . . . 8 9 10
  3   1  pg1     1 . . 4 . . . . 9 10
  4   1  s100_k  1 . . . . . . . 9 10
```

### 034_boat_03

Name: 034 Boats 03: ya5_k .. ya5_k
Rows 1, placed objects 4, column pitch 518.3 units (25.9 m), 14 columns per line, 1 strip.

```
row  st  entity  cells
  1   1  ya5_k   1 . . . . . . 8 9 10
```

### 035_train_01

Name: 035 Trains 01: cistern .. tramway
Rows 9, placed objects 55, column pitch 502.8 units (25.1 m), 15 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  cistern             1 2 3 4 . . . . 9 10
  2   1  crane_m             1 2 3 4 . . . . 9 10
  3   1  platform            1 2 3 4 . . . . 9 10
  4   1  platform_can        1 2 3 4 . . . . 9 10
  5   1  steam_locomotive    1 2 3 4 . . . . 9 10
  6   1  tendor              1 2 3 4 . . . . 9 10
  7   1  tradevan            1 2 3 4 . . . 8 9 10
  8   1  tradevan_explosive  1 2 3 4 . . . 8 9 10
  9   1  tramway             1 . . 4 . . . 8 9 10
```

### 036_bldg_01

Name: 036 Buildings small 01: 101_f2w8 .. 114c_f1c4
Rows 31, placed objects 133, column pitch 402.1 units (20.1 m), 19 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  101_f2w8         1 2 . . . . . . 9 . . 12
  2   1  101_f3c1         1 2 . . . . . . 9 . . 12
  3   1  101_f3w2         1 2 . . 5 . . . 9 . . 12
  4   1  101_f3w4         1 2 . . . . . . 9 . . 12
  5   1  101_r2           1 2 . . . . . . 9 . . 12
  6   1  106_f1c3         1 2 . . 5 . . . 9 . . 12
  7   1  106_f1fire2      1 2 . . . . . . 9
  8   1  106_f2c1         1 2 . . 5 . . . 9 . . 12
  9   1  106_f2c2         1 2 . . 5 . . . 9 . . 12
 10   1  106_f2c2b        1 2 . . 5 . . . 9 . . 12
 11   1  106_f2c3         1 2 . . 5 . . . 9 . . 12
 12   1  106_f2c4         1 2 . . 5 . . . 9 . . 12
 13   1  106_f2fire2      1 2 . . . . . . 9
 14   1  106_f2furniture  1 2 . . . . . . 9
 15   1  106_f2w2         1 2 . . . . . . 9
 16   1  106_f2w2b        1 2 . . 5 . . . 9 . . 12
 17   1  106_roof7        1 2 . . . . . . 9 . . 12
 18   1  106_roof7b       1 2 . . . . . . 9 . . 12
 19   1  106_roof_int     1 2 . . . . . . 9
 20   1  106_tube         1 2 . . . . . . 9
 21   1  114ac_f1c2       1 2 . . 5 . . . 9 . . 12
 22   1  114ac_f1c3       1 2 . . 5 . . . 9 . . 12
 23   1  114ac_f1w2       1 2 . . 5 . . . 9 . . 12
 24   1  114ac_f2c3       1 2 . . 5 . . . 9 . . 12
 25   1  114ac_f2w1       1 2 . . 5 . . . 9 . . 12
 26   1  114ac_roof1      1 2 . . . . . . 9 . . 12
 27   1  114ac_roof3      1 2 . . . . . . 9 . . 12
 28   1  114ac_roof4      1 2 . . 5 . . . 9 . . 12
 29   1  114c_f1c1        1 2 . . 5 . . . 9 . . 12
 30   1  114c_f1c3        1 2 . . 5 . . . 9 . . 12
 31   1  114c_f1c4        1 2 . . . . . . 9
```

### 037_bldg_02

Name: 037 Buildings small 02: 114c_f1int1 .. 121_f1c2
Rows 45, placed objects 198, column pitch 302.2 units (15.1 m), 25 columns per line, 2 strips.

```
row  st  entity           cells
  1   1  114c_f1int1      1 2 . . . . . . 9
  2   1  114c_f1int3      1 2 . . . . . . 9
  3   1  114c_f1w2        1 2 . . 5 . . . 9 . . 12
  4   1  114c_f2c2        1 2 . . 5 . . . 9 . . 12
  5   1  114c_f2w2        1 2 . . 5 . . . 9 . . 12
  6   1  114c_roof1       1 2 . . 5 . . . 9 . . 12
  7   1  114c_roof3       1 2 . . . . . . 9 . . 12
  8   1  114c_roof6       1 2 . . 5 . . . 9 . . 12
  9   1  115_corner3      1 2 3 4 5 . . . 9 . . 12
 10   1  117_attic1       1 2 . . . . . . 9
 11   1  117_f1c2         1 2 . . 5 . . . 9 . . 12
 12   1  117_f1c3         1 2 . . 5 . . . 9 . . 12
 13   1  117_f1int2       1 2 . . . . . . 9
 14   1  117_f1w1         1 2 . . 5 . . . 9 . . 12
 15   1  117_f1w2         1 2 . . 5 . . . 9 . . 12
 16   1  117_f2c1         1 2 . . 5 . . . 9 . . 12
 17   1  117_f2c3         1 2 . . 5 . . . 9 . . 12
 18   1  117_f2c4         1 2 . . 5 . . . 9 . . 12
 19   1  117_f2w1         1 2 . . 5 . . . 9 . . 12
 20   1  117_f3w1         1 2 . . 5 . . . 9 . . 12
 21   1  117_f3w2         1 2 . . 5 . . . 9 . . 12
 22   1  117_roof2        1 2 . . . . . . 9
 23   1  117a_f1c3        1 2 . . . . . . 9 . . 12
 24   1  117a_f1w1_shop   1 2 . . 5 . . . 9 . . 12
 25   1  117a_f2w2        1 2 . . 5 . . . 9 . . 12
 26   1  117a_f3c1        1 2 . . 5 . . . 9 . . 12
 27   1  117a_f3c2        1 2 . . 5 . . . 9 . . 12
 28   1  117a_roof3       1 2 . . . . . . 9 . . 12
 29   1  118_c1           1 2 . . 5 . . . 9 . . 12
 30   1  118_c3           1 2 . . 5 . . . 9 . . 12
 31   1  120_f1c1         1 2 . . 5 . . . 9 . . 12
 32   1  120_f1w1         1 2 . . 5 . . . 9 . . 12
 33   2  120_f1w11        1 2 . . . . . . 9
 34   2  120_f1w14        1 2 . . 5 . . . 9 . . 12
 35   2  120_f1w15        1 2 . . . . . . 9
 36   2  120_f1w16        1 2 . . 5 . . . 9 . . 12
 37   2  120_f1w3         1 2 . . . . . . 9
 38   2  120_f1w9         1 2 . . 5 . . . 9 . . 12
 39   2  120_f2addition2  1 2 . . . . . . 9
 40   2  120_f2balcony1   1 2 . . . . . . 9
 41   2  120_f2w1         1 2 . . . . . . 9
 42   2  120_f2w3         1 2 . . . . . . 9
 43   2  120_f2window2    1 2 . . 5 . . . 9 . . 12
 44   2  120_f3w1         1 2 . . . . . . 9
 45   2  121_f1c2         1 2 . . 5 . . . 9 . . 12
```

### 038_bldg_03

Name: 038 Buildings small 03: 121_f1int1 .. 500_w8
Rows 47, placed objects 181, column pitch 273 units (13.7 m), 28 columns per line, 2 strips.

```
row  st  entity         cells
  1   1  121_f1int1     1 2 . . . . . . 9
  2   1  121_f1w1       1 2 . . . . . . 9
  3   1  121_f1w2       1 2 . . . . . . 9 . . 12
  4   1  121_f2c1       1 2 . . 5 . . . 9 . . 12
  5   1  121_f2c4       1 2 . . . . . . 9 . . 12
  6   1  121_f2int1     1 2 . . . . . . 9 . . 12
  7   1  121_f2w1       1 2 . . . . . . 9 . . 12
  8   1  121_f2w2       1 2 . . 5 . . . 9 . . 12
  9   1  121_f2w5       1 2 . . . . . . 9 . . 12
 10   1  121_f2w6       1 2 . . 5 . . . 9 . . 12
 11   1  121_f3w1       1 2 . . 5 . . . 9 . . 12
 12   1  121_f3w2       1 2 . . 5 . . . 9 . . 12
 13   1  121_roof       1 2 . . . . . . 9
 14   1  122_chimney    1 2 . . . . . . 9
 15   1  122_f1c1       1 2 . . 5 . . . 9 . . 12
 16   1  122_f1c2       1 2 . . . . . . 9 . . 12
 17   1  122_f1c3       1 2 . . 5 . . . 9 . . 12
 18   1  122_f1c4       1 2 . . . . . . 9 . . 12
 19   1  122_f1int      1 2 . . . . . . 9
 20   1  122_f1w1       1 2 . . . . . . 9 . . 12
 21   1  122_f1w2       1 2 . . 5 . . . 9 . . 12
 22   1  122_f1w3       1 2 . . . . . . 9 . . 12
 23   1  122_f1w4       1 2 . . 5 . . . 9 . . 12
 24   1  122_roof1      1 2 . . . . . . 9
 25   1  122_roof2      1 2 . . . . . . 9
 26   1  2st3_door1     1 . . . . . . . . . . . 13
 27   1  2st3_door2     1 . . . . . . . . . . . 13
 28   1  301_c1         1 2 . . . . . . 9
 29   1  301_c2         1 2 . . . . . . 9
 30   1  301_c3         1 2 . . . . . . 9
 31   1  301_c4         1 2 . . . . . . 9
 32   1  301_roof1      1 2 . . . . . . 9
 33   2  301_roof2      1 2 . . . . . . 9
 34   2  301_w1         1 2 . . 5 . . . 9 . . 12
 35   2  301_w2         1 2 . . 5 . . . 9 . . 12
 36   2  301_w3         1 2 . . 5 . . . 9 . . 12
 37   2  301_w4         1 2 . . 5 . . . 9 . . 12
 38   2  301add_w1      1 2 . . . . . . 9
 39   2  301add_w2      1 2 . . . . . . 9
 40   2  302_f1int1     1 2 . . . . . . 9 . . 12
 41   2  302_f1w1_shop  1 2 . . 5 . . . 9 . . 12
 42   2  302_f1w2       1 2 . . 5 . . . 9 . . 12
 43   2  303_dc2        1 2 . . . . . . 9
 44   2  303_dw4        1 2 . . . . . . 9 . . 12
 45   2  303_uc3        1 2 . . . . . . 9
 46   2  303_uw2        1 2 . . . . . . 9
 47   2  500_w8         1 2 . . . . . . 9 . . 12
```

### 039_bldg_04

Name: 039 Buildings small 04: 604_c2 .. archangel
Rows 37, placed objects 124, column pitch 306.6 units (15.3 m), 25 columns per line, 2 strips.

```
row  st  entity                   cells
  1   1  604_c2                   1 2 . . 5 . . . 9
  2   1  604_c3                   1 2 . . 5 . . . 9
  3   1  604_c4                   1 2 . . 5 . . . 9
  4   1  606_c2                   1 2 . . 5 . . . 9
  5   1  606_c3                   1 2 . . . . . . 9
  6   1  606_roof1                1 2 . . . . . . 9
  7   1  606_w1                   1 2 . . . . . . 9
  8   1  add121_f1c1              1 2 . . 5 . . . 9
  9   1  add121_f1c2              1 2 . . 5 . . . 9
 10   1  af1_w2                   1 2 . . 5 . . . 9 . . 12
 11   1  af1_w3                   1 2 . . . . . . 9 . . 12
 12   1  af_h_dwnc1               1 2 . . . . . . 9
 13   1  af_h_dwnc2               1 2 . . . . . . 9
 14   1  af_h_dwnc3               1 2 . . . . . . 9
 15   1  af_h_upc1                1 2 . . . . . . 9
 16   1  af_h_upw1                1 2 . . . . . . 9
 17   1  af_h_upw2                1 2 . . . . . . 9
 18   1  af_h_upw3                1 2 . . . . . . 9
 19   1  af_houseruin_01          1 2 . . . . . . 9
 20   1  afr_evidences            1 2 3 4 . . . . 9 . . 12
 21   1  air_exhauster            1 2 . . . . . . 9
 22   1  air_force_hangar_roof1   1 2 . . . . . . 9
 23   1  air_force_hangar_roof2   1 2 . . . . . . 9
 24   1  air_force_hangar_roof3   1 2 . . . . . . 9
 25   1  air_force_hangar_roof4   1 2 . . . . . . 9
 26   1  air_force_hangar_roof5   1 2 . . . . . . 9
 27   1  air_force_hangar_roof6   1 2 . . . . . . 9
 28   1  air_force_kaserne_oven   1 2 3 4 . . . . 9 . . 12
 29   1  air_force_kaserne_table  1 2 . . . . . . 9
 30   1  air_force_transformer    1 2 . . . . . . 9
 31   2  air_force_tubing         1 2 . . . . . . 9
 32   2  alg_tent_1m              1 2 . . . . . . 9 . . 12
 33   2  alg_tent_2m              1 2 . . . . . . 9 . . 12
 34   2  anchor                   1
 35   2  antena                   1 2 . . . . . . 9
 36   2  antena1                  1 2 . . . . . . 9
 37   2  archangel                1
```

### 040_bldg_05

Name: 040 Buildings small 05: ardenn_trench_01 .. asl01_f2_c1
Rows 31, placed objects 82, column pitch 380 units (19 m), 20 columns per line, 2 strips.

```
row  st  entity                     cells
  1   1  ardenn_trench_01           1 2
  2   1  ardenn_trench_02           1 2
  3   1  ardenn_trench_03           1 2
  4   1  ardenn_trench_04           1 2
  5   1  ardenn_trench_05           1 2 3 4
  6   1  ardenn_trench_06_browning  1 2 3 4
  7   1  ardenn_trench_06_mg42      1 2 3 4
  8   1  ardenn_trench_06_type1     1 2 3 4
  9   1  ardenn_trench_07_browning  1 2 3 4
 10   1  ardenn_trench_07_mg42      1 2 3 4
 11   1  ardenn_trench_07_type1     1 2 3 4
 12   1  ardenn_trench_baza_2_ger   1 2
 13   1  ardenn_trench_baza_2_jap   1 2
 14   1  ardenn_trench_baza_2_usa   1 2
 15   1  ardenn_trench_baza_3_ger   1 2
 16   1  ardenn_trench_baza_3_jap   1 2
 17   1  ardenn_trench_baza_3_usa   1 2
 18   1  ardenn_trench_baza_4       1 2
 19   1  ardenn_trench_baza_5       1 2
 20   1  ardenn_trench_baza_6       1 2
 21   2  ardenn_trench_baza_7       1 2
 22   2  ardenn_trench_baza_bun_01  1 2
 23   2  ardenn_trench_baza_ger     1 2
 24   2  ardenn_trench_baza_jap     1 2
 25   2  ardenn_trench_baza_tent    1 2
 26   2  ardenn_trench_baza_usa     1 2
 27   2  asl01_f1_w17               1 2 . . . . . . 9
 28   2  asl01_f1_w20               1 2 . . . . . . 9
 29   2  asl01_f1_w3                1 2 . . . . . . 9
 30   2  asl01_f1_w4                1 2 . . . . . . 9
 31   2  asl01_f2_c1                1 2 . . 5 . . . 9
```

### 041_bldg_06

Name: 041 Buildings small 06: asl01_f2_w1 .. base1_hs2
Rows 31, placed objects 84, column pitch 418.5 units (20.9 m), 18 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  asl01_f2_w1        1 2 . . . . . . 9 . . 12
  2   1  asl01_f2_w7        1 2 . . 5 . . . 9 . . 12
  3   1  asl01_f2_w8        1 2 . . . . . . 9 . . 12
  4   1  asl03_ch_v6        1 2 . . . . . . 9
  5   1  ba64-dead          1
  6   1  bags1              1
  7   1  bags2              1
  8   1  bags_big           1
  9   1  bags_big2          1 2 . . . . . . 9
 10   1  balka              1 2 3 4 . . . . 9 . . 12
 11   1  bamboo_tower       1
 12   1  barn_annex_facade  1 2 3 4 . . . . 9 . . 12
 13   1  barn_corner1       1 2 . . . . . . 9 . . 12
 14   1  barrel             1
 15   1  barrel2            1
 16   1  barrel3            1
 17   1  barrel4            1
 18   1  barrel_crush       1
 19   1  barrel_fuel        1 2 . . . . . . 9
 20   1  barrel_small       1 2 . . . . . . 9
 21   1  barrel_swim        1
 22   1  barrel_swim2       1
 23   1  barrels_big1       1 2 . . . . . . 9
 24   1  barrels_trash      1 2 3 4 . . . . 9 . . 12
 25   1  barrow             1
 26   1  barrow_            1
 27   1  base1_hb1          1 2 . . . . . . 9 . . 12
 28   1  base1_hb2          1 2 . . . . . . 9 . . 12
 29   1  base1_hm1          1 2 . . . . . . 9 . . 12
 30   1  base1_hm2          1 2 . . . . . . 9 . . 12
 31   1  base1_hs2          1 2 . . . . . . 9 . . 12
```

### 042_bldg_07

Name: 042 Buildings small 07: base1_s1 .. base_hs1
Rows 49, placed objects 197, column pitch 276 units (13.8 m), 27 columns per line, 2 strips.

```
row  st  entity     cells
  1   1  base1_s1   1 2 . . . . . . 9 . . 12
  2   1  base1_s2   1 2 . . . . . . 9 . . 12
  3   1  base1_s3   1 2 . . . . . . 9 . . 12
  4   1  base1_st   1 2 . . . . . . 9 . . 12
  5   1  base2_hb1  1 2 . . . . . . 9 . . 12
  6   1  base2_hb2  1 2 . . . . . . 9 . . 12
  7   1  base2_hm1  1 2 . . . . . . 9 . . 12
  8   1  base2_hm2  1 2 . . . . . . 9 . . 12
  9   1  base2_hs1  1 2 . . . . . . 9 . . 12
 10   1  base2_hs2  1 2 . . . . . . 9 . . 12
 11   1  base2_s1   1 2 . . . . . . 9 . . 12 13
 12   1  base2_s2   1 2 . . . . . . 9 . . 12
 13   1  base2_s3   1 2 . . . . . . 9 . . 12
 14   1  base2_st   1 2 . . . . . . 9 . . 12
 15   1  base3_hb1  1 2 . . . . . . 9 . . 12
 16   1  base3_hb2  1 2 . . . . . . 9 . . 12
 17   1  base3_hm1  1 2 . . . . . . 9 . . 12
 18   1  base3_hm2  1 2 . . . . . . 9 . . 12
 19   1  base3_s3   1 2 . . . . . . 9 . . 12
 20   1  base3_st   1 2 . . . . . . 9 . . 12
 21   1  base4_hb1  1 2 . . . . . . 9 . . 12
 22   1  base4_hb2  1 2 . . . . . . 9 . . 12
 23   1  base4_hm1  1 2 . . . . . . 9 . . 12
 24   1  base4_hm2  1 2 . . . . . . 9 . . 12
 25   1  base4_s3   1 2 . . . . . . 9 . . 12
 26   1  base4_st   1 2 . . . . . . 9 . . 12
 27   1  base5_hb1  1 2 . . . . . . 9 . . 12
 28   1  base5_hb2  1 2 . . . . . . 9 . . 12
 29   1  base5_hm1  1 2 . . . . . . 9 . . 12
 30   1  base5_hm2  1 2 . . . . . . 9 . . 12
 31   1  base5_s3   1 2 . . . . . . 9 . . 12
 32   2  base5_st   1 2 . . . . . . 9 . . 12
 33   2  base6_hb1  1 2 . . . . . . 9 . . 12
 34   2  base6_hb2  1 2 . . . . . . 9 . . 12
 35   2  base6_hm1  1 2 . . . . . . 9 . . 12
 36   2  base6_hm2  1 2 . . . . . . 9 . . 12
 37   2  base6_s3   1 2 . . . . . . 9 . . 12
 38   2  base6_st   1 2 . . . . . . 9 . . 12
 39   2  base7_hb1  1 2 . . . . . . 9 . . 12
 40   2  base7_hb2  1 2 . . . . . . 9 . . 12
 41   2  base7_hm1  1 2 . . . . . . 9 . . 12
 42   2  base7_s3   1 2 . . . . . . 9 . . 12
 43   2  base7_st   1 2 . . . . . . 9 . . 12
 44   2  base8_hb1  1 2 . . . . . . 9 . . 12
 45   2  base8_hb2  1 2 . . . . . . 9 . . 12
 46   2  base8_hm1  1 2 . . . . . . 9 . . 12
 47   2  base8_s3   1 2 . . . . . . 9 . . 12
 48   2  base9_hb2  1 2 . . . . . . 9 . . 12
 49   2  base_hs1   1 2 . . . . . . 9 . . 12
```

### 043_bldg_08

Name: 043 Buildings small 08: beam .. bridge_rw_crossbar2
Rows 31, placed objects 95, column pitch 582.5 units (29.1 m), 13 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  beam                 1 2 . . . . . . 9 . . 12
  2   1  beam1                1 2 . . . . . . 9 . . 12
  3   1  beam_big             1 2 . . . . . . 9 . . 12
  4   1  bell_tower1          1 . . . 5
  5   1  benzovoz-dead        1
  6   1  boat1                1
  7   1  bomb_b17             1
  8   1  bomb_cart            1 2 . . . . . . 9 . . 12
  9   1  bonfire              1 2
 10   1  bower1               1 2 . . . . . . 9
 11   1  bower1_roof          1 2 . . . . . . 9 . . 12
 12   1  box_concrete         1 2 . . . . . . 9
 13   1  box_metall1          1 2 . . . . . . 9
 14   1  box_metall2          1 2 . . . . . . 9
 15   1  box_sentry           1 2 . . . . . . 9 . . 12
 16   1  box_wood             1 2 . . . . . . 9 . . 12
 17   1  box_wood2            1 2 . . . . . . 9 . . 12
 18   1  box_wood3            1 2 . . . . . . 9 . . 12
 19   1  box_wood5            1 2 . . . . . . 9 . . 12
 20   1  branch_tree_01_x     1
 21   1  branch_tree_02_x     1
 22   1  brb_broken01         1
 23   1  bridge_arc2          1 2 . . . . . . 9
 24   1  bridge_arc2_post     1 2 . . . . . . 9
 25   1  bridge_arc_basis_l   1 2 . . . . . . 9
 26   1  bridge_arc_basis_r   1 2 . . . . . . 9
 27   1  bridge_arc_bay       1 2 . . . . . . 9
 28   1  bridge_big           1 2 3 4 . . . . 9 . . 12
 29   1  bridge_middle        1 2 3 4 . . . . 9 . . 12
 30   1  bridge_rw_crossbar1  1 2 . . . . . . 9
 31   1  bridge_rw_crossbar2  1 2 . . . . . . 9
```

### 044_bldg_09

Name: 044 Buildings small 09: bridge_rw_crossbar3 .. bsh90_c4_5
Rows 26, placed objects 103, column pitch 526.9 units (26.3 m), 14 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  bridge_rw_crossbar3  1 2 . . . . . . 9
  2   1  bridge_rw_crossbar4  1 2 . . . . . . 9
  3   1  bridge_rw_crossbar5  1 2 . . . . . . 9
  4   1  bridge_rw_crossbar6  1 2 . . . . . . 9
  5   1  bridge_rw_crossbar7  1 2 . . . . . . 9
  6   1  bridge_rw_crossbar8  1 2 . . . . . . 9
  7   1  bridge_rw_part1      1 2 . . . . . . 9
  8   1  bridge_rw_part2      1 2 . . . . . . 9
  9   1  bridge_rw_part3      1 2 . . . . . . 9
 10   1  bridge_rw_part4      1 2 . . . . . . 9
 11   1  bridge_small         1 2 3 4 . . . . 9 . . 12
 12   1  bridge_wood          1 2 3 4 . . . . 9 . . 12
 13   1  bsh135_c1_2          1 2 . . 5 . . . 9 . . 12
 14   1  bsh135_c1_3          1 2 . . . . . . 9 . . 12
 15   1  bsh135_c3_2          1 2 . . 5 . . . 9 . . 12
 16   1  bsh135_c4_2          1 2 . . 5 . . . 9 . . 12
 17   1  bsh135_roof2         1 2 . . . . . . 9 . . 12
 18   1  bsh135_w2_1          1 2 . . 5 . . . 9 . . 12
 19   1  bsh135_w3_2          1 2 . . 5 . . . 9 . . 12
 20   1  bsh90_c1_2           1 2 . . 5 . . . 9 . . 12
 21   1  bsh90_c2_1           1 2 . . . . . . 9 . . 12
 22   1  bsh90_c2_4           1 2 . . . . . . 9 . . 12
 23   1  bsh90_c2_5           1 2 . . . . . . 9 . . 12
 24   1  bsh90_c3_4           1 2 . . . . . . 9 . . 12
 25   1  bsh90_c4_1           1 2 . . . . . . 9
 26   1  bsh90_c4_5           1 2 . . . . . . 9 . . 12
```

### 045_bldg_10

Name: 045 Buildings small 10: bsh90_c6_3 .. bun_3
Rows 27, placed objects 98, column pitch 384.9 units (19.2 m), 20 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  bsh90_c6_3     1 2 . . 5 . . . 9 . . 12
  2   1  bsh90_roof2    1 2 . . . . . . 9 . . 12
  3   1  bsh90_roof3    1 2 . . . . . . 9 . . 12
  4   1  bsh90_w1_2     1 2 . . . . . . 9
  5   1  bsh90_w2_2     1 2 . . 5 . . . 9 . . 12
  6   1  bsh90_w3_2     1 2 . . 5 . . . 9 . . 12
  7   1  bucket         1 2 . . . . . . 9
  8   1  budda_1        1 . . . . . . . 9
  9   1  budda_2        1 . . . . . . . 9
 10   1  budda_head     1 . . . . . . . 9
 11   1  build_2st_1    1 . . . . . . . . . . . 13
 12   1  build_2st_2    1 . . . . . . . . . . . 13
 13   1  build_2st_3    1
 14   1  build_agl-01   1 2 . . 5 . . . 9 . . 12
 15   1  build_agl-02   1 2 . . 5 6 . . 9 . . 12
 16   1  build_agl-03   1 2 . . 5 . . . 9 . . 12
 17   1  build_agl-04   1 2 . . 5 . . . 9 . . 12
 18   1  build_agl1-01  1 2 . . 5 . . . 9 . . 12
 19   1  build_agl1-02  1 2 . . 5 . . . 9 . . 12
 20   1  build_agl1-03  1 2 . . 5 . . . 9 . . 12
 21   1  build_agl1-04  1 2 . . 5 . . . 9 . . 12
 22   1  build_agl1-05  1 2 . . . . . . 9
 23   1  bun_1          1 2
 24   1  bun_1_fort     1 2 . . . . . . 9 . . 12
 25   1  bun_2          1 2
 26   1  bun_2_fort     1 2 . . . . . . 9 . . 12
 27   1  bun_3          1 2
```

### 046_bldg_11

Name: 046 Buildings small 11: bunker_01_b .. camp_fire2
Rows 25, placed objects 79, column pitch 434.3 units (21.7 m), 17 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  bunker_01_b           1 . 3
  2   1  bunker_01_cannon      1 . 3
  3   1  bunker_01_door_01     1 2 3 4 . . . . 9 . . 12
  4   1  bunker_01_door_02     1 2 3 4 . . . . 9 . . 12
  5   1  bunker_01_door_03     1 2 3 4 . . . . 9 . . 12
  6   1  bunker_01_door_04     1 2 3 4 . . . . 9 . . 12
  7   1  bunker_01_m           1 . 3
  8   1  bunker_01_s           1 . 3
  9   1  bunker_polevoy        1
 10   1  bunker_polevoy_2      1
 11   1  bunker_polevoy_3      1
 12   1  bunker_polevoy_4      1
 13   1  bunker_polevoy_5      1
 14   1  bunker_polevoy_6      1
 15   1  bunker_tunn_pol       1 . 3
 16   1  bunker_tunn_roof      1 2 3 4 . . . . 9
 17   1  bunker_tunn_roof_big  1 . 3 . . . . . 9
 18   1  bunker_win_01         1 2 3 4 . . . . 9 . . 12
 19   1  bunker_win_02         1 2 3 4 . . . . 9 . . 12
 20   1  bush_rose             1
 21   1  c2_crit               1 2 . . . . . . 9 . . 12
 22   1  camo_tent_trench_01   1 2 3 4 . . . . 9 . . 12
 23   1  camo_tent_trench_02   1 2 3 4 . . . . 9 . . 12
 24   1  camp_fire             1
 25   1  camp_fire2            1
```

### 047_bldg_12

Name: 047 Buildings small 12: car-dead1 .. clothes2_hs2
Rows 26, placed objects 86, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  car-dead1               1 2
  2   1  car-dead2               1 2
  3   1  cargo_explosive         1 2 . . . . . . 9
  4   1  cargo_steel             1 2 . . . . . . 9
  5   1  carriage                1
  6   1  ch_farm_corner01        1 2 . . . . . . 9 . . 12
  7   1  ch_farm_corner03        1 2 . . . . . . 9 . . 12
  8   1  ch_farm_corner12        1 2 . . . . . . 9 . . 12
  9   1  ch_farm_corner13        1 2 . . . . . . 9 . . 12
 10   1  ch_farm_corner17        1 2 . . . . . . 9 . . 12
 11   1  ch_farm_corner19        1 2 . . . . . . 9 . . 12
 12   1  ch_farm_corner22        1 2 . . 5 . . . 9 . . 12
 13   1  ch_farm_corner23        1 2 . . . . . . 9 . . 12
 14   1  ch_farm_corner_inner01  1 2 . . . . . . 9 . . 12
 15   1  ch_roof1                1 2 . . . . . . 9
 16   1  ch_roof4                1 2 . . . . . . 9 . . 12
 17   1  ch_roof5                1 2 . . . . . . 9
 18   1  chick_rack01            1 2 . . . . . . 9
 19   1  chick_rack02            1 2 . . . . . . 9
 20   1  chick_rack05            1 2 . . . . . . 9
 21   1  chick_rack08            1 2 . . . . . . 9
 22   1  cloth                   1 2 . . . . . . 9 . . 12
 23   1  clothes1_hs1            1 2 . . . . . . 9
 24   1  clothes1_hs2            1 2 . . . . . . 9
 25   1  clothes2_hs1            1 2 . . . . . . 9
 26   1  clothes2_hs2            1 2 . . . . . . 9
```

### 048_bldg_13

Name: 048 Buildings small 13: clothes_1 .. container1
Rows 23, placed objects 66, column pitch 419.2 units (21 m), 18 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  clothes_1            1 2 3 4 . . . . 9
  2   1  clothes_2            1 2 3 4 . . . . 9
  3   1  clothes_3            1 2 3 4 . . . . 9
  4   1  clothes_4            1 2 3 4 . . . . 9
  5   1  clothes_5            1 2 3 4 . . . . 9
  6   1  clothes_6            1 2 3 4 . . . . 9
  7   1  clothes_hb2          1 2 . . . . . . 9 . . 12
  8   1  coaster_ship_cannon  1 2 . . . . . . 9 . . 12
  9   1  coaster_ship_tank    1 2 . . . . . . 9 . . 12
 10   1  coaster_ship_willys  1 2 . . . . . . 9 . . 12
 11   1  coil1                1
 12   1  coil_box1            1 2 . . . . . . 9
 13   1  coil_tros            1 2 . . . . . . 9
 14   1  concretetrencht00    1
 15   1  concretetrencht01    1
 16   1  concretetrencht02    1
 17   1  concretetrencht03    1
 18   1  concretetrencht04    1
 19   1  concretetrencht05    1
 20   1  concretetrencht06    1
 21   1  concretetrencht07    1
 22   1  concretetrencht08    1
 23   1  container1           1 2 . . . . . . 9 . . 12
```

### 049_bldg_14

Name: 049 Buildings small 14: container2 .. crate_one_b
Rows 30, placed objects 94, column pitch 524.2 units (26.2 m), 14 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  container2           1 2 . . . . . . 9 . . 12
  2   1  container3           1 2 . . . . . . 9 . . 12
  3   1  control_tower_a1     1 2 . . . . . . 9
  4   1  control_tower_a2     1
  5   1  control_tower_f1p1   1 . . . . . . . 9
  6   1  control_tower_f1p2   1 . . . . . . . 9
  7   1  control_tower_lamp   1 2 . . . . 7 8 9
  8   1  control_tower_lamp2  1 . . . . . 7 8 9
  9   1  cooling_tower        1
 10   1  corner16             1 2 . . 5 . . . 9 . . 12
 11   1  corner17             1 2 . . 5 . . . 9 . . 12
 12   1  corps1               1 2 3 4 . . . . 9
 13   1  cover_skirmisher     1
 14   1  cower_u_boat         1
 15   1  crate                1 2 . . . . . . 9 . . 12
 16   1  crate1               1 2 . . . . . . 9
 17   1  crate2               1 2 . . . . . . 9
 18   1  crate2_b             1 2 . . . . . . 9
 19   1  crate3               1 2 . . . . . . 9
 20   1  crate4               1 2 . . . . . . 9 . . 12
 21   1  crate4_b             1 2 . . . . . . 9 . . 12
 22   1  crate5               1 2 . . . . . . 9
 23   1  crate6               1 . . . . . . . 9 . . 12 13
 24   1  crate6_b             1 . . . . . . . . . . . 13
 25   1  crate7               1 . . . . . . . 9 . . 12 13
 26   1  crate7_b             1 . . . . . . . . . . . 13
 27   1  crate8_art           1 . . . . . . . . . . . 13
 28   1  crate8_inf           1 . . . . . . . . . . . 13
 29   1  crate_one            1 2 . . . . . . 9 . . 12
 30   1  crate_one_b          1 2 . . . . . . 9 . . 12
```

### 050_bldg_15

Name: 050 Buildings small 15: d_build2_c4 .. dot_trench_heap03
Rows 27, placed objects 60, column pitch 432.5 units (21.6 m), 17 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  d_build2_c4          1 2 . . . . . . 9
  2   1  d_build2_w1          1 2 . . . . . . 9
  3   1  dok_build1_f13       1 2 . . . . . . 9
  4   1  dok_build1_ld        1 2 . . . . . . 9
  5   1  dok_build2_annex     1 2 . . 5 . . . 9
  6   1  dok_build2_metal     1 2 . . . . . . 9
  7   1  dok_build3_m1        1 2 . . . . . . 9
  8   1  dok_build3_m2        1 2 . . . . . . 9
  9   1  door1                1 2 . . . . . . 9
 10   1  door3                1 2 . . . . . . 9
 11   1  door_switch          1
 12   1  dot_element_omaha01  1 2 . . . . . . 9
 13   1  dot_element_omaha04  1
 14   1  dot_element_omaha07  1
 15   1  dot_element_omaha08  1
 16   1  dot_flak_ring        1
 17   1  dot_flak_ring_land   1
 18   1  dot_pz_door_l        1 2 . . . . . . 9
 19   1  dot_pz_e             1 . . . . . . . 9
 20   1  dot_pz_s_l           1
 21   1  dot_pz_se            1 . . . . . . . 9
 22   1  dot_sack_mg03_ruin   1 2 . . . . . . 9
 23   1  dot_sack_mg04_ruin   1 2 . . . . . . 9
 24   1  dot_sack_mg05_ruin   1 2 . . . . . . 9
 25   1  dot_trench_heap01    1
 26   1  dot_trench_heap02    1
 27   1  dot_trench_heap03    1
```

### 051_bldg_16

Name: 051 Buildings small 16: dot_trench_pass01 .. elevator_2a
Rows 27, placed objects 73, column pitch 482.6 units (24.1 m), 15 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  dot_trench_pass01    1
  2   1  dot_trench_pillar01  1
  3   1  dot_trench_pillar02  1
  4   1  dtruck1              1
  5   1  dynamite_fuse        1
  6   1  dzot                 1 2 3 4 . . . . 9 . . 12
  7   1  e_farm_c4            1 2 . . 5 . . . 9 . . 12
  8   1  e_farm_c5            1 2 . . 5 . . . 9 . . 12
  9   1  e_farm_c6            1 2 . . . . . . 9 . . 12
 10   1  e_house_200_f1_1     1 2 . . 5 . . . 9 . . 12
 11   1  e_house_200_f1_5     1 2 . . 5 . . . 9 . . 12
 12   1  e_house_200_f2_2     1 2 . . 5 . . . 9 . . 12
 13   1  eg                   1 2
 14   1  eg2                  1 . . . . . . . 9
 15   1  eg_omaha2            1 2 . . . . . . 9
 16   1  eg_omaha2_vis        1
 17   1  eg_vis               1
 18   1  elevator             1 2 . . . . . . 9
 19   1  elevator1            1
 20   1  elevator2            1
 21   1  elevator5            1
 22   1  elevator_1           1 2 . . . . . . 9
 23   1  elevator_10          1 2 . . . . . . 9
 24   1  elevator_10a         1 2 . . . . . . 9
 25   1  elevator_1a          1 2 . . . . . . 9
 26   1  elevator_2           1 2 . . . . . . 9
 27   1  elevator_2a          1 2 . . . . . . 9
```

### 052_bldg_17

Name: 052 Buildings small 17: elevator_3 .. firelight2_hb2
Rows 29, placed objects 103, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity          cells
  1   1  elevator_3      1 2 . . . . . . 9
  2   1  elevator_3a     1 2 . . . . . . 9
  3   1  elevator_4      1 2 . . . . . . 9
  4   1  elevator_9      1 2 . . . . . . 9
  5   1  elevator_9a     1 2 . . . . . . 9
  6   1  engine          1 2 . . . . . . 9
  7   1  exterior        1
  8   1  factory_arc1x   1
  9   1  farm_corn1      1 2 . . 5 . . . 9 . . 12
 10   1  farm_corn6      1 2 . . 5 . . . 9 . . 12
 11   1  farm_corn7      1 2 . . 5 . . . 9 . . 12
 12   1  fc_balcony_1    1 2 . . . . . . 9
 13   1  fc_balcony_2    1 2 . . . . . . 9
 14   1  fc_balcony_3    1 2 . . . . . . 9
 15   1  fc_int1_1       1 2 . . . . . . 9 . . 12
 16   1  fc_int1_1a      1 2 . . . . . . 9 . . 12
 17   1  fc_int2_3       1 2 . . . . . . 9 . . 12
 18   1  fc_int4_1       1 2 . . . . . . 9 . . 12
 19   1  fc_int4_3       1 2 . . . . . . 9 . . 12
 20   1  fc_int5_2       1 2 . . . . . . 9 . . 12
 21   1  fc_int5_3       1 2 . . . . . . 9 . . 12
 22   1  fire_light      1 2 . . . . . . 9 . . 12
 23   1  firebox         1 2 . . . . . . 9
 24   1  firelight1_hb1  1 2 . . . . . . 9 . . 12
 25   1  firelight1_hb2  1 2 . . . . . . 9 . . 12
 26   1  firelight1_hm1  1 2 . . . . . . 9 . . 12
 27   1  firelight1_st   1 2 . . . . . . 9 . . 12
 28   1  firelight2_hb1  1 2 . . . . . . 9 . . 12
 29   1  firelight2_hb2  1 2 . . . . . . 9 . . 12
```

### 053_bldg_18

Name: 053 Buildings small 18: firelight2_hm1 .. house_middle_1
Rows 29, placed objects 85, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  firelight2_hm1      1 2 . . . . . . 9 . . 12
  2   1  firelight2_st       1 2 . . . . . . 9 . . 12
  3   1  firelight_hm2       1 2 . . . . . . 9 . . 12
  4   1  firelight_hs2       1 2 . . . . . . 9 . . 12
  5   1  firelight_s1        1 2 . . . . . . 9 . . 12
  6   1  firelight_s2        1 2 . . . . . . 9 . . 12
  7   1  firelight_s3        1 2 . . . . . . 9 . . 12
  8   1  firewood            1 2 . . . . . . 9 . . 12
  9   1  flag_cour_01        1 . . . . . . . 9 . . 12
 10   1  flag_cour_01_fra    1 . . . . . . . 9 . . 12
 11   1  flag_cour_01_ger    1 . . . . . . . 9 . . 12
 12   1  flag_cour_01_jap    1 . . . . . . . 9 . . 12
 13   1  flag_cour_01_jap_2  1 . . . . . . . 9 . . 12
 14   1  flag_cour_01_usa    1 . . . . . . . 9 . . 12
 15   1  flag_cour_02_jap    1
 16   1  flag_cour_02_jap_2  1
 17   1  flag_cour_03_jap    1 . . . . . . . 9 . . 12
 18   1  flag_cour_03_jap_2  1 . . . . . . . 9 . . 12
 19   1  flag_cour_04_jap    1 . . . . . . . 9 . . 12
 20   1  flag_cour_04_jap_2  1 . . . . . . . 9 . . 12
 21   1  fuel                1 2 . . . . . . 9
 22   1  fuel_barrel         1 2 . . . . . . 9
 23   1  fuel_hose           1
 24   1  fuel_plate          1 2 . . . . . . 9
 25   1  gramaphone          1 2 . . . . . . 9 . . 12
 26   1  hold                1 2 . . . . . . 9 . . 12
 27   1  house_big_1         1
 28   1  house_big_2         1
 29   1  house_middle_1      1
```

### 054_bldg_19

Name: 054 Buildings small 19: house_middle_2 .. interset2_hb2
Rows 29, placed objects 112, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity          cells
  1   1  house_middle_2  1
  2   1  house_n4_c1     1 2 . . 5 . . . 9 . . 12
  3   1  house_n4_f2_c1  1 2 . . . . . . 9 . . 12
  4   1  house_small_1   1
  5   1  house_small_2   1
  6   1  hr3r_c01        1 2 . . 5 . . . 9 . . 12
  7   1  hr3r_c02        1 2 . . 5 . . . 9 . . 12
  8   1  hr3r_c03        1 2 . . 5 . . . 9 . . 12
  9   1  hr3r_c04        1 2 . . . . . . 9 . . 12
 10   1  hr3r_c05        1 2 . . 5 . . . 9 . . 12
 11   1  hr3r_c06        1 2 . . 5 . . . 9 . . 12
 12   1  hr3r_c07        1 2 . . 5 . . . 9 . . 12
 13   1  hr3r_tube       1 2 . . . . . . 9 . . 12
 14   1  interset10_hb1  1 2 . . . . . . 9 . . 12
 15   1  interset10_hb2  1 2 . . . . . . 9 . . 12
 16   1  interset10_hm1  1 2 . . . . . . 9 . . 12
 17   1  interset10_hs2  1 2 . . . . . . 9
 18   1  interset11_hb1  1 2 . . . . . . 9 . . 12
 19   1  interset11_hm1  1 2 . . . . . . 9 . . 12
 20   1  interset12_hb1  1 2 . . . . . . 9 . . 12
 21   1  interset1_hb1   1 2 . . . . . . 9
 22   1  interset1_hb2   1 2 . . . . . . 9 . . 12
 23   1  interset1_hm2   1 2 . . . . . . 9 . . 12
 24   1  interset1_hs1   1 2 . . . . . . 9 . . 12
 25   1  interset1_hs2   1 2 . . . . . . 9 . . 12
 26   1  interset1_s3    1 2 . . . . . . 9 . . 12
 27   1  interset1_st    1 2 . . . . . . 9 . . 12
 28   1  interset2_hb1   1 2 . . . . . . 9 . . 12
 29   1  interset2_hb2   1 2 . . . . . . 9 . . 12
```

### 055_bldg_20

Name: 055 Buildings small 20: interset2_hm1 .. interset9_hs2
Rows 46, placed objects 172, column pitch 244.3 units (12.2 m), 31 columns per line, 2 strips.

```
row  st  entity         cells
  1   1  interset2_hm1  1 2 . . . . . . 9
  2   1  interset2_hm2  1 2 . . . . . . 9
  3   1  interset2_hs1  1 2 . . . . . . 9 . . 12
  4   1  interset2_hs2  1 2 . . . . . . 9 . . 12
  5   1  interset2_s3   1 2 . . . . . . 9 . . 12
  6   1  interset2_st   1 2 . . . . . . 9 . . 12
  7   1  interset3_hb1  1 2 . . . . . . 9 . . 12
  8   1  interset3_hb2  1 2 . . . . . . 9 . . 12
  9   1  interset3_hm1  1 2 . . . . . . 9 . . 12
 10   1  interset3_hm2  1 2 . . . . . . 9
 11   1  interset3_hs1  1 2 . . . . . . 9 . . 12
 12   1  interset3_hs2  1 2 . . . . . . 9 . . 12
 13   1  interset3_st   1 2 . . . . . . 9 . . 12
 14   1  interset4_hb1  1 2 . . . . . . 9
 15   1  interset4_hb2  1 2 . . . . . . 9 . . 12
 16   1  interset4_hm1  1 2 . . . . . . 9 . . 12
 17   1  interset4_hm2  1 2 . . . . . . 9 . . 12
 18   1  interset4_hs1  1 2 . . . . . . 9 . . 12
 19   1  interset4_hs2  1 2 . . . . . . 9 . . 12
 20   1  interset4_st   1 2 . . . . . . 9 . . 12
 21   1  interset5_hb1  1 2 . . . . . . 9 . . 12
 22   1  interset5_hb2  1 2 . . . . . . 9 . . 12
 23   1  interset5_hm1  1 2 . . . . . . 9
 24   1  interset5_hs1  1 2 . . . . . . 9
 25   1  interset5_hs2  1 2 . . . . . . 9 . . 12
 26   1  interset5_st   1 2 . . . . . . 9 . . 12
 27   1  interset6_hb1  1 2 . . . . . . 9 . . 12
 28   1  interset6_hb2  1 2 . . . . . . 9 . . 12
 29   1  interset6_hm1  1 2 . . . . . . 9 . . 12
 30   1  interset6_hs1  1 2 . . . . . . 9 . . 12
 31   1  interset6_hs2  1 2 . . . . . . 9
 32   1  interset6_st   1 2 . . . . . . 9 . . 12
 33   1  interset7_hb1  1 2 . . . . . . 9
 34   1  interset7_hb2  1 2 . . . . . . 9 . . 12
 35   2  interset7_hm1  1 2 . . . . . . 9 . . 12
 36   2  interset7_hs1  1 2 . . . . . . 9
 37   2  interset7_hs2  1 2 . . . . . . 9 . . 12
 38   2  interset8_hb1  1 2 . . . . . . 9 . . 12
 39   2  interset8_hb2  1 2 . . . . . . 9 . . 12
 40   2  interset8_hm1  1 2 . . . . . . 9 . . 12
 41   2  interset8_hs1  1 2 . . . . . . 9 . . 12
 42   2  interset8_hs2  1 2 . . . . . . 9
 43   2  interset9_hb1  1 2 . . . . . . 9 . . 12
 44   2  interset9_hb2  1 2 . . . . . . 9 . . 12
 45   2  interset9_hm1  1 2 . . . . . . 9
 46   2  interset9_hs2  1 2 . . . . . . 9
```

### 056_bldg_21

Name: 056 Buildings small 21: isu152_dead .. jap_roof_camo_bun_03
Rows 23, placed objects 46, column pitch 594.6 units (29.7 m), 12 columns per line, 1 strip.

```
row  st  entity                               cells
  1   1  isu152_dead                          1
  2   1  isu152_dead_c1                       1 2 . . . . . . 9
  3   1  isu152_dead_c2                       1 2 . . . . . . 9
  4   1  isu152_dead_c3                       1 2 . . . . . . 9
  5   1  isu152_dead_c4                       1 2 . . . . . . 9
  6   1  isu152_dead_c5                       1 2 . . . . . . 9
  7   1  jap_bunker-mgun                      1
  8   1  jap_bunker-mort                      1
  9   1  jap_bunker_big                       1
 10   1  jap_bunker_big_roof_land             1 . . . . . . . 9
 11   1  jap_bunker_big_roof_land_mort_close  1 . . . . . . . 9
 12   1  jap_bunker_big_roof_land_mort_open   1 . . . . . . . 9
 13   1  jap_bunker_can                       1
 14   1  jap_bunker_land                      1 2
 15   1  jap_bunker_land_big                  1 2
 16   1  jap_bunker_land_mgun                 1 2
 17   1  jap_bunker_land_mort                 1 2
 18   1  jap_bunker_roof_land                 1 . . . . . . . 9
 19   1  jap_bunker_roof_land_mort_close      1 . . . . . . . 9
 20   1  jap_bunker_roof_land_mort_open       1 . . . . . . . 9
 21   1  jap_roof_camo_bun_01                 1 . 3
 22   1  jap_roof_camo_bun_02                 1 . 3
 23   1  jap_roof_camo_bun_03                 1 . 3
```

### 057_bldg_22

Name: 057 Buildings small 22: kastrulya .. lathe_small
Rows 34, placed objects 156, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  kastrulya         1 . 3 . . . . . 9 . . 12
  2   1  kazan             1 . 3 . . . . . 9 . . 12
  3   1  kitchen           1 2 . . . . . . . . . . 13
  4   1  kolonka           1 2 . . . . . . 9
  5   1  korzina           1 2 3 4 . . . . 9 . . 12
  6   1  korzina_1         1 2 3 4 . . . . 9 . . 12
  7   1  korzina_1clothes  1 2 3 4 . . . . 9 . . 12
  8   1  korzina_1fish     1 2 3 4 . . . . 9 . . 12
  9   1  korzina_1rice     1 2 3 4 . . . . 9 . . 12
 10   1  korzina_2         1 2 3 4 . . . . 9 . . 12
 11   1  korzina_2clothes  1 2 3 4 . . . . 9 . . 12
 12   1  korzina_2fish     1 2 3 4 . . . . 9 . . 12
 13   1  korzina_2rice     1 2 3 4 . . . . 9 . . 12
 14   1  korzina_3         1 2 3 4 . . . . 9 . . 12
 15   1  korzina_3clothes  1 2 3 4 . . . . 9 . . 12
 16   1  korzina_3fish     1 2 3 4 . . . . 9 . . 12
 17   1  korzina_3rice     1 2 3 4 . . . . 9 . . 12
 18   1  koyka             1 2 3 4 . . . . 9 . . 12
 19   1  kreslo            1
 20   1  kuvshin_1         1 2 3 4 . . . . 9 . . 12
 21   1  kuvshin_2         1 2 3 4 . . . . 9 . . 12
 22   1  ladder1_st        1 2 . . . . . . 9 . . 12
 23   1  ladder2_st        1 2 . . . . . . 9 . . 12
 24   1  ladder_big        1 2 . . . . . . 9
 25   1  ladder_big2       1 2 . . . . . . 9
 26   1  ladder_hb1        1 2 . . . . . . 9 . . 12
 27   1  ladder_hb2        1 2 . . . . . . 9 . . 12
 28   1  ladder_hm1        1 2 . . . . . . 9 . . 12
 29   1  ladder_hs1        1 2 . . . . . . 9 . . 12
 30   1  ladder_hs2        1 2 . . . . . . 9 . . 12
 31   1  ladder_small      1 2 . . . . . . 9
 32   1  land              1 . . . . . . . 9
 33   1  lathe             1 2 . . . . . . 9
 34   1  lathe_small       1 2 . . . . . . 9
```

### 058_bldg_23

Name: 058 Buildings small 23: life_buoy .. ochag_fire
Rows 31, placed objects 98, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  life_buoy           1
  2   1  light_tower         1 2 . . . . . . 9
  3   1  link                1
  4   1  lion_ring           1
  5   1  loader              1 2 . . . . . . 9
  6   1  m20-dead            1
  7   1  m4a3vc-dead         1
  8   1  megaphone1          1 2 . . . . . . 9
  9   1  metal_boiler        1 2 . . . . . . 9
 10   1  metal_boiler_small  1 2 . . . . . . 9
 11   1  metal_pipe1         1 2 . . . . . . 9
 12   1  metal_pipe2         1 2 . . . . . . 9
 13   1  metal_pipe3         1 2 . . . . . . 9
 14   1  metal_structure     1 2 . . . . . . 9
 15   1  metall_circle1      1 2 . . . . . . 9
 16   1  metall_circle2      1 2 . . . . . . 9
 17   1  metall_circle3      1 2 . . . . . . 9
 18   1  mts-boiler1_c2      1 2 . . . . . . 9
 19   1  mts-boiler_c1       1 2 . . 5 . . . 9
 20   1  mts-fuel            1 2 . . . . . . 9
 21   1  naves_1             1 2 3 4 . . . . 9 . . 12
 22   1  naves_2             1 2 3 4 . . . . 9 . . 12
 23   1  net                 1 2 . . . . . . 9
 24   1  netting             1 . . . . . . . . . . . 13
 25   1  netting1            1 . . . . . . . . . . . 13
 26   1  new_bench           1 2 . . . . . . 9 . . 12
 27   1  new_boat            1 2 . . . . . . 9 . . 12
 28   1  new_boat2           1 2 . . . . . . 9 . . 12
 29   1  new_boat3           1 2 . . . . . . 9 . . 12
 30   1  ochag               1 2 3 4 . . . . 9 . . 12
 31   1  ochag_fire          1 2 3 4 . . . . 9 . . 12
```

### 059_bldg_24

Name: 059 Buildings small 24: oven .. pz4_dead
Rows 30, placed objects 87, column pitch 496.8 units (24.8 m), 15 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  oven                  1 2 . . . . . . 9
  2   1  oven_01               1 2 . . . . . . 9
  3   1  palatka_big_open_2_x  1 . . . . . . . . . . . 13
  4   1  palatka_big_open_x    1 . . . . . . . . . . . 13
  5   1  palatka_radio_tent    1
  6   1  palatka_small         1 . . . . . . . . . . . 13
  7   1  para_01               1
  8   1  perila_hm1            1 2 . . . . . . 9 . . 12
  9   1  perila_hs1            1 2 . . . . . . 9 . . 12
 10   1  pipe1a                1 . . . . . . . 9
 11   1  pipe2                 1 2 . . . . . . 9
 12   1  pipe3                 1 2 . . . . . . 9
 13   1  pipe4                 1 2 . . . . . . 9
 14   1  plate1                1
 15   1  plate2                1
 16   1  plough                1 2 . . . . . . 9
 17   1  pompa1                1 2 . . . . . . 9
 18   1  porch1_hb1            1 2 . . . . . . 9 . . 12
 19   1  porch1_hm1            1 2 . . . . . . 9 . . 12
 20   1  porch2_hb1            1 2 . . . . . . 9 . . 12
 21   1  porch2_hm1            1 2 . . . . . . 9 . . 12
 22   1  porch3_hm1            1 2 . . . . . . 9 . . 12
 23   1  porch_hb2             1 2 . . . . . . 9 . . 12
 24   1  porch_hs1             1 2 . . . . . . 9 . . 12
 25   1  porchwall1_hb1        1 2 . . . . . . 9 . . 12
 26   1  porchwall2_hb1        1 2 . . . . . . 9 . . 12
 27   1  post_hydrant          1 2 . . . . . . 9
 28   1  post_hydrant_water    1 2 . . . . . . 9
 29   1  post_small            1 . . . . . 7 8
 30   1  pz4_dead              1
```

### 060_bldg_25

Name: 060 Buildings small 25: pz4_dead_c1 .. roofhold1_st
Rows 31, placed objects 114, column pitch 434.7 units (21.7 m), 17 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  pz4_dead_c1             1 2 . . . . . . 9
  2   1  pz4_dead_c2             1 2 . . . . . . 9
  3   1  pz4_dead_c3             1 2 . . . . . . 9
  4   1  pz4_dead_c4             1 2 . . . . . . 9
  5   1  pz_4g-dead              1
  6   1  radar_mount             1 2 . . . . . . 9
  7   1  radiostation_big        1
  8   1  rail_ring               1 2 3 4 . . . . 9 . . 12
  9   1  railroad5bridge_broken  1 . 3 . . . . . 9 . . 12
 10   1  reichstag_column        1 2 . . . . . . 9
 11   1  reichstag_domefrag02    1
 12   1  risovibivalka           1 2 3 4 . . . . 9 . . 12
 13   1  roof1                   1 2 . . . . . . 9
 14   1  roof2                   1 2 . . . . . . 9
 15   1  roof3                   1 2 . . . . . . 9
 16   1  roof_bun_1              1 2 3 4 . . . . 9
 17   1  roof_bun_2              1 2 3 4 . . . . 9
 18   1  roof_bun_3              1 2 3 4 . . . . 9
 19   1  roof_bun_small_1        1 2 3 4 . . . . 9
 20   1  roof_el_3               1 2 . . . . . . 9 . . 12
 21   1  roof_el_4               1 2 . . . . . . 9 . . 12
 22   1  roof_el_7               1 2 . . . . . . 9 . . 12
 23   1  roof_el_8               1 2 . . . . . . 9 . . 12
 24   1  roof_el_9               1 2 . . . . . . 9 . . 12
 25   1  roofhold10_hb2          1 2 . . . . . . 9 . . 12
 26   1  roofhold1_hb1           1 2 . . . . . . 9 . . 12
 27   1  roofhold1_hb2           1 2 . . . . . . 9 . . 12
 28   1  roofhold1_hm1           1 2 . . . . . . 9 . . 12
 29   1  roofhold1_hm2           1 2 . . . . . . 9 . . 12
 30   1  roofhold1_s3            1 2 . . . . . . 9 . . 12
 31   1  roofhold1_st            1 2 . . . . . . 9 . . 12
```

### 061_bldg_26

Name: 061 Buildings small 26: roofhold2_hb1 .. rope_skein4
Rows 45, placed objects 177, column pitch 309.7 units (15.5 m), 24 columns per line, 2 strips.

```
row  st  entity         cells
  1   1  roofhold2_hb1  1 2 . . . . . . 9 . . 12
  2   1  roofhold2_hb2  1 2 . . . . . . 9 . . 12
  3   1  roofhold2_hm1  1 2 . . . . . . 9 . . 12
  4   1  roofhold2_hm2  1 2 . . . . . . 9 . . 12
  5   1  roofhold2_s3   1 2 . . . . . . 9 . . 12
  6   1  roofhold2_st   1 2 . . . . . . 9 . . 12
  7   1  roofhold3_hb1  1 2 . . . . . . 9 . . 12
  8   1  roofhold3_hb2  1 2 . . . . . . 9 . . 12
  9   1  roofhold3_hm1  1 2 . . . . . . 9 . . 12
 10   1  roofhold3_hm2  1 2 . . . . . . 9 . . 12
 11   1  roofhold3_s3   1 2 . . . . . . 9 . . 12
 12   1  roofhold3_st   1 2 . . . . . . 9 . . 12
 13   1  roofhold4_hb1  1 2 . . . . . . 9 . . 12
 14   1  roofhold4_hb2  1 2 . . . . . . 9 . . 12
 15   1  roofhold4_hm1  1 2 . . . . . . 9 . . 12
 16   1  roofhold4_hm2  1 2 . . . . . . 9 . . 12
 17   1  roofhold4_s3   1 2 . . . . . . 9 . . 12
 18   1  roofhold4_st   1 2 . . . . . . 9 . . 12
 19   1  roofhold5_hb1  1 2 . . . . . . 9 . . 12
 20   1  roofhold5_hb2  1 2 . . . . . . 9 . . 12
 21   1  roofhold5_hm1  1 2 . . . . . . 9 . . 12
 22   1  roofhold5_hm2  1 2 . . . . . . 9 . . 12
 23   1  roofhold5_s3   1 2 . . . . . . 9 . . 12
 24   1  roofhold5_st   1 2 . . . . . . 9 . . 12
 25   1  roofhold6_hb1  1 2 . . . . . . 9 . . 12
 26   1  roofhold6_hb2  1 2 . . . . . . 9 . . 12
 27   1  roofhold6_hm1  1 2 . . . . . . 9 . . 12
 28   1  roofhold6_hm2  1 2 . . . . . . 9 . . 12
 29   2  roofhold6_s3   1 2 . . . . . . 9 . . 12
 30   2  roofhold6_st   1 2 . . . . . . 9 . . 12
 31   2  roofhold7_hb1  1 2 . . . . . . 9 . . 12
 32   2  roofhold7_hb2  1 2 . . . . . . 9 . . 12
 33   2  roofhold7_hm1  1 2 . . . . . . 9 . . 12
 34   2  roofhold7_st   1 2 . . . . . . 9 . . 12
 35   2  roofhold8_hb1  1 2 . . . . . . 9 . . 12
 36   2  roofhold8_hb2  1 2 . . . . . . 9 . . 12
 37   2  roofhold8_hm1  1 2 . . . . . . 9 . . 12
 38   2  roofhold8_st   1 2 . . . . . . 9 . . 12
 39   2  roofhold9_hb1  1 2 . . . . . . 9 . . 12
 40   2  roofhold9_hb2  1 2 . . . . . . 9 . . 12
 41   2  roofhold9_hm1  1 2 . . . . . . 9 . . 12
 42   2  roofhold9_st   1 2 . . . . . . 9 . . 12
 43   2  roofhold_hs1   1 2 . . . . . . 9 . . 12
 44   2  roofhold_hs2   1 2 . . . . . . 9 . . 12
 45   2  rope_skein4    1
```

### 062_bldg_27

Name: 062 Buildings small 27: ruin .. spotr_gr_skids
Rows 27, placed objects 64, column pitch 459.8 units (23 m), 16 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  ruin             1
  2   1  ruin_stuff       1 . . . . . . . 9
  3   1  sack_1           1
  4   1  sack_3           1
  5   1  saray_1          1
  6   1  saray_2          1
  7   1  saray_3          1
  8   1  sb_mound         1
  9   1  sdkfz223-dead    1
 10   1  shed102_corner1  1 2 . . 5 . . . 9 . . 12
 11   1  shed102_corner2  1 2 . . 5 . . . 9 . . 12
 12   1  shed102_corner3  1 2 . . . . . . 9 . . 12
 13   1  shed102_corner4  1 2 . . 5 . . . 9 . . 12
 14   1  shed_corner1     1 2 . . . . . . 9 . . 12
 15   1  shed_corner2     1 2 . . 5 . . . 9 . . 12
 16   1  shed_corner3     1 2 . . . . . . 9 . . 12
 17   1  shed_corner4     1 2 . . . . . . 9 . . 12
 18   1  shell88          1
 19   1  ship_part2       1
 20   1  ship_part3       1
 21   1  ship_part4       1
 22   1  side_light1      1 2
 23   1  side_light2      1 2
 24   1  side_light3      1 2
 25   1  siegessaule2     1
 26   1  spade            1 2 . . . . . . 9 . . 12
 27   1  spotr_gr_skids   1 2 . . . . . . 9
```

### 063_bldg_28

Name: 063 Buildings small 28: stack .. stronghold_corner4
Rows 28, placed objects 96, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  stack               1 . 3 . . . . . . . . . 13
  2   1  stairs_l            1 2 . . . . . . 9
  3   1  stairs_oc           1 2 . . . . . . 9
  4   1  stairs_ol           1 2 . . . . . . 9
  5   1  station_corner2     1 2 . . 5 . . . 9
  6   1  station_corner4     1 2 . . 5 . . . 9
  7   1  station_corner5     1 2 . . 5 . . . 9
  8   1  station_corner7     1 2 . . . . . . 9
  9   1  station_corner8     1 2 . . . . . . 9
 10   1  station_corner9     1 2 . . 5 . . . 9
 11   1  station_h_corner2   1 2 . . . . . . 9
 12   1  station_h_corner3   1 2 . . . . . . 9
 13   1  station_h_corner9   1 2 . . . . . . 9
 14   1  station_rw_cor1     1 2 . . 5 . . . 9 . . 12
 15   1  station_rw_cor2     1 2 . . 5 . . . 9 . . 12
 16   1  station_rw_cor3     1 2 . . 5 . . . 9 . . 12
 17   1  station_rw_cor4     1 2 . . 5 . . . 9 . . 12
 18   1  station_tower       1 2 . . . . . . 9
 19   1  stelaj_1            1 2 3 4 . . . . 9 . . 12
 20   1  stelaj_2            1 2 3 4 . . . . 9 . . 12
 21   1  stelaj_3            1 2 3 4 . . . . 9 . . 12
 22   1  stolovaya           1
 23   1  store               1 2 . . 5 . . . 9
 24   1  store3_side         1 2 . . . . . . 9
 25   1  stronghold_corner1  1
 26   1  stronghold_corner2  1
 27   1  stronghold_corner3  1
 28   1  stronghold_corner4  1
```

### 064_bldg_29

Name: 064 Buildings small 29: stronghold_corner5 .. tb1b_f3c1
Rows 32, placed objects 121, column pitch 314.3 units (15.7 m), 24 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  stronghold_corner5   1
  2   1  stronghold_tower001  1
  3   1  stronghold_tower002  1
  4   1  stronghold_tower003  1
  5   1  stronghold_tower004  1
  6   1  stub_2               1 2 . . . . . . 9
  7   1  stuff                1 2 . . . . . . 9 . . 12
  8   1  stuff2               1 2 . . . . . . 9 . . 12
  9   1  stuff_box            1
 10   1  sv_f1c2              1 2 . . 5 . . . 9 . . 12
 11   1  sv_f1c2_b            1 2 . . 5 . . . 9 . . 12
 12   1  sv_f1w2              1 2 . . 5 . . . 9 . . 12
 13   1  sv_f2c1_b            1 2 . . 5 . . . 9 . . 12
 14   1  sv_f2c2_b2           1 2 . . 5 . . . 9 . . 12
 15   1  sv_f2c3_b            1 2 . . 5 . . . 9 . . 12
 16   1  sv_f2c4              1 2 . . 5 . . . 9 . . 12
 17   1  sv_f2w1_b            1 2 . . 5 . . . 9 . . 12
 18   1  sv_f2w2_b            1 2 . . 5 . . . 9 . . 12
 19   1  sv_f2w3              1 2 . . 5 . . . 9 . . 12
 20   1  svarka               1 . . . . . . . 9
 21   1  switcher             1
 22   1  t34_2-dead           1
 23   1  t_build1a_f2_w7      1 2 . . . . . . 9
 24   1  table_1              1 2 3 4 . . . . 9 . . 12
 25   1  table_2              1 2 3 4 . . . . 9 . . 12
 26   1  table_3              1 2 3 4 . . . . 9 . . 12
 27   1  table_4              1 2 3 4 . . . . 9 . . 12
 28   1  taburet_1            1 2 3 4 . . . . 9 . . 12
 29   1  taburet_2            1 2 3 4 . . . . 9 . . 12
 30   1  tb1b_f1c1            1 2 . . . . . . 9
 31   1  tb1b_f2c2            1 2 . . . . . . 9 . . 12
 32   1  tb1b_f3c1            1 2 . . . . . . 9 . . 12
```

### 065_bldg_30

Name: 065 Buildings small 30: tb1b_f3c2 .. tradevan_dead3
Rows 29, placed objects 92, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  tb1b_f3c2           1 2 . . . . . . 9 . . 12
  2   1  tb1b_f3c3           1 2 . . . . . . 9 . . 12
  3   1  tb1b_f3c4           1 2 . . 5 . . . 9 . . 12
  4   1  tb1b_f3w1           1 2 . . . . . . 9 . . 12
  5   1  tb1b_f3w2           1 2 . . . . . . 9 . . 12
  6   1  tb1b_f3w3           1 2 . . 5 . . . 9 . . 12
  7   1  tb1b_f3w4           1 2 . . 5 . . . 9 . . 12
  8   1  tb2                 1 2 . . . . . . 9
  9   1  telega              1 2 . . . . . . 9
 10   1  telega_gals01       1 2 . . . . . . 9
 11   1  telephon2           1 2 . . 5 . . . 9
 12   1  tent                1 . 3 . . . . . . . . . 13
 13   1  tent-01             1 . . . . 6 . . . . . . 13
 14   1  tent_fuel_take_off  1 2 . . . . . . 9 . . . 13
 15   1  timber_1            1 2 . . . . . . 9
 16   1  timber_3            1 2 . . . . . . 9
 17   1  timber_5            1 2 . . . . . . 9
 18   1  timber_6            1 2 . . . . . . 9
 19   1  timber_8            1 2 . . . . . . 9
 20   1  tow_firelight       1 2 . . . . . . 9 . . 12
 21   1  tower               1
 22   1  tower_base          1 2 . . . . . . 9 . . 12
 23   1  tower_f3_w2         1 2 . . . . . . 9
 24   1  tower_metal         1
 25   1  tower_metal3        1 2 . . . . . . 9
 26   1  tower_roof          1 2 . . . . . . 9 . . 12
 27   1  tradevan_dead1      1
 28   1  tradevan_dead2      1
 29   1  tradevan_dead3      1
```

### 066_bldg_31

Name: 066 Buildings small 31: tradevan_dead3a .. trench_ground_004
Rows 23, placed objects 68, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  tradevan_dead3a      1
  2   1  trailer              1 . . . . . . . . . . . 13
  3   1  tramway_b            1 2 . . . . . . 9
  4   1  transformer          1 2 . . . . . . 9
  5   1  transformer2         1 2 . . . . . . 9
  6   1  trap                 1
  7   1  trap_spikeless       1
  8   1  trench_box_01        1 2 . . . . . . 9 . . 12
  9   1  trench_box_02        1 2 . . . . . . 9 . . 12
 10   1  trench_box_03        1 2 . . . . . . 9 . . 12
 11   1  trench_box_04        1 2 . . . . . . 9 . . 12
 12   1  trench_box_floor_01  1 2
 13   1  trench_box_roof_01   1 2 . . . . . . 9 . . 12
 14   1  trench_bun_1         1 2 3 4
 15   1  trench_bun_2         1 2 3 4
 16   1  trench_bun_2_ugol    1 2 3 4
 17   1  trench_bun_3         1 2 3 4
 18   1  trench_bun_4         1 2 3 4
 19   1  trench_bun_mgun      1 2 3 4
 20   1  trench_ground_001    1 2
 21   1  trench_ground_002    1 2
 22   1  trench_ground_003    1 2
 23   1  trench_ground_004    1 2
```

### 067_bldg_32

Name: 067 Buildings small 32: trench_ground_005 .. turnstile1a
Rows 27, placed objects 62, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  trench_ground_005  1 2
  2   1  tube               1 2 . . . . . . 9
  3   1  tube01             1
  4   1  tube01_a           1
  5   1  tube02             1
  6   1  tube03             1
  7   1  tube05             1
  8   1  tube05_a           1
  9   1  tube06             1
 10   1  tube_broken1       1
 11   1  tube_center        1 2 . . . . . . 9
 12   1  tube_center1g      1 2 . . . . . . 9
 13   1  tube_center1h      1 2 . . . . . . 9
 14   1  tube_centera       1 2 . . . . . . 9
 15   1  tube_centerb       1 2 . . . . . . 9
 16   1  tube_centerc       1 2 . . . . . . 9
 17   1  tube_centerf       1 2 . . . . . . 9
 18   1  tube_centerg       1 2 . . . . . . 9
 19   1  tube_centerk       1 2 . . . . . . 9
 20   1  tube_down1a        1 2 . . . . . . 9
 21   1  tube_down2a        1 2 . . . . . . 9
 22   1  tube_place         1
 23   1  tube_plate         1 2 . . . . . . 9
 24   1  tunnel_jap_1       1 . . . . . . . 9 . . 12
 25   1  tunnel_jap_1-o     1 . . . . . . . 9 . . 12
 26   1  tunnel_jap_mgun    1 . . . . . . . 9 . . 12
 27   1  turnstile1a        1 2 . . . . . . 9
```

### 068_bldg_33

Name: 068 Buildings small 33: turnstile3a .. wall4_hm1
Rows 30, placed objects 119, column pitch 401.4 units (20.1 m), 19 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  turnstile3a       1 2 . . . . . . 9
  2   1  u_boat_trap_1     1 2 . . . . . . 9 . . . 13
  3   1  ue_concrete       1 2 . . . . . . 9
  4   1  ue_condition      1 2 . . . . . . 9
  5   1  ue_electric       1 2 . . . . . . 9
  6   1  ue_tube           1 2 . . . . . . 9
  7   1  ukazatel          1 2 3 4 . . . . 9 . . 12
  8   1  ukazatel_lageria  1 2 3 4 . . . . 9 . . 12
  9   1  wall10_hb1        1 2 . . . . . . 9 . . 12
 10   1  wall1_hb1         1 2 . . . . . . 9 . . 12
 11   1  wall1_hb2         1 2 . . . . . . 9 . . 12
 12   1  wall1_hm1         1 2 . . . . . . 9 . . 12
 13   1  wall1_hm2         1 2 . . . . . . 9 . . 12
 14   1  wall1_hs1         1 2 . . . . . . 9 . . 12
 15   1  wall1_hs2         1 2 . . . . . . 9 . . 12
 16   1  wall2_hb1         1 2 . . . . . . 9 . . 12
 17   1  wall2_hb2         1 2 . . . . . . 9 . . 12
 18   1  wall2_hm1         1 2 . . . . . . 9 . . 12
 19   1  wall2_hm2         1 2 . . . . . . 9 . . 12
 20   1  wall2_hs1         1 2 . . . . . . 9 . . 12
 21   1  wall2_hs2         1 2 . . . . . . 9 . . 12
 22   1  wall3_hb1         1 2 . . . . . . 9 . . 12
 23   1  wall3_hb2         1 2 . . . . . . 9 . . 12
 24   1  wall3_hm1         1 2 . . . . . . 9 . . 12
 25   1  wall3_hm2         1 2 . . . . . . 9 . . 12
 26   1  wall3_hs1         1 2 . . . . . . 9 . . 12
 27   1  wall3_hs2         1 2 . . . . . . 9 . . 12
 28   1  wall4_hb1         1 2 . . . . . . 9 . . 12
 29   1  wall4_hb2         1 2 . . . . . . 9 . . 12
 30   1  wall4_hm1         1 2 . . . . . . 9 . . 12
```

### 069_bldg_34

Name: 069 Buildings small 34: wall4_hm2 .. wounded
Rows 32, placed objects 119, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  wall4_hm2             1 2 . . . . . . 9 . . 12
  2   1  wall4_hs1             1 2 . . . . . . 9 . . 12
  3   1  wall4_hs2             1 2 . . . . . . 9 . . 12
  4   1  wall5_hb1             1 2 . . . . . . 9 . . 12
  5   1  wall5_hb2             1 2 . . . . . . 9 . . 12
  6   1  wall5_hm1             1 2 . . . . . . 9 . . 12
  7   1  wall5_hm2             1 2 . . . . . . 9 . . 12
  8   1  wall6_hb1             1 2 . . . . . . 9 . . 12
  9   1  wall6_hb2             1 2 . . . . . . 9 . . 12
 10   1  wall6_hm1             1 2 . . . . . . 9 . . 12
 11   1  wall7_hb1             1 2 . . . . . . 9 . . 12
 12   1  wall7_hb2             1 2 . . . . . . 9 . . 12
 13   1  wall7_hm1             1 2 . . . . . . 9 . . 12
 14   1  wall8_hb1             1 2 . . . . . . 9 . . 12
 15   1  wall8_hb2             1 2 . . . . . . 9 . . 12
 16   1  wall9_hb1             1 2 . . . . . . 9 . . 12
 17   1  watch_tower_1         1 2 . . . . . . 9 . . 12
 18   1  watch_tower_2         1 2 . . . . . . 9
 19   1  water_tankage         1 2 . . . . . . 9
 20   1  weapon_shelve         1
 21   1  weapon_shelves_large  1 2 . . . . . . 9
 22   1  wheel                 1 . . . . . . . 9 . . 12
 23   1  win1                  1 2 . . 5 . . . 9 . . 12
 24   1  win2                  1 2 . . 5 . . . 9
 25   1  win3                  1 2 . . 5 . . . 9
 26   1  win4                  1 2 . . 5 . . . 9
 27   1  win5                  1 2 . . 5 . . . 9
 28   1  win6                  1 2 . . 5 . . . 9
 29   1  win7                  1 2 . . 5 . . . 9
 30   1  win8                  1 2 . . 5 . . . 9
 31   1  wood_bench            1 2 . . . . . . 9 . . 12
 32   1  wounded               1
```

### 070_bldg_35

Name: 070 Buildings small-medium-large 35: wounded_rus .. rstag_main
Rows 6, placed objects 7, column pitch 2726.2 units (136.3 m), 2 columns per line, 1 strip.

```
row  st  entity       cells
  1   1  wounded_rus  1
  2   1  yama         1
  3   1  cs01_main    1
  4   1  ferry        1
  5   1  ferry_winch  1 . . . 5
  6   1  rstag_main   1
```

### 071_fence_01

Name: 071 Fences walls small 01: ardenn_trench_baza_wall_01 .. ardenn_trench_baza_wall_roof_3
Rows 28, placed objects 159, column pitch 434.1 units (21.7 m), 17 columns per line, 1 strip.

```
row  st  entity                           cells
  1   1  ardenn_trench_baza_wall_01       1 2 3 4 . . . . 9 . . 12
  2   1  ardenn_trench_baza_wall_02       1 2 3 4 . . . . 9 . . 12
  3   1  ardenn_trench_baza_wall_03       1 2 3 4 . . . . 9 . . 12
  4   1  ardenn_trench_baza_wall_03t      1 2 3 4 . . . . 9 . . 12
  5   1  ardenn_trench_baza_wall_04       1 2 3 4 . . . . 9 . . 12
  6   1  ardenn_trench_baza_wall_05       1 2 3 4 . . . . 9 . . 12
  7   1  ardenn_trench_baza_wall_06       1 2 3 4 . . . . 9 . . 12
  8   1  ardenn_trench_baza_wall_07       1 2 3 4 . . . . 9 . . 12
  9   1  ardenn_trench_baza_wall_07t      1 2 3 4 . . . . 9 . . 12
 10   1  ardenn_trench_baza_wall_08       1 2 3 4 . . . . 9 . . 12
 11   1  ardenn_trench_baza_wall_09       1 2 3 4 . . . . 9 . . 12
 12   1  ardenn_trench_baza_wall_09t      1 2 3 4 . . . . 9 . . 12
 13   1  ardenn_trench_baza_wall_10       1 2 3 4 . . . . 9 . . 12
 14   1  ardenn_trench_baza_wall_11       1 2 3 4 . . . . 9 . . 12
 15   1  ardenn_trench_baza_wall_12       1 2 3 4 . . . . 9 . . 12
 16   1  ardenn_trench_baza_wall_13       1 2 3 4 . . . . 9 . . 12
 17   1  ardenn_trench_baza_wall_14       1 2 3 4 . . . . 9 . . 12
 18   1  ardenn_trench_baza_wall_15       1 2 3 4 . . . . 9 . . 12
 19   1  ardenn_trench_baza_wall_16       1 2 3 4 . . . . 9 . . 12
 20   1  ardenn_trench_baza_wall_17       1 2 3 4 . . . . 9 . . 12
 21   1  ardenn_trench_baza_wall_18       1 2 3 4 . . . . 9 . . 12
 22   1  ardenn_trench_baza_wall_19       1 2 3 4 . . . . 9 . . 12
 23   1  ardenn_trench_baza_wall_20       1 2 3 4 . . . . 9 . . 12
 24   1  ardenn_trench_baza_wall_roof     1 2 3 4 . . . . 9
 25   1  ardenn_trench_baza_wall_roof_10  1 . 3 . . . . . 9
 26   1  ardenn_trench_baza_wall_roof_11  1 . 3 . . . . . 9
 27   1  ardenn_trench_baza_wall_roof_2   1 2 3 4 . . . . 9
 28   1  ardenn_trench_baza_wall_roof_3   1 2 3 4 . . . . 9
```

### 072_fence_02

Name: 072 Fences walls small 02: ardenn_trench_baza_wall_roof_4 .. barricade_cobl2_c1
Rows 28, placed objects 104, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity                             cells
  1   1  ardenn_trench_baza_wall_roof_4     1 2 3 4 . . . . 9
  2   1  ardenn_trench_baza_wall_roof_5     1 2 3 4 . . . . 9
  3   1  ardenn_trench_baza_wall_roof_6     1 2 3 4 . . . . 9
  4   1  ardenn_trench_baza_wall_roof_7     1 2 3 4 . . . . 9
  5   1  ardenn_trench_baza_wall_roof_8     1 2 3 4 . . . . 9
  6   1  ardenn_trench_baza_wall_roof_9     1 . 3 . . . . . 9
  7   1  ardenn_trench_baza_wall_roof_tent  1 2 . . . . . . 9
  8   1  armored_fence_h3a                  1 2 . . . . . . 9
  9   1  armored_fence_ha                   1 2 . . . . . . 9
 10   1  backwall_stairs6_secret            1 . . . . . . . . . . . 13
 11   1  barbed_wire                        1 2 . . . . . . 9
 12   1  barricade1_a_corner2               1 2 . . . . . . 9 . . 12
 13   1  barricade1_a_corner3               1 2 . . . . . . 9 . . 12
 14   1  barricade1_a_corner4               1 2 . . . . . . 9 . . 12
 15   1  barricade1_a_corner5               1 2 . . . . . . 9 . . 12
 16   1  barricade1_b                       1 2 . . . . . . 9 . . 12
 17   1  barricade2_a                       1 2 3 4 . . . . 9 . . 12
 18   1  barricade_beam_01                  1 2 . . . . . . 9 . . 12
 19   1  barricade_beam_02                  1 2 . . . . . . 9 . . 12
 20   1  barricade_beam_03                  1 2 . . . . . . 9 . . 12
 21   1  barricade_beam_03_camo             1 . 3
 22   1  barricade_cobl1                    1
 23   1  barricade_cobl1_c1                 1 2 . . . . . . 9
 24   1  barricade_cobl1_c2                 1 2 . . . . . . 9 . . 12
 25   1  barricade_cobl1_c3                 1 2 3 4 . . . . 9 . . 12
 26   1  barricade_cobl1_c4                 1 2 . . . . . . 9 . . 12
 27   1  barricade_cobl2                    1
 28   1  barricade_cobl2_c1                 1 2 . . . . . . 9
```

### 073_fence_03

Name: 073 Fences walls small 03: barricade_cobl2_c1_l .. bunker_tunn_wall
Rows 28, placed objects 79, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  barricade_cobl2_c1_l  1 2 . . . . . . 9
  2   1  barricade_cobl2_c2    1 2 . . . . . . 9
  3   1  barricade_cobl2_c2_l  1 2 . . . . . . 9
  4   1  barricade_cobl2_c3    1 2 . . . . . . 9 . . 12
  5   1  barricade_cobl2_c3_l  1 2 . . . . . . 9 . . 12
  6   1  barricade_cobl2_c4    1 2 . . . . . . 9 . . 12
  7   1  barricade_cobl2_c4_l  1 2 . . . . . . 9 . . 12
  8   1  barricade_cobl2_land  1
  9   1  barricade_cobl3       1
 10   1  barricade_cobl3_c1    1 2 . . . . . . 9
 11   1  barricade_cobl3_c1_l  1 2 . . . . . . 9
 12   1  barricade_cobl3_c2    1 2 . . . . . . 9 . . 12
 13   1  barricade_cobl3_c2_l  1 2 . . . . . . 9 . . 12
 14   1  barricade_cobl3_c3    1 2 . . . . . . 9
 15   1  barricade_cobl3_c3_l  1 2 . . . . . . 9
 16   1  barricade_cobl3_c4    1 2 . . . . . . 9 . . 12
 17   1  barricade_cobl3_c4_l  1 2 . . . . . . 9 . . 12
 18   1  barricade_cobl3_land  1
 19   1  bath                  1 2 . . . . . . 9
 20   1  belgian_gate          1 2 . . . . . . 9 . . 12
 21   1  br_fence1             1 . . . . . . . 9
 22   1  br_fence2             1 . . . . . . . 9
 23   1  br_fence3             1 . . . . . . . 9
 24   1  br_fence4             1 . . . . . . . 9
 25   1  br_fence5             1 . . . . . . . 9
 26   1  bunker_01_wall_caz    1 . 3
 27   1  bunker_01_wall_caz_b  1 . 3
 28   1  bunker_tunn_wall      1 . 3
```

### 074_fence_04

Name: 074 Fences walls small 04: bunker_tunn_wall_02 .. fence_crete_wall_struct_1
Rows 34, placed objects 84, column pitch 436.2 units (21.8 m), 17 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  bunker_tunn_wall_02        1 . 3
  2   1  bunker_tunn_wall_03        1 . 3
  3   1  bunker_tunn_wall_04        1 . 3
  4   1  bunker_tunn_wall_a         1 . 3
  5   1  bunker_tunn_wall_b         1 . 3
  6   1  center_down_corner         1 2 . . . . . . 9
  7   1  center_piece               1 2 . . . . . . 9
  8   1  dot_flak_ring_wall2        1
  9   1  dot_flak_ring_wall3        1
 10   1  dot_pz_wall_l              1
 11   1  dot_sandbags               1 2 . . . . . . 9 . . 12
 12   1  dot_trench_wall01          1
 13   1  dot_trench_wall02          1
 14   1  dot_trench_wall03          1
 15   1  dot_trench_wall04          1
 16   1  down_corner                1 2 . . . . . . 9
 17   1  fence2000_3                1 2 . . . . . . 9
 18   1  fence2000_3_cr             1 2 . . . . . . 9
 19   1  fence2000_3a               1 2 . . . . . . 9
 20   1  fence2000_3a_cr            1 2 . . . . . . 9
 21   1  fence2000_4                1 2 . . . . . . 9
 22   1  fence2000_4_cr             1 2 . . . . . . 9
 23   1  fence2000_5                1 2 . . . . . . 9
 24   1  fence2000_col1             1 2 . . . . . . 9
 25   1  fence2000_col2             1 2 . . . . . . 9
 26   1  fence2000_col2_cr          1 2 . . . . . . 9
 27   1  fence2000_col3             1 2 . . . . . . 9
 28   1  fence2000_col3_cr          1 2 . . . . . . 9
 29   1  fence2000_col4             1 2 . . . . . . 9
 30   1  fence2000_col4_cr          1 2 . . . . . . 9
 31   1  fence3m1_gate              1 2 . . . . . . 9
 32   1  fence3m2_gate              1 2 . . . . . . 9
 33   1  fence_concrete_wires       1 2 . . . . . . 9
 34   1  fence_crete_wall_struct_1  1 2 . . . . . . 9
```

### 075_fence_05

Name: 075 Fences walls small 05: fence_crete_wall_struct_2 .. fence_wood_r4
Rows 31, placed objects 75, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  fence_crete_wall_struct_2  1 2 . . . . . . 9
  2   1  fence_gate_1m1             1 . . . . . . . 9 . . . 13
  3   1  fence_ground_r1            1 2 . . . . . . 9
  4   1  fence_ground_r2            1 2 . . . . . . 9
  5   1  fence_ground_r3            1 2 . . . . . . 9
  6   1  fence_ground_r4            1 2 . . . . . . 9
  7   1  fence_ground_r5            1 2 . . . . . . 9
  8   1  fence_high                 1 2 . . . . . . 9
  9   1  fence_n1b5_af              1 2 . . . . . . 9
 10   1  fence_n1b6_af_alt2         1 2 . . . . . . 9
 11   1  fence_n1b6_af_alt3         1 2 . . . . . . 9
 12   1  fence_n1b_af               1 2 . . . . . . 9
 13   1  fence_port1                1 . . . . . . . . . . . 13
 14   1  fence_port2                1 . . . . . . . . . . . 13
 15   1  fence_stoned               1 2 . . . . . . 9
 16   1  fence_vine                 1
 17   1  fence_wall                 1 2 . . . . . . 9
 18   1  fence_wall_cr1             1 2 . . . . . . 9
 19   1  fence_wall_kol_cr1         1 2 . . . . . . 9
 20   1  fence_wire10               1 . . . . . . . . . . . 13
 21   1  fence_wire4                1 . . . . . . . . . . . 13
 22   1  fence_wire9                1 . . . . . . . . . . . 13
 23   1  fence_wire_nor_col         1 2
 24   1  fence_wire_nor_wire        1 2 . . . . . . 9
 25   1  fence_wire_nor_wire_full   1
 26   1  fence_wood_r1              1
 27   1  fence_wood_r10             1 2 . . . . . . 9
 28   1  fence_wood_r11             1 2 . . . . . . 9
 29   1  fence_wood_r2              1
 30   1  fence_wood_r3              1
 31   1  fence_wood_r4              1
```

### 076_fence_06

Name: 076 Fences walls small 06: fence_wood_r5 .. left_center_piece
Rows 31, placed objects 84, column pitch 541.2 units (27.1 m), 14 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  fence_wood_r5             1 2 . . . . . . 9
  2   1  fence_wood_r6             1 2 . . . . . . 9
  3   1  fence_wood_r7             1 2 . . . . . . 9
  4   1  fence_wood_r7_door        1 2 . . . . . . 9
  5   1  fence_wood_r8             1 2 . . . . . . 9
  6   1  fence_wood_r9             1 2 . . . . . . 9
  7   1  fence_woodr6              1 . . . . . . . 9
  8   1  football_cross-bar        1 2 3 4 . . . . 9 . . 12
  9   1  gate_metal_strong         1 . . . . . . . . . . . 13
 10   1  gate_wire                 1 2 . . . . . . 9 . . . 13
 11   1  gate_wood1                1 2 . . . . . . 9 . . 12
 12   1  gate_wood4_open           1 2 . . . . . . 9 . . 12 13
 13   1  ironfence1n               1
 14   1  ironfence2n               1
 15   1  ironfence3n               1
 16   1  ironfence_4m              1
 17   1  ironfence_4n              1
 18   1  ironfence_4p              1
 19   1  ironfence_n               1
 20   1  jap_bunker_wall_01        1 . . . . . . . 9 . . 12
 21   1  jap_bunker_wall_02        1 . . . . . . . 9 . . 12
 22   1  jap_bunker_wall_03        1 . . . . . . . 9 . . 12
 23   1  jap_bunker_wall_04        1 . . . . . . . 9 . . 12
 24   1  jap_bunker_wall_05        1 . . . . . . . 9 . . 12
 25   1  jap_bunker_wall_06        1 . . . . . . . 9 . . 12
 26   1  jap_bunker_wall_07        1 . . . . . . . 9 . . 12
 27   1  jap_bunker_wall_big_mgun  1 . . . . . . . 9 . . 12
 28   1  jap_bunker_wall_mgun      1 . . . . . . . 9 . . 12
 29   1  lamp1                     1 2 . . . . . . 9
 30   1  lamp3                     1 2 . . . . . . 9
 31   1  left_center_piece         1 2 . . . . . . 9
```

### 077_fence_07

Name: 077 Fences walls small 07: left_top_corner .. town_wall01_part4
Rows 33, placed objects 97, column pitch 477.4 units (23.9 m), 16 columns per line, 1 strip.

```
row  st  entity                   cells
  1   1  left_top_corner          1 2 . . . . . . 9
  2   1  light                    1
  3   1  line1                    1
  4   1  line2                    1
  5   1  line3                    1
  6   1  lock_gate                1 2 . . . . . . 9 . . . 13
  7   1  n3b_w1                   1 2 . . . . . . 9 . . 12
  8   1  n3b_w4                   1 2 . . . . . . 9 . . 12
  9   1  picket_fence_gate        1 2 . . . . . . 9 . . 12
 10   1  rail_gate                1 2 3 4 . . . . 9 . . 12
 11   1  right_down_piece         1 2 . . . . . . 9
 12   1  right_top_corner         1 2 . . . . . . 9
 13   1  river-wall_discharge     1 . . . . . . . . . . . 13
 14   1  rockwall3                1 2 . . . . . . 9
 15   1  rockwall4                1 2 . . . . . . 9
 16   1  rockwall5                1 2 . . . . . . 9
 17   1  sandbag                  1 2
 18   1  sandbag2                 1 2
 19   1  sandbag2_round           1 2
 20   1  sandbag3                 1 2
 21   1  sandbag_woodbeam1        1 2
 22   1  sandbag_woodbeam1_round  1 2
 23   1  sels_wall1_9             1 2 . . . . . . 9 . . 12
 24   1  shed_wall1               1 2 . . . . . . 9 . . 12
 25   1  shed_wall2               1 2 . . . . . . 9 . . 12
 26   1  station_rw_wall          1 2 . . 5 . . . 9 . . 12
 27   1  tambour1                 1 2 . . . . . . 9
 28   1  tambour2                 1 2 . . . . . . 9
 29   1  tower_walls              1 2 . . . . . . 9 . . 12
 30   1  town_wall01_part1        1 2 . . . . . . 9
 31   1  town_wall01_part2        1 2 . . . . . . 9
 32   1  town_wall01_part3        1 2 . . . . . . 9
 33   1  town_wall01_part4        1 2 . . . . . . 9
```

### 078_fence_08

Name: 078 Fences walls small 08: town_wall03_part4 .. wall5_s3
Rows 35, placed objects 126, column pitch 342.3 units (17.1 m), 22 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  town_wall03_part4  1 2 . . . . . . 9
  2   1  town_wall_cr2      1 2 . . . . . . 9
  3   1  town_wall_cr3      1 2 . . . . . . 9
  4   1  tr_wire            1 2 . . . . . . 9
  5   1  trench_wire_01     1 2 . . . . . . 9 . . 12
  6   1  trench_wire_01_a   1 2 . . . . . . 9
  7   1  trench_wire_02     1 2 . . . . . . 9 . . 12
  8   1  trench_wire_02_a   1 2 . . . . . . 9
  9   1  upper_corner       1 2 . . . . . . 9
 10   1  upper_piece        1 2 . . . . . . 9
 11   1  upper_right_piece  1 2 . . . . . . 9
 12   1  wall               1 2 . . . . . . 9
 13   1  wall-2level_1      1 2 . . . . . . 9
 14   1  wall-2level_3      1 2 . . . . . . 9
 15   1  wall01             1 2 . . 5 . . . 9
 16   1  wall02             1 2 . . 5 . . . 9
 17   1  wall03             1 2 . . 5 . . . 9
 18   1  wall04             1 2 . . 5 . . . 9
 19   1  wall05             1 2 . . 5 . . . 9
 20   1  wall06             1 2 . . 5 . . . 9
 21   1  wall07             1 2 . . 5 . . . 9
 22   1  wall08             1 2 . . 5 . . . 9
 23   1  wall09             1 2 . . 5 . . . 9
 24   1  wall1              1 2 . . . . . . 9
 25   1  wall10             1 2 . . 5 . . . 9
 26   1  wall1_s3           1 2 . . . . . . 9 . . 12
 27   1  wall1_st           1 2 . . . . . . 9 . . 12
 28   1  wall2              1 2 . . . . . . 9
 29   1  wall2_s3           1 2 . . . . . . 9 . . 12
 30   1  wall2_st           1 2 . . . . . . 9 . . 12
 31   1  wall3_s3           1 2 . . . . . . 9 . . 12
 32   1  wall3_st           1 2 . . . . . . 9 . . 12
 33   1  wall4_s3           1 2 . . . . . . 9 . . 12
 34   1  wall4_st           1 2 . . . . . . 9 . . 12
 35   1  wall5_s3           1 2 . . . . . . 9 . . 12
```

### 079_fence_09

Name: 079 Fences walls small 09: wall5_st .. wood_right
Rows 19, placed objects 55, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  wall5_st            1 2 . . . . . . 9 . . 12
  2   1  wall6_st            1 2 . . . . . . 9 . . 12
  3   1  wall7_st            1 2 . . . . . . 9 . . 12
  4   1  wall7r_c1           1 2 . . 5 . . . 9
  5   1  wall7r_c3           1 2 . . 5 . . . 9
  6   1  wall7r_c4           1 2 . . 5 . . . 9
  7   1  wall8_st            1 2 . . . . . . 9 . . 12
  8   1  wall_b              1 2 . . . . . . 9
  9   1  wall_c              1 2 . . . . . . 9
 10   1  wire                1
 11   1  wire_left_b         1 2 . . . . . . 9
 12   1  wire_right_b        1 2 . . . . . . 9
 13   1  wires_square_b      1
 14   1  wires_square_b2     1
 15   1  wires_square_b_vis  1
 16   1  wood_left           1 2 . . . . . . 9
 17   1  wood_left_br        1 . . . . . . . 9
 18   1  wood_middle         1 2 . . . . . . 9
 19   1  wood_right          1 2 . . . . . . 9
```

### 080_flora_01

Name: 080 Flora 01: acacia_tree .. central_tree_new_01
Rows 39, placed objects 110, column pitch 410 units (20.5 m), 18 columns per line, 2 strips.

```
row  st  entity               cells
  1   1  acacia_tree          1 2 . . . 6 . 8
  2   1  acacia_tree_1        1 2 . . . 6 . 8
  3   1  alder_little1_jap    1 . . . . 6
  4   1  alder_little_jap     1 . . . . 6
  5   1  apple-tree7_jap      1 . . . . 6
  6   1  ash_tree_bush1       1 2 . . . 6 . 8
  7   1  ash_tree_bush1_jap   1 . . . . 6
  8   1  ash_tree_bush1_trop  1 . . . . 6
  9   1  ash_tree_bush2_jap   1 . . . . 6
 10   1  ash_tree_bush2_trop  1 . . . . 6
 11   1  bamboo_jap           1 . . . . 6
 12   1  bamboo_new_bush_01   1 . . . . 6
 13   1  bamboo_new_bush_02   1 . . . . 6
 14   1  bamboo_new_tree_01   1 . . . . 6
 15   1  bamboo_new_tree_02   1 . . . . 6
 16   1  bamboo_new_tree_03   1 . . . . 6
 17   1  bamboo_new_tree_04   1 . . . . 6
 18   1  bamboo_new_tree_05   1 . . . . 6
 19   2  bamboo_new_tree_06   1 . . . . 6
 20   2  bamboo_new_tree_07   1 . . . . 6
 21   2  bamboo_new_tree_08   1 . . . . 6
 22   2  bur_01               1 . . . . . 7
 23   2  bur_02               1 . . . . . 7
 24   2  bur_03               1 . . . . . 7
 25   2  bush10b              1 2 . . . 6 . 8
 26   2  bush_nor_01          1 2 . . . 6 . 8
 27   2  bush_nor_02          1 2 . . . 6 . 8
 28   2  bush_nor_03          1 2 . . . 6 . 8
 29   2  bush_nor_04          1 2 . . . 6 . 8
 30   2  bush_nor_05          1 2 . . . 6 . 8
 31   2  bush_nor_06          1 2 . . . 6 . 8
 32   2  bush_nor_06_a        1 2 . . . 6 . 8
 33   2  bush_nor_06_bank     1 2 . . . . . 8
 34   2  bush_nor_07          1 2 . . . 6 . 8
 35   2  bush_nor_07_a        1 2 . . . 6 . 8
 36   2  bush_nor_07_bank     1 2 . . . . . 8
 37   2  cane2                1 2 . . . 6 . 8
 38   2  cane3                1 2 . . . 6 . 8
 39   2  central_tree_new_01  1 . . . . 6
```

### 081_flora_02

Name: 081 Flora 02: central_tree_new_02 .. jungle_lian_tree_02
Rows 40, placed objects 118, column pitch 410 units (20.5 m), 18 columns per line, 2 strips.

```
row  st  entity                 cells
  1   1  central_tree_new_02    1 . . . . 6
  2   1  central_tree_new_03    1 . . . . 6
  3   1  central_tree_new_04    1 . . . . 6
  4   1  central_tree_new_05    1 . . . . 6
  5   1  central_tree_new_05_b  1 . . . . 6
  6   1  cotton                 1 . . . . 6
  7   1  cotton_small           1 . . . . 6
  8   1  cotton_small_line      1 . . . . 6
  9   1  delphinium             1 2 . . . 6 . 8
 10   1  desert_tree            1 2 . . . 6 . 8
 11   1  fern_bush              1 2 . . . 6 . 8
 12   1  fern_bush_jap          1 . . . . 6
 13   1  fir_new_01             1 . . . . 6
 14   1  fir_new_02             1 . . . . 6
 15   1  fir_new_03             1 . . . . 6
 16   1  grass3                 1 2 . . . 6 . 8
 17   1  grass3a                1 2 . . . 6 . 8
 18   1  grass_nor_01           1 2 . . . 6 . 8
 19   1  grass_nor_02           1 2 . . . 6 . 8
 20   2  grass_nor_03           1 2 . . . 6 . 8
 21   2  hedge1                 1 2 . . . 6 . 8
 22   2  hedge2                 1 2 . . 5 6 . 8
 23   2  hedge2a                1 2 . . 5 6 . 8
 24   2  hedge4                 1 2 . . . 6 . 8
 25   2  hedge_tree2            1 . . . . 6
 26   2  jungle_bush_new_01     1 . . . . 6
 27   2  jungle_bush_new_01a    1 2 3 4 . 6 . 8
 28   2  jungle_bush_new_02     1 . . . . 6
 29   2  jungle_bush_new_03     1 . . . . 6
 30   2  jungle_bush_new_04     1 . . . . 6
 31   2  jungle_bush_new_05     1 . . . . 6
 32   2  jungle_bush_new_06     1 . . . . 6
 33   2  jungle_bush_new_07     1 . . . . 6
 34   2  jungle_bush_new_10     1 . . . . 6
 35   2  jungle_lian_01         1 . . . . 6
 36   2  jungle_lian_02         1 . . . . 6
 37   2  jungle_lian_03         1 . . . . 6
 38   2  jungle_lian_04         1 . . . . 6
 39   2  jungle_lian_tree_01    1 2 3 4 . 6 . 8
 40   2  jungle_lian_tree_02    1 2 3 4 . 6 . 8
```

### 082_flora_03

Name: 082 Flora 03: jungle_lian_tree_03 .. pacific_banana_new_04
Rows 37, placed objects 97, column pitch 410 units (20.5 m), 18 columns per line, 2 strips.

```
row  st  entity                      cells
  1   1  jungle_lian_tree_03         1 2 3 4 . 6 . 8
  2   1  jungle_new_01               1 . . . . 6
  3   1  jungle_new_02               1 . . . . 6
  4   1  jungle_new_03               1 . . . . 6
  5   1  jungle_new_04               1 . . . . 6
  6   1  jungle_new_05               1 . . . . 6
  7   1  jungle_new_06               1 . . . . 6
  8   1  jungle_new_07               1 . . . . 6
  9   1  jungle_new_08               1 . . . . 6
 10   1  jungle_new_09               1 . . . . 6
 11   1  jungle_new_10               1 . . . . 6
 12   1  jungle_new_11               1 . . . . 6
 13   1  jungle_new_12               1 . . . . 6
 14   1  jungle_new_13               1 . . . . 6
 15   1  jungle_new_14               1 . . . . 6
 16   1  jungle_new_15               1 . . . . 6
 17   1  jungle_new_16               1 . . . . 6
 18   1  jungle_new_18               1 . . . . 6
 19   2  jungle_new_19               1 . . . . 6
 20   2  jungle_new_20               1 . . . . 6
 21   2  jungle_root_land_01         1
 22   2  jungle_root_land_02         1
 23   2  jungle_root_land_03         1
 24   2  liana                       1 2 . . . 6 . 8
 25   2  mangra_new_01               1 2 3 4 . 6 . 8
 26   2  mangra_new_02               1 2 3 4 . 6 . 8
 27   2  mangra_new_03               1 2 3 4 . 6 . 8
 28   2  new_fir2                    1 2 . . . 6 . 8
 29   2  new_poplar1                 1 2 . . . 6 . 8
 30   2  new_tree1_big               1 2 . . . 6 . 8
 31   2  new_tree33                  1 2 . . . 6 . 8
 32   2  pacific_banana_bush_new_01  1 . . . . 6
 33   2  pacific_banana_bush_new_02  1 . . . . 6
 34   2  pacific_banana_new_01       1 . . . . 6
 35   2  pacific_banana_new_02       1 . . . . 6
 36   2  pacific_banana_new_03       1 . . . . 6
 37   2  pacific_banana_new_04       1 . . . . 6
```

### 083_flora_04

Name: 083 Flora 04: pacific_grass_new_01 .. palm_jungle_new_004
Rows 18, placed objects 46, column pitch 468.1 units (23.4 m), 16 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  pacific_grass_new_01    1 . . . . 6
  2   1  pacific_grass_new_02    1 . . . . 6
  3   1  pacific_grass_new_02_h  1 . . . . 6
  4   1  pacific_grass_new_03    1 . . . . 6
  5   1  pacific_grass_new_03_a  1 . . . . 6
  6   1  pacific_palm_new_01     1 . . . . 6
  7   1  pacific_palm_new_02     1 . . . . 6
  8   1  pacific_palm_new_03     1 . . . . 6
  9   1  pacific_palm_new_04     1 . . . . 6
 10   1  palm1                   1 2 . . . 6 . 8
 11   1  palm3                   1 2 . . . 6 . 8
 12   1  palm4                   1 2 . . . 6 . 8
 13   1  palm_chamaerops         1 2 . . . 6 . 8
 14   1  palm_cocoa              1 2 . . . 6 . 8
 15   1  palm_jungle_new_001     1 . . . . 6
 16   1  palm_jungle_new_002     1 . . . . 6
 17   1  palm_jungle_new_003     1 . . . . 6
 18   1  palm_jungle_new_004     1 . . . . 6
```

### 084_flora_05

Name: 084 Flora 05: palm_new_001 .. tsuga_new_02
Rows 39, placed objects 120, column pitch 410 units (20.5 m), 18 columns per line, 2 strips.

```
row  st  entity              cells
  1   1  palm_new_001        1 . . . . 6
  2   1  palm_new_001_burn   1 . . . . 6
  3   1  palm_new_002        1 . . . . 6
  4   1  palm_new_002_burn   1 . . . . 6
  5   1  palm_new_003        1 . . . . 6
  6   1  palm_new_004        1 . . . . 6
  7   1  palm_new_005        1 . . . . 6
  8   1  palm_new_005_burn   1 . . . . 6
  9   1  palm_new_006        1 . . . . 6
 10   1  palm_new_007        1 . . . . 6
 11   1  palm_new_branch     1 . . . . 6
 12   1  pine                1 2 . . . 6 . 8
 13   1  pine_new_01         1 . . . . 6
 14   1  pine_new_02         1 . . . . 6
 15   1  pine_new_03         1 . . . . 6
 16   1  pine_new_04         1 . . . . 6
 17   1  pine_new_05         1 . . . . 6
 18   1  pine_new_06         1 . . . . 6
 19   2  pine_new_07         1 . . . . 6
 20   2  pine_new_branch_01  1 . . . . 6
 21   2  pine_new_branch_02  1 . . . . 6
 22   2  pine_tree_1         1 2 . . . 6 . 8
 23   2  pumpkin             1 2 . . . 6 . 8
 24   2  reed_bush           1 2 . . . 6 . 8
 25   2  rice                1 2 3 4 . 6 . 8
 26   2  rice_1              1 2 3 4 . 6 . 8
 27   2  sacsaul             1 2 . . . 6 . 8
 28   2  slon_trava_1        1 2 3 4 . 6 . 8
 29   2  slon_trava_2        1 2 3 4 . 6 . 8
 30   2  sugar_001           1 . . . . 6
 31   2  sugar_002           1 . . . . 6
 32   2  thuya_tree_01       1 2 . . . 6 . 8
 33   2  thuya_tree_02       1 2 . . . 6 . 8
 34   2  tree_attach         1 2 . . . 6 . 8
 35   2  tree_broken1        1 . . . . 6
 36   2  tree_broken1_jap    1 . . . . 6
 37   2  tree_oak            1 2 . . . 6 . 8
 38   2  tsuga_new_01        1 2 3 4 . 6 . 8
 39   2  tsuga_new_02        1 2 3 4 . 6 . 8
```

### 085_flora_06

Name: 085 Flora 06: tsuga_new_03 .. tsuga_new_04
Rows 2, placed objects 12, column pitch 410 units (20.5 m), 18 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  tsuga_new_03  1 2 3 4 . 6 . 8
  2   1  tsuga_new_04  1 2 3 4 . 6 . 8
```

### 086_human_01

Name: 086 Soldiers 01: _tank_com_ger .. eng_medic
Rows 50, placed objects 198, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  _tank_com_ger    1 2 . . 5
  2   1  bul-alp-mgun     1 2 . . 5
  3   1  bul-alp-rfl      1 2 . . 5
  4   1  bul-alp-smg      1 2 . . 5
  5   1  bul-ber-mgun     1 2 . . 5
  6   1  bul-ber-rfl      1 2 . . 5
  7   1  bul-ber-smg      1 2 . . 5
  8   1  bul-elite-rfl    1 2 . . 5
  9   1  bul-elite-smg    1 2 . . 5
 10   1  bul-inf-mgun     1 2 . . 5
 11   1  bul-inf-rfl      1 2 . . 5
 12   1  bul-inf-smg      1 2 . . 5
 13   1  bul-officer      1 2 . . 5
 14   1  bul-tankcom      1 2 . . 5
 15   1  bul-tankman      1 2 . . 5
 16   1  eng-can-cpl      1 2 3 4 5
 17   1  eng-can-lcpl     1 2 3 4 5
 18   1  eng-can-pvt      1 2 3 4 5
 19   1  eng-can-sgt      1 2 3 4 5
 20   1  eng-commando     1 2 3 4 5
 21   1  eng-elite        1 2 . . 5
 22   1  eng-engineer     1 2 3 4 5
 23   1  eng-hg-cpl       1 2 3 4 5
 24   1  eng-hg-lcpl      1 2 3 4 5
 25   1  eng-hg-pvt       1 2 3 4 5
 26   1  eng-hg-sgt       1 2 3 4 5
 27   1  eng-inf-cpl      1 2 3 4 5
 28   1  eng-inf-lcpl     1 2 3 4 5
 29   1  eng-inf-pvt      1 2 3 4 5
 30   1  eng-inf-sgt      1 2 3 4 5
 31   1  eng-medic        1 2 3 4 5
 32   1  eng-officer      1 2 3 4 5
 33   1  eng-para-nco     1 2 3 4 5
 34   1  eng-para-pvt     1 2 3 4 5
 35   1  eng-scot-cpl     1 2 3 4 5
 36   1  eng-scot-lcpl    1 2 3 4 5
 37   1  eng-scot-pvt     1 2 3 4 5
 38   1  eng-scot-sgt     1 2 3 4 5
 39   1  eng-scout-cpl    1 2 . . 5
 40   1  eng-scout-lcpl   1 2 . . 5
 41   1  eng-scout-pvt    1 2 . . 5
 42   1  eng-scout-sgt    1 2 . . 5
 43   1  eng-smg          1 2 . . 5
 44   1  eng-soldier      1 2 . . 5
 45   1  eng-soldier-afr  1 2 . . 5
 46   1  eng-tankcom      1 2 3 4 5
 47   1  eng-tankman      1 2 3 4 5
 48   1  eng_com          1 2 . . 5
 49   1  eng_crew_hp      1 2 . . 5
 50   1  eng_medic        1 2 . . 5
```

### 087_human_02

Name: 087 Soldiers 02: eng_mgun .. ger-cav-stg44-ober
Rows 50, placed objects 198, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  eng_mgun              1 2 . . 5
  2   1  eng_sniper            1 2 . . 5
  3   1  eng_t2                1 2 . . 5
  4   1  eng_t3                1 2 . . 5
  5   1  eng_t4                1 2 . . 5
  6   1  eng_tankman_afr       1 2 . . 5
  7   1  est-soldier           1 2 3 4 5
  8   1  fin-arty              1 2 3 4 5
  9   1  fin-camo2-inf         1 2 . . 5
 10   1  fin-camo2-officer     1 2 . . 5
 11   1  fin-camo2-rfl         1 2 . . 5
 12   1  fin-camo2-svt         1 2 . . 5
 13   1  fin-camouflage        1 2 3 4 5
 14   1  fin-capral            1 2 3 4 5
 15   1  fin-cav               1 2 . . 5
 16   1  fin-cav-rfl           1 2 . . 5
 17   1  fin-cav-svt           1 2 . . 5
 18   1  fin-com               1 2 3 4 5
 19   1  fin-inf               1 2 . . 5
 20   1  fin-inf-officer       1 2 . . 5
 21   1  fin-inf-rfl           1 2 . . 5
 22   1  fin-inf-svt           1 2 . . 5
 23   1  fin-jag               1 2 . . 5
 24   1  fin-jag-rfl           1 2 . . 5
 25   1  fin-jag-svt           1 2 . . 5
 26   1  fin-junior_kersantti  1 2 3 4 5
 27   1  fin-mgun              1 2 3 4 5
 28   1  fin-officer           1 2 3 4 5
 29   1  fin-serjant           1 2 3 4 5
 30   1  fin-soldier           1 2 3 4 5
 31   1  fin-soldier2          1 2 3 4 5
 32   1  fin-sum-inf           1 2 . . 5
 33   1  fin-sum-inf-officer   1 2 . . 5
 34   1  fin-sum-inf-rfl       1 2 . . 5
 35   1  fin-sum-inf-svt       1 2 . . 5
 36   1  fin-suojeluskunta     1 2 3 4 5
 37   1  fin-tankcom           1 2 . . 5
 38   1  fin-tankman           1 2 . . 5
 39   1  fin_tankman           1 2 3 4 5
 40   1  ger-arty-gunleader    1 2 3 4 5
 41   1  ger-arty-rfl          1 2 3 4 5
 42   1  ger-cav-g43           1 2 3 4 5
 43   1  ger-cav-g43-ober      1 2 3 4 5
 44   1  ger-cav-mgun          1 2 3 4 5
 45   1  ger-cav-rfl           1 2 3 4 5
 46   1  ger-cav-rfl-ober      1 2 3 4 5
 47   1  ger-cav-smg           1 2 3 4 5
 48   1  ger-cav-smg-ober      1 2 3 4 5
 49   1  ger-cav-stg44         1 2 3 4 5
 50   1  ger-cav-stg44-ober    1 2 3 4 5
```

### 088_human_03

Name: 088 Soldiers 03: ger-cav2-g43 .. ger-gd2nco-g43
Rows 40, placed objects 196, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  ger-cav2-g43         1 2 3 4 5
  2   1  ger-cav2-g43-ober    1 2 3 4 5
  3   1  ger-cav2-mgun        1 2 3 4 5
  4   1  ger-cav2-rfl         1 2 3 4 5
  5   1  ger-cav2-rfl-ober    1 2 3 4 5
  6   1  ger-cav2-smg         1 2 3 4 5
  7   1  ger-cav2-smg-ober    1 2 3 4 5
  8   1  ger-cav2-stg44       1 2 3 4 5
  9   1  ger-cav2-stg44-ober  1 2 3 4 5
 10   1  ger-cav2nco-g43      1 2 3 4 5
 11   1  ger-cav2nco-rfl      1 2 3 4 5
 12   1  ger-cav2nco-smg      1 2 3 4 5
 13   1  ger-cav2nco-sq       1 2 3 4 5
 14   1  ger-cav2nco-stg44    1 2 3 4 5
 15   1  ger-cavnco-g43       1 2 3 4 5
 16   1  ger-cavnco-rfl       1 2 3 4 5
 17   1  ger-cavnco-smg       1 2 3 4 5
 18   1  ger-cavnco-sq        1 2 3 4 5
 19   1  ger-cavnco-stg44     1 2 3 4 5
 20   1  ger-elite-ss         1 2 . . 5
 21   1  ger-elite-ss1        1 2 . . 5
 22   1  ger-gd-g43           1 2 3 4 5
 23   1  ger-gd-g43-obgf      1 2 3 4 5
 24   1  ger-gd-mgun          1 2 3 4 5
 25   1  ger-gd-rfl           1 2 3 4 5
 26   1  ger-gd-rfl-obgf      1 2 3 4 5
 27   1  ger-gd-smg           1 2 3 4 5
 28   1  ger-gd-smg-obgf      1 2 3 4 5
 29   1  ger-gd-stg44         1 2 3 4 5
 30   1  ger-gd-stg44-obgf    1 2 3 4 5
 31   1  ger-gd2-g43          1 2 3 4 5
 32   1  ger-gd2-g43-obgf     1 2 3 4 5
 33   1  ger-gd2-mgun         1 2 3 4 5
 34   1  ger-gd2-rfl          1 2 3 4 5
 35   1  ger-gd2-rfl-obgf     1 2 3 4 5
 36   1  ger-gd2-smg          1 2 3 4 5
 37   1  ger-gd2-smg-obgf     1 2 3 4 5
 38   1  ger-gd2-stg44        1 2 3 4 5
 39   1  ger-gd2-stg44-obgf   1 2 3 4 5
 40   1  ger-gd2nco-g43       1 2 3 4 5
```

### 089_human_04

Name: 089 Soldiers 04: ger-gd2nco-rfl .. ger-reg2-g43
Rows 41, placed objects 197, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  ger-gd2nco-rfl          1 2 3 4 5
  2   1  ger-gd2nco-smg          1 2 3 4 5
  3   1  ger-gd2nco-squadleader  1 2 3 4 5
  4   1  ger-gd2nco-stg44        1 2 3 4 5
  5   1  ger-gdnco-g43           1 2 3 4 5
  6   1  ger-gdnco-rfl           1 2 3 4 5
  7   1  ger-gdnco-smg           1 2 3 4 5
  8   1  ger-gdnco-squadleader   1 2 3 4 5
  9   1  ger-gdnco-stg44         1 2 3 4 5
 10   1  ger-geb-mgun            1 2 3 4 5
 11   1  ger-geb-rfl             1 2 3 4 5
 12   1  ger-geb-smg             1 2 3 4 5
 13   1  ger-gebirgsjager        1 2 . . 5
 14   1  ger-log-rfl             1 2 3 4 5
 15   1  ger-log-smg             1 2 3 4 5
 16   1  ger-medic               1 2 3 4 5
 17   1  ger-mgun                1 2 . . 5
 18   1  ger-obergefreiter       1 2 . . 5
 19   1  ger-officer             1 2 3 4 5
 20   1  ger-para-fg             1 2 3 4 5
 21   1  ger-para-g43            1 2 3 4 5
 22   1  ger-para-medic          1 2 3 4 5
 23   1  ger-para-mgun           1 2 3 4 5
 24   1  ger-para-officer        1 2 3 4 5
 25   1  ger-para-rfl            1 2 3 4 5
 26   1  ger-para-sl             1 2 3 4 5
 27   1  ger-para-smg            1 2 3 4 5
 28   1  ger-para-stg            1 2 3 4 5
 29   1  ger-pzgren              1 2 . . 5
 30   1  ger-reg-g43             1 2 3 4 5
 31   1  ger-reg-g43-ober        1 2 3 4 5
 32   1  ger-reg-medic           1 2 3 4 5
 33   1  ger-reg-mgun            1 2 3 4 5
 34   1  ger-reg-pioneer         1 2 3 4 5
 35   1  ger-reg-rfl             1 2 3 4 5
 36   1  ger-reg-rfl-ober        1 2 3 4 5
 37   1  ger-reg-smg             1 2 3 4 5
 38   1  ger-reg-smg-ober        1 2 3 4 5
 39   1  ger-reg-stg44           1 2 3 4 5
 40   1  ger-reg-stg44-ober      1 2 3 4 5
 41   1  ger-reg2-g43            1 2 3 4 5
```

### 090_human_05

Name: 090 Soldiers 05: ger-reg2-g43-ober .. ger-smock2-stg44
Rows 42, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                   cells
  1   1  ger-reg2-g43-ober        1 2 3 4 5
  2   1  ger-reg2-mgun            1 2 3 4 5
  3   1  ger-reg2-rfl             1 2 3 4 5
  4   1  ger-reg2-rfl-ober        1 2 3 4 5
  5   1  ger-reg2-smg             1 2 3 4 5
  6   1  ger-reg2-smg-ober        1 2 3 4 5
  7   1  ger-reg2-stg44           1 2 3 4 5
  8   1  ger-reg2-stg44-ober      1 2 3 4 5
  9   1  ger-reg2nco-g43          1 2 3 4 5
 10   1  ger-reg2nco-rfl          1 2 3 4 5
 11   1  ger-reg2nco-smg          1 2 3 4 5
 12   1  ger-reg2nco-squadleader  1 2 3 4 5
 13   1  ger-reg2nco-stg44        1 2 3 4 5
 14   1  ger-regnco-g43           1 2 3 4 5
 15   1  ger-regnco-rfl           1 2 3 4 5
 16   1  ger-regnco-smg           1 2 3 4 5
 17   1  ger-regnco-squadleader   1 2 3 4 5
 18   1  ger-regnco-stg44         1 2 3 4 5
 19   1  ger-rifleman             1 2 . . 5
 20   1  ger-rifleman-ss          1 2 . . 5
 21   1  ger-rifleman-ss1         1 2 . . 5
 22   1  ger-rifleman-win         1 2 . . 5
 23   1  ger-rifleman3            1 2 . . 5
 24   1  ger-smock-g43            1 2 3 4 5
 25   1  ger-smock-g43-nco        1 2 3 4 5
 26   1  ger-smock-mgun           1 2 3 4 5
 27   1  ger-smock-rfl            1 2 3 4 5
 28   1  ger-smock-rfl-nco        1 2 3 4 5
 29   1  ger-smock-smg            1 2 3 4 5
 30   1  ger-smock-smg-nco        1 2 3 4 5
 31   1  ger-smock-sq-nco         1 2 3 4 5
 32   1  ger-smock-stg44          1 2 3 4 5
 33   1  ger-smock-stg44-nco      1 2 3 4 5
 34   1  ger-smock2-g43           1 2 3 4 5
 35   1  ger-smock2-g43-nco       1 2 3 4 5
 36   1  ger-smock2-mgun          1 2 3 4 5
 37   1  ger-smock2-rfl           1 2 3 4 5
 38   1  ger-smock2-rfl-nco       1 2 3 4 5
 39   1  ger-smock2-smg           1 2 3 4 5
 40   1  ger-smock2-smg-nco       1 2 3 4 5
 41   1  ger-smock2-sq-nco        1 2 3 4 5
 42   1  ger-smock2-stg44         1 2 3 4 5
```

### 091_human_06

Name: 091 Soldiers 06: ger-smock2-stg44-nco .. ger-volkg2nco-smg
Rows 42, placed objects 196, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  ger-smock2-stg44-nco      1 2 3 4 5
  2   1  ger-smock2mix-g43         1 2 3 4 5
  3   1  ger-smock2mix-g43-nco     1 2 3 4 5
  4   1  ger-smock2mix-mgun        1 2 3 4 5
  5   1  ger-smock2mix-rfl         1 2 3 4 5
  6   1  ger-smock2mix-rfl-nco     1 2 3 4 5
  7   1  ger-smock2mix-smg         1 2 3 4 5
  8   1  ger-smock2mix-smg-nco     1 2 3 4 5
  9   1  ger-smock2mix-sq-nco      1 2 3 4 5
 10   1  ger-smock2mix-stg44       1 2 3 4 5
 11   1  ger-smock2mix-stg44-nco   1 2 3 4 5
 12   1  ger-smock2sump-stg44      1 2 3 4 5
 13   1  ger-smock2sump-stg44-nco  1 2 3 4 5
 14   1  ger-ss-oberschutze        1 2 . . 5
 15   1  ger-ss-rottenfuhrer       1 2 . . 5
 16   1  ger-ss-schutze            1 2 . . 5
 17   1  ger-ss-sturmmann          1 2 . . 5
 18   1  ger-ss-unterscharfuhrer   1 2 . . 5
 19   1  ger-straf-rfl             1 2 3 4 5
 20   1  ger-sturm                 1 2 . . 5
 21   1  ger-unteroffizer          1 2 . . 5
 22   1  ger-volkg-g43             1 2 3 4 5
 23   1  ger-volkg-g43-ober        1 2 3 4 5
 24   1  ger-volkg-mgun            1 2 3 4 5
 25   1  ger-volkg-rfl             1 2 3 4 5
 26   1  ger-volkg-rfl-ober        1 2 3 4 5
 27   1  ger-volkg-smg             1 2 3 4 5
 28   1  ger-volkg-smg-ober        1 2 3 4 5
 29   1  ger-volkg-stg44           1 2 3 4 5
 30   1  ger-volkg-stg44-ober      1 2 3 4 5
 31   1  ger-volkg2-g43            1 2 3 4 5
 32   1  ger-volkg2-g43-ober       1 2 3 4 5
 33   1  ger-volkg2-mgun           1 2 3 4 5
 34   1  ger-volkg2-rfl            1 2 3 4 5
 35   1  ger-volkg2-rfl-ober       1 2 3 4 5
 36   1  ger-volkg2-smg            1 2 3 4 5
 37   1  ger-volkg2-smg-ober       1 2 3 4 5
 38   1  ger-volkg2-stg44          1 2 3 4 5
 39   1  ger-volkg2-stg44-ober     1 2 3 4 5
 40   1  ger-volkg2nco-g43         1 2 3 4 5
 41   1  ger-volkg2nco-rfl         1 2 3 4 5
 42   1  ger-volkg2nco-smg         1 2 3 4 5
```

### 092_human_07

Name: 092 Soldiers 07: ger-volkg2nco-squadleader .. ita-inf-smg
Rows 54, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  ger-volkg2nco-squadleader  1 2 3 4 5
  2   1  ger-volkg2nco-stg44        1 2 3 4 5
  3   1  ger-volkgnco-g43           1 2 3 4 5
  4   1  ger-volkgnco-rfl           1 2 3 4 5
  5   1  ger-volkgnco-smg           1 2 3 4 5
  6   1  ger-volkgnco-squadleader   1 2 3 4 5
  7   1  ger-volkgnco-stg44         1 2 3 4 5
  8   1  ger-volksgren              1 2 . . 5
  9   1  ger-volkssturm             1 2 . . 5
 10   1  ger-wint                   1 2 . . 5
 11   1  ger-zelt-mgun              1 2 3 4 5
 12   1  ger-zelt-rfl               1 2 3 4 5
 13   1  ger-zelt-smg               1 2 3 4 5
 14   1  ger-zelt-ss-mgun           1 2 3 4 5
 15   1  ger-zelt-ss-rfl            1 2 3 4 5
 16   1  ger-zelt-ss-smg            1 2 3 4 5
 17   1  ger_com                    1 2 . . 5
 18   1  ger_medic                  1 2 . . 5
 19   1  ger_mgun                   1 2 . . 5
 20   1  ger_officer                1 2 . . 5
 21   1  ger_sniper                 1 2 . . 5
 22   1  ger_ss_elite_tankcom       1 2 3 4 5
 23   1  ger_ss_hp3                 1 2 . . 5
 24   1  ger_ss_tankcom             1 2 3 4 5
 25   1  ger_ss_tankman             1 2 3 4 5
 26   1  ger_t1                     1 2 . . 5
 27   1  ger_t2                     1 2 . . 5
 28   1  ger_t3                     1 2 . . 5
 29   1  ger_t4                     1 2 . . 5
 30   1  ger_tankman1               1 2 . . 5
 31   1  ger_waffensseichfall       1 2 3 4 5
 32   1  gerssoak                   1 2 3 4 5
 33   1  gerssplantane              1 2 3 4 5
 34   1  human                      1 2 . . 5
 35   1  hun-elite-mgun             1 2 . . 5
 36   1  hun-elite-rfl              1 2 . . 5
 37   1  hun-elite-smg              1 2 . . 5
 38   1  hun_elite2                 1 2 . . 5
 39   1  hun_officer                1 2 . . 5
 40   1  hun_rifle                  1 2 . . 5
 41   1  hun_soldier                1 2 . . 5
 42   1  hun_soldier2               1 2 . . 5
 43   1  hun_tankman                1 2 . . 5
 44   1  hun_tankman2               1 2 . . 5
 45   1  hun_vehicle_supporter      1 2 . . 5
 46   1  ita-alp-mgun               1 2 . . 5
 47   1  ita-alp-rfl                1 2 . . 5
 48   1  ita-alp-smg                1 2 . . 5
 49   1  ita-ber-mgun               1 2 . . 5
 50   1  ita-ber-rfl                1 2 . . 5
 51   1  ita-ber-smg                1 2 . . 5
 52   1  ita-inf-mgun               1 2 . . 5
 53   1  ita-inf-rfl                1 2 . . 5
 54   1  ita-inf-smg                1 2 . . 5
```

### 093_human_08

Name: 093 Soldiers 08: ita-mas-mgun .. jap_army_rifle2
Rows 46, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  ita-mas-mgun            1 2 . . 5
  2   1  ita-mas-rfl             1 2 . . 5
  3   1  ita-mas-smg             1 2 . . 5
  4   1  ita-officer             1 2 . . 5
  5   1  ita-para-rfl            1 2 . . 5
  6   1  ita-para-smg            1 2 . . 5
  7   1  ita-re-mvsn-medic       1 2 . . 5
  8   1  ita-re-mvsn-mgun        1 2 . . 5
  9   1  ita-re-mvsn-officer     1 2 . . 5
 10   1  ita-re-mvsn-rfl         1 2 . . 5
 11   1  ita-re-mvsn-rfl2        1 2 . . 5
 12   1  ita-re-mvsn-smg         1 2 . . 5
 13   1  ita-tankcom             1 2 . . 5
 14   1  ita-tankman             1 2 . . 5
 15   1  ita_sailor              1 2 3 4 5
 16   1  jap_army_battlemedic    1 2 3 4 5
 17   1  jap_army_ce             1 2 3 4 5
 18   1  jap_army_driver         1 2 3 4 5
 19   1  jap_army_engineer       1 2 3 4 5
 20   1  jap_army_engineer2      1 2 3 4 5
 21   1  jap_army_engineer3      1 2 3 4 5
 22   1  jap_army_fieldofficer1  1 2 3 4 5
 23   1  jap_army_fieldofficer2  1 2 3 4 5
 24   1  jap_army_flamethrower   1 2 3 4 5
 25   1  jap_army_gilly          1 2 3 4 5
 26   1  jap_army_giretu         1 2 3 4 5
 27   1  jap_army_highofficer    1 2 3 4 5
 28   1  jap_army_ig_lmg         1 2 3 4 5
 29   1  jap_army_ig_rifle1      1 2 3 4 5
 30   1  jap_army_ig_rifle2      1 2 3 4 5
 31   1  jap_army_kamikaze       1 2 3 4 5
 32   1  jap_army_lightinfantry  1 2 3 4 5
 33   1  jap_army_lmg1           1 2 3 4 5
 34   1  jap_army_lmg2           1 2 3 4 5
 35   1  jap_army_mc             1 2 3 4 5
 36   1  jap_army_medic          1 2 3 4 5
 37   1  jap_army_messenger      1 2 3 4 5
 38   1  jap_army_mp1            1 2 3 4 5
 39   1  jap_army_mp2            1 2 3 4 5
 40   1  jap_army_nco            1 2 3 4 5
 41   1  jap_army_officer        1 2 3 4 5
 42   1  jap_army_officer2       1 2 3 4 5
 43   1  jap_army_officer3       1 2 3 4 5
 44   1  jap_army_paratrooper    1 2 . . 5
 45   1  jap_army_rifle          1 2 3 4 5
 46   1  jap_army_rifle2         1 2 3 4 5
```

### 094_human_09

Name: 094 Soldiers 09: jap_army_scout .. rus-sco-late
Rows 44, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  jap_army_scout          1 2 3 4 5
  2   1  jap_army_sf1            1 2 3 4 5
  3   1  jap_army_sf2            1 2 3 4 5
  4   1  jap_army_shipcrew       1 2 . . 5
  5   1  jap_army_smg1           1 2 3 4 5
  6   1  jap_army_smg2           1 2 3 4 5
  7   1  jap_army_squadleader    1 2 3 4 5
  8   1  jap_army_squadleader2   1 2 3 4 5
  9   1  jap_army_sturmovik      1 2 3 4 5
 10   1  jap_army_sturmovik2     1 2 3 4 5
 11   1  jap_army_tankman        1 2 3 4 5
 12   1  jap_army_tankman2       1 2 3 4 5
 13   1  jap_armyts_gear         1 2 3 4 5
 14   1  jap_armyts_gear2        1 2 3 4 5
 15   1  jap_armyts_gear_1       1 2 3 4 5
 16   1  jap_cea_rifle1          1 2 3 4 5
 17   1  jap_kg_rifle1           1 2 3 4 5
 18   1  jap_medic               1 2 . . 5
 19   1  jap_pilot_gear          1 2 . . 5
 20   1  jap_t2                  1 2 . . 5
 21   1  jap_t3                  1 2 . . 5
 22   1  jap_t4                  1 2 . . 5
 23   1  lw_fallschirmjager      1 2 3 4 5
 24   1  rom-inf-rec             1 2 3 4 5
 25   1  rom-rifleman            1 2 3 4 5
 26   1  rom-smg                 1 2 3 4 5
 27   1  rom-tankman             1 2 3 4 5
 28   1  roybuck                 1 2 . . 5
 29   1  rus-coat-mgun           1 2 3 4 5
 30   1  rus-coat-officer        1 2 3 4 5
 31   1  rus-coat-rfl            1 2 3 4 5
 32   1  rus-coat-smg            1 2 3 4 5
 33   1  rus-coat-smg2           1 2 3 4 5
 34   1  rus-coat-svt            1 2 3 4 5
 35   1  rus-com                 1 2 . . 5
 36   1  rus-early-officer_nkvd  1 2 3 4 5
 37   1  rus-mar2-mgun           1 2 3 4 5
 38   1  rus-mar2-rfl            1 2 3 4 5
 39   1  rus-mar2-smg            1 2 3 4 5
 40   1  rus-medic               1 2 . . 5
 41   1  rus-mgunner_w           1 2 . . 5
 42   1  rus-partisan1           1 2 3 4 5
 43   1  rus-partisan2           1 2 3 4 5
 44   1  rus-sco-late            1 2 3 4 5
```

### 095_human_10

Name: 095 Soldiers 10: rus-sco-late-mgun .. us_t2
Rows 50, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  rus-sco-late-mgun          1 2 3 4 5
  2   1  rus-sco-late-officer       1 2 3 4 5
  3   1  rus-sco-late-rfl           1 2 3 4 5
  4   1  rus-sco-late-smg           1 2 3 4 5
  5   1  rus-sco-late-smg2          1 2 3 4 5
  6   1  rus-sco-late-svt           1 2 3 4 5
  7   1  rus-smg                    1 2 . . 5
  8   1  rus-smguner                1 2 . . 5
  9   1  rus-smgunner_w             1 2 . . 5
 10   1  rus_com                    1 2 . . 5
 11   1  rus_medic                  1 2 . . 5
 12   1  rus_mgun                   1 2 . . 5
 13   1  rus_sailor_hp              1 2 . . 5
 14   1  rus_sniper                 1 2 . . 5
 15   1  rus_t2                     1 2 . . 5
 16   1  rus_t3                     1 2 . . 5
 17   1  rus_t4                     1 2 . . 5
 18   1  rus_tankcom                1 2 . . 5
 19   1  rus_tankman_hp             1 2 . . 5
 20   1  snlf_battlemedic_gear      1 2 3 4 5
 21   1  snlf_driver                1 2 3 4 5
 22   1  snlf_engineer              1 2 3 4 5
 23   1  snlf_gilly                 1 2 3 4 5
 24   1  snlf_lmg_gear              1 2 3 4 5
 25   1  snlf_mc_gear               1 2 3 4 5
 26   1  snlf_medic_gear            1 2 3 4 5
 27   1  snlf_mg_gear               1 2 3 4 5
 28   1  snlf_mg_gear2              1 2 3 4 5
 29   1  snlf_nco_gear              1 2 3 4 5
 30   1  snlf_officer cool-biz      1 2 3 4 5
 31   1  snlf_officer_gear          1 2 3 4 5
 32   1  snlf_rifle_gear            1 2 3 4 5
 33   1  snlf_rifle_gear2           1 2 3 4 5
 34   1  snlf_rifle_gear_el1        1 2 3 4 5
 35   1  snlf_rifle_gear_shanghai1  1 2 3 4 5
 36   1  snlf_squadleader_gear      1 2 3 4 5
 37   1  snlf_tankman               1 2 3 4 5
 38   1  snlf_ts_matagi             1 2 3 4 5
 39   1  us-desant                  1 2 . . 5
 40   1  us_bazooker                1 2 . . 5
 41   1  us_com                     1 2 . . 5
 42   1  us_flamer_hp               1 2 . . 5
 43   1  us_marine                  1 2 . . 5
 44   1  us_medic                   1 2 . . 5
 45   1  us_paramarine              1 2 . . 5
 46   1  us_ranger1_hp              1 2 . . 5
 47   1  us_ranger_hp               1 2 . . 5
 48   1  us_sniper                  1 2 . . 5
 49   1  us_t1                      1 2 . . 5
 50   1  us_t2                      1 2 . . 5
```

### 096_human_11

Name: 096 Soldiers 11: us_t3 .. usa-soldier-cpl
Rows 47, placed objects 199, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                   cells
  1   1  us_t3                    1 2 . . 5
  2   1  us_t4                    1 2 . . 5
  3   1  us_tankman_hp            1 2 . . 5
  4   1  usa-101st-bar            1 2 3 4 5
  5   1  usa-101st-carbine        1 2 3 4 5
  6   1  usa-101st-medic          1 2 3 4 5
  7   1  usa-101st-officer        1 2 3 4 5
  8   1  usa-101st-rfl            1 2 3 4 5
  9   1  usa-101st-rfl-sgt        1 2 3 4 5
 10   1  usa-101st-smg            1 2 3 4 5
 11   1  usa-101st-smg-ssgt       1 2 3 4 5
 12   1  usa-82nd-bar             1 2 3 4 5
 13   1  usa-82nd-carbine         1 2 3 4 5
 14   1  usa-82nd-medic           1 2 3 4 5
 15   1  usa-82nd-officer         1 2 3 4 5
 16   1  usa-82nd-rfl             1 2 3 4 5
 17   1  usa-82nd-rfl-sgt         1 2 3 4 5
 18   1  usa-82nd-smg             1 2 3 4 5
 19   1  usa-82nd-smg-ssgt        1 2 3 4 5
 20   1  usa-air-cpl              1 2 . . 5
 21   1  usa-air-pvt              1 2 . . 5
 22   1  usa-air-sgt              1 2 . . 5
 23   1  usa-camo-bar             1 2 3 4 5
 24   1  usa-camo-carbine         1 2 3 4 5
 25   1  usa-camo-mgun            1 2 3 4 5
 26   1  usa-camo-officer         1 2 3 4 5
 27   1  usa-camo-rfl             1 2 3 4 5
 28   1  usa-camo-smg             1 2 3 4 5
 29   1  usa-devil-cpl            1 2 . . 5
 30   1  usa-devil-pvt            1 2 . . 5
 31   1  usa-devil-sgt            1 2 . . 5
 32   1  usa-marine-cpl           1 2 . . 5
 33   1  usa-marine-pvt           1 2 . . 5
 34   1  usa-marine-sgt           1 2 . . 5
 35   1  usa-medic                1 2 3 4 5
 36   1  usa-mgun                 1 2 . . 5
 37   1  usa-paramarine-cpl       1 2 . . 5
 38   1  usa-paramarine-pvt       1 2 . . 5
 39   1  usa-paramarine-sgt       1 2 . . 5
 40   1  usa-ranger-bar           1 2 3 4 5
 41   1  usa-ranger-carbine       1 2 3 4 5
 42   1  usa-ranger-carbine-ssgt  1 2 3 4 5
 43   1  usa-ranger-rfl           1 2 3 4 5
 44   1  usa-ranger-rfl-sgt       1 2 3 4 5
 45   1  usa-ranger-smg           1 2 3 4 5
 46   1  usa-sgt                  1 2 . . 5
 47   1  usa-soldier-cpl          1 2 . . 5
```

### 097_human_12

Name: 097 Soldiers 12: usa-soldier-sgt .. waffen-lssmocknco-g43
Rows 45, placed objects 197, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  usa-soldier-sgt           1 2 . . 5
  2   1  usa-soldier1              1 2 . . 5
  3   1  usa-soldier12             1 2 . . 5
  4   1  usa-soldier2              1 2 . . 5
  5   1  usa-tank-cpl              1 2 . . 5
  6   1  usa-tank-pvt              1 2 . . 5
  7   1  usa-tank-sgt              1 2 . . 5
  8   1  usa-tank-ssgt             1 2 . . 5
  9   1  waffen-fj-rifleman        1 2 . . 5
 10   1  waffen-fj-rifleman-rot    1 2 . . 5
 11   1  waffen-fj-smg             1 2 . . 5
 12   1  waffen-fj-smg-rot         1 2 . . 5
 13   1  waffen-fjnco-rifleman     1 2 . . 5
 14   1  waffen-fjnco-smg          1 2 . . 5
 15   1  waffen-log-rfl            1 2 3 4 5
 16   1  waffen-log-smg            1 2 3 4 5
 17   1  waffen-lss-g43            1 2 3 4 5
 18   1  waffen-lss-g43-rot        1 2 3 4 5
 19   1  waffen-lss-mgun           1 2 3 4 5
 20   1  waffen-lss-rfl            1 2 3 4 5
 21   1  waffen-lss-rfl-rot        1 2 3 4 5
 22   1  waffen-lss-smg            1 2 3 4 5
 23   1  waffen-lss-smg-rot        1 2 3 4 5
 24   1  waffen-lss-stg44          1 2 3 4 5
 25   1  waffen-lss-stg44-rot      1 2 3 4 5
 26   1  waffen-lss2-g43           1 2 3 4 5
 27   1  waffen-lss2-g43-rot       1 2 3 4 5
 28   1  waffen-lss2-mgun          1 2 3 4 5
 29   1  waffen-lss2-rfl           1 2 3 4 5
 30   1  waffen-lss2-rfl-rot       1 2 3 4 5
 31   1  waffen-lss2-smg           1 2 3 4 5
 32   1  waffen-lss2-smg-rot       1 2 3 4 5
 33   1  waffen-lss2-stg44         1 2 3 4 5
 34   1  waffen-lss2-stg44-rot     1 2 3 4 5
 35   1  waffen-lss2nco-g43        1 2 3 4 5
 36   1  waffen-lss2nco-rfl        1 2 3 4 5
 37   1  waffen-lss2nco-smg        1 2 3 4 5
 38   1  waffen-lss2nco-stg44      1 2 3 4 5
 39   1  waffen-lssmock-mgun       1 2 3 4 5
 40   1  waffen-lssmock2-mgun      1 2 3 4 5
 41   1  waffen-lssmock2nco-g43    1 2 3 4 5
 42   1  waffen-lssmock2nco-rfl    1 2 3 4 5
 43   1  waffen-lssmock2nco-smg    1 2 3 4 5
 44   1  waffen-lssmock2nco-stg44  1 2 3 4 5
 45   1  waffen-lssmocknco-g43     1 2 3 4 5
```

### 098_human_13

Name: 098 Soldiers 13: waffen-lssmocknco-rfl .. waffen-penco-smg
Rows 40, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  waffen-lssmocknco-rfl     1 2 3 4 5
  2   1  waffen-lssmocknco-smg     1 2 3 4 5
  3   1  waffen-lssmocknco-stg44   1 2 3 4 5
  4   1  waffen-lssnco-g43         1 2 3 4 5
  5   1  waffen-lssnco-rfl         1 2 3 4 5
  6   1  waffen-lssnco-smg         1 2 3 4 5
  7   1  waffen-lssnco-stg44       1 2 3 4 5
  8   1  waffen-lsssmock-g43       1 2 3 4 5
  9   1  waffen-lsssmock-rfl       1 2 3 4 5
 10   1  waffen-lsssmock-smg       1 2 3 4 5
 11   1  waffen-lsssmock-stg44     1 2 3 4 5
 12   1  waffen-lsssmock2-g43      1 2 3 4 5
 13   1  waffen-lsssmock2-rfl      1 2 3 4 5
 14   1  waffen-lsssmock2-smg      1 2 3 4 5
 15   1  waffen-lsssmock2-stg44    1 2 3 4 5
 16   1  waffen-medic              1 2 3 4 5
 17   1  waffen-officer            1 2 3 4 5
 18   1  waffen-pe-g43             1 2 3 4 5
 19   1  waffen-pe-g43-rot         1 2 3 4 5
 20   1  waffen-pe-mgun            1 2 3 4 5
 21   1  waffen-pe-rfl             1 2 3 4 5
 22   1  waffen-pe-rfl-rot         1 2 3 4 5
 23   1  waffen-pe-smg             1 2 3 4 5
 24   1  waffen-pe-smg-rot         1 2 3 4 5
 25   1  waffen-pe-smock-g43       1 2 3 4 5
 26   1  waffen-pe-smock-mgun      1 2 3 4 5
 27   1  waffen-pe-smock-rfl       1 2 3 4 5
 28   1  waffen-pe-smock-smg       1 2 3 4 5
 29   1  waffen-pe-smock-stg44     1 2 3 4 5
 30   1  waffen-pe-smock2-mgun     1 2 3 4 5
 31   1  waffen-pe-smocknco-g43    1 2 3 4 5
 32   1  waffen-pe-smocknco-rfl    1 2 3 4 5
 33   1  waffen-pe-smocknco-smg    1 2 3 4 5
 34   1  waffen-pe-smocknco-sq     1 2 3 4 5
 35   1  waffen-pe-smocknco-stg44  1 2 3 4 5
 36   1  waffen-pe-stg44           1 2 3 4 5
 37   1  waffen-pe-stg44-rot       1 2 3 4 5
 38   1  waffen-penco-g43          1 2 3 4 5
 39   1  waffen-penco-rfl          1 2 3 4 5
 40   1  waffen-penco-smg          1 2 3 4 5
```

### 099_human_14

Name: 099 Soldiers 14: waffen-penco-sq .. waffen-smock2nco-rfl
Rows 40, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                 cells
  1   1  waffen-penco-sq        1 2 3 4 5
  2   1  waffen-penco-stg44     1 2 3 4 5
  3   1  waffen-pioneer         1 2 3 4 5
  4   1  waffen-reg-g43         1 2 3 4 5
  5   1  waffen-reg-g43-rot     1 2 3 4 5
  6   1  waffen-reg-mgun        1 2 3 4 5
  7   1  waffen-reg-rfl         1 2 3 4 5
  8   1  waffen-reg-rfl-rot     1 2 3 4 5
  9   1  waffen-reg-smg         1 2 3 4 5
 10   1  waffen-reg-smg-rot     1 2 3 4 5
 11   1  waffen-reg-stg44       1 2 3 4 5
 12   1  waffen-reg-stg44-rot   1 2 3 4 5
 13   1  waffen-reg2-g43        1 2 3 4 5
 14   1  waffen-reg2-g43-rot    1 2 3 4 5
 15   1  waffen-reg2-mgun       1 2 3 4 5
 16   1  waffen-reg2-rfl        1 2 3 4 5
 17   1  waffen-reg2-rfl-rot    1 2 3 4 5
 18   1  waffen-reg2-smg        1 2 3 4 5
 19   1  waffen-reg2-smg-rot    1 2 3 4 5
 20   1  waffen-reg2-stg44      1 2 3 4 5
 21   1  waffen-reg2-stg44-rot  1 2 3 4 5
 22   1  waffen-reg2nco-g43     1 2 3 4 5
 23   1  waffen-reg2nco-rfl     1 2 3 4 5
 24   1  waffen-reg2nco-smg     1 2 3 4 5
 25   1  waffen-reg2nco-stg44   1 2 3 4 5
 26   1  waffen-regnco-g43      1 2 3 4 5
 27   1  waffen-regnco-rfl      1 2 3 4 5
 28   1  waffen-regnco-smg      1 2 3 4 5
 29   1  waffen-regnco-stg44    1 2 3 4 5
 30   1  waffen-smock-g43       1 2 3 4 5
 31   1  waffen-smock-mgun      1 2 3 4 5
 32   1  waffen-smock-rfl       1 2 3 4 5
 33   1  waffen-smock-stg44     1 2 3 4 5
 34   1  waffen-smock2-g43      1 2 3 4 5
 35   1  waffen-smock2-mgun     1 2 3 4 5
 36   1  waffen-smock2-rfl      1 2 3 4 5
 37   1  waffen-smock2-smg      1 2 3 4 5
 38   1  waffen-smock2-stg44    1 2 3 4 5
 39   1  waffen-smock2nco-g43   1 2 3 4 5
 40   1  waffen-smock2nco-rfl   1 2 3 4 5
```

### 100_human_15

Name: 100 Soldiers 15: waffen-smock2nco-smg .. waffen-tk-stg44-rot
Rows 40, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  waffen-smock2nco-smg    1 2 3 4 5
  2   1  waffen-smock2nco-stg44  1 2 3 4 5
  3   1  waffen-smocknco-g43     1 2 3 4 5
  4   1  waffen-smocknco-rfl     1 2 3 4 5
  5   1  waffen-smocknco-stg44   1 2 3 4 5
  6   1  waffen-ssvt-g43         1 2 3 4 5
  7   1  waffen-ssvt-g43-rot     1 2 3 4 5
  8   1  waffen-ssvt-mgun        1 2 3 4 5
  9   1  waffen-ssvt-rfl         1 2 3 4 5
 10   1  waffen-ssvt-rfl-rot     1 2 3 4 5
 11   1  waffen-ssvt-smg         1 2 3 4 5
 12   1  waffen-ssvt-smg-rot     1 2 3 4 5
 13   1  waffen-ssvt-stg44       1 2 3 4 5
 14   1  waffen-ssvt-stg44-rot   1 2 3 4 5
 15   1  waffen-ssvt2-g43        1 2 3 4 5
 16   1  waffen-ssvt2-g43-rot    1 2 3 4 5
 17   1  waffen-ssvt2-mgun       1 2 3 4 5
 18   1  waffen-ssvt2-rfl        1 2 3 4 5
 19   1  waffen-ssvt2-rfl-rot    1 2 3 4 5
 20   1  waffen-ssvt2-smg        1 2 3 4 5
 21   1  waffen-ssvt2-smg-rot    1 2 3 4 5
 22   1  waffen-ssvt2-stg44      1 2 3 4 5
 23   1  waffen-ssvt2-stg44-rot  1 2 3 4 5
 24   1  waffen-ssvt2nco-g43     1 2 3 4 5
 25   1  waffen-ssvt2nco-rfl     1 2 3 4 5
 26   1  waffen-ssvt2nco-smg     1 2 3 4 5
 27   1  waffen-ssvt2nco-stg44   1 2 3 4 5
 28   1  waffen-ssvtnco-g43      1 2 3 4 5
 29   1  waffen-ssvtnco-rfl      1 2 3 4 5
 30   1  waffen-ssvtnco-smg      1 2 3 4 5
 31   1  waffen-ssvtnco-stg44    1 2 3 4 5
 32   1  waffen-tk-g43           1 2 3 4 5
 33   1  waffen-tk-g43-rot       1 2 3 4 5
 34   1  waffen-tk-mgun          1 2 3 4 5
 35   1  waffen-tk-rfl           1 2 3 4 5
 36   1  waffen-tk-rfl-rot       1 2 3 4 5
 37   1  waffen-tk-smg           1 2 3 4 5
 38   1  waffen-tk-smg-rot       1 2 3 4 5
 39   1  waffen-tk-stg44         1 2 3 4 5
 40   1  waffen-tk-stg44-rot     1 2 3 4 5
```

### 101_human_16

Name: 101 Soldiers 16: waffen-tk2-g43 .. worker
Rows 18, placed objects 90, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  waffen-tk2-g43        1 2 3 4 5
  2   1  waffen-tk2-g43-rot    1 2 3 4 5
  3   1  waffen-tk2-mgun       1 2 3 4 5
  4   1  waffen-tk2-rfl        1 2 3 4 5
  5   1  waffen-tk2-rfl-rot    1 2 3 4 5
  6   1  waffen-tk2-smg        1 2 3 4 5
  7   1  waffen-tk2-smg-rot    1 2 3 4 5
  8   1  waffen-tk2-stg44      1 2 3 4 5
  9   1  waffen-tk2-stg44-rot  1 2 3 4 5
 10   1  waffen-tk2nco-g43     1 2 3 4 5
 11   1  waffen-tk2nco-rfl     1 2 3 4 5
 12   1  waffen-tk2nco-smg     1 2 3 4 5
 13   1  waffen-tk2nco-stg44   1 2 3 4 5
 14   1  waffen-tknco-g43      1 2 3 4 5
 15   1  waffen-tknco-rfl      1 2 3 4 5
 16   1  waffen-tknco-smg      1 2 3 4 5
 17   1  waffen-tknco-stg44    1 2 3 4 5
 18   1  worker                1 2 3 4 5
```

### 102_land_01

Name: 102 Landscape 01: 999 .. wheat_big
Rows 122, placed objects 172, column pitch 458.4 units (22.9 m), 16 columns per line, 6 strips.

```
row  st  entity                     cells
  1   1  999                        1
  2   1  beachtracks                1
  3   1  broken_wall_stones         1
  4   1  burn_grass1                1
  5   1  cobble3                    1 2
  6   1  country_road_03            1
  7   1  country_road_03_big        1
  8   1  country_road_03_cross      1
  9   1  country_road_03_cross_big  1
 10   1  country_road_03_turn       1
 11   1  country_road_03_turn_big   1
 12   1  crash_brick3               1
 13   1  crash_brick3a              1
 14   1  crash_brick4se             1
 15   1  crash_stone1               1
 16   1  crash_stone2               1
 17   1  crash_wood4                1
 18   1  crash_wood4a               1
 19   1  crater_big                 1
 20   1  crater_extra_big           1
 21   1  crater_norm                1
 22   1  crater_norm_land           1
 23   2  crater_norm_land_big       1
 24   2  crater_norm_road           1
 25   2  crater_small               1
 26   2  crater_small_land          1
 27   2  crater_small_road          1
 28   2  destroy_chip               1
 29   2  destroy_sliver01           1
 30   2  destroy_sliver02           1
 31   2  ditch_tank                 1 2
 32   2  ditch_tank_side            1 2
 33   2  ditch_tank_turn            1 2
 34   2  grenade_at_shellhole       1
 35   2  grenade_shellhole          1
 36   2  mine_cave                  1
 37   2  path_big                   1
 38   2  plates                     1
 39   2  plough_lines_01            1
 40   2  r_side_piece1              1
 41   2  r_side_piece2              1
 42   2  r_side_piece3              1
 43   2  r_side_piece4              1
 44   2  r_side_piece5              1
 45   2  r_side_piece6              1
 46   2  r_side_piece7              1
 47   3  road_3                     1
 48   3  rock04                     1
 49   3  rock05                     1
 50   3  rock06                     1
 51   3  rock08                     1
 52   3  sewer                      1
 53   3  sewer1                     1
 54   3  sewer2                     1
 55   3  shellhole4d2               1
 56   3  shellhole4d3               1
 57   3  shellhole6_win1            1
 58   3  shellhole6_win2            1
 59   3  shellhole7                 1
 60   3  shellhole_big_dead         1
 61   3  shellhole_big_ground       1
 62   3  shellhole_big_road         1
 63   3  shellhole_big_sand         1
 64   3  shellhole_dead_car2        1
 65   3  shellhole_dead_moto2       1
 66   3  shellhole_dead_tank2       1
 67   3  shellhole_super            1
 68   3  stone_af1a                 1 2
 69   3  stone_af1b                 1 2
 70   4  stone_af1c                 1 2
 71   4  stone_af1d                 1
 72   4  stone_af1e                 1
 73   4  stone_af1g                 1
 74   4  stone_c1small              1 2
 75   4  stone_c2big                1 2
 76   4  stone_c2small              1 2
 77   4  stone_c3big                1
 78   4  stone_c3small              1 2
 79   4  stone_landslip             1
 80   4  stonechip1                 1
 81   4  trace                      1
 82   4  trench_big                 1 2
 83   4  trench_cannon_2_ls         1 2
 84   4  trench_cannon_2_rs         1 2
 85   4  trench_cannon_ls           1 2
 86   4  trench_cannon_rs           1 2
 87   4  trench_ground              1 2
 88   4  trench_ground2             1 2
 89   4  trench_ground2_1_5         1 2
 90   4  trench_ground_1_5          1 2
 91   4  trench_ground_cross        1 2
 92   4  trench_ground_cross_1_5    1 2
 93   4  trench_ground_exit2        1 2
 94   4  trench_ground_exit2_1_5    1 2
 95   4  trench_ground_exp          1 2
 96   4  trench_ground_exp2         1 2
 97   5  trench_ground_exp2_1_5     1 2
 98   5  trench_ground_exp3         1 2
 99   5  trench_ground_exp3_1_5     1 2
100   5  trench_ground_exp_1_5      1 2
101   5  trench_ground_mgun         1 2
102   5  trench_ground_mgun_1_5     1 2
103   5  trench_ground_t            1 2
104   5  trench_ground_t_1_5        1 2
105   5  trench_ground_turn         1 2
106   5  trench_ground_turn2        1 2
107   5  trench_ground_turn_1_5     1 2
108   5  trench_incline_01          1 2
109   5  trench_lie_1               1 2
110   5  trench_low                 1 2
111   5  trench_low2                1 2
112   5  trench_low_exit            1 2
113   5  trench_low_turn            1
114   5  trench_sit_1               1 2
115   5  trench_sit_2               1 2
116   5  trench_tank                1 2
117   5  trench_tank_2_ls           1 2
118   5  trench_tank_2_rs           1 2
119   5  trench_tank_ls             1 2
120   6  trench_tank_rs             1 2
121   6  tunnel                     1 2
122   6  wheat_big                  1
```

### 103_weapon_01

Name: 103 Weapons 01: 2xsmokegun .. type99rifle_bayonet
Rows 200, placed objects 200, column pitch 160 units (8 m), 48 columns per line, 4 strips.

```
row  st  entity                   cells
  1   1  2xsmokegun               1
  2   1  3xsmokegun               1
  3   1  axe                      1
  4   1  balloon_ita              1
  5   1  balloon_roks2            1
  6   1  balloon_roks3            1
  7   1  bar                      1
  8   1  bazooka                  1
  9   1  bazooka_m9               1
 10   1  beam_rifle               1
 11   1  beretta_m_1934           1
 12   1  besa                     1
 13   1  bodeo_m1889              1
 14   1  boyes                    1
 15   1  breda_30                 1
 16   1  breda_37                 1
 17   1  bredam38                 1
 18   1  bredasafat88             1
 19   1  bren                     1
 20   1  brixia45_inf             1
 21   1  browningm1919a4          1
 22   1  browningm1919a4_m2       1
 23   1  browningm1919a6          1
 24   1  browningm2               1
 25   1  browningm2hb_m2          1
 26   1  carcano_m1891            1
 27   1  carcano_m1891scope       1
 28   1  colt                     1
 29   1  crow_bar                 1
 30   1  danuvia_39m              1
 31   1  danuvia_43m              1
 32   1  de_lisle                 1
 33   1  dp27                     1
 34   1  ds39                     1
 35   1  dshk                     1
 36   1  dt29                     1
 37   1  feg_35_m                 1
 38   1  feg_43_m                 1
 39   1  fg42                     1
 40   1  fg42_mg                  1
 41   1  fg42_sc                  1
 42   1  fiat65                   1
 43   1  flaergun                 1
 44   1  flaermow                 1
 45   1  flame_thrower            1
 46   1  flame_thrower_g          1
 47   1  flammenwerfer_14         1
 48   1  fnab_m1943open           1
 49   1  frommer_37m              1
 50   1  g41                      1
 51   1  g43                      1
 52   1  g43_scope                1
 53   1  garand                   1
 54   1  garand_grenade           1
 55   2  gebauer                  1
 56   2  gewehrgranatgerat        1
 57   2  glisenti                 1
 58   2  grenade_breda35          1
 59   2  grenade_breda42at        1
 60   2  grenade_ccm34smoke       1
 61   2  grenade_f1               1
 62   2  grenade_hohlladung       1
 63   2  grenade_hungarian_36m    1
 64   2  grenade_hungarian_42m    1
 65   2  grenade_kasapanos        1
 66   2  grenade_m15_smoke        1
 67   2  grenade_m15_smoke_dummy  1
 68   2  grenade_m24x5            1
 69   2  grenade_m39              1
 70   2  grenade_m61              1
 71   2  grenade_mk1              1
 72   2  grenade_mk2              1
 73   2  grenade_n77_smoke        1
 74   2  grenade_oto35            1
 75   2  grenade_oto42flam        1
 76   2  grenade_rg42x3           1
 77   2  grenade_smoke            1
 78   2  grenade_type97           1
 79   2  grenade_type99           1
 80   2  hdm_oss                  1
 81   2  hotchkiss132             1
 82   2  hotchkiss_1914           1
 83   2  johnsonrifle             1
 84   2  kampfpistole_z           1
 85   2  kasapanos_2kg            1
 86   2  kasapanos_4kg            1
 87   2  knife_ger                1
 88   2  knife_japan              1
 89   2  knife_rus                1
 90   2  knife_union              1
 91   2  lahti-saloranta_m26      1
 92   2  lee_enfield_mk3          1
 93   2  lee_enfield_mk3_g        1
 94   2  lee_enfield_mk3_s        1
 95   2  lewis_gun                1
 96   2  luger                    1
 97   2  lunge_mine               1
 98   2  m18rr                    1
 99   2  m1903                    1
100   2  m1903a4                  1
101   2  m1941lmg                 1
102   2  m1_carbine               1
103   2  m1carbine                1
104   2  m2_carbine               1
105   2  m38_carcano              1
106   2  m3_carbine               1
107   2  m3a                      1
108   2  m50reising               1
109   3  m9138_carcano            1
110   3  m91_carcano              1
111   3  mab_38a                  1
112   3  manliher_m1895           1
113   3  mauzer                   1
114   3  mauzer1924               1
115   3  mauzer_s                 1
116   3  maxim_1910-30            1
117   3  maxim_inv                1
118   3  maximi_fin               1
119   3  mg13                     1
120   3  mg34                     1
121   3  mg34_st                  1
122   3  mg42                     1
123   3  mg42_drum                1
124   3  mg42_t                   1
125   3  mine_antitank            1
126   3  mkb42                    1
127   3  mkb42h                   1
128   3  mki_revolver             1
129   3  mle31                    1
130   3  molotov_coctail          1
131   3  mortar_legrw_36          1
132   3  mortar_mk_vii            1
133   3  mosin                    1
134   3  mosin_fin                1
135   3  mosin_s                  1
136   3  mosin_s_fin              1
137   3  mp28                     1
138   3  mp28_50                  1
139   3  mp3008                   1
140   3  mp38                     1
141   3  mp40                     1
142   3  mp41                     1
143   3  muffledpistol            1
144   3  nagan                    1
145   3  nagan_pb                 1
146   3  nambu                    1
147   3  orita                    1
148   3  owen                     1
149   3  panzerfaust30            1
150   3  panzerfaust60            1
151   3  panzershreck             1
152   3  piat                     1
153   3  pps43                    1
154   3  ppsh                     1
155   3  ppsh41                   1
156   3  ptrd                     1
157   3  ptrs                     1
158   3  pzb39                    1
159   3  rifle_vz24_scope         1
160   3  roks-2                   1
161   3  roks-3                   1
162   4  scottix                  1
163   4  sg43                     1
164   4  sg44                     1
165   4  sks_45                   1
166   4  smoke_shell              1
167   4  solothurn                1
168   4  solothurn_31m            1
169   4  sten_mk2                 1
170   4  sten_mkiii               1
171   4  sten_mkv                 1
172   4  sten_mkv_silencer        1
173   4  stg44_scope              1
174   4  suomi_m31                1
175   4  svt40                    1
176   4  svt40_s                  1
177   4  thompson                 1
178   4  trench_spade             1
179   4  tt                       1
180   4  tunnel_spade             1
181   4  type100_44               1
182   4  type100_44_bayonet       1
183   4  type100smg               1
184   4  type100smg_bayonet       1
185   4  type11_mg                1
186   4  type1hmg                 1
187   4  type2rifle               1
188   4  type2smg                 1
189   4  type38rifle              1
190   4  type38rifle_bayonet      1
191   4  type44_carbine           1
192   4  type89zhidan             1
193   4  type96_mg                1
194   4  type96_mg_bayonet        1
195   4  type97_mg                1
196   4  type97sniper             1
197   4  type99_mg                1
198   4  type99lmg                1
199   4  type99rifle              1
200   4  type99rifle_bayonet      1
```

### 104_weapon_02

Name: 104 Weapons 02: type99rifle_g .. zbrojovka_brno_vz26
Rows 17, placed objects 17, column pitch 160 units (8 m), 48 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  type99rifle_g        1
  2   1  type99rifle_s        1
  3   1  type99sniper         1
  4   1  type_4at             1
  5   1  type_97_antitank     1
  6   1  valter               1
  7   1  vickers_k            1
  8   1  vickers_mk_i         1
  9   1  vickers_mk_iv        1
 10   1  vis_wz_35            1
 11   1  vsg                  1
 12   1  winchester_model_12  1
 13   1  zb30                 1
 14   1  zb53                 1
 15   1  zb_24rifle           1
 16   1  zb_30lmg             1
 17   1  zbrojovka_brno_vz26  1
```

### 105_ammo_01

Name: 105 Ammo 01: 122mm_shell .. shell_fg_37_flak36
Rows 200, placed objects 200, column pitch 160 units (8 m), 48 columns per line, 3 strips.

```
row  st  entity                           cells
  1   1  122mm_shell                      1
  2   1  50mm_shell                       1
  3   1  5cm_grenade_type89               1
  4   1  75mm_shell                       1
  5   1  88mm_shell                       1
  6   1  8cm_wurfgranate_ammo             1
  7   1  air_bomb                         1
  8   1  air_bomb1                        1
  9   1  air_bomb1b                       1
 10   1  air_bomb_500lb                   1
 11   1  air_bomb_small                   1
 12   1  air_bomb_stuff                   1
 13   1  air_bombju87                     1
 14   1  air_new_bomb                     1
 15   1  air_new_bomb_small               1
 16   1  all_shell_20x110rb_oerlikon_ffs  1
 17   1  am_bullet                        1
 18   1  ammo_mortar107_fg                1
 19   1  ammo_mortar107_sm                1
 20   1  ammo_mortar120_d843              1
 21   1  ammo_mortar120_f843              1
 22   1  ammo_mortar120_fg                1
 23   1  ammo_mortar120_of843a            1
 24   1  ammo_mortar120_s843              1
 25   1  ammo_mortar120_tr843             1
 26   1  ammo_mortar50_2inchhe            1
 27   1  ammo_mortar50_2inchsm            1
 28   1  ammo_mortar50_wgr36              1
 29   1  ammo_mortar60_fg                 1
 30   1  ammo_mortar76_he                 1
 31   1  ammo_mortar76_sm                 1
 32   1  ammo_mortar81_fg                 1
 33   1  ammo_mortar81_fg_heavy           1
 34   1  ammo_mortar81_sm                 1
 35   1  ap_20mm_airplane                 1
 36   1  ap_37mm_zenite                   1
 37   1  bar_mag                          1
 38   1  beam_ammo                        1
 39   1  boyes_mag                        1
 40   1  bren_mag                         1
 41   1  brixia_ammo                      1
 42   1  colt_mag                         1
 43   1  dp27_mag                         1
 44   1  dt29_mag                         1
 45   1  em_mk3_ammo                      1
 46   1  eng_ammo_mortar107_fg            1
 47   1  eng_ammo_mortar107_sm            1
 48   1  eng_shell_76x583r_he             1
 49   1  fg42_mag                         1
 50   1  fg_20mm_zenite                   1
 51   1  fin_shell_114_fg                 1
 52   1  fin_shell_37x257r_apbc           1
 53   1  fin_shell_37x257r_apbc-t         1
 54   1  fin_shell_37x257r_fg             1
 55   1  fra_shell_155mm_c17s_fg          1
 56   1  fra_shell_25x193r_ap             1
 57   1  fra_shell_25x218_fg              1
 58   1  g43_mag                          1
 59   1  garand_clip                      1
 60   1  garand_heat_ammo                 1
 61   1  garand_wp_ammo                   1
 62   1  ger_ammo_mortar120_fg            1
 63   1  ger_ammo_mortar81_fg             1
 64   1  ger_ammo_mortar81_sm             1
 65   1  ger_shell_128x962r_apcr          1
 66   1  ger_shell_37x263b_ap             1
 67   1  ger_shell_37x263b_fg             1
 68   1  ger_shell_37x270r_apcr           1
 69   1  ger_shell_50x420r_ap             1
 70   1  gewehrpanzergranate              1
 71   2  gewehrsprenggranate              1
 72   2  hdm_mag                          1
 73   2  hmg_bullet                       1
 74   2  howitzer_shell                   1
 75   2  hun_shell_105_fg                 1
 76   2  hun_shell_40_aprc                1
 77   2  hun_shell_40x311r_aa             1
 78   2  hun_shell_40x311r_ap             1
 79   2  hun_shell_40x311r_fg             1
 80   2  hun_shell_75_ap                  1
 81   2  hun_shell_75_aprc                1
 82   2  hun_shell_75_fg                  1
 83   2  inter_bullet                     1
 84   2  ita_shell_149x260r_fg            1
 85   2  ita_shell_20x138b_aa             1
 86   2  ita_shell_37x250r_apc            1
 87   2  ita_shell_37x250r_fg_a           1
 88   2  ita_shell_75x246r_ap             1
 89   2  ita_shell_75x246r_fg             1
 90   2  ita_shell_75x246r_heat           1
 91   2  ita_shell_90x570r_ap             1
 92   2  ita_shell_90x570r_fg             1
 93   2  lewis_mag                        1
 94   2  lm_ammo                          1
 95   2  m18_ammo                         1
 96   2  m18_ammo_fg                      1
 97   2  m18_ammo_wp                      1
 98   2  m18_he_ammo                      1
 99   2  m18_wp_ammo                      1
100   2  m1941lmg_mag                     1
101   2  m1carbine_mag                    1
102   2  m2carbine_mag                    1
103   2  m31_ammo                         1
104   2  m3a_mag                          1
105   2  m50reising_mag                   1
106   2  mab_38a_mag                      1
107   2  mg_drum                          1
108   2  mortar120_ammo                   1
109   2  mortar_ammo                      1
110   2  mortar_new                       1
111   2  mp28_50_mag                      1
112   2  mp28_mag                         1
113   2  mp40_mag                         1
114   2  nambu_mag                        1
115   2  nebel_ammo215_cu                 1
116   2  nebel_incendiary_ammo            1
117   2  nebelwerfer41_sm_ammo            1
118   2  owen_mag                         1
119   2  pps43_mag                        1
120   2  ppsh41_mag                       1
121   2  ppsh_mag                         1
122   2  revolver_clip                    1
123   2  rifle_bullet                     1
124   2  rifle_cartridge2                 1
125   2  rifle_cartridge_fg               1
126   2  rifle_cartridge_fra              1
127   2  rus_ammo_mortar120_fg            1
128   2  rus_ampula_azh-1                 1
129   2  rus_shell_76x385r_354_ap         1
130   2  rus_shell_76x385r_354_apbc       1
131   2  rus_shell_76x385r_354_fg         1
132   2  shell_210cannon                  1
133   2  shell_ap_100_bs3                 1
134   2  shell_ap_128_pak44               1
135   2  shell_ap_20x138b                 1
136   2  shell_ap_25                      1
137   2  shell_ap_28                      1
138   2  shell_ap_37_flak36               1
139   2  shell_ap_37_pak35                1
140   2  shell_ap_45_53k                  1
141   2  shell_ap_47i                     1
142   2  shell_ap_50_kwk                  1
143   2  shell_ap_50_pak38                1
144   2  shell_ap_57_zis2                 1
145   2  shell_ap_600                     1
146   3  shell_ap_75_kwk42                1
147   3  shell_ap_75kwk37                 1
148   3  shell_ap_75kwk40                 1
149   3  shell_ap_75pak40                 1
150   3  shell_ap_76                      1
151   3  shell_ap_76_obr27                1
152   3  shell_ap_76_qf17                 1
153   3  shell_ap_76_zis3                 1
154   3  shell_ap_85_52k                  1
155   3  shell_ap_88_flak18               1
156   3  shell_ap_88_kwk43                1
157   3  shell_apc_100_bs3                1
158   3  shell_apc_45_53k                 1
159   3  shell_apc_50_kwk                 1
160   3  shell_apc_50_pak38               1
161   3  shell_apc_76_zis3                1
162   3  shell_apc_85_52k                 1
163   3  shell_apcbc_76_qf17              1
164   3  shell_apcr_20x138b               1
165   3  shell_apcr_28                    1
166   3  shell_apcr_37_pak35              1
167   3  shell_apcr_45_53k                1
168   3  shell_apcr_50_kwk                1
169   3  shell_apcr_50_pak38              1
170   3  shell_apcr_57_zis2               1
171   3  shell_apcr_75_kwk42              1
172   3  shell_apcr_75kwk40               1
173   3  shell_apcr_75pak40               1
174   3  shell_apcr_76_zis3               1
175   3  shell_apcr_85_52k                1
176   3  shell_apcr_88_flak18             1
177   3  shell_apcr_88_kwk43              1
178   3  shell_apds_76_qf17               1
179   3  shell_cannon                     1
180   3  shell_cu_47i                     1
181   3  shell_eng_ap_40                  1
182   3  shell_eng_ap_57                  1
183   3  shell_eng_ap_76                  1
184   3  shell_eng_apc_57                 1
185   3  shell_eng_apc_76                 1
186   3  shell_eng_apcbc_40               1
187   3  shell_eng_apcbc_57               1
188   3  shell_eng_apcbc_76               1
189   3  shell_eng_apds_57                1
190   3  shell_eng_fg_57                  1
191   3  shell_eng_fg_76                  1
192   3  shell_fg_100_bs3                 1
193   3  shell_fg_105                     1
194   3  shell_fg_114                     1
195   3  shell_fg_128_pak44               1
196   3  shell_fg_20x138b                 1
197   3  shell_fg_210                     1
198   3  shell_fg_25                      1
199   3  shell_fg_280                     1
200   3  shell_fg_37_flak36               1
```

### 106_ammo_02

Name: 106 Ammo 02: shell_fg_37_pak35 .. zb30_mag
Rows 75, placed objects 75, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  shell_fg_37_pak35       1
  2   1  shell_fg_45_53k         1
  3   1  shell_fg_47i            1
  4   1  shell_fg_50_kwk         1
  5   1  shell_fg_50_pak38       1
  6   1  shell_fg_57_zis2        1
  7   1  shell_fg_75             1
  8   1  shell_fg_75_kwk42       1
  9   1  shell_fg_75_leig18      1
 10   1  shell_fg_75kwk37        1
 11   1  shell_fg_75kwk40        1
 12   1  shell_fg_75pak40        1
 13   1  shell_fg_76             1
 14   1  shell_fg_76_qf17        1
 15   1  shell_fg_76_zis3        1
 16   1  shell_fg_85_52k         1
 17   1  shell_fg_88_flak18      1
 18   1  shell_fg_88_kwk43       1
 19   1  shell_fg_ita_210        1
 20   1  shell_ger_apc_75        1
 21   1  shell_ger_heat_88       1
 22   1  shell_gerl_fg_75        1
 23   1  shell_heat_105          1
 24   1  shell_heat_120          1
 25   1  shell_heat_122          1
 26   1  shell_heat_57           1
 27   1  shell_heat_75           1
 28   1  shell_heat_75_leig18    1
 29   1  shell_heat_75kwk37      1
 30   1  shell_heat_75kwk40      1
 31   1  shell_heat_75pak40      1
 32   1  shell_heat_76_obr27     1
 33   1  shell_heat_88_flak18    1
 34   1  shell_heat_88_kwk43     1
 35   1  shell_tank              1
 36   1  shell_us_ap_155         1
 37   1  shell_us_ap_57          1
 38   1  shell_us_ap_75          1
 39   1  shell_us_ap_76          1
 40   1  shell_us_ap_90          1
 41   1  shell_us_apc_75         1
 42   1  shell_us_apc_76         1
 43   1  shell_us_apcbc_57       1
 44   1  shell_us_apcbc_90       1
 45   1  shell_wp_75             1
 46   1  shell_wp_76             1
 47   1  sks_clip                1
 48   1  smg_bullet              1
 49   1  sten_mag                1
 50   1  stg44_mag               1
 51   1  svt40_mag               1
 52   1  thompson_drum           1
 53   1  thompson_m1a1_mag       1
 54   1  tt_mag                  1
 55   1  type100_mag             1
 56   1  type2_mag               1
 57   1  type92_strip            1
 58   1  type96_mag              1
 59   1  type97_mag              1
 60   1  type97at_mag            1
 61   1  type99_mag              1
 62   1  us_ammo_mortar107_fg    1
 63   1  us_ammo_mortar107_sm    1
 64   1  us_ammo_mortar81_fg     1
 65   1  us_ammo_mortar81_sm     1
 66   1  usa_shell_75x350r_ap    1
 67   1  usa_shell_75x350r_fg    1
 68   1  usa_shell_75x350r_he    1
 69   1  usa_shell_76x591r_ap    1
 70   1  usa_shell_76x591r_fg    1
 71   1  usa_shell_76x591r_hvap  1
 72   1  vickersk_mag            1
 73   1  walther_mag             1
 74   1  welrod_mag              1
 75   1  zb30_mag                1
```

### 107_equip_01

Name: 107 Equipment 01: 8_kaska_soldat_ruminia .. helmet_sniper_fin
Rows 200, placed objects 200, column pitch 160 units (8 m), 48 columns per line, 3 strips.

```
row  st  entity                        cells
  1   1  8_kaska_soldat_ruminia        1
  2   1  9_beret_tankist_ruminia       1
  3   1  ammo_box_small_eng            1
  4   1  ammo_box_small_ger            1
  5   1  ammo_box_small_rus            1
  6   1  ammo_box_small_us_57mm        1
  7   1  ammo_ger                      1
  8   1  ammo_ger2                     1
  9   1  ammo_ger3                     1
 10   1  ammo_ger4                     1
 11   1  ammo_ger_rifle                1
 12   1  ammo_ger_smg                  1
 13   1  ammo_mg                       1
 14   1  ammo_pz                       1
 15   1  ammo_rus                      1
 16   1  ammo_us                       1
 17   1  ammo_us2                      1
 18   1  b33r                          1
 19   1  balloon                       1
 20   1  balloon_g                     1
 21   1  balloon_tank                  1
 22   1  bandage                       1
 23   1  bandoliers                    1
 24   1  barbwire_kit                  1
 25   1  barrel1                       1
 26   1  barrel_case                   1
 27   1  beret_commando                1
 28   1  beret_eng                     1
 29   1  beret_eng1                    1
 30   1  beret_eng2                    1
 31   1  beret_eng_comm                1
 32   1  beret_eng_para                1
 33   1  beret_eng_sas                 1
 34   1  beret_sas                     1
 35   1  binocular                     1
 36   1  body_armor                    1
 37   1  body_armor_br                 1
 38   1  body_armor_fj                 1
 39   1  box2                          1
 40   1  boxes1                        1
 41   1  can                           1
 42   1  cap1_ger                      1
 43   1  cap1_jap                      1
 44   1  cap1_rus                      1
 45   1  cap1_usa                      1
 46   1  cap2_bul                      1
 47   1  cap2_rus                      1
 48   1  cap3_rus                      1
 49   1  cap4_grc                      1
 50   1  cap_bul                       1
 51   1  cap_eng                       1
 52   1  cap_eng_afr                   1
 53   1  cap_eng_com                   1
 54   1  cap_eng_fs                    1
 55   1  cap_eng_off                   1
 56   1  cap_eng_radiohead             1
 57   1  cap_eng_tamoshanter           1
 58   1  cap_fin_m36                   1
 59   1  cap_fin_m36_officer           1
 60   1  cap_fin_m36_radiohead         1
 61   1  cap_fin_m36_tank              1
 62   1  cap_fin_m36_tank_officer      1
 63   1  cap_fin_officer               1
 64   1  cap_ger_off                   1
 65   1  cap_ger_sql                   1
 66   1  cap_jap_off                   1
 67   1  cap_jap_touka                 1
 68   1  cap_rus_partisan              1
 69   1  cap_rus_partisan2             1
 70   1  cord_wood                     1
 71   1  corpse                        1
 72   1  dfr_gear2                     1
 73   1  dynamite                      1
 74   1  dynamite_clockwork            1
 75   2  fieldcap1_fin                 1
 76   2  fieldcap1_ger                 1
 77   2  fieldcap1_jap                 1
 78   2  fieldcap1_rus                 1
 79   2  fieldcap2_fin                 1
 80   2  fieldcap2_ger                 1
 81   2  fieldcap2_hun                 1
 82   2  fieldcap2_knil                1
 83   2  fieldcap2_rus                 1
 84   2  fieldcap3_hun                 1
 85   2  fieldcap_eng                  1
 86   2  fieldcap_ger                  1
 87   2  fieldcap_ger_geb              1
 88   2  fieldcap_ger_heer             1
 89   2  fieldcap_ger_heer_off         1
 90   2  fieldcap_hun                  1
 91   2  fieldcap_jap                  1
 92   2  fieldcap_rus                  1
 93   2  franz-ammo1                   1
 94   2  gebirgsjaeger_rucksack        1
 95   2  ger-rifle-ammo1               1
 96   2  ger-rifle-ammo2               1
 97   2  hachimaki_1                   1
 98   2  hachimaki_2                   1
 99   2  hedgehog_kit                  1
100   2  helm_eich                     1
101   2  helmet1_bul                   1
102   2  helmet1_eng                   1
103   2  helmet1_eng_w                 1
104   2  helmet1_fin                   1
105   2  helmet1_ger                   1
106   2  helmet1_hun                   1
107   2  helmet1_jap                   1
108   2  helmet1_jap_w                 1
109   2  helmet1_rom                   1
110   2  helmet1_rus                   1
111   2  helmet1_rus_w                 1
112   2  helmet1_usa                   1
113   2  helmet2_bul                   1
114   2  helmet2_eng                   1
115   2  helmet2_ger                   1
116   2  helmet2_hun                   1
117   2  helmet2_jap                   1
118   2  helmet2_rus                   1
119   2  helmet2_usa                   1
120   2  helmet3_fin                   1
121   2  helmet3_ger                   1
122   2  helmet3_hun                   1
123   2  helmet3_jap                   1
124   2  helmet4_eng                   1
125   2  helmet4_ger                   1
126   2  helmet4_usa                   1
127   2  helmet5_fin                   1
128   2  helmet5_ger                   1
129   2  helmet6_ger                   1
130   2  helmet_airborne_usa           1
131   2  helmet_airborne_usa1          1
132   2  helmet_airborne_usa2          1
133   2  helmet_eng_1                  1
134   2  helmet_eng_2                  1
135   2  helmet_eng_3                  1
136   2  helmet_eng_cover              1
137   2  helmet_eng_medic              1
138   2  helmet_eng_mk3                1
139   2  helmet_eng_mk3b               1
140   2  helmet_eng_mk3c               1
141   2  helmet_eng_para_camo          1
142   2  helmet_fin_m16                1
143   2  helmet_fin_m38                1
144   2  helmet_fin_m40                1
145   2  helmet_ger_afr                1
146   2  helmet_ger_gray_ss            1
147   2  helmet_ger_m38                1
148   3  helmet_ger_m38_cover          1
149   3  helmet_ger_m40                1
150   3  helmet_ger_m40_camo           1
151   3  helmet_ger_m40_camo_foliage   1
152   3  helmet_ger_m40_fge            1
153   3  helmet_ger_m40_grass          1
154   3  helmet_ger_m40_medic          1
155   3  helmet_ger_m40_ss             1
156   3  helmet_ger_m40_wint           1
157   3  helmet_ger_m40_wint2          1
158   3  helmet_ger_m40_wire           1
159   3  helmet_ger_medic              1
160   3  helmet_ger_oak_leaf_b_autumn  1
161   3  helmet_ger_platane_autumn     1
162   3  helmet_ger_sniper             1
163   3  helmet_ger_ss                 1
164   3  helmet_ger_ss2                1
165   3  helmet_ger_sturm              1
166   3  helmet_ger_w1                 1
167   3  helmet_heer_camo              1
168   3  helmet_heer_camo_mix          1
169   3  helmet_ita_m33                1
170   3  helmet_ita_m33_afr            1
171   3  helmet_ita_m33_alpini         1
172   3  helmet_ita_m33_bersaglieri    1
173   3  helmet_ita_m33_clean          1
174   3  helmet_ita_m33_mas            1
175   3  helmet_ita_m33_medic          1
176   3  helmet_ita_para               1
177   3  helmet_ita_pith               1
178   3  helmet_ita_pith_bersaglieri   1
179   3  helmet_ita_tank               1
180   3  helmet_jap                    1
181   3  helmet_japmc                  1
182   3  helmet_japmc1                 1
183   3  helmet_japmc2                 1
184   3  helmet_japmc2_net             1
185   3  helmet_japmc3                 1
186   3  helmet_japmc4                 1
187   3  helmet_japmc5                 1
188   3  helmet_japmc6                 1
189   3  helmet_japmc7                 1
190   3  helmet_japmc8                 1
191   3  helmet_japmc9                 1
192   3  helmet_marine_usa             1
193   3  helmet_novice                 1
194   3  helmet_paratrooper            1
195   3  helmet_paratrooper_w          1
196   3  helmet_pilot_rus2             1
197   3  helmet_rus_para_goggles       1
198   3  helmet_rus_pilot              1
199   3  helmet_rus_ssh40_cover_camo   1
200   3  helmet_sniper_fin             1
```

### 108_equip_02

Name: 108 Equipment 02: helmet_usa_para .. wirecutters
Rows 92, placed objects 93, column pitch 160 units (8 m), 48 columns per line, 2 strips.

```
row  st  entity                     cells
  1   1  helmet_usa_para            1
  2   1  helmet_usa_para_nco        1
  3   1  helmet_usa_ranger          1
  4   1  helmet_usa_ranger_nco      1
  5   1  helmet_usa_w               1
  6   1  ita_pack1                  1
  7   1  ita_pack2                  1
  8   1  jap_army_helmet1           1
  9   1  jap_army_helmet10          1
 10   1  jap_army_helmet11          1
 11   1  jap_army_helmet12_sf       1
 12   1  jap_army_helmet2           1
 13   1  jap_army_helmet2_net       1
 14   1  jap_army_helmet3           1
 15   1  jap_army_helmet4           1
 16   1  jap_army_helmet5           1
 17   1  jap_army_helmet6           1
 18   1  jap_army_helmet7           1
 19   1  jap_army_helmet8           1
 20   1  jap_army_helmet9           1
 21   1  jap_army_helmet_para       1
 22   1  jap_radiohat               1
 23   1  japarmy_cap_goggles        1
 24   1  japarmy_cap_hohei1         1
 25   1  japarmy_cap_hohei2         1
 26   1  japarmy_cap_hohei_nanpou1  1
 27   1  japarmy_cap_hohei_nanpou2  1
 28   1  japarmy_cap_igcap1         1
 29   1  japarmy_cap_igcap2         1
 30   1  japarmy_cap_radiohat       1
 31   1  japarmy_officer_cap1       1
 32   1  japarmy_officer_cap2       1
 33   1  jappilot_cap               1
 34   1  jelet_mac_gop_dark         1
 35   1  jet_hoock                  1
 36   1  kamikaze_bomb              1
 37   1  matchbox                   1
 38   1  med_backpack               1
 39   1  medkit                     1
 40   1  medsumka                   1
 41   1  mg_backpack                1
 42   1  mgun_ammo                  1
 43   1  mine_detector              1
 44   1  mined_view_defused         1
 45   1  mined_view_enemy           1
 46   1  mined_view_own             1
 47   1  mochila_urss               1
 48   1  plant                      1
 49   1  radio_station              1
 50   1  radioman_hat               1
 51   1  repair_kit                 1
 52   1  ru_backpack_m1938          1
 53   1  ru_backpack_meshok         1
 54   1  ru_backpack_meshok2        1
 55   1  ru_roll                    1
 56   1  rw_cap                     1
 57   1  rzgruz_pnr_soldier         1
 58   2  sandbag_kit                1
 59   2  sandbag_kit2               1
 60   2  small_shovel               1
 61   2  snlf_cap1                  1
 62   2  snlf_cap2                  1
 63   2  snlf_officer_cap           1
 64   2  snlf_tropical              1
 65   2  sovet-ammo1                1
 66   2  sovet-ammo2                1
 67   2  sovet-mesh                 1
 68   2  soviet_pack                1
 69   2  tank_cap1_ger              1
 70   2  tank_cap2_ger              1
 71   2  tank_cap2_ss               1
 72   2  tankhelmet2_hun            1
 73   2  tankhelmet_jap             1
 74   2  tankhelmet_jap_old         1
 75   2  tankhelmet_rus             1
 76   2  tankhelmet_usa             1
 77   2  tnt_bag                    1
 78   2  tree                       1 2
 79   2  us_haversack               1
 80   2  us_haversack_shovel        1
 81   2  us_marine_haversack        1
 82   2  usmc-cap1                  1
 83   2  waffen_fieldcap            1
 84   2  waffen_fieldcap_camo       1
 85   2  waffen_fieldcap_totenkopf  1
 86   2  waffen_helmet_camo         1
 87   2  waffen_helmet_lssah        1
 88   2  waffen_helmet_pe           1
 89   2  waffen_helmet_totenkopf    1
 90   2  warden_furcap              1
 91   2  winterhat                  1
 92   2  wirecutters                1
```

### 109_gore_01

Name: 109 Gore pieces 01: #flotsam2 .. shell
Rows 54, placed objects 54, column pitch 103.6 units (5.2 m), 74 columns per line, 1 strip.

```
row  st  entity       cells
  1   1  #flotsam2    1
  2   1  #grunt2      1
  3   1  #metall1     1
  4   1  #metall2     1
  5   1  #metall3     1
  6   1  #stone01     1
  7   1  #stone02     1
  8   1  _corp01      1
  9   1  _corp02      1
 10   1  _corp03      1
 11   1  _foot01      1
 12   1  _foot02      1
 13   1  _foot03      1
 14   1  _full01      1
 15   1  _full02      1
 16   1  _full03      1
 17   1  _guts01      1
 18   1  _guts01a     1
 19   1  _guts01b     1
 20   1  _guts02      1
 21   1  _guts02a     1
 22   1  _guts02b     1
 23   1  _guts03      1
 24   1  _guts03a     1
 25   1  _guts03b     1
 26   1  _halflimb01  1
 27   1  _halflimb02  1
 28   1  _hand01      1
 29   1  _hand02      1
 30   1  _hand03      1
 31   1  _hand04      1
 32   1  _hand05      1
 33   1  _head01      1
 34   1  _head02      1
 35   1  _head03      1
 36   1  _head04      1
 37   1  _head05      1
 38   1  _leg01       1
 39   1  _leg02       1
 40   1  _leg03       1
 41   1  _leg04       1
 42   1  _lowtor01    1
 43   1  _lowtor02    1
 44   1  _lowtor03    1
 45   1  _sguts01     1
 46   1  _sguts02     1
 47   1  _sguts03     1
 48   1  _torse01     1
 49   1  _torse02     1
 50   1  _torse03     1
 51   1  _xlcorp01    1
 52   1  _xlcorp02    1
 53   1  _xlcorp03    1
 54   1  shell        1
```

### 110_other_01

Name: 110 Other 01: chicken .. cow
Rows 2, placed objects 2, column pitch 320 units (16 m), 24 columns per line, 1 strip.

```
row  st  entity   cells
  1   1  chicken  1
  2   1  cow      1
```

### 111_parts_tank_01

Name: 111 Parts Tanks 01: achilles .. bt7_37_1
Rows 27, placed objects 196, column pitch 371.7 units (18.6 m), 20 columns per line, 1 strip.

```
row  st  entity                        cells
  1   1  achilles broken               1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
  2   1  achilles destroyed            1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
  3   1  achilles_elite_gun broken     1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
  4   1  achilles_elite_gun destroyed  1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
  5   1  archer broken                 1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
  6   1  archer destroyed              1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
  7   1  bishop broken                 1 2 3 4 . 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright
  8   1  bishop destroyed              1 2 3 4 . 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright
  9   1  black_prince broken           1 2 3 4 5 6 7 8 9 10
     parts: 1=trackleft 2=trackright 3=body 8=shieldl1 7=shieldr1 10=shieldr2 9=shieldl2 6=turret 4=gun 5=engine
 10   1  black_prince destroyed        1 2 3 4 . 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun
 11   1  bm_8_24 broken                1 2 3 . 5 6
     parts: 3=body 5=engine 2=trackright 1=trackleft 6=turret
 12   1  bm_8_24 destroyed             1 2 3 . 5 6
     parts: 3=body 5=engine 2=trackright 1=trackleft 6=turret
 13   1  brummbar broken               1 2 3 4 5 . 7 8 9 10 11 12 13 14 15 16 17 18
     parts: 3=body 5=engine 8=shieldl1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldl5 15=shieldl6 7=shieldr1
            10=shieldr2 12=shieldr3 16=shieldr4 17=shieldr5 18=shieldr6 1=trackleft 2=trackright 4=gun
 14   1  brummbar destroyed            1 2 3 4 5 . . 8 9 . . 12 13 14 15 16 17
     parts: 3=body 5=engine 8=shieldl1 9=shieldl2 13=shieldl4 14=shieldl5 12=shieldr3 15=shieldr4 16=shieldr5
            17=shieldr6 1=trackleft 2=trackright 4=gun
 15   1  brummbar_early broken         1 2 3 4 5 . 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 4=gun 9=shieldl2 11=shieldl3 13=shieldl5 14=shieldl4 8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3
            15=shieldr4 16=shieldr5 1=trackleft 2=trackright 5=engine
 16   1  brummbar_early destroyed      1 2 3 4 5 . . 8 . . 11 12 13 14
     parts: 3=body 4=gun 11=shieldl3 13=shieldl4 8=shieldl1 12=shieldr3 14=shieldr5 1=trackleft 2=trackright 5=engine
 17   1  bt42 broken                   1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
 18   1  bt42 destroyed                1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
 19   1  bt5 broken                    1 2 3 4 5 6 7 8
     parts: 2=trackright 3=body 6=turret 4=gun 1=trackleft 7=shieldr1 8=shieldl1 5=engine
 20   1  bt5 destroyed                 1 2 3 4 5 6 7 8
     parts: 2=trackright 3=body 6=turret 4=gun 1=trackleft 7=shieldr1 8=shieldl1 5=engine
 21   1  bt7_35 broken                 1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
 22   1  bt7_35 destroyed              1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
 23   1  bt7_35k broken                1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
 24   1  bt7_35k destroyed             1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
 25   1  bt7_37_0 broken               1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
 26   1  bt7_37_0 destroyed            1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
 27   1  bt7_37_1 broken               1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
```

### 112_parts_tank_02

Name: 112 Parts Tanks 02: bt7_37_1 .. chi-to_2
Rows 26, placed objects 157, column pitch 423.7 units (21.2 m), 18 columns per line, 1 strip.

```
row  st  entity                       cells
  1   1  bt7_37_1 destroyed           1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
  2   1  bt7a broken                  1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
  3   1  bt7a destroyed               1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
  4   1  centurion broken             1 2 3 4 5 6 . 8 9 . 11
     parts: 3=body 2=trackright 1=trackleft 6=turret 4=gun 8=shieldl1 9=shieldl2 11=shieldl3 5=engine
  5   1  centurion destroyed          1 2 3 4 5 6 . 8 9
     parts: 3=body 2=trackright 1=trackleft 6=turret 4=gun 8=shieldl1 9=shieldl2 5=engine
  6   1  challenger_a30 broken        1 2 . 4 5 6
     parts: 6=turret 4=gun 2=trackright 5=engine 1=trackleft
  7   1  challenger_a30 destroyed     1 2 . 4 5 6
     parts: 6=turret 4=gun 2=trackright 5=engine 1=trackleft
  8   1  challenger_a30_43 broken     1 2 . 4 5 6
     parts: 6=turret 4=gun 2=trackright 5=engine 1=trackleft
  9   1  challenger_a30_43 destroyed  1 2 . 4 5 6
     parts: 6=turret 4=gun 2=trackright 5=engine 1=trackleft
 10   1  chi-ha120 broken             1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 11   1  chi-ha120 destroyed          1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 12   1  chi-ha47 broken              1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 13   1  chi-ha47 destroyed           1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 14   1  chi-ha57 broken              1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 15   1  chi-ha57 destroyed           1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 16   1  chi-he broken                1 2 3 4 5 6
     parts: 3=body 5=engine 1=trackleft 6=turret 4=gun 2=trackright
 17   1  chi-he destroyed             1 2 3 4 5 6
     parts: 3=body 5=engine 1=trackleft 6=turret 4=gun 2=trackright
 18   1  chi-nu broken                1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 19   1  chi-nu destroyed             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 20   1  chi-ri broken                1 2 3 4 5 6
     parts: 3=body 5=engine 2=trackright 1=trackleft 6=turret 4=gun
 21   1  chi-ri destroyed             1 2 3 4 5 6
     parts: 3=body 5=engine 2=trackright 1=trackleft 6=turret 4=gun
 22   1  chi-ri_2 destroyed           1 2 3 4 5 6
     parts: 3=body 5=engine 2=trackright 1=trackleft 6=turret 4=gun
 23   1  chi-to broken                1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 5=engine 2=trackright
 24   1  chi-to destroyed             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 5=engine 2=trackright
 25   1  chi-to_2 broken              1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 5=engine 2=trackright
 26   1  chi-to_2 destroyed           1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 5=engine 2=trackright
```

### 113_parts_tank_03

Name: 113 Parts Tanks 03: churchill_avre .. crusaderaa1
Rows 26, placed objects 198, column pitch 506.2 units (25.3 m), 15 columns per line, 1 strip.

```
row  st  entity                         cells
  1   1  churchill_avre broken          1 2 3 4 5 6 7 8 9 10
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 10=shieldr2 7=shieldr1 9=shieldl2 8=shieldl1
  2   1  churchill_avre destroyed       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  3   1  churchill_crocodile broken     1 2 3 4 5 6 7 8 9 10
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 10=shieldr2 7=shieldr1 9=shieldl2 8=shieldl1
  4   1  churchill_crocodile destroyed  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  5   1  churchill_kangaroo broken      1 2 3 . 5 . 7 8 9 10
     parts: 3=body 10=shieldr2 5=engine 1=trackleft 2=trackright 7=shieldr1 9=shieldl2 8=shieldl1
  6   1  churchill_kangaroo destroyed   1 2 3 . 5
     parts: 3=body 5=engine 1=trackleft 2=trackright
  7   1  churchill_mk_ix broken         1 2 3 4 5 6 7 8 9 10
     parts: 3=body 10=shieldr2 6=turret 4=gun 5=engine 1=trackleft 2=trackright 7=shieldr1 9=shieldl2 8=shieldl1
  8   1  churchill_mk_ix destroyed      1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  9   1  churchill_mk_v_cs broken       1 2 3 4 5 6 7 8 9 10
     parts: 3=body 10=shieldr2 6=turret 4=gun 5=engine 1=trackleft 2=trackright 7=shieldr1 9=shieldl2 8=shieldl1
 10   1  churchill_mk_v_cs destroyed    1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 11   1  churchill_mk_vii broken        1 2 3 4 5 6 7 8 9 10
     parts: 3=body 10=shieldr2 6=turret 4=gun 5=engine 1=trackleft 2=trackright 7=shieldr1 9=shieldl2 8=shieldl1
 12   1  churchill_mk_vii destroyed     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 13   1  cometa34 broken                1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 14   1  cometa34 destroyed             1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 15   1  cometa34_elite_gun broken      1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 16   1  cometa34_elite_gun destroyed   1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 17   1  cromwell_mk_iv broken          1 2 3 4 5 6 7 8 9 . 11 . 13
     parts: 3=body 6=turret 4=gun 8=shieldl1 9=shieldl2 7=shieldr1 11=shieldl3 13=shieldl4 1=trackleft 2=trackright
            5=engine
 18   1  cromwell_mk_iv destroyed       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 19   1  cromwell_mk_vi broken          1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 8=shieldl1 7=shieldr1 1=trackleft 2=trackright 5=engine
 20   1  cromwell_mk_vi destroyed       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 21   1  cromwell_mk_vii broken         1 2 3 4 5 6 7 8 9 . 11 . 13
     parts: 3=body 6=turret 4=gun 8=shieldl1 9=shieldl2 7=shieldr1 11=shieldl3 13=shieldl4 1=trackleft 2=trackright
            5=engine
 22   1  cromwell_mk_vii destroyed      1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 23   1  cromwell_mk_viii broken        1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 8=shieldl1 7=shieldr1 1=trackleft 2=trackright 5=engine
 24   1  cromwell_mk_viii destroyed     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 25   1  crusaderaa1 broken             1 2 3 4 5 6 7 8 9 10 11 12
     parts: 3=body 12=shieldr3 10=shieldr2 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3 1=trackleft 2=trackright
            5=engine 6=turret 4=gun
 26   1  crusaderaa1 destroyed          1 2 3 4 5 6 . . 9 10
     parts: 3=body 10=shieldr2 9=shieldl2 1=trackleft 2=trackright 5=engine 6=turret 4=gun
```

### 114_parts_tank_04

Name: 114 Parts Tanks 04: crusaderaa2 .. ho-ni2
Rows 31, placed objects 195, column pitch 425.4 units (21.3 m), 18 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  crusaderaa2 broken      1 2 3 4 5 6 7 8 9 10 11 12
     parts: 3=body 12=shieldr3 10=shieldr2 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3 1=trackleft 2=trackright
            5=engine 6=turret 4=gun
  2   1  crusaderaa2 destroyed   1 2 3 4 5 6 . . . 10
     parts: 3=body 10=shieldr2 1=trackleft 2=trackright 5=engine 6=turret 4=gun
  3   1  crusaderi broken        1 2 3 4 5 6 7 8 9 10 11 12
     parts: 3=body 6=turret 4=gun 5=engine 12=shieldr3 10=shieldr2 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3
            1=trackleft 2=trackright
  4   1  crusaderi destroyed     1 2 3 4 5 6 . . 9 . . 12
     parts: 3=body 6=turret 4=gun 5=engine 12=shieldr3 9=shieldl2 1=trackleft 2=trackright
  5   1  crusaderics broken      1 2 3 4 5 6 7 8 9 10 11 12
     parts: 3=body 6=turret 4=gun 5=engine 12=shieldr3 10=shieldr2 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3
            1=trackleft 2=trackright
  6   1  crusaderics destroyed   1 2 3 4 5 6 . . 9 . . 12
     parts: 3=body 6=turret 4=gun 5=engine 12=shieldr3 9=shieldl2 1=trackleft 2=trackright
  7   1  crusaderii broken       1 2 3 4 5 6 7 8 9 10 11 12
     parts: 3=body 6=turret 4=gun 5=engine 12=shieldr3 10=shieldr2 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3
            1=trackleft 2=trackright
  8   1  crusaderii destroyed    1 2 3 4 5 6 . . 9 . . 12
     parts: 3=body 6=turret 4=gun 5=engine 12=shieldr3 9=shieldl2 1=trackleft 2=trackright
  9   1  elefant broken          1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
 10   1  elefant destroyed       1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
 11   1  elefant_ger2 broken     1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
 12   1  elefant_ger2 destroyed  1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
 13   1  flammpz38 broken        1 2 3 4
     parts: 2=trackright 1=trackleft 3=body 4=gun
 14   1  flammpz38 destroyed     1 2 3 4
     parts: 2=trackright 1=trackleft 3=body 4=gun
 15   1  grant_m3 broken         1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun 5=engine
 16   1  grant_m3 destroyed      1 2 3 . 5
     parts: 1=trackleft 2=trackright 3=body 5=engine
 17   1  grant_m3r destroyed     1 2 3 . 5
     parts: 1=trackleft 2=trackright 3=body 5=engine
 18   1  grille broken           1 2 3 4 . 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun
 19   1  grille destroyed        1 2 3 4 . 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun
 20   1  ha-go broken            1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 5=engine 2=trackright
 21   1  ha-go destroyed         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 5=engine 2=trackright
 22   1  hetzer broken           1 2 3 4
     parts: 2=trackright 1=trackleft 3=body 4=gun
 23   1  hetzer destroyed        1 2 3 4
     parts: 2=trackright 1=trackleft 3=body 4=gun
 24   1  hetzer_ger2 broken      1 2 3 4 5
     parts: 3=body 5=engine 4=gun 2=trackright 1=trackleft
 25   1  hetzer_ger2 destroyed   1 2 3 4 5
     parts: 3=body 5=engine 4=gun 2=trackright 1=trackleft
 26   1  hetzer_ss destroyed     1 2 3 4
     parts: 2=trackright 1=trackleft 3=body 4=gun
 27   1  ho-i broken             1 2 3 4 5 6
     parts: 3=body 5=engine 1=trackleft 6=turret 4=gun 2=trackright
 28   1  ho-i destroyed          1 2 3 4 5 6
     parts: 3=body 5=engine 1=trackleft 6=turret 4=gun 2=trackright
 29   1  ho-ni1 broken           1 2 3 4 5 . . . . . . . 13
     parts: 3=body 4=gun 1=trackleft 2=trackright 5=engine 13=shield
 30   1  ho-ni1 destroyed        1 2 3 4 5 . . . . . . . 13
     parts: 3=body 4=gun 1=trackleft 2=trackright 5=engine 13=shield
 31   1  ho-ni2 broken           1 2 3 4 5 . . . . . . . 13
     parts: 3=body 4=gun 1=trackleft 2=trackright 5=engine 13=shield
```

### 115_parts_tank_05

Name: 115 Parts Tanks 05: ho-ni2 .. is3
Rows 32, placed objects 184, column pitch 455 units (22.8 m), 16 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  ho-ni2 destroyed        1 2 3 4 5 . . . . . . . 13
     parts: 3=body 4=gun 1=trackleft 2=trackright 5=engine 13=shield
  2   1  ho-ni_3 broken          1 2 3 4 5
     parts: 1=trackleft 3=body 4=gun 2=trackright 5=engine
  3   1  ho-ni_3 destroyed       1 2 3 4 5
     parts: 1=trackleft 3=body 4=gun 2=trackright 5=engine
  4   1  ho-ri broken            1 2 3 4 5
     parts: 3=body 5=engine 2=trackright 1=trackleft 4=gun
  5   1  ho-ri destroyed         1 2 3 4 5
     parts: 3=body 5=engine 2=trackright 1=trackleft 4=gun
  6   1  ho-ri_1 broken          1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
  7   1  ho-ri_1 destroyed       1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
  8   1  ho-ro broken            1 2 3 4 5 . . . . . . . 13
     parts: 3=body 1=trackleft 2=trackright 5=engine 13=shield 4=gun
  9   1  ho-ro destroyed         1 2 3 4 5 . . . . . . . 13
     parts: 3=body 1=trackleft 2=trackright 5=engine 13=shield 4=gun
 10   1  hummel broken           1 2 3 4 5
     parts: 2=trackright 1=trackleft 3=body 4=gun 5=engine
 11   1  hummel destroyed        1 2 3 4 5
     parts: 2=trackright 1=trackleft 3=body 4=gun 5=engine
 12   1  is1 broken              1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 13   1  is1 destroyed           1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 14   1  is122 broken            1 2 3 4 5 6
     parts: 1=trackleft 3=body 2=trackright 6=turret 4=gun 5=engine
 15   1  is122 destroyed         1 2 3 4 5 6
     parts: 1=trackleft 3=body 2=trackright 6=turret 4=gun 5=engine
 16   1  is122_guard broken      1 2 3 4 5 6
     parts: 1=trackleft 3=body 2=trackright 6=turret 4=gun 5=engine
 17   1  is122_guard destroyed   1 2 3 4 5 6
     parts: 1=trackleft 3=body 2=trackright 6=turret 4=gun 5=engine
 18   1  is1_guard broken        1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 19   1  is1_guard destroyed     1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 20   1  is2 broken              1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 21   1  is2 destroyed           1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 22   1  is2_44 broken           1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 23   1  is2_44 destroyed        1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 24   1  is2_elite broken        1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 25   1  is2_elite destroyed     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 26   1  is2_elite_44 broken     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 27   1  is2_elite_44 destroyed  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 28   1  is2_guard broken        1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 29   1  is2_guard destroyed     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 30   1  is2_guard_44 broken     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 31   1  is2_guard_44 destroyed  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 32   1  is3 broken              1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
```

### 116_parts_tank_06

Name: 116 Parts Tanks 06: is3 .. jagdpanzer_iv_ss
Rows 24, placed objects 192, column pitch 466.8 units (23.3 m), 16 columns per line, 1 strip.

```
row  st  entity                          cells
  1   1  is3 destroyed                   1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
  2   1  isu122 broken                   1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
  3   1  isu122 destroyed                1 2 3 . 5
     parts: 1=trackleft 2=trackright 3=body 5=engine
  4   1  isu122_44 broken                1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
  5   1  isu122_44 destroyed             1 2 3 . 5
     parts: 1=trackleft 2=trackright 3=body 5=engine
  6   1  isu122_guard broken             1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
  7   1  isu122_guard destroyed          1 2 3 . 5
     parts: 1=trackleft 2=trackright 3=body 5=engine
  8   1  isu122_guard_44 broken          1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 4=gun 5=engine
  9   1  isu122_guard_44 destroyed       1 2 3 . 5
     parts: 1=trackleft 2=trackright 3=body 5=engine
 10   1  isu152 broken                   1 2 3 4 5
     parts: 3=body 5=engine 4=gun 1=trackleft 2=trackright
 11   1  isu152 destroyed                1 2 3 . 5
     parts: 3=body 5=engine 1=trackleft 2=trackright
 12   1  isu152_guard broken             1 2 3 4 5
     parts: 3=body 5=engine 4=gun 1=trackleft 2=trackright
 13   1  isu152_guard destroyed          1 2 3 . 5
     parts: 3=body 5=engine 1=trackleft 2=trackright
 14   1  jagdpanther broken              1 2 3 4 5 . 7 8 9 10 11 12 13 14 15 16
     parts: 1=trackleft 2=trackright 3=body 5=engine 8=shieldl1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldl5
            7=shieldr1 10=shieldr2 12=shieldr3 15=shieldr4 16=shieldr5 4=gun
 15   1  jagdpanther destroyed           1 2 3 4 5 . . . 9 . . 12 13 14 15
     parts: 1=trackleft 2=trackright 3=body 5=engine 9=shieldl2 13=shieldl4 14=shieldl5 12=shieldr3 15=shieldr4 4=gun
 16   1  jagdpanther_ss destroyed        1 2 3 4 5 . . . 9 . . 12 13 14 15
     parts: 1=trackleft 2=trackright 3=body 5=engine 9=shieldl2 13=shieldl4 14=shieldl5 12=shieldr3 15=shieldr4 4=gun
 17   1  jagdpanther_vet broken          1 2 3 4 5 . 7 8 9 10 11 12 13 14 15 16
     parts: 1=trackleft 2=trackright 3=body 5=engine 8=shieldl1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldl5
            7=shieldr1 10=shieldr2 12=shieldr3 15=shieldr4 16=shieldr5 4=gun
 18   1  jagdpanther_vet destroyed       1 2 3 4 5 . . . 9 . . 12 13 14 15
     parts: 1=trackleft 2=trackright 3=body 5=engine 9=shieldl2 13=shieldl4 14=shieldl5 12=shieldr3 15=shieldr4 4=gun
 19   1  jagdpanzer_iv broken            1 2 3 4 5 . 7 8 9 10 11 12 13 14
     parts: 3=body 4=gun 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldr4 12=shieldr3 10=shieldr2
            2=trackright 1=trackleft 5=engine
 20   1  jagdpanzer_iv destroyed         1 2 3 4 5 . 7 8 9 10 11 12 13 14
     parts: 3=body 4=gun 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldr4 12=shieldr3 10=shieldr2
            2=trackright 1=trackleft 5=engine
 21   1  jagdpanzer_iv_l48 broken        1 2 3 4 5 . 7 . 9 . 11 12 13 14
     parts: 3=body 4=gun 7=shieldr1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldr4 12=shieldr3 2=trackright
            1=trackleft 5=engine
 22   1  jagdpanzer_iv_l48 destroyed     1 2 3 4 5 . 7 . 9 . 11 12 13 14
     parts: 3=body 4=gun 7=shieldr1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldr4 12=shieldr3 2=trackright
            1=trackleft 5=engine
 23   1  jagdpanzer_iv_l48_ss destroyed  1 2 3 4 5 . 7 . 9 . 11 12 13 14
     parts: 3=body 4=gun 7=shieldr1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldr4 12=shieldr3 2=trackright
            1=trackleft 5=engine
 24   1  jagdpanzer_iv_ss destroyed      1 2 3 4 5 . 7 8 9 10 11 12 13 14
     parts: 3=body 4=gun 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldr4 12=shieldr3 10=shieldr2
            2=trackright 1=trackleft 5=engine
```

### 117_parts_tank_07

Name: 117 Parts Tanks 07: jagdpanzer_iv_vet .. kv85_guard
Rows 31, placed objects 195, column pitch 451.5 units (22.6 m), 17 columns per line, 1 strip.

```
row  st  entity                       cells
  1   1  jagdpanzer_iv_vet broken     1 2 3 4 5 . 7 8 9 10 11 12 13 14
     parts: 3=body 4=gun 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldr4 12=shieldr3 10=shieldr2
            2=trackright 1=trackleft 5=engine
  2   1  jagdpanzer_iv_vet destroyed  1 2 3 4 5 . 7 8 9 10 11 12 13 14
     parts: 3=body 4=gun 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldr4 12=shieldr3 10=shieldr2
            2=trackright 1=trackleft 5=engine
  3   1  jagdtiger broken             1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 5=engine 4=gun
  4   1  jagdtiger destroyed          1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 5=engine 4=gun
  5   1  jagdtiger_ger2 broken        1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 5=engine 4=gun
  6   1  jagdtiger_ger2 destroyed     1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 5=engine 4=gun
  7   1  kblitz destroyed             1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
  8   1  ke-nu broken                 1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
  9   1  ke-nu destroyed              1 2 3 4 5 6
     parts: 3=body 1=trackleft 5=engine 6=turret 4=gun 2=trackright
 10   1  kv1 broken                   1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 11   1  kv1 destroyed                1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 12   1  kv1_40 broken                1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 13   1  kv1_40 destroyed             1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 14   1  kv1_41 broken                1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 15   1  kv1_41 destroyed             1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 16   1  kv1_42 broken                1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 17   1  kv1_42 destroyed             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 18   1  kv1_guard broken             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 19   1  kv1_guard destroyed          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 20   1  kv1s broken                  1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 21   1  kv1s destroyed               1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 22   1  kv1s_42 broken               1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 23   1  kv1s_42 destroyed            1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 24   1  kv1s_guard broken            1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 25   1  kv1s_guard destroyed         1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 26   1  kv2 broken                   1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun 5=engine
 27   1  kv2 destroyed                1 2 3 4 . 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun
 28   1  kv85 broken                  1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 29   1  kv85 destroyed               1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 30   1  kv85_guard broken            1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 31   1  kv85_guard destroyed         1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
```

### 118_parts_tank_08

Name: 118 Parts Tanks 08: kv8_41 .. m24
Rows 33, placed objects 191, column pitch 369.9 units (18.5 m), 20 columns per line, 1 strip.

```
row  st  entity                      cells
  1   1  kv8_41 broken               1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
  2   1  kv8_41 destroyed            1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
  3   1  l335 broken                 1 2 3 . 5
     parts: 3=body 2=trackright 1=trackleft 5=engine
  4   1  l335 destroyed              1 2 3 . 5
     parts: 3=body 2=trackright 1=trackleft 5=engine
  5   1  l335c broken                1 2 3 4 5
     parts: 3=body 4=gun 2=trackright 1=trackleft 5=engine
  6   1  l335c destroyed             1 2 3 4 5
     parts: 3=body 4=gun 2=trackright 1=trackleft 5=engine
  7   1  l35lf broken                1 2 3 . 5
     parts: 3=body 2=trackright 1=trackleft 5=engine
  8   1  l35lf destroyed             1 2 3 . 5
     parts: 3=body 2=trackright 1=trackleft 5=engine
  9   1  lvt4 broken                 1 2 3 4 . 6
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft
 10   1  lvt4 destroyed              . . 3 . . 6
     parts: 3=body 6=turret
 11   1  m10wolverine broken         1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 12   1  m10wolverine destroyed      1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 13   1  m10wolverine_42 broken      1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 14   1  m10wolverine_42 destroyed   1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 15   1  m10wolverine_eng broken     1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 16   1  m10wolverine_eng destroyed  1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 17   1  m1139 broken                1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 4=gun 6=turret
 18   1  m1139 destroyed             1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 4=gun 6=turret
 19   1  m12gmc broken               1 2 3 4
     parts: 3=body 4=gun 1=trackleft 2=trackright
 20   1  m12gmc destroyed            1 2 3 4
     parts: 3=body 4=gun 1=trackleft 2=trackright
 21   1  m12gmc_vet broken           1 2 3 4
     parts: 3=body 4=gun 1=trackleft 2=trackright
 22   1  m12gmc_vet destroyed        1 2 3 4
     parts: 3=body 4=gun 1=trackleft 2=trackright
 23   1  m149 broken                 1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 24   1  m149 destroyed              1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 25   1  m149_vet destroyed          1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 26   1  m15_contraereo broken       1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun 5=engine
 27   1  m15_contraereo destroyed    1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun 5=engine
 28   1  m18 broken                  1 2 3 4 5 6 7 8 9 10 11 12 13 14
     parts: 3=body 1=trackleft 6=turret 4=gun 2=trackright 8=shieldl1 9=shieldl2 7=shieldr1 10=shieldr2 5=engine
            11=shieldl3 13=shieldl4 12=shieldr3 14=shieldr4
 29   1  m18 destroyed               1 2 3 4 5 6 7 8 9 10 11 12 13 14
     parts: 3=body 1=trackleft 6=turret 4=gun 2=trackright 8=shieldl1 9=shieldl2 7=shieldr1 10=shieldr2 5=engine
            11=shieldl3 13=shieldl4 12=shieldr3 14=shieldr4
 30   1  m19 broken                  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 31   1  m19 destroyed               1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 32   1  m24 broken                  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 33   1  m24 destroyed               1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
```

### 119_parts_tank_09

Name: 119 Parts Tanks 09: m26_pershing .. m4a3_105
Rows 32, placed objects 195, column pitch 392.7 units (19.6 m), 19 columns per line, 1 strip.

```
row  st  entity                      cells
  1   1  m26_pershing broken         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  2   1  m26_pershing destroyed      1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  3   1  m26_pershing_vet broken     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  4   1  m26_pershing_vet destroyed  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  5   1  m26e4 broken                1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  6   1  m26e4 destroyed             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  7   1  m26e4_ace destroyed         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  8   1  m36 broken                  1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
  9   1  m36 destroyed               1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 10   1  m36_vet broken              1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 11   1  m36_vet destroyed           1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 12   1  m36b1 broken                1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 5=engine 7=shieldr1 8=shieldl1 1=trackleft 2=trackright
 13   1  m36b1 destroyed             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 14   1  m3grant broken              1 2 3 4 5 6 . . . . . . 13
     parts: 3=body 5=engine 13=gun2 6=turret 4=gun 1=trackleft 2=trackright
 15   1  m3grant destroyed           1 2 3 4 5 6 . . . . . . 13
     parts: 3=body 5=engine 13=gun2 6=turret 4=gun 1=trackleft 2=trackright
 16   1  m3stuart_early broken       1 2 3 4 . 6
     parts: 2=trackright 3=body 6=turret 4=gun 1=trackleft
 17   1  m3stuart_early destroyed    1 2 3 4 . 6
     parts: 2=trackright 3=body 6=turret 4=gun 1=trackleft
 18   1  m3stuart_eng destroyed      1 2 3 4 . 6
     parts: 2=trackright 3=body 6=turret 4=gun 1=trackleft
 19   1  m4a1 broken                 1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 20   1  m4a1 destroyed              1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 21   1  m4a1_76w broken             1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 22   1  m4a1_76w destroyed          1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 23   1  m4a1_76w_eng broken         1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 24   1  m4a1_76w_eng destroyed      1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 25   1  m4a1_eng broken             1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 26   1  m4a1_eng destroyed          1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 27   1  m4a2 broken                 1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 28   1  m4a2 destroyed              1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 29   1  m4a2_76w broken             1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 30   1  m4a2_76w destroyed          1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
 31   1  m4a3_105 broken             1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 5=engine 7=shieldr1 8=shieldl1 2=trackright 1=trackleft
 32   1  m4a3_105 destroyed          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 2=trackright 1=trackleft
```

### 120_parts_tank_10

Name: 120 Parts Tanks 10: m4a3_75 .. m4a4_firefly_vet
Rows 31, placed objects 196, column pitch 383.4 units (19.2 m), 20 columns per line, 1 strip.

```
row  st  entity                            cells
  1   1  m4a3_75 broken                    1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 5=engine 7=shieldr1 8=shieldl1 1=trackleft 2=trackright
  2   1  m4a3_75 destroyed                 1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  3   1  m4a3_zippo broken                 1 2 3 . 5 6 7 8
     parts: 3=body 5=engine 7=shieldr1 8=shieldl1 2=trackright 1=trackleft 6=turret
  4   1  m4a3_zippo destroyed              1 2 3 . 5 6
     parts: 3=body 5=engine 2=trackright 1=trackleft 6=turret
  5   1  m4a3c broken                      1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 5=engine 7=shieldr1 8=shieldl1 1=trackleft 2=trackright
  6   1  m4a3c destroyed                   1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  7   1  m4a3e2_jumbo broken               1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 8=shieldl1 7=shieldr1
  8   1  m4a3e2_jumbo destroyed            1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  9   1  m4a3e2_jumbo_76 broken            1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 10   1  m4a3e2_jumbo_76 destroyed         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 11   1  m4a3e2_jumbo_76_vet broken        1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 12   1  m4a3e2_jumbo_76_vet destroyed     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 13   1  m4a3e8 broken                     1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 5=engine 7=shieldr1 8=shieldl1 2=trackright 1=trackleft
 14   1  m4a3e8 destroyed                  1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 5=engine 7=shieldr1 8=shieldl1 2=trackright 1=trackleft
 15   1  m4a3e8_fury broken                1 2 3 4 5 6 7 8 9 10
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 10=shieldr2 9=shieldl2 8=shieldl1 7=shieldr1 5=engine
 16   1  m4a3e8_fury destroyed             . . 3 . . 6
     parts: 3=body 6=turret
 17   1  m4a3m broken                      1 2 3 . 5
     parts: 3=body 1=trackleft 2=trackright 5=engine
 18   1  m4a3m destroyed                   1 2 3 . 5
     parts: 3=body 1=trackleft 2=trackright 5=engine
 19   1  m4a3m_eng broken                  1 2 3 . 5
     parts: 3=body 1=trackleft 2=trackright 5=engine
 20   1  m4a3m_eng destroyed               1 2 3 . 5
     parts: 3=body 1=trackleft 2=trackright 5=engine
 21   1  m4a3m_eng_single destroyed        1 2 3 . 5
     parts: 3=body 1=trackleft 2=trackright 5=engine
 22   1  m4a4 broken                       1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 7=shieldr1 8=shieldl1 5=engine
 23   1  m4a4 destroyed                    1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 24   1  m4a4_firefly broken               1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 7=shieldr1 8=shieldl1 5=engine
 25   1  m4a4_firefly destroyed            1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 26   1  m4a4_firefly_elite_gun broken     1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 7=shieldr1 8=shieldl1 5=engine
 27   1  m4a4_firefly_elite_gun destroyed  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 28   1  m4a4_firefly_tulip broken         1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 7=shieldr1 8=shieldl1 5=engine
 29   1  m4a4_firefly_tulip destroyed      1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 30   1  m4a4_firefly_vet broken           1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 7=shieldr1 8=shieldl1 5=engine
 31   1  m4a4_firefly_vet destroyed        1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
```

### 121_parts_tank_11

Name: 121 Parts Tanks 11: m4a4_tulip .. mk4
Rows 33, placed objects 196, column pitch 349.8 units (17.5 m), 22 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  m4a4_tulip broken       1 2 3 4 5 6 7 8
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 7=shieldr1 8=shieldl1 5=engine
  2   1  m4a4_tulip destroyed    1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  3   1  m4sherman broken        1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
  4   1  m4sherman destroyed     1 2 3 4 5 6
     parts: 3=body 2=trackright 5=engine 1=trackleft 6=turret 4=gun
  5   1  m5a1 broken             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 2=trackright 1=trackleft
  6   1  m5a1 destroyed          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 2=trackright 1=trackleft
  7   1  m5a1_eng broken         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 2=trackright 1=trackleft
  8   1  m5a1_eng destroyed      1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 2=trackright 1=trackleft
  9   1  m7 broken               1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 10   1  m7 destroyed            1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 11   1  m7518 broken            1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 5=engine 4=gun
 12   1  m7518 destroyed         1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 5=engine 4=gun
 13   1  m7_eng broken           1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 14   1  m7_eng destroyed        1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 15   1  m8 broken               1 2 3 4 . 6
     parts: 2=trackright 3=body 6=turret 4=gun 1=trackleft
 16   1  m8 destroyed            1 2 3 4 . 6
     parts: 2=trackright 3=body 6=turret 4=gun 1=trackleft
 17   1  m9053 broken            1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 18   1  m9053 destroyed         1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 19   1  m9053_vet destroyed     1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 20   1  marder_3h broken        1 2 3 4 5
     parts: 2=trackright 1=trackleft 3=body 4=gun 5=engine
 21   1  marder_3h destroyed     1 2 3 4 5
     parts: 2=trackright 1=trackleft 3=body 4=gun 5=engine
 22   1  marder_3m broken        1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 23   1  marder_3m destroyed     1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 24   1  marder_3m_ss destroyed  1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 25   1  matildamk1 broken       1 2 3 4 5 6
     parts: 3=body 5=engine 1=trackleft 2=trackright 6=turret 4=gun
 26   1  matildamk1 destroyed    1 2 3 4 5 6
     parts: 3=body 5=engine 1=trackleft 2=trackright 6=turret 4=gun
 27   1  mk2a broken             1 2 3 4 5 6
     parts: 3=body 5=engine 6=turret 4=gun 2=trackright 1=trackleft
 28   1  mk2a destroyed          1 2 3 4 5 6
     parts: 3=body 5=engine 6=turret 4=gun 2=trackright 1=trackleft
 29   1  mk3 broken              1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 30   1  mk3 destroyed           1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 31   1  mk3_43 broken           1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 32   1  mk3_43 destroyed        1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine
 33   1  mk4 broken              1 2 3 4 5 6 . . 9 10
     parts: 3=body 10=shieldr2 6=turret 4=gun 5=engine 1=trackleft 2=trackright 9=shieldl2
```

### 122_parts_tank_12

Name: 122 Parts Tanks 12: mk4 .. pz1_ger2
Rows 31, placed objects 193, column pitch 483.5 units (24.2 m), 15 columns per line, 1 strip.

```
row  st  entity                         cells
  1   1  mk4 destroyed                  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  2   1  mk4_42 broken                  1 2 3 4 5 6 . . 9 10
     parts: 3=body 10=shieldr2 6=turret 4=gun 5=engine 1=trackleft 2=trackright 9=shieldl2
  3   1  mk4_42 destroyed               1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  4   1  mk6 broken                     1 2 3 4 5 6 7 8 9 10 11 12
     parts: 3=body 6=turret 4=gun 12=shieldr3 10=shieldr2 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3 1=trackleft
            2=trackright 5=engine
  5   1  mk6 destroyed                  1 2 3 4 5 6 . . 9 . . 12
     parts: 3=body 6=turret 4=gun 12=shieldr3 9=shieldl2 1=trackleft 2=trackright 5=engine
  6   1  mk6_42 broken                  1 2 3 4 5 6 7 8 9 10 11 12
     parts: 3=body 6=turret 4=gun 12=shieldr3 10=shieldr2 7=shieldr1 8=shieldl1 9=shieldl2 11=shieldl3 1=trackleft
            2=trackright 5=engine
  7   1  mk6_42 destroyed               1 2 3 4 5 6 . . 9 . . 12
     parts: 3=body 6=turret 4=gun 12=shieldr3 9=shieldl2 1=trackleft 2=trackright 5=engine
  8   1  mk7 broken                     1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
  9   1  mk7 destroyed                  1 2 3 . 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret
 10   1  mk7_43 broken                  1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 11   1  mk7_43 destroyed               1 2 3 . 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret
 12   1  nashorn broken                 1 2 3 4
     parts: 1=trackleft 2=trackright 3=body 4=gun
 13   1  nashorn destroyed              1 2 3 4
     parts: 1=trackleft 2=trackright 3=body 4=gun
 14   1  nashorn_ger2 broken            1 2 3 4
     parts: 1=trackleft 2=trackright 3=body 4=gun
 15   1  nashorn_ger2 destroyed         1 2 3 4
     parts: 1=trackleft 2=trackright 3=body 4=gun
 16   1  nashorn_ss destroyed           1 2 3 4
     parts: 1=trackleft 2=trackright 3=body 4=gun
 17   1  nimrod broken                  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine
 18   1  nimrod destroyed               . . 3 . . 6
     parts: 3=body 6=turret
 19   1  ostwind broken                 1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 20   1  ostwind destroyed              1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 21   1  ostwind_ger2 broken            1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 22   1  ostwind_ger2 destroyed         1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 5=engine 6=turret 4=gun
 23   1  ot34_2 broken                  1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 24   1  ot34_2 destroyed               1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
 25   1  ot_t34_3 destroyed             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 26   1  p40 broken                     1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 27   1  p40 destroyed                  1 2 3 4 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret 4=gun
 28   1  panther5g_hungarian destroyed  1 2 3 4 5 6 . . 9 . . 12 13 14 15
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 12=shieldr3 13=shieldr4 9=shieldl2 14=shieldl4
            15=shieldl5
 29   1  pz1 broken                     1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 30   1  pz1 destroyed                  1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
 31   1  pz1_ger2 broken                1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
```

### 123_parts_tank_13

Name: 123 Parts Tanks 13: pz1_ger2 .. pz3f
Rows 24, placed objects 186, column pitch 530.9 units (26.5 m), 14 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  pz1_ger2 destroyed      1 2 3 4 5 6
     parts: 1=trackleft 3=body 6=turret 4=gun 5=engine 2=trackright
  2   1  pz1b broken             1 2 3 . 5 6
     parts: 3=body 5=engine 1=trackleft 6=turret 2=trackright
  3   1  pz1b destroyed          1 2 3 . 5 6
     parts: 3=body 5=engine 1=trackleft 6=turret 2=trackright
  4   1  pz1b_ger2 broken        1 2 3 . 5 6
     parts: 3=body 5=engine 1=trackleft 6=turret 2=trackright
  5   1  pz1b_ger2 destroyed     1 2 3 . 5 6
     parts: 3=body 5=engine 1=trackleft 6=turret 2=trackright
  6   1  pz2f broken             1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 6=turret 4=gun 5=engine
  7   1  pz2f destroyed          1 2 3 4 5 6
     parts: 3=body 1=trackleft 2=trackright 6=turret 4=gun 5=engine
  8   1  pz2l broken             1 2 3 . 5 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 5=engine
  9   1  pz2l destroyed          1 2 3 . 5 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 5=engine
 10   1  pz3 broken              1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 11   1  pz3 destroyed           1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 12   1  pz3_ger2 broken         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 13   1  pz3_ger2 destroyed      1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 14   1  pz3_l broken            1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 15   1  pz3_l destroyed         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 16   1  pz3_m broken            1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 7=shieldr1 10=shieldr2 12=shieldr3 13=shieldr4
            14=shieldr5 15=shieldr6 16=shieldl6 17=shieldl5 18=shieldl4 11=shieldl3 9=shieldl2 8=shieldl1 19=shieldr9
            20=shieldl8 21=shieldr7
 17   1  pz3_m destroyed         1 2 3 4 5 6 . . . 10 . . 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 10=shieldr2 13=shieldr4 14=shieldl4 15=shieldr9
            16=shieldl8 17=shieldr7
 18   1  pz3_m_flamer broken     1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 7=shieldr1 10=shieldr2 12=shieldr3 13=shieldr4
            14=shieldr5 15=shieldr6 16=shieldl6 17=shieldl5 18=shieldl4 11=shieldl3 9=shieldl2 8=shieldl1 19=shieldr9
            20=shieldl8 21=shieldr7
 19   1  pz3_m_flamer destroyed  1 2 3 4 5 6 . . . 10 . . 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 10=shieldr2 13=shieldr4 14=shieldl4 15=shieldr9
            16=shieldl8 17=shieldr7
 20   1  pz3_m_ss destroyed      1 2 3 4 5 6 . . . 10 . . 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 10=shieldr2 13=shieldr4 14=shieldl4 15=shieldr9
            16=shieldl8 17=shieldr7
 21   1  pz3e broken             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 22   1  pz3e destroyed          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 23   1  pz3f broken             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 24   1  pz3f destroyed          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
```

### 124_parts_tank_14

Name: 124 Parts Tanks 14: pz3f_ger2 .. pz4g_ger2
Rows 23, placed objects 182, column pitch 500.6 units (25 m), 15 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  pz3f_ger2 broken     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  2   1  pz3f_ger2 destroyed  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  3   1  pz3j broken          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  4   1  pz3j destroyed       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
  5   1  pz3m broken          1 2 3 . 5
     parts: 3=body 5=engine 2=trackright 1=trackleft
  6   1  pz3m destroyed       1 2 3 . 5
     parts: 3=body 5=engine 2=trackright 1=trackleft
  7   1  pz3n broken          1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 7=shieldr1 10=shieldr2 12=shieldr3 13=shieldr4
            14=shieldr5 15=shieldr6 16=shieldl6 17=shieldl5 18=shieldl4 11=shieldl3 9=shieldl2 8=shieldl1 19=shieldr9
            20=shieldl8 21=shieldr7
  8   1  pz3n destroyed       1 2 3 4 5 6 . . . 10 . . 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 10=shieldr2 13=shieldr4 14=shieldl4 15=shieldr9
            16=shieldl8 17=shieldr7
  9   1  pz3n_42 broken       1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 7=shieldr1 10=shieldr2 12=shieldr3 13=shieldr4
            14=shieldr5 15=shieldr6 16=shieldl6 17=shieldl5 18=shieldl4 11=shieldl3 9=shieldl2 8=shieldl1 19=shieldr9
            20=shieldl8 21=shieldr7
 10   1  pz3n_42 destroyed    1 2 3 4 5 6 . . . 10 . . 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 10=shieldr2 13=shieldr4 14=shieldl4 15=shieldr9
            16=shieldl8 17=shieldr7
 11   1  pz3n_ss destroyed    1 2 3 4 5 6 . . . 10 . . 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 10=shieldr2 13=shieldr4 14=shieldl4 15=shieldr9
            16=shieldl8 17=shieldr7
 12   1  pz4d broken          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 13   1  pz4d destroyed       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 14   1  pz4e broken          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 15   1  pz4e destroyed       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 16   1  pz4f broken          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 17   1  pz4f destroyed       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 18   1  pz4g broken          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 19   1  pz4g destroyed       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 20   1  pz4g_42 broken       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 21   1  pz4g_42 destroyed    1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 22   1  pz4g_ger2 broken     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 23   1  pz4g_ger2 destroyed  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
```

### 125_parts_tank_15

Name: 125 Parts Tanks 15: pz4h .. pz5d
Rows 14, placed objects 191, column pitch 650 units (32.5 m), 11 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  pz4h broken          1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 9=shieldl2 11=shieldl3 13=shieldl5 14=shieldl4
            8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 15=shieldr4 16=shieldr5
  2   1  pz4h destroyed       1 2 3 4 5 6 . 8 . . 11 12 13 14
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 11=shieldl3 13=shieldl4 8=shieldl1 12=shieldr3
            14=shieldr5
  3   1  pz4h_ger2 broken     1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 9=shieldl2 11=shieldl3 13=shieldl5 14=shieldl4
            8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 15=shieldr4 16=shieldr5
  4   1  pz4h_ger2 destroyed  1 2 3 4 5 6 . 8 . . 11 12 13 14
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 11=shieldl3 13=shieldl4 8=shieldl1 12=shieldr3
            14=shieldr5
  5   1  pz4h_vet broken      1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 9=shieldl2 11=shieldl3 13=shieldl5 14=shieldl4
            8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 15=shieldr4 16=shieldr5
  6   1  pz4h_vet destroyed   1 2 3 4 5 6 . 8 . . 11 12 13 14
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 11=shieldl3 13=shieldl4 8=shieldl1 12=shieldr3
            14=shieldr5
  7   1  pz4j broken          1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 9=shieldl2 11=shieldl3 13=shieldl5 14=shieldl4
            8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 15=shieldr4 16=shieldr5
  8   1  pz4j destroyed       1 2 3 4 5 6 . 8 . . 11 12 13 14
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 11=shieldl3 13=shieldl4 8=shieldl1 12=shieldr3
            14=shieldr5
  9   1  pz4j_vet broken      1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 9=shieldl2 11=shieldl3 13=shieldl5 14=shieldl4
            8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 15=shieldr4 16=shieldr5
 10   1  pz4j_vet destroyed   1 2 3 4 5 6 . 8 . . 11 12 13 14
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine 11=shieldl3 13=shieldl4 8=shieldl1 12=shieldr3
            14=shieldr5
 11   1  pz5a broken          1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 8=shieldl1 7=shieldr1 5=engine 1=trackleft 2=trackright 10=shieldr2 12=shieldr3
            13=shieldr5 14=shieldr4 9=shieldl2 11=shieldl3 15=shieldl4 16=shieldl5 17=shieldl6
 12   1  pz5a destroyed       1 2 3 4 5 6 . . 9 . . 12 13 14 15
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 12=shieldr3 13=shieldr4 9=shieldl2 14=shieldl4
            15=shieldl5
 13   1  pz5d broken          1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 8=shieldl1 7=shieldr1 5=engine 1=trackleft 2=trackright 10=shieldr2 12=shieldr3
            13=shieldr5 14=shieldr4 9=shieldl2 11=shieldl3 15=shieldl4 16=shieldl5 17=shieldl6
 14   1  pz5d destroyed       1 2 3 4 5 6 . . 9 . . 12 13 14 15
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 12=shieldr3 13=shieldr4 9=shieldl2 14=shieldl4
            15=shieldl5
```

### 126_parts_tank_16

Name: 126 Parts Tanks 16: pz5g .. pz6bh_ger2
Rows 13, placed objects 190, column pitch 483.5 units (24.2 m), 15 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  pz5g broken             1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 8=shieldl1 7=shieldr1 5=engine 1=trackleft 2=trackright 10=shieldr2 12=shieldr3
            13=shieldr5 14=shieldr4 9=shieldl2 11=shieldl3 15=shieldl4 16=shieldl5 17=shieldl6
  2   1  pz5g destroyed          1 2 3 4 5 6 . . 9 . . 12 13 14 15
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 12=shieldr3 13=shieldr4 9=shieldl2 14=shieldl4
            15=shieldl5
  3   1  pz5g_ace broken         1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 8=shieldl1 7=shieldr1 5=engine 1=trackleft 2=trackright 10=shieldr2 12=shieldr3
            13=shieldr5 14=shieldr4 9=shieldl2 11=shieldl3 15=shieldl4 16=shieldl5 17=shieldl6
  4   1  pz5g_ace destroyed      1 2 3 4 5 6 . . 9 . . 12 13 14 15
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 12=shieldr3 13=shieldr4 9=shieldl2 14=shieldl4
            15=shieldl5
  5   1  pz5g_ger2 broken        1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 8=shieldl1 7=shieldr1 5=engine 1=trackleft 2=trackright 10=shieldr2 12=shieldr3
            13=shieldr5 14=shieldr4 9=shieldl2 11=shieldl3 15=shieldl4 16=shieldl5 17=shieldl6
  6   1  pz5g_ger2 destroyed     1 2 3 4 5 6 . . 9 . . 12 13 14 15
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 12=shieldr3 13=shieldr4 9=shieldl2 14=shieldl4
            15=shieldl5
  7   1  pz5g_veteran broken     1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17
     parts: 3=body 6=turret 4=gun 8=shieldl1 7=shieldr1 5=engine 1=trackleft 2=trackright 10=shieldr2 12=shieldr3
            13=shieldr5 14=shieldr4 9=shieldl2 11=shieldl3 15=shieldl4 16=shieldl5 17=shieldl6
  8   1  pz5g_veteran destroyed  1 2 3 4 5 6 . . 9 . . 12 13 14 15
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright 12=shieldr3 13=shieldr4 9=shieldl2 14=shieldl4
            15=shieldl5
  9   1  pz6bh broken            1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl7 14=shieldl6 15=shieldl5 16=shieldl4
            11=shieldl3 9=shieldl2 8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 17=shieldr4 18=shieldr5 19=shieldr6
            20=shieldr7
 10   1  pz6bh destroyed         1 2 3 4 5 6 . . 9 . . . 13 14
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl5 9=shieldl2 14=shieldr4
 11   1  pz6bh_ace broken        1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl7 14=shieldl6 15=shieldl5 16=shieldl4
            11=shieldl3 9=shieldl2 8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 17=shieldr4 18=shieldr5 19=shieldr6
            20=shieldr7
 12   1  pz6bh_ace destroyed     1 2 3 4 5 6 . . 9 . . . 13 14
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl5 9=shieldl2 14=shieldr4
 13   1  pz6bh_ger2 broken       1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl7 14=shieldl6 15=shieldl5 16=shieldl4
            11=shieldl3 9=shieldl2 8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 17=shieldr4 18=shieldr5 19=shieldr6
            20=shieldr7
```

### 127_parts_tank_17

Name: 127 Parts Tanks 17: pz6bh_ger2 .. pzkpfw38t_b
Rows 18, placed objects 200, column pitch 391.2 units (19.6 m), 19 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  pz6bh_ger2 destroyed      1 2 3 4 5 6 . . 9 . . . 13 14
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl5 9=shieldl2 14=shieldr4
  2   1  pz6bh_ss destroyed        1 2 3 4 5 6 . . 9 . . . 13 14
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl5 9=shieldl2 14=shieldr4
  3   1  pz6bh_vet broken          1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl7 14=shieldl6 15=shieldl5 16=shieldl4
            11=shieldl3 9=shieldl2 8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 17=shieldr4 18=shieldr5 19=shieldr6
            20=shieldr7
  4   1  pz6bh_vet destroyed       1 2 3 4 5 6 . . 9 . . . 13 14
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl5 9=shieldl2 14=shieldr4
  5   1  pz6e broken               1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldl5
            15=shieldl6 10=shieldr2 12=shieldr3 16=shieldr4 17=shieldr5 18=shieldr6 8=shieldl1 7=shieldr1
  6   1  pz6e destroyed            1 2 3 4 5 6 . 8 . 10 . . 13
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 13=shieldl5 10=shieldr2 8=shieldl1
     fault: F1 [V] columns 1 2 3 4 5 6 8 10 13: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert
            failed: invalid bounding box", wreck also enumerator bones not found)
  7   1  pz6e_ace broken           1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldl5
            15=shieldl6 10=shieldr2 12=shieldr3 16=shieldr4 17=shieldr5 18=shieldr6 8=shieldl1 7=shieldr1
  8   1  pz6e_ace destroyed        1 2 3 4 5 6 . 8 . 10 . . 13
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 13=shieldl5 10=shieldr2 8=shieldl1
  9   1  pz6e_ger2 broken          1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldl5
            15=shieldl6 10=shieldr2 12=shieldr3 16=shieldr4 17=shieldr5 18=shieldr6 8=shieldl1 7=shieldr1
 10   1  pz6e_ger2 destroyed       1 2 3 4 5 6 . 8 . 10 . . 13
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 13=shieldl5 10=shieldr2 8=shieldl1
     fault: F1 [V] columns 1 2 3 4 5 6 8 10 13: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert
            failed: invalid bounding box", wreck also enumerator bones not found)
 11   1  pz6e_hun destroyed        1 2 3 4 5 6 . 8 . 10 . . 13
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 13=shieldl5 10=shieldr2 8=shieldl1
     fault: F1 [V] columns 1 2 3 4 5 6 8 10 13: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert
            failed: invalid bounding box", wreck also enumerator bones not found)
 12   1  pz6e_hun_vet destroyed    1 2 3 4 5 6 . 8 . 10 . . 13
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 13=shieldl5 10=shieldr2 8=shieldl1
     fault: F1 [V] columns 1 2 3 4 5 6 8 10 13: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert
            failed: invalid bounding box", wreck also enumerator bones not found)
 13   1  pz6e_hungarian destroyed  1 2 3 4 5 6 . 8 . 10 . . 13
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 13=shieldl5 10=shieldr2 8=shieldl1
     fault: F1 [V] columns 1 2 3 4 5 6 8 10 13: Tiger pz6e_xx view: the vehicle is invisible ("eViewPyramid::Insert
            failed: invalid bounding box", wreck also enumerator bones not found)
 14   1  pz6h broken               1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 8=shieldl1 9=shieldl2 11=shieldl3 13=shieldl4
            14=shieldl5 15=shieldl6 7=shieldr1 10=shieldr2 12=shieldr3 16=shieldr4 17=shieldr5 18=shieldr6
 15   1  pz6h destroyed            1 2 3 4 5 6 . 8 . 10 . . 13
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 8=shieldl1 13=shieldl5 10=shieldr2
 16   1  pzkpfw38t_aufk destroyed  1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 5=engine 6=turret 4=gun
 17   1  pzkpfw38t_b broken        1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 5=engine 6=turret 4=gun
 18   1  pzkpfw38t_b destroyed     1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 5=engine 6=turret 4=gun
```

### 128_parts_tank_18

Name: 128 Parts Tanks 18: pzkpfw756 .. stug3g_vet
Rows 24, placed objects 186, column pitch 472.7 units (23.6 m), 16 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  pzkpfw756 broken        1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  2   1  pzkpfw756 destroyed     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
  3   1  sdkfz138_1 broken       1 2 3 4 5
     parts: 3=body 5=engine 1=trackleft 2=trackright 4=gun
  4   1  sdkfz138_1 destroyed    1 2 3 4 5
     parts: 3=body 5=engine 1=trackleft 2=trackright 4=gun
  5   1  sdkfz182b broken        1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl7 14=shieldl6 15=shieldl5 16=shieldl4
            11=shieldl3 9=shieldl2 8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3 17=shieldr4 18=shieldr5 19=shieldr6
            20=shieldr7
  6   1  sdkfz182b destroyed     1 2 3 4 5 6 . . 9 . . . 13 14
     parts: 2=trackright 1=trackleft 3=body 6=turret 4=gun 5=engine 13=shieldl5 9=shieldl2 14=shieldr4
  7   1  sig33b broken           1 2 3 4 5
     parts: 3=body 5=engine 4=gun 1=trackleft 2=trackright
  8   1  sig33b destroyed        1 2 3 4 5
     parts: 3=body 5=engine 4=gun 1=trackleft 2=trackright
  9   1  ss-d broken             1 2 3 . 5
     parts: 3=body 5=engine 1=trackleft 2=trackright
 10   1  ss-d destroyed          1 2 3 . 5
     parts: 3=body 5=engine 1=trackleft 2=trackright
 11   1  ss-ki destroyed         1 2 3 . 5
     parts: 3=body 5=engine 1=trackleft 2=trackright
 12   1  ss-ki_single destroyed  1 2 3 . 5
     parts: 3=body 5=engine 1=trackleft 2=trackright
 13   1  stug3e broken           1 2 3 4
     parts: 3=body 1=trackleft 2=trackright 4=gun
 14   1  stug3e destroyed        1 2 3 4
     parts: 3=body 1=trackleft 2=trackright 4=gun
 15   1  stug3f broken           1 2 3 4 5
     parts: 3=body 4=gun 1=trackleft 2=trackright 5=engine
 16   1  stug3f destroyed        1 2 3 4 5
     parts: 3=body 4=gun 1=trackleft 2=trackright 5=engine
 17   1  stug3f_8 broken         1 2 3 4 5
     parts: 3=body 4=gun 1=trackleft 2=trackright 5=engine
 18   1  stug3f_8 destroyed      1 2 3 4 5
     parts: 3=body 4=gun 1=trackleft 2=trackright 5=engine
 19   1  stug3g broken           1 2 3 4 5 . 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 1=trackleft 2=trackright 5=engine 13=shieldl5 14=shieldr4 12=shieldr3 10=shieldr2 7=shieldr1
            15=shieldl4 11=shieldl3 9=shieldl2 8=shieldl1 16=shieldr5 4=gun
 20   1  stug3g destroyed        1 2 3 4 5 . 7 8 . . 11 12 13 14 15
     parts: 3=body 1=trackleft 2=trackright 5=engine 13=shieldl5 12=shieldr3 7=shieldr1 14=shieldl4 11=shieldl3
            8=shieldl1 15=shieldr5 4=gun
 21   1  stug3g_ace broken       1 2 3 4 5 . 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 1=trackleft 2=trackright 5=engine 13=shieldl5 14=shieldr4 12=shieldr3 10=shieldr2 7=shieldr1
            15=shieldl4 11=shieldl3 9=shieldl2 8=shieldl1 16=shieldr5 4=gun
 22   1  stug3g_ace destroyed    1 2 3 4 5 . 7 8 . . 11 12 13 14 15
     parts: 3=body 1=trackleft 2=trackright 5=engine 13=shieldl5 12=shieldr3 7=shieldr1 14=shieldl4 11=shieldl3
            8=shieldl1 15=shieldr5 4=gun
 23   1  stug3g_vet broken       1 2 3 4 5 . 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 1=trackleft 2=trackright 5=engine 13=shieldl5 14=shieldr4 12=shieldr3 10=shieldr2 7=shieldr1
            15=shieldl4 11=shieldl3 9=shieldl2 8=shieldl1 16=shieldr5 4=gun
 24   1  stug3g_vet destroyed    1 2 3 4 5 . 7 8 . . 11 12 13 14 15
     parts: 3=body 1=trackleft 2=trackright 5=engine 13=shieldl5 12=shieldr3 7=shieldr1 14=shieldl4 11=shieldl3
            8=shieldl1 15=shieldr5 4=gun
```

### 129_parts_tank_19

Name: 129 Parts Tanks 19: stug4g .. stug4g
Rows 1, placed objects 15, column pitch 574.2 units (28.7 m), 13 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  stug4g broken  1 2 3 4 5 . 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 9=shieldl2 11=shieldl3 13=shieldl5 14=shieldl4 8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3
            15=shieldr4 16=shieldr5 4=gun 1=trackleft 2=trackright 5=engine
```

### 130_parts_tank_20

Name: 130 Parts Tanks 20: stug4g .. stug4g
Rows 1, placed objects 10, column pitch 574.2 units (28.7 m), 13 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  stug4g destroyed  1 2 3 4 5 . . 8 . . 11 12 13 14
     parts: 3=body 11=shieldl3 13=shieldl4 8=shieldl1 12=shieldr3 14=shieldr5 4=gun 1=trackleft 2=trackright 5=engine
```

### 131_parts_tank_21

Name: 131 Parts Tanks 21: stug4g_vet .. stug4g_vet
Rows 1, placed objects 15, column pitch 574.2 units (28.7 m), 13 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  stug4g_vet broken  1 2 3 4 5 . 7 8 9 10 11 12 13 14 15 16
     parts: 3=body 9=shieldl2 11=shieldl3 13=shieldl5 14=shieldl4 8=shieldl1 7=shieldr1 10=shieldr2 12=shieldr3
            15=shieldr4 16=shieldr5 4=gun 1=trackleft 2=trackright 5=engine
```

### 132_parts_tank_22

Name: 132 Parts Tanks 22: stug4g_vet .. stuh42_vet
Rows 5, placed objects 30, column pitch 574.2 units (28.7 m), 13 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  stug4g_vet destroyed  1 2 3 4 5 . . 8 . . 11 12 13 14
     parts: 3=body 11=shieldl3 13=shieldl4 8=shieldl1 12=shieldr3 14=shieldr5 4=gun 1=trackleft 2=trackright 5=engine
  2   1  stuh42 broken         1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 5=engine 4=gun
  3   1  stuh42 destroyed      1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 5=engine 4=gun
  4   1  stuh42_vet broken     1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 5=engine 4=gun
  5   1  stuh42_vet destroyed  1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 5=engine 4=gun
```

### 133_parts_tank_23

Name: 133 Parts Tanks 23: sturmtiger .. t34_0
Rows 22, placed objects 124, column pitch 644.2 units (32.2 m), 11 columns per line, 1 strip.

```
row  st  entity                 cells
  1   1  sturmtiger broken      1 2 3 . 5 . 7 8 . 10 . 12 13 14 15
     parts: 3=body 1=trackleft 2=trackright 5=engine 7=shieldr1 8=shieldl1 13=shieldr6 14=shieldr5 15=shieldr4
            12=shieldr3 10=shieldr2
  2   1  sturmtiger destroyed   1 2 3 . 5 . 7 8 . . . 12 13 14
     parts: 3=body 1=trackleft 2=trackright 5=engine 7=shieldr1 8=shieldl1 13=shieldr6 14=shieldr5 12=shieldr3
  3   1  su100 broken           1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 4=gun 5=engine
  4   1  su100 destroyed        1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 4=gun 5=engine
  5   1  su100_guard broken     1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 4=gun 5=engine
  6   1  su100_guard destroyed  1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 4=gun 5=engine
  7   1  su122 broken           1 2 3 4 5
     parts: 3=body 5=engine 2=trackright 1=trackleft 4=gun
  8   1  su122 destroyed        1 2 3 4 5
     parts: 3=body 5=engine 2=trackright 1=trackleft 4=gun
  9   1  su152 broken           1 2 3 4 5
     parts: 3=body 2=trackright 1=trackleft 5=engine 4=gun
 10   1  su152 destroyed        1 2 3 4 5
     parts: 3=body 2=trackright 1=trackleft 5=engine 4=gun
 11   1  su76 broken            1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 4=gun 5=engine
 12   1  su76 destroyed         1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 4=gun 5=engine
 13   1  su76_guard broken      1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 4=gun 5=engine
 14   1  su76_guard destroyed   1 2 3 4 5
     parts: 3=body 1=trackleft 2=trackright 4=gun 5=engine
 15   1  su85 broken            1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 5=engine 4=gun
 16   1  su85 destroyed         1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 5=engine 4=gun
 17   1  su85_guard broken      1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 5=engine 4=gun
 18   1  su85_guard destroyed   1 2 3 4 5
     parts: 1=trackleft 2=trackright 3=body 5=engine 4=gun
 19   1  t26 broken             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 20   1  t26 destroyed          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 21   1  t34_0 broken           1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 22   1  t34_0 destroyed        1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
```

### 134_parts_tank_24

Name: 134 Parts Tanks 24: t34_1 .. t70
Rows 34, placed objects 199, column pitch 434.4 units (21.7 m), 17 columns per line, 2 strips.

```
row  st  entity                   cells
  1   1  t34_1 broken             1 2 3 4 5 6
     parts: 2=trackright 3=body 6=turret 4=gun 5=engine 1=trackleft
  2   1  t34_1 destroyed          1 2 3 4 5 6
     parts: 2=trackright 3=body 6=turret 4=gun 5=engine 1=trackleft
  3   1  t34_2 broken             1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
  4   1  t34_2 destroyed          1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
  5   1  t34_2_ger broken         1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
  6   1  t34_2_ger destroyed      1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
  7   1  t34_2_guard broken       1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
  8   1  t34_2_guard destroyed    1 2 3 4 5 6
     parts: 3=body 2=trackright 1=trackleft 5=engine 6=turret 4=gun
  9   1  t34_3 broken             1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 10   1  t34_3 destroyed          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 11   1  t34_3_43 broken          1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 12   1  t34_3_43 destroyed       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 13   1  t34_3_elite broken       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 14   1  t34_3_elite destroyed    1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 15   1  t34_3_fin broken         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 16   1  t34_3_fin destroyed      1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 17   1  t34_3_fin_vet broken     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 18   1  t34_3_fin_vet destroyed  1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 19   1  t34_3_ger2 broken        1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 20   1  t34_3_ger2 destroyed     1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 21   1  t34_3_guard broken       1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 22   1  t34_3_guard destroyed    1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright 5=engine
 23   1  t34_41 broken            1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 24   1  t34_41 destroyed         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 5=engine 1=trackleft 2=trackright
 25   1  t34_42 broken            1 2 3 4 5 6
     parts: 2=trackright 3=body 6=turret 4=gun 5=engine 1=trackleft
 26   1  t34_42 destroyed         1 2 3 4 5 6
     parts: 2=trackright 3=body 6=turret 4=gun 5=engine 1=trackleft
 27   1  t34_42m broken           1 2 3 4 5 6
     parts: 2=trackright 3=body 6=turret 4=gun 5=engine 1=trackleft
 28   1  t34_42m destroyed        1 2 3 4 5 6
     parts: 2=trackright 3=body 6=turret 4=gun 5=engine 1=trackleft
 29   1  t34m broken              1 2 3 . 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret
 30   1  t34m destroyed           1 2 3 . 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret
 31   2  t34m_single destroyed    1 2 3 . 5 6
     parts: 1=trackleft 2=trackright 3=body 5=engine 6=turret
 32   2  t60 broken               1 2 3 . 5 6
     parts: 3=body 6=turret 5=engine 2=trackright 1=trackleft
 33   2  t60 destroyed            1 2 3 . 5 6
     parts: 3=body 6=turret 5=engine 2=trackright 1=trackleft
 34   2  t70 broken               1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 5=engine 2=trackright
```

### 135_parts_tank_25

Name: 135 Parts Tanks 25: t70 .. veteran_tiger
Rows 26, placed objects 189, column pitch 554.1 units (27.7 m), 13 columns per line, 1 strip.

```
row  st  entity                   cells
  1   1  t70 destroyed            . . 3 . . 6
     parts: 3=body 6=turret
  2   1  t70_guard broken         1 2 3 4 5 6
     parts: 3=body 6=turret 4=gun 1=trackleft 5=engine 2=trackright
  3   1  t70_guard destroyed      . . 3 . . 6
     parts: 3=body 6=turret
  4   1  tacam_r2 broken          1 2 3 4 5
     parts: 3=body 2=trackright 1=trackleft 5=engine 4=gun
  5   1  tacam_r2 destroyed       1 2 3 4 5
     parts: 3=body 2=trackright 1=trackleft 5=engine 4=gun
  6   1  tacam_t60 broken         1 2 3 4 5 6 7 8
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun 5=engine 7=shieldr1 8=shieldl1
  7   1  tacam_t60 destroyed      1 2 3 4 5 6 7 8
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun 5=engine 7=shieldr1 8=shieldl1
  8   1  toldi1 broken            1 2 3 4 5 6 . . . . . . 13
     parts: 3=body 6=turret 13=mantlet 4=gun 2=trackright 5=engine 1=trackleft
  9   1  toldi1 destroyed         . . 3 . . 6
     parts: 3=body 6=turret
 10   1  toldi1_rocket broken     1 2 3 . 5 6 . . . . . . 13
     parts: 3=body 6=turret 13=mantlet 2=trackright 5=engine 1=trackleft
 11   1  toldi1_rocket destroyed  . . 3 . . 6 . . . . . . 13
     parts: 3=body 6=turret 13=mantlet
 12   1  toldi2 broken            1 2 3 4 5 6 . . . . . . 13
     parts: 3=body 6=turret 13=mantlet 4=gun 2=trackright 5=engine 1=trackleft
 13   1  toldi2 destroyed         . . 3 . . 6
     parts: 3=body 6=turret
 14   1  turan1 broken            1 2 3 4 5 6 . . . . . . 13
     parts: 3=body 6=turret 13=mantlet 4=gun 5=engine 1=trackleft 2=trackright
 15   1  turan1 destroyed         . . 3 . . 6
     parts: 3=body 6=turret
 16   1  turan1_44 destroyed      . . 3 . . 6
     parts: 3=body 6=turret
 17   1  turan2 broken            1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
     parts: 3=body 6=turret 13=mantlet 4=gun 14=shieldr5 15=shieldr6 16=shieldr7 17=shieldl5 18=shieldl6 5=engine
            1=trackleft 2=trackright 7=shieldr1 10=shieldr2 12=shieldr3 19=shieldr4 8=shieldl1 9=shieldl2 11=shieldl3
            20=shieldl4
 18   1  turan2 destroyed         . . 3 . . 6
     parts: 3=body 6=turret
 19   1  turan2_vet broken        1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
     parts: 3=body 6=turret 13=mantlet 4=gun 14=shieldr5 15=shieldr6 16=shieldr7 17=shieldl5 18=shieldl6 5=engine
            1=trackleft 2=trackright 7=shieldr1 10=shieldr2 12=shieldr3 19=shieldr4 8=shieldl1 9=shieldl2 11=shieldl3
            20=shieldl4
 20   1  turan2_vet destroyed     . . 3 . . 6
     parts: 3=body 6=turret
 21   1  turan3 broken            1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
     parts: 3=body 6=turret 13=mantlet 4=gun 14=shieldr5 15=shieldr6 16=shieldr7 17=shieldl5 18=shieldl6 5=engine
            1=trackleft 2=trackright 7=shieldr1 10=shieldr2 12=shieldr3 19=shieldr4 8=shieldl1 9=shieldl2 11=shieldl3
            20=shieldl4
 22   1  turan3 destroyed         . . 3 . . 6
     parts: 3=body 6=turret
 23   1  turan3_vet broken        1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20
     parts: 3=body 6=turret 13=mantlet 4=gun 14=shieldr5 15=shieldr6 16=shieldr7 17=shieldl5 18=shieldl6 5=engine
            1=trackleft 2=trackright 7=shieldr1 10=shieldr2 12=shieldr3 19=shieldr4 8=shieldl1 9=shieldl2 11=shieldl3
            20=shieldl4
 24   1  turan3_vet destroyed     . . 3 . . 6
     parts: 3=body 6=turret
 25   1  veteran_tiger broken     1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 9=shieldl2 11=shieldl3 13=shieldl4 14=shieldl5
            15=shieldl6 10=shieldr2 12=shieldr3 16=shieldr4 17=shieldr5 18=shieldr6 8=shieldl1 7=shieldr1
 26   1  veteran_tiger destroyed  1 2 3 4 5 6 . 8 . 10 . . 13
     parts: 3=body 6=turret 4=gun 2=trackright 1=trackleft 5=engine 13=shieldl5 10=shieldr2 8=shieldl1
```

### 136_parts_tank_26

Name: 136 Parts Tanks 26: welberwind .. zsu37
Rows 14, placed objects 100, column pitch 414.3 units (20.7 m), 18 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  welberwind broken     1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 5=engine 6=turret 4=gun
  2   1  welberwind destroyed  1 2 3 4 5 6
     parts: 2=trackright 1=trackleft 3=body 5=engine 6=turret 4=gun
  3   1  wespe broken          1 2 3 4
     parts: 1=trackleft 2=trackright 3=body 4=gun
  4   1  wespe destroyed       1 2 3 4
     parts: 1=trackleft 2=trackright 3=body 4=gun
  5   1  wespe_ger2 broken     1 2 3 4
     parts: 1=trackleft 2=trackright 3=body 4=gun
  6   1  wespe_ger2 destroyed  1 2 3 4
     parts: 1=trackleft 2=trackright 3=body 4=gun
  7   1  zis_30 broken         1 2 3 4 . 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun
  8   1  zis_30 destroyed      1 2 3 4 . 6
     parts: 1=trackleft 2=trackright 3=body 6=turret 4=gun
  9   1  zrinyi1 broken        1 2 3 4 5 . 7 8 9 10 11 12 13 14
     parts: 3=body 5=engine 1=trackleft 2=trackright 7=shieldr1 10=shieldr2 12=shieldr3 13=shieldr4 8=shieldl1
            9=shieldl2 11=shieldl3 14=shieldl4 4=gun
 10   1  zrinyi1 destroyed     1 2 3 4 5 . 7 8 9 10 11 12 13 14
     parts: 3=body 5=engine 1=trackleft 2=trackright 7=shieldr1 10=shieldr2 12=shieldr3 13=shieldr4 8=shieldl1
            9=shieldl2 11=shieldl3 14=shieldl4 4=gun
 11   1  zrinyi2 broken        1 2 3 4 5 . 7 8 9 10 11 12 13 14
     parts: 3=body 5=engine 1=trackleft 2=trackright 7=shieldr1 10=shieldr2 12=shieldr3 13=shieldr4 8=shieldl1
            9=shieldl2 11=shieldl3 14=shieldl4 4=gun
 12   1  zrinyi2 destroyed     1 2 3 4 5 . 7 8 9 10 11 12 13 14
     parts: 3=body 5=engine 1=trackleft 2=trackright 7=shieldr1 10=shieldr2 12=shieldr3 13=shieldr4 8=shieldl1
            9=shieldl2 11=shieldl3 14=shieldl4 4=gun
 13   1  zsu37 broken          1 2 3 4 . 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright
 14   1  zsu37 destroyed       1 2 3 4 . 6
     parts: 3=body 6=turret 4=gun 1=trackleft 2=trackright
```

### 137_parts_btr_01

Name: 137 Parts Half-tracks APCs 01: ab41 .. m3_eng_single
Rows 32, placed objects 197, column pitch 607.1 units (30.4 m), 12 columns per line, 1 strip.

```
row  st  entity                        cells
  1   1  ab41 broken                   1 2 3 4 . . 7 8 9 10
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1 4=wheelright1 10=wheelleft2 9=wheelright2
  2   1  ab41 destroyed                1 2 3 4 . . 7 8 9 10
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1 4=wheelright1 10=wheelleft2 9=wheelright2
  3   1  ba11 broken                   1 2 . . . . 7 8
     parts: 1=body 2=engine 7=turret 8=gun
  4   1  ba11 destroyed                1 2 . . . . 7 8
     parts: 1=body 2=engine 7=turret 8=gun
  5   1  ba64 broken                   1 2 3 4 . . 7 . 9 10
     parts: 1=body 2=engine 7=turret 3=wheelleft1 4=wheelright1 10=wheelleft2 9=wheelright2
  6   1  ba64 destroyed                1 2 3 4 . . 7 . 9 10
     parts: 1=body 2=engine 7=turret 3=wheelleft1 4=wheelright1 10=wheelleft2 9=wheelright2
  7   1  csaba39m broken               1 2 3 4 . . 7 8 9 10
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1 4=wheelright1 10=wheelleft2 9=wheelright2
  8   1  csaba39m destroyed            1 . . . . . 7
     parts: 1=body 7=turret
  9   1  csaba40m broken               1 2 3 4 . . 7 . 9 10
     parts: 1=body 7=turret 2=engine 3=wheelleft1 4=wheelright1 10=wheelleft2 9=wheelright2
 10   1  csaba40m destroyed            1 . . . . . 7
     parts: 1=body 7=turret
 11   1  gun_carrier_3_inch broken     1 . . . 5 6 . 8
     parts: 5=trackleft 6=trackright 1=body 8=gun
 12   1  gun_carrier_3_inch destroyed  1 . . . 5 6 . 8
     parts: 5=trackleft 6=trackright 1=body 8=gun
 13   1  ha-to broken                  1 2 . . 5 6 7 8
     parts: 5=trackleft 6=trackright 1=body 7=turret 8=gun 2=engine
 14   1  ha-to destroyed               1 2 . . 5 6 7 8
     parts: 5=trackleft 6=trackright 1=body 7=turret 8=gun 2=engine
 15   1  ho-ha3mgun broken             1 2 3 4 5 6
     parts: 1=body 5=trackleft 2=engine 6=trackright 3=wheelleft1 4=wheelright1
 16   1  ho-ha3mgun destroyed          1 2 3 4 5 6
     parts: 1=body 5=trackleft 2=engine 6=trackright 3=wheelleft1 4=wheelright1
 17   1  ho-ha3mgun_single destroyed   1 2 3 4 5 6
     parts: 1=body 5=trackleft 2=engine 6=trackright 3=wheelleft1 4=wheelright1
 18   1  humber broken                 1 . 3 4 . . 7 8 9 10
     parts: 4=wheelright1 3=wheelleft1 10=wheelleft2 9=wheelright2 1=body 7=turret 8=gun
 19   1  humber destroyed              1 . 3 4 . . 7 8 9 10
     parts: 4=wheelright1 3=wheelleft1 10=wheelleft2 9=wheelright2 1=body 7=turret 8=gun
 20   1  lancia1zm broken              1 2 3 4 . . 7 . 9 10
     parts: 10=wheelleft2 9=wheelright2 4=wheelright1 3=wheelleft1 1=body 2=engine 7=turret
 21   1  lancia1zm destroyed           1 . 3 4 . . 7 . 9 10
     parts: 10=wheelleft2 9=wheelright2 4=wheelright1 3=wheelleft1 1=body 7=turret
 22   1  m16 broken                    1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 5=trackleft 6=trackright 7=turret 8=gun 3=wheelleft1 4=wheelright1
 23   1  m16 destroyed                 1 2 3 4 5 6 7
     parts: 1=body 2=engine 5=trackleft 6=trackright 7=turret 3=wheelleft1 4=wheelright1
 24   1  m20 broken                    1 2 3 4 . . . . 9 10 11 12 13 14 15 16
     parts: 4=wheelright1 3=wheelleft1 1=body 11=shieldl1 12=shieldl2 13=shieldr1 14=shieldr2 2=engine 15=wheelright3
            9=wheelright2 16=wheelleft3 10=wheelleft2
 25   1  m20 destroyed                 1 . . 4 . . . . . 10 11
     parts: 4=wheelright1 1=body 11=wheelright3 10=wheelleft2
 26   1  m2halftrack_2 broken          1 2 3 4 5 6 . . . . 11
     parts: 1=body 2=engine 11=shield 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 27   1  m2halftrack_2 destroyed       1 2 3 4 5 6 . . . . 11
     parts: 1=body 2=engine 11=shield 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 28   1  m3 broken                     1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 29   1  m3 destroyed                  1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 30   1  m3_eng broken                 1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 31   1  m3_eng destroyed              1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 32   1  m3_eng_single destroyed       1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
```

### 138_parts_btr_02

Name: 138 Parts Half-tracks APCs 02: m3_rus .. np_sdkfz234_3
Rows 25, placed objects 198, column pitch 439.9 units (22 m), 17 columns per line, 1 strip.

```
row  st  entity                   cells
  1   1  m3_rus destroyed         1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  2   1  m3_rus_single destroyed  1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  3   1  m3_single destroyed      1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  4   1  m3_usa_single destroyed  1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  5   1  m3a1scout broken         1 2 3 4 . . . . 9 10 11 12 13
     parts: 1=body 2=engine 11=shieldl2 12=shieldr3 13=shieldl1 3=wheelleft1 4=wheelright1 10=wheelleft2 9=wheelright2
  6   1  m3a1scout destroyed      1 2 . 4 . . . . 9 10 11 12
     parts: 1=body 2=engine 11=shieldl2 12=shieldr3 4=wheelright1 10=wheelleft2 9=wheelright2
  7   1  m4halftrack broken       1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  8   1  m4halftrack destroyed    1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  9   1  m8grayhound broken       1 2 3 4 . . 7 . 9 10 11 12 13 14 15 16
     parts: 4=wheelright1 3=wheelleft1 1=body 7=turret 11=shieldl1 12=shieldl2 13=shieldr1 14=shieldr2 2=engine
            15=wheelright3 9=wheelright2 16=wheelleft3 10=wheelleft2
 10   1  m8grayhound destroyed    1 . . 4 . . 7 . . . 11
     parts: 4=wheelright1 1=body 7=turret 11=wheelleft3
 11   1  mk2daimler broken        1 2 3 4 . . 7 8 9 10
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2
 12   1  mk2daimler destroyed     1 2 3 4 . . 7 8 9 10
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2
 13   1  mk2daimler_43 broken     1 2 3 4 . . 7 8 9 10
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2
 14   1  mk2daimler_43 destroyed  1 2 3 4 . . 7 8 9 10
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2
 15   1  mk2daimler_lj broken     1 2 3 4 . . 7 8 9 10
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2
 16   1  mk2daimler_lj destroyed  1 2 3 4 . . 7 8 9 10
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2
 17   1  np_m15a1 broken          1 2 3 4 5 6 7 8
     parts: 1=body 7=turret 8=gun 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 18   1  np_m15a1 destroyed       1 2 3 4 5 6 7 8
     parts: 1=body 7=turret 8=gun 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 19   1  np_m5 broken             1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 20   1  np_m5 destroyed          1 2 3 4 5 6
     parts: 1=body 2=engine 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 21   1  np_sdkfz231 broken       1 2 3 4 . . 7 8 9 . 11 12
     parts: 1=body 7=turret 8=gun 2=engine 9=wheelright2 11=wheelright3 12=wheelleft3 3=wheelleft1 4=wheelright1
 22   1  np_sdkfz231 destroyed    1 2 3 4 . . 7 8 9 . 11 12
     parts: 1=body 7=turret 8=gun 2=engine 9=wheelright2 11=wheelright3 12=wheelleft3 3=wheelleft1 4=wheelright1
 23   1  np_sdkfz234_1 broken     1 2 3 4 . . 7 8 9 10 11 12 13 14
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2 11=wheelleft3
            12=wheelright3 13=wheelleft4 14=wheelright4
 24   1  np_sdkfz234_1 destroyed  1 2 3 . . . 7 8 9 10 11 12 13 14
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 9=wheelright2 10=wheelleft2 11=wheelleft3 12=wheelright3
            13=wheelleft4 14=wheelright4
 25   1  np_sdkfz234_3 broken     1 2 3 4 . . 7 8 9 10 11 12 13 14
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2 11=wheelleft3
            12=wheelright3 13=wheelleft4 14=wheelright4
```

### 139_parts_btr_03

Name: 139 Parts Half-tracks APCs 03: np_sdkfz234_3 .. np_sdkfz8_flak
Rows 27, placed objects 193, column pitch 434.2 units (21.7 m), 17 columns per line, 1 strip.

```
row  st  entity                        cells
  1   1  np_sdkfz234_3 destroyed       1 2 3 . . . 7 8 9 10 11 12 13 14
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 9=wheelright2 10=wheelleft2 11=wheelleft3 12=wheelright3
            13=wheelleft4 14=wheelright4
  2   1  np_sdkfz234_4 broken          1 2 3 4 . . 7 8 9 10 11 12 13 14
     parts: 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2 11=wheelleft3 12=wheelright3 13=wheelleft4
            14=wheelright4 1=body 2=engine 7=turret 8=gun
  3   1  np_sdkfz234_4 destroyed       1 2 3 . . . 7 8 9 10 11 12 13 14
     parts: 3=wheelleft1 9=wheelright2 10=wheelleft2 11=wheelleft3 12=wheelright3 13=wheelleft4 14=wheelright4 1=body
            2=engine 7=turret 8=gun
  4   1  np_sdkfz250_1 broken          1 2 . . 5 6 . . . . 11 12
     parts: 5=trackleft 6=trackright 11=wheelleft 12=wheelright 1=body 2=engine
  5   1  np_sdkfz250_1 destroyed       1 2 . . 5 6 . . . . 11
     parts: 5=trackleft 6=trackright 11=wheelleft 1=body 2=engine
  6   1  np_sdkfz250_10 broken         1 2 . . 5 6 7 8 . . 11 12
     parts: 5=trackleft 6=trackright 11=wheelleft 12=wheelright 1=body 2=engine 7=turret 8=gun
  7   1  np_sdkfz250_10 destroyed      1 2 . . 5 6 7
     parts: 5=trackleft 6=trackright 1=body 2=engine 7=turret
  8   1  np_sdkfz250_7 broken          1 2 . . 5 6 . 8
     parts: 5=trackleft 6=trackright 1=body 2=engine 8=gun
  9   1  np_sdkfz250_7 destroyed       1 2 . . 5 6 . 8
     parts: 5=trackleft 6=trackright 1=body 2=engine 8=gun
 10   1  np_sdkfz250_9 broken          1 2 . . 5 6 7 8 . . 11 12
     parts: 5=trackleft 6=trackright 11=wheelleft 12=wheelright 1=body 2=engine 7=turret 8=gun
 11   1  np_sdkfz250_9 destroyed       1 2 . . 5 6 7 8
     parts: 5=trackleft 6=trackright 1=body 2=engine 7=turret 8=gun
 12   1  np_sdkfz251_1 broken          1 2 . . 5 6 . . . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 13   1  np_sdkfz251_1 destroyed       1 2 . . 5 6 . . . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 14   1  np_sdkfz251_10 broken         1 2 . . 5 6 7 8 . . 11 12
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 15   1  np_sdkfz251_10 destroyed      1 2 . . 5 6 . . . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 16   1  np_sdkfz251_16 broken         1 2 . . 5 6 . . . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 17   1  np_sdkfz251_16 destroyed      1 2 . . 5 6 . . . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 18   1  np_sdkfz251_17 broken         1 2 . . 5 6 7 8 . . 11 12
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 19   1  np_sdkfz251_17 destroyed      1 2 . . 5 6 7 8 . . 11 12
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 20   1  np_sdkfz251_1_late broken     1 2 . . 5 6 . . . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 21   1  np_sdkfz251_1_late destroyed  1 2 . . 5 6 . . . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 22   1  np_sdkfz251_1w broken         1 2 . . 5 6 . 8 . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 8=gun 11=wheelleft 12=wheelright
 23   1  np_sdkfz251_1w destroyed      1 2 . . 5 6 . 8 . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 8=gun 11=wheelleft 12=wheelright
 24   1  np_sdkfz251_4 destroyed       1 2 . . 5 6 . . . . 11 12
     parts: 1=body 2=engine 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 25   1  np_sdkfz251_9 broken          1 2 . . 5 6 7 8 . . 11 12
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 26   1  np_sdkfz251_9 destroyed       1 2 . . 5 6 7 8 . . 11 12
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 11=wheelleft 12=wheelright
 27   1  np_sdkfz8_flak broken         1 2 3 4 5 6 7 8 . . 11
     parts: 3=wheelleft1 4=wheelright1 1=body 2=engine 11=cabin 5=trackleft 6=trackright 7=turret 8=gun
```

### 140_parts_btr_04

Name: 140 Parts Half-tracks APCs 04: np_sdkfz8_flak .. sdkfz234_3
Rows 25, placed objects 194, column pitch 567.2 units (28.4 m), 13 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  np_sdkfz8_flak destroyed  1 2 3 4 5 6 7 8 . . 11
     parts: 3=wheelleft1 4=wheelright1 1=body 2=engine 11=cabin 5=trackleft 6=trackright 7=turret 8=gun
  2   1  np_t15 broken             1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  3   1  np_t15 destroyed          1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  4   1  np_t19 broken             1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  5   1  np_t19 destroyed          1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  6   1  np_t48 broken             1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  7   1  np_t48 destroyed          1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  8   1  np_t48_en broken          1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
  9   1  np_t48_en destroyed       1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 10   1  np_t48_us broken          1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 11   1  np_t48_us destroyed       1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 5=trackleft 6=trackright 3=wheelleft1 4=wheelright1
 12   1  panhard_rom broken        1 . . . . . 7
     parts: 7=turret 1=body
 13   1  panhard_rom destroyed     1 . . . . . 7
     parts: 7=turret 1=body
 14   1  sdkfz222 broken           1 2 3 4 . . 7 . 9 10
     parts: 4=wheelright1 3=wheelleft1 10=wheelleft2 9=wheelright2 1=body 7=turret 2=engine
 15   1  sdkfz222 destroyed        1 . . 4 . . 7 . . 10
     parts: 4=wheelright1 10=wheelleft2 1=body 7=turret
 16   1  sdkfz223 broken           1 2 3 4 . . 7 . 9 10
     parts: 4=wheelright1 3=wheelleft1 10=wheelleft2 9=wheelright2 1=body 7=turret 2=engine
 17   1  sdkfz223 destroyed        1 . . 4 . . 7 . . 10
     parts: 4=wheelright1 10=wheelleft2 1=body 7=turret
 18   1  sdkfz232 broken           1 2 3 . . . 7 8
     parts: 3=wheelleft1 1=body 7=turret 8=gun 2=engine
 19   1  sdkfz232 destroyed        1 2 3 . . . 7 8
     parts: 3=wheelleft1 1=body 7=turret 8=gun 2=engine
 20   1  sdkfz234 broken           1 2 3 4 . . 7 8 9 10 11 12 13 14
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2 11=wheelleft3
            12=wheelright3 13=wheelleft4 14=wheelright4
 21   1  sdkfz234 destroyed        1 2 3 . . . 7 8 9 10 11 12 13 14
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1 9=wheelright2 10=wheelleft2 11=wheelleft3 12=wheelright3
            13=wheelleft4 14=wheelright4
 22   1  sdkfz234_1 broken         1 2 3 4 . . 7 8 9 10 11 12 13 14
     parts: 1=body 2=engine 7=turret 8=gun 11=wheelleft3 12=wheelleft4 13=wheelright3 14=wheelright4 3=wheelleft1
            4=wheelright1 9=wheelright2 10=wheelleft2
 23   1  sdkfz234_1 destroyed      1 2 3 4 . . 7 8 9 10 11 12 13 14
     parts: 1=body 2=engine 7=turret 8=gun 11=wheelleft3 12=wheelleft4 13=wheelright3 14=wheelright4 3=wheelleft1
            4=wheelright1 9=wheelright2 10=wheelleft2
 24   1  sdkfz234_3 broken         1 2 3 4 . . 7 8 9 10 11 12 13 14
     parts: 1=body 2=engine 7=turret 8=gun 11=wheelleft3 12=wheelleft4 13=wheelright3 14=wheelright4 3=wheelleft1
            4=wheelright1 9=wheelright2 10=wheelleft2
 25   1  sdkfz234_3 destroyed      1 2 3 4 . . 7 8 9 10 11 12
     parts: 1=body 2=engine 7=turret 8=gun 11=wheelleft4 12=wheelright4 3=wheelleft1 4=wheelright1 9=wheelright2
            10=wheelleft2
```

### 141_parts_btr_05

Name: 141 Parts Half-tracks APCs 05: sdkfz234_4 .. staghound_e1
Rows 31, placed objects 199, column pitch 429.6 units (21.5 m), 17 columns per line, 1 strip.

```
row  st  entity                            cells
  1   1  sdkfz234_4 broken                 1 2 3 4 . . 7 8 9 10 11 12 13 14
     parts: 1=body 7=turret 8=gun 2=engine 11=wheelleft3 12=wheelleft4 13=wheelright3 14=wheelright4 3=wheelleft1
            4=wheelright1 9=wheelright2 10=wheelleft2
  2   1  sdkfz234_4 destroyed              1 2 . 4 . . 7 8 9 . 11 12 13 14
     parts: 1=body 7=turret 8=gun 2=engine 11=wheelleft3 12=wheelleft4 13=wheelright3 14=wheelright4 4=wheelright1
            9=wheelright2
  3   1  sdkfz234_ger2 broken              1 2 3 4 . . 7 8 9 10 11 12 13 14
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1 4=wheelright1 9=wheelright2 10=wheelleft2 11=wheelleft3
            12=wheelright3 13=wheelleft4 14=wheelright4
  4   1  sdkfz234_ger2 destroyed           1 2 3 . . . 7 8 9 10 11 12 13 14
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1 9=wheelright2 10=wheelleft2 11=wheelleft3 12=wheelright3
            13=wheelleft4 14=wheelright4
  5   1  sdkfz250_1 broken                 1 2 3 4 5 6
     parts: 3=wheelleft1 4=wheelright1 1=body 5=trackleft 6=trackright 2=engine
  6   1  sdkfz250_1 destroyed              1 2 . . 5 6
     parts: 1=body 5=trackleft 6=trackright 2=engine
  7   1  sdkfz250_11 broken                1 2 3 4 5 6
     parts: 3=wheelleft1 4=wheelright1 1=body 5=trackleft 6=trackright 2=engine
  8   1  sdkfz250_11 destroyed             1 2 . . 5 6
     parts: 1=body 5=trackleft 6=trackright 2=engine
  9   1  sdkfz250_1_single destroyed       1 2 . . 5 6
     parts: 1=body 5=trackleft 6=trackright 2=engine
 10   1  sdkfz251_1 broken                 1 2 3 4 5 6
     parts: 3=wheelleft1 1=body 4=wheelright1 5=trackleft 6=trackright 2=engine
 11   1  sdkfz251_1 destroyed              1 2 3 4 5 6
     parts: 3=wheelleft1 1=body 4=wheelright1 5=trackleft 6=trackright 2=engine
 12   1  sdkfz251_1_late broken            1 2 3 4 5 6
     parts: 3=wheelleft1 1=body 4=wheelright1 5=trackleft 6=trackright 2=engine
 13   1  sdkfz251_1_late destroyed         1 2 3 4 5 6
     parts: 3=wheelleft1 1=body 4=wheelright1 5=trackleft 6=trackright 2=engine
 14   1  sdkfz251_1_late_single destroyed  1 2 3 4 5 6
     parts: 3=wheelleft1 1=body 4=wheelright1 5=trackleft 6=trackright 2=engine
 15   1  sdkfz251_1_late_ss destroyed      1 2 3 4 5 6
     parts: 3=wheelleft1 1=body 4=wheelright1 5=trackleft 6=trackright 2=engine
 16   1  sdkfz251_1_single destroyed       1 2 3 4 5 6
     parts: 3=wheelleft1 1=body 4=wheelright1 5=trackleft 6=trackright 2=engine
 17   1  sdkfz251_1_stuka broken           1 2 3 4 5 6 7 8
     parts: 3=wheelleft1 1=body 4=wheelright1 5=trackleft 6=trackright 2=engine 8=gun 7=turret
 18   1  sdkfz251_1_stuka destroyed        1 2 . . 5 6 7 8
     parts: 1=body 5=trackleft 6=trackright 2=engine 8=gun 7=turret
 19   1  sdkfz301wanze broken              1 2 . . 5 6 . 8
     parts: 1=body 2=engine 6=trackright 5=trackleft 8=gun
 20   1  sdkfz301wanze destroyed           1
     parts: 1=body
 21   1  sdkfz4 broken                     1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 5=trackleft 6=trackright
 22   1  sdkfz4 destroyed                  1 2 3 4 5 6 7 8
     parts: 1=body 2=engine 7=turret 8=gun 3=wheelleft1 4=wheelright1 5=trackleft 6=trackright
 23   1  sdkfz7 broken                     1 2 3 4 5 6
     parts: 4=wheelright1 1=body 3=wheelleft1 2=engine 5=trackleft 6=trackright
 24   1  sdkfz7 destroyed                  1 2 . 4 5 6
     parts: 4=wheelright1 1=body 2=engine 5=trackleft 6=trackright
 25   1  sdkfz7_2 broken                   1 2 3 4 5 6 . 8 . . 11 12
     parts: 1=body 3=wheelleft1 4=wheelright1 2=engine 6=trackright 5=trackleft 8=gun 11=shieldl1 12=shieldr1
 26   1  sdkfz7_2 destroyed                1 2 . . 5 6 . 8
     parts: 1=body 2=engine 6=trackright 5=trackleft 8=gun
 27   1  sdkfz8 broken                     1 2 3 4 5 6 . 8
     parts: 1=body 3=wheelleft1 4=wheelright1 5=trackleft 6=trackright 2=engine 8=gun
 28   1  sdkfz8 destroyed                  1 2 . . 5 6 . 8
     parts: 1=body 5=trackleft 6=trackright 2=engine 8=gun
 29   1  staghound broken                  1 2 3 . . . 7 8
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1
 30   1  staghound destroyed               1 2 3 . . . 7 8
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1
 31   1  staghound_e1 broken               1 2 3 . . . 7 8
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1
```

### 142_parts_btr_06

Name: 142 Parts Half-tracks APCs 06: staghound_e1 .. zgkw303f
Rows 18, placed objects 88, column pitch 300 units (15 m), 25 columns per line, 1 strip.

```
row  st  entity                            cells
  1   1  staghound_e1 destroyed            1 2 3 . . . 7 8
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1
  2   1  staghound_mk3 broken              1 2 3 . . . 7 8
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1
  3   1  staghound_mk3 destroyed           1 2 3 . . . 7 8
     parts: 1=body 7=turret 8=gun 2=engine 3=wheelleft1
  4   1  steyr_rso broken                  1 2 . . 5 6 . . . . 11 12
     parts: 1=body 11=bodyback 12=cabin 2=engine 5=trackleft 6=trackright
  5   1  steyr_rso destroyed               1 2 . . 5 6 . . . . 11 12
     parts: 1=body 11=bodyback 12=cabin 2=engine 5=trackleft 6=trackright
  6   1  t20 broken                        1 . . . 5 6
     parts: 5=trackleft 6=trackright 1=body
  7   1  t20 destroyed                     1 . . . 5 6
     parts: 5=trackleft 6=trackright 1=body
  8   1  t20_fin broken                    1 . . . 5 6
     parts: 5=trackleft 6=trackright 1=body
  9   1  t20_fin destroyed                 1 . . . 5 6
     parts: 5=trackleft 6=trackright 1=body
 10   1  type93scout broken                1 2 3 4 . . 7 . 9 10 11 12
     parts: 1=body 7=turret 2=engine 10=wheelleft2 11=wheelleft3 9=wheelright2 12=wheelright3 3=wheelleft1
            4=wheelright1
 11   1  type93scout destroyed             1 2 3 4 . . 7 . 9 10 11 12
     parts: 1=body 7=turret 2=engine 10=wheelleft2 11=wheelleft3 9=wheelright2 12=wheelright3 3=wheelleft1
            4=wheelright1
 12   1  universal_carrier broken          1 . . . 5 6
     parts: 5=trackleft 6=trackright 1=body
 13   1  universal_carrier destroyed       1 . . . 5 6
     parts: 5=trackleft 6=trackright 1=body
 14   1  universal_carrier_ptrs destroyed  1 . . . 5 6
     parts: 5=trackleft 6=trackright 1=body
 15   1  wasp broken                       1 . . . 5 6
     parts: 5=trackleft 6=trackright 1=body
 16   1  wasp destroyed                    1 . . . 5 6
     parts: 5=trackleft 6=trackright 1=body
 17   1  zgkw303f broken                   1 2 . . 5 6 7 8 . . 11 12
     parts: 1=body 7=turret 8=gun 6=trackright 5=trackleft 2=engine 11=wheelleft 12=wheelright
 18   1  zgkw303f destroyed                1 2 . . 5 6 7 8 . . 11 12
     parts: 1=body 7=turret 8=gun 6=trackright 5=trackleft 2=engine 11=wheelleft 12=wheelright
```

### 143_parts_car_01

Name: 143 Parts Cars trucks 01: 3ro .. blitz3_6f
Rows 25, placed objects 194, column pitch 573.3 units (28.7 m), 13 columns per line, 1 strip.

```
row  st  entity                      cells
  1   1  3ro broken                  1 2 3 4 5 6 7 . 9 10
     parts: 1=body 4=engine 7=cabin 9=turret 10=gun 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
  2   1  3ro destroyed               1 2 3 4 5 6 7 . 9 10
     parts: 1=body 4=engine 7=cabin 9=turret 10=gun 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
  3   1  as423 broken                1 2 3 4 5 6 . . 9 10
     parts: 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1 1=body 9=turret 10=gun 4=engine
  4   1  as423 destroyed             1 2 3 4 5 6 . . 9 10
     parts: 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1 1=body 9=turret 10=gun 4=engine
  5   1  bedford broken              1 2 3 4 5 6 7 8
     parts: 1=body 7=cabin 4=engine 8=bodyback 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
  6   1  bedford destroyed           1 2 . 4 5 . 7 8
     parts: 1=body 7=cabin 4=engine 8=bodyback 5=wheelleft2 2=wheelright1
  7   1  bedford_art broken          1 2 3 4 5 6 7 8
     parts: 1=body 7=cabin 4=engine 8=bodyback 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
  8   1  bedford_art destroyed       1 2 . 4 5 . 7 8
     parts: 1=body 7=cabin 4=engine 8=bodyback 5=wheelleft2 2=wheelright1
  9   1  bedford_eng broken          1 2 3 4 5 6 7 8
     parts: 1=body 7=cabin 4=engine 8=bodyback 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 10   1  bedford_eng destroyed       1 2 . 4 5 . 7 8
     parts: 1=body 7=cabin 4=engine 8=bodyback 5=wheelleft2 2=wheelright1
 11   1  bedford_inf broken          1 2 3 4 5 6 7 8
     parts: 1=body 7=cabin 4=engine 8=bodyback 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 12   1  bedford_inf destroyed       1 2 . 4 5 . 7 8
     parts: 1=body 7=cabin 4=engine 8=bodyback 5=wheelleft2 2=wheelright1
 13   1  blitz3_6 broken             1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 14   1  blitz3_6 destroyed          1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 15   1  blitz3_6_ger2 broken        1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 16   1  blitz3_6_ger2 destroyed     1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 17   1  blitz3_6art broken          1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 18   1  blitz3_6art destroyed       1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 19   1  blitz3_6art_ger2 broken     1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 20   1  blitz3_6art_ger2 destroyed  1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 21   1  blitz3_6eng broken          1 2 3 4 5 6 7 8
     parts: 3=wheelleft1 2=wheelright1 1=body 5=wheelleft2 6=wheelright2 8=bodyback 7=cabin 4=engine
 22   1  blitz3_6eng destroyed       1 2 3 4 5 6 7 8
     parts: 3=wheelleft1 2=wheelright1 1=body 5=wheelleft2 6=wheelright2 8=bodyback 7=cabin 4=engine
 23   1  blitz3_6eng_ger2 broken     1 2 3 4 5 6 7 8
     parts: 3=wheelleft1 2=wheelright1 1=body 5=wheelleft2 6=wheelright2 8=bodyback 7=cabin 4=engine
 24   1  blitz3_6eng_ger2 destroyed  1 2 3 4 5 6 7 8
     parts: 3=wheelleft1 2=wheelright1 1=body 5=wheelleft2 6=wheelright2 8=bodyback 7=cabin 4=engine
 25   1  blitz3_6f broken            1 2 3 4 5 6 7 8
     parts: 1=body 4=engine 7=cabin 8=bodyback 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
```

### 144_parts_car_02

Name: 144 Parts Cars trucks 02: blitz3_6f .. fiat35_bomb
Rows 25, placed objects 193, column pitch 505.6 units (25.3 m), 15 columns per line, 1 strip.

```
row  st  entity                 cells
  1   1  blitz3_6f destroyed    1 2 3 . 5 6 7 8
     parts: 1=body 7=cabin 8=bodyback 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
  2   1  blitz3_6inf broken     1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
  3   1  blitz3_6inf destroyed  1 2 3 4 5 6 7 8
     parts: 1=body 8=bodyback 4=engine 7=cabin 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
  4   1  blitz3_6m broken       1 2 3 4 5 6 7 8
     parts: 1=body 4=engine 7=cabin 8=bodyback 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
  5   1  blitz3_6m destroyed    1 2 3 4 5 6 7 8
     parts: 1=body 4=engine 7=cabin 8=bodyback 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
  6   1  bm13 broken            1 2 3 4 5 6 7 . 9 10 11 12
     parts: 1=body 7=cabin 4=engine 9=turret 10=gun 5=wheelleft2 11=wheelleft3 6=wheelright2 12=wheelright3
            3=wheelleft1 2=wheelright1
  7   1  bm13 destroyed         1 . . 4 5 . 7 . 9 10 11
     parts: 1=body 7=cabin 4=engine 9=turret 10=gun 5=wheelleft2 11=wheelleft3
  8   1  bm8-48 broken          1 2 3 4 5 6 7 8
     parts: 1=body 4=engine 7=cabin 8=bodyback 3=wheelleft1 2=wheelright1 6=wheelright2 5=wheelleft2
  9   1  bm8-48 destroyed       1 2 3 4 5 6 7 8
     parts: 1=body 4=engine 7=cabin 8=bodyback 3=wheelleft1 2=wheelright1 6=wheelright2 5=wheelleft2
 10   1  botond broken          1 2 3 4 5 6 7 8 9 10 11
     parts: 1=body 4=engine 8=bodyback 9=shieldr1 7=cabin 5=wheelleft2 10=wheelleft3 6=wheelright2 11=wheelright3
            2=wheelright1 3=wheelleft1
 11   1  botond destroyed       1
     parts: 1=body
 12   1  botond2 broken         1 2 3 4 5 6 7 8 9 10 11
     parts: 1=body 4=engine 8=bodyback 9=shieldr1 7=cabin 5=wheelleft2 10=wheelleft3 6=wheelright2 11=wheelright3
            2=wheelright1 3=wheelleft1
 13   1  botond2 destroyed      1
     parts: 1=body
 14   1  dodge broken           1 2 3 4 5 6 . . 9
     parts: 1=body 4=engine 9=shield 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 15   1  dodge destroyed        1 2 3 . 5 6 . . 9
     parts: 1=body 9=shield 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 16   1  dodgewc55 broken       1 2 3 4 5 6 . . 9 10
     parts: 1=body 4=engine 9=turret 10=gun 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 17   1  dodgewc55 destroyed    1 2 3 . 5 6 . . 9 10
     parts: 1=body 9=turret 10=gun 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 18   1  fiat35 broken          1 2 3 . 5 6 7 . 9 10 11 12
     parts: 1=body 9=shield01 10=tarp 7=cabin 5=wheelleft2 11=wheelleft3 6=wheelright2 12=wheelright3 3=wheelleft1
            2=wheelright1
 19   1  fiat35 destroyed       1 2 3 . 5 6 . . 9 10
     parts: 1=body 5=wheelleft2 9=wheelleft3 6=wheelright2 10=wheelright3 3=wheelleft1 2=wheelright1
 20   1  fiat35_ai broken       1 2 3 . 5 6 7 . 9 10 11 12
     parts: 1=body 9=shield01 10=tarp 7=cabin 5=wheelleft2 11=wheelleft3 6=wheelright2 12=wheelright3 3=wheelleft1
            2=wheelright1
 21   1  fiat35_ai destroyed    1 2 3 . 5 6 . . 9 10
     parts: 1=body 5=wheelleft2 9=wheelleft3 6=wheelright2 10=wheelright3 3=wheelleft1 2=wheelright1
 22   1  fiat35_art broken      1 2 3 . 5 6 7 . 9 10 11 12
     parts: 1=body 9=shield01 10=tarp 7=cabin 5=wheelleft2 11=wheelleft3 6=wheelright2 12=wheelright3 3=wheelleft1
            2=wheelright1
 23   1  fiat35_art destroyed   1 2 3 . 5 6 . . 9 10
     parts: 1=body 5=wheelleft2 9=wheelleft3 6=wheelright2 10=wheelright3 3=wheelleft1 2=wheelright1
 24   1  fiat35_bomb broken     1 2 3 . 5 6 7 . 9 10 11 12
     parts: 1=body 9=shield01 10=tarp 7=cabin 5=wheelleft2 11=wheelleft3 6=wheelright2 12=wheelright3 3=wheelleft1
            2=wheelright1
 25   1  fiat35_bomb destroyed  1 2 3 . 5 6 . . 9 10
     parts: 1=body 5=wheelleft2 9=wheelleft3 6=wheelright2 10=wheelright3 3=wheelleft1 2=wheelright1
```

### 145_parts_car_03

Name: 145 Parts Cars trucks 03: fiat35_eng .. guzzi-sa500
Rows 25, placed objects 200, column pitch 315.3 units (15.8 m), 24 columns per line, 1 strip.

```
row  st  entity                 cells
  1   1  fiat35_eng broken      1 2 3 . 5 6 7 . 9 10 11 12
     parts: 1=body 9=shield01 10=tarp 7=cabin 5=wheelleft2 11=wheelleft3 6=wheelright2 12=wheelright3 3=wheelleft1
            2=wheelright1
  2   1  fiat35_eng destroyed   1 2 3 . 5 6 . . 9 10
     parts: 1=body 5=wheelleft2 9=wheelleft3 6=wheelright2 10=wheelright3 3=wheelleft1 2=wheelright1
  3   1  fiat626 broken         1 2 3 . 5 6 7 8 9
     parts: 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1 1=body 8=bodyback 9=shield 7=cabin
  4   1  fiat626 destroyed      1 2 3 . 5 6 7 8
     parts: 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1 1=body 8=bodyback 7=cabin
  5   1  fiat626_art broken     1 2 3 . 5 6 7 . 9
     parts: 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1 1=body 9=shield 7=cabin
  6   1  fiat626_art destroyed  1 2 3 . 5 6 7
     parts: 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1 1=body 7=cabin
  7   1  fiataa35 broken        1 2 3 . 5 6 7 . 9 10 11 12
     parts: 1=body 9=turret 10=gun 7=cabin 5=wheelleft2 11=wheelleft3 6=wheelright2 12=wheelright3 3=wheelleft1
            2=wheelright1
  8   1  fiataa35 destroyed     1 2 3 . 5 6 . . 9 10 11 12
     parts: 1=body 9=turret 10=gun 5=wheelleft2 11=wheelleft3 6=wheelright2 12=wheelright3 3=wheelleft1 2=wheelright1
  9   1  gaz67 broken           1 2 3 4 5 6 . 8
     parts: 1=body 4=engine 8=bodyback 3=wheelleft1 5=wheelleft2 6=wheelright2 2=wheelright1
 10   1  gaz67 destroyed        1 2 3 4 5 6
     parts: 1=body 4=engine 3=wheelleft1 5=wheelleft2 6=wheelright2 2=wheelright1
 11   1  gaz67b broken          1 2 3 4 5 6
     parts: 1=body 4=engine 3=wheelleft1 5=wheelleft2 6=wheelright2 2=wheelright1
 12   1  gaz67b destroyed       1 2 3 4 5 6
     parts: 1=body 4=engine 3=wheelleft1 5=wheelleft2 6=wheelright2 2=wheelright1
 13   1  gazaaa4m broken        1 2 3 4 5 6 7 8 9 10
     parts: 1=body 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2 9=turret 10=gun 8=bodyback 7=cabin 4=engine
 14   1  gazaaa4m destroyed     1 2 3 4 5 6 7 8
     parts: 1=body 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2 8=bodyback 7=cabin 4=engine
 15   1  gmc_art broken         1 2 3 4 5 6 7 . 9 10 11
     parts: 1=body 4=engine 9=shield_front 7=cabin 5=wheelleft2 10=wheelleft3 6=wheelright2 11=wheelright3
            3=wheelleft1 2=wheelright1
 16   1  gmc_art destroyed      1 2 3 4 5 6 7 . 9
     parts: 1=body 4=engine 7=cabin 5=wheelleft2 6=wheelright2 9=wheelright3 3=wheelleft1 2=wheelright1
 17   1  gmc_cckw broken        1 2 3 4 5 6 7 . 9 10 11
     parts: 1=body 7=cabin 4=engine 9=shield_front 5=wheelleft2 10=wheelleft3 6=wheelright2 11=wheelright3
            3=wheelleft1 2=wheelright1
 18   1  gmc_cckw destroyed     1 2 3 4 5 6 7 . 9
     parts: 1=body 7=cabin 4=engine 5=wheelleft2 6=wheelright2 9=wheelright3 3=wheelleft1 2=wheelright1
 19   1  gmc_eng broken         1 2 3 4 5 6 7 8 9 10
     parts: 1=body 4=engine 7=cabin 8=bodyback 5=wheelleft2 9=wheelleft3 6=wheelright2 10=wheelright3 3=wheelleft1
            2=wheelright1
 20   1  gmc_eng destroyed      1 2 3 4 5 6 7 8 9
     parts: 1=body 4=engine 7=cabin 8=bodyback 5=wheelleft2 6=wheelright2 9=wheelright3 3=wheelleft1 2=wheelright1
 21   1  gmc_fuel broken        1 2 3 4 5 6 7 8 9 10
     parts: 1=body 4=engine 7=cabin 8=bodyback 5=wheelleft2 9=wheelleft3 6=wheelright2 10=wheelright3 3=wheelleft1
            2=wheelright1
 22   1  gmc_fuel destroyed     1 2 . 4 5 . 7 . 9
     parts: 1=body 4=engine 7=cabin 5=wheelleft2 9=wheelleft3 2=wheelright1
 23   1  gmc_inf broken         1 2 3 4 5 6 7 . 9 10 11
     parts: 1=body 4=engine 9=shield_front 7=cabin 5=wheelleft2 10=wheelleft3 6=wheelright2 11=wheelright3
            3=wheelleft1 2=wheelright1
 24   1  gmc_inf destroyed      1 2 3 4 5 6 7 . 9
     parts: 1=body 4=engine 7=cabin 5=wheelleft2 6=wheelright2 9=wheelright3 3=wheelleft1 2=wheelright1
 25   1  guzzi-sa500 broken     1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
```

### 146_parts_car_04

Name: 146 Parts Cars trucks 04: guzzi-sa500 .. np_sdkfz251_hun
Rows 35, placed objects 195, column pitch 374 units (18.7 m), 20 columns per line, 1 strip.

```
row  st  entity                               cells
  1   1  guzzi-sa500 destroyed                1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
  2   1  hd broken                            1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
  3   1  hd destroyed                         1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
  4   1  horch broken                         1 2 3 4 5 6
     parts: 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1 1=body 4=engine
  5   1  horch destroyed                      1 2 3 4 5 6
     parts: 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1 1=body 4=engine
  6   1  isuzutx40 broken                     1 2 3 4 5 6 7 . 9
     parts: 1=body 7=cabin 9=shield 4=engine 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
  7   1  isuzutx40 destroyed                  1 2 3 . 5 6
     parts: 1=body 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
  8   1  isuzutx40_aa broken                  1 2 3 4 5 6 7 . 9 10
     parts: 1=body 7=cabin 9=turret 10=gun 4=engine 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
  9   1  isuzutx40_aa destroyed               1 2 3 . 5 6
     parts: 1=body 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
 10   1  isuzutx40_eng broken                 1 2 3 4 5 6 7 . 9
     parts: 1=body 7=cabin 9=shield 4=engine 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
 11   1  isuzutx40_eng destroyed              1 2 3 . 5 6 . . 9
     parts: 1=body 9=shield 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
 12   1  isuzutx40_inf broken                 1 2 3 4 5 6 7 . 9
     parts: 1=body 7=cabin 9=shield 4=engine 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
 13   1  isuzutx40_inf destroyed              1 2 3 . 5 6
     parts: 1=body 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
 14   1  isuzutx40_mort broken                1 2 3 4 5 6 7 . 9
     parts: 1=body 7=cabin 4=engine 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2 9=gun
 15   1  isuzutx40_mort destroyed             1 2 3 . 5 6
     parts: 1=body 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
 16   1  isuzutx40art broken                  1 2 3 4 5 6 7 . 9
     parts: 1=body 7=cabin 9=shield 4=engine 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
 17   1  isuzutx40art destroyed               1 2 3 . 5 6
     parts: 1=body 2=wheelright1 3=wheelleft1 5=wheelleft2 6=wheelright2
 18   1  k50_tractor broken                   1 . . . . . . . 9 10
     parts: 1=body 9=trackleft 10=trackright
 19   1  k50_tractor destroyed                1 . . . . . . . 9 10
     parts: 1=body 9=trackleft 10=trackright
 20   1  kfz15 broken                         1 2 3 4 5 6
     parts: 1=body 4=engine 6=wheelright2 5=wheelleft2 3=wheelleft1 2=wheelright1
 21   1  kfz15 destroyed                      1 . . 4
     parts: 1=body 4=engine
 22   1  kfz15_gun broken                     1 2 3 4 5 6
     parts: 1=body 4=engine 6=wheelright2 5=wheelleft2 3=wheelleft1 2=wheelright1
 23   1  kfz15_gun destroyed                  1 . . 4
     parts: 1=body 4=engine
 24   1  kubel broken                         1 2 3 4 5 6 . . 9
     parts: 1=body 4=engine 9=shield 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 25   1  kubel destroyed                      1 2 3 . 5 6 . . 9
     parts: 1=body 9=shield 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 26   1  kubel_mgun broken                    1 2 3 4 5 6
     parts: 1=body 4=engine 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 27   1  kubel_mgun destroyed                 1 2 3 . 5 6
     parts: 1=body 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 28   1  kubel_mgun_34 destroyed              1 2 3 . 5 6
     parts: 1=body 3=wheelleft1 2=wheelright1 5=wheelleft2 6=wheelright2
 29   1  m72 broken                           1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
 30   1  m72 destroyed                        1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
 31   1  np_bm31 broken                       1 2 3 4 5 6 7 . 9 10 11 12
     parts: 1=body 7=cabin 4=engine 9=gun 10=fuel 3=wheelleft1 2=wheelright1 6=wheelright2 5=wheelleft2 11=wheelleft3
            12=wheelright3
 32   1  np_bm31 destroyed                    1 . . 4 . . 7
     parts: 1=body 7=cabin 4=engine
 33   1  np_sdkfz251_1_late_single destroyed  1 . . 4 . . . . 9 10 11 12
     parts: 1=body 4=engine 9=trackleft 10=trackright 11=wheelleft 12=wheelright
 34   1  np_sdkfz251_hun broken               1 . . 4 . . . . 9 10 11 12
     parts: 1=body 4=engine 9=trackleft 10=trackright 11=wheelleft 12=wheelright
 35   1  np_sdkfz251_hun destroyed            1 . . 4 . . . . 9 10 11 12
     parts: 1=body 4=engine 9=trackleft 10=trackright 11=wheelleft 12=wheelright
```

### 147_parts_car_05

Name: 147 Parts Cars trucks 05: np_sdkfz8 .. zis5inf
Rows 37, placed objects 184, column pitch 312.7 units (15.6 m), 24 columns per line, 1 strip.

```
row  st  entity                      cells
  1   1  np_sdkfz8 broken            1 2 3 4 . . . . 9 10 11
     parts: 3=wheelleft1 2=wheelright1 1=body 4=engine 9=trackleft 10=trackright 11=shield
  2   1  np_sdkfz8 destroyed         1 . . 4 . . . . 9 10
     parts: 1=body 4=engine 9=trackleft 10=trackright
  3   1  np_sdkfz8_single destroyed  1 . . 4 . . . . 9 10
     parts: 1=body 4=engine 9=trackleft 10=trackright
  4   1  np_willys50 broken          1 2 . 4
     parts: 1=body 4=engine 2=wheelright1
  5   1  np_willys50 destroyed       1 2 . 4
     parts: 1=body 4=engine 2=wheelright1
  6   1  np_willysat broken          1 2 . 4
     parts: 1=body 4=engine 2=wheelright1
  7   1  np_willysat destroyed       1 2 . 4
     parts: 1=body 4=engine 2=wheelright1
  8   1  np_willysmb broken          1 2 . 4
     parts: 1=body 4=engine 2=wheelright1
  9   1  np_willysmb destroyed       1 2 . 4
     parts: 1=body 4=engine 2=wheelright1
 10   1  np_willysmb_50 destroyed    1 2 . 4
     parts: 1=body 4=engine 2=wheelright1
 11   1  np_willysmb_en broken       1 2 . 4
     parts: 1=body 4=engine 2=wheelright1
 12   1  np_willysmb_en destroyed    1 2 . 4
     parts: 1=body 4=engine 2=wheelright1
 13   1  r12 broken                  1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
 14   1  r12 destroyed               1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
 15   1  r12_34 destroyed            1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
 16   1  r12_ger2 broken             1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
 17   1  r12_ger2 destroyed          1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
 18   1  schwimmwagen broken         1 2 3 4 5 6 . . 9
     parts: 1=body 4=engine 9=shield 3=wheelleft1 2=wheelright1 6=wheelright2 5=wheelleft2
 19   1  schwimmwagen destroyed      1 2 3 4 5 6
     parts: 1=body 4=engine 3=wheelleft1 2=wheelright1 6=wheelright2 5=wheelleft2
 20   1  type97 broken               1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
 21   1  type97 destroyed            1 . . . . . . . 9 10 11
     parts: 1=body 9=wheel3 10=wheel2 11=wheel1
 22   1  universal broken            1 2 3 4 5 6
     parts: 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1 1=body 4=engine
 23   1  universal destroyed         1 . . 4
     parts: 1=body 4=engine
 24   1  willysat broken             . 2 3 4 5 6
     parts: 2=wheelright1 3=wheelleft1 6=wheelright2 5=wheelleft2 4=engine
 25   1  willysat destroyed          . 2 3 4 5 6
     parts: 2=wheelright1 3=wheelleft1 6=wheelright2 5=wheelleft2 4=engine
 26   1  willysmb broken             1 2 3 4 5 6
     parts: 1=body 4=engine 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 27   1  willysmb destroyed          1 2 3 4 5 6
     parts: 1=body 4=engine 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 28   1  willysmb_eng broken         1 2 3 4 5 6
     parts: 1=body 4=engine 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 29   1  willysmb_eng destroyed      1 2 3 4 5 6
     parts: 1=body 4=engine 5=wheelleft2 6=wheelright2 3=wheelleft1 2=wheelright1
 30   1  zis5 broken                 1 2 3 4 5 6 7 8 9
     parts: 1=body 8=bodyback 7=cabin 9=shield 4=engine 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1
 31   1  zis5 destroyed              1 2 3 4 5 6
     parts: 1=body 4=engine 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1
 32   1  zis5art broken              1 2 3 4 5 6 7 8 9
     parts: 1=body 8=bodyback 7=cabin 9=shield 4=engine 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1
 33   1  zis5art destroyed           1 2 3 4 5 6
     parts: 1=body 4=engine 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1
 34   1  zis5eng broken              1 2 3 4 5 6 7 8
     parts: 1=body 7=cabin 4=engine 8=bodyback 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1
 35   1  zis5eng destroyed           1 2 3 4 5 6
     parts: 1=body 4=engine 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1
 36   1  zis5inf broken              1 2 3 4 5 6 7 8 9
     parts: 1=body 8=bodyback 7=cabin 9=shield 4=engine 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1
 37   1  zis5inf destroyed           1 2 3 4 5 6
     parts: 1=body 4=engine 5=wheelleft2 6=wheelright2 2=wheelright1 3=wheelleft1
```

### 148_parts_gun_01

Name: 148 Parts Guns 01: 120mm_l50 .. bl6
Rows 47, placed objects 154, column pitch 498.9 units (24.9 m), 15 columns per line, 2 strips.

```
row  st  entity                            cells
  1   1  120mm_l50 broken                  1 . 3
     parts: 1=body 3=turret
  2   1  120mm_l50 destroyed               1 . 3
     parts: 1=body 3=turret
  3   1  120mm_l50_single broken           1 . 3
     parts: 1=body 3=turret
  4   1  120mm_l50_single destroyed        1 . 3
     parts: 1=body 3=turret
  5   1  155gpf broken                     1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
  6   1  155gpf destroyed                  1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
  7   1  155mm_mle1917 broken              1 2 . 4 5 6
     parts: 1=body 5=wheelright 4=wheelleft 6=shield 2=gun
  8   1  155mm_mle1917 destroyed           1 2 . . . 6
     parts: 1=body 6=shield 2=gun
  9   1  15_cm_sig33 broken                1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
 10   1  15_cm_sig33 destroyed             1 2 3 4
     parts: 1=body 3=turret 2=gun 4=wheelleft
 11   1  17cm_kanone destroyed             1 2
     parts: 1=body 2=gun
 12   1  203b4 broken                      1 2 . . . 6 7
     parts: 1=body 6=trackleft 7=trackright 2=gun
 13   1  203b4 destroyed                   1 2 . . . 6 7
     parts: 1=body 6=trackleft 7=trackright 2=gun
 14   1  20mm_breda_1935 broken            1 2 3
     parts: 1=body 3=turret 2=gun
 15   1  20mm_breda_1935 destroyed         1 . 3
     parts: 1=body 3=turret
 16   1  22 broken                         1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
 17   1  22 destroyed                      1
     parts: 1=body
 18   1  280br5 broken                     1 2 . . . 6 7
     parts: 1=body 6=trackleft 7=trackright 2=gun
 19   1  280br5 destroyed                  1 2 . . . 6 7
     parts: 1=body 6=trackleft 7=trackright 2=gun
 20   1  2cm_flak38 broken                 1 2 3 . . 6
     parts: 1=body 3=turret 2=gun 6=shield
 21   1  2cm_flak38 destroyed              1 2 3 . . 6
     parts: 1=body 3=turret 2=gun 6=shield
 22   1  2cm_flak38_fix broken             1 2 3 . . 6
     parts: 1=body 3=turret 2=gun 6=shield
 23   1  2cm_flak38_fix destroyed          1 2 3 . . 6
     parts: 1=body 3=turret 2=gun 6=shield
 24   1  2cm_flakvierling38 broken         1 2 3
     parts: 1=body 3=turret 2=gun
 25   1  2cm_flakvierling38 destroyed      1 2 3
     parts: 1=body 3=turret 2=gun
 26   1  2cm_flakvierling38_fix broken     1 2 3
     parts: 1=body 3=turret 2=gun
 27   1  2cm_flakvierling38_fix destroyed  1 2 3
     parts: 1=body 3=turret 2=gun
 28   1  37mm_bofors broken                1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
 29   1  37mm_bofors destroyed             1 . 3
     parts: 1=body 3=turret
 30   1  37mm_flak_36 broken               1 2
     parts: 1=body 2=gun
 31   1  37mm_flak_36 destroyed            1
     parts: 1=body
 32   1  37mm_flak_36_fix broken           1 2
     parts: 1=body 2=gun
 33   1  37mm_flak_36_fix destroyed        1
     parts: 1=body
 34   1  44m_buzoganyveto broken           1 2 . 4 5 6
     parts: 1=body 5=wheelright 4=wheelleft 2=gun 6=shield
 35   2  44m_buzoganyveto destroyed        1 2 . 4 5
     parts: 1=body 5=wheelright 4=wheelleft 2=gun
 36   2  75mm_leig18 broken                1 2 . 4 5
     parts: 1=body 2=gun 5=wheelright 4=wheelleft
 37   2  75mm_leig18 destroyed             1
     parts: 1=body
 38   2  76mm_m1909 broken                 1 2 . . . 6
     parts: 1=body 6=shield 2=gun
 39   2  76mm_m1909 destroyed              1 2
     parts: 1=body 2=gun
 40   2  76mm_m1909_bul broken             1 2 . . . 6
     parts: 1=body 6=shield 2=gun
 41   2  76mm_m1909_bul destroyed          1 2
     parts: 1=body 2=gun
 42   2  76mm_m1909_fin broken             1 2 . . . 6
     parts: 1=body 6=shield 2=gun
 43   2  76mm_m1909_fin destroyed          1 2
     parts: 1=body 2=gun
 44   2  bl45 broken                       1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
 45   2  bl45 destroyed                    1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
 46   2  bl6 broken                        1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 47   2  bl6 destroyed                     1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
```

### 149_parts_gun_02

Name: 149 Parts Guns 02: bl72 .. flak37_ger2
Rows 34, placed objects 140, column pitch 352.2 units (17.6 m), 21 columns per line, 1 strip.

```
row  st  entity                   cells
  1   1  bl72 broken              1 2 3 . . 6 7 8 9 10 11 12 13
     parts: 1=body 6=standr 3=turret 2=gun 7=standl 8=wheelright1 9=wheelright2 10=wheelleft1 11=wheelleft2
            12=wheelright3 13=wheelleft3
  2   1  bl72 destroyed           1 . 3
     parts: 1=body 3=turret
  3   1  bofors broken            1 2 3
     parts: 1=body 3=turret 2=gun
  4   1  bofors destroyed         1 2 3
     parts: 1=body 3=turret 2=gun
  5   1  browning_stan broken     . . . . . 6
     parts: 6=shield
  6   1  browning_stan destroyed  . . . . . 6
     parts: 6=shield
  7   1  bs3 broken               1 2 3
     parts: 1=body 3=turret 2=gun
  8   1  bs3 destroyed            1 2 3
     parts: 1=body 3=turret 2=gun
  9   1  bs3_guard broken         1 2 3
     parts: 1=body 3=turret 2=gun
 10   1  bs3_guard destroyed      1 2 3
     parts: 1=body 3=turret 2=gun
 11   1  cannone7527 broken       1 2 3 4 5 6
     parts: 1=body 6=shield 4=wheelleft 5=wheelright 3=turret 2=gun
 12   1  cannone7527 destroyed    1 . 3
     parts: 1=body 3=turret
 13   1  cannone9053 broken       1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=wheelleft2 7=wheelright2 8=wheelright1 9=wheelleft1
 14   1  cannone9053 destroyed    1 . 3 . . 6 7 8 9
     parts: 1=body 3=turret 6=wheelleft2 7=wheelright2 8=wheelright1 9=wheelleft1
 15   1  d1 broken                1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
 16   1  d1 destroyed             1
     parts: 1=body
 17   1  dshk_stan broken         1 . . 4 5
     parts: 1=body 4=wheelleft 5=wheelright
 18   1  dshk_stan destroyed      1
     parts: 1=body
 19   1  dshk_stank broken        1 . 3 . . 6
     parts: 1=body 3=turret 6=shield
 20   1  dshk_stank destroyed     1 . 3 . . 6
     parts: 1=body 3=turret 6=shield
 21   1  elite_resita destroyed   1 2 3
     parts: 1=body 3=turret 2=gun
 22   1  flak18 broken            1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=shield_front 7=wheelleft2 8=wheelright2 9=wheelright1
 23   1  flak18 destroyed         1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=shield_front 7=wheelleft2 8=wheelright2 9=wheelright1
 24   1  flak18a broken           1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=wheelleft1 7=wheelright1 8=wheelright2 9=wheelleft2
 25   1  flak18a destroyed        1
     parts: 1=body
 26   1  flak36a broken           1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=wheelleft1 7=wheelright1 8=wheelright2 9=wheelleft2
 27   1  flak36a destroyed        1
     parts: 1=body
 28   1  flak36a_fin destroyed    1
     parts: 1=body
 29   1  flak36a_vet broken       1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=wheelleft1 7=wheelright1 8=wheelright2 9=wheelleft2
 30   1  flak36a_vet destroyed    1
     parts: 1=body
 31   1  flak37 broken            1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=shield_front 7=wheelleft2 8=wheelright2 9=wheelright1
 32   1  flak37 destroyed         1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=shield_front 7=wheelleft2 8=wheelright2 9=wheelright1
 33   1  flak37_ger2 broken       1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=shield_front 7=wheelleft2 8=wheelright2 9=wheelright1
 34   1  flak37_ger2 destroyed    1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=shield_front 7=wheelleft2 8=wheelright2 9=wheelright1
```

### 150_parts_gun_03

Name: 150 Parts Guns 03: flak38 .. m115_vet
Rows 34, placed objects 160, column pitch 439.2 units (22 m), 17 columns per line, 1 strip.

```
row  st  entity                       cells
  1   1  flak38 broken                1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=shield_right 7=shield_left
  2   1  flak38 destroyed             1 . 3
     parts: 1=body 3=turret
  3   1  flak38_wheeled broken        1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=shield_right 7=shield_left
  4   1  flak38_wheeled destroyed     1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=shield_right 7=shield_left
  5   1  flak41 broken                1 2 3 . . 6
     parts: 1=body 3=turret 2=gun 6=shield_front
  6   1  flak41 destroyed             1 2 3 . . 6
     parts: 1=body 3=turret 2=gun 6=shield_front
  7   1  flak41_single broken         1 2 3 . . 6
     parts: 1=body 3=turret 2=gun 6=shield_front
  8   1  flak41_single destroyed      1 2 3 . . 6
     parts: 1=body 3=turret 2=gun 6=shield_front
  9   1  k18 broken                   1 2 3
     parts: 1=body 3=turret 2=gun
 10   1  k18 destroyed                1 2 3
     parts: 1=body 3=turret 2=gun
 11   1  k61 broken                   1 . 3
     parts: 1=body 3=turret
 12   1  k61 destroyed                1 . 3
     parts: 1=body 3=turret
 13   1  k61_fix broken               1 . 3
     parts: 1=body 3=turret
 14   1  k61_fix destroyed            1 . 3
     parts: 1=body 3=turret
 15   1  karlthor broken              1 2 3 . . 6 7
     parts: 6=trackright 7=trackleft 1=body 3=turret 2=gun
 16   1  karlthor destroyed           1 2 3 . . 6 7
     parts: 6=trackright 7=trackleft 1=body 3=turret 2=gun
 17   1  land_mattress broken         1 2 . 4 5
     parts: 4=wheelleft 5=wheelright 1=body 2=gun
 18   1  land_mattress destroyed      1
     parts: 1=body
 19   1  lefh18 broken                1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
 20   1  lefh18 destroyed             1 2 3
     parts: 1=body 3=turret 2=gun
 21   1  lefh18_ger2 broken           1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
 22   1  lefh18_ger2 destroyed        1 2 3
     parts: 1=body 3=turret 2=gun
 23   1  longtom_155mm broken         1 2 3 . . 6 7 8 9 10 11 12 13
     parts: 1=body 6=standr 3=turret 2=gun 7=standl 8=wheelright1 9=wheelright2 10=wheelleft1 11=wheelleft2
            12=wheelright3 13=wheelleft3
 24   1  longtom_155mm destroyed      1 . 3
     parts: 1=body 3=turret
 25   1  longtom_155mm_vet broken     1 2 3 . . 6 7 8 9 10 11 12 13
     parts: 1=body 6=standr 3=turret 2=gun 7=standl 8=wheelright1 9=wheelright2 10=wheelleft1 11=wheelleft2
            12=wheelright3 13=wheelleft3
 26   1  longtom_155mm_vet destroyed  1 . 3
     parts: 1=body 3=turret
 27   1  m114 broken                  1 2 3 4 5 6 7
     parts: 1=body 3=turret 2=gun 6=shield_right 7=shield_left 4=wheelleft 5=wheelright
 28   1  m114 destroyed               1 2 3 4 5 6 7
     parts: 1=body 3=turret 2=gun 6=shield_right 7=shield_left 4=wheelleft 5=wheelright
 29   1  m114_vet broken              1 2 3 4 5 6 7
     parts: 1=body 3=turret 2=gun 6=shield_right 7=shield_left 4=wheelleft 5=wheelright
 30   1  m114_vet destroyed           1 2 3 4 5 6 7
     parts: 1=body 3=turret 2=gun 6=shield_right 7=shield_left 4=wheelleft 5=wheelright
 31   1  m115 broken                  1 2 3 . . 6 7 8 9 10 11 12 13
     parts: 1=body 6=standr 3=turret 2=gun 7=standl 8=wheelright1 9=wheelright2 10=wheelleft1 11=wheelleft2
            12=wheelright3 13=wheelleft3
 32   1  m115 destroyed               1 2 3
     parts: 1=body 3=turret 2=gun
 33   1  m115_vet broken              1 2 3 . . 6 7 8 9 10 11 12 13
     parts: 1=body 6=standr 3=turret 2=gun 7=standl 8=wheelright1 9=wheelright2 10=wheelleft1 11=wheelleft2
            12=wheelright3 13=wheelleft3
 34   1  m115_vet destroyed           1 2 3
     parts: 1=body 3=turret 2=gun
```

### 151_parts_gun_04

Name: 151 Parts Guns 04: m1_57mm .. nebelwerfer42
Rows 43, placed objects 181, column pitch 386.6 units (19.3 m), 19 columns per line, 2 strips.

```
row  st  entity                     cells
  1   1  m1_57mm broken             1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
  2   1  m1_57mm destroyed          1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
  3   1  m2a1l broken               1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
  4   1  m2a1l destroyed            1 2 3
     parts: 1=body 3=turret 2=gun
  5   1  m2a1l_vet broken           1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
  6   1  m2a1l_vet destroyed        1 2 3
     parts: 1=body 3=turret 2=gun
  7   1  m30_1938 broken            1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
  8   1  m30_1938 destroyed         1 2 3
     parts: 1=body 3=turret 2=gun
  9   1  m30_1938_41 broken         1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
 10   1  m30_1938_41 destroyed      1 2 3
     parts: 1=body 3=turret 2=gun
 11   1  m37 broken                 1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 6=standl 7=standr 3=turret 2=gun
 12   1  m37 destroyed              1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 6=standl 7=standr 3=turret 2=gun
 13   1  m3cannon broken            1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun 6=standl 7=standr
 14   1  m3cannon destroyed         1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun 6=standl 7=standr
 15   1  m42 broken                 1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 6=standl 7=standr 3=turret 2=gun
 16   1  m42 destroyed              1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 6=standl 7=standr 3=turret 2=gun
 17   1  m42_guard broken           1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 6=standl 7=standr 3=turret 2=gun
 18   1  m42_guard destroyed        1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 6=standl 7=standr 3=turret 2=gun
 19   1  m43 broken                 1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 6=standl 7=standr 3=turret 2=gun
 20   1  m43 destroyed              1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 6=standl 7=standr 3=turret 2=gun
 21   1  m5 broken                  1 2 3 4 5 6 7 8 9
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun 6=shield_left1 7=shield_right1 8=shield_right 9=shield_left
 22   1  m5 destroyed               1 2 3 4 5 6 7 8 9
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun 6=shield_left1 7=shield_right1 8=shield_right 9=shield_left
 23   1  m8_howitzer broken         1 2 . 4 5
     parts: 1=body 4=wheelleft 5=wheelright 2=gun
 24   1  m8_howitzer destroyed      1 2 . 4 5
     parts: 1=body 4=wheelleft 5=wheelright 2=gun
 25   1  maxim broken               1 . 3 4 5 6
     parts: 1=body 3=turret 6=shield 4=wheelleft 5=wheelright
 26   1  maxim destroyed            . . 3
     parts: 3=turret
 27   1  maxson broken              1 2 3
     parts: 1=body 3=turret 2=gun
 28   1  maxson destroyed           1 . 3
     parts: 1=body 3=turret
 29   1  maxson_fix broken          1 2 3
     parts: 1=body 3=turret 2=gun
 30   1  maxson_fix destroyed       1 . 3
     parts: 1=body 3=turret
 31   1  mg34_stan broken           . . . . . 6
     parts: 6=shield
 32   1  mg34_stan destroyed        . . . . . 6
     parts: 6=shield
 33   1  mg34_tower broken          . . . . . 6
     parts: 6=shield
 34   1  mg34_tower destroyed       . . . . . 6
     parts: 6=shield
 35   2  mg42_stan broken           . . . . . 6
     parts: 6=shield
 36   2  mg42_stan destroyed        . . . . . 6
     parts: 6=shield
 37   2  morser18 broken            1 2
     parts: 1=body 2=gun
 38   2  morser18 destroyed         1 2
     parts: 1=body 2=gun
 39   2  nebelwerfer41 broken       1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
 40   2  nebelwerfer41 destroyed    1 2 3
     parts: 1=body 3=turret 2=gun
 41   2  nebelwerfer41_2 destroyed  1 2 3
     parts: 1=body 3=turret 2=gun
 42   2  nebelwerfer42 broken       1 2 . 4 5
     parts: 1=body 2=gun 4=wheelleft 5=wheelright
 43   2  nebelwerfer42 destroyed    1 2
     parts: 1=body 2=gun
```

### 152_parts_gun_05

Name: 152 Parts Guns 05: np_52k .. pak57
Rows 45, placed objects 200, column pitch 334.4 units (16.7 m), 23 columns per line, 2 strips.

```
row  st  entity                     cells
  1   1  np_52k broken              1 2 3 . . 6 7 8 9 10
     parts: 1=body 3=turret 2=gun 6=shield 7=wheelleft1 8=wheelright1 9=wheelleft2 10=wheelright2
  2   1  np_52k destroyed           1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=wheelleft1 7=wheelright2
  3   1  np_52k_43 broken           1 2 3 . . 6 7 8 9 10
     parts: 1=body 3=turret 2=gun 6=shield 7=wheelleft1 8=wheelright1 9=wheelleft2 10=wheelright2
  4   1  np_52k_43 destroyed        1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=wheelleft1 7=wheelright2
  5   1  np_52k_43_guard broken     1 2 3 . . 6 7 8 9 10
     parts: 1=body 3=turret 2=gun 6=shield 7=wheelleft1 8=wheelright1 9=wheelleft2 10=wheelright2
  6   1  np_52k_43_guard destroyed  1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=wheelleft1 7=wheelright2
  7   1  np_m5cannon broken         1 2 3 4 5
     parts: 3=turret 2=gun 1=body 4=wheelleft 5=wheelright
  8   1  np_m5cannon destroyed      1 2 3 4 5
     parts: 3=turret 2=gun 1=body 4=wheelleft 5=wheelright
  9   1  np_m5cannon_43 broken      1 2 3 4 5
     parts: 3=turret 2=gun 1=body 4=wheelleft 5=wheelright
 10   1  np_m5cannon_43 destroyed   1 2 3 4 5
     parts: 3=turret 2=gun 1=body 4=wheelleft 5=wheelright
 11   1  np_ml20 broken             1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 12   1  np_ml20 destroyed          1 2 . . 5
     parts: 1=body 2=gun 5=wheelright
 13   1  np_pak40 broken            1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
 14   1  np_pak40 destroyed         1 2 3
     parts: 1=body 3=turret 2=gun
 15   1  obice14940 broken          1 2 3 4 5 6 7
     parts: 1=body 4=wheelleft 5=wheelright 6=standl 7=standr 3=turret 2=gun
 16   1  obice14940 destroyed       1 . 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret
 17   1  obice210 broken            1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=wheelright2 7=wheelright1 8=wheelleft1 9=wheelleft2
 18   1  obice210 destroyed         1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=wheelright2 7=wheelright1 8=wheelleft1 9=wheelleft2
 19   1  oerlikon broken            1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
 20   1  oerlikon destroyed         1 2 3
     parts: 1=body 3=turret 2=gun
 21   1  oerlikon_fix broken        1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
 22   1  oerlikon_fix destroyed     1 . 3
     parts: 1=body 3=turret
 23   1  pak36 broken               1 2 3
     parts: 1=body 3=turret 2=gun
 24   1  pak36 destroyed            1 2 3
     parts: 1=body 3=turret 2=gun
 25   1  pak36_41 destroyed         1 2 3
     parts: 1=body 3=turret 2=gun
 26   1  pak36_ger2 broken          1 2 3
     parts: 1=body 3=turret 2=gun
 27   1  pak36_ger2 destroyed       1 2 3
     parts: 1=body 3=turret 2=gun
 28   1  pak38 broken               1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 29   1  pak38 destroyed            1 2 3
     parts: 1=body 3=turret 2=gun
 30   1  pak38_elite destroyed      1 2 3
     parts: 1=body 3=turret 2=gun
 31   1  pak38_ger2 broken          1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 32   1  pak38_ger2 destroyed       1 2 3
     parts: 1=body 3=turret 2=gun
 33   1  pak40 broken               1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
     fault: F2 [I] columns 1 2 3 4 5: PaK 40 pak40_x view: the barrel stands up / tilted in the broken state (picture
            only)
 34   1  pak40 destroyed            1 2 3
     parts: 1=body 3=turret 2=gun
 35   2  pak40_ger2 broken          1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
     fault: F2 [I] columns 1 2 3 4 5: PaK 40 pak40_x view: the barrel stands up / tilted in the broken state (picture
            only)
 36   2  pak40_ger2 destroyed       1 2 3
     parts: 1=body 3=turret 2=gun
 37   2  pak43 broken               1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
 38   2  pak43 destroyed            1 2 3
     parts: 1=body 3=turret 2=gun
 39   2  pak43_vet broken           1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
 40   2  pak43_vet destroyed        1 2 3
     parts: 1=body 3=turret 2=gun
 41   2  pak44 broken               1 2 3
     parts: 1=body 3=turret 2=gun
 42   2  pak44 destroyed            1 2 3
     parts: 1=body 3=turret 2=gun
 43   2  pak47 broken               1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 44   2  pak47 destroyed            1 2 3
     parts: 1=body 3=turret 2=gun
 45   2  pak57 broken               1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
```

### 153_parts_gun_06

Name: 153 Parts Guns 06: pak57 .. type4_75mm
Rows 52, placed objects 198, column pitch 322.4 units (16.1 m), 23 columns per line, 2 strips.

```
row  st  entity                              cells
  1   1  pak57 destroyed                     1 2 3
     parts: 1=body 3=turret 2=gun
  2   1  pdr25 broken                        1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
  3   1  pdr25 destroyed                     1 . 3
     parts: 1=body 3=turret
  4   1  pdr25_vet broken                    1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
  5   1  pdr25_vet destroyed                 1 . 3
     parts: 1=body 3=turret
  6   1  pz_turret broken                    1 2 3
     parts: 3=turret 2=gun 1=body
  7   1  pz_turret destroyed                 1 2 3
     parts: 3=turret 2=gun 1=body
  8   1  qf17 broken                         1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
  9   1  qf17 destroyed                      1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 10   1  qf17_43 broken                      1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 11   1  qf17_43 destroyed                   1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 12   1  qf2 broken                          1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
 13   1  qf2 destroyed                       1 2 3
     parts: 1=body 3=turret 2=gun
 14   1  qf2_40 broken                       1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
 15   1  qf2_40 destroyed                    1 2 3
     parts: 1=body 3=turret 2=gun
 16   1  qf6 broken                          1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
 17   1  qf6 destroyed                       1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
 18   1  qf6_42 broken                       1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
 19   1  qf6_42 destroyed                    1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
 20   1  qf6_43 broken                       1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
 21   1  qf6_43 destroyed                    1 2 3 . . 6 7
     parts: 1=body 3=turret 2=gun 6=standl 7=standr
 22   1  raketenwerfer broken                1 2 3 4 5
     parts: 5=wheelright 4=wheelleft 1=body 3=turret 2=gun
 23   1  raketenwerfer destroyed             1 2 3 4 5
     parts: 5=wheelright 4=wheelleft 1=body 3=turret 2=gun
 24   1  resita broken                       1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 25   1  resita destroyed                    1 2 3
     parts: 1=body 3=turret 2=gun
 26   1  searchlight broken                  1 2
     parts: 1=body 2=gun
 27   1  searchlight destroyed               1 2
     parts: 1=body 2=gun
 28   1  searchlight2 broken                 1 2 3
     parts: 1=body 3=turret 2=gun
 29   1  sfh18 broken                        1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 30   1  sfh18 destroyed                     1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 31   1  sfh18_ger2 broken                   1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 32   1  sfh18_ger2 destroyed                1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 33   1  skoda_75mm_gebirgskanone destroyed  1 2
     parts: 1=body 2=gun
 34   2  solothurn_hun destroyed             . 2
     parts: 2=gun
 35   2  swg41 broken                        1 2 3 4 5
     parts: 4=wheelleft 5=wheelright 1=body 3=turret 2=gun
 36   2  swg41 destroyed                     1 2 3
     parts: 1=body 3=turret 2=gun
 37   2  t90_75m broken                      1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 38   2  t90_75m destroyed                   1 2 3
     parts: 1=body 3=turret 2=gun
 39   2  t91_105m broken                     1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
 40   2  t91_105m destroyed                  1 2 3
     parts: 1=body 3=turret 2=gun
 41   2  type1hmg_stan broken                . . . . . 6
     parts: 6=shield
 42   2  type1hmg_stan destroyed             . . . . . 6
     parts: 6=shield
 43   2  type2_20mm broken                   1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
 44   2  type2_20mm destroyed                1 2 3
     parts: 1=body 3=turret 2=gun
 45   2  type2_20mm_stand broken             1 2 3
     parts: 1=body 3=turret 2=gun
 46   2  type2_20mm_stand destroyed          1 2 3
     parts: 1=body 3=turret 2=gun
 47   2  type41_mountaingun broken           1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
 48   2  type41_mountaingun destroyed        1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
 49   2  type4_200mm broken                  1 2
     parts: 1=body 2=gun
 50   2  type4_200mm destroyed               1 2
     parts: 1=body 2=gun
 51   2  type4_200mm_elite destroyed         1 2
     parts: 1=body 2=gun
 52   2  type4_75mm broken                   1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
```

### 154_parts_gun_07

Name: 154 Parts Guns 07: type4_75mm .. zis3_guard
Rows 22, placed objects 78, column pitch 350 units (17.5 m), 22 columns per line, 1 strip.

```
row  st  entity                      cells
  1   1  type4_75mm destroyed        1 2 3
     parts: 1=body 3=turret 2=gun
  2   1  type4_75mm_elite broken     1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
  3   1  type4_75mm_elite destroyed  1 2 3
     parts: 1=body 3=turret 2=gun
  4   1  type96_150mm broken         1 2 3 4 5
     parts: 1=body 3=turret 2=gun 5=wheelright 4=wheelleft
  5   1  type96_150mm destroyed      1 2 3
     parts: 1=body 3=turret 2=gun
  6   1  type_89 destroyed           1 2 3 4 5
     parts: 1=body 4=wheelleft 5=wheelright 3=turret 2=gun
  7   1  type_97_150mm broken        1 2
     parts: 2=gun 1=body
  8   1  type_97_150mm destroyed     1 2
     parts: 2=gun 1=body
  9   1  vickers broken              1 2 3 . . 6 7 8 9
     parts: 1=body 3=turret 2=gun 6=wheelright2 7=wheelleft2 8=wheelleft1 9=wheelright1
 10   1  vickers destroyed           1 2 3
     parts: 1=body 3=turret 2=gun
 11   1  vickers_stan broken         . . . . . 6
     parts: 6=shield
 12   1  vickers_stan destroyed      . . . . . 6
     parts: 6=shield
 13   1  zis2 broken                 1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 14   1  zis2 destroyed              1 2 3
     parts: 1=body 3=turret 2=gun
 15   1  zis2_guard broken           1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 16   1  zis2_guard destroyed        1 2 3
     parts: 1=body 3=turret 2=gun
 17   1  zis3 broken                 1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 18   1  zis3 destroyed              1 2 3
     parts: 1=body 3=turret 2=gun
 19   1  zis3_41 destroyed           1 2 3
     parts: 1=body 3=turret 2=gun
 20   1  zis3_42 destroyed           1 2 3
     parts: 1=body 3=turret 2=gun
 21   1  zis3_guard broken           1 2 3 4 5
     parts: 1=body 3=turret 2=gun 4=wheelleft 5=wheelright
 22   1  zis3_guard destroyed        1 2 3
     parts: 1=body 3=turret 2=gun
```

### 155_parts_mortar_01

Name: 155 Parts Mortars 01: 2_inch_mk_ii .. type97mortar
Rows 17, placed objects 32, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity                          cells
  1   1  2_inch_mk_ii broken             1 2
     parts: 1=body 2=gun
  2   1  4_2_inch_mk_ii broken           1 2
     parts: 1=body 2=gun
  3   1  4_2_inch_mk_ii destroyed        1 2
     parts: 1=body 2=gun
  4   1  4_2_inch_mortar_m_2 destroyed   1 2
     parts: 1=body 2=gun
  5   1  5_cm_granatwerfer_36 broken     1
     parts: 1=body
  6   1  5_cm_granatwerfer_36 destroyed  1
     parts: 1=body
  7   1  60mm_brandt_usa broken          1 2
     parts: 1=body 2=gun
  8   1  81mm_brandt_usa broken          1 2
     parts: 1=body 2=gun
  9   1  bm_37 broken                    1 2 . . 5
     parts: 1=body 5=turret 2=gun
 10   1  bm_37 destroyed                 . . . . 5
     parts: 5=turret
 11   1  bm_37_guard broken              1 2 . . 5
     parts: 1=body 5=turret 2=gun
 12   1  bm_37_guard destroyed           . . . . 5
     parts: 5=turret
 13   1  ml_3_inch_mk_ii broken          1 2
     parts: 1=body 2=gun
 14   1  sgrw_34 broken                  1 2
     parts: 1=body 2=gun
 15   1  sgrw_34_vet broken              1 2
     parts: 1=body 2=gun
 16   1  type94 broken                   1 2
     parts: 1=body 2=gun
 17   1  type97mortar broken             1 2
     parts: 1=body 2=gun
```

### 156_parts_mg_01

Name: 156 Parts MGs 01: 303_bren_tripod .. type92_stan_mohpa
Rows 18, placed objects 26, column pitch 208.9 units (10.4 m), 36 columns per line, 1 strip.

```
row  st  entity                         cells
  1   1  303_bren_tripod destroyed      1
     parts: 1=body
  2   1  303_vickers_mki broken         1
     parts: 1=body
  3   1  303_vickers_mkiv broken        1
     parts: 1=body
  4   1  30_browning_m1919a4 destroyed  1
     parts: 1=body
  5   1  50_browning_m2hb destroyed     1
     parts: 1=body
  6   1  browning_30cal destroyed       1
     parts: 1=body
  7   1  browning_m2hb destroyed        1
     parts: 1=body
  8   1  ds39_degtyaryov broken         1 2
     parts: 1=body 2=shield
  9   1  ds39_degtyaryov destroyed      1
     parts: 1=body
 10   1  maxim_1910_30 broken           1 2 3 4
     parts: 1=body 3=wheelright 4=wheelleft 2=shield
 11   1  maxim_1910_30 destroyed        1
     parts: 1=body
 12   1  sg43_goryunov broken           1 2 3 4 5
     parts: 1=body 3=gun 2=shield 4=wheelright 5=wheelleft
 13   1  type1_stan broken              1
     parts: 1=body
 14   1  type1_stan destroyed           1
     parts: 1=body
 15   1  type92_stan broken             1
     parts: 1=body
 16   1  type92_stan destroyed          1
     parts: 1=body
 17   1  type92_stan_mohpa broken       1
     parts: 1=body
 18   1  type92_stan_mohpa destroyed    1
     parts: 1=body
```

### 157_parts_air_01

Name: 157 Parts Aircraft 01: a6m_m21_86 .. hamilcar
Rows 9, placed objects 52, column pitch 826.9 units (41.3 m), 9 columns per line, 1 strip.

```
row  st  entity                       cells
  1   1  a6m_m21_86 broken            . . . . . . . . . . 11
     parts: 11=engine
  2   1  a6m_m21_86 destroyed         . . . . . . . . . . 11
     parts: 11=engine
  3   1  a6m_m21_86_single broken     . . . . . . . . . . 11
     parts: 11=engine
  4   1  a6m_m21_86_single destroyed  . . . . . . . . . . 11
     parts: 11=engine
  5   1  bf109g broken                1 2 3 4 5 6 7 8
     parts: 1=body 6=body_back 8=wingright 5=wingr2 7=wingleft 2=wingl2 3=retract_wheell 4=retract_wheelr
  6   1  bf109g destroyed             1 2 3 4 5 6 7 8
     parts: 1=body 6=body_back 8=wingright 5=wingr2 7=wingleft 2=wingl2 3=retract_wheell 4=retract_wheelr
  7   1  bf109g_single broken         1 2 3 4 5 6 7 8
     parts: 1=body 6=body_back 8=wingright 5=wingr2 7=wingleft 2=wingl2 3=retract_wheell 4=retract_wheelr
  8   1  bf109g_single destroyed      1 2 3 4 5 6 7 8
     parts: 1=body 6=body_back 8=wingright 5=wingr2 7=wingleft 2=wingl2 3=retract_wheell 4=retract_wheelr
  9   1  hamilcar broken              1 2 . . 5 6 7 8 . 10 11 12 13 14 15 16 17 18 19
     parts: 1=body 8=wingright 6=body_back 11=elevator1 12=part3 13=elevator2 7=wingleft 2=wingl2 14=aileron1 15=flap1
            5=wingr2 10=wingr3 16=aileron2 17=flap2 18=part1 19=part2
```

### 158_parts_air_02

Name: 158 Parts Aircraft 02: hamilcar .. il-2_single
Rows 5, placed objects 52, column pitch 826.9 units (41.3 m), 9 columns per line, 1 strip.

```
row  st  entity                 cells
  1   1  hamilcar destroyed     1 2 . . 5 6 7 8 . 10 11 12 13 14 15 16 17 18 19
     parts: 1=body 8=wingright 6=body_back 11=elevator1 12=part3 13=elevator2 7=wingleft 2=wingl2 14=aileron1 15=flap1
            5=wingr2 10=wingr3 16=aileron2 17=flap2 18=part1 19=part2
  2   1  il-2 broken            1 2 3 4 5 6 7 8 9
     parts: 1=body 6=body_back 8=wingright 9=propeller 5=wingr2 4=retract_wheelr 7=wingleft 2=wingl2 3=retract_wheell
  3   1  il-2 destroyed         1 2 3 4 5 6 7 8 9
     parts: 1=body 6=body_back 8=wingright 9=propeller 5=wingr2 4=retract_wheelr 7=wingleft 2=wingl2 3=retract_wheell
  4   1  il-2_single broken     1 2 3 4 5 6 7 8 9
     parts: 1=body 6=body_back 8=wingright 9=propeller 5=wingr2 4=retract_wheelr 7=wingleft 2=wingl2 3=retract_wheell
  5   1  il-2_single destroyed  1 2 3 4 5 6 7 8 9
     parts: 1=body 6=body_back 8=wingright 9=propeller 5=wingr2 4=retract_wheelr 7=wingleft 2=wingl2 3=retract_wheell
```

### 159_parts_air_03

Name: 159 Parts Aircraft 03: ju-52 .. ju-52
Rows 2, placed objects 74, column pitch 951.5 units (47.6 m), 8 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  ju-52 broken     1 2 3 4 5 . . . . 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32 33 34
                          35 36 37 38 39 40 41
     parts: 1=body 11=cabin 12=engine1_2 13=wingr1 5=wingr2 10=wingr3 14=wingr4 15=wingr5 16=wingr7 17=wingr8
            18=wingr6 19=engine3_2 20=engine3_1 21=wingl1 22=wingl3 23=wingl5 24=wingl6 25=engine2_2 26=engine2_3
            27=engine2_4 2=wingl2 28=wingl4 29=wingl7 30=wingl9 31=wingl10 32=wingl8 33=engine1_1 34=engine1_3
            35=body1 36=body2 37=body6 38=body3 39=body5 4=retract_wheelr 40=wheelr 3=retract_wheell 41=wheell
  2   1  ju-52 destroyed  1 2 3 4 5 . . . . 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32 33 34
                          35 36 37 38 39 40 41
     parts: 1=body 11=cabin 12=engine1_2 13=wingr1 5=wingr2 10=wingr3 14=wingr4 15=wingr5 16=wingr7 17=wingr8
            18=wingr6 19=engine3_2 20=engine3_1 21=wingl1 22=wingl3 23=wingl5 24=wingl6 25=engine2_2 26=engine2_3
            27=engine2_4 2=wingl2 28=wingl4 29=wingl7 30=wingl9 31=wingl10 32=wingl8 33=engine1_1 34=engine1_3
            35=body1 36=body2 37=body6 38=body3 39=body5 4=retract_wheelr 40=wheelr 3=retract_wheell 41=wheell
```

### 160_parts_air_04

Name: 160 Parts Aircraft 04: ju-52_single .. ju-87
Rows 3, placed objects 82, column pitch 951.5 units (47.6 m), 8 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  ju-52_single broken     1 2 3 4 5 . . . . 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
                                 32 33 34 35 36 37 38 39 40 41
     parts: 1=body 11=cabin 12=engine1_2 13=wingr1 5=wingr2 10=wingr3 14=wingr4 15=wingr5 16=wingr7 17=wingr8
            18=wingr6 19=engine3_2 20=engine3_1 21=wingl1 22=wingl3 23=wingl5 24=wingl6 25=engine2_2 26=engine2_3
            27=engine2_4 2=wingl2 28=wingl4 29=wingl7 30=wingl9 31=wingl10 32=wingl8 33=engine1_1 34=engine1_3
            35=body1 36=body2 37=body6 38=body3 39=body5 4=retract_wheelr 40=wheelr 3=retract_wheell 41=wheell
  2   1  ju-52_single destroyed  1 2 3 4 5 . . . . 10 11 12 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31
                                 32 33 34 35 36 37 38 39 40 41
     parts: 1=body 11=cabin 12=engine1_2 13=wingr1 5=wingr2 10=wingr3 14=wingr4 15=wingr5 16=wingr7 17=wingr8
            18=wingr6 19=engine3_2 20=engine3_1 21=wingl1 22=wingl3 23=wingl5 24=wingl6 25=engine2_2 26=engine2_3
            27=engine2_4 2=wingl2 28=wingl4 29=wingl7 30=wingl9 31=wingl10 32=wingl8 33=engine1_1 34=engine1_3
            35=body1 36=body2 37=body6 38=body3 39=body5 4=retract_wheelr 40=wheelr 3=retract_wheell 41=wheell
  3   1  ju-87 broken            1 2 3 4 . 6 7 8 9
     parts: 8=wingright 7=wingleft 2=wingl2 4=retract_wheelr 3=retract_wheell 1=body 6=body_back 9=propeller
```

### 161_parts_air_05

Name: 161 Parts Aircraft 05: ju-87 .. p-51mustang_single
Rows 5, placed objects 44, column pitch 405.6 units (20.3 m), 18 columns per line, 1 strip.

```
row  st  entity                        cells
  1   1  ju-87 destroyed               1 2 3 4 . 6 7 8 9
     parts: 8=wingright 7=wingleft 2=wingl2 4=retract_wheelr 3=retract_wheell 1=body 6=body_back 9=propeller
  2   1  p-51mustang broken            1 2 3 4 5 6 7 8 9
     parts: 1=body 6=body_back 9=propeller 8=wingright 5=wingr2 4=retract_wheelr 7=wingleft 2=wingl2 3=retract_wheell
  3   1  p-51mustang destroyed         1 2 3 4 5 6 7 8 9
     parts: 1=body 6=body_back 9=propeller 8=wingright 5=wingr2 4=retract_wheelr 7=wingleft 2=wingl2 3=retract_wheell
  4   1  p-51mustang_single broken     1 2 3 4 5 6 7 8 9
     parts: 1=body 6=body_back 9=propeller 8=wingright 5=wingr2 4=retract_wheelr 7=wingleft 2=wingl2 3=retract_wheell
  5   1  p-51mustang_single destroyed  1 2 3 4 5 6 7 8 9
     parts: 1=body 6=body_back 9=propeller 8=wingright 5=wingr2 4=retract_wheelr 7=wingleft 2=wingl2 3=retract_wheell
```

### 162_parts_boat_01

Name: 162 Parts Boats 01: adn_destroyer .. armor_barge_cs2
Rows 3, placed objects 11, column pitch 1372.7 units (68.6 m), 5 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  adn_destroyer broken       . 2 . . . . . . . . . . 13 14 15 16 17 18 19 20
     parts: 2=body 13=body3 14=body4 15=body5 16=body6 17=body7 18=body8 19=body9 20=body10
  2   1  armor_barge_cs1 destroyed  1
     parts: 1=cabin
  3   1  armor_barge_cs2 destroyed  1
     parts: 1=cabin
```

### 163_parts_boat_02

Name: 163 Parts Boats 02: lci(l) .. lci(l)
Rows 1, placed objects 22, column pitch 2195.1 units (109.8 m), 3 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  lci(l) broken  . . . . . . . . . . . . 13 14 15 16 17 18 19 20 21 22 23 24 25 26 27 28 29 30 31 32 33 34
     parts: 13=anchor 14=body1_1 15=body2_1 16=body3_1 17=body6_1 18=body7_1 19=body8_1 20=body10_1 21=body11_1
            22=body12_1 23=body13_1 24=body14_1 25=body15_1 26=body16_1 27=body17_1 28=body18_1 29=body19_1 30=body9_1
            31=body20_1 32=body4_1 33=body5_1 34=body21_1
```

### 164_parts_train_01

Name: 164 Parts Trains 01: cistern .. tradevan_explosive
Rows 16, placed objects 53, column pitch 502.8 units (25.1 m), 15 columns per line, 1 strip.

```
row  st  entity                        cells
  1   1  cistern broken                1 2 3 4 . . 7
     parts: 1=body 4=wheelright2 3=wheelleft2 2=wheelleft1 7=fuel
  2   1  cistern destroyed             1 2 3 4 . . 7
     parts: 1=body 4=wheelright2 3=wheelleft2 2=wheelleft1 7=fuel
  3   1  crane_m broken                1 . . . 5 . 7
     parts: 1=body 7=turret 5=engine
  4   1  crane_m destroyed             1 . . . . . 7
     parts: 1=body 7=turret
  5   1  platform broken               1 2 3 4 . 6
     parts: 1=body 4=wheelright2 3=wheelleft2 6=wheelright1 2=wheelleft1
  6   1  platform destroyed            1 . . 4
     parts: 1=body 4=wheelright2
  7   1  platform_can broken           1 2 3 4 . 6
     parts: 1=body 4=wheelright2 3=wheelleft2 6=wheelright1 2=wheelleft1
  8   1  platform_can destroyed        1 . . 4
     parts: 1=body 4=wheelright2
  9   1  steam_locomotive broken       1 . . . 5 . 7 8 9
     parts: 1=body 7=wheels_right 8=wheels_left 9=cabin 5=engine
 10   1  steam_locomotive destroyed    1 . . . 5 . 7 8 9
     parts: 1=body 7=wheels_right 8=wheels_left 9=cabin 5=engine
 11   1  tendor broken                 1 . . . . . 7 8 9 10
     parts: 1=body 7=suspender_left1 8=suspender_right1 9=suspender_left 10=suspender_right
 12   1  tendor destroyed              1 . . . . . 7 8 9 10
     parts: 1=body 7=suspender_left1 8=suspender_right1 9=suspender_left 10=suspender_right
 13   1  tradevan broken               1
     parts: 1=body
 14   1  tradevan destroyed            1
     parts: 1=body
 15   1  tradevan_explosive broken     1
     parts: 1=body
 16   1  tradevan_explosive destroyed  1
     parts: 1=body
```

### 165_caution_btr_01

Name: 165 CAUTION Half-tracks APCs 01: m2halftrack .. m3_usa
Rows 2, placed objects 14, column pitch 439.9 units (22 m), 17 columns per line, 1 strip.

```
row  st  entity       cells
  1   1  m2halftrack  1 2 3 4 . . . 8 9 10
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  m3_usa       1 2 3 4 . . . 8 9 10
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 166_caution_car_01

Name: 166 CAUTION Cars trucks 01: fiat35_inf .. gmc
Rows 3, placed objects 20, column pitch 315.3 units (15.8 m), 24 columns per line, 1 strip.

```
row  st  entity       cells
  1   1  fiat35_inf   1 2 3 4 . . . 8 9 10
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  fiat626_inf  1 . 3 4 . . . 8 9 10
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  3   1  gmc          1 2 3 4 . . . 8 9 10
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 167_caution_weapon_01

Name: 167 CAUTION Weapons 01: 100mm_minizini .. zk383
Rows 174, placed objects 174, column pitch 332.3 units (16.6 m), 23 columns per line, 3 strips.

```
row  st  entity                      cells
  1   1  100mm_minizini              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  120mm-55_kazemat            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  3   1  120mm_fg44                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  4   1  150mm_f33                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  5   1  150mm_type6                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  6   1  20mm_type89                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  7   1  20mm_zenitnie               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  8   1  280mm                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  9   1  305mm_type33                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 10   1  37mm_zenitnie               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 11   1  arisaka                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 12   1  avs36                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 13   1  b13                         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 14   1  berettam1918                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 15   1  berthier                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 16   1  berthier_carbine            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 17   1  brandflasche                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 18   1  breda_m_1937                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 19   1  bredasafat_aa               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 20   1  browning_1917               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 21   1  browning_wz_28              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 22   1  browning_wz_30              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 23   1  browningm1917a1             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 24   1  c96                         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 25   1  carcano_m1891special        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 26   1  cha_broadsword              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 27   1  cha_broadsword2             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 28   1  chauchat_mle_15_csrg        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 29   1  crossbow_heavy              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 30   1  dshk_platform               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 31   1  dt-29                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 32   1  eng_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 33   1  eng_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 34   1  erguotou                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 35   1  fedorov_avtomat             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 36   1  fiat_revelli_m35            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 37   1  flak41_88                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 38   1  fm2429                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 39   1  fm_24-29                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 40   1  fra_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 41   1  fra_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 42   1  ger_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 43   1  ger_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 44   1  gewehr41                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 45   1  granatnik_wz_36             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 46   1  grenade_mine_36m            1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 47   1  grenade_mine_breda35        1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 48   1  grenade_mine_f1             1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 49   1  grenade_mine_m39            1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 50   1  grenade_mine_mk1            1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 51   1  grenade_mine_mk2            1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 52   1  grenade_mine_o33            1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]; crashed in the
              wave23 sweep, fixed and passed the retest (spawnall.records.md 4b)
 53   1  grenade_mine_oto35          1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 54   1  grenade_mine_type97         1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 55   1  grenade_mine_type99         1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 56   1  grenade_mine_wz24           1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
 57   1  grenade_mine_z33            1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]; crashed in the
              wave23 sweep, fixed and passed the retest (spawnall.records.md 4b)
 58   1  grenade_n74at               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 59   1  grenade_n77wp               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 60   1  grenade_rg42                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 61   1  grenade_srcm35              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 62   1  grenade_type97_dummy        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 63   1  gunto                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 64   2  gzb39                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 65   2  hangyang88                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 66   2  hotchkiss                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 67   2  hun_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 68   2  hun_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 69   2  ita_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 70   2  ita_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 71   2  jap-falchion                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 72   2  jap_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 73   2  jap_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 74   2  karabin_g_33_40             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 75   2  karabin_wz_98a              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 76   2  karabin_wz_98pso            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 77   2  karabinek_wz_29             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 78   2  karabinek_wz_91_98_25       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 79   2  karabinek_wz_98             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 80   2  knee_mortar_type89          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 81   2  knife_fin                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 82   2  knife_ita                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 83   2  lanciafiamme                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 84   2  lebel_m1886                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 85   2  lebel_m1886_scoped          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 86   2  lee_enfield_mk4             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 87   2  lee_enfield_mk4_s           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 88   2  luk_light                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 89   2  m1917_enfield               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 90   2  m1_carbine_2                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 91   2  mab_42                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 92   2  mac34                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 93   2  mac_1924_29                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 94   2  madsen_m1902                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 95   2  manliher_car_m1895          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 96   2  manliher_m1895_bayonet      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 97   2  manliher_m1895_sniper       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 98   2  mas36                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 99   2  mas38                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
100   2  mas_mle36_gr                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
101   2  mauser_gewehr_98            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
102   2  mauser_pistol               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
103   2  maxim_09                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
104   2  maxim_mg_08                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
105   2  mg131                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
106   2  mg34_2                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
107   2  mg42_2                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
108   2  mg_08                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
109   2  mine_antipersonnel          1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
110   2  mine_antipersonnel_ger      1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
111   2  mine_antipersonnel_ger_vis  1
     caution: mine: armed when placed, explodes when a unit touches it; keep units off its row [I]
112   2  mk10_zn                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
113   2  mors_wz_39                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
114   2  mortar_50                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
115   2  mortar_rm_40                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
116   2  mosin_carabine              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
117   2  mosin_carabine_grenade      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
118   2  mp18                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
119   2  mp34                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
120   2  nambu_type91                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
121   2  plasma_rifle                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
122   2  pol_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
123   2  pol_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
124   2  polish_ptr_ur               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
125   2  ppd                         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
126   3  revolver_mle_1892           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
127   3  rgd33                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
128   3  rom_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
129   3  rom_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
130   3  rsc_m1917                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
131   3  ruby                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
132   3  rus_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
133   3  rus_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
134   3  schwarzlose                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
135   3  schwarzlose_m07_12          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
136   3  schwarzlose_m07_24          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
137   3  shotgun_2                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
138   3  sigm1920                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
139   3  solathurns18                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
140   3  spear                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
141   3  spider_spade                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
142   3  sten_mkii                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
143   3  sterling                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
144   3  steyer_pistol_1912          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
145   3  taisho11                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
146   3  thompson_m1921_30           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
147   3  type100                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
148   3  type38                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
149   3  type38carbine               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
150   3  type38ex                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
151   3  type38rifle_s               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
152   3  type4rifle                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
153   3  type92                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
154   3  type92_1                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
155   3  type96lmg                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
156   3  type97tmg                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
157   3  type98mg                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
158   3  typezhongzheng              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
159   3  ur35                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
160   3  usa_paradropammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
161   3  usa_paradropammo_heavy      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
162   3  vetterlim70                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
163   3  vg2                         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
164   3  vickers_inv                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
165   3  vis_wz35                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
166   3  wz24                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
167   3  wz33                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
168   3  wz35                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
169   3  zb26                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
170   3  zb35                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
171   3  zb53_mg                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
172   3  zh-29                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
173   3  zhayaobao                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
174   3  zk383                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 168_caution_ammo_01

Name: 168 CAUTION Ammo 01: 15cm_rocket_ammo .. rom_ammo_mortar81_fg
Rows 200, placed objects 200, column pitch 160 units (8 m), 48 columns per line, 3 strips.

```
row  st  entity                        cells
  1   1  15cm_rocket_ammo              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  22cm_mortar_shell             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  3   1  240mm_ammo                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  4   1  25mm_jap_zenite               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  5   1  42lp_ammo                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  6   1  all_shell_37x257r_apbc        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  7   1  all_shell_37x257r_apbc-t      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  8   1  all_shell_37x257r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  9   1  all_shell_80_ap               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 10   1  all_shell_80_fg               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 11   1  ammo_arrow                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 12   1  ammo_bolt                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 13   1  ammo_koljan                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 14   1  ammo_koljan2                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 15   1  ammo_mortar81_aballies        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 16   1  ammo_mortar81_abger           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 17   1  ammo_mortar81_abjap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 18   1  ammo_mortar81_arallies        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 19   1  ammo_mortar81_arger           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 20   1  ammo_mortar81_arjap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 21   1  ammo_mortar81_fgallies        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 22   1  ammo_mortar81_fgger           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 23   1  ammo_mortar81_fgjap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 24   1  ammo_mortar81_flallies        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 25   1  ammo_mortar81_flger           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 26   1  ammo_mortar81_fljap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 27   1  ammo_mortar81_icallies        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 28   1  ammo_mortar81_icger           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 29   1  ammo_mortar81_icjap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 30   1  ammo_mortar81_smallies        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 31   1  ammo_mortar81_smger           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 32   1  ammo_mortar81_smjap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 33   1  bomb-fab50                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 34   1  eng_ammo_mortar50_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 35   1  eng_ammo_mortar50_sm          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 36   1  eng_ammo_mortar76_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 37   1  eng_ammo_mortar76_sm          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 38   1  eng_shell_114_fg              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 39   1  eng_shell_114_sm              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 40   1  eng_shell_114_sr              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 41   1  eng_shell_152mm_bl_6-inch_fg  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 42   1  eng_shell_152mm_bl_6-inch_sm  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 43   1  eng_shell_155mm_c17s_fg       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 44   1  eng_shell_155mm_c17s_sm       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 45   1  eng_shell_20x110_hispano      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 46   1  eng_shell_37x257r_apbc        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 47   1  eng_shell_37x257r_apbc-t      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 48   1  eng_shell_37x257r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 49   1  eng_shell_40x304r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 50   1  eng_shell_40x304r_apcbc       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 51   1  eng_shell_40x304r_he          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 52   1  eng_shell_40x311r_aa          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 53   1  eng_shell_40x311r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 54   1  eng_shell_47_apc              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 55   1  eng_shell_47_apcbc            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 56   1  eng_shell_47_fg               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 57   1  eng_shell_47x193r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 58   1  eng_shell_47x193r_he          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 59   1  eng_shell_47x380r_apcbc       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 60   1  eng_shell_57x441r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 61   1  eng_shell_57x441r_apcbc       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 62   1  eng_shell_57x441r_apcr        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 63   1  eng_shell_57x441r_apds        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 64   1  eng_shell_57x441r_he          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 65   1  eng_shell_75x350r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 66   1  eng_shell_75x350r_apcbc       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 67   1  eng_shell_75x350r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 68   1  eng_shell_75x350r_sr          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 69   1  eng_shell_76x420r_he          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 70   1  eng_shell_76x583r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 71   1  eng_shell_76x583r_apcbc       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 72   1  eng_shell_76x583r_apds        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 73   1  eng_shell_77_apcbc            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 74   1  eng_shell_77_apds             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 75   1  eng_shell_77_fg               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 76   2  eng_shell_88x313_ap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 77   2  eng_shell_88x313_he           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 78   2  eng_shell_88x313_sm           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 79   2  eng_shell_93_ap               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 80   2  eng_shell_93_apds             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 81   2  eng_shell_93_fg               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 82   2  eng_shell_93_sr               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 83   2  eng_shell_95x206r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 84   2  eng_shell_95x206r_heat        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 85   2  eng_shell_95x206r_wp          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 86   2  fg_130mm_zenite               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 87   2  fin_ammo_mortar81_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 88   2  fin_ammo_mortar81_sm          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 89   2  fin_shell_114_sr              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 90   2  fin_shell_20x138b_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 91   2  fin_shell_20x138b_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 92   2  fin_shell_47_apc              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 93   2  fin_shell_47_apcbc            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 94   2  fin_shell_47_fg               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 95   2  fr_ammo_mortar81_fg           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 96   2  fr_ammo_mortar81_fl           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 97   2  fr_ammo_mortar81_he           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 98   2  fr_ammo_mortar81_sm           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 99   2  fra_shell_105x390r_fg         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
100   2  fra_shell_37x223_aa           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
101   2  fra_shell_47x193r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
102   2  fra_shell_47x193r_he          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
103   2  fra_shell_47x380r_apcbc       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
104   2  fra_shell_75x350r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
105   2  fra_shell_75x350r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
106   2  fra_shell_75x350r_he          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
107   2  ger_ammo_mortar50_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
108   2  ger_ammo_mortar81_ar          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
109   2  ger_shell_105x155r_ap         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
110   2  ger_shell_105x155r_aphe       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
111   2  ger_shell_105x155r_fg         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
112   2  ger_shell_105x155r_heat       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
113   2  ger_shell_105x155r_wp         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
114   2  ger_shell_128_apcr            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
115   2  ger_shell_128x962r_ap         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
116   2  ger_shell_128x962r_fg         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
117   2  ger_shell_150x260r_fg         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
118   2  ger_shell_150x260r_heat       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
119   2  ger_shell_150x260r_sm         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
120   2  ger_shell_150x260r_wp         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
121   2  ger_shell_20x82_mg151         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
122   2  ger_shell_28x188r_apcr        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
123   2  ger_shell_28x188r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
124   2  ger_shell_37_ap               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
125   2  ger_shell_37_apcr             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
126   2  ger_shell_37_fg               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
127   2  ger_shell_47x408r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
128   2  ger_shell_47x408r_apcr        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
129   2  ger_shell_47x408r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
130   2  ger_shell_50x287r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
131   2  ger_shell_50x287r_apcr        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
132   2  ger_shell_50x287r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
133   2  ger_shell_75x495r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
134   2  ger_shell_75x495r_apcr        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
135   2  ger_shell_75x495r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
136   2  ger_shell_75x495r_heat        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
137   2  ger_shell_76x716r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
138   2  ger_shell_76x716r_apcr        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
139   2  ger_shell_76x716r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
140   2  ger_shell_76x716r_heat        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
141   2  ger_shell_88x822r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
142   2  ger_shell_88x822r_apcr        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
143   2  ger_shell_88x822r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
144   2  ger_shell_88x822r_heat        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
145   2  ger_shell_fg_210              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
146   2  hun_ammo_mortar81_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
147   2  hun_ammo_mortar81_he          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
148   2  hun_ammo_mortar81_sm          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
149   2  hun_shell_105_apcr            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
150   2  hun_shell_105_heat            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
151   2  hun_shell_75_heat             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
152   3  ita_ammo_mortar81_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
153   3  ita_ammo_mortar81_he          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
154   3  ita_ammo_mortar81_sm          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
155   3  ita_shell_105x155r_ap         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
156   3  ita_shell_105x155r_fg         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
157   3  ita_shell_105x155r_heat       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
158   3  ita_shell_149x260r_sm         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
159   3  ita_shell_65x287r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
160   3  ita_shell_65x287r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
161   3  ita_shell_75x246r_wp          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
162   3  ita_shell_90x570r_heat        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
163   3  jap_ammo_5cm_type_89_fg       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
164   3  jap_ammo_mortar81_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
165   3  jap_ammo_mortar81_sm          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
166   3  jap_shell_20x142_ap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
167   3  jap_shell_20x142_fg           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
168   3  jap_shell_20x72rb_type99      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
169   3  jap_shell_25_ap               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
170   3  jap_shell_25_fg               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
171   3  laser_plasma_ammo             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
172   3  luger_mag                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
173   3  mortar_mine                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
174   3  nbk39s                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
175   3  nebel_ic_ammo                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
176   3  plasma_ammo                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
177   3  pol_ammo_mortar46_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
178   3  pol_ammo_mortar81_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
179   3  pol_ammo_mortar81_he          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
180   3  pol_ammo_mortar81_sm          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
181   3  pol_shell_100x180r_fg         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
182   3  pol_shell_100x180r_sr         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
183   3  pol_shell_105x390r_fg         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
184   3  pol_shell_105x390r_sm         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
185   3  pol_shell_105x390r_sr         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
186   3  pol_shell_120mm_de_bange_fg   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
187   3  pol_shell_155mm_c17s_fg       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
188   3  pol_shell_37x257r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
189   3  pol_shell_37x257r_aphe        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
190   3  pol_shell_37x257r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
191   3  pol_shell_40x311r_aa          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
192   3  pol_shell_40x311r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
193   3  pol_shell_75x350r_ap          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
194   3  pol_shell_75x350r_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
195   3  pol_shell_75x350r_sr          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
196   3  ppd_mag                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
197   3  raketenwerfer_ammo            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
198   3  rocket_rs                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
199   3  rom_ammo_mortar120_fg         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
200   3  rom_ammo_mortar81_fg          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 169_caution_ammo_02

Name: 169 CAUTION Ammo 02: rom_ammo_mortar81_he .. v2_a4_rocket
Rows 136, placed objects 136, column pitch 463 units (23.2 m), 16 columns per line, 2 strips.

```
row  st  entity                      cells
  1   1  rom_ammo_mortar81_he        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  rom_ammo_mortar81_sm        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  3   1  rs132_ammo                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  4   1  rus_ammo_mortar120_fl       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  5   1  rus_ammo_mortar120_ic       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  6   1  rus_ammo_mortar120_sm       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  7   1  rus_ammo_mortar50_fg        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  8   1  rus_ammo_mortar81_fg        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  9   1  rus_ammo_mortar81_sm        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 10   1  rus_shell_122x285r_fg       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 11   1  rus_shell_122x285r_heat     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 12   1  rus_shell_122x285r_sm       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 13   1  rus_shell_122x285r_sr       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 14   1  rus_shell_122x785r_ap       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 15   1  rus_shell_122x785r_apcbc    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 16   1  rus_shell_122x785r_fg       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 17   1  rus_shell_122x785r_heat     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 18   1  rus_shell_122x785r_sm       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 19   1  rus_shell_122x785r_sr       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 20   1  rus_shell_152mm_g536_ap     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 21   1  rus_shell_152mm_g536_fg     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 22   1  rus_shell_152mm_g536_pb     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 23   1  rus_shell_20x99r_shvak      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 24   1  rus_shell_37x252sr_ap       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 25   1  rus_shell_37x252sr_fg       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 26   1  rus_shell_45x310r_ap        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 27   1  rus_shell_45x310r_apcr      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 28   1  rus_shell_45x310r_fg        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 29   1  rus_shell_57x480r_ap        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 30   1  rus_shell_57x480r_apcr      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 31   1  rus_shell_57x480r_fg        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 32   1  rus_shell_76x385r_354_apcr  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 33   1  rus_shell_76x385r_354_heat  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 34   1  rus_shell_76x385r_354_sr    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 35   1  rus_shell_85x629r_ap        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 36   1  rus_shell_85x629r_apcr      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 37   1  rus_shell_85x629r_fg        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 38   1  shell_ap_100r               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 39   1  shell_ap_105_t15            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 40   1  shell_ap_20                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 41   1  shell_ap_37_61k             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 42   1  shell_ap_37_hotchkiss       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 43   1  shell_ap_37_m1a3            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 44   1  shell_ap_40_bofors          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 45   1  shell_ap_65                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 46   1  shell_ap_75_41m             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 47   1  shell_ap_75_kwk37           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 48   1  shell_ap_84                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 49   1  shell_ap_bofors             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 50   1  shell_apbc_100r             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 51   1  shell_apcr_105_t15          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 52   1  shell_apcr_37r              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 53   1  shell_apcr_42_pak41         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 54   1  shell_cu_100                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 55   1  shell_cu_105                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 56   1  shell_cu_105_jap            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 57   1  shell_cu_120                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 58   1  shell_cu_122                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 59   1  shell_cu_150                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 60   1  shell_cu_37                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 61   1  shell_cu_40                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 62   1  shell_cu_45                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 63   1  shell_cu_47                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 64   1  shell_cu_50                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 65   1  shell_cu_57                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 66   1  shell_cu_57_jap             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 67   1  shell_cu_75                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 68   1  shell_cu_75_jap             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 69   1  shell_cu_76                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 70   1  shell_cu_77                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 71   1  shell_cu_85                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 72   1  shell_cu_88                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 73   1  shell_cu_90                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 74   1  shell_cu_93                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 75   1  shell_cu_medium             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 76   1  shell_fg_100r               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 77   2  shell_fg_105_t15            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 78   2  shell_fg_130                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 79   2  shell_fg_180                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 80   2  shell_fg_20                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 81   2  shell_fg_37_61k             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 82   2  shell_fg_37_hotchkiss       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 83   2  shell_fg_37_m1a3            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 84   2  shell_fg_40_bofors          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 85   2  shell_fg_42_pak41           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 86   2  shell_fg_65                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 87   2  shell_fg_75_41m             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 88   2  shell_fg_75_kwk37           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 89   2  shell_fg_75_lg40            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 90   2  shell_fg_84                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 91   2  shell_fg_bofors             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 92   2  shell_ger_heat_75           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 93   2  shell_gerl_apc_75           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 94   2  shell_heat_75_41m           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 95   2  shell_heat_75_kwk37         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 96   2  shell_heat_75_kwk37a        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 97   2  shell_heat_75_kwk37b        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 98   2  shell_heat_75_kwk37c        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 99   2  shell_heat_75_lg40          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
100   2  shell_sm_114                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
101   2  shell_sr_120                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
102   2  shell_sr_75                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
103   2  shell_sr_84                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
104   2  shell_zenite_ap_40          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
105   2  shell_zenite_fg_40          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
106   2  sprenggranate               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
107   2  us_ammo_mortar81_he         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
108   2  us_ammo_mortar81_ic         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
109   2  usa_shell_105r_cu           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
110   2  usa_shell_105r_he           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
111   2  usa_shell_105r_wp           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
112   2  usa_shell_155mm_m1_he       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
113   2  usa_shell_155mm_m1_sm       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
114   2  usa_shell_37x223r_ap        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
115   2  usa_shell_37x223r_apc       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
116   2  usa_shell_37x223r_fg        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
117   2  usa_shell_37x223sr_aa       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
118   2  usa_shell_40x311r_aa        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
119   2  usa_shell_40x311r_ap        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
120   2  usa_shell_75er_ap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
121   2  usa_shell_75er_apcbc        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
122   2  usa_shell_75er_fg           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
123   2  usa_shell_75er_he           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
124   2  usa_shell_75er_hvap         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
125   2  usa_shell_75x350r_apcbc     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
126   2  usa_shell_75x350r_hvap      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
127   2  usa_shell_75x350r_wp        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
128   2  usa_shell_76ur_ap           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
129   2  usa_shell_76ur_apcbc        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
130   2  usa_shell_76ur_fg           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
131   2  usa_shell_76ur_hvap         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
132   2  usa_shell_76ur_wp           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
133   2  usa_shell_90x602r_ap        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
134   2  usa_shell_90x602r_fg        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
135   2  usa_shell_90x602r_hvap      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
136   2  v2_a4_rocket                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 170_caution_equip_01

Name: 170 CAUTION Equipment 01: 7_oficer_summer_ruminia .. winterhat_nkr
Rows 196, placed objects 196, column pitch 160 units (8 m), 48 columns per line, 3 strips.

```
row  st  entity                            cells
  1   1  7_oficer_summer_ruminia           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  ammo_box_small_us                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  3   1  ammo_box_small_us_76mm            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  4   1  ammo_holster                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  5   1  ammobags                          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  6   1  beret_commando1                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  7   1  beret_sas2                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  8   1  body_armor_br02                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  9   1  box_drop                          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 10   1  budionovka                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 11   1  camo_spawner                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 12   1  cap2_ger                          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 13   1  cap2_grc                          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 14   1  cap3_grc                          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 15   1  cap4_rus                          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 16   1  cap_civilian_hat                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 17   1  cap_dutch_officer                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 18   1  cap_eng_general                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 19   1  cap_eng_keffiyeh                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 20   1  cap_eng_pilot                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 21   1  cap_eng_slouch                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 22   1  cap_fra2                          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 23   1  cap_fra_beret_commando            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 24   1  cap_fra_beret_tank                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 25   1  cap_fra_beret_tank_officer        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 26   1  cap_fra_chechia                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 27   1  cap_fra_chechia_cover             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 28   1  cap_fra_kepi_legion               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 29   1  cap_fra_kepi_officer_colonial     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 30   1  cap_fra_kepi_officer_hussars      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 31   1  cap_fra_kepi_officer_legion       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 32   1  cap_fra_kepi_officer_moroccan     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 33   1  cap_fra_marine                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 34   1  cap_fra_marine_officer            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 35   1  cap_fra_radiohead                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 36   1  cap_fra_sidecap                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 37   1  cap_fra_sidecap_chasseur          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 38   1  cap_fra_sidecap_chasseur_officer  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 39   1  cap_fra_sidecap_colonial          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 40   1  cap_fra_sidecap_officer           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 41   1  cap_fra_sidecap_spahi             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 42   1  cap_ger_m43_lw                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 43   1  cap_ger_sc                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 44   1  cap_ger_sidecap_lw                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 45   1  cap_ger_ss_ushanka                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 46   1  cap_grc                           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 47   1  cap_ita_alpini                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 48   1  cap_ita_basco_mas                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 49   1  cap_ita_bus_officer               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 50   1  cap_ita_bus_officer_afr           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 51   1  cap_ita_bustina                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 52   1  cap_ita_bustina_afr               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 53   1  cap_ita_navy                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 54   1  cap_jap_snlf                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 55   1  cap_nkr                           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 56   1  cap_pol_beret                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 57   1  cap_pol_beret_officer             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 58   1  cap_pol_fieldcap                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 59   1  cap_pol_fieldcap43                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 60   1  cap_pol_officer                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 61   1  cap_pol_radiohead                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 62   1  cap_pol_sidecap                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 63   1  cap_rus_bud                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 64   1  cap_rus_radiohead                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 65   1  cap_rus_ushanka                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 66   1  cap_rus_ushanka_down              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 67   1  cap_sailor_jap                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 68   1  cap_usa_general                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 69   1  cap_usa_jeepcap                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 70   1  cap_usa_navy                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 71   1  cap_usa_pilot                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 72   2  cap_usa_radiohead                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 73   2  cap_usa_usmc_radiohead            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 74   2  cha_helmet                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 75   2  cha_oficer_cap29                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 76   2  cigarette                         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 77   2  crate_uk_mortar                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 78   2  dutch_gear                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 79   2  entrenching_tool                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 80   2  entrenching_tool_maxim            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 81   2  entrenching_tool_sniper           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 82   2  fieldcap1_chn                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 83   2  fieldcap1_hun                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 84   2  fieldcap1_knil                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 85   2  fieldcap2_chn                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 86   2  fieldcap2_nkr                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 87   2  fieldcap3_chn                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 88   2  fieldcap3_knil                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 89   2  fieldcap3_rus                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 90   2  fieldcap_chn                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 91   2  fieldcap_fin_2                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 92   2  fieldcap_ger_tank                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 93   2  fieldcap_ger_volkssturm           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 94   2  fieldcap_m43                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 95   2  fieldcap_nkr                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 96   2  fieldcap_rus2                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 97   2  fieldcap_rus_39                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 98   2  flashlight                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 99   2  fr_backpack                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
100   2  glasses                           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
101   2  helmet1_dutch                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
102   2  helmet1_est                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
103   2  helmet1_fra_medic                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
104   2  helmet1_grc                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
105   2  helmet1_knil_flap                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
106   2  helmet2_knil                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
107   2  helmet2_knil_flap                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
108   2  helmet4_fin                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
109   2  helmet5_eng                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
110   2  helmet_eng_navy                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
111   2  helmet_eng_pilot                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
112   2  helmet_fra                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
113   2  helmet_fra1                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
114   2  helmet_fra2                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
115   2  helmet_fra_cover                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
116   2  helmet_fra_goumier                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
117   2  helmet_fra_m1                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
118   2  helmet_fra_m1_2                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
119   2  helmet_fra_m1_colonial            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
120   2  helmet_fra_m26                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
121   2  helmet_fra_m26_chasseur           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
122   2  helmet_fra_m26_colonial           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
123   2  helmet_fra_m26_ffl                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
124   2  helmet_fra_m26_moroccan           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
125   2  helmet_fra_m35_inf                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
126   2  helmet_fra_m35_tank               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
127   2  helmet_fra_mkii                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
128   2  helmet_fra_pith                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
129   2  helmet_fra_pith2                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
130   2  helmet_ger_m40_clean              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
131   2  helmet_ger_m40_lw                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
132   2  helmet_ger_m40_ss2                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
133   2  helmet_ger_pilot                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
134   2  helmet_pilot_rus                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
135   2  helmet_pilot_su                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
136   2  helmet_pol_43                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
137   2  helmet_pol_pilot                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
138   2  helmet_pol_tank                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
139   2  helmet_pol_wz15                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
140   2  helmet_pol_wz16                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
141   2  helmet_pol_wz31                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
142   3  helmet_rus_36                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
143   3  helmet_rus_para_goggles2          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
144   3  helmet_rus_ssh36                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
145   3  helmet_rus_tank_goggles           1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
146   3  helmet_rus_tank_goggles2          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
147   3  helmet_sov                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
148   3  helmet_sov_m                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
149   3  helmet_usa_506th                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
150   3  helmet_usa_506th_camo             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
151   3  helmet_usa_506th_camo_nco         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
152   3  helmet_usa_506th_camo_officer     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
153   3  helmet_usa_506th_nco              1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
154   3  helmet_usa_506th_officer          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
155   3  helmet_usa_clean                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
156   3  helmet_usa_marine                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
157   3  helmet_usa_medic                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
158   3  helmet_usa_nco                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
159   3  helmet_usa_net                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
160   3  helmet_usa_officer                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
161   3  helmet_usa_pilot                  1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
162   3  helmet_usa_ranger_officer         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
163   3  legion_cap1                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
164   3  mask_ger_afr                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
165   3  mask_ger_sniper                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
166   3  native_shield                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
167   3  native_shield2                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
168   3  navy_pilot_helmet                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
169   3  panzer_backpack                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
170   3  pilothelmet_eng                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
171   3  pol_fieldcap_wz37                 1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
172   3  pol_fieldcap_wz37radio            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
173   3  pol_helmet_adriana                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
174   3  pol_helmet_m16                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
175   3  pol_helmet_wz31                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
176   3  pol_knapsack                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
177   3  pol_rogatywka_wz36                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
178   3  pol_tank_helmet                   1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
179   3  radiocap_hun                      1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
180   3  radioman_hat1                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
181   3  radioman_hat2                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
182   3  snlf_helmet                       1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
183   3  sovet-ammo                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
184   3  spade_inv_foxhole_cannon          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
185   3  spade_inv_foxhole_tank            1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
186   3  spade_inv_trenches                1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
187   3  spade_inv_trenches_mg             1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
188   3  spade_inv_trenches_mortar         1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
189   3  sunglasses                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
190   3  tankhelmet_sov                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
191   3  tortoise_armor                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
192   3  tow_rope                          1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
193   3  us_gasmask_bag                    1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
194   3  us_musette                        1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
195   3  waffen_fieldcap_off               1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
196   3  winterhat_nkr                     1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 171_caution_service_01

Name: 171 CAUTION Service helpers 01: ammo_box_axm_art .. welding
Rows 110, placed objects 112, column pitch 407.4 units (20.4 m), 18 columns per line, 4 strips.

```
row  st  entity                       cells
  1   1  ammo_box_axm_art             1
     caution: service helper: check its use before placing [I]
  2   1  ammo_box_axm_art_xx          1
     caution: service helper: check its use before placing [I]
  3   1  ammo_box_axm_inf             1
     caution: service helper: check its use before placing [I]
  4   1  ammo_box_axm_inf_xx          1
     caution: service helper: check its use before placing [I]
  5   1  ammo_box_axm_special         1
     caution: service helper: check its use before placing [I]
  6   1  ammo_box_axm_special_xx      1
     caution: service helper: check its use before placing [I]
  7   1  ammo_box_eng_art             1
     caution: service helper: check its use before placing [I]
  8   1  ammo_box_eng_art_xx          1
     caution: service helper: check its use before placing [I]
  9   1  ammo_box_eng_inf             1
     caution: service helper: check its use before placing [I]
 10   1  ammo_box_eng_inf_xx          1
     caution: service helper: check its use before placing [I]
 11   1  ammo_box_eng_special         1
     caution: service helper: check its use before placing [I]
 12   1  ammo_box_eng_special_xx      1
     caution: service helper: check its use before placing [I]
 13   1  ammo_box_ger_art             1
     caution: service helper: check its use before placing [I]
 14   1  ammo_box_ger_art_xx          1
     caution: service helper: check its use before placing [I]
 15   1  ammo_box_ger_inf             1
     caution: service helper: check its use before placing [I]
 16   1  ammo_box_ger_inf_xx          1
     caution: service helper: check its use before placing [I]
 17   1  ammo_box_ger_special         1
     caution: service helper: check its use before placing [I]
 18   1  ammo_box_ger_special_xx      1
     caution: service helper: check its use before placing [I]
 19   1  ammo_box_jap_art             1
     caution: service helper: check its use before placing [I]
 20   1  ammo_box_jap_art_xx          1
     caution: service helper: check its use before placing [I]
 21   1  ammo_box_jap_inf             1
     caution: service helper: check its use before placing [I]
 22   1  ammo_box_jap_inf_xx          1
     caution: service helper: check its use before placing [I]
 23   1  ammo_box_jap_special         1
     caution: service helper: check its use before placing [I]
 24   1  ammo_box_jap_special_xx      1
     caution: service helper: check its use before placing [I]
 25   1  ammo_box_rus_art             1
     caution: service helper: check its use before placing [I]
 26   1  ammo_box_rus_art_xx          1
     caution: service helper: check its use before placing [I]
 27   1  ammo_box_rus_inf             1
     caution: service helper: check its use before placing [I]
 28   1  ammo_box_rus_inf_xx          1
     caution: service helper: check its use before placing [I]
 29   1  ammo_box_rus_special         1
     caution: service helper: check its use before placing [I]
 30   1  ammo_box_rus_special_xx      1
     caution: service helper: check its use before placing [I]
 31   1  ammo_box_us_art              1
     caution: service helper: check its use before placing [I]
 32   1  ammo_box_us_art_xx           1
     caution: service helper: check its use before placing [I]
 33   2  ammo_box_us_inf              1
     caution: service helper: check its use before placing [I]
 34   2  ammo_box_us_inf_xx           1
     caution: service helper: check its use before placing [I]
 35   2  ammo_box_us_special          1
     caution: service helper: check its use before placing [I]
 36   2  ammo_box_us_special_xx       1
     caution: service helper: check its use before placing [I]
 37   2  animal_dog3                  1
     caution: service helper: check its use before placing [I]
 38   2  battle                       1
     caution: service helper: check its use before placing [I]
 39   2  birds                        1
     caution: service helper: check its use before placing [I]
 40   2  exp_det_dust                 1
     caution: service helper: check its use before placing [I]
 41   2  flag                         1
     caution: service helper: check its use before placing [I]
 42   2  flag_point                   1
     caution: service helper: check its use before placing [I]
 43   2  flag_point_1                 1
     caution: service helper: check its use before placing [I]
 44   2  flag_point_10                1
     caution: service helper: check its use before placing [I]
 45   2  flag_point_11                1
     caution: service helper: check its use before placing [I]
 46   2  flag_point_12                1
     caution: service helper: check its use before placing [I]
 47   2  flag_point_13                1
     caution: service helper: check its use before placing [I]
 48   2  flag_point_14                1
     caution: service helper: check its use before placing [I]
 49   2  flag_point_15                1
     caution: service helper: check its use before placing [I]
 50   2  flag_point_16                1
     caution: service helper: check its use before placing [I]
 51   2  flag_point_17                1
     caution: service helper: check its use before placing [I]
 52   2  flag_point_2                 1
     caution: service helper: check its use before placing [I]
 53   2  flag_point_3                 1
     caution: service helper: check its use before placing [I]
 54   2  flag_point_4                 1
     caution: service helper: check its use before placing [I]
 55   2  flag_point_5                 1
     caution: service helper: check its use before placing [I]
 56   2  flag_point_6                 1
     caution: service helper: check its use before placing [I]
 57   2  flag_point_7                 1
     caution: service helper: check its use before placing [I]
 58   2  flag_point_8                 1
     caution: service helper: check its use before placing [I]
 59   2  flag_point_9                 1
     caution: service helper: check its use before placing [I]
 60   2  flag_point_frontlines        1
     caution: service helper: check its use before placing [I]
 61   2  flag_ring                    1
     caution: service helper: check its use before placing [I]
 62   2  flag_slave                   1
     caution: service helper: check its use before placing [I]
 63   2  flare                        1
     caution: service helper: check its use before placing [I]
 64   2  flash_gun_big_entity         1
     caution: service helper: check its use before placing [I]
 65   3  flashblue                    1
     caution: service helper: check its use before placing [I]
 66   3  flashgreen                   1
     caution: service helper: check its use before placing [I]
 67   3  flashred                     1
     caution: service helper: check its use before placing [I]
 68   3  insects_looped_grasshopper2  1
     caution: service helper: check its use before placing [I]
 69   3  insects_looped_grasshopper3  1
     caution: service helper: check its use before placing [I]
 70   3  insects_looped_insects1      1
     caution: service helper: check its use before placing [I]
 71   3  insects_looped_insects2      1
     caution: service helper: check its use before placing [I]
 72   3  landing                      1
     caution: service helper: check its use before placing [I]
 73   3  light_plafond_dim_entity     1
     caution: service helper: check its use before placing [I]
 74   3  light_plafond_dim_w_entity   1
     caution: service helper: check its use before placing [I]
 75   3  map_point                    1
     caution: service helper: check its use before placing [I]
 76   3  night                        1
     caution: service helper: check its use before placing [I]
 77   3  obstacle                     1
     caution: service helper: check its use before placing [I]
 78   3  para_ammo                    1 2
     caution: service helper: check its use before placing [I]
 79   3  para_ammo_empty              1 2
     caution: service helper: check its use before placing [I]
 80   3  paratrooper_attach           1
     caution: service helper: check its use before placing [I]
 81   3  pointer                      1
     caution: service helper: check its use before placing [I]
 82   3  radio                        1
     caution: service helper: check its use before placing [I]
 83   3  rain_dripping                1
     caution: service helper: check its use before placing [I]
 84   3  rain_metal                   1
     caution: service helper: check its use before placing [I]
 85   3  rain_puddle                  1
     caution: service helper: check its use before placing [I]
 86   3  rain_wood                    1
     caution: service helper: check its use before placing [I]
 87   3  rain_wood1                   1
     caution: service helper: check its use before placing [I]
 88   3  river                        1
     caution: service helper: check its use before placing [I]
 89   3  river_looped                 1
     caution: service helper: check its use before placing [I]
 90   4  skirmish_bonus_pointer       1
     caution: service helper: check its use before placing [I]
 91   4  skirmish_flag                1
     caution: service helper: check its use before placing [I]
 92   4  skirmish_flag_15_bonus       1
     caution: service helper: check its use before placing [I]
 93   4  skirmish_flag_15_tank        1
     caution: service helper: check its use before placing [I]
 94   4  skirmish_flag_20_victory     1
     caution: service helper: check its use before placing [I]
 95   4  skirmish_flag_250_victory    1
     caution: service helper: check its use before placing [I]
 96   4  skirmish_flag_30_defence     1
     caution: service helper: check its use before placing [I]
 97   4  skirmish_flag_30_infantry    1
     caution: service helper: check its use before placing [I]
 98   4  skirmish_flag_30_jeep        1
     caution: service helper: check its use before placing [I]
 99   4  skirmish_flag_30_special     1
     caution: service helper: check its use before placing [I]
100   4  skirmish_flag_30_tank        1
     caution: service helper: check its use before placing [I]
101   4  skirmish_flag_5_heavy        1
     caution: service helper: check its use before placing [I]
102   4  skirmish_flag_5_rocket       1
     caution: service helper: check its use before placing [I]
103   4  skirmish_flag_5_victory      1
     caution: service helper: check its use before placing [I]
104   4  skirmish_flag_border         1
     caution: service helper: check its use before placing [I]
105   4  skirmish_flag_victory        1
     caution: service helper: check its use before placing [I]
106   4  skirmish_pointer             1
     caution: service helper: check its use before placing [I]
107   4  skirmish_target              1
     caution: service helper: check its use before placing [I]
108   4  spawn_point                  1
     caution: service helper: check its use before placing [I]
109   4  waterrun                     1
     caution: service helper: check its use before placing [I]
110   4  welding                      1
     caution: service helper: check its use before placing [I]
```

### 172_variants_tank_01

Name: 172 Variants Tanks 01: achilles .. is2_44
Rows 60, placed objects 109, column pitch 506.2 units (25.3 m), 15 columns per line, 2 strips.

```
row  st  entity               cells
  1   1  achilles             1=1
  2   1  achilles_elite_gun   1=1
  3   1  bishop               1=1 2=d
  4   1  black_prince         1=1
  5   1  bm_8_24              1=1
  6   1  brummbar             1=1 2=2 3=d
  7   1  brummbar_early       1=1 2=2
  8   1  bt42                 1=1
  9   1  bt5                  1=1
 10   1  bt7_35               1=1 2=m
 11   1  bt7_35k              1=1 2=m
 12   1  bt7_37_0             1=1 2=m
 13   1  bt7_37_1             1=1 2=m
 14   1  bt7a                 1=1 2=2
 15   1  centurion            1=1 2=d
 16   1  challenger_a30       1=1
 17   1  challenger_a30_43    1=1
 18   1  chi-he               1=d
 19   1  chi-ri               1=1
 20   1  chi-ri_2             1=1
 21   1  chi-to               1=1
 22   1  chi-to_2             1=1
 23   1  churchill_avre       1=1
 24   1  churchill_crocodile  1=1
 25   1  churchill_kangaroo   1=1
 26   1  churchill_mk_ix      1=1
 27   1  churchill_mk_v_cs    1=1
 28   1  churchill_mk_vii     1=1
 29   1  cometa34             1=1
 30   2  cometa34_elite_gun   1=1
 31   2  cromwell_mk_iv       1=1
 32   2  cromwell_mk_vi       1=1
 33   2  cromwell_mk_vii      1=1
 34   2  cromwell_mk_viii     1=1
 35   2  crusaderaa1          1=1
 36   2  crusaderaa2          1=1
 37   2  crusaderi            1=1
 38   2  crusaderics          1=1
 39   2  crusaderii           1=1
 40   2  elefant              1=1 2=2 3=d
 41   2  elefant_ger2         1=1 2=2 3=d
 42   2  flammpz38            1=1 2=2 3=2a 4=2b 5=d
 43   2  grant_m3             1=1 2=d
 44   2  grant_m3r            1=1 2=d
 45   2  grille               1=1 2=2
 46   2  hetzer               1=1 2=2 3=2a 4=2b 5=d
 47   2  hetzer_ger2          1=1 2=2 3=d
 48   2  hetzer_ss            1=1 2=2 3=2a 4=2b 5=d
 49   2  ho-ni1               1=1
 50   2  ho-ni2               1=1
 51   2  ho-ni_3              1=1
 52   2  ho-ri                1=1
 53   2  ho-ri_1              1=1
 54   2  hummel               1=1 2=2 3=d
 55   2  is1                  1=1 2=2 3=3 4=china
 56   2  is122                1=1 2=2 3=3 4=china
 57   2  is122_guard          1=1 2=2 3=3 4=china
 58   2  is1_guard            1=1 2=2 3=3 4=china
 59   2  is2                  1=1 2=elite 3=guards
 60   2  is2_44               1=1 2=elite 3=guards
```

### 173_variants_tank_02

Name: 173 Variants Tanks 02: is2_elite .. m149_vet
Rows 44, placed objects 88, column pitch 466.8 units (23.3 m), 16 columns per line, 2 strips.

```
row  st  entity                cells
  1   1  is2_elite             1=1 2=elite 3=guards
  2   1  is2_elite_44          1=1 2=elite 3=guards
  3   1  is2_guard             1=1 2=elite 3=guards
  4   1  is2_guard_44          1=1 2=elite 3=guards
  5   1  isu122                1=1
  6   1  isu122_44             1=1
  7   1  isu122_guard          1=1
  8   1  isu122_guard_44       1=1
  9   1  isu152                1=1
 10   1  isu152_guard          1=1
 11   1  jagdpanther           1=1 2=2 3=2a 4=2b 5=d
 12   1  jagdpanther_ss        1=1 2=2 3=2a 4=2b 5=d
 13   1  jagdpanther_vet       1=1 2=2 3=2a 4=2b 5=d
 14   1  jagdpanzer_iv         1=1 2=2 3=d
 15   1  jagdpanzer_iv_l48     1=1 2=2 3=d
 16   1  jagdpanzer_iv_l48_ss  1=1 2=2 3=d
 17   1  jagdpanzer_iv_ss      1=1 2=2 3=d
 18   1  jagdpanzer_iv_vet     1=1 2=2 3=d
 19   1  jagdtiger             1=1 2=2 3=2a 4=d
 20   1  jagdtiger_ger2        1=1 2=2 3=2a 4=d
 21   1  ke-nu                 1=d
 22   1  kv1                   1=1
 23   1  kv1_40                1=1
 24   1  kv1_41                1=1
 25   1  kv1_42                1=1
 26   1  kv1_guard             1=1
 27   1  kv1s                  1=1
 28   1  kv1s_42               1=1
 29   1  kv1s_guard            1=1
 30   1  kv2                   1=1
 31   1  kv85                  1=1
 32   2  kv85_guard            1=1
 33   2  kv8_41                1=1
 34   2  l335                  1=1 2=2
 35   2  l335c                 1=1 2=2
 36   2  l35lf                 1=1 2=2
 37   2  m10wolverine          1=1
 38   2  m10wolverine_42       1=1
 39   2  m10wolverine_eng      1=1
 40   2  m1139                 1=1 2=2
 41   2  m12gmc                1=1
 42   2  m12gmc_vet            1=1
 43   2  m149                  1=1 2=2 3=d
 44   2  m149_vet              1=1 2=2 3=d
```

### 174_variants_tank_03

Name: 174 Variants Tanks 03: m18 .. m4a4_firefly_tulip
Rows 32, placed objects 60, column pitch 383.4 units (19.2 m), 20 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  m18                     1=1 2=2 3=3 4=d 5=aut1 6=autlate 7=bare 8=win 9=win2 10=win3
  2   1  m26_pershing            1=1
  3   1  m26_pershing_vet        1=1
  4   1  m26e4                   1=1
  5   1  m26e4_ace               1=1
  6   1  m36                     1=1
  7   1  m36_vet                 1=1
  8   1  m36b1                   1=1 2=2
  9   1  m3stuart_early          1=1 2=2 3=d 4=jap
 10   1  m3stuart_eng            1=1 2=2 3=d 4=jap
 11   1  m4a1                    1=1 2=2 3=d 4=jap
 12   1  m4a1_76w                1=1
 13   1  m4a1_76w_eng            1=1
 14   1  m4a1_eng                1=1 2=2 3=d
 15   1  m4a2                    1=1
 16   1  m4a2_76w                1=1
 17   1  m4a3_105                1=1
 18   1  m4a3_75                 1=1 2=2
 19   1  m4a3_zippo              1=1
 20   1  m4a3c                   1=1
 21   1  m4a3e2_jumbo            1=1
 22   1  m4a3e2_jumbo_76         1=1
 23   1  m4a3e2_jumbo_76_vet     1=1
 24   1  m4a3e8                  1=1 2=2
 25   1  m4a3e8_fury             1=1 2=2 3=3
 26   1  m4a3m                   1=1 2=d
 27   1  m4a3m_eng               1=1 2=d
 28   1  m4a3m_eng_single        1=1 2=d
 29   1  m4a4                    1=1
 30   1  m4a4_firefly            1=1
 31   1  m4a4_firefly_elite_gun  1=1
 32   1  m4a4_firefly_tulip      1=1
```

### 175_variants_tank_04

Name: 175 Variants Tanks 04: m4a4_firefly_vet .. pz4j
Rows 62, placed objects 197, column pitch 530.9 units (26.5 m), 14 columns per line, 2 strips.

```
row  st  entity               cells
  1   1  m4a4_firefly_vet     1=1
  2   1  m4a4_tulip           1=1
  3   1  m4sherman            1=1 2=d
  4   1  m5a1                 1=1 2=d
  5   1  m5a1_eng             1=1 2=d
  6   1  m7                   1=1 2=d
  7   1  m7518                1=1 2=2
  8   1  m7_eng               1=1 2=d
  9   1  m8                   1=1 2=d
 10   1  m9053                1=1 2=2
 11   1  m9053_vet            1=1 2=2
 12   1  marder_3h            1=1 2=2 3=d
 13   1  matildamk1           1=d
 14   1  mk2a                 1=d 2=jap
 15   1  mk3                  1=1 2=d
 16   1  mk3_43               1=1 2=d
 17   1  mk4                  1=1 2=2a 3=d
 18   1  mk4_42               1=1 2=2a 3=d
 19   1  mk6                  1=1
 20   1  mk6_42               1=1
 21   1  mk7                  1=1
 22   1  mk7_43               1=1
 23   1  nashorn              1=1 2=2 3=d
 24   1  nashorn_ger2         1=1 2=2 3=d
 25   1  nashorn_ss           1=1 2=2 3=d
 26   1  nimrod               1=1
 27   1  ostwind              1=1 2=2 3=d
 28   1  ostwind_ger2         1=1 2=2 3=d
 29   1  ot34_2               1=1
 30   1  ot_t34_3             1=1 2=guard
 31   1  p40                  1=1 2=2
 32   1  panther5g_hungarian  1=1 2=ace 3=d
 33   2  pz1                  1=1 2=2 3=3 4=d
 34   2  pz1_ger2             1=1 2=2 3=3 4=d
 35   2  pz1b                 1=1 2=2 3=d
 36   2  pz1b_ger2            1=1 2=2 3=d
 37   2  pz2f                 1=1 2=d
 38   2  pz2l                 1=1 2=2
 39   2  pz3                  1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 40   2  pz3_ger2             1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 41   2  pz3_l                1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 42   2  pz3_m                1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 43   2  pz3_m_flamer         1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 44   2  pz3_m_ss             1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 45   2  pz3e                 1=1 2=2 3=d
 46   2  pz3f                 1=1 2=2 3=d
 47   2  pz3f_ger2            1=1 2=2 3=d
 48   2  pz3j                 1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 49   2  pz3m                 1=1 2=2
 50   2  pz3n                 1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 51   2  pz3n_42              1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 52   2  pz3n_ss              1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
 53   2  pz4d                 1=1 2=d
 54   2  pz4e                 1=1 2=d
 55   2  pz4f                 1=1 2=d
 56   2  pz4g                 1=1 2=2 3=2a 4=d
 57   2  pz4g_42              1=1 2=2 3=2a 4=d
 58   2  pz4g_ger2            1=1 2=2 3=2a 4=d
 59   2  pz4h                 1=1 2=2 3=2a 4=d
 60   2  pz4h_ger2            1=1 2=2 3=2a 4=d
 61   2  pz4h_vet             1=1 2=2 3=2a 4=d
 62   2  pz4j                 1=1 2=2 3=2a 4=d
```

### 176_variants_tank_05

Name: 176 Variants Tanks 05: pz4j_vet .. sdkfz182b
Rows 24, placed objects 111, column pitch 650 units (32.5 m), 11 columns per line, 1 strip.

```
row  st  entity          cells
  1   1  pz4j_vet        1=1 2=2 3=2a 4=d
  2   1  pz5a            1=1 2=2 3=2a 4=2b 5=d
  3   1  pz5d            1=1
  4   1  pz5g            1=1 2=2 3=2a 4=2b 5=d
  5   1  pz5g_ace        1=1 2=ace 3=d
  6   1  pz5g_ger2       1=1 2=2 3=2a 4=2b 5=d
  7   1  pz5g_veteran    1=1 2=ace 3=d
  8   1  pz6bh           1=1 2=2 3=2a 4=d
  9   1  pz6bh_ace       1=1 2=ace 3=d
 10   1  pz6bh_ger2      1=1 2=2 3=2a 4=d
 11   1  pz6bh_ss        1=1 2=2 3=2a 4=d
 12   1  pz6bh_vet       1=1 2=ace 3=d
 13   1  pz6e            1=1 2=1a 3=2 4=2a 5=2b 6=3 7=4 8=4hun 9=d 10=da
 14   1  pz6e_ace        1=1 2=d
 15   1  pz6e_ger2       1=1 2=1a 3=2 4=2a 5=2b 6=3 7=4 8=4hun 9=d 10=da
 16   1  pz6e_hun        1=1 2=1a 3=2 4=2a 5=2b 6=3 7=4 8=4hun 9=d 10=da
 17   1  pz6e_hun_vet    1=1 2=1a 3=2 4=2a 5=2b 6=3 7=4 8=4hun 9=d 10=da
 18   1  pz6e_hungarian  1=1 2=1a 3=2 4=2a 5=2b 6=3 7=4 8=4hun 9=d 10=da
 19   1  pz6h            1=1 2=2 3=d
 20   1  pzkpfw38t_aufk  1=1 2=2 3=d
 21   1  pzkpfw38t_b     1=1 2=d
 22   1  pzkpfw756       1=1
 23   1  sdkfz138_1      1=1 2=2 3=d
 24   1  sdkfz182b       1=1 2=2 3=d
```

### 177_variants_tank_06

Name: 177 Variants Tanks 06: sdkfz303 .. stug4g
Rows 9, placed objects 31, column pitch 574.2 units (28.7 m), 13 columns per line, 1 strip.

```
row  st  entity      cells
  1   1  sdkfz303    1=1 2=2 3=d
  2   1  sig33b      1=1 2=2 3=d
  3   1  stug3e      1=1 2=1a 3=2 4=2a 5=a 6=d 7=da
  4   1  stug3f      1=1 2=2 3=d
  5   1  stug3f_8    1=1 2=2 3=d
  6   1  stug3g      1=1 2=2 3=d
  7   1  stug3g_ace  1=1 2=2 3=d
  8   1  stug3g_vet  1=1 2=2 3=d
  9   1  stug4g      1=1 2=2 3=d
```

### 178_variants_tank_07

Name: 178 Variants Tanks 07: stug4g_vet .. zsu37
Rows 50, placed objects 73, column pitch 644.2 units (32.2 m), 11 columns per line, 3 strips.

```
row  st  entity         cells
  1   1  stug4g_vet     1=1 2=2 3=d
  2   1  stuh42         1=1 2=2 3=d
  3   1  stuh42_vet     1=1 2=2 3=d
  4   1  su100          1=1
  5   1  su100_guard    1=1
  6   1  su122          1=1
  7   1  su152          1=1
  8   1  su76           1=1 2=2
  9   1  su76_guard     1=1 2=2
 10   1  su85           1=1
 11   1  su85_guard     1=1
 12   1  t26            1=1
 13   1  t34_0          1=1
 14   1  t34_1          1=1
 15   1  t34_2          1=1
 16   1  t34_2_ger      1=1
 17   2  t34_2_guard    1=1
 18   2  t34_3          1=1 2=guard
 19   2  t34_3_43       1=1
 20   2  t34_3_elite    1=1 2=guard
 21   2  t34_3_fin      1=1
 22   2  t34_3_fin_vet  1=1
 23   2  t34_3_ger2     1=1 2=2 3=d
 24   2  t34_3_guard    1=1 2=guard
 25   2  t34_41         1=1
 26   2  t34_42         1=1
 27   2  t34_42m        1=1
 28   2  t34m           1=1
 29   2  t34m_single    1=1
 30   2  t60            1=1
 31   2  t70            1=1 2=2
 32   2  t70_guard      1=1 2=2
 33   2  tacam_t60      1=1
 34   2  toldi1         1=1
 35   2  toldi1_rocket  1=1
 36   2  toldi2         1=1
 37   2  turan1         1=1
 38   2  turan1_44      1=1
 39   2  turan2         1=1
 40   2  turan2_vet     1=1
 41   2  turan3         1=1
 42   2  turan3_vet     1=1
 43   2  veteran_tiger  1=1 2=2 3=d
 44   2  welberwind     1=1 2=2 3=d
 45   2  wespe          1=1 2=2 3=d
 46   2  wespe_ger2     1=1 2=2 3=d
 47   2  zis_30         1=1
 48   3  zrinyi1        1=1
 49   3  zrinyi2        1=1
 50   3  zsu37          1=1
```

### 179_variants_btr_01

Name: 179 Variants Half-tracks APCs 01: ab41 .. sdkfz250_1_single
Rows 62, placed objects 155, column pitch 607.1 units (30.4 m), 12 columns per line, 2 strips.

```
row  st  entity              cells
  1   1  ab41                1=1 2=2
  2   1  ba11                1=1
  3   1  ba64                1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  4   1  csaba39m            1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  5   1  csaba40m            1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  6   1  gun_carrier_3_inch  1=1 2=h
  7   1  ho-ha3mgun          1=1
  8   1  ho-ha3mgun_single   1=1
  9   1  humber              1=1
 10   1  lancia1zm           1=1 2=2
 11   1  m16                 1=1
 12   1  m20                 1=1
 13   1  m2halftrack_2       1=1
 14   1  m3                  1=1
 15   1  m3_eng              1=1
 16   1  m3_eng_single       1=1
 17   1  m3_rus              1=1
 18   1  m3_rus_single       1=1
 19   1  m3_single           1=1
 20   1  m3_usa_single       1=1
 21   1  m3a1scout           1=1
 22   1  m4halftrack         1=1
 23   1  m8grayhound         1=1
 24   1  mk2daimler          1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 25   1  mk2daimler_43       1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 26   1  mk2daimler_lj       1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 27   1  np_m15a1            1=1
 28   1  np_m5               1=1
 29   1  np_sdkfz231         1=1 2=d
 30   1  np_sdkfz234_1       1=1 2=2
 31   1  np_sdkfz234_3       1=1 2=2
 32   1  np_sdkfz234_4       1=1 2=2
 33   1  np_sdkfz250_1       1=1 2=2 3=d
 34   2  np_sdkfz250_10      1=1 2=2 3=d
 35   2  np_sdkfz250_7       1=1 2=2 3=d
 36   2  np_sdkfz250_9       1=1 2=2 3=d
 37   2  np_sdkfz251_1       1=1 2=2 3=d
 38   2  np_sdkfz251_10      1=1 2=2 3=d
 39   2  np_sdkfz251_16      1=1 2=2 3=d
 40   2  np_sdkfz251_17      1=1 2=2 3=d
 41   2  np_sdkfz251_1_late  1=1 2=2 3=d
 42   2  np_sdkfz251_1w      1=1 2=2 3=d
 43   2  np_sdkfz251_4       1=1 2=2 3=d
 44   2  np_sdkfz251_9       1=1 2=2 3=d
 45   2  np_sdkfz8_flak      1=1 2=w
 46   2  np_t15              1=1
 47   2  np_t19              1=1
 48   2  np_t48              1=1
 49   2  np_t48_en           1=1
 50   2  np_t48_us           1=1
 51   2  panhard_rom         1=1
 52   2  sdkfz222            1=1 2=2 3=d
 53   2  sdkfz223            1=1 2=2 3=d
 54   2  sdkfz232            1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 55   2  sdkfz234            1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 56   2  sdkfz234_1          1=1 2=2 3=d
 57   2  sdkfz234_3          1=1 2=2 3=d
 58   2  sdkfz234_4          1=1 2=2 3=d
 59   2  sdkfz234_ger2       1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 60   2  sdkfz250_1          1=1 2=2 3=d
 61   2  sdkfz250_11         1=1 2=2 3=d
 62   2  sdkfz250_1_single   1=1 2=2 3=d
```

### 180_variants_btr_02

Name: 180 Variants Half-tracks APCs 02: sdkfz251_1 .. zgkw303f
Rows 21, placed objects 83, column pitch 429.6 units (21.5 m), 17 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  sdkfz251_1              1=1 2=1p 3=2 4=2a 5=2p 6=a 7=d 8=dp 9=p
  2   1  sdkfz251_1_late         1=1 2=1p 3=2 4=2a 5=2p 6=a 7=d 8=dp 9=p
  3   1  sdkfz251_1_late_single  1=1 2=1p 3=2 4=2a 5=2p 6=a 7=d 8=dp 9=p
  4   1  sdkfz251_1_late_ss      1=1 2=1p 3=2 4=2a 5=2p 6=a 7=d 8=dp 9=p
  5   1  sdkfz251_1_single       1=1 2=1p 3=2 4=2a 5=2p 6=a 7=d 8=dp 9=p
  6   1  sdkfz251_1_stuka        1=1 2=1p 3=2 4=2a 5=2p 6=a 7=d 8=dp 9=p
  7   1  sdkfz301wanze           1=1 2=2
  8   1  sdkfz4                  1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  9   1  sdkfz7                  1=1 2=2 3=d
 10   1  sdkfz7_2                1=1 2=2 3=d
 11   1  sdkfz8                  1=1 2=2 3=d
 12   1  staghound               1=1
 13   1  staghound_e1            1=1
 14   1  staghound_mk3           1=1
 15   1  steyr_rso               1=1
 16   1  t20                     1=1 2=fin
 17   1  t20_fin                 1=1 2=fin
 18   1  universal_carrier       1=1
 19   1  universal_carrier_ptrs  1=1
 20   1  wasp                    1=1
 21   1  zgkw303f                1=2
```

### 181_variants_btr_caution_01

Name: 181 CAUTION variants Half-tracks APCs 01: m2halftrack .. m3_usa
Rows 2, placed objects 2, column pitch 439.9 units (22 m), 17 columns per line, 1 strip.

```
row  st  entity       cells
  1   1  m2halftrack  1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  m3_usa       1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 182_variants_car_01

Name: 182 Variants Cars trucks 01: 3ro .. guzzi-sa500
Rows 36, placed objects 176, column pitch 573.3 units (28.7 m), 13 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  3ro               1=1 2=2
  2   1  as423             1=1
  3   1  bedford           1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  4   1  bedford_art       1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  5   1  bedford_eng       1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  6   1  bedford_inf       1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  7   1  blitz3_6          1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  8   1  blitz3_6_ger2     1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  9   1  blitz3_6art       1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 10   1  blitz3_6art_ger2  1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 11   1  blitz3_6eng       1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 12   1  blitz3_6eng_ger2  1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 13   1  blitz3_6f         1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 14   1  blitz3_6inf       1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 15   1  blitz3_6m         1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 16   1  bm13              1=1 2=2 3=4 4=d 5=m 6=merhabi 7=wueste
 17   1  bm8-48            1=1
 18   1  botond            1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 19   1  botond2           1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 20   1  dodge             1=1 2=2 3=3 4=4 5=d 6=merhabi 7=wueste
 21   1  dodgewc55         1=1 2=2 3=3 4=4 5=d 6=merhabi 7=wueste
 22   1  fiat35            1=1 2=2
 23   1  fiat35_ai         1=1 2=2
 24   1  fiat35_art        1=1 2=2
 25   1  fiat35_bomb       1=1 2=2
 26   1  fiat35_eng        1=1 2=2
 27   1  fiataa35          1=1 2=2
 28   1  gaz67             1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 29   1  gaz67b            1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 30   1  gazaaa4m          1=camo 2=wehrmacht
 31   1  gmc_art           1=1 2=2 3=4 4=d 5=d_eng 6=merhabi 7=wueste
 32   1  gmc_cckw          1=1 2=2 3=4 4=d 5=d_eng 6=merhabi 7=wueste
 33   1  gmc_eng           1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 34   1  gmc_fuel          1=1 2=2 3=4 4=d 5=d_eng 6=merhabi 7=wueste
 35   1  gmc_inf           1=1 2=2 3=4 4=d 5=d_eng 6=merhabi 7=wueste
 36   1  guzzi-sa500       1=1
```

### 183_variants_car_02

Name: 183 Variants Cars trucks 02: hd .. zis5inf
Rows 35, placed objects 186, column pitch 374 units (18.7 m), 20 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  hd                         1=1 2=ally 3=ally2 4=ger 5=jap 6=sov
  2   1  isuzutx40                  1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  3   1  isuzutx40_aa               1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  4   1  isuzutx40_eng              1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  5   1  isuzutx40_inf              1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  6   1  isuzutx40_mort             1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  7   1  isuzutx40art               1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  8   1  kfz15                      1=1 2=2 3=d
  9   1  kfz15_gun                  1=1 2=2 3=d
 10   1  kubel                      1=1 2=2 3=3 4=4 5=d 6=merhabi 7=wueste
 11   1  kubel_mgun                 1=1 2=2 3=3 4=4 5=d 6=merhabi 7=wueste
 12   1  kubel_mgun_34              1=1 2=2 3=3 4=4 5=d 6=merhabi 7=wueste
 13   1  m72                        1=1 2=ally 3=ally2 4=ger 5=jap 6=sov
 14   1  np_bm31                    1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 15   1  np_sdkfz251_1_late_single  1=1 2=1a 3=2 4=2a 5=d 6=da
 16   1  np_sdkfz251_hun            1=1 2=1a 3=2 4=2a 5=d 6=da
 17   1  np_sdkfz8                  1=1 2=2 3=d
 18   1  np_sdkfz8_single           1=1 2=2 3=d
 19   1  np_willys50                1=1 2=2 3=d
 20   1  np_willysat                1=1 2=2 3=d
 21   1  np_willysmb                1=1 2=2 3=d
 22   1  np_willysmb_50             1=1 2=2 3=d
 23   1  np_willysmb_en             1=1 2=2 3=d
 24   1  r12                        1=1 2=ally 3=ally2 4=ger 5=jap 6=sov
 25   1  r12_34                     1=1 2=ally 3=ally2 4=ger 5=jap 6=sov
 26   1  r12_ger2                   1=1 2=ally 3=ally2 4=ger 5=jap 6=sov
 27   1  schwimmwagen               1=1 2=d
 28   1  type97                     1=1 2=ally 3=ally2 4=ger 5=jap 6=sov
 29   1  willysat                   1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 30   1  willysmb                   1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 31   1  willysmb_eng               1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 32   1  zis5                       1=1 2=2 3=4 4=d 5=m 6=merhabi 7=wueste
 33   1  zis5art                    1=1 2=2 3=4 4=d 5=m 6=merhabi 7=wueste
 34   1  zis5eng                    1=1 2=2 3=4 4=d 5=m 6=merhabi 7=wueste
 35   1  zis5inf                    1=1 2=2 3=4 4=d 5=m 6=merhabi 7=wueste
```

### 184_variants_car_caution_01

Name: 184 CAUTION variants Cars trucks 01: fiat35_inf .. gmc
Rows 2, placed objects 9, column pitch 315.3 units (15.8 m), 24 columns per line, 1 strip.

```
row  st  entity      cells
  1   1  fiat35_inf  1=1 2=2
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  gmc         1=1 2=2 3=4 4=d 5=d_eng 6=merhabi 7=wueste
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 185_variants_gun_01

Name: 185 Variants Guns 01: 155mm_mle1917 .. 44m_buzoganyveto
Rows 11, placed objects 183, column pitch 498.9 units (24.9 m), 15 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  155mm_mle1917           1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                                 11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2
                                 19=camo3 20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d
                                 27=dark_olive_green 28=desert 29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun
                                 34=hungary 35=hungary1 36=japan 37=matt_dark_olive 38=metall 39=middle_bronze_green
                                 40=olive_drab 41=olivgrun 42=panzergrau 43=pol 44=rezina 45=rkka 46=rom 47=sandbraun
                                 48=sandgrau 49=sandyellow 50=turrets 51=turrets_x 52=turrets_xx 53=usa 54=vert_olive
                                 55=ww1camo 56=winter
  2   1  15_cm_sig33             1=1 2=d
  3   1  17cm_kanone             1=1 2=d
  4   1  203b4                   1=280
  5   1  22                      1=1 2=2
  6   1  280br5                  1=280
  7   1  2cm_flak38              1=camo 2=empty 3=grey 4=win
  8   1  2cm_flak38_fix          1=camo 2=empty 3=grey 4=win
  9   1  2cm_flakvierling38      1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo
                                 11=camo1 12=camo10 13=camo11 14=camo12 15=camo13 16=camo14 17=camo15 18=camo16
                                 19=camo2 20=camo3 21=camo4 22=camo5 23=camo6 24=camo7 25=camo8 26=camo9 27=d
                                 28=dark_olive_green 29=desert 30=dunkelgelb 31=feldgrau 32=fin 33=france 34=gelbbraun
                                 35=grey 36=hungary 37=hungary1 38=japan 39=matt_dark_olive 40=metall
                                 41=middle_bronze_green 42=olive_drab 43=olivgrun 44=panzergrau 45=pol 46=rezina
                                 47=rkka 48=sandbraun 49=sandgrau 50=sandyellow 51=usa 52=vert_olive 53=ww1camo 54=win
                                 55=winter
 10   1  2cm_flakvierling38_fix  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo
                                 11=camo1 12=camo10 13=camo11 14=camo12 15=camo13 16=camo14 17=camo15 18=camo16
                                 19=camo2 20=camo3 21=camo4 22=camo5 23=camo6 24=camo7 25=camo8 26=camo9 27=d
                                 28=dark_olive_green 29=desert 30=dunkelgelb 31=feldgrau 32=fin 33=france 34=gelbbraun
                                 35=grey 36=hungary 37=hungary1 38=japan 39=matt_dark_olive 40=metall
                                 41=middle_bronze_green 42=olive_drab 43=olivgrun 44=panzergrau 45=pol 46=rezina
                                 47=rkka 48=sandbraun 49=sandgrau 50=sandyellow 51=usa 52=vert_olive 53=ww1camo 54=win
                                 55=winter
 11   1  44m_buzoganyveto        1=1
```

### 186_variants_gun_02

Name: 186 Variants Guns 02: 76mm_m1909 .. flak18a
Rows 15, placed objects 197, column pitch 361.1 units (18.1 m), 21 columns per line, 1 strip.

```
row  st  entity          cells
  1   1  76mm_m1909      1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                         11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                         20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                         29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                         37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                         43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                         51=ww1camo 52=winter
  2   1  76mm_m1909_bul  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                         11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                         20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                         29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                         37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                         43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                         51=ww1camo 52=winter
  3   1  76mm_m1909_fin  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                         11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                         20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                         29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                         37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                         43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                         51=ww1camo 52=winter
  4   1  bl45            1=1
  5   1  bl6             1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  6   1  bofors          1=1
  7   1  brixia45        1=1 2=2
  8   1  bs3             1=1
  9   1  bs3_guard       1=1
 10   1  cannone7527     1=1 2=2
 11   1  cannone9053     1=1 2=2
 12   1  d1              1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 13   1  elite_resita    1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 14   1  flak18          1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 15   1  flak18a         1=1 2=2 3=4 4=d 5=d_x 6=merhabi 7=wueste
```

### 187_variants_gun_03

Name: 187 Variants Guns 03: flak36a .. m37
Rows 27, placed objects 158, column pitch 376.7 units (18.8 m), 20 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  flak36a            1=1 2=2 3=4 4=d 5=d_x 6=merhabi 7=wueste
  2   1  flak36a_fin        1=1 2=2 3=4 4=d 5=d_x 6=merhabi 7=wueste
  3   1  flak36a_vet        1=1 2=2 3=4 4=d 5=d_x 6=merhabi 7=wueste
  4   1  flak37             1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  5   1  flak37_ger2        1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  6   1  flak38_wheeled     1=1 2=d
  7   1  flak41             1=1 2=2
  8   1  flak41_single      1=1 2=2
  9   1  flak41_single_x    1=1 2=2
 10   1  flak41_single_xx   1=1 2=2
 11   1  k61                1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 12   1  k61_fix            1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 13   1  karlthor           1=1 2=2
 14   1  lefh18             1=1 2=d
 15   1  lefh18_ger2        1=1 2=d
 16   1  longtom_155mm      1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 17   1  longtom_155mm_vet  1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 18   1  m114               1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 19   1  m114_vet           1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 20   1  m115               1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 21   1  m115_vet           1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 22   1  m1_57mm            1=d
 23   1  m2a1l              1=1
 24   1  m2a1l_vet          1=1
 25   1  m30_1938           1=1
 26   1  m30_1938_41        1=1
 27   1  m37                1=1 2=2 3=4 4=anthrazitgrau 5=black_olive 6=bo4 7=bo40 8=bo41 9=bo42 10=bo4_1 11=bo4_2
                            12=camo1 13=camo10 14=camo11 15=camo12 16=camo13 17=camo14 18=camo15 19=camo16 20=camo2
                            21=camo3 22=camo4 23=camo5 24=camo6 25=camo7 26=camo8 27=camo9 28=d 29=dark_olive_green
                            30=desert 31=dunkelgelb 32=feldgrau 33=fin 34=france 35=gelbbraun 36=hungary 37=hungary1
                            38=japan 39=matt_dark_olive 40=merhabi 41=metall 42=middle_bronze_green 43=olive_drab
                            44=olivgrun 45=panzergrau 46=pol 47=rezina 48=rkka 49=sandbraun 50=sandgrau 51=sandyellow
                            52=usa 53=vert_olive 54=wueste 55=ww1camo 56=winter
```

### 188_variants_gun_04

Name: 188 Variants Guns 04: m42 .. obice210
Rows 18, placed objects 198, column pitch 386.6 units (19.3 m), 19 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  m42              1=1 2=2 3=4 4=anthrazitgrau 5=black_olive 6=bo4 7=bo40 8=bo41 9=bo42 10=bo4_1 11=bo4_2
                          12=camo1 13=camo10 14=camo11 15=camo12 16=camo13 17=camo14 18=camo15 19=camo16 20=camo2
                          21=camo3 22=camo4 23=camo5 24=camo6 25=camo7 26=camo8 27=camo9 28=d 29=dark_olive_green
                          30=desert 31=dunkelgelb 32=feldgrau 33=fin 34=france 35=gelbbraun 36=hungary 37=hungary1
                          38=japan 39=matt_dark_olive 40=merhabi 41=metall 42=middle_bronze_green 43=olive_drab
                          44=olivgrun 45=panzergrau 46=pol 47=rezina 48=rkka 49=sandbraun 50=sandgrau 51=sandyellow
                          52=usa 53=vert_olive 54=wueste 55=ww1camo 56=winter
  2   1  m42_guard        1=1 2=2 3=4 4=anthrazitgrau 5=black_olive 6=bo4 7=bo40 8=bo41 9=bo42 10=bo4_1 11=bo4_2
                          12=camo1 13=camo10 14=camo11 15=camo12 16=camo13 17=camo14 18=camo15 19=camo16 20=camo2
                          21=camo3 22=camo4 23=camo5 24=camo6 25=camo7 26=camo8 27=camo9 28=d 29=dark_olive_green
                          30=desert 31=dunkelgelb 32=feldgrau 33=fin 34=france 35=gelbbraun 36=hungary 37=hungary1
                          38=japan 39=matt_dark_olive 40=merhabi 41=metall 42=middle_bronze_green 43=olive_drab
                          44=olivgrun 45=panzergrau 46=pol 47=rezina 48=rkka 49=sandbraun 50=sandgrau 51=sandyellow
                          52=usa 53=vert_olive 54=wueste 55=ww1camo 56=winter
  3   1  m43              1=1 2=2 3=4 4=anthrazitgrau 5=black_olive 6=bo4 7=bo40 8=bo41 9=bo42 10=bo4_1 11=bo4_2
                          12=camo1 13=camo10 14=camo11 15=camo12 16=camo13 17=camo14 18=camo15 19=camo16 20=camo2
                          21=camo3 22=camo4 23=camo5 24=camo6 25=camo7 26=camo8 27=camo9 28=d 29=dark_olive_green
                          30=desert 31=dunkelgelb 32=feldgrau 33=fin 34=france 35=gelbbraun 36=hungary 37=hungary1
                          38=japan 39=matt_dark_olive 40=merhabi 41=metall 42=middle_bronze_green 43=olive_drab
                          44=olivgrun 45=panzergrau 46=pol 47=rezina 48=rkka 49=sandbraun 50=sandgrau 51=sandyellow
                          52=usa 53=vert_olive 54=wueste 55=ww1camo 56=winter
  4   1  m5               1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  5   1  m8_howitzer      1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  6   1  maxson           1=1
  7   1  maxson_fix       1=1
  8   1  morser18         1=1 2=d
  9   1  nebelwerfer41    1=1 2=d
 10   1  nebelwerfer41_2  1=1 2=d
 11   1  np_52k           1=1
 12   1  np_52k_43        1=1
 13   1  np_52k_43_guard  1=1
 14   1  np_m5cannon      1=1
 15   1  np_m5cannon_43   1=1
 16   1  np_pak40         1=1 2=d
 17   1  obice14940       1=1 2=d
 18   1  obice210         1=1
```

### 189_variants_gun_05

Name: 189 Variants Guns 05: oerlikon .. zis3_guard
Rows 31, placed objects 100, column pitch 350 units (17.5 m), 22 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  oerlikon          1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  2   1  oerlikon_fix      1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  3   1  pak36             1=1
  4   1  pak36_41          1=1
  5   1  pak36_ger2        1=1
  6   1  pak38             1=1 2=d
  7   1  pak38_elite       1=1 2=d
  8   1  pak38_ger2        1=1 2=d
  9   1  pak40             1=1 2=d
 10   1  pak40_ger2        1=1 2=d
 11   1  pak43             1=1
 12   1  pak43_vet         1=1
 13   1  pdr25             1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 14   1  pdr25_vet         1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 15   1  qf6               1=d
 16   1  qf6_42            1=d
 17   1  qf6_43            1=d
 18   1  raketenwerfer     1=1
 19   1  resita            1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 20   1  swg41             1=1 2=2 3=d
 21   1  t90_75m           1=1 2=2
 22   1  t91_105m          1=1 2=2
 23   1  type4_75mm        1=1
 24   1  type4_75mm_elite  1=1
 25   1  vickers           1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 26   1  zis2              1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 27   1  zis2_guard        1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 28   1  zis3              1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 29   1  zis3_41           1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 30   1  zis3_42           1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 31   1  zis3_guard        1=1 2=2 3=4 4=d 5=merhabi 6=wueste
```

### 190_variants_mortar_01

Name: 190 Variants Mortars 01: 4_2_inch_mk_ii .. sgrw_34
Rows 9, placed objects 162, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  4_2_inch_mk_ii   1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                          11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                          20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                          29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=h 35=hungary 36=hungary1 37=japan
                          38=matt_dark_olive 39=metall 40=middle_bronze_green 41=olive_drab 42=olivgrun 43=panzergrau
                          44=pol 45=rezina 46=rkka 47=sandbraun 48=sandgrau 49=sandyellow 50=usa 51=vert_olive
                          52=ww1camo 53=winter
  2   1  60mm_brandt_usa  1=1 2=camo 3=d 4=desert 5=desert1 6=fin 7=fr 8=ger 9=h 10=hun 11=it 12=jap 13=panzergrau
                          14=pol 15=rom 16=rus 17=rus1 18=us
  3   1  81mm_brandt_usa  1=1 2=camo 3=d 4=desert 5=desert1 6=fin 7=fr 8=ger 9=h 10=hun 11=it 12=jap 13=panzergrau
                          14=pol 15=rom 16=rus 17=rus1 18=us
  4   1  bm_37            1=1 2=3 3=camo 4=h 5=wehrmacht
  5   1  bm_37_guard      1=1 2=3 3=camo 4=h 5=wehrmacht
  6   1  ml_3_inch_mk_ii  1=1 2=2 3=3 4=olive 5=olive_drab
  7   1  pm_38            1=rom 2=sgrw42 3=sgrw42_1943
  8   1  pm_38_vet        1=rom 2=sgrw42 3=sgrw42_1943
  9   1  sgrw_34          1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                          11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                          20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                          29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                          37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                          43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                          51=ww1camo 52=winter
```

### 191_variants_mortar_02

Name: 191 Variants Mortars 02: sgrw_34_vet .. sgrw_42_vet
Rows 3, placed objects 58, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity       cells
  1   1  sgrw_34_vet  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1 11=camo10
                      12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3 20=camo4 21=camo5
                      22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert 29=dunkelgelb 30=feldgrau
                      31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan 37=matt_dark_olive 38=metall
                      39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau 43=pol 44=rezina 45=rkka
                      46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive 51=ww1camo 52=winter
  2   1  sgrw_42      1=rom 2=sgrw42 3=sgrw42_1943
  3   1  sgrw_42_vet  1=rom 2=sgrw42 3=sgrw42_1943
```

### 192_variants_mg_01

Name: 192 Variants MGs 01: 303_bren_tripod .. 303_vickers_mkiv
Rows 3, placed objects 156, column pitch 208.9 units (10.4 m), 36 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  303_bren_tripod   1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                           11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                           20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                           29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                           37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                           43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                           51=ww1camo 52=winter
  2   1  303_vickers_mki   1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                           11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                           20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                           29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                           37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                           43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                           51=ww1camo 52=winter
  3   1  303_vickers_mkiv  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                           11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                           20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                           29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                           37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                           43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                           51=ww1camo 52=winter
```

### 193_variants_mg_02

Name: 193 Variants MGs 02: 30_browning_m1919a4 .. browning_30cal
Rows 4, placed objects 159, column pitch 320 units (16 m), 24 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  30_browning_m1919a4  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                              11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                              20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                              29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                              37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun
                              42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa
                              50=vert_olive 51=ww1camo 52=winter
  2   1  50_browning_m2hb     1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                              11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                              20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                              29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                              37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun
                              42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa
                              50=vert_olive 51=ww1camo 52=winter
  3   1  besa_stan            1=1 2=3 3=brit
  4   1  browning_30cal       1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                              11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                              20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                              29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                              37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun
                              42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa
                              50=vert_olive 51=ww1camo 52=winter
```

### 194_variants_mg_03

Name: 194 Variants MGs 03: browning_m2hb .. maxim_1910_30
Rows 3, placed objects 156, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  browning_m2hb    1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                          11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                          20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                          29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                          37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                          43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                          51=ww1camo 52=winter
  2   1  ds39_degtyaryov  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                          11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                          20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                          29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                          37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                          43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                          51=ww1camo 52=winter
  3   1  maxim_1910_30    1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                          11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                          20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                          29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                          37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                          43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                          51=ww1camo 52=winter
```

### 195_variants_mg_04

Name: 195 Variants MGs 04: sg43_goryunov .. type92_stan
Rows 3, placed objects 156, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  sg43_goryunov  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                        11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                        20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                        29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                        37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                        43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                        51=ww1camo 52=winter
  2   1  type1_stan     1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                        11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                        20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                        29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                        37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                        43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                        51=ww1camo 52=winter
  3   1  type92_stan    1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                        11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                        20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                        29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                        37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau
                        43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive
                        51=ww1camo 52=winter
```

### 196_variants_mg_05

Name: 196 Variants MGs 05: type92_stan_mohpa .. zb53_stan
Rows 2, placed objects 55, column pitch 320 units (16 m), 24 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  type92_stan_mohpa  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                            11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                            20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                            29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                            37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun
                            42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa
                            50=vert_olive 51=ww1camo 52=winter
  2   1  zb53_stan          1=1 2=3 3=brit
```

### 197_variants_air_01

Name: 197 Variants Aircraft 01: a6m_m21_86 .. ju-87
Rows 11, placed objects 13, column pitch 799.4 units (40 m), 9 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  a6m_m21_86         1=1 2=2
  2   1  a6m_m21_86_single  1=1 2=2
  3   1  bf109g             1=1
  4   1  bf109g_single      1=1
  5   1  bf109g_single_x    1=1
  6   1  bf109g_single_xx   1=1
  7   1  il-2               1=1
  8   1  il-2_single        1=1
  9   1  il-2_single_x      1=1
 10   1  il-2_single_xx     1=1
 11   1  ju-87              1=1
```

### 198_variants_boat_01

Name: 198 Variants Boats 01: adn_destroyer .. lci(l)
Rows 4, placed objects 5, column pitch 2195.1 units (109.8 m), 3 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  adn_destroyer    1=1
  2   1  armor_barge_cs1  1=eng
  3   1  armor_barge_cs2  1=eng
  4   1  lci(l)           1=1 2=2
```

### 199_variants_train_01

Name: 199 Variants Trains 01: cistern .. tramway
Rows 4, placed objects 8, column pitch 502.8 units (25.1 m), 15 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  cistern       1=1 2=2
  2   1  platform      1=1
  3   1  platform_can  1=1 2=2 3=win
  4   1  tramway       1=1 2=2
```

### 200_variants_bldg_01

Name: 200 Variants Buildings 01: 115_corner3 .. 117a_f1c3
Rows 15, placed objects 195, column pitch 276.1 units (13.8 m), 27 columns per line, 1 strip.

```
row  st  entity       cells
  1   1  115_corner3  1=1 2=2 3=3 4=4 5=5 6=5a 7=6 8=7 9=win 10=win1 11=win3
  2   1  117_attic1   1=1 2=2 3=3 4=4 5=5 6=ruin 7=win 8=win1 9=win1a 10=win2 11=win3 12=win3a 13=win4 14=win5
                      15=win_a
  3   1  117_f1c2     1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win2 11=win4 12=win5
  4   1  117_f1c3     1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win2 11=win4 12=win5
  5   1  117_f1int2   1=1 2=2 3=dot_w
  6   1  117_f1w1     1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win2 11=win4 12=win5
  7   1  117_f1w2     1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win2 11=win4 12=win5
  8   1  117_f2c1     1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win1a 11=win2 12=win3 13=win3a 14=win4
                      15=win5 16=win_a
  9   1  117_f2c3     1=1 2=2 3=3 4=4 5=5 6=dark 7=dot_w 8=ruin 9=win 10=win1 11=win1a 12=win2 13=win3 14=win3a
                      15=win4 16=win5 17=win_a
 10   1  117_f2c4     1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win1a 11=win2 12=win3 13=win3a 14=win4
                      15=win5 16=win_a
 11   1  117_f2w1     1=1 2=2 3=3 4=4 5=5 6=dark 7=dot_w 8=ruin 9=win 10=win1 11=win1a 12=win2 13=win3 14=win3a
                      15=win4 16=win5 17=win_a
 12   1  117_f3w1     1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win1a 11=win2 12=win3 13=win3a 14=win4
                      15=win5 16=win_a
 13   1  117_f3w2     1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win1a 11=win2 12=win3 13=win3a 14=win4
                      15=win5 16=win_a
 14   1  117_roof2    1=1 2=3 3=win 4=win1 5=win1a 6=win3 7=win3a 8=win_a
 15   1  117a_f1c3    1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win2 11=win4 12=win5
```

### 201_variants_bldg_02

Name: 201 Variants Buildings 02: 117a_f1w1_shop .. 121_roof
Rows 21, placed objects 195, column pitch 273 units (13.7 m), 28 columns per line, 1 strip.

```
row  st  entity          cells
  1   1  117a_f1w1_shop  1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win2 11=win4 12=win5
  2   1  117a_f2w2       1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win2 11=win4 12=win5
  3   1  117a_f3c1       1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win1a 11=win2 12=win3 13=win3a 14=win4
                         15=win5 16=win_a
  4   1  117a_f3c2       1=1 2=2 3=3 4=4 5=5 6=dot_w 7=ruin 8=win 9=win1 10=win1a 11=win2 12=win3 13=win3a 14=win4
                         15=win5 16=win_a
  5   1  117a_roof3      1=1 2=3 3=win 4=win1 5=win1a 6=win3 7=win3a 8=win_a
  6   1  118_c1          1=1 2=2 3=3a 4=4 5=4a 6=dark 7=win 8=win1 9=win1a 10=win2
  7   1  118_c3          1=1 2=2 3=3a 4=4 5=4a 6=dark 7=win 8=win1 9=win1a 10=win2
  8   1  121_f1c2        1=1 2=2 3=3 4=4 5=dot_w 6=win 7=win1 8=win2 9=win3 10=win4
  9   1  121_f1int1      1=1 2=2 3=dot_w
 10   1  121_f1w1        1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
 11   1  121_f1w2        1=1 2=2 3=3 4=4 5=dot_w 6=win 7=win1 8=win2 9=win3 10=win4
 12   1  121_f2c1        1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
 13   1  121_f2c4        1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
 14   1  121_f2int1      1=1 2=2 3=dot_w
 15   1  121_f2w1        1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
 16   1  121_f2w2        1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
 17   1  121_f2w5        1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
 18   1  121_f2w6        1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
 19   1  121_f3w1        1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
 20   1  121_f3w2        1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
 21   1  121_roof        1=1 2=2 3=win1 4=win2
```

### 202_variants_bldg_03

Name: 202 Variants Buildings 03: add121_f1c1 .. ardenn_trench_07_mg42
Rows 18, placed objects 187, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  add121_f1c1                1=1 2=2 3=3 4=4 5=dot_w 6=win 7=win1 8=win2 9=win3 10=win4
  2   1  add121_f1c2                1=1 2=2 3=3 4=4 5=dot_w 6=win1 7=win2 8=win3 9=win4
  3   1  af_houseruin_01            1=1 2=2 3=3 4=8 5=poor
  4   1  air_force_kaserne_oven     1=1 2=2 3=win2
  5   1  alg_tent_1m                1=1 2=2 3=3 4=4 5=win
  6   1  alg_tent_2m                1=1 2=2 3=3 4=4 5=win
  7   1  antena                     1=win1
  8   1  antena1                    1=win1
  9   1  ardenn_trench_01           1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 10   1  ardenn_trench_02           1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 11   1  ardenn_trench_03           1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 12   1  ardenn_trench_04           1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 13   1  ardenn_trench_05           1=1 2=2 3=3 4=afr 5=afr2 6=asphalt 7=grass 8=ground 9=ground3 10=jap 11=road
                                    12=rock 13=sand 14=sand1 15=sand2 16=snow 17=win 18=win2
 14   1  ardenn_trench_06_browning  1=1 2=2 3=3 4=afr 5=afr2 6=asphalt 7=grass 8=ground 9=ground3 10=jap 11=road
                                    12=rock 13=sand 14=sand1 15=sand2 16=snow 17=win 18=win2
 15   1  ardenn_trench_06_mg42      1=1 2=2 3=3 4=afr 5=afr2 6=asphalt 7=grass 8=ground 9=ground3 10=jap 11=road
                                    12=rock 13=sand 14=sand1 15=sand2 16=snow 17=win 18=win2
 16   1  ardenn_trench_06_type1     1=1 2=2 3=3 4=afr 5=afr2 6=asphalt 7=grass 8=ground 9=ground3 10=jap 11=road
                                    12=rock 13=sand 14=sand1 15=sand2 16=snow 17=win 18=win2
 17   1  ardenn_trench_07_browning  1=1 2=2 3=3 4=afr 5=afr2 6=asphalt 7=grass 8=ground 9=ground3 10=jap 11=road
                                    12=rock 13=sand 14=sand1 15=sand2 16=snow 17=win 18=win2
 18   1  ardenn_trench_07_mg42      1=1 2=2 3=3 4=afr 5=afr2 6=asphalt 7=grass 8=ground 9=ground3 10=jap 11=road
                                    12=rock 13=sand 14=sand1 15=sand2 16=snow 17=win 18=win2
```

### 203_variants_bldg_04

Name: 203 Variants Buildings 04: ardenn_trench_07_type1 .. barrel_fuel
Rows 24, placed objects 174, column pitch 418.5 units (20.9 m), 18 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  ardenn_trench_07_type1     1=1 2=2 3=3 4=afr 5=afr2 6=asphalt 7=grass 8=ground 9=ground3 10=jap 11=road
                                    12=rock 13=sand 14=sand1 15=sand2 16=snow 17=win 18=win2
  2   1  ardenn_trench_baza_2_ger   1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  3   1  ardenn_trench_baza_2_jap   1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  4   1  ardenn_trench_baza_2_usa   1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  5   1  ardenn_trench_baza_3_ger   1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  6   1  ardenn_trench_baza_3_jap   1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  7   1  ardenn_trench_baza_3_usa   1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  8   1  ardenn_trench_baza_4       1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  9   1  ardenn_trench_baza_5       1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 10   1  ardenn_trench_baza_6       1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 11   1  ardenn_trench_baza_7       1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 12   1  ardenn_trench_baza_bun_01  1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 13   1  ardenn_trench_baza_ger     1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 14   1  ardenn_trench_baza_jap     1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 15   1  ardenn_trench_baza_tent    1=med 2=med_win 3=win
 16   1  ardenn_trench_baza_usa     1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 17   1  ba64-dead                  1=1 2=2
 18   1  bags1                      1=win
 19   1  bags2                      1=win
 20   1  bags_big                   1=win
 21   1  bags_big2                  1=win
 22   1  balka                      1=1 2=1bare 3=2 4=2bare 5=bare
 23   1  barn_annex_facade          1=win
 24   1  barrel_fuel                1=win
```

### 204_variants_bldg_05

Name: 204 Variants Buildings 05: barrel_small .. build_agl-02
Rows 24, placed objects 123, column pitch 582.5 units (29.1 m), 13 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  barrel_small        1=1
  2   1  barrels_trash       1=1 2=2 3=d 4=merhabi 5=smooth 6=wueste 7=win 8=win2
  3   1  beam                1=1 2=win
  4   1  beam1               1=1 2=win
  5   1  beam_big            1=1 2=win
  6   1  bell_tower1         1=5 2=win
  7   1  boat1               1=win
  8   1  bomb_cart           1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  9   1  bower1              1=1 2=win
 10   1  bower1_roof         1=1 2=3 3=win 4=win1 5=win1a 6=win3 7=win3a 8=win_a
 11   1  box_sentry          1=win1
 12   1  brb_broken01        1=1 2=grey
 13   1  bridge_arc2         1=1
 14   1  bridge_arc2_post    1=1
 15   1  bridge_arc_basis_l  1=1 2=win1
 16   1  bridge_arc_basis_r  1=1 2=win1
 17   1  bridge_arc_bay      1=1 2=win1
 18   1  bridge_middle       1=bare
 19   1  bridge_small        1=1 2=1bare 3=2 4=2bare 5=bare
 20   1  bridge_wood         1=1 2=win 3=win1
 21   1  build_2st_1         1=1 2=2 3=3 4=3a 5=4 6=win 7=win1 8=win1a 9=win2
 22   1  build_2st_2         1=1 2=2 3=3 4=3a 5=4 6=win 7=win1 8=win1a 9=win2
 23   1  build_agl-01        1=1 2=1b 3=1d 4=1e 5=2 6=2a 7=3 8=3a 9=5 10=5a 11=5a1 12=5a2 13=5b 14=6 15=6a 16=7 17=8
                             18=9 19=a 20=b 21=blue_floor 22=gr_floor 23=green_floor 24=win 25=winb
 24   1  build_agl-02        1=1 2=1_x 3=1b 4=1d 5=1e 6=2 7=2a 8=3 9=3a 10=5 11=5a 12=5a1 13=5a2 14=5b 15=6 16=6a 17=7
                             18=8 19=9 20=a 21=b 22=blue_floor 23=gr_floor 24=green_floor 25=win 26=winb
```

### 205_variants_bldg_06

Name: 205 Variants Buildings 06: build_agl-03 .. car-dead1
Rows 23, placed objects 165, column pitch 434.3 units (21.7 m), 17 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  build_agl-03          1=1 2=1b 3=1d 4=1e 5=2 6=2a 7=3 8=3a 9=5 10=5a 11=5a1 12=5a2 13=5b 14=6 15=6a 16=7 17=8
                               18=9 19=a 20=b 21=blue_floor 22=gr_floor 23=green_floor 24=win 25=winb
  2   1  build_agl-04          1=1 2=1b 3=1d 4=1e 5=2 6=2a 7=3 8=3a 9=5 10=5a 11=5a1 12=5a2 13=5b 14=6 15=6a 16=7 17=8
                               18=9 19=a 20=b 21=blue_floor 22=gr_floor 23=green_floor 24=win 25=winb
  3   1  build_agl1-01         1=blue_floor 2=gr_floor 3=green_floor 4=win
  4   1  build_agl1-02         1=blue_floor 2=gr_floor 3=green_floor
  5   1  build_agl1-03         1=blue_floor 2=gr_floor 3=green_floor 4=win
  6   1  build_agl1-04         1=blue_floor 2=gr_floor 3=green_floor 4=win
  7   1  bunker_01_b           1=1 2=afr2 3=camo 4=grass 5=sum 6=win
  8   1  bunker_01_cannon      1=1 2=afr2 3=camo 4=grass 5=sum 6=win
  9   1  bunker_01_door_01     1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 10   1  bunker_01_door_02     1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 11   1  bunker_01_door_03     1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 12   1  bunker_01_door_04     1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 13   1  bunker_01_m           1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 14   1  bunker_01_s           1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 15   1  bunker_tunn_pol       1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 16   1  bunker_tunn_roof      1=1 2=afr 3=afr2 4=camo 5=gamma_reich 6=grass 7=sum 8=sum_ext 9=win 10=win2 11=win3
                               12=win_exter
 17   1  bunker_tunn_roof_big  1=1 2=afr 3=afr2 4=camo 5=gamma_reich 6=grass 7=sum 8=sum_ext 9=win 10=win2 11=win3
                               12=win_exter
 18   1  bunker_win_01         1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 19   1  bunker_win_02         1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 20   1  bush_rose             1=white 2=yellow
 21   1  camo_tent_trench_01   1=1 2=2 3=3
 22   1  camo_tent_trench_02   1=1 2=2 3=3
 23   1  car-dead1             1=1 2=2
```

### 206_variants_bldg_07

Name: 206 Variants Buildings 07: car-dead2 .. door_switch
Rows 28, placed objects 167, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  car-dead2            1=1 2=2
  2   1  cargo_steel          1=1
  3   1  clothes_1            1=1 2=1bare 3=2 4=2bare 5=bare
  4   1  clothes_2            1=1 2=1bare 3=2 4=2bare 5=bare
  5   1  clothes_3            1=1 2=1bare 3=2 4=2bare 5=bare
  6   1  clothes_4            1=1 2=1bare 3=2 4=2bare 5=bare
  7   1  clothes_5            1=1 2=1bare 3=2 4=2bare 5=bare
  8   1  clothes_6            1=1 2=1bare 3=2 4=2bare 5=bare
  9   1  coil1                1=rd 2=win1
 10   1  container1           1=win
 11   1  container2           1=win
 12   1  container3           1=win
 13   1  control_tower_a1     1=1 2=2 3=win 4=win1 5=win2
 14   1  control_tower_a2     1=1 2=2 3=win 4=win1 5=win2
 15   1  control_tower_lamp   1=1 2=2 3=wires 4=win 5=win1 6=win2
 16   1  control_tower_lamp2  1=1 2=2 3=wires 4=win 5=win1 6=win2
 17   1  corps1               1=1 2=1bare 3=2 4=2bare 5=afr 6=alt 7=army 8=white 9=bare
 18   1  crate                1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3 10=3a 11=win1 12=win2
 19   1  crate1               1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3 10=3a 11=win1 12=win2
 20   1  crate2               1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3 10=3a 11=win1 12=win2
 21   1  crate2_b             1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3 10=3a 11=win1 12=win2
 22   1  crate3               1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3 10=3a 11=win1 12=win2
 23   1  crate4               1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3
 24   1  crate4_b             1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3
 25   1  crate5               1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3 10=3a 11=win1 12=win2
 26   1  crate_one            1=1 2=2 3=3
 27   1  crate_one_b          1=1 2=2 3=3
 28   1  door_switch          1=1 2=win
```

### 207_variants_bldg_08

Name: 207 Variants Buildings 08: dot_element_omaha01 .. jap_bunker_roof_land_mort_open
Rows 27, placed objects 91, column pitch 921.8 units (46.1 m), 8 columns per line, 1 strip.

```
row  st  entity                           cells
  1   1  dot_element_omaha01              1=1 2=red 3=win 4=win2
  2   1  dot_element_omaha04              1=1 2=red 3=win 4=win2
  3   1  dot_element_omaha07              1=1 2=red 3=win 4=win2
  4   1  dot_element_omaha08              1=1 2=red 3=win 4=win2
  5   1  dot_sack_mg03_ruin               1=1 2=3 3=win1
  6   1  dot_sack_mg04_ruin               1=1 2=3 3=win1
  7   1  dot_sack_mg05_ruin               1=1 2=3 3=win1
  8   1  dtruck1                          1=1 2=2
  9   1  dzot                             1=1 2=1bare 3=2 4=2bare 5=3 6=4 7=5 8=autlate 9=bare
 10   1  eg_omaha2                        1=1
 11   1  eg_omaha2_vis                    1=1
 12   1  elevator5                        1=win
 13   1  factory_arc1x                    1=win
 14   1  fc_balcony_1                     1=win1
 15   1  fc_balcony_2                     1=win1
 16   1  fc_balcony_3                     1=win1
 17   1  fc_int1_1                        1=1 2=2 3=4 4=5 5=6 6=blue_floor 7=gr_floor 8=green_floor
 18   1  fc_int1_1a                       1=1 2=2 3=4 4=5 5=6 6=blue_floor 7=gr_floor 8=green_floor
 19   1  fc_int2_3                        1=2 2=blue_floor 3=dark 4=gr_floor 5=green_floor
 20   1  fc_int4_1                        1=2 2=blue_floor 3=gr_floor 4=green_floor
 21   1  fc_int4_3                        1=2 2=blue_floor 3=dark 4=gr_floor 5=green_floor
 22   1  fc_int5_2                        1=2 2=blue_floor 3=gr_floor 4=green_floor
 23   1  fc_int5_3                        1=2 2=blue_floor 3=dark 4=gr_floor 5=green_floor
 24   1  ferry                            1=win
 25   1  firewood                         1=1 2=win
 26   1  jap_bunker_roof_land_mort_close  1=afr 2=afr2 3=win
 27   1  jap_bunker_roof_land_mort_open   1=afr 2=afr2 3=win
```

### 208_variants_bldg_09

Name: 208 Variants Buildings 09: jap_roof_camo_bun_01 .. netting
Rows 29, placed objects 148, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  jap_roof_camo_bun_01  1=1 2=2 3=3
  2   1  jap_roof_camo_bun_02  1=1 2=2 3=3
  3   1  jap_roof_camo_bun_03  1=1 2=2 3=3
  4   1  kastrulya             1=1 2=1bare 3=2 4=2bare 5=bare
  5   1  kazan                 1=1 2=1bare 3=2 4=2bare 5=bare
  6   1  kitchen               1=1 2=2 3=4 4=d 5=merhabi 6=wueste
  7   1  korzina               1=1 2=1bare 3=2 4=2bare 5=bare
  8   1  korzina_1             1=1 2=1bare 3=2 4=2bare 5=bare
  9   1  korzina_1clothes      1=1 2=1bare 3=2 4=2bare 5=bare
 10   1  korzina_1fish         1=1 2=1bare 3=2 4=2bare 5=bare
 11   1  korzina_1rice         1=1 2=1bare 3=2 4=2bare 5=bare
 12   1  korzina_2             1=1 2=1bare 3=2 4=2bare 5=bare
 13   1  korzina_2clothes      1=1 2=1bare 3=2 4=2bare 5=bare
 14   1  korzina_2fish         1=1 2=1bare 3=2 4=2bare 5=bare
 15   1  korzina_2rice         1=1 2=1bare 3=2 4=2bare 5=bare
 16   1  korzina_3             1=1 2=1bare 3=2 4=2bare 5=bare
 17   1  korzina_3clothes      1=1 2=1bare 3=2 4=2bare 5=bare
 18   1  korzina_3fish         1=1 2=1bare 3=2 4=2bare 5=bare
 19   1  korzina_3rice         1=1 2=1bare 3=2 4=2bare 5=bare
 20   1  koyka                 1=bare
 21   1  kuvshin_1             1=1 2=1bare 3=2 4=2bare 5=bare
 22   1  kuvshin_2             1=1 2=1bare 3=2 4=2bare 5=bare
 23   1  m20-dead              1=1 2=d
 24   1  m4a3vc-dead           1=1
 25   1  mts-fuel              1=1
 26   1  naves_1               1=1 2=1bare 3=2 4=2bare 5=bare
 27   1  naves_2               1=1 2=1bare 3=2 4=2bare 5=bare
 28   1  net                   1=win
 29   1  netting               1=1 2=1_x 3=color 4=desert 5=hdheavyeurope 6=hdheavyeuropeless 7=hdheavyeuropelessbush
                               8=hdheavyeuropelessbush1 9=hdpalm 10=hdpalm2 11=liac 12=mountainash 13=new_alder
                               14=new_birch 15=oak 16=orchad2 17=palm 18=palm2 19=palm3 20=palm4 21=poplar 22=tree1
                               23=tree2 24=tree3 25=tree4 26=tree44 27=woodeasterwestern 28=woodeasterwestern2
                               29=woodeasterwestern3 30=woodeasterwestern4 31=win 32=win1
```

### 209_variants_bldg_10

Name: 209 Variants Buildings 10: netting1 .. stelaj_3
Rows 26, placed objects 122, column pitch 496.8 units (24.8 m), 15 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  netting1                1=1 2=1_x 3=color 4=desert 5=hdheavyeurope 6=hdheavyeuropeless
                                 7=hdheavyeuropelessbush 8=hdheavyeuropelessbush1 9=hdpalm 10=hdpalm2 11=liac
                                 12=mountainash 13=new_alder 14=new_birch 15=oak 16=orchad2 17=palm 18=palm2 19=palm3
                                 20=palm4 21=poplar 22=tree1 23=tree2 24=tree3 25=tree4 26=tree44 27=woodeasterwestern
                                 28=woodeasterwestern2 29=woodeasterwestern3 30=woodeasterwestern4 31=win 32=win1
  2   1  new_boat                1=win
  3   1  new_boat2               1=win
  4   1  new_boat3               1=win
  5   1  ochag                   1=1 2=1bare 3=2 4=2bare 5=bare
  6   1  ochag_fire              1=1 2=1bare 3=2 4=2bare 5=bare
  7   1  palatka_radio_tent      1=w
  8   1  palatka_small           1=w2 2=w
  9   1  plate1                  1=1
 10   1  plate2                  1=1
 11   1  post_small              1=win1
 12   1  rail_ring               1=1
 13   1  railroad5bridge_broken  1=1 2=win 3=win1
 14   1  risovibivalka           1=1 2=1bare 3=2 4=2bare 5=bare
 15   1  roof_bun_1              1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 16   1  roof_bun_2              1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 17   1  roof_bun_3              1=1 2=2 3=3 4=afr 5=afr2 6=gamma_reich 7=jap 8=sum_ext 9=win 10=win2 11=win3
                                 12=win_exter
 18   1  roof_bun_small_1        1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 19   1  sack_1                  1=1 2=3 3=win1
 20   1  sack_3                  1=1 2=3 3=win1
 21   1  sdkfz223-dead           1=1 2=2
 22   1  ship_part2              1=1 2=2
 23   1  stack                   1=bgray
 24   1  stelaj_1                1=1 2=1bare 3=2 4=2bare 5=bare
 25   1  stelaj_2                1=1 2=1bare 3=2 4=2bare 5=bare
 26   1  stelaj_3                1=1 2=1bare 3=2 4=2bare 5=bare
```

### 210_variants_bldg_11

Name: 210 Variants Buildings 11: store .. trench_box_roof_01
Rows 36, placed objects 135, column pitch 380 units (19 m), 20 columns per line, 2 strips.

```
row  st  entity               cells
  1   1  store                1=1 2=2 3=4 4=5 5=6 6=sov1 7=win 8=win1 9=win2
  2   1  stronghold_tower002  1=1
  3   1  stronghold_tower003  1=1
  4   1  stronghold_tower004  1=1
  5   1  stuff                1=ru 2=win1
  6   1  stuff2               1=ru 2=win1
  7   1  sv_f1c2_b            1=1 2=8 3=win
  8   1  sv_f2c1_b            1=1 2=8 3=win
  9   1  sv_f2c2_b2           1=1 2=8 3=win
 10   1  sv_f2c3_b            1=1 2=8 3=win
 11   1  sv_f2w1_b            1=1 2=8 3=win
 12   1  sv_f2w2_b            1=1 2=8 3=win
 13   1  t34_2-dead           1=1
 14   1  table_1              1=1 2=1bare 3=2 4=2bare 5=bare
 15   1  table_2              1=1 2=1bare 3=2 4=2bare 5=bare
 16   1  table_3              1=1 2=1bare 3=2 4=2bare 5=bare
 17   1  table_4              1=1 2=1bare 3=2 4=2bare 5=bare
 18   1  taburet_1            1=1 2=1bare 3=2 4=2bare 5=bare
 19   1  taburet_2            1=1 2=1bare 3=2 4=2bare 5=bare
 20   1  telega_gals01        1=fish 2=tent
 21   1  telephon2            1=1
 22   1  tent                 1=w2 2=w3 3=w 4=win 5=win1 6=win2
 23   1  tent-01              1=1 2=1_x 3=3
 24   1  tent_fuel_take_off   1=win
 25   1  tower_metal3         1=1
 26   1  trailer              1=1 2=2 3=3 4=4 5=d 6=merhabi 7=wueste
 27   1  tramway_b            1=1 2=2
 28   1  transformer          1=win1
 29   1  transformer2         1=win
 30   2  trap                 1=1 2=2 3=3 4=4 5=5
 31   2  trap_spikeless       1=1 2=2 3=3 4=4 5=5
 32   2  trench_box_01        1=afr 2=afr2 3=gamma_reich 4=sum_ext 5=win 6=win2 7=win3 8=win_exter
 33   2  trench_box_02        1=afr 2=afr2 3=gamma_reich 4=sum_ext 5=win 6=win2 7=win3 8=win_exter
 34   2  trench_box_03        1=afr 2=afr2 3=gamma_reich 4=sum_ext 5=win 6=win2 7=win3 8=win_exter
 35   2  trench_box_04        1=afr 2=afr2 3=gamma_reich 4=sum_ext 5=win 6=win2 7=win3 8=win_exter
 36   2  trench_box_roof_01   1=afr 2=afr2 3=win
```

### 211_variants_bldg_12

Name: 211 Variants Buildings 12: trench_bun_1 .. yama
Rows 22, placed objects 98, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  trench_bun_1       1=1 2=2 3=3 4=afr 5=afr2 6=gamma_reich 7=jap 8=sum_ext 9=win 10=win2 11=win3 12=win_exter
  2   1  trench_bun_2       1=1 2=2 3=3 4=afr 5=afr2 6=gamma_reich 7=jap 8=sum_ext 9=win 10=win2 11=win3 12=win_exter
  3   1  trench_bun_2_ugol  1=1 2=2 3=3 4=afr 5=afr2 6=gamma_reich 7=jap 8=sum_ext 9=win 10=win2 11=win3 12=win_exter
  4   1  trench_bun_3       1=1 2=2 3=3 4=afr 5=afr2 6=gamma_reich 7=jap 8=sum_ext 9=win 10=win2 11=win3 12=win_exter
  5   1  trench_bun_4       1=1 2=2 3=3 4=afr 5=afr2 6=gamma_reich 7=jap 8=sum_ext 9=win 10=win2 11=win3 12=win_exter
  6   1  trench_bun_mgun    1=1 2=2 3=3 4=afr 5=afr2 6=gamma_reich 7=jap 8=sum_ext 9=win 10=win2 11=win3 12=win_exter
  7   1  tube01             1=1
  8   1  tube01_a           1=1
  9   1  tube02             1=win
 10   1  tube03             1=win
 11   1  tube05             1=win
 12   1  tube05_a           1=win
 13   1  tube06             1=win
 14   1  tube_broken1       1=1
 15   1  tube_place         1=win
 16   1  u_boat_trap_1      1=1 2=2
 17   1  ukazatel           1=bare
 18   1  ukazatel_lageria   1=bare
 19   1  watch_tower_1      1=win1
 20   1  watch_tower_2      1=win1
 21   1  wheel              1=1 2=2 3=4 4=d 5=merhabi 6=wueste
 22   1  yama               1=1 2=2 3=3 4=4 5=5
```

### 212_variants_fence_01

Name: 212 Variants Fences walls 01: ardenn_trench_baza_wall_01 .. ardenn_trench_baza_wall_roof_10
Rows 25, placed objects 198, column pitch 434.1 units (21.7 m), 17 columns per line, 1 strip.

```
row  st  entity                           cells
  1   1  ardenn_trench_baza_wall_01       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  2   1  ardenn_trench_baza_wall_02       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  3   1  ardenn_trench_baza_wall_03       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  4   1  ardenn_trench_baza_wall_03t      1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  5   1  ardenn_trench_baza_wall_04       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  6   1  ardenn_trench_baza_wall_05       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  7   1  ardenn_trench_baza_wall_06       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  8   1  ardenn_trench_baza_wall_07       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  9   1  ardenn_trench_baza_wall_07t      1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 10   1  ardenn_trench_baza_wall_08       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 11   1  ardenn_trench_baza_wall_09       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 12   1  ardenn_trench_baza_wall_09t      1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 13   1  ardenn_trench_baza_wall_10       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 14   1  ardenn_trench_baza_wall_11       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 15   1  ardenn_trench_baza_wall_12       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 16   1  ardenn_trench_baza_wall_13       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 17   1  ardenn_trench_baza_wall_14       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 18   1  ardenn_trench_baza_wall_15       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 19   1  ardenn_trench_baza_wall_16       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 20   1  ardenn_trench_baza_wall_17       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 21   1  ardenn_trench_baza_wall_18       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 22   1  ardenn_trench_baza_wall_19       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 23   1  ardenn_trench_baza_wall_20       1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 24   1  ardenn_trench_baza_wall_roof     1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
 25   1  ardenn_trench_baza_wall_roof_10  1=1 2=afr2 3=camo 4=grass 5=sum 6=win
```

### 213_variants_fence_02

Name: 213 Variants Fences walls 02: ardenn_trench_baza_wall_roof_11 .. fence2000_3a_cr
Rows 29, placed objects 175, column pitch 332.1 units (16.6 m), 23 columns per line, 1 strip.

```
row  st  entity                             cells
  1   1  ardenn_trench_baza_wall_roof_11    1=1 2=afr2 3=camo 4=grass 5=sum 6=win
  2   1  ardenn_trench_baza_wall_roof_2     1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  3   1  ardenn_trench_baza_wall_roof_3     1=1 2=2 3=3 4=afr 5=afr2 6=asphalt 7=grass 8=ground 9=ground3 10=jap
                                            11=road 12=rock 13=sand 14=sand1 15=sand2 16=snow 17=win 18=win2
  4   1  ardenn_trench_baza_wall_roof_4     1=1 2=2 3=3 4=afr 5=afr2 6=asphalt 7=grass 8=ground 9=ground3 10=jap
                                            11=road 12=rock 13=sand 14=sand1 15=sand2 16=snow 17=win 18=win2
  5   1  ardenn_trench_baza_wall_roof_5     1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  6   1  ardenn_trench_baza_wall_roof_6     1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  7   1  ardenn_trench_baza_wall_roof_7     1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  8   1  ardenn_trench_baza_wall_roof_8     1=1 2=2 3=3 4=afr 5=afr2 6=jap 7=win 8=win2
  9   1  ardenn_trench_baza_wall_roof_9     1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 10   1  ardenn_trench_baza_wall_roof_tent  1=1 2=afr 3=afr2 4=ger_1 5=ger_2 6=ger_win 7=usa_win
 11   1  backwall_stairs6_secret            1=1 2=2
 12   1  barbed_wire                        1=h
 13   1  barricade2_a                       1=smooth 2=win 3=win2
 14   1  barricade_beam_03                  1=1 2=2 3=win
 15   1  barricade_beam_03_camo             1=1 2=2 3=3
 16   1  barricade_cobl1_c3                 1=1 2=red 3=smooth
 17   1  bunker_01_wall_caz                 1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 18   1  bunker_01_wall_caz_b               1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 19   1  bunker_tunn_wall                   1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 20   1  bunker_tunn_wall_02                1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 21   1  bunker_tunn_wall_03                1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 22   1  bunker_tunn_wall_04                1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 23   1  bunker_tunn_wall_a                 1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 24   1  bunker_tunn_wall_b                 1=1 2=afr2 3=camo 4=grass 5=sum 6=win
 25   1  dot_sandbags                       1=w
 26   1  fence2000_3                        1=1 2=red 3=win1 4=win_red
 27   1  fence2000_3_cr                     1=1 2=red 3=win1 4=win_red
 28   1  fence2000_3a                       1=1 2=red 3=win1 4=win_red
 29   1  fence2000_3a_cr                    1=1 2=red 3=win1 4=win_red
```

### 214_variants_fence_03

Name: 214 Variants Fences walls 03: fence2000_4 .. football_cross-bar
Rows 35, placed objects 154, column pitch 380 units (19 m), 20 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  fence2000_4           1=1 2=win1
  2   1  fence2000_4_cr        1=1 2=win1
  3   1  fence2000_5           1=1 2=red 3=win1 4=win_red
  4   1  fence2000_col1        1=1 2=red 3=win1 4=win_red
  5   1  fence2000_col2        1=1 2=red 3=win1 4=win_red
  6   1  fence2000_col2_cr     1=1 2=red 3=win1 4=win_red
  7   1  fence2000_col3        1=1 2=win1
  8   1  fence2000_col3_cr     1=1 2=win1
  9   1  fence2000_col4        1=1 2=win1
 10   1  fence2000_col4_cr     1=1 2=win1
 11   1  fence_concrete_wires  1=no_tablet
 12   1  fence_ground_r1       1=win
 13   1  fence_ground_r2       1=win
 14   1  fence_ground_r3       1=win
 15   1  fence_ground_r4       1=win
 16   1  fence_ground_r5       1=win
 17   1  fence_n1b5_af         1=1
 18   1  fence_n1b_af          1=1
 19   1  fence_wall            1=1 2=2 3=win1
 20   1  fence_wall_cr1        1=win1
 21   1  fence_wall_kol_cr1    1=win1
 22   1  fence_wood_r1         1=1 2=10 3=11 4=2 5=3 6=4 7=5 8=6 9=7 10=8 11=9 12=win
 23   1  fence_wood_r10        1=win
 24   1  fence_wood_r11        1=win
 25   1  fence_wood_r2         1=1 2=10 3=11 4=2 5=3 6=4 7=5 8=6 9=7 10=8 11=9 12=win
 26   1  fence_wood_r3         1=1 2=10 3=11 4=2 5=3 6=4 7=5 8=6 9=7 10=8 11=9 12=win
 27   1  fence_wood_r4         1=1 2=10 3=11 4=2 5=3 6=4 7=5 8=6 9=7 10=8 11=9 12=win
 28   1  fence_wood_r5         1=win
 29   1  fence_wood_r6         1=1 2=10 3=11 4=2 5=3 6=4 7=5 8=6 9=7 10=8 11=9 12=win
 30   1  fence_wood_r7         1=1 2=10 3=11 4=2 5=3 6=4 7=5 8=6 9=7 10=8 11=9 12=win
 31   1  fence_wood_r7_door    1=1 2=10 3=11 4=2 5=3 6=4 7=5 8=6 9=7 10=8 11=9 12=win
 32   1  fence_wood_r8         1=1 2=10 3=11 4=2 5=3 6=4 7=5 8=6 9=7 10=8 11=9 12=win
 33   1  fence_wood_r9         1=1 2=10 3=11 4=2 5=3 6=4 7=5 8=6 9=7 10=8 11=9 12=win
 34   1  fence_woodr6          1=win
 35   1  football_cross-bar    1=1
```

### 215_variants_fence_04

Name: 215 Variants Fences walls 04: ironfence1n .. wood_left_br
Rows 26, placed objects 55, column pitch 454.5 units (22.7 m), 16 columns per line, 1 strip.

```
row  st  entity                   cells
  1   1  ironfence1n              1=1
  2   1  ironfence2n              1=1
  3   1  ironfence3n              1=1
  4   1  ironfence_4m             1=1
  5   1  ironfence_4n             1=1
  6   1  ironfence_4p             1=1
  7   1  ironfence_n              1=1
  8   1  picket_fence_gate        1=1 2=win
  9   1  rail_gate                1=1
 10   1  river-wall_discharge     1=1 2=2 3=3 4=4
 11   1  rockwall3                1=win1 2=win2
 12   1  rockwall4                1=win1 2=win2
 13   1  rockwall5                1=win1 2=win2
 14   1  sandbag                  1=1 2=2 3=win
 15   1  sandbag2                 1=1 2=2 3=win
 16   1  sandbag2_round           1=1 2=2 3=win
 17   1  sandbag3                 1=1 2=2 3=win
 18   1  sandbag_woodbeam1        1=1 2=2 3=win
 19   1  sandbag_woodbeam1_round  1=1 2=2 3=win
 20   1  town_wall_cr2            1=1 2=2
 21   1  town_wall_cr3            1=1 2=2
 22   1  tr_wire                  1=win
 23   1  wall-2level_1            1=1 2=1win 3=2 4=win
 24   1  wall-2level_3            1=1 2=2 3=win
 25   1  wire                     1=2 2=win
 26   1  wood_left_br             1=jap 2=jap1 3=win
```

### 216_variants_flora_01

Name: 216 Variants Flora 01: acacia_tree .. delphinium
Rows 21, placed objects 148, column pitch 410 units (20.5 m), 18 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  acacia_tree       1=aut 2=autlate 3=bare 4=win 5=win1 6=win2
  2   1  acacia_tree_1     1=aut 2=aut1 3=autlate 4=bare 5=spring 6=spring1
  3   1  ash_tree_bush1    1=1 2=color 3=color1 4=color2 5=aut 6=autlate 7=autlate1 8=bare 9=bare1 10=barewin
                           11=barewin3 12=win2
  4   1  bur_01            1=winter 2=winter1
  5   1  bur_02            1=winter 2=winter1
  6   1  bur_03            1=winter 2=winter1
  7   1  bush10b           1=1 2=aut1 3=autlate 4=autlate1 5=bare 6=win 7=win1 8=win3
  8   1  bush_nor_01       1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
  9   1  bush_nor_02       1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
 10   1  bush_nor_03       1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
 11   1  bush_nor_04       1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
 12   1  bush_nor_05       1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
 13   1  bush_nor_06       1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
 14   1  bush_nor_06_a     1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
 15   1  bush_nor_06_bank  1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
 16   1  bush_nor_07       1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
 17   1  bush_nor_07_a     1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
 18   1  bush_nor_07_bank  1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2 9=winter 10=winter1
 19   1  cane2             1=1 2=2 3=4 4=aut 5=aut1 6=autlate 7=bare 8=win1 9=win3
 20   1  cane3             1=11a 2=aut 3=autlate 4=bare 5=win 6=win2
 21   1  delphinium        1=1 2=2 3=3 4=autlate 5=bare
```

### 217_variants_flora_02

Name: 217 Variants Flora 02: desert_tree .. mangra_new_03
Rows 19, placed objects 133, column pitch 410 units (20.5 m), 18 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  desert_tree          1=1 2=2 3=3 4=4 5=aut 6=autlate 7=bare
  2   1  fern_bush            1=aut 2=autlate 3=bare
  3   1  grass3               1=2 2=3 3=5 4=8 5=broken 6=nov 7=nov1 8=aut 9=autlate 10=bare 11=win 12=win1 13=win2
  4   1  grass3a              1=2 2=3 3=5 4=8 5=broken 6=nov 7=nov1 8=aut 9=autlate 10=bare 11=win 12=win1 13=win2
  5   1  grass_nor_01         1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
  6   1  grass_nor_02         1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
  7   1  grass_nor_03         1=2 2=3 3=4 4=5 5=aut 6=win 7=win1 8=win2
  8   1  hedge1               1=aut 2=autlate 3=bare 4=win 5=win2 6=win3
  9   1  hedge2               1=1 2=broken 3=aut1 4=autlate 5=bare 6=win 7=win2 8=win3
 10   1  hedge2a              1=1 2=broken 3=aut1 4=autlate 5=bare 6=win 7=win2 8=win3
 11   1  hedge4               1=1 2=aut 3=autlate 4=bare 5=win 6=win3
 12   1  jungle_bush_new_01a  1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 13   1  jungle_lian_tree_01  1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 14   1  jungle_lian_tree_02  1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 15   1  jungle_lian_tree_03  1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 16   1  liana                1=aut 2=autlate 3=bare
 17   1  mangra_new_01        1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 18   1  mangra_new_02        1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 19   1  mangra_new_03        1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
```

### 218_variants_flora_03

Name: 218 Variants Flora 03: new_fir2 .. thuya_tree_02
Rows 20, placed objects 128, column pitch 468.1 units (23.4 m), 16 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  new_fir2         1=1 2=2 3=dead_mx 4=new 5=autlate 6=bare 7=win1 8=win2 9=win3 10=win4
  2   1  new_poplar1      1=1 2=aut 3=autlate 4=bare 5=spring 6=win 7=win1
  3   1  new_tree1_big    1=1 2=3 3=aut 4=autlate 5=autlate1 6=autlate2 7=bare 8=spring1 9=win 10=win1 11=win2
  4   1  new_tree33       1=1 2=2 3=3 4=4 5=7 6=8 7=apple 8=color 9=color1 10=color2 11=aut 12=aut2 13=aut3 14=autlate
                          15=autlate2 16=bare 17=spring1 18=win 19=win1 20=win2 21=win3
  5   1  palm1            1=autlate 2=bare
  6   1  palm3            1=1 2=autlate 3=bare
  7   1  palm4            1=1 2=autlate 3=bare
  8   1  palm_chamaerops  1=1 2=autlate 3=bare
  9   1  palm_cocoa       1=1 2=autlate 3=bare
 10   1  pine             1=1 2=2 3=dead_mx 4=bare 5=win1 6=win2 7=win3 8=win4
 11   1  pine_tree_1      1=1 2=2 3=3 4=aut 5=autlate 6=bare
 12   1  pumpkin          1=aut 2=autlate 3=bare
 13   1  reed_bush        1=1 2=2 3=3 4=4 5=ss 6=ss2 7=aut 8=aut1 9=aut2 10=autlate 11=win 12=win2 13=win3
 14   1  rice             1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 15   1  rice_1           1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 16   1  sacsaul          1=1 2=2 3=3 4=4 5=aut 6=autlate 7=bare
 17   1  slon_trava_1     1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 18   1  slon_trava_2     1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
 19   1  thuya_tree_01    1=autlate 2=bare
 20   1  thuya_tree_02    1=autlate 2=bare
```

### 219_variants_flora_04

Name: 219 Variants Flora 04: tree_attach .. tsuga_new_04
Rows 7, placed objects 54, column pitch 410 units (20.5 m), 18 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  tree_attach   1=1 2=2 3=3 4=4 5=7 6=8 7=apple 8=color 9=color1 10=color2 11=aut 12=aut2 13=aut3 14=autlate
                       15=autlate2 16=bare 17=spring1 18=win 19=win1 20=win2 21=win3
  2   1  tree_broken1  1=1 2=2 3=autlate
  3   1  tree_oak      1=aut 2=autlate 3=bare 4=win 5=win1 6=win2
  4   1  tsuga_new_01  1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
  5   1  tsuga_new_02  1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
  6   1  tsuga_new_03  1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
  7   1  tsuga_new_04  1=1 2=1bare 3=2 4=2bare 5=autlate 6=bare
```

### 220_variants_human_01

Name: 220 Variants Soldiers 01: bul-alp-mgun .. bul-elite-rfl
Rows 4, placed objects 184, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  bul-alp-mgun   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                        18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8
                        34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  2   1  bul-alp-rfl    1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                        18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8
                        34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  3   1  bul-alp-smg    1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                        18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8
                        34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  4   1  bul-elite-rfl  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                        18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8
                        34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
```

### 221_variants_human_02

Name: 221 Variants Soldiers 02: bul-elite-smg .. eng-tankcom
Rows 26, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  bul-elite-smg  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                        18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8
                        34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  2   1  bul-tankcom    1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                        18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8
                        34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  3   1  bul-tankman    1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                        18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8
                        34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  4   1  eng-can-cpl    1=old1 2=old2
  5   1  eng-can-lcpl   1=old1 2=old2
  6   1  eng-can-pvt    1=old1 2=old2
  7   1  eng-can-sgt    1=old1 2=old2
  8   1  eng-commando   1=old1 2=old2
  9   1  eng-engineer   1=1 2=old1 3=old2
 10   1  eng-hg-cpl     1=1 2=old1 3=old2
 11   1  eng-hg-lcpl    1=1 2=old1 3=old2
 12   1  eng-hg-pvt     1=1 2=old1 3=old2
 13   1  eng-hg-sgt     1=1 2=old1 3=old2
 14   1  eng-inf-cpl    1=1 2=old1 3=old2
 15   1  eng-inf-lcpl   1=1 2=old1 3=old2
 16   1  eng-inf-pvt    1=1 2=old1 3=old2
 17   1  eng-inf-sgt    1=1 2=old1 3=old2
 18   1  eng-medic      1=1 2=old1 3=old2
 19   1  eng-officer    1=old1 2=old2
 20   1  eng-para-nco   1=eng-var1 2=old1 3=old2
 21   1  eng-para-pvt   1=eng-var1 2=old1 3=old2
 22   1  eng-scot-cpl   1=1 2=old1 3=old2
 23   1  eng-scot-lcpl  1=1 2=old1 3=old2
 24   1  eng-scot-pvt   1=1 2=old1 3=old2
 25   1  eng-scot-sgt   1=1 2=old1 3=old2
 26   1  eng-tankcom    1=old1 2=old2
```

### 222_variants_human_03

Name: 222 Variants Soldiers 03: eng-tankman .. fin-camo2-rfl
Rows 13, placed objects 168, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  eng-tankman        1=old1 2=old2
  2   1  eng_com            1=1 2=d
  3   1  eng_medic          1=1 2=d
  4   1  eng_mgun           1=1 2=d
  5   1  eng_sniper         1=1 2=d
  6   1  eng_t2             1=1 2=d
  7   1  eng_t3             1=1 2=d
  8   1  eng_t4             1=1 2=d
  9   1  est-soldier        1=1 2=2
 10   1  fin-arty           1=1 2=cpl 3=lcpl 4=msgt 5=old1 6=old2 7=sgt 8=ssgt 9=snow
 11   1  fin-camo2-inf      1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                            18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7
                            33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
                            47=snow
 12   1  fin-camo2-officer  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                            18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7
                            33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
                            47=snow
 13   1  fin-camo2-rfl      1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                            18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7
                            33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
                            47=snow
```

### 223_variants_human_04

Name: 223 Variants Soldiers 04: fin-camo2-svt .. fin-cav-rfl
Rows 5, placed objects 155, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity          cells
  1   1  fin-camo2-svt   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                         18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8
                         34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9 47=snow
  2   1  fin-camouflage  1=1
  3   1  fin-capral      1=1 2=army 3=black
  4   1  fin-cav         1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                         18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5 32=d6 33=d7
                         34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11 44=w12 45=w3 46=w4
                         47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
  5   1  fin-cav-rfl     1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                         18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5 32=d6 33=d7
                         34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11 44=w12 45=w3 46=w4
                         47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
```

### 224_variants_human_05

Name: 224 Variants Soldiers 05: fin-cav-svt .. fin-inf-officer
Rows 4, placed objects 154, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity           cells
  1   1  fin-cav-svt      1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                          18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5 32=d6 33=d7
                          34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11 44=w12 45=w3 46=w4
                          47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
  2   1  fin-com          1=1 2=army 3=black
  3   1  fin-inf          1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                          18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5 32=d6 33=d7
                          34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11 44=w12 45=w3 46=w4
                          47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
  4   1  fin-inf-officer  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                          18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8
                          34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9 47=snow
```

### 225_variants_human_06

Name: 225 Variants Soldiers 06: fin-inf-rfl .. fin-jag
Rows 3, placed objects 156, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity       cells
  1   1  fin-inf-rfl  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                      19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5 32=d6 33=d7 34=d8
                      35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11 44=w12 45=w3 46=w4 47=w5
                      48=w6 49=w7 50=w8 51=w9 52=snow
  2   1  fin-inf-svt  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                      19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5 32=d6 33=d7 34=d8
                      35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11 44=w12 45=w3 46=w4 47=w5
                      48=w6 49=w7 50=w8 51=w9 52=snow
  3   1  fin-jag      1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                      19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5 32=d6 33=d7 34=d8
                      35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11 44=w12 45=w3 46=w4 47=w5
                      48=w6 49=w7 50=w8 51=w9 52=snow
```

### 226_variants_human_07

Name: 226 Variants Soldiers 07: fin-jag-rfl .. fin-sum-inf
Rows 8, placed objects 174, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  fin-jag-rfl           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                               17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                               32=d6 33=d7 34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11
                               44=w12 45=w3 46=w4 47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
  2   1  fin-jag-svt           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                               17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                               32=d6 33=d7 34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11
                               44=w12 45=w3 46=w4 47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
  3   1  fin-junior_kersantti  1=1 2=army 3=black
  4   1  fin-mgun              1=1 2=2 3=army 4=black 5=blue
  5   1  fin-serjant           1=1 2=army 3=black
  6   1  fin-soldier           1=1 2=2 3=army 4=black 5=blue
  7   1  fin-soldier2          1=1 2=2
  8   1  fin-sum-inf           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                               17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                               32=d6 33=d7 34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11
                               44=w12 45=w3 46=w4 47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
```

### 227_variants_human_08

Name: 227 Variants Soldiers 08: fin-sum-inf-officer .. fin-suojeluskunta
Rows 4, placed objects 155, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  fin-sum-inf-officer  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                              17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                              32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                              45=w8 46=w9 47=snow
  2   1  fin-sum-inf-rfl      1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                              17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                              32=d6 33=d7 34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11
                              44=w12 45=w3 46=w4 47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
  3   1  fin-sum-inf-svt      1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                              17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                              32=d6 33=d7 34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11
                              44=w12 45=w3 46=w4 47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
  4   1  fin-suojeluskunta    1=1 2=army 3=black 4=autumn
```

### 228_variants_human_09

Name: 228 Variants Soldiers 09: fin-tankcom .. ger-gd-rfl
Rows 36, placed objects 199, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  fin-tankcom          1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                              17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                              32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                              45=w8 46=w9 47=snow
  2   1  fin-tankman          1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                              17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                              32=d6 33=d7 34=d8 35=d9 36=lcpl 37=msgt 38=old1 39=old2 40=sgt 41=ssgt 42=w10 43=w11
                              44=w12 45=w3 46=w4 47=w5 48=w6 49=w7 50=w8 51=w9 52=snow
  3   1  ger-arty-gunleader   1=old1 2=old2
  4   1  ger-arty-rfl         1=old1 2=old2
  5   1  ger-cav-g43          1=heer_splitter 2=old1 3=old2
  6   1  ger-cav-g43-ober     1=heer_splitter 2=old1 3=old2
  7   1  ger-cav-mgun         1=heer_splitter 2=old1 3=old2
  8   1  ger-cav-rfl          1=heer_splitter 2=old1 3=old2
  9   1  ger-cav-rfl-ober     1=heer_splitter 2=old1 3=old2
 10   1  ger-cav-smg          1=heer_splitter 2=old1 3=old2
 11   1  ger-cav-smg-ober     1=heer_splitter 2=old1 3=old2
 12   1  ger-cav-stg44        1=heer_splitter 2=old1 3=old2
 13   1  ger-cav-stg44-ober   1=heer_splitter 2=old1 3=old2
 14   1  ger-cav2-g43         1=heer_splitter 2=old1 3=old2
 15   1  ger-cav2-g43-ober    1=heer_splitter 2=old1 3=old2
 16   1  ger-cav2-mgun        1=heer_splitter 2=old1 3=old2
 17   1  ger-cav2-rfl         1=heer_splitter 2=old1 3=old2
 18   1  ger-cav2-rfl-ober    1=heer_splitter 2=old1 3=old2
 19   1  ger-cav2-smg         1=heer_splitter 2=old1 3=old2
 20   1  ger-cav2-smg-ober    1=heer_splitter 2=old1 3=old2
 21   1  ger-cav2-stg44       1=heer_splitter 2=old1 3=old2
 22   1  ger-cav2-stg44-ober  1=heer_splitter 2=old1 3=old2
 23   1  ger-cav2nco-g43      1=heer_splitter 2=old1 3=old2
 24   1  ger-cav2nco-rfl      1=heer_splitter 2=old1 3=old2
 25   1  ger-cav2nco-smg      1=heer_splitter 2=old1 3=old2
 26   1  ger-cav2nco-sq       1=heer_splitter 2=old1 3=old2
 27   1  ger-cav2nco-stg44    1=heer_splitter 2=old1 3=old2
 28   1  ger-cavnco-g43       1=heer_splitter 2=old1 3=old2
 29   1  ger-cavnco-rfl       1=heer_splitter 2=old1 3=old2
 30   1  ger-cavnco-smg       1=heer_splitter 2=old1 3=old2
 31   1  ger-cavnco-sq        1=heer_splitter 2=old1 3=old2
 32   1  ger-cavnco-stg44     1=heer_splitter 2=old1 3=old2
 33   1  ger-gd-g43           1=heer_splitter 2=old1 3=old2
 34   1  ger-gd-g43-obgf      1=heer_splitter 2=old1 3=old2
 35   1  ger-gd-mgun          1=heer_splitter 2=old1 3=old2
 36   1  ger-gd-rfl           1=heer_splitter 2=old1 3=old2
```

### 229_variants_human_10

Name: 229 Variants Soldiers 10: ger-gd-rfl-obgf .. ger-reg2-smg-ober
Rows 58, placed objects 198, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  ger-gd-rfl-obgf         1=heer_splitter 2=old1 3=old2
  2   1  ger-gd-smg              1=heer_splitter 2=old1 3=old2
  3   1  ger-gd-smg-obgf         1=heer_splitter 2=old1 3=old2
  4   1  ger-gd-stg44            1=heer_splitter 2=old1 3=old2
  5   1  ger-gd-stg44-obgf       1=heer_splitter 2=old1 3=old2
  6   1  ger-gd2-g43             1=heer_splitter 2=old1 3=old2
  7   1  ger-gd2-g43-obgf        1=heer_splitter 2=old1 3=old2
  8   1  ger-gd2-mgun            1=heer_splitter 2=old1 3=old2
  9   1  ger-gd2-rfl             1=heer_splitter 2=old1 3=old2
 10   1  ger-gd2-rfl-obgf        1=heer_splitter 2=old1 3=old2
 11   1  ger-gd2-smg             1=heer_splitter 2=old1 3=old2
 12   1  ger-gd2-smg-obgf        1=heer_splitter 2=old1 3=old2
 13   1  ger-gd2-stg44           1=heer_splitter 2=old1 3=old2
 14   1  ger-gd2-stg44-obgf      1=heer_splitter 2=old1 3=old2
 15   1  ger-gd2nco-g43          1=heer_splitter 2=old1 3=old2
 16   1  ger-gd2nco-rfl          1=heer_splitter 2=old1 3=old2
 17   1  ger-gd2nco-smg          1=heer_splitter 2=old1 3=old2
 18   1  ger-gd2nco-squadleader  1=heer_splitter 2=old1 3=old2
 19   1  ger-gd2nco-stg44        1=heer_splitter 2=old1 3=old2
 20   1  ger-gdnco-g43           1=heer_splitter 2=old1 3=old2
 21   1  ger-gdnco-rfl           1=heer_splitter 2=old1 3=old2
 22   1  ger-gdnco-smg           1=heer_splitter 2=old1 3=old2
 23   1  ger-gdnco-squadleader   1=heer_splitter 2=old1 3=old2
 24   1  ger-gdnco-stg44         1=heer_splitter 2=old1 3=old2
 25   1  ger-geb-mgun            1=1 2=2 3=old1 4=old2
 26   1  ger-geb-rfl             1=1 2=2 3=old1 4=old2
 27   1  ger-geb-smg             1=1 2=2 3=old1 4=old2
 28   1  ger-log-rfl             1=old1 2=old2
 29   1  ger-log-smg             1=old1 2=old2
 30   1  ger-medic               1=old1 2=old2
 31   1  ger-officer             1=old1 2=old2
 32   1  ger-para-fg             1=cpl 2=lcpl 3=msgt 4=old1 5=old2 6=sgt 7=ssgt
 33   1  ger-para-g43            1=cpl 2=lcpl 3=msgt 4=old1 5=old2 6=sgt 7=ssgt
 34   1  ger-para-medic          1=old1 2=old2
 35   1  ger-para-mgun           1=cpl 2=lcpl 3=msgt 4=old1 5=old2 6=sgt 7=ssgt
 36   1  ger-para-officer        1=old1 2=old2
 37   1  ger-para-rfl            1=cpl 2=lcpl 3=msgt 4=old1 5=old2 6=sgt 7=ssgt
 38   1  ger-para-sl             1=feldwebel 2=oberfeldwebel 3=old1 4=old2 5=unterfeldwebel
 39   1  ger-para-smg            1=cpl 2=lcpl 3=msgt 4=old1 5=old2 6=sgt 7=ssgt
 40   1  ger-para-stg            1=cpl 2=lcpl 3=msgt 4=old1 5=old2 6=sgt 7=ssgt
 41   1  ger-reg-g43             1=heer_splitter 2=old1 3=old2
 42   1  ger-reg-g43-ober        1=heer_splitter 2=old1 3=old2
 43   1  ger-reg-medic           1=heer_splitter 2=old1 3=old2
 44   1  ger-reg-mgun            1=heer_splitter 2=old1 3=old2
 45   1  ger-reg-pioneer         1=old1 2=old2 3=pio1 4=pio2
 46   1  ger-reg-rfl             1=heer_splitter 2=old1 3=old2
 47   1  ger-reg-rfl-ober        1=heer_splitter 2=old1 3=old2
 48   1  ger-reg-smg             1=heer_splitter 2=old1 3=old2
 49   1  ger-reg-smg-ober        1=heer_splitter 2=old1 3=old2
 50   1  ger-reg-stg44           1=heer_splitter 2=old1 3=old2
 51   1  ger-reg-stg44-ober      1=heer_splitter 2=old1 3=old2
 52   1  ger-reg2-g43            1=heer_splitter 2=old1 3=old2
 53   1  ger-reg2-g43-ober       1=heer_splitter 2=old1 3=old2
 54   1  ger-reg2-mgun           1=heer_splitter 2=old1 3=old2
 55   1  ger-reg2-rfl            1=heer_splitter 2=old1 3=old2
 56   1  ger-reg2-rfl-ober       1=heer_splitter 2=old1 3=old2
 57   1  ger-reg2-smg            1=heer_splitter 2=old1 3=old2
 58   1  ger-reg2-smg-ober       1=heer_splitter 2=old1 3=old2
```

### 230_variants_human_11

Name: 230 Variants Soldiers 11: ger-reg2-stg44 .. ger-volkg-mgun
Rows 49, placed objects 197, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  ger-reg2-stg44            1=heer_splitter 2=old1 3=old2
  2   1  ger-reg2-stg44-ober       1=heer_splitter 2=old1 3=old2
  3   1  ger-reg2nco-g43           1=heer_splitter 2=old1 3=old2
  4   1  ger-reg2nco-rfl           1=heer_splitter 2=old1 3=old2
  5   1  ger-reg2nco-smg           1=heer_splitter 2=old1 3=old2
  6   1  ger-reg2nco-squadleader   1=heer_splitter 2=old1 3=old2
  7   1  ger-reg2nco-stg44         1=heer_splitter 2=old1 3=old2
  8   1  ger-regnco-g43            1=heer_splitter 2=old1 3=old2
  9   1  ger-regnco-rfl            1=heer_splitter 2=old1 3=old2
 10   1  ger-regnco-smg            1=heer_splitter 2=old1 3=old2
 11   1  ger-regnco-squadleader    1=heer_splitter 2=old1 3=old2
 12   1  ger-regnco-stg44          1=heer_splitter 2=old1 3=old2
 13   1  ger-rifleman-win          1=1 2=2 3=3 4=4 5=5 6=kamo2
 14   1  ger-smock-g43             1=heer_splitter 2=old1 3=old2
 15   1  ger-smock-g43-nco         1=heer_splitter 2=old1 3=old2
 16   1  ger-smock-mgun            1=heer_splitter 2=old1 3=old2
 17   1  ger-smock-rfl             1=heer_splitter 2=old1 3=old2
 18   1  ger-smock-rfl-nco         1=heer_splitter 2=old1 3=old2
 19   1  ger-smock-smg             1=heer_splitter 2=old1 3=old2
 20   1  ger-smock-smg-nco         1=heer_splitter 2=old1 3=old2
 21   1  ger-smock-sq-nco          1=heer_splitter 2=old1 3=old2
 22   1  ger-smock-stg44           1=heer_splitter 2=old1 3=old2
 23   1  ger-smock-stg44-nco       1=heer_splitter 2=old1 3=old2
 24   1  ger-smock2-g43            1=heer_splitter 2=old1 3=old2
 25   1  ger-smock2-g43-nco        1=heer_splitter 2=old1 3=old2
 26   1  ger-smock2-mgun           1=heer_splitter 2=old1 3=old2
 27   1  ger-smock2-rfl            1=heer_splitter 2=old1 3=old2
 28   1  ger-smock2-rfl-nco        1=heer_splitter 2=old1 3=old2
 29   1  ger-smock2-smg            1=heer_splitter 2=old1 3=old2
 30   1  ger-smock2-smg-nco        1=heer_splitter 2=old1 3=old2
 31   1  ger-smock2-sq-nco         1=heer_splitter 2=old1 3=old2
 32   1  ger-smock2-stg44          1=heer_splitter 2=old1 3=old2
 33   1  ger-smock2-stg44-nco      1=heer_splitter 2=old1 3=old2
 34   1  ger-smock2mix-g43         1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 35   1  ger-smock2mix-g43-nco     1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 36   1  ger-smock2mix-mgun        1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 37   1  ger-smock2mix-rfl         1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 38   1  ger-smock2mix-rfl-nco     1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 39   1  ger-smock2mix-smg         1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 40   1  ger-smock2mix-smg-nco     1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 41   1  ger-smock2mix-sq-nco      1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 42   1  ger-smock2mix-stg44       1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 43   1  ger-smock2mix-stg44-nco   1=old1 2=old2 3=volk_smock1 4=volk_smock2 5=volk_smock3 6=volk_smock4 7=volk_smock5
 44   1  ger-smock2sump-stg44      1=heer_sump1 2=heer_sump2 3=old1 4=old2
 45   1  ger-smock2sump-stg44-nco  1=heer_sump1 2=heer_sump2 3=old1 4=old2
 46   1  ger-straf-rfl             1=old1 2=old2
 47   1  ger-volkg-g43             1=old1 2=old2 3=volks1 4=volks2 5=volks3 6=volks4 7=volks5
 48   1  ger-volkg-g43-ober        1=heer_splitter 2=old1 3=old2
 49   1  ger-volkg-mgun            1=old1 2=old2 3=volks_ober1 4=volks_ober2 5=volks_ober3
```

### 231_variants_human_12

Name: 231 Variants Soldiers 12: ger-volkg-rfl .. ger_medic
Rows 34, placed objects 199, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  ger-volkg-rfl              1=old1 2=old2 3=volks1 4=volks2 5=volks3 6=volks4 7=volks5
  2   1  ger-volkg-rfl-ober         1=heer_splitter 2=old1 3=old2
  3   1  ger-volkg-smg              1=old1 2=old2 3=volks1 4=volks2 5=volks3 6=volks4 7=volks5
  4   1  ger-volkg-smg-ober         1=heer_splitter 2=old1 3=old2
  5   1  ger-volkg-stg44            1=old1 2=old2 3=volks1 4=volks2 5=volks3 6=volks4 7=volks5
  6   1  ger-volkg-stg44-ober       1=heer_splitter 2=old1 3=old2
  7   1  ger-volkg2-g43             1=old1 2=old2 3=volks1 4=volks2 5=volks3 6=volks4 7=volks5
  8   1  ger-volkg2-g43-ober        1=heer_splitter 2=old1 3=old2
  9   1  ger-volkg2-mgun            1=1 2=2 3=3 4=old1 5=old2 6=volks_ober1 7=volks_ober2 8=volks_ober3
 10   1  ger-volkg2-rfl             1=old1 2=old2 3=volks1 4=volks2 5=volks3 6=volks4 7=volks5
 11   1  ger-volkg2-rfl-ober        1=heer_splitter 2=old1 3=old2
 12   1  ger-volkg2-smg             1=old1 2=old2 3=volks1 4=volks2 5=volks3 6=volks4 7=volks5
 13   1  ger-volkg2-smg-ober        1=heer_splitter 2=old1 3=old2
 14   1  ger-volkg2-stg44           1=old1 2=old2 3=volks1 4=volks2 5=volks3 6=volks4 7=volks5
 15   1  ger-volkg2-stg44-ober      1=heer_splitter 2=old1 3=old2
 16   1  ger-volkg2nco-g43          1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 17   1  ger-volkg2nco-rfl          1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 18   1  ger-volkg2nco-smg          1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 19   1  ger-volkg2nco-squadleader  1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 20   1  ger-volkg2nco-stg44        1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 21   1  ger-volkgnco-g43           1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 22   1  ger-volkgnco-rfl           1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 23   1  ger-volkgnco-smg           1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 24   1  ger-volkgnco-squadleader   1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 25   1  ger-volkgnco-stg44         1=old1 2=old2 3=volksnco1 4=volksnco2 5=volksnco3 6=volksnco4 7=volksnco5
                                    8=volksnco6 9=volksnco7
 26   1  ger-wint                   1=1 2=2 3=3 4=4 5=5 6=kamo2
 27   1  ger-zelt-mgun              1=1 2=old1 3=old2
 28   1  ger-zelt-rfl               1=1 2=old1 3=old2
 29   1  ger-zelt-smg               1=1 2=old1 3=old2
 30   1  ger-zelt-ss-mgun           1=old1 2=old2 3=zelt1 4=zelt2
 31   1  ger-zelt-ss-rfl            1=old1 2=old2 3=zelt1 4=zelt2
 32   1  ger-zelt-ss-smg            1=old1 2=old2 3=zelt1 4=zelt2
 33   1  ger_com                    1=1 2=d
 34   1  ger_medic                  1=1 2=d
```

### 232_variants_human_13

Name: 232 Variants Soldiers 13: ger_mgun .. hun_soldier
Rows 13, placed objects 157, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  ger_mgun              1=1 2=d
  2   1  ger_officer           1=1 2=camo 3=d
  3   1  ger_sniper            1=1 2=d
  4   1  ger_t1                1=1 2=d
  5   1  ger_t2                1=1 2=d
  6   1  ger_t3                1=1 2=d
  7   1  ger_t4                1=1 2=d 3=stosstrupp
  8   1  ger_waffensseichfall  1=1
  9   1  gerssoak              1=1
 10   1  gerssplantane         1=1
 11   1  hun_officer           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                               17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                               32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                               45=w8 46=w9
 12   1  hun_rifle             1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                               17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                               32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                               45=w8 46=w9
 13   1  hun_soldier           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                               17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                               32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                               45=w8 46=w9
```

### 233_variants_human_14

Name: 233 Variants Soldiers 14: hun_soldier2 .. hun_vehicle_supporter
Rows 4, placed objects 184, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                 cells
  1   1  hun_soldier2           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                                17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                                32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                                45=w8 46=w9
  2   1  hun_tankman            1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                                17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                                32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                                45=w8 46=w9
  3   1  hun_tankman2           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                                17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                                32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                                45=w8 46=w9
  4   1  hun_vehicle_supporter  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                                17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                                32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                                45=w8 46=w9
```

### 234_variants_human_15

Name: 234 Variants Soldiers 15: ita-alp-mgun .. ita-ber-mgun
Rows 4, placed objects 184, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  ita-alp-mgun  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  2   1  ita-alp-rfl   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  3   1  ita-alp-smg   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  4   1  ita-ber-mgun  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
```

### 235_variants_human_16

Name: 235 Variants Soldiers 16: ita-ber-rfl .. ita-inf-rfl
Rows 4, placed objects 184, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  ita-ber-rfl   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  2   1  ita-ber-smg   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  3   1  ita-inf-mgun  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  4   1  ita-inf-rfl   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
```

### 236_variants_human_17

Name: 236 Variants Soldiers 17: ita-inf-smg .. ita-mas-smg
Rows 4, placed objects 184, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  ita-inf-smg   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  2   1  ita-mas-mgun  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  3   1  ita-mas-rfl   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  4   1  ita-mas-smg   1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3 18=4
                       19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7 33=d8 34=d9
                       35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
```

### 237_variants_human_18

Name: 237 Variants Soldiers 18: ita-officer .. ita-re-mvsn-medic
Rows 4, placed objects 184, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  ita-officer        1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                            18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7
                            33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  2   1  ita-para-rfl       1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                            18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7
                            33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  3   1  ita-para-smg       1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                            18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7
                            33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
  4   1  ita-re-mvsn-medic  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24 17=3
                            18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6 32=d7
                            33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7 45=w8 46=w9
```

### 238_variants_human_19

Name: 238 Variants Soldiers 19: ita-re-mvsn-mgun .. ita-re-mvsn-rfl2
Rows 4, placed objects 196, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  ita-re-mvsn-mgun     1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                              17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                              32=d6 33=d7 34=d8 35=d9 36=lcpl 37=old1 38=old2 39=sgt 40=ssgt 41=w10 42=w11 43=w12
                              44=w3 45=w4 46=w5 47=w6 48=w7 49=w8 50=w9
  2   1  ita-re-mvsn-officer  1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                              17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                              32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                              45=w8 46=w9
  3   1  ita-re-mvsn-rfl      1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                              17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                              32=d6 33=d7 34=d8 35=d9 36=lcpl 37=old1 38=old2 39=sgt 40=ssgt 41=w10 42=w11 43=w12
                              44=w3 45=w4 46=w5 47=w6 48=w7 49=w8 50=w9
  4   1  ita-re-mvsn-rfl2     1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                              17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                              32=d6 33=d7 34=d8 35=d9 36=lcpl 37=old1 38=old2 39=sgt 40=ssgt 41=w10 42=w11 43=w12
                              44=w3 45=w4 46=w5 47=w6 48=w7 49=w8 50=w9
```

### 239_variants_human_20

Name: 239 Variants Soldiers 20: ita-re-mvsn-smg .. rom-smg
Rows 15, placed objects 175, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  ita-re-mvsn-smg     1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                             17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=cpl 25=d 26=d10 27=d11 28=d12 29=d3 30=d4 31=d5
                             32=d6 33=d7 34=d8 35=d9 36=lcpl 37=old1 38=old2 39=sgt 40=ssgt 41=w10 42=w11 43=w12 44=w3
                             45=w4 46=w5 47=w6 48=w7 49=w8 50=w9
  2   1  ita-tankcom         1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                             17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                             32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                             45=w8 46=w9
  3   1  ita-tankman         1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=24
                             17=3 18=4 19=5 20=6 21=7 22=8 23=9 24=d 25=d10 26=d11 27=d12 28=d3 29=d4 30=d5 31=d6
                             32=d7 33=d8 34=d9 35=old1 36=old2 37=w10 38=w11 39=w12 40=w3 41=w4 42=w5 43=w6 44=w7
                             45=w8 46=w9
  4   1  jap_army_gilly      1=china
  5   1  jap_armyts_gear     1=1 2=2 3=3
  6   1  jap_armyts_gear2    1=1 2=2 3=3
  7   1  jap_armyts_gear_1   1=1 2=2 3=3
  8   1  jap_medic           1=1 2=d
  9   1  jap_t2              1=1 2=d
 10   1  jap_t3              1=1 2=d
 11   1  jap_t4              1=1 2=d
 12   1  lw_fallschirmjager  1=1
 13   1  rom-inf-rec         1=1 2=7 3=old1 4=old2
 14   1  rom-rifleman        1=1 2=7 3=off 4=old1 5=old2
 15   1  rom-smg             1=1 2=7 3=off 4=old1 5=old2
```

### 240_variants_human_21

Name: 240 Variants Soldiers 21: rom-tankman .. usa-82nd-rfl-sgt
Rows 56, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  rom-tankman             1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=20 13=21 14=22 15=23 16=3
                                 17=4 18=5 19=6 20=7 21=8 22=9 23=d 24=off 25=old1 26=old2 27=w10 28=w11 29=w12 30=w3
                                 31=w4 32=w5 33=w6 34=w7 35=w8 36=w9
  2   1  rus-coat-mgun           1=junior sergeant 2=old1 3=old2 4=senior sergeant 5=sergeant 6=starshina 7=yefreitor
  3   1  rus-coat-officer        1=old1 2=old2
  4   1  rus-coat-rfl            1=junior sergeant 2=old1 3=old2 4=senior sergeant 5=sergeant 6=starshina 7=yefreitor
  5   1  rus-coat-smg            1=junior sergeant 2=old1 3=old2 4=senior sergeant 5=sergeant 6=starshina 7=yefreitor
  6   1  rus-coat-smg2           1=junior sergeant 2=old1 3=old2 4=senior sergeant 5=sergeant 6=starshina 7=yefreitor
  7   1  rus-coat-svt            1=junior sergeant 2=old1 3=old2 4=senior sergeant 5=sergeant 6=starshina 7=yefreitor
  8   1  rus-early-officer_nkvd  1=2 2=old1 3=old2
  9   1  rus-mar2-mgun           1=old1 2=old2
 10   1  rus-mar2-rfl            1=old1 2=old2
 11   1  rus-mar2-smg            1=old1 2=old2
 12   1  rus-mgunner_w           1=6
 13   1  rus-partisan1           1=old1 2=old2 3=par1 4=par2 5=par3 6=par4
 14   1  rus-partisan2           1=old1 2=old2 3=par1 4=par2 5=par3 6=par4
 15   1  rus-sco-late            1=old1 2=old2 3=shock1 4=shock2 5=shock3 6=shock4
 16   1  rus-sco-late-mgun       1=old1 2=old2 3=shock1 4=shock2 5=shock3 6=shock4
 17   1  rus-sco-late-officer    1=2 2=3 3=4 4=5 5=old1 6=old2
 18   1  rus-sco-late-rfl        1=old1 2=old2 3=shock1 4=shock2 5=shock3 6=shock4
 19   1  rus-sco-late-smg        1=old1 2=old2 3=shock1 4=shock2 5=shock3 6=shock4
 20   1  rus-sco-late-smg2       1=old1 2=old2 3=shock1 4=shock2 5=shock3 6=shock4
 21   1  rus-sco-late-svt        1=old1 2=old2 3=shock1 4=shock2 5=shock3 6=shock4
 22   1  rus-smgunner_w          1=1
 23   1  rus_com                 1=1 2=d
 24   1  rus_medic               1=1 2=d
 25   1  rus_mgun                1=1 2=d
 26   1  rus_sailor_hp           1=6
 27   1  rus_sniper              1=1 2=d
 28   1  rus_t2                  1=1 2=d
 29   1  rus_t3                  1=1 2=d
 30   1  rus_t4                  1=1 2=d
 31   1  snlf_lmg_gear           1=test
 32   1  snlf_officer_gear       1=test
 33   1  snlf_squadleader_gear   1=test
 34   1  snlf_ts_matagi          1=2
 35   1  us-desant               1=2
 36   1  us_com                  1=1 2=d
 37   1  us_medic                1=1 2=d
 38   1  us_sniper               1=1 2=d
 39   1  us_t1                   1=1 2=d
 40   1  us_t2                   1=1 2=d
 41   1  us_t3                   1=1 2=d
 42   1  us_t4                   1=1 2=d
 43   1  usa-101st-bar           1=old1 2=old2
 44   1  usa-101st-carbine       1=old1 2=old2
 45   1  usa-101st-medic         1=old1 2=old2
 46   1  usa-101st-officer       1=old1 2=old2
 47   1  usa-101st-rfl           1=old1 2=old2
 48   1  usa-101st-rfl-sgt       1=old1 2=old2
 49   1  usa-101st-smg           1=old1 2=old2
 50   1  usa-101st-smg-ssgt      1=old1 2=old2
 51   1  usa-82nd-bar            1=old1 2=old2
 52   1  usa-82nd-carbine        1=old1 2=old2
 53   1  usa-82nd-medic          1=old1 2=old2
 54   1  usa-82nd-officer        1=old1 2=old2
 55   1  usa-82nd-rfl            1=old1 2=old2
 56   1  usa-82nd-rfl-sgt        1=old1 2=old2
```

### 241_variants_human_22

Name: 241 Variants Soldiers 22: usa-82nd-smg .. waffen-lssnco-g43
Rows 50, placed objects 197, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  usa-82nd-smg              1=old1 2=old2
  2   1  usa-82nd-smg-ssgt         1=old1 2=old2
  3   1  usa-camo-bar              1=1-pfc 2=2-cpl 3=3-sgt 4=4-ssgt 5=old1 6=old2
  4   1  usa-camo-carbine          1=1-pfc 2=2-cpl 3=3-sgt 4=4-ssgt 5=old1 6=old2
  5   1  usa-camo-mgun             1=1-pfc 2=2-cpl 3=3-sgt 4=4-ssgt 5=old1 6=old2
  6   1  usa-camo-officer          1=old1 2=old2
  7   1  usa-camo-rfl              1=1-pfc 2=2-cpl 3=3-sgt 4=4-ssgt 5=old1 6=old2
  8   1  usa-camo-smg              1=1-pfc 2=2-cpl 3=3-sgt 4=4-ssgt 5=old1 6=old2
  9   1  usa-medic                 1=old1 2=old2
 10   1  usa-ranger-bar            1=old1 2=old2
 11   1  usa-ranger-carbine        1=old1 2=old2
 12   1  usa-ranger-carbine-ssgt   1=old1 2=old2
 13   1  usa-ranger-rfl            1=old1 2=old2
 14   1  usa-ranger-rfl-sgt        1=old1 2=old2
 15   1  usa-ranger-smg            1=old1 2=old2
 16   1  waffen-log-rfl            1=old1 2=old2
 17   1  waffen-log-smg            1=old1 2=old2
 18   1  waffen-lss-g43            1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 19   1  waffen-lss-g43-rot        1=lssah1 2=old1 3=old2
 20   1  waffen-lss-mgun           1=lssah1 2=lssah3 3=old1 4=old2
 21   1  waffen-lss-rfl            1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 22   1  waffen-lss-rfl-rot        1=lssah1 2=old1 3=old2
 23   1  waffen-lss-smg            1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 24   1  waffen-lss-smg-rot        1=lssah1 2=old1 3=old2
 25   1  waffen-lss-stg44          1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 26   1  waffen-lss-stg44-rot      1=lssah1 2=old1 3=old2
 27   1  waffen-lss2-g43           1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 28   1  waffen-lss2-g43-rot       1=lssah1 2=old1 3=old2
 29   1  waffen-lss2-mgun          1=lssah1 2=lssah3 3=old1 4=old2
 30   1  waffen-lss2-rfl           1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 31   1  waffen-lss2-rfl-rot       1=lssah1 2=old1 3=old2
 32   1  waffen-lss2-smg           1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 33   1  waffen-lss2-smg-rot       1=lssah1 2=old1 3=old2
 34   1  waffen-lss2-stg44         1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 35   1  waffen-lss2-stg44-rot     1=lssah1 2=old1 3=old2
 36   1  waffen-lss2nco-g43        1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 37   1  waffen-lss2nco-rfl        1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 38   1  waffen-lss2nco-smg        1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 39   1  waffen-lss2nco-stg44      1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 40   1  waffen-lssmock-mgun       1=lssah1 2=old1 3=old2
 41   1  waffen-lssmock2-mgun      1=lssah1 2=old1 3=old2
 42   1  waffen-lssmock2nco-g43    1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 43   1  waffen-lssmock2nco-rfl    1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 44   1  waffen-lssmock2nco-smg    1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 45   1  waffen-lssmock2nco-stg44  1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 46   1  waffen-lssmocknco-g43     1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 47   1  waffen-lssmocknco-rfl     1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 48   1  waffen-lssmocknco-smg     1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 49   1  waffen-lssmocknco-stg44   1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
 50   1  waffen-lssnco-g43         1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
```

### 242_variants_human_23

Name: 242 Variants Soldiers 23: waffen-lssnco-rfl .. waffen-reg-stg44-rot
Rows 48, placed objects 199, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  waffen-lssnco-rfl         1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
  2   1  waffen-lssnco-smg         1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
  3   1  waffen-lssnco-stg44       1=lssah1 2=lssah2 3=lssah3 4=old1 5=old2
  4   1  waffen-lsssmock-g43       1=lssah1 2=old1 3=old2
  5   1  waffen-lsssmock-rfl       1=lssah1 2=old1 3=old2
  6   1  waffen-lsssmock-smg       1=lssah1 2=old1 3=old2
  7   1  waffen-lsssmock-stg44     1=lssah1 2=old1 3=old2
  8   1  waffen-lsssmock2-g43      1=lssah1 2=old1 3=old2
  9   1  waffen-lsssmock2-rfl      1=lssah1 2=old1 3=old2
 10   1  waffen-lsssmock2-smg      1=lssah1 2=old1 3=old2
 11   1  waffen-lsssmock2-stg44    1=lssah1 2=old1 3=old2
 12   1  waffen-medic              1=heer_splitter 2=old1 3=old2
 13   1  waffen-officer            1=4var1 2=4var2 3=4var3 4=4var4 5=old1 6=old2
 14   1  waffen-pe-g43             1=old1 2=old2 3=pe1 4=pe2
 15   1  waffen-pe-g43-rot         1=old1 2=old2 3=pe1
 16   1  waffen-pe-mgun            1=old1 2=old2 3=pe1
 17   1  waffen-pe-rfl             1=old1 2=old2 3=pe1 4=pe2
 18   1  waffen-pe-rfl-rot         1=old1 2=old2 3=pe1
 19   1  waffen-pe-smg             1=old1 2=old2 3=pe1 4=pe2
 20   1  waffen-pe-smg-rot         1=old1 2=old2 3=pe1
 21   1  waffen-pe-smock-g43       1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 22   1  waffen-pe-smock-mgun      1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 23   1  waffen-pe-smock-rfl       1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 24   1  waffen-pe-smock-smg       1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 25   1  waffen-pe-smock-stg44     1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 26   1  waffen-pe-smock2-mgun     1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 27   1  waffen-pe-smocknco-g43    1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 28   1  waffen-pe-smocknco-rfl    1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 29   1  waffen-pe-smocknco-smg    1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 30   1  waffen-pe-smocknco-sq     1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 31   1  waffen-pe-smocknco-stg44  1=old1 2=old2 3=pe1 4=pe2 5=pe3 6=pe4
 32   1  waffen-pe-stg44           1=old1 2=old2 3=pe1 4=pe2
 33   1  waffen-pe-stg44-rot       1=old1 2=old2 3=pe1
 34   1  waffen-penco-g43          1=old1 2=old2 3=pe1 4=pe2 5=pe3
 35   1  waffen-penco-rfl          1=old1 2=old2 3=pe1 4=pe2 5=pe3
 36   1  waffen-penco-smg          1=old1 2=old2 3=pe1 4=pe2 5=pe3
 37   1  waffen-penco-sq           1=old1 2=old2 3=pe1 4=pe2 5=pe3
 38   1  waffen-penco-stg44        1=old1 2=old2 3=pe1 4=pe2 5=pe3
 39   1  waffen-pioneer            1=old1 2=old2
 40   1  waffen-reg-g43            1=old1 2=old2 3=ss1
 41   1  waffen-reg-g43-rot        1=old1 2=old2 3=ss1
 42   1  waffen-reg-mgun           1=old1 2=old2 3=ss1
 43   1  waffen-reg-rfl            1=old1 2=old2 3=ss1
 44   1  waffen-reg-rfl-rot        1=old1 2=old2 3=ss1
 45   1  waffen-reg-smg            1=old1 2=old2 3=ss1
 46   1  waffen-reg-smg-rot        1=old1 2=old2 3=ss1
 47   1  waffen-reg-stg44          1=old1 2=old2 3=ss1
 48   1  waffen-reg-stg44-rot      1=old1 2=old2 3=ss1
```

### 243_variants_human_24

Name: 243 Variants Soldiers 24: waffen-reg2-g43 .. waffen-ssvt2nco-g43
Rows 52, placed objects 200, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  waffen-reg2-g43         1=old1 2=old2 3=ss1
  2   1  waffen-reg2-g43-rot     1=old1 2=old2 3=ss1
  3   1  waffen-reg2-mgun        1=old1 2=old2 3=ss1
  4   1  waffen-reg2-rfl         1=old1 2=old2 3=ss1
  5   1  waffen-reg2-rfl-rot     1=old1 2=old2 3=ss1
  6   1  waffen-reg2-smg         1=old1 2=old2 3=ss1
  7   1  waffen-reg2-smg-rot     1=old1 2=old2 3=ss1
  8   1  waffen-reg2-stg44       1=old1 2=old2 3=ss1
  9   1  waffen-reg2-stg44-rot   1=old1 2=old2 3=ss1
 10   1  waffen-reg2nco-g43      1=old1 2=old2 3=ss1
 11   1  waffen-reg2nco-rfl      1=old1 2=old2 3=ss1
 12   1  waffen-reg2nco-smg      1=old1 2=old2 3=ss1
 13   1  waffen-reg2nco-stg44    1=old1 2=old2 3=ss1
 14   1  waffen-regnco-g43       1=old1 2=old2 3=ss1
 15   1  waffen-regnco-rfl       1=old1 2=old2 3=ss1
 16   1  waffen-regnco-smg       1=old1 2=old2 3=ss1
 17   1  waffen-regnco-stg44     1=old1 2=old2 3=ss1
 18   1  waffen-smock-g43        1=old1 2=old2 3=ss1 4=ss2
 19   1  waffen-smock-mgun       1=old1 2=old2 3=ss1 4=ss2
 20   1  waffen-smock-rfl        1=old1 2=old2 3=ss1 4=ss2
 21   1  waffen-smock-stg44      1=old1 2=old2 3=ss1 4=ss2
 22   1  waffen-smock2-g43       1=old1 2=old2 3=ss1 4=ss2
 23   1  waffen-smock2-mgun      1=old1 2=old2 3=ss1 4=ss2
 24   1  waffen-smock2-rfl       1=old1 2=old2 3=ss1 4=ss2
 25   1  waffen-smock2-smg       1=old1 2=old2 3=ss1 4=ss2
 26   1  waffen-smock2-stg44     1=old1 2=old2 3=ss1 4=ss2
 27   1  waffen-smock2nco-g43    1=old1 2=old2 3=ss1 4=ss2
 28   1  waffen-smock2nco-rfl    1=old1 2=old2 3=ss1 4=ss2
 29   1  waffen-smock2nco-smg    1=old1 2=old2 3=ss1 4=ss2
 30   1  waffen-smock2nco-stg44  1=old1 2=old2 3=ss1 4=ss2
 31   1  waffen-smocknco-g43     1=old1 2=old2 3=ss1 4=ss2
 32   1  waffen-smocknco-rfl     1=old1 2=old2 3=ss1 4=ss2
 33   1  waffen-smocknco-stg44   1=old1 2=old2 3=ss1 4=ss2
 34   1  waffen-ssvt-g43         1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
 35   1  waffen-ssvt-g43-rot     1=old1 2=old2 3=ssvt2 4=ssvt3
 36   1  waffen-ssvt-mgun        1=old1 2=old2 3=ssvt1 4=ssvt2
 37   1  waffen-ssvt-rfl         1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
 38   1  waffen-ssvt-rfl-rot     1=old1 2=old2 3=ssvt2 4=ssvt3
 39   1  waffen-ssvt-smg         1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
 40   1  waffen-ssvt-smg-rot     1=old1 2=old2 3=ssvt2 4=ssvt3
 41   1  waffen-ssvt-stg44       1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
 42   1  waffen-ssvt-stg44-rot   1=old1 2=old2 3=ssvt2 4=ssvt3
 43   1  waffen-ssvt2-g43        1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
 44   1  waffen-ssvt2-g43-rot    1=old1 2=old2 3=ssvt2 4=ssvt3
 45   1  waffen-ssvt2-mgun       1=old1 2=old2 3=ssvt1 4=ssvt2
 46   1  waffen-ssvt2-rfl        1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
 47   1  waffen-ssvt2-rfl-rot    1=old1 2=old2 3=ssvt2 4=ssvt3
 48   1  waffen-ssvt2-smg        1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
 49   1  waffen-ssvt2-smg-rot    1=old1 2=old2 3=ssvt2 4=ssvt3
 50   1  waffen-ssvt2-stg44      1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
 51   1  waffen-ssvt2-stg44-rot  1=old1 2=old2 3=ssvt2 4=ssvt3
 52   1  waffen-ssvt2nco-g43     1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
```

### 244_variants_human_25

Name: 244 Variants Soldiers 25: waffen-ssvt2nco-rfl .. waffen-tknco-stg44
Rows 33, placed objects 131, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                 cells
  1   1  waffen-ssvt2nco-rfl    1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
  2   1  waffen-ssvt2nco-smg    1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
  3   1  waffen-ssvt2nco-stg44  1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
  4   1  waffen-ssvtnco-g43     1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
  5   1  waffen-ssvtnco-rfl     1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
  6   1  waffen-ssvtnco-smg     1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
  7   1  waffen-ssvtnco-stg44   1=old1 2=old2 3=ssvt1 4=ssvt2 5=ssvt3
  8   1  waffen-tk-g43          1=old1 2=old2 3=tk1 4=tk2
  9   1  waffen-tk-g43-rot      1=old1 2=old2 3=tk2
 10   1  waffen-tk-mgun         1=old1 2=old2 3=tk1 4=tk2
 11   1  waffen-tk-rfl          1=old1 2=old2 3=tk1 4=tk2
 12   1  waffen-tk-rfl-rot      1=old1 2=old2 3=tk2
 13   1  waffen-tk-smg          1=old1 2=old2 3=tk1 4=tk2
 14   1  waffen-tk-smg-rot      1=old1 2=old2 3=tk2
 15   1  waffen-tk-stg44        1=old1 2=old2 3=tk1 4=tk2
 16   1  waffen-tk-stg44-rot    1=old1 2=old2 3=tk2
 17   1  waffen-tk2-g43         1=old1 2=old2 3=tk1 4=tk2
 18   1  waffen-tk2-g43-rot     1=old1 2=old2 3=tk2
 19   1  waffen-tk2-mgun        1=old1 2=old2 3=tk1 4=tk2
 20   1  waffen-tk2-rfl         1=old1 2=old2 3=tk1 4=tk2
 21   1  waffen-tk2-rfl-rot     1=old1 2=old2 3=tk2
 22   1  waffen-tk2-smg         1=old1 2=old2 3=tk1 4=tk2
 23   1  waffen-tk2-smg-rot     1=old1 2=old2 3=tk2
 24   1  waffen-tk2-stg44       1=old1 2=old2 3=tk1 4=tk2
 25   1  waffen-tk2-stg44-rot   1=old1 2=old2 3=tk2
 26   1  waffen-tk2nco-g43      1=old1 2=old2 3=tk1 4=tk2
 27   1  waffen-tk2nco-rfl      1=old1 2=old2 3=tk1 4=tk2
 28   1  waffen-tk2nco-smg      1=old1 2=old2 3=tk1 4=tk2
 29   1  waffen-tk2nco-stg44    1=old1 2=old2 3=tk1 4=tk2
 30   1  waffen-tknco-g43       1=old1 2=old2 3=tk1 4=tk2
 31   1  waffen-tknco-rfl       1=old1 2=old2 3=tk1 4=tk2
 32   1  waffen-tknco-smg       1=old1 2=old2 3=tk1 4=tk2
 33   1  waffen-tknco-stg44     1=old1 2=old2 3=tk1 4=tk2
```

### 245_variants_land_01

Name: 245 Variants Landscape 01: cobble3 .. stone_af1b
Rows 22, placed objects 177, column pitch 458.4 units (22.9 m), 16 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  cobble3               1=red
  2   1  crater_big            1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  3   1  crater_norm           1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  4   1  crater_norm_land      1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  5   1  crater_norm_land_big  1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  6   1  crater_norm_road      1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  7   1  crater_small          1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  8   1  crater_small_land     1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
  9   1  crater_small_road     1=asphalt 2=grass 3=ground 4=ground3 5=road 6=rock 7=sand 8=sand1 9=sand2 10=snow
 10   1  ditch_tank            1=win 2=win1
 11   1  ditch_tank_side       1=win 2=win1
 12   1  ditch_tank_turn       1=win 2=win1
 13   1  r_side_piece1         1=2 2=3 3=4 4=win
 14   1  r_side_piece2         1=2 2=3 3=4 4=win
 15   1  r_side_piece3         1=2 2=3 3=4 4=win
 16   1  r_side_piece5         1=2 2=3 3=4 4=win
 17   1  r_side_piece6         1=2 2=3 3=4 4=win
 18   1  rock04                1=1 2=2 3=4 4=4a 5=4b 6=win
 19   1  rock05                1=1 2=2 3=4 4=4a 5=4b 6=win
 20   1  rock06                1=1 2=2 3=4 4=4a 5=4b 6=win
 21   1  stone_af1a            1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=2 13=20 14=21 15=22 16=23
                               17=24 18=25 19=26 20=3 21=4 22=5 23=6 24=7 25=8 26=9
 22   1  stone_af1b            1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=2 13=20 14=21 15=22 16=23
                               17=24 18=25 19=26 20=3 21=4 22=5 23=6 24=7 25=8 26=9
```

### 246_variants_land_02

Name: 246 Variants Landscape 02: stone_af1c .. trench_ground_cross
Rows 14, placed objects 197, column pitch 370 units (18.5 m), 20 columns per line, 1 strip.

```
row  st  entity               cells
  1   1  stone_af1c           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=2 13=20 14=21 15=22 16=23
                              17=24 18=25 19=26 20=3 21=4 22=5 23=6 24=7 25=8 26=9
  2   1  stone_af1d           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=2 13=20 14=21 15=22 16=23
                              17=24 18=25 19=26 20=3 21=4 22=5 23=6 24=7 25=8 26=9
  3   1  stone_af1e           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=2 13=20 14=21 15=22 16=23
                              17=24 18=25 19=26 20=3 21=4 22=5 23=6 24=7 25=8 26=9
  4   1  stone_af1g           1=1 2=10 3=11 4=12 5=13 6=14 7=15 8=16 9=17 10=18 11=19 12=2 13=20 14=21 15=22 16=23
                              17=24 18=25 19=26 20=3 21=4 22=5 23=6 24=7 25=8 26=9
  5   1  trench_big           1=grass 2=ground 3=sand 4=snow 5=summer
  6   1  trench_cannon_2_ls   1=1 2=2 3=3 4=4 5=5 6=6 7=win1
  7   1  trench_cannon_2_rs   1=1 2=2 3=3 4=4 5=5 6=6 7=win1
  8   1  trench_cannon_ls     1=1 2=2 3=3 4=4 5=5 6=6 7=win1
  9   1  trench_cannon_rs     1=1 2=2 3=3 4=4 5=5 6=6 7=win1
 10   1  trench_ground        1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 11   1  trench_ground2       1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 12   1  trench_ground2_1_5   1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 13   1  trench_ground_1_5    1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 14   1  trench_ground_cross  1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
```

### 247_variants_land_03

Name: 247 Variants Landscape 03: trench_ground_cross_1_5 .. trench_incline_01
Rows 17, placed objects 196, column pitch 370 units (18.5 m), 20 columns per line, 1 strip.

```
row  st  entity                   cells
  1   1  trench_ground_cross_1_5  1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
  2   1  trench_ground_exit2      1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
  3   1  trench_ground_exit2_1_5  1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
  4   1  trench_ground_exp        1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
  5   1  trench_ground_exp2       1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
  6   1  trench_ground_exp2_1_5   1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
  7   1  trench_ground_exp3       1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
  8   1  trench_ground_exp3_1_5   1=1 2=2 3=3 4=5 5=6 6=8 7=win 8=win3
  9   1  trench_ground_exp_1_5    1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 10   1  trench_ground_mgun       1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 11   1  trench_ground_mgun_1_5   1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 12   1  trench_ground_t          1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 13   1  trench_ground_t_1_5      1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 14   1  trench_ground_turn       1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 15   1  trench_ground_turn2      1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 16   1  trench_ground_turn_1_5   1=1 2=2 3=3 4=4 5=5 6=6 7=8 8=9 9=win 10=win2 11=win3 12=win4
 17   1  trench_incline_01        1=1 2=3 3=9 4=win 5=win1 6=win2 7=win3 8=win4
```

### 248_variants_land_04

Name: 248 Variants Landscape 04: trench_lie_1 .. tunnel
Rows 13, placed objects 75, column pitch 370 units (18.5 m), 20 columns per line, 1 strip.

```
row  st  entity            cells
  1   1  trench_lie_1      1=grass 2=ground 3=sand 4=snow 5=summer
  2   1  trench_low        1=grass 2=ground 3=sand 4=snow 5=summer
  3   1  trench_low2       1=grass 2=ground 3=sand 4=snow 5=summer
  4   1  trench_low_exit   1=grass 2=ground 3=sand 4=snow 5=summer
  5   1  trench_low_turn   1=grass 2=ground 3=sand 4=snow 5=summer
  6   1  trench_sit_1      1=grass 2=ground 3=sand 4=snow 5=summer
  7   1  trench_sit_2      1=grass 2=ground 3=sand 4=snow 5=summer
  8   1  trench_tank       1=1 2=2 3=3 4=4 5=5 6=6 7=win1
  9   1  trench_tank_2_ls  1=1 2=2 3=3 4=4 5=5 6=6 7=win1
 10   1  trench_tank_2_rs  1=1 2=2 3=3 4=4 5=5 6=6 7=win1
 11   1  trench_tank_ls    1=1 2=2 3=3 4=4 5=5 6=6 7=win1
 12   1  trench_tank_rs    1=1 2=2 3=3 4=4 5=5 6=6 7=win1
 13   1  tunnel            1=grass 2=ground 3=sand 4=snow 5=summer
```

### 249_variants_weapon_01

Name: 249 Variants Weapons 01: balloon_roks2 .. winchester_model_12
Rows 65, placed objects 74, column pitch 160 units (8 m), 48 columns per line, 2 strips.

```
row  st  entity               cells
  1   1  balloon_roks2        1=1 2=2 3=41 4=42 5=bo4
  2   1  balloon_roks3        1=1 2=2 3=41 4=42 5=bo4
  3   1  bar                  1=a
  4   1  besa                 1=a
  5   1  boyes                1=a
  6   1  bren                 1=a
  7   1  browningm1919a4      1=a
  8   1  browningm1919a6      1=a
  9   1  colt                 1=a
 10   1  de_lisle             1=a
 11   1  dp27                 1=a
 12   1  ds39                 1=a
 13   1  dt29                 1=a
 14   1  fg42                 1=a
 15   1  g43                  1=a
 16   1  g43_scope            1=a
 17   1  garand               1=a
 18   1  gewehrgranatgerat    1=a
 19   1  grenade_m24x5        1=a
 20   1  grenade_m39          1=a
 21   1  grenade_rg42x3       1=a
 22   1  hdm_oss              1=a
 23   1  johnsonrifle         1=a
 24   1  lee_enfield_mk3      1=a
 25   1  lee_enfield_mk3_g    1=a
 26   1  lee_enfield_mk3_s    1=a
 27   1  lewis_gun            1=a
 28   1  luger                1=a
 29   1  m18rr                1=a
 30   1  m1903                1=a
 31   1  m1903a4              1=a
 32   1  m1941lmg             1=a
 33   1  m1_carbine           1=a
 34   1  m3a                  1=a
 35   1  mauzer               1=a
 36   1  mauzer_s             1=a
 37   1  maxim_1910-30        1=camo 2=wehrmacht
 38   1  maxim_inv            1=fin
 39   1  maximi_fin           1=fin
 40   1  mg34                 1=a
 41   1  mg42                 1=a
 42   1  mki_revolver         1=a
 43   1  mosin                1=a
 44   1  mosin_s              1=a
 45   1  mp28                 1=a
 46   1  mp28_50              1=a
 47   1  mp3008               1=a
 48   1  mp40                 1=a
 49   1  muffledpistol        1=a
 50   1  nagan                1=a
 51   2  nagan_pb             1=a
 52   2  pps43                1=a
 53   2  ppsh                 1=a
 54   2  ppsh41               1=a
 55   2  ptrd                 1=a
 56   2  ptrs                 1=a
 57   2  pzb39                1=a
 58   2  sg44                 1=a
 59   2  sks_45               1=a
 60   2  sten_mkiii           1=a
 61   2  sten_mkv             1=a
 62   2  sten_mkv_silencer    1=a
 63   2  svt40                1=a
 64   2  thompson             1=a
 65   2  winchester_model_12  1=a
```

### 250_variants_weapon_caution_01

Name: 250 CAUTION variants Weapons 01: browning_wz_30 .. schwarzlose_m07_24
Rows 10, placed objects 177, column pitch 252.2 units (12.6 m), 30 columns per line, 1 strip.

```
row  st  entity              cells
  1   1  browning_wz_30      1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                             11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                             20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                             29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                             37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun
                             42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa
                             50=vert_olive 51=ww1camo 52=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  flak41_88           1=1 2=2
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  3   1  granatnik_wz_36     1=h
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  4   1  m1_carbine_2        1=a
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  5   1  mac_1924_29         1=black_olive 2=bo4 3=bo42 4=camo14 5=d 6=france 7=japan 8=olivgrun
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  6   1  maxim_mg_08         1=camo 2=wehrmacht
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  7   1  mg_08               1=camo 2=wehrmacht
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  8   1  mortar_rm_40        1=1 2=2 3=41 4=42 5=bo4
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  9   1  schwarzlose_m07_12  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                             11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                             20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                             29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                             37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun
                             42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa
                             50=vert_olive 51=ww1camo 52=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 10   1  schwarzlose_m07_24  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                             11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                             20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green 28=desert
                             29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary 35=hungary1 36=japan
                             37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab 41=olivgrun
                             42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa
                             50=vert_olive 51=ww1camo 52=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 251_variants_ammo_01

Name: 251 Variants Ammo 01: shell_fg_75_kwk42 .. shell_fg_75_kwk42
Rows 1, placed objects 2, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity             cells
  1   1  shell_fg_75_kwk42  1=camo 2=wehrmacht
```

### 252_variants_ammo_caution_01

Name: 252 CAUTION variants Ammo 01: eng_shell_114_sm .. fin_shell_114_sr
Rows 5, placed objects 180, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                        cells
  1   1  eng_shell_114_sm              1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2
                                       10=camo1 11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16
                                       18=camo2 19=camo3 20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d
                                       27=dark_olive_green 28=desert 29=dunkelgelb 30=feldgrau 31=fin 32=france
                                       33=gelbbraun 34=hungary 35=hungary1 36=japan 37=matt_dark_olive 38=metall
                                       39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau 43=pol 44=rezina
                                       45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive 51=ww1camo
                                       52=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  eng_shell_114_sr              1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2
                                       10=camo1 11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16
                                       18=camo2 19=camo3 20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d
                                       27=dark_olive_green 28=desert 29=dunkelgelb 30=feldgrau 31=fin 32=france
                                       33=gelbbraun 34=hungary 35=hungary1 36=japan 37=matt_dark_olive 38=metall
                                       39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau 43=pol 44=rezina
                                       45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive 51=ww1camo
                                       52=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  3   1  eng_shell_152mm_bl_6-inch_fg  1=anthrazitgrau 2=bo4 3=bo40 4=bo41 5=bo42 6=camo2 7=camo6 8=camo7 9=camo8
                                       10=desert 11=panzergrau 12=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  4   1  eng_shell_152mm_bl_6-inch_sm  1=anthrazitgrau 2=bo4 3=bo40 4=bo41 5=bo42 6=camo2 7=camo6 8=camo7 9=camo8
                                       10=desert 11=panzergrau 12=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  5   1  fin_shell_114_sr              1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2
                                       10=camo1 11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16
                                       18=camo2 19=camo3 20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d
                                       27=dark_olive_green 28=desert 29=dunkelgelb 30=feldgrau 31=fin 32=france
                                       33=gelbbraun 34=hungary 35=hungary1 36=japan 37=matt_dark_olive 38=metall
                                       39=middle_bronze_green 40=olive_drab 41=olivgrun 42=panzergrau 43=pol 44=rezina
                                       45=rkka 46=sandbraun 47=sandgrau 48=sandyellow 49=usa 50=vert_olive 51=ww1camo
                                       52=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 253_variants_ammo_caution_02

Name: 253 CAUTION variants Ammo 02: hun_ammo_mortar81_fg .. v2_a4_rocket
Rows 5, placed objects 162, column pitch 463 units (23.2 m), 16 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  hun_ammo_mortar81_fg  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                               11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                               20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green
                               28=desert 29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary
                               35=hungary1 36=japan 37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab
                               41=olivgrun 42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau
                               48=sandyellow 49=usa 50=vert_olive 51=ww1camo 52=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  hun_ammo_mortar81_he  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                               11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                               20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green
                               28=desert 29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary
                               35=hungary1 36=japan 37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab
                               41=olivgrun 42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau
                               48=sandyellow 49=usa 50=vert_olive 51=ww1camo 52=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  3   1  hun_ammo_mortar81_sm  1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                               11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                               20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green
                               28=desert 29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary
                               35=hungary1 36=japan 37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab
                               41=olivgrun 42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau
                               48=sandyellow 49=usa 50=vert_olive 51=ww1camo 52=winter
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  4   1  shell_fg_75_lg40      1=camo 2=wehrmacht
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  5   1  v2_a4_rocket          1=1 2=2 3=3 4=4
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 254_variants_equip_01

Name: 254 Variants Equipment 01: beret_eng .. helmet_airborne_usa2
Rows 43, placed objects 196, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                cells
  1   1  beret_eng             1=3 2=4
  2   1  beret_sas             1=3 2=4
  3   1  cap1_ger              1=d
  4   1  cap1_rus              1=1 2=2 3=w10 4=w11 5=w12 6=w3 7=w4 8=w5 9=w6 10=w7 11=w8 12=w9
  5   1  cap2_rus              1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
  6   1  cap_eng               1=d
  7   1  cap_eng_afr           1=d
  8   1  cap_fin_m36           1=1 2=2 3=w10 4=w11 5=w12 6=w3 7=w4 8=w5 9=w6 10=w7 11=w8 12=w9
  9   1  cap_fin_m36_officer   1=1 2=2 3=w10 4=w11 5=w12 6=w3 7=w4 8=w5 9=w6 10=w7 11=w8 12=w9
 10   1  fieldcap1_fin         1=1 2=2 3=w10 4=w11 5=w12 6=w3 7=w4 8=w5 9=w6 10=w7 11=w8 12=w9
 11   1  fieldcap1_rus         1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
 12   1  fieldcap2_ger         1=1 2=d
 13   1  fieldcap2_hun         1=1
 14   1  fieldcap2_rus         1=1
 15   1  fieldcap3_hun         1=1
 16   1  fieldcap_ger          1=1 2=d
 17   1  fieldcap_rus          1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
 18   1  helm_eich             1=1
 19   1  helmet1_eng           1=1 2=3 3=d
 20   1  helmet1_eng_w         1=1 2=d
 21   1  helmet1_fin           1=est
 22   1  helmet1_ger           1=1 2=4 3=5 4=d
 23   1  helmet1_hun           1=1
 24   1  helmet1_jap           1=1
 25   1  helmet1_jap_w         1=1
 26   1  helmet1_rom           1=1 2=anthrazitgrau 3=black_olive 4=bo4 5=bo40 6=bo41 7=bo42 8=bo4_1 9=bo4_2 10=camo1
                               11=camo10 12=camo11 13=camo12 14=camo13 15=camo14 16=camo15 17=camo16 18=camo2 19=camo3
                               20=camo4 21=camo5 22=camo6 23=camo7 24=camo8 25=camo9 26=d 27=dark_olive_green
                               28=desert 29=dunkelgelb 30=feldgrau 31=fin 32=france 33=gelbbraun 34=hungary
                               35=hungary1 36=japan 37=matt_dark_olive 38=metall 39=middle_bronze_green 40=olive_drab
                               41=olivgrun 42=panzergrau 43=pol 44=rezina 45=rkka 46=sandbraun 47=sandgrau
                               48=sandyellow 49=usa 50=vert_olive 51=ww1camo 52=winter
 27   1  helmet1_rus           1=1
 28   1  helmet1_rus_w         1=1
 29   1  helmet1_usa           1=1 2=3 3=4 4=d
 30   1  helmet2_eng           1=1 2=d
 31   1  helmet2_ger           1=1 2=d
 32   1  helmet2_hun           1=1
 33   1  helmet2_jap           1=1
 34   1  helmet2_rus           1=1
 35   1  helmet2_usa           1=1 2=d
 36   1  helmet3_ger           1=1 2=3 3=4 4=5 5=d 6=goroh 7=goroh1
 37   1  helmet3_jap           1=1
 38   1  helmet4_ger           1=1 2=d
 39   1  helmet4_usa           1=1 2=d
 40   1  helmet5_ger           1=1 2=d
 41   1  helmet6_ger           1=1 2=d
 42   1  helmet_airborne_usa   1=1 2=d
 43   1  helmet_airborne_usa2  1=1 2=d
```

### 255_variants_equip_02

Name: 255 Variants Equipment 02: helmet_fin_m16 .. winterhat
Rows 39, placed objects 169, column pitch 160 units (8 m), 48 columns per line, 1 strip.

```
row  st  entity                        cells
  1   1  helmet_fin_m16                1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
  2   1  helmet_fin_m38                1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
  3   1  helmet_fin_m40                1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
  4   1  helmet_ger_afr                1=5
  5   1  helmet_ger_gray_ss            1=4 2=5 3=d
  6   1  helmet_ger_m38                1=1 2=d 3=w10 4=w11 5=w12 6=w3 7=w4 8=w5 9=w6 10=w7 11=w8 12=w9
  7   1  helmet_ger_m40                1=1 2=d
  8   1  helmet_ger_m40_grass          1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
  9   1  helmet_ger_m40_ss             1=1 2=d 3=d10 4=d11 5=d12 6=d3 7=d4 8=d5 9=d6 10=d7 11=d8 12=d9 13=w10 14=w11
                                       15=w12 16=w3 17=w4 18=w5 19=w6 20=w7 21=w8 22=w9
 10   1  helmet_ger_medic              1=1 2=d
 11   1  helmet_ger_oak_leaf_b_autumn  1=1 2=2
 12   1  helmet_ger_platane_autumn     1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
 13   1  helmet_ger_ss                 1=1 2=21 3=22
 14   1  helmet_ger_ss2                1=1 2=2 3=21 4=22
 15   1  helmet_ger_w1                 1=5
 16   1  helmet_heer_camo_mix          1=camo1 2=camo2
 17   1  helmet_ita_m33                1=d
 18   1  helmet_ita_m33_alpini         1=d
 19   1  helmet_ita_m33_bersaglieri    1=d
 20   1  helmet_ita_m33_clean          1=d
 21   1  helmet_jap                    1=1
 22   1  helmet_novice                 1=1 2=d
 23   1  helmet_paratrooper            1=1 2=d
 24   1  helmet_usa_w                  1=1 2=d
 25   1  ita_pack2                     1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
 26   1  jap_army_helmet1              1=rs
 27   1  jap_army_helmet2              1=china
 28   1  jap_army_helmet2_net          1=china
 29   1  jap_army_helmet3              1=rs
 30   1  jap_army_helmet5              1=rs
 31   1  japarmy_officer_cap1          1=testgarrisoncap
 32   1  radioman_hat                  1=1 2=d
 33   1  rw_cap                        1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
 34   1  tank_cap1_ger                 1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
 35   1  tankhelmet_usa                1=1 2=d
 36   1  usmc-cap1                     1=1 2=d
 37   1  waffen_fieldcap_camo          1=ssvt2 2=ssvt3
 38   1  warden_furcap                 1=1
 39   1  winterhat                     1=1
```

### 256_variants_equip_caution_01

Name: 256 CAUTION variants Equipment 01: ammo_holster .. radioman_hat2
Rows 30, placed objects 109, column pitch 100 units (5 m), 77 columns per line, 1 strip.

```
row  st  entity                  cells
  1   1  ammo_holster            1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  2   1  budionovka              1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  3   1  cap4_rus                1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  4   1  cap_ita_bus_officer     1=d
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  5   1  cap_ita_bustina         1=d
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  6   1  cha_helmet              1=dead
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  7   1  cha_oficer_cap29        1=dead
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  8   1  fieldcap1_hun           1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
  9   1  fieldcap_rus2           1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 10   1  fieldcap_rus_39         1=1 2=w10 3=w11 4=w12 5=w3 6=w4 7=w5 8=w6 9=w7 10=w8 11=w9
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 11   1  helmet1_est             1=est
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 12   1  helmet1_fra_medic       1=1 2=d
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 13   1  helmet1_grc             1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 14   1  helmet5_eng             1=1 2=d
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 15   1  helmet_ger_m40_clean    1=1 2=d 3=d10 4=d11 5=d12 6=d3 7=d4 8=d5 9=d6 10=d7 11=d8 12=d9 13=w10 14=w11 15=w12
                                 16=w3 17=w4 18=w5 19=w6 20=w7 21=w8 22=w9
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 16   1  helmet_ger_m40_lw       1=1 2=d 3=d10 4=d11 5=d12 6=d3 7=d4 8=d5 9=d6 10=d7 11=d8 12=d9 13=w10 14=w11 15=w12
                                 16=w3 17=w4 18=w5 19=w6 20=w7 21=w8 22=w9
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 17   1  helmet_ger_m40_ss2      1=1 2=2
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 18   1  helmet_rus_36           1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 19   1  helmet_sov              1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 20   1  helmet_sov_m            1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 21   1  helmet_usa_marine       1=2 2=d
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 22   1  helmet_usa_net          1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 23   1  mask_ger_afr            1=d
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 24   1  pilothelmet_eng         1=1 2=d
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 25   1  pol_fieldcap_wz37       1=tropical
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 26   1  pol_fieldcap_wz37radio  1=tropical
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 27   1  pol_helmet_adriana      1=bw
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 28   1  radiocap_hun            1=1
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 29   1  radioman_hat1           1=1 2=d
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
 30   1  radioman_hat2           1=1 2=d
     caution: load error "No Stuff found ... (may lead to crash)" in the wave23 sweep; editor load passed, picking it
              up untested [T]
```

### 257_variants_service_caution_01

Name: 257 CAUTION variants Service helpers 01: ammo_box_axm_art_xx .. flag_point
Rows 19, placed objects 179, column pitch 246.5 units (12.3 m), 31 columns per line, 1 strip.

```
row  st  entity                   cells
  1   1  ammo_box_axm_art_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
  2   1  ammo_box_axm_inf_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
  3   1  ammo_box_axm_special_xx  1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
  4   1  ammo_box_eng_art_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
  5   1  ammo_box_eng_inf_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
  6   1  ammo_box_eng_special_xx  1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
  7   1  ammo_box_ger_art_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
  8   1  ammo_box_ger_inf_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
  9   1  ammo_box_ger_special_xx  1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 10   1  ammo_box_jap_art_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 11   1  ammo_box_jap_inf_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 12   1  ammo_box_jap_special_xx  1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 13   1  ammo_box_rus_art_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 14   1  ammo_box_rus_inf_xx      1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 15   1  ammo_box_rus_special_xx  1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 16   1  ammo_box_us_art_xx       1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 17   1  ammo_box_us_inf_xx       1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 18   1  ammo_box_us_special_xx   1=3 2=3a 3=win1 4=win2
     caution: service helper: check its use before placing [I]
 19   1  flag_point               1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies
                                  7=allies_bul 8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra
                                  13=allies_ger 14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap
                                  19=allies_nkr 20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus
                                  24=allies_usa 25=ax_ger_bul 26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita
                                  30=ax_ger_rom 31=axis 32=axis_jap 33=axis_realistic 34=bul 35=bul_inf_div
                                  36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div 40=chn_storm_div
                                  41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                                  47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div
                                  53=fin_storm_div 54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div
                                  58=fra_tank_div 59=gbr 60=ger 61=ger2 62=ger_inf_div 63=ger_ss 64=ger_storm_div
                                  65=ger_tank_div 66=grc 67=grc_inf_div 68=grc_storm_div 69=grc_tank_div 70=hun
                                  71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita 75=ita_inf_div
                                  76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                                  81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol
                                  87=pol_inf_div 88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div
                                  92=rom_storm_div 93=rom_tank_div 94=rup 95=rus 96=rus_inf_div 97=rus_storm_div
                                  98=rus_tank_div 99=team_a 100=team_b 101=team_c 102=team_d 103=usa 104=usa_inf_div
                                  105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 258_variants_service_caution_02

Name: 258 CAUTION variants Service helpers 02: flag_point_1 .. flag_point_1
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  flag_point_1  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                       8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                       14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                       20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                       26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                       33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                       40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                       47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                       54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                       62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                       68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                       75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                       81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                       88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                       95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                       102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 259_variants_service_caution_03

Name: 259 CAUTION variants Service helpers 03: flag_point_10 .. flag_point_10
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  flag_point_10  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                        8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                        14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                        20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                        26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                        33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                        40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                        47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                        54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                        62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                        68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                        75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                        81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                        88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                        95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                        102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 260_variants_service_caution_04

Name: 260 CAUTION variants Service helpers 04: flag_point_11 .. flag_point_11
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  flag_point_11  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                        8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                        14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                        20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                        26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                        33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                        40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                        47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                        54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                        62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                        68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                        75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                        81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                        88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                        95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                        102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 261_variants_service_caution_05

Name: 261 CAUTION variants Service helpers 05: flag_point_12 .. flag_point_12
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  flag_point_12  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                        8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                        14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                        20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                        26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                        33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                        40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                        47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                        54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                        62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                        68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                        75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                        81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                        88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                        95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                        102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 262_variants_service_caution_06

Name: 262 CAUTION variants Service helpers 06: flag_point_13 .. flag_point_13
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  flag_point_13  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                        8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                        14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                        20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                        26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                        33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                        40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                        47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                        54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                        62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                        68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                        75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                        81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                        88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                        95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                        102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 263_variants_service_caution_07

Name: 263 CAUTION variants Service helpers 07: flag_point_14 .. flag_point_14
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  flag_point_14  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                        8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                        14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                        20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                        26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                        33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                        40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                        47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                        54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                        62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                        68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                        75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                        81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                        88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                        95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                        102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 264_variants_service_caution_08

Name: 264 CAUTION variants Service helpers 08: flag_point_15 .. flag_point_15
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  flag_point_15  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                        8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                        14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                        20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                        26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                        33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                        40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                        47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                        54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                        62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                        68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                        75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                        81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                        88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                        95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                        102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 265_variants_service_caution_09

Name: 265 CAUTION variants Service helpers 09: flag_point_16 .. flag_point_16
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  flag_point_16  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                        8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                        14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                        20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                        26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                        33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                        40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                        47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                        54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                        62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                        68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                        75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                        81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                        88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                        95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                        102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 266_variants_service_caution_10

Name: 266 CAUTION variants Service helpers 10: flag_point_17 .. flag_point_17
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity         cells
  1   1  flag_point_17  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                        8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                        14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                        20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                        26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                        33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                        40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                        47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                        54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                        62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                        68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                        75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                        81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                        88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                        95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                        102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 267_variants_service_caution_11

Name: 267 CAUTION variants Service helpers 11: flag_point_2 .. flag_point_2
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  flag_point_2  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                       8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                       14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                       20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                       26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                       33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                       40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                       47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                       54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                       62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                       68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                       75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                       81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                       88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                       95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                       102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 268_variants_service_caution_12

Name: 268 CAUTION variants Service helpers 12: flag_point_3 .. flag_point_3
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  flag_point_3  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                       8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                       14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                       20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                       26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                       33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                       40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                       47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                       54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                       62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                       68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                       75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                       81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                       88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                       95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                       102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 269_variants_service_caution_13

Name: 269 CAUTION variants Service helpers 13: flag_point_4 .. flag_point_4
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  flag_point_4  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                       8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                       14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                       20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                       26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                       33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                       40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                       47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                       54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                       62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                       68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                       75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                       81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                       88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                       95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                       102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 270_variants_service_caution_14

Name: 270 CAUTION variants Service helpers 14: flag_point_5 .. flag_point_5
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  flag_point_5  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                       8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                       14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                       20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                       26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                       33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                       40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                       47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                       54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                       62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                       68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                       75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                       81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                       88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                       95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                       102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 271_variants_service_caution_15

Name: 271 CAUTION variants Service helpers 15: flag_point_6 .. flag_point_6
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  flag_point_6  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                       8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                       14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                       20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                       26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                       33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                       40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                       47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                       54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                       62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                       68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                       75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                       81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                       88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                       95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                       102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 272_variants_service_caution_16

Name: 272 CAUTION variants Service helpers 16: flag_point_7 .. flag_point_7
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  flag_point_7  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                       8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                       14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                       20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                       26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                       33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                       40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                       47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                       54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                       62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                       68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                       75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                       81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                       88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                       95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                       102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 273_variants_service_caution_17

Name: 273 CAUTION variants Service helpers 17: flag_point_8 .. flag_point_8
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  flag_point_8  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                       8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                       14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                       20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                       26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                       33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                       40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                       47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                       54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                       62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                       68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                       75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                       81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                       88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                       95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                       102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 274_variants_service_caution_18

Name: 274 CAUTION variants Service helpers 18: flag_point_9 .. flag_point_9
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity        cells
  1   1  flag_point_9  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                       8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                       14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                       20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa 25=ax_ger_bul
                       26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap
                       33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                       40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng
                       47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div
                       54=fin_tank_div 55=fra 56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2
                       62=ger_inf_div 63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div
                       68=grc_storm_div 69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                       75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                       81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol 87=pol_inf_div
                       88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup
                       95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c
                       102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 275_variants_service_caution_19

Name: 275 CAUTION variants Service helpers 19: flag_point_frontlines .. flag_point_frontlines
Rows 1, placed objects 107, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity                 cells
  1   1  flag_point_frontlines  1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies 7=allies_bul
                                8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra 13=allies_ger
                                14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita 18=allies_jap 19=allies_nkr
                                20=allies_pol 21=allies_realistic 22=allies_rom 23=allies_rus 24=allies_usa
                                25=ax_ger_bul 26=ax_ger_fin 27=ax_ger_ger2 28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom
                                31=axis 32=axis_jap 33=axis_realistic 34=bul 35=bul_inf_div 36=bul_storm_div
                                37=bul_tank_div 38=chn 39=chn_inf_div 40=chn_storm_div 41=chn_tank_div 42=dut
                                43=dut_inf_div 44=dut_storm_div 45=dut_tank_div 46=eng 47=eng_inf_div 48=eng_storm_div
                                49=eng_tank_div 50=enp 51=fin 52=fin_inf_div 53=fin_storm_div 54=fin_tank_div 55=fra
                                56=fra_inf_div 57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2 62=ger_inf_div
                                63=ger_ss 64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div 68=grc_storm_div
                                69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                                75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div 80=jap_storm_div
                                81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div 85=nkr_tank_div 86=pol
                                87=pol_inf_div 88=pol_storm_div 89=pol_tank_div 90=rom 91=rom_inf_div 92=rom_storm_div
                                93=rom_tank_div 94=rup 95=rus 96=rus_inf_div 97=rus_storm_div 98=rus_tank_div
                                99=team_a 100=team_b 101=team_c 102=team_d 103=usa 104=usa_inf_div 105=usa_storm_div
                                106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
```

### 276_variants_service_caution_20

Name: 276 CAUTION variants Service helpers 20: flag_slave .. skirmish_flag_30_jeep
Rows 13, placed objects 193, column pitch 320 units (16 m), 24 columns per line, 1 strip.

```
row  st  entity                     cells
  1   1  flag_slave                 1=al_eng_fra 2=al_eng_grc 3=al_pacific 4=al_usa_eng 5=al_usa_fra 6=allies
                                    7=allies_bul 8=allies_chn 9=allies_dut 10=allies_eng 11=allies_fin 12=allies_fra
                                    13=allies_ger 14=allies_ger2 15=allies_grc 16=allies_hun 17=allies_ita
                                    18=allies_jap 19=allies_nkr 20=allies_pol 21=allies_realistic 22=allies_rom
                                    23=allies_rus 24=allies_usa 25=ax_ger_bul 26=ax_ger_fin 27=ax_ger_ger2
                                    28=ax_ger_hun 29=ax_ger_ita 30=ax_ger_rom 31=axis 32=axis_jap 33=axis_realistic
                                    34=bul 35=bul_inf_div 36=bul_storm_div 37=bul_tank_div 38=chn 39=chn_inf_div
                                    40=chn_storm_div 41=chn_tank_div 42=dut 43=dut_inf_div 44=dut_storm_div
                                    45=dut_tank_div 46=eng 47=eng_inf_div 48=eng_storm_div 49=eng_tank_div 50=enp
                                    51=fin 52=fin_inf_div 53=fin_storm_div 54=fin_tank_div 55=fra 56=fra_inf_div
                                    57=fra_storm_div 58=fra_tank_div 59=gbr 60=ger 61=ger2 62=ger_inf_div 63=ger_ss
                                    64=ger_storm_div 65=ger_tank_div 66=grc 67=grc_inf_div 68=grc_storm_div
                                    69=grc_tank_div 70=hun 71=hun_inf_div 72=hun_storm_div 73=hun_tank_div 74=ita
                                    75=ita_inf_div 76=ita_storm_div 77=ita_tank_div 78=jap 79=jap_inf_div
                                    80=jap_storm_div 81=jap_tank_div 82=nkr 83=nkr_inf_div 84=nkr_storm_div
                                    85=nkr_tank_div 86=pol 87=pol_inf_div 88=pol_storm_div 89=pol_tank_div 90=rom
                                    91=rom_inf_div 92=rom_storm_div 93=rom_tank_div 94=rup 95=rus 96=rus_inf_div
                                    97=rus_storm_div 98=rus_tank_div 99=team_a 100=team_b 101=team_c 102=team_d
                                    103=usa 104=usa_inf_div 105=usa_storm_div 106=usa_tank_div 107=usp
     caution: service helper: check its use before placing [I]
  2   1  para_ammo                  1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3
     caution: service helper: check its use before placing [I]
  3   1  para_ammo_empty            1=1 2=1a 3=1b 4=1c 5=2 6=2a 7=2b 8=2c 9=3
     caution: service helper: check its use before placing [I]
  4   1  pointer                    1=1 2=2
     caution: service helper: check its use before placing [I]
  5   1  skirmish_bonus_pointer     1=1 2=2
     caution: service helper: check its use before placing [I]
  6   1  skirmish_flag              1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
  7   1  skirmish_flag_15_bonus     1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
  8   1  skirmish_flag_15_tank      1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
  9   1  skirmish_flag_20_victory   1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
 10   1  skirmish_flag_250_victory  1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
 11   1  skirmish_flag_30_defence   1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
 12   1  skirmish_flag_30_infantry  1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
 13   1  skirmish_flag_30_jeep      1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
```

### 277_variants_service_caution_21

Name: 277 CAUTION variants Service helpers 21: skirmish_flag_30_special .. skirmish_pointer
Rows 7, placed objects 50, column pitch 200 units (10 m), 38 columns per line, 1 strip.

```
row  st  entity                    cells
  1   1  skirmish_flag_30_special  1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
  2   1  skirmish_flag_30_tank     1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
  3   1  skirmish_flag_5_heavy     1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
  4   1  skirmish_flag_5_rocket    1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
  5   1  skirmish_flag_5_victory   1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
  6   1  skirmish_flag_victory     1=blue 2=eng 3=ger 4=ger2 5=jap 6=red 7=rus 8=usa
     caution: service helper: check its use before placing [I]
  7   1  skirmish_pointer          1=1 2=2
     caution: service helper: check its use before placing [I]
```

### 278_variants_other_01

Name: 278 Variants Other 01: chicken .. chicken
Rows 1, placed objects 2, column pitch 320 units (16 m), 24 columns per line, 1 strip.

```
row  st  entity   cells
  1   1  chicken  1=1 2=2
```


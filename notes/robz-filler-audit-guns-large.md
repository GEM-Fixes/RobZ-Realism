# RobZ Realism 1.31.0: filler audit, part guns-large (gun shells above 76.2 mm, all mortar bombs)

Date:      2026-11-29
Scope:     every gun-fired shell above 76.2 mm under resource/set/stuff/shell/ (tank, AT, field, AA guns,
           howitzers, heavy siege guns), and every mortar bomb under resource/set/stuff/reactive/
           (mortar50/60/81/90/107/120, mortar150, 290 mm Petard, 60 cm Karl, 38 cm Sturmtiger).
           HE, HEAT and the AP filler class. Smoke and WP shells carry no filler number in the mod and
           were not audited. Not covered: guns-small (up to 76.2 mm) and other (rockets, grenades, mines,
           launchers, bombs). Sturmtiger is a rocket-assisted mortar: audited here, may also be in "other".
Method:    read-only. Order used: mods, then base game Gates of Hell (GoH), then sources (web).
           Nothing was run in the game. Tags: [V] read in a file, [I] inferred.
Counts:    OFF 12 rows (13 files) | differs on purpose 1 | no reference found 8 rows |
           checked and fine 51 rows | unused duplicate files 14 (listed, not judged)

## 1. The convention (what the number means)

- The filler number is NOT a mass. It is an "explosive energy" value the author set by hand from the
  real filler mass in kg, per macro tier. [V] design tables in shell/.presets lines 69-116 and in
  "tings to do.txt" lines 632-713 (mortar, 150 mm+ and gun tables, kg -> value -> macro).
- Tiers and the author's mass range [V]: fg 0.78-1.06 kg, fg_medium (also fg_medium_v2/_v3 for mortars)
  2.03-4.25 kg, fg_heavy 4.9-8.6 kg, fg_maximum 12.6-58.7 kg, fg_minimum (mortars) 0.41-0.67 kg.
  Custom inline blocks (Karl, Sturmtiger, Petard, 210 mm ita): "E = highest energy" is the value.
- Mass to value, least-squares lines through the author's own points [I] (calc.js in the scratch folder):
    fg         value = 3.58 + 2.11 x kg   (every author point within 2.2 %)
    fg_medium  value = 4.64 + 0.79 x kg   (within 2.1 %)
    fg_heavy   value = 3.31 + 1.72 x kg   (within 1.3 %)
    fg_minimum value = 2.10 + 2.06 x kg   (same line as the guns-small note)
    fg_maximum piecewise between the author points (12.64/21, 15.36/24.1, 16.46/26, 17.35/28,
               33.6/38, 58.7/42)
  A mass that falls in the gap between two tiers (1.06-2.03 kg) is converted along the author's curve
  between the tier ends (1.06 kg = 5.7, 2.03 kg = 6.2). [I]
- heat_dmg (HEAT): not in the design table. Every large HEAT copies the HE value of its gun. Converted
  with the same lines as HE. [I]
- AP filler class: large AP shells carry only the tags shell_big / shell_verybig / shell_maximum. There
  is no *_no_filler split above 76 mm (the split exists only for shell_small and shell_medium,
  set/interaction_entity/tank/tank_*.inc lines 246 and 429). [V]
- MACROS.md, BALANCE.md, CHANGES.md and notes/ say nothing about fillers of large shells. [V]

Tolerance: 10 % of the converted reference. The mod's step is 0.1 (1-2 % at these values), so 10 % is
the larger and was used.

GoH key: `("he_level_N" weight(kg) filler(kg))` in GoH resource/gamelogic.pak set/stuff/shell/*.ammo and
set/stuff/mortar/*.ammo. [V]
Mods used (all GoH workshop, same filler() key): Valour for GoH (2537987794: game-wide paks
britain/fra/hun/ita/jap), Project Realism (3659617668, game.pak), ROBBIE Z for GoH (3158275330, loose,
copies of GoH base), MACE (2905667604), Horten's Frontline (3359417100).
Rejected: CloseCombat (3605661691) puts balance numbers in filler() (105 mm US = 1.28 kg, 203 mm = 2.4 kg).
Where mods disagree with each other or with GoH by more than 10 %, sources decided.
AS2 mods (Valour, Godny, JaBeN, MoW WW2 patch, AS2 workshop): no filler mass for any gun or mortar
(Valour AS2 has kg comments only on rockets). [V]

## 2. OFF

```
 #  entry                               file:line (resource/set/stuff/)        mod value        ref kg          ref value  diff     reference (where)                                       what looks wrong
 1  85 mm ZiS-S-53 / 52-K / D-5 OF-365  shell/bullet85.rus.fg.ammo:6           fg 4.5           0.78            5.23       -14 %    GoH bulletrus_85.he.ammo filler(0.78); author row          under its own table ("85mm OF-365 = 0.78kg -> 5.2")
                                                                                                                                   "85mm OF-365 = 0.78kg 5.2"
 2  15 cm sFH 18 Gr 19                  shell/bullet150.ger.fg.ammo:6          fg_heavy 12      4.29            10.71      +12 %    GoH bulletger_150_l30.he.ammo filler(4.29); mods ROBBIE Z, author table uses 5.1 kg; GoH, 3 mods and the
                                                                                                                                   Horten, Project Realism 4.29 (MACE 7.65 alone);          source say 4.29 kg
                                                                                                                                   source ww2data "German projectiles 150mm": 9.46 lb TNT
 3  15 cm Type 89 gun (Type 93 HE)      shell/bullet150.jap.fg.ammo:6          fg_heavy 11.9    6.285           14.15      -16 %    Valour-GoH + Project Realism shell_fg_150 filler(6.285)  one ammo for the Type 38/96 howitzers (5.0 kg, fine)
                                        (shared with Type 38 / Type 96)                                                            (40.66 kg shell = Type 93 gun shell, ww2data 40.29 kg)    and the Type 89 gun; the gun shell is heavier
 4  210 mm Italian howitzer             shell/bullet210_ita.ammo:16,21         inline E16 @7-12 15.7            24.69      -35 %    Valour-GoH ita.pak bullet210_ita.ammo filler(15.7)        custom block: no near anti-tank layer at all, highest
                                                                               + E1 @12-18                                 [I]                                                               energy 16 vs 28 for the 21 cm Mrs 18 (17.35 kg)
 5  120 mm PM-38 F-843 (rus HE)         reactive/mortar120/mortar120.rus.fg.ammo:11  fg_medium_v3 7.7  2.789     6.85       +12 %    GoH mortarrus_120.he.ammo filler(2.789); sources 2.68-3.0  author table uses 3.9 kg; no source above 3.0 kg
                                                                                                                                   kg (ww2data 120 mm mortar rounds; 53-OF-843 tables)
 6  BL 4.5 inch medium gun HE           shell/bullet114.eng.fg.ammo:8          fg_medium 6.8    1.8             6.08       +12 %    GoH bulleteng_114.he.ammo filler(1.8); britishartillery  Valour-GoH says 3.635 (rejected: source 3.9 lb);
                                                                                                                [I gap]            .co.uk: Mk 1D 55 lb, 3.9 lb filling                       value set like a 2.5 kg shell
 7  10.5 cm leFH 18 / K 18 / StuH 42    shell/bullet105.ger.fg.ammo:6          fg_medium 6.5    1.38            5.86       +11 %    mods disagree (0.93-2.32); GoH filler(1.474) -> 5.91     same value as the US M1 (2.18 kg); marginal
                                                                                                                [I gap]            (+10 %); source: Wikipedia leFH 18M / weaponsandwarfare:
                                                                                                                                   FH Gr 38 1.38 kg TNT
 8  114 mm QF 4.5 in howitzer (fin)     shell/bullet114_fin.fg.ammo:8          fg_heavy 6.5     2.0             6.22       tier     GoH bullet_114x86.eng.he.ammo filler(2.0)                value fine; tier fg_heavy (4.9 kg+ class, adds
                                                                                                                                                                                             anti-apc layer at 5.5-6 m) instead of fg_medium
 9  122 mm BP-460A HEAT (M-30)          shell/bullet122.rus.heat.ammo:8        heat_dmg 7.5     1.682           6.02       +25 %    GoH bulletrus_122_l22.heat.ammo filler(1.682)            copy of the HE value (HE has 4.05 kg)
                                                                                                                [I gap]
10  120 mm Type 97 HEAT (jap)           shell/bullet120.jap.heat.ammo:8        heat_dmg 7.3     2.4             6.54       +12 %    Valour-GoH + Project Realism shell_cu_120 filler(2.4)    copy of the HE value (HE 3.83 kg); marginal
11  large APHE, no filler class         shell/bullet85.rus.aphe/aphebc, 100.rus.aphe/aphebc, 88.ger/gerl.apcbc, 88.jap.aphe,
                                        90.us/usl.apcbc, 105.japl.aphe, 122.rusl.aphe/aphebc, 128.ger.apc/apcbc, 152.rusl.aphebc, 155.us.aphe
                                                                               tag shell_big /  -               -          class    GoH tags "88to105_he_filler" on 85/88/90/100/105 APHE   no *_no_filler split above 76 mm: the 25-pdr
                                                                               verybig/maximum                                     (bulletrus_85.aphe, bulletger_88_l71.apcbche, ...)        solid AP shot and the PzGr 39 APCBC-HE are the
                                                                                                                                                                                             same class; GoH has no split above 105 either
12  2-inch / 5 cm Wgr 36 vs 60 mm M49   reactive/mortar50/mortar50.eng.fg.ammo:11, mortar50.ger.fg.ammo:11, mortar60/mortar60.us.fg.ammo:11
                                                                               inline E1.2       0.3 / 0.1 /    -          order    GoH mortareng_50.he (0.3), mortarrus_50.he (0.1),       2-inch (0.3 kg) and Wgr 36 (0.1 kg) get the same
                                                                               @2-4.5 / @2.5-5.5 0.15                      [I]      mortarusa_60.he (0.15)                                  blast; the 0.15 kg M49 gets a bigger one
```

Notes on the OFF rows:
- Rows 1, 2 and 5 are the clearest: one reference, or GoH and sources agreeing, and more than 10 % off.
  In 2 and 5 the value follows the author's own table, but the table's kg figure is the error.
- Rows 6, 7, 9 sit in the 1.06-2.03 kg gap between the fg and fg_medium tiers [I]. With the fg tier's
  line instead, row 7 would be fine (6.49); with the fg_medium line it would be -12 % lower still (5.73).
- Row 3: the howitzers are right (Type 92 HE, 5.0 kg cast TNT, ww2data IJA 15 cm list = author row
  "150mm Type 92 = 5kg"). Only the Type 89 gun, which fires the Type 93 shell, is under.
- Row 4 is [I]: a custom block has no fg number; "E = highest energy" (author's rule) gives 16.
- Row 12 is [I]: raw blasts have no conversion; only the order is judged.

## 3. Differs on purpose

```
entry                           file:line                                   what                          where it says so
120 mm PM-38 OF-843A (hefg)     reactive/mortar120/mortar120.rus.hefg.ammo:11  fg_minimum 4.0 + E1 @12-17  author table "120mm OF-843A = 1.58kg frag 4.0 fg_min"
                                                                                                            ("tings to do.txt" line 644); 1.58 kg also in sources.
                                                                                                            The fg_minimum line would give 5.35: the frag tag is the reason.
```

## 4. No reference found

```
entry                                   file                                        mod value          why
280 mm Br-5 F-674K                      shell/bullet280.f674k.ammo:13               fg_maximum 38      no mod / GoH figure (GoH has F-674 58.7 only); author 33.6 kg not checked
15 cm IGr 39 HL HEAT (sIG 33)           shell/bullet150.gers.heat.ammo:8            heat_dmg 18        no mod / GoH figure; web search refused; copies the HE value (8.28 kg) [watch]
152 mm ML-20 HEAT                       shell/bullet152.rusl.heat.ammo:9            heat_dmg 14        no WWII HEAT round for the ML-20 found; copies the HE value
150 mm Type 97 mortar                   reactive/mortar150.fg.ammo:12               fg_medium_v2 7.9   mods disagree (Project Realism 3.6, MACE 7.0); no source; author 4.07 kg
50 mm Type 89 discharger, 45 mm Brixia  reactive/5cm_grenade.fg.ammo, 5cm_grenade_brixia.fg.ammo  inline E1.0 @3-6  raw blast, no conversion (MACE type_89_grenade_he 0.25 kg)
60 mm M2 mortar M49A2                   reactive/mortar60/mortar60.us.fg.ammo:11    inline E1.2 @2.5-5.5  raw blast, no conversion (GoH 0.15 kg); see OFF 12
50 mm le GrW 36 / 2-inch                reactive/mortar50/*.fg.ammo                 inline E1.2 @2-4.5 raw blast, no conversion (GoH 0.1 / 0.3 kg); see OFF 12
APHE above 105 mm                       122/128/152/155 AP files                    class only         GoH has no he_filler split above 105 either; nothing to compare
```

## 5. Checked and fine

```
entry                                   mod value            reference (converted)                                step
88 mm Flak 18/36/37, KwK 36 Sprgr       fg 5.5               GoH ger_l56 0.825 kg -> 5.33 (+3 %); author 0.9 kg   GoH
88 mm KwK 43 / PaK 43 Sprgr 43          fg 5.8               GoH ger_l71 0.928 kg -> 5.55 (+5 %)                  GoH
88 mm 25-pdr (OQF Mk2)                  fg 5.3               GoH eng_88 0.825 kg -> 5.33 (-1 %)                   GoH
88 mm Type 99 AA (Type 100 HE)          fg 5.5               ww2data IJA 88-120 mm: 0.9 kg TNT -> 5.49            source
90 mm M3 / M15 HE M71                   fg 5.8               GoH usa_90x1270 0.925 kg -> 5.54 (+5 %)              GoH
90 mm 90/53 (ita)                       fg 5.2               Valour-GoH 0.896 kg -> 5.48 (-5 %)                   mods
3.7 inch AA (93mm_vickers)              fg 5.8               GoH eng_94 0.9 kg -> 5.49 (+6 %)                     GoH
95 mm OQF howitzer                      fg 6.0 (+E3.2)       GoH eng_95 1.7 kg -> 6.03; Valour 0.957 kg -> 5.61   GoH (both fine)
100 mm D-10 OF-412                      fg 6.5 (+E3.3)       GoH + ROBBIE Z + Project Realism 2.16 kg -> 6.35     mods (source 1.46 kg not used)
105 mm M2A1 / M4 HE M1                  fg_medium 6.5        GoH usa_105 2.09 kg -> 6.29 (+3 %); author 2.18 kg   GoH
105 mm 40/43M (hun)                     fg_medium 6.5        Valour-GoH 1.474 kg -> 5.91 (+10.0 %, edge) [I gap]  mods
105 mm Type 91 / Type 92 (jap, japl)    fg_medium 6.5        Project Realism 2.3 kg, ww2data 2.3 kg -> 6.46       source (Valour 1.474 rejected)
120 mm Type 97 (jap) HE                 fg_medium 7.3        Valour-GoH + Project Realism 3.83 kg -> 7.67 (-5 %)  mods
122 mm M-30 OF-462                      fg_medium 7.5        GoH rus_122_l22 4.048 kg -> 7.84 (-4 %)              GoH
122 mm A-19 / D-25 OF-471               fg_medium 7.5        GoH rus_122_l48 3.605 kg -> 7.49                     GoH
128 mm PaK 44 / KwK 44                  fg_medium 7.2        GoH ger_128 3.083 kg -> 7.08 (+2 %)                  GoH
149 mm 149/13, 149/40 (ita)             fg_heavy 14          ww2data Italian 149 mm: M32/M35 6.327 kg -> 14.22    source
15 cm sIG 33 IGr 38                     fg_heavy 18          GoH ger_150_l11 8.28 kg -> 17.59; ww2data 18.26 lb   GoH
15 cm Type 38 / Type 96 howitzers       fg_heavy 11.9        ww2data Type 92 HE 5.0 kg -> 11.93 (see OFF 3)       source
152 mm BL 6 inch 26 cwt                 fg_heavy 11.8        GoH eng_152 4.9 kg -> 11.76                          GoH
152 mm M-10T / D-1 OF-530               fg_heavy 14          GoH rus_152_l24 6.95 kg -> 15.30 (-8.5 %) [watch]    GoH (author row says 15.5)
152 mm ML-20 OF-540                     fg_heavy 14          GoH rus_152 6.25 kg -> 14.09                         GoH
155 mm M114 / Long Tom / M12 / GPF      fg_heavy 14          GoH usa_155_m1 6.86 kg -> 15.14 (-7.5 %)             GoH (author 6.88 -> 15.3)
155 mm C17S (fra)                       fg_heavy 14          Valour-GoH 6.6 kg -> 14.69 (-5 %)                    mods
17 cm K 18                              fg_heavy 17          GoH ger_170 7.33 kg -> 15.95 (+7 %)                  GoH
183 mm BL 7.2 inch                      fg_maximum 21        GoH eng_183 12.64 kg -> 21.0                         GoH
203 mm B-4                              fg_maximum 24.1      GoH rus_203 15.36 kg -> 24.1                         GoH
203 mm M115                             fg_maximum 26        GoH usa_203 16.66 kg -> 26.45 (-2 %)                 GoH
21 cm Mrs 18                            fg_maximum 28        GoH ger_210 17.35 kg -> 28.0                         GoH
280 mm Br-5 F-674                       fg_maximum 42        GoH rus_280 58.7 kg -> 42.0                          GoH
60 cm Karl light / heavy                inline E60 / E65     GoH ger_600 he2 220 kg / he 289 kg = author rows     GoH
38 cm Sturmtiger                        inline E50           GoH 380mm_rw61 125 kg = author row "38cm = 125kg"    GoH
290 mm Petard (spigot mortar)           inline E25           sources 23-28 lb (10.4-12.7 kg) = author 12 kg       source (Horten 17.73 = bomb weight, rejected)
HEAT 88 mm (ger, gerl)                  heat_dmg 5.5         GoH ger_l56 heat 1.43 kg -> 5.89 (-7 %) [I]          GoH
HEAT 95 mm (eng)                        heat_dmg 6.0         Valour-GoH 2.0 kg -> 6.22 (-4 %) [I]                 mods
HEAT 105 mm ger                         heat_dmg 6.5         GoH 2.359 kg -> 6.50 [I]                             GoH
HEAT 105 mm us M67                      heat_dmg 6.5         GoH 1.768 kg -> 6.07 (+7 %) [I]                      GoH
HEAT 105 mm jap                         heat_dmg 6.5         Project Realism 1.59 / Valour 2.0 kg -> 5.97 / 6.22  mods (fine both)
HEAT 105 mm hun                         heat_dmg 6.5         Valour-GoH 2.3 kg -> 6.46 [I]                        mods
8 cm GrW 34 (ger)                       fg_minimum 3.3       GoH mortarger_80 0.503 kg -> 3.14 (+5 %)             GoH
81 mm M1 light M43A1                    fg_minimum 3.25      GoH mortarusa_81 0.55 kg -> 3.23                     GoH
81 mm M1 heavy M56                      fg_minimum+ 6.2      GoH mortarusa_81 he2 1.95 kg -> 6.16 [I gap]         GoH
82 mm BM-37 O-832                       fg_minimum 2.9       GoH mortarrus_82 0.41 kg -> 2.94                     GoH
3 inch Mk II (eng)                      fg_minimum 3.1       GoH mortareng_81 0.55 kg -> 3.23 (-4 %)              GoH
90 mm Type 97 mortar                    fg_v3 5.7            Project Realism 1.0 kg -> 5.69 (ww2data 9 cm 0.59-0.65 kg is lower) mods
4.2 inch M2 (us)                        fg_medium_v3 7.5     GoH mortarusa_107 3.64 kg -> 7.52                    GoH
4.2 inch (eng)                          fg_medium_v3 8.1     GoH mortareng_107 3.64 kg -> 7.52 (+8 %); author 4.25 GoH (GoH copies the US bomb)
12 cm GrW 42                            fg_medium_v3 6.8     GoH mortarger_120 2.789 kg -> 6.85                   GoH
```

## 6. Unused duplicate files (no {filling} or entity reference found in set/ or entity/) [V]

shell/bullet85.fg (fg 4.5, same under-value as OFF 1), bullet88.fg (5.5), bullet89.fg (fg_medium 6.0),
bullet90.fg (5.8), bullet93.fg (5.8), bullet95.fg (6.0), bullet150.fg (fg_heavy 14), bullet155.fg (14);
reactive/mortar76/mortar76.fg, mortar81/mortar81.fg, mortar120/mortar120.fg, mortar120.wgr42
(inline E2), mortar50/mortar50.fg, mortar60/mortar60.fg. If any is revived, bullet85.fg needs the same
fix as OFF 1.

Not verified: nothing was run in the game; the mass-to-value lines are fitted from the author's table,
not read from any rule of the mod; HEAT, custom blocks and raw mortar blasts have no documented
conversion; web figures are secondary sources (ww2data blog, Wikipedia, britishartillery.co.uk).
Scratch (scripts and raw tables): E:\arsenal-tmp\filler\guns-large\ (extract.js, scanref.js,
refjoin.js, calc.js, refjoin.tsv, calc.out).

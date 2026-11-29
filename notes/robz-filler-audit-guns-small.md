# RobZ Realism 1.31.0: filler audit, part guns-small (gun shells up to 76.2 mm)

Date:      2026-11-29
Scope:     every gun-fired shell up to and including 76.2 mm under resource/set/stuff/shell/
           (HE, HEAT, APHE/APC/APCBC filler class, AA and autocannon HE). Not covered here: guns-large
           (above 76.2 mm, howitzers, mortars) and other (rockets, grenades, mines, launchers, bombs).
Method:    read-only. Order used: mods, then base game Gates of Hell (GoH), then sources.
           Nothing was run in the game. Tags: [V] read in a file, [I] inferred.
Counts:    OFF 21 rows (29 files) | differs on purpose 1 | no reference found 11 rows |
           checked and fine 19 HE/HEAT rows + 34 AP-type files (filler class)

## 1. The convention (what the number means)

- The filler number is NOT a mass. It is an "explosive energy" value, set by hand from the real filler mass
  in kg, and it goes with a macro tier. [V] design table, shell/.presets lines 100-116 (copied from
  "tings to do.txt" lines 697-713), and macro bodies shell/.presets 121-245, properties/robz/weapon.inc 33.
- Tiers: fg_minimum_low = 37-57 mm, fg_minimum = 75-76 mm, fg = 85-90 mm, fg_medium = 105-128 mm. [V]
  The tiers have different bodies (fg adds a fixed 3.6-energy layer at 1.5-2 m and a 0.4-0.5 m anti-tank
  area), so the same number in a different tier gives a different blast. A wrong tier is counted as off.
- Mass to value, tier fg_minimum (author points 0.41/2.9, 0.5/3.2, 0.55/3.25, 0.57/3.3, 0.6/3.2,
  0.67/3.5, 0.68/3.5): least-squares line  value = 2.10 + 2.06 x kg  (fits every point within 4 %). [I]
  The author's own row "76mm HE M42A1 = 0.39kg -> 2.0" does not fit this line (line gives 2.90).
- Mass to value, tier fg_minimum_low: one mass anchor only, "57mm T18 HE = 0.17kg -> 2.5", plus
  "37mm HE -> 1.8" without a mass. With the US 37 mm M63 mass from GoH (0.039 kg) the line is
  value = 1.59 + 5.34 x kg. [I] Used only as a guide; the robust test is the anchor itself: a shell with
  0.17 kg or more should be at 2.5 or more. In practice the mod sets this tier by calibre in 0.1 steps
  (1.8 / 1.9 / 2.0 / 2.1 / 2.2 / 2.4 for 37 / 40 / 45 / 47 / 50 / 57 mm), not by filler. [V]
- heat_dmg (HEAT): not in the design table. Its anti-personnel layer uses the same (+5) form as
  fg_minimum, and every 75-76 mm HEAT copies the 75 mm HE value 3.5. Converted with the fg_minimum line. [I]
- 20-40 mm AA and autocannon HE: inline {damage blastwave} blocks, no filler number, no mass scale. [V]
- APHE etc.: no filler number at all. The filler shows only as a tag class: shell_small / shell_medium
  (with HE filler) against shell_small_no_filler / shell_medium_no_filler; read by
  set/interaction_entity/tank/tank_*.inc ("50to57 no HE filler") and generic.inc. shell_minimum
  (20-47 mm) has no filler split. [V]
- All small-calibre shell values are the same as RobZ 1.30.10 (workshop 610304528): nothing changed. [V]

Tolerance: 10 % of the mod value. The rounding step of the mod is 0.1, which is 3-5 % at these values, so
10 % is the larger and was used.

GoH key: `("he_level_N" weight(kg) filler(kg))` in GoH resource/gamelogic.pak set/stuff/shell/*.ammo;
APHE filler = tag suffix `_he_filler` (for example "shell size2 75to76_he_filler"). [V]
Mods used: MACE (GoH workshop 2905667604, gamelogic.pak) for Japanese shells, Horten's Frontline
(3359417100) for Italian 47 mm, Project Realism (3659617668, game.pak) for the 7.5 cm leIG 18 (L/11).
Rejected: CloseCombat (3605661691) puts balance numbers in filler() (37 mm = 0.42 kg), not masses.
AS2 mods (Valour, Godny, JaBeN, MoW WW2 patch) carry no filler mass for guns up to 76.2 mm.

## 2. OFF

```
 #  entry                                   file:line                         mod value          reference (converted)          diff    reference (where)                                  what looks wrong
 1  20 mm S18-100 HE (hun)                  bullet20x105b_hun.fg.ammo:7       fg 0.8             inline like other 20 mm        tier    own convention (bullet20.ger.zenite.fg.ammo)       "fg" tier on a 20 mm: adds 3.6 energy at 1.5-2 m (85-90 mm class)
 2  25 mm Hotchkiss HE (fra)                bullet25_fra.fg.ammo:7            fg 0.9             inline like other 25 mm        tier    own convention (bullet25.zenite.fg.ammo)           same as 1
 3  37 mm Bofors HE (fin)                   bullet37_fin.fg.ammo:6            fg 1.8             low 2.1 [I]                    -14 %   GoH bullet_37x257.fin.he.ammo filler(0.095)        "fg" tier instead of fg_minimum_low; value also under
 4  37 mm L40 HE (ita)                      bullet37_ita.fg.ammo:6            fg 1.8             fg_minimum_low                 tier    own convention                                     "fg" tier instead of fg_minimum_low
 5  40 mm 41M/42M HE (hun)                  bullet40_hun.fg.ammo:6            fg 1.9             low 1.95 [I]                   tier    GoH bullet_40x331_auto.fin.he.ammo filler(0.068)   value fine, tier "fg" instead of fg_minimum_low
 6  47 mm 47/32 HE (ita)                    bullet47_ita.fg.ammo:7            fg 2.2             low >= 2.5                     <=-12 % Horten's bulletita_47.he.ammo filler(0.230)       "fg" tier; value under the 0.17 kg = 2.5 anchor
 7  75 mm 41M/43M HE (hun)                  bullet75_hun.fg.ammo:6            fg 3.5             fg_minimum 3.5                 tier    author table 7.5cm sprgr.34 0.68 kg -> 3.5         value fine, tier "fg" instead of fg_minimum
 8  75 mm 75/18 /27 /32 HE (ita)            bullet75_ita.fg.ammo:6            fg 3.5             fg_minimum                     tier    own convention                                     tier "fg" instead of fg_minimum (mass: no reference)
 9  76 mm M1909 / F-22 HE (rus)             bullet76_rus.fg.ammo:6            fg 3.8             fg_minimum 3.38                +12 %   GoH bulletrus_76.he.ammo filler(0.621)             tier "fg" and value over
10  76 mm ZiS-3 / F-34 / M43 HE OF-350      bullet76.rus.fg.art.ammo:6        fg_minimum 3.8     3.38                           +12 %   GoH bulletrus_76.he.ammo filler(0.621)             value over (GoH L55 0.682 -> 3.50 would be +9 %)
11  76 mm 3in M7 HE M42A1                   bullet76.us3inch.fg.ammo:6        fg_minimum 2.0     2.90                           -31 %   GoH bulletusa_76x585.he.ammo filler(0.39)          under its own table's curve; author row says 2.0 (owner to decide)
12  76 mm M1 HE M42A1                       bullet76.us.fg.ammo:6             fg_minimum_low 3.0 fg_minimum 2.90                tier    GoH bulletusa_76x539.he.ammo filler(0.39)          57 mm tier on a 76 mm; same real shell as 11 with other macro + value
13  50 mm KwK 38 / PaK 38 HE Sprgr 38       bullet50.ger.fg.ammo:6, bullet50.gerl.fg.ammo:6, bullet50.fg.ammo:6
                                                                              fg_minimum_low 2.2 2.5                            -12 %   GoH bulletger_50_l42.he.ammo filler(0.166)         same mass as the 0.17 kg -> 2.5 anchor, set by calibre step
14  47 mm Type 1 HE (jap)                   bullet47.jap.fg.ammo:6, bullet47.fg.ammo:6
                                                                              fg_minimum_low 2.1 >= 2.5                         <=-16 % MACE bulletjap_47.he.ammo filler(0.18)             above the anchor mass, value well under it
15  75 mm Type 5 HE (jap, L/56)             bullet75.japl.fg.ammo:6           fg_minimum 3.5     3.11                           +13 %   MACE bulletjap_75_l56.he.ammo filler(0.490)        copy of the 75 mm field-gun value
16  57 mm US M86 APC (filler class)         bullet57.us-eng.us.apcbc.ammo:2   tag shell_small    no filler                      class   GoH bullet_57x441.usa.apcbche.ammo tag "50to57"    filler class on a shot GoH tags without _he_filler
17  75 mm 43M APCR (hun)                    bullet75_hun.apcr.ammo:2          tag shell_medium   shell_medium_apcr              class   own convention (every other APCR)                  APCR in the HE-filler class
18  37 mm Stielgranate 41 (PaK 36)          bullet37.ger.heat.ammo:9          inline 1.2 @4-6 m  about 6.5 (fg_medium) [I]      large   source: Wikipedia "Stielgranate 41", 2.42 kg TNT   2.4 kg charge gets only the generic small HEAT blast
19  75 mm M66 HEAT (pack howitzer)          bullet75.usm8.heat.ammo:8         heat_dmg 3.5       3.08 [I]                       +14 %   GoH bulletusa_75x272.heat.ammo filler(0.4788)      copy of the 75 mm HE value
20  75 mm Gr.38 Hl/B (heatb)                bullet75.ger/gerlg/gerp/gers.heatb.ammo:7-8
                                                                              heat_dmg 3.5       3.94 [I]                       -11 %   GoH bulletger_75_l43.heatb.ammo filler(0.894)      copy of the 75 mm HE value (marginal)
21  20 mm Breda / Scotti / Solothurn / FK-A AA bullet20_ita.zenite.ammo, bullet20_hun.zenite.ammo, bullet20_pol.zenite.ammo
                                                                              AP pattern, 0.25   an HE round [I]                none    own convention (bullet20.ger.zenite.fg.ammo)       these AA guns carry only an AP round, no HE filler round at all
```

Notes on the OFF rows:
- Rows 1-9: all are minor-nation files (hun / ita / fin / fra / the old Russian M1909 set) that call the
  85-90 mm "fg" macro. The value itself is often right; the tier is not.
- Row 11: the author's design table really says 2.0 for M42A1, so this may be on purpose, but the table
  gives 2.9 to 0.41 kg and nothing explains the 30 % drop. Rows 11 and 12 should end up equal.
- Rows 18-20 depend on the [I] HEAT conversion; row 18 is off by any reading (a 2.4 kg charge).

## 3. Differs on purpose

```
entry                         file:line                        what                                         where it says so
75 mm KwK 42 HE (Panther)     bullet75.gerl.fg.ammo:7-10       fg_minimum 3.2 + extra blastwave 1.5 @ 0 m   comment in the file: "to increase panther shell's energy level for explosive detection"
```
(3.2 itself matches the author table, 7.5cm sprgr.42 0.6 kg -> 3.2, and GoH L70 0.546 kg -> 3.22.)

## 4. No reference found

```
entry                                         file                                        mod value                    why
76.2 mm QF 13-pdr HE                          bullet76.engs.fg.ammo:6                     fg_minimum 3.8               no mod / GoH figure; web: total shell 5.7 kg, amatol, no filler mass found
37 mm L40 HE (ita)                            bullet37_ita.fg.ammo:6                      fg 1.8                       mass not found (tier is off, row 4)
75 mm 75/18 /27 /32 HE (ita)                  bullet75_ita.fg.ammo:6                      fg 3.5                       only a game wiki figure (0.6 kg), not used (tier is off, row 8)
25 mm Hotchkiss HE, 20 mm S18-100 HE          bullet25_fra.fg.ammo, bullet20x105b_hun.fg.ammo  fg 0.9 / 0.8            mass not found (tier is off, rows 1-2)
37 mm Type 94 / Type 1 HE (jap)               bullet37.jap.fg.ammo:6                      fg_minimum_low 1.8           MACE has two figures (he 0.1 kg, he2 0.058 kg) that disagree; not settled
20 mm AA HE (all nations)                     bullet20*.zenite.fg.ammo                    inline 0.8 + 0.2 @1.5-2.5    GoH uses he_auto_blast args 0.6 (no mass); no mod mass; no conversion exists
25 / 28 mm HE                                 bullet25.zenite.fg.ammo, bullet28.fg.ammo   inline 0.8 + 0.2 @1.7-2.7    no mass in GoH (bulletger_28 he_auto_blast 0.55)
30 mm MK 103 HE                               bullet30.ger.zenite.fg.ammo                 inline 1.1 + 0.2 @2.3-3.8    GoH bulletger_30_auto filler(0.115) but no conversion for inline blasts;
                                                                                                                        watch: GoH 37 mm AA is 0.04 kg yet the mod gives 37 mm (1.2) more than 30 mm (1.1) [I]
37 / 40 mm AA HE                              bullet37*.zenite.fg.ammo, bullet40*.zenite.fg.ammo  inline 1.2 + 0.2      GoH 37 auto 0.035-0.04 kg, 40 Bofors 0.068 kg; no conversion for inline blasts
40 mm HEAT (hun), 50 mm HEAT (PaK 38)         bullet40_hun.zenite.heat.ammo, bullet50.gerl.heat.ammo  inline 1.2 @4-6 m  no figure; if these are stick bombs (like row 18) they are under too [I]
APHE 20-47 mm (37 jap aphe, 45 rus BR-240, 47 jap aphe, 37 ger)  shell_minimum class             no filler split    the mod has no shell_minimum_no_filler class; nothing to compare
```

## 5. Checked and fine

```
entry                                   mod value              reference (converted)                    step
37 mm PaK 36 / KwK 38(t) HE             low 1.8                GoH bulletger_37 0.075 kg -> 1.99 (-10 %)   GoH (edge)
37 mm M3/M5/M6 HE                       low 1.8                GoH bulletusa_37 0.039 kg (anchor)          GoH
40 mm 2-pdr HE                          low 1.9                GoH bulleteng_40 0.074 kg -> 1.99 (-5 %)    GoH
45 mm 20-K / M-42 HE O-240              low 2.0                GoH bulletrus_45 0.1 kg -> 2.12 (-6 %)      GoH
57 mm ZiS-2 HE O-271                    low 2.4                GoH 0.2 kg, >= 2.5 (lower bound -4 %)       GoH
57 mm 6-pdr / M1 HE (eng, us)           low 2.4                GoH 0.22 / 0.17 kg, 2.5 (-4 %)              GoH (eng: lower bound)
57 mm Type 97 HE (jap)                  low 2.4                MACE 0.25 kg, >= 2.5 (lower bound)          mods
75 mm KwK 40 / PaK 39 / DT HE           fg_min 3.5             GoH L43 0.619 kg -> 3.37 (+4 %)             GoH
75 mm PaK 40 HE                         fg_min 3.5             author 7.5cm sprgr.34 0.68 kg -> 3.5        own table + GoH
75 mm KwK 37 HE                         fg_min 3.5             GoH L24 0.773 kg -> 3.69 (-5 %)             GoH
75 mm leIG 18 / Skoda mtn HE            fg_min 3.5             Project Realism L11 0.549 kg -> 3.23 (+8 %) mods
75 mm Type 90 / Type 3 HE               fg_min 3.5             MACE jap_75_l38 0.81 kg -> 3.77 (-7 %)      mods
75 mm Type 41 / Type 99 HE              fg_min 3.5             MACE jap_75_l18 0.81 kg -> 3.77 (-7 %)      mods
75 mm M3 / M1897 / M2 pack HE M48       fg_min 3.5             GoH 0.676 kg -> 3.49; author 0.67 -> 3.5    GoH
76.2 mm 17-pdr HE                       fg_min 3.0             GoH bulleteng_76 0.48 kg -> 3.09 (-3 %)     GoH
75 mm Gr.38 HL / HL/A (heat, heata)     heat_dmg 3.5           GoH 0.735 / 0.754 kg -> 3.61 / 3.65 [I]     GoH
75 mm Gr.38 HL/C (heatc)                heat_dmg 3.5           GoH 0.536 kg -> 3.20 (+9 %) [I]             GoH
76 mm BP-350A HEAT                      heat_dmg 3.5           GoH bulletrus_76.heat 0.699 kg -> 3.54 [I]  GoH
57 mm Type 97 HEAT (jap)                heat_dmg 2.4           MACE 0.303 kg, >= 2.5 (lower bound) [I]     mods
APHE class, with filler (correct):      50 ger/gerl apc, 57 jap aphe, 57 rus aphebc, 75 ger/gerl/gerp apcbc, 75 gers apc,
                                        75 jap/japl/japs aphe*, 75 us apcbc (M61), 76 us + us3inch apcbc (M62),
                                        76 rus br350a/b, 76_rus ap/apbc, 75_hun ap, 75_ita ap      GoH _he_filler tags / class
APHE class, no filler (correct):        57 eng ap/apc/apcbc, 57 us ap, 75 us ap (M72), 75 us.eng apcbc (GoH has a filler-less
                                        M61 too), 76 eng ap/apc/apcbc, 76 us + us3inch ap, 76 rus br350sp       GoH tags
```

Not verified: nothing was run in the game; the mass-to-value lines are fitted from the author's table, not
read from any rule of the mod; HEAT and inline autocannon blasts have no documented conversion.

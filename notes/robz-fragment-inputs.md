# RobZ fragment inputs: projectile and filler mass of the 49 HE rounds without them

Written 2026-11-29 (research wave 5). Source list for the A4.1 / A4.2 census in robz-safety-redesign-plan.md.
Machine copy with full source paths: E:\arsenal-tmp\wave5\masses\found.tsv (one row per file).

Owner, 2026-11-29: "Find the unknown projectile masses in goh or it's mods, then historical files, and if not
approximate but document".

Order used, first hit wins: [G] Gates of Hell base, [GM] Gates of Hell mod, [H] project historical files,
[R] web, [A] approximated (method and +- range below). [K] = memory, used only as a cross-check, never as
the figure. "seed" = filler already in the rules seed (wave1 rules.tsv), kept.
metal = projectile - filler (projectile only: no case, no propellant). Rockets: see the seed rows list.

## 1. How Gates of Hell stores mass and filler

- Ammo files carry ("he_level_N" weight(W) filler(F)), defined in GoH resource/gamelogic.pak set/blast.inc
  lines 4-121. W = projectile mass in kg, F = explosive mass in kg. {mass X} is the complete round (case and
  charge included) and is not the projectile.
- Check rounds (GoH figure against the real round, real figures [K], cross-check only):

  GoH file                     {mass}  weight  filler   real round       real projectile / filler
  bulletger_75_l43.he           8.71    5.74   0.619    Sprgr 34         5.74 kg
  bulletusa_105.he             19.08   14.95   2.09     M1 HE            14.97 kg / 2.18 kg
  bulletrus_76.he               8.2     6.22   0.621    OF-350           6.2 kg / 0.621 kg
  mortarusa_81.he                -      3.2    0.55     M43 81 mm        3.14 kg / 0.45 kg [H], see below

- Verdict: weight() is a real projectile mass and filler() a real explosive mass, within about 2%.
- Exceptions: auto-cannon rounds with he_auto_blast have no weight() (bulletusa_37_auto.he,
  bullet_40x331_auto.usa.he). Rockets: weight() is the warhead or the whole rocket, file by file
  (127mm_hvar 20.8 = warhead, 280mm_nebelwerfer 82 = whole rocket).
- Mods: Project Realism sometimes uses weight() for the casing ("74kg casing ... 90kg rocket"); read its
  comments before taking a figure. Valour copies some German figures onto Japanese files (88 mm).
- Mods read: 2537987794 valour, 2905667604 MACE, 3659617668 Project Realism 0.7.2, 3137861443 Cry Havoc
  0.3.21.IA (and the local Cry Havoc 0.3.25.IA repository; no useful Japanese weights).

## 2. Where the historical files are

- C:\dev\as64\src\ww2sources\ : index.sqlite (FTS5 tables pages, page_meta, docs; 1882 documents) and
  ww2-source-index.csv. They ship with every release (plan/release-runbook.md line 178).
- Used: JapaneseFieldArtillery (fig 86 p86, fig 87 p87), JapaneseMortarsAndGrenadeDischargers1944
  (Model 89, Model 94, Model 97 81 mm, 15 cm Model 97), TM 9-1901 p55 (US 37 mm M54 complete round).
- OP 1667 Japanese Explosive Ordnance is in the set but has almost no text (thin OCR): not usable.

## 3. The 49 rounds, by kind

mass and filler in kg; metal = mass - filler; ring: none (<0.5 kg or no case), R1 (0.5-2 kg), R3 (>= 2 kg).
Conf = confidence hi / med / lo. Full source paths are in found.tsv.

### AA and auto-cannon

file                                  mass    filler  metal   ring tag           conf
shell/bullet37.ger.zenite.fg.ammo     0.7     0.04    0.66    R1   G             med
shell/bullet37.rus.zenite.fg.ammo     0.73    0.035   0.695   R1   G             hi
shell/bullet37.us.zenite.fg.ammo      0.57    0.03    0.54    R1   A             lo
shell/bullet37.zenite.fg.ammo         0.7     0.04    0.66    R1   G             lo
shell/bullet40.zenite.ammo            0.88    0.068   0.812   R1   G             med
shell/bullet40.zenite.fg.ammo         0.88    0.068   0.812   R1   G             lo
shell/bullet40.us.zenite.fg.ammo      0.88    0.068   0.812   R1   G             med
shell/bullet40_hun.zenite.fg.ammo     0.88    0.068   0.812   R1   G             med
shell/bullet40_hun.zenite.ammo        -       -       -       none -             hi

Identified as:
  bullet37.ger.zenite.fg.ammo: 3.7 cm Flak 43 (Flak 18/36 family) HE-T.
  bullet37.rus.zenite.fg.ammo: 37 mm 61-K AA, OR-167 frag-tracer.
  bullet37.us.zenite.fg.ammo: 37 mm M1A2 AA, M54 HE-T.
  bullet37.zenite.fg.ammo: generic 37 mm AA HE (file no longer in the mod tree).
  bullet40.zenite.ammo: Bofors 40 mm L/60 HE-T (vanilla generic, gun 40mm_bofors).
  bullet40.zenite.fg.ammo: generic Bofors 40 mm HE (file no longer in the mod tree).
  bullet40.us.zenite.fg.ammo: 40 mm M2 Bofors (M19 GMC), HE-T.
  bullet40_hun.zenite.fg.ammo: 40 mm 36M Bofors (licence L/60), HE.
  bullet40_hun.zenite.ammo: 40 mm 36M Bofors AP shot (solid since merge A1).

### Gun shells

file                                  mass    filler  metal   ring tag           conf
shell/bullet57.jap.fg.ammo            2.36    0.25    2.11    R3   GM            med
shell/bullet75.jap.fg.ammo            6.02    0.81    5.21    R3   GM            hi
shell/bullet75.japs.fg.ammo           5.5     0.81    4.69    R3   GM            med
shell/bullet88.jap.fg.ammo            9       0.9     8.1     R3   R/seed        med
shell/bullet105.jap.fg.ammo           15.9    2.3     13.6    R3   GM            hi
shell/bullet105.japl.fg.ammo          16      2.3     13.7    R3   GM/seed       med
shell/bullet120.jap.fg.ammo           13      2.64    10.36   R3   GM            med
shell/bullet90_ita.fg.ammo            10      0.896   9.104   R3   GM            med
shell/bullet120.fg.ammo               23      3.83    19.17   R3   GM            lo
shell/bullet305.ammo                  380     58      322     R3   G             med
shell/bullet600.ammo                  1700    220     1480    R3   G             lo

Identified as:
  bullet57.jap.fg.ammo: 57 mm Type 97 tank gun, Type 90 HE.
  bullet75.jap.fg.ammo: 75 mm Type 90 field gun / Type 3 tank gun, Type 90 HE.
  bullet75.japs.fg.ammo: 75 mm Type 41 mountain gun / Type 99 short tank gun HE.
  bullet88.jap.fg.ammo: 88 mm Type 99 AA gun HE.
  bullet105.jap.fg.ammo: 10 cm Type 91 howitzer, Type 91 HE.
  bullet105.japl.fg.ammo: 105 mm Ho-Ri gun (gun 105mm_type6) HE.
  bullet120.jap.fg.ammo: 12 cm short gun (Shinhoto Chi-Ha, gun 120mm_type97) HE.
  bullet90_ita.fg.ammo: Cannone da 90/53 HE.
  bullet120.fg.ammo: vanilla, fired by vanilla cannon 120mm_l50 "ship": nation not stated.
  bullet305.ammo: Soviet 12 in/52 Pattern 1907 (vanilla 305mm_gun, 305mm fortification).
  bullet600.ammo: 60 cm Karl (Geraet 040): which shell is open.

### Mortars and off-map mortar stand-ins

file                                  mass    filler  metal   ring tag           conf
reactive/mortar.fg.ammo               3.5     0.503   2.997   R3   G             med
reactive/mortar50/mortar50.fg.ammo    0.95    0.1     0.85    R1   G             lo
reactive/mortar60/mortar60.fg.ammo    1.33    0.15    1.18    R1   G             lo
reactive/mortar76/mortar76.fg.ammo    3.2     0.55    2.65    R3   G             lo
reactive/mortar81/mortar81.fg.ammo    3.2     0.55    2.65    R3   G             med
reactive/mortar120/mortar120.fg.ammo  15.8    2.789   13.011  R3   G             med
reactive/mortar120/mortar120.wgr42.ammo15.8    2.789   13.011  R3   G             med
bombing/mortar_explosion.ammo         3.5     0.503   2.997   R3   G             lo
bombing/mortar_explosion_60.ammo      1.33    0.15    1.18    R1   G             med
reactive/mortar90/mortar90.fg.ammo    5.2     1       4.2     R3   GM/seed       hi
reactive/mortar120/mortar120.rus.hefg.ammo15.8    1.58    14.22   R3   G/seed        med
reactive/mortar150.fg.ammo            25.6    4.07    21.53   R3   GM/seed       med

Identified as:
  mortar.fg.ammo: 8 cm Wgr 34 from the kurzer 8 cm GrW 42 (werfer42).
  mortar50.fg.ammo: generic 50 mm bomb.
  mortar60.fg.ammo: generic 60 mm bomb (US M2 mortar class).
  mortar76.fg.ammo: 3 inch class bomb (no weapon fires it).
  mortar81.fg.ammo: generic 81 mm bomb (US M43 class).
  mortar120.fg.ammo: 12 cm Wgr 42.
  mortar120.wgr42.ammo: 12 cm Wgr 42.
  mortar_explosion.ammo: off-map mortar stand-in (blast as mortar.fg: 8 cm class).
  mortar_explosion_60.ammo: off-map 60 mm stand-in (spawns mortar_barrage_60).
  mortar90.fg.ammo: 90 mm Type 94 / Type 97 mortar HE.
  mortar120.rus.hefg.ammo: 120 mm PM-38, OF-843A.
  mortar150.fg.ammo: 15 cm Type 97 mortar HE.

### Rockets

file                                  mass    filler  metal   ring tag           conf
reactive/arl.ammo                     20.8    3.45    17.35   R3   G             lo
reactive/swg41.ammo                   82      50      32      R3   G             hi

Identified as:
  arl.ammo: air rocket: P-51 HVAR (arl_mustang), Il-2 RS-82 (arl_il2), arl.
  swg41.ammo: 28 cm Wurfkoerper Spreng (no mod weapon fires it now).

### Rifle grenades and grenade dischargers

file                                  mass    filler  metal   ring tag           conf
ammo/k98_grenade.fg.ammo              0.26    0.051   0.209   none GM/seed       med
ammo/m1garand_grenade.fg.ammo         0.7     0.057   0.643   R1   A/seed        lo
ammo/rifle_grenade.ammo               0.68    0.07    0.61    R1   A/seed        lo
reactive/5cm_grenade.fg.ammo          0.794   0.141   0.653   R1   H             hi

Identified as:
  k98_grenade.fg.ammo: Gewehrsprenggranate (Schiessbecher).
  m1garand_grenade.fg.ammo: M17 rifle grenade (Mk 2 on adapter).
  rifle_grenade.ammo: generic rifle grenade (No. 36 on cup discharger).
  5cm_grenade.fg.ammo: 50 mm Model 89 HE shell (Type 89 discharger).

### Bombs and off-map stand-ins

file                                  mass    filler  metal   ring tag           conf
bombing/air_bomb.ammo                 50      24.4    25.6    R3   G             lo
bombing/air_bomb.small.ammo           22      10.7    11.3    R3   A             lo
bombing/air_bomb.stuff.ammo           35      17.1    17.9    R3   A             lo
bombing/air_bomb_il2.ammo             103     36      67      R3   G             med
bombing/artillery_explosion.ammo      43.4    4.29    39.11   R3   G             lo
bombing/artillery_explosion.small.ammo15      1.474   13.526  R3   G             lo
bombing/artillery_explosion_240.ammo  156.5   24.52   131.98  R3   G             hi
bombing/artillery_explosion_flaer.ammo43.4    4.29    39.11   R3   G             lo
bombing/artillery_explosion_mega.ammo 286     58.7    227.3   R3   G             lo
bombing/outburst_nc.ammo              -       -       -       none -             lo
bombing/outburst_small_nc.ammo        -       -       -       none -             lo

Identified as:
  air_bomb.ammo: generic bomb, vanilla mass 50 (50 kg class).
  air_bomb.small.ammo: smaller generic bomb (blast 11 against 25).
  air_bomb.stuff.ammo: carried bomb item, vanilla item mass 35.
  air_bomb_il2.ammo: Il-2 bomb, FAB-100.
  artillery_explosion.ammo: off-map artillery stand-in (15 cm class taken).
  artillery_explosion.small.ammo: off-map artillery stand-in, small (10.5 cm class).
  artillery_explosion_240.ammo: off-map US 240 mm howitzer.
  artillery_explosion_flaer.ammo: off-map stand-in used by skirmish maps (as artillery_explosion).
  artillery_explosion_mega.ammo: largest off-map stand-in: could not identify.
  outburst_nc.ammo: scripted no-crater blast (husky map), not a cased round.
  outburst_small_nc.ammo: scripted small no-crater blast (husky map), not a cased round.

Tag pairs: "GM/seed" = mass from a GoH mod, filler kept from the seed; same pattern for the others.

## 4. Approximated

- shell/bullet37.us.zenite.fg (US 37 mm M54 HE-T): 0.57 +-0.06 kg, filler 0.030 +-0.01 kg.
  Complete round 2.62 lb = 1.19 kg [H] TM 9-1901 p55; no projectile weight there. Projectile share of the
  complete round from the GoH 37 mm AA rounds: 0.7/1.5 and 0.73/1.47, mean 0.48 -> 0.57 kg. Filler share
  0.057 and 0.048, mean 0.053 -> 0.030 kg. A web search for the M54 was refused by the search tool.
  Metal 0.54 sits close to the 0.5 kg ring floor: a real figure below 0.53 kg would drop it to no carrier.
- ammo/m1garand_grenade.fg (M17): 0.70 +-0.07 kg = Mk 2 grenade about 0.6 kg + adapter and fins about
  0.1 kg. Filler 0.057 (seed). The body alone (0.54 metal) is still R1, so the ring is safe.
- ammo/rifle_grenade (generic, No. 36 class on a cup discharger): 0.68 +-0.09 kg, the Mills class range
  0.6-0.77 kg. Filler 0.07 (seed).
- bombing/air_bomb.small: 22 kg +-50%: blast ratio 11/25 of air_bomb times 50 kg; filler share 0.488 of the
  GoH 50 kg bomb -> 10.7 kg.
- bombing/air_bomb.stuff: 35 kg = the vanilla item mass; filler share 0.488 -> 17.1 kg. +-20%.

## 5. Could not identify the real round

Stand-ins taken from Gates of Hell or a mod by calibre and use; all lo confidence.

- shell/bullet120.fg: fired by the vanilla 120mm_l50 "ship" cannon; no nation. MACE 120mm_swe_l50.he used.
- shell/bullet600: Karl 60 cm; the shell it means is open. leichte Betongranate 1700 / 220 [G] used; HE
  1250 / 460 [R lo, Nevington War Museum, unsourced]. The mod already has separate light and heavy files.
- bombing/artillery_explosion_mega: no gun named. GoH bulletrus_280.he 286 / 58.7 used.
- bombing/artillery_explosion, artillery_explosion_flaer: generic off-map; 15 cm class used (105 reading 15 /
  1.474). air_bomb: generic 50 kg class. reactive/arl: one file for P-51 HVAR and Il-2 rockets, HVAR used.
- shell/bullet37.zenite.fg, shell/bullet40.zenite.fg: no longer in the mod tree; only in
  .arsenal-undo/macrostd-20261118 (pattern fg, mass 1.2, entity fg_20mm_zenite). Generic 37 / 40 mm taken.
- bombing/outburst_nc, outburst_small_nc: scripted no-crater blasts on the husky skirmish map, not cased
  rounds. Proposed: no carrier.
- Two readings, not decided: bullet105.japl (Ho-Ri gun or Type 92 cannon), bullet120.jap (12 cm short gun or
  Type 38 howitzer), bullet305 (vanilla pattern ap: AP shell would carry far less filler).

## 6. Ring groups

- none: 4 (k98_grenade.fg metal 0.21 kg; bullet40_hun.zenite not HE; outburst_nc, outburst_small_nc).
- R1 (one ring, 0.5-2 kg): 14.
- R3 (three rings, >= 2 kg): 31.
- Total: 49.

## 7. Seed rows that looked wrong (wave 5 list; corrected in wave 6, see section 8)

1. bullet120.jap.fg filler 3.83 (from a Valour / Project Realism bullet120_jap file); MACE 12 cm short gun
   gives 2.64.
2. 5cm_grenade.fg filler 0.25; [H] Model 89 HE shell 0.141 (0.31 lb).
3. mortar120.rus.fg, mortar120.rus s843, tr843: filler 2.789 is the GoH German Wgr 42 figure copied onto the
   Soviet bomb; the author table gives OF-843A 1.58.
4. Rocket rows use metal = warhead case, not mass - filler (nebel.fg 19 against 82 - 50 = 32). Decide one
   rule before rockets feed the ring floor.
5. bullet75.japl.fg mass 6.05 is the British GoH bulleteng_76; MACE Japanese 75 L56 gives 6.17.
6. bullet37.jap.fg 0.66 is the German GoH figure; MACE Japanese 37 gives 0.595 (filler 0.1 or 0.058).
7. bullet150.jap.fg 39 / 5 is the British GoH 152 mm; MACE Type 96 15 cm gives 31.3 / 6.35.
8. Two of the 49 files (bullet37.zenite.fg, bullet40.zenite.fg) are not in the mod tree any more.
9. bullet40_hun.zenite is solid shot since merge A1: no longer HE, drop it from the list.
10. mortar90.fg: MACE filler 1.5 against seed 1.0 and [H] 1.05: seed agrees with [H], MACE does not.

## 8. Owner answers and corrections (wave 6, 2026-11-29)

Owner, 2026-11-29, word for word: "Fragment inputs 1 reference goh 2 warhead only".
Reading used: (1) correct the wrong rows with Gates of Hell as the reference: base game first, then a Gates of
Hell mod, a historical source only where Gates of Hell has nothing; (2) rocket metal = the warhead case only.
Sections 3 to 6 above are the wave 5 survey. Where this section differs, this section holds. The rules seed
(E:\arsenal-tmp\wave1\redesign\rules.tsv) holds the current figures; the old seed is rules.pre-wave6.tsv beside it.

### 8.1 Corrected rows (before -> after)

file                          figure  before            after   source
bullet120.jap.fg              filler  3.83, no mass     2.64    [GM] MACE shell/bulletjap_120_ASS.he.ammo:11 (mass 13)
5cm_grenade.fg                filler  0.25, no mass     0.141   [H] JapaneseMortarsAndGrenadeDischargers1944 (0.794)
mortar120.rus.hefg            filler  1.58 (author)     2.789   [G] mortar/mortarrus_120.he.ammo:14 (mass 15.8)
mortar120.rus.fg              filler  2.789             kept    [G] the same GoH file: GoH is the reference
mortar120.s843, tr843         -       no filler         -       smoke and illuminating: nothing to correct
bullet75.japl.fg              mass    6.05              6.17    [GM] MACE shell/bulletjap_75_l56.he.ammo:11
bullet37.jap.fg               mass    0.66 / 0.075      0.595   [GM] MACE shell/bulletjap_37.he.ammo:13 (filler 0.1)
bullet150.jap.fg              mass    39 / 5            31.3    [GM] MACE shell/bulletjap_150_type96.he.ammo:11 (6.35)

Wave 6 wrote these figures only in the seed. Corrected 2026-11-29 (wave 8, owner "yes", fragment inputs 21.1):
the mod values built on the old fillers are now recomputed on the BALANCE.md 0zf lines (BALANCE.md 0zz).
The rough figures that stood here (about 6.9 for the 120 mm, about 12.2 for the 150 mm) were not the 0zf lines.
- bullet120.jap.fg ("fg_medium" args): 7.3 -> 6.7 (4.64 + 0.79 x 2.64 = 6.73 on the fg_medium line).
- mortar120.rus.hefg ("fg_minimum" args): 4.0 -> 6.8 (4.64 + 0.79 x 2.789 = 6.84 on the fg_medium line, as
  mortar120.rus.fg 6.8); the add ring 1 @12-17 (built on 1.58 kg) kept, the fragment system will replace it.
- 5cm_grenade.fg (blastwave 1.0 @3-6): now 1.2 @2.8-5.0 plus 0.1 @6.1 (O-832 areas x cube root (0.141 / 0.41)).
- bullet37.jap.fg ("fg_minimum_low" args): 1.8 -> 1.9 (owner "one ring": filler 0.058 kg of MACE
  bulletjap_37.he2, 1.59 + 5.34 x 0.058 = 1.90); the seed row now holds filler 0.058, metal 0.537 (the table row
  above shows the wave 6 filler 0.1).
- bullet150.jap.fg ("fg_heavy" args): 11.9 -> 14.2 (3.31 + 1.72 x 6.35 = 14.23 on the fg_heavy line); shared by
  the Type 38 / 96 howitzers and the Type 89 gun.
- Complete-round {mass} comments now name the seed projectile, values kept: bullet120.jap.fg {mass 22} names
  13 kg (22 to be read again); bullet150.jap.fg {mass 40} names 31.3 kg.

### 8.2 Rockets: metal = warhead case only

case = head weight - head filler, from the same source; mass column stays the whole rocket where known.

file                   case kg  was  source
8cm_wurfgranate        1.5      1.5  [A] +-0.5: no head weight found anywhere
bm8                    2.1      1    [GM] Project Realism reactive/82mm_rs82.ammo:14 head 2.5, filler 0.4
calliope               2        2    [A] +-1: M8 head is thin-walled; the motor tube also fragments [H] OP 1664 p154
nebel41, nebel41.fg,   4.05     8    [GM] Project Realism reactive/150mm_nebelwerfer.ammo:16 head 6.05, filler 2.0
  panzerwerfer42
lm_ammo                3        3    [A] +-1: no head weight found
katusha                16.5     13.6 [GM] Project Realism reactive/132mm_bm13.ammo:14 head 21.3, filler 4.8
tulip                  21.95    6    [G] reactive/76mm_rp3.he.ammo:14 weight 27.4 is the 60 lb head; - 5.45
nebel42                34.65    30   [GM] Project Realism reactive/210mm_nebelwerfer.ammo:15 head 44.5, filler 9.85
20cm_rocket            15       15   [A] +-5: Project Realism 74 kg is casing plus motor, not the head
m31                    23.5     28   [GM] Project Realism reactive/300mm_bm30.ammo:14 head 52.4, filler 28.9
30cm_rocket            25       25   [A] +-8: no head weight found for the Japanese 30 cm
nebel.fg, swg41        23.7     19   [A] +-5: case/filler 0.47 of the [H] German 30 cm head x 50 kg
arl                    17.35    -    [G] reactive/127mm_hvar.he.ammo:14 weight 20.8 is the HVAR head; - 3.45

- Check of the Project Realism convention: its 300 mm head 67 kg against [H] 146 lb 4 oz = 66.3 kg ("weight of
  filled bomb", ww2sources d6396597da2d41b1 p22, 30 cm Wurfkoerper 42). So its rocket weight() is the head.
- bm8 at 2.1 kg sits just over the 2 kg line (three rings); 1.9 or less would be one ring.

### 8.3 The three rounds without a figure (approximated)

- shell/bullet120.fg: 23 +-1 kg, filler 2.8 +-1.0 kg, metal 20.2. Mean of 120 mm L/50 class HE: GoH
  bulleteng_120.he 22.68 / 1.8 and MACE 120mm_swe_l50.he 23 / 3.83.
- shell/bullet600: 1700 +-450 kg, filler 220 kg (range 220-460), metal 1480. Karl light concrete shell class
  (GoH bulletger_600.he2); the heavy 2170 / 289 and the HE 1250 / 460 [R lo] bound it.
- bombing/artillery_explosion_mega: filler 65 +-15 kg from its own 32 m anti-infantry ring on the fit
  r = 7.97 x kg^(1/3) (BALANCE.md 0zf); mass 360 +-80 kg by the filler share 0.18 of GoH bulletrus_280.he
  (286 / 58.7) and bulletrus_305.he (380 / 58); metal 295.

### 8.4 Ring groups after the corrections

census.js counts 199 rows in scope; 197 without ammo/dshk_belt and ammo/shotgun (not HE rounds).

kind             none  one ring  three rings  total
gun shells          1        12           88    101
autocannon         18         8            0     26
mortar bombs        0         6           20     26
rockets             0         1           15     16
grenades           11         6            0     17
bombs, stand-ins    2         0            9     11
all                32        33          132    197

- none: 8 hand grenades and k98_grenade.fg under 0.5 kg; 17 autocannon rows under the floor without a figure
  [I]; bullet40_hun.zenite (solid shot), outburst_nc, outburst_small_nc, dummy_grenade, grenade_ap.pattern;
  bullet37.jap.fg (0.495 kg, see open items).
- Before (A4.2): none 8, one ring 21, three rings 100, input missing 68.

### 8.5 Left open

- Closed, corrected 2026-11-29 (owner "one ring"): bullet37.jap.fg takes MACE's second file (bulletjap_37.he2,
  filler 0.058): metal 0.537 kg, one ring; blast 1.9. The first file (filler 0.1) would give 0.495 kg (none).
- Closed, corrected 2026-11-29 (owner "take the mods"): the MACE fillers are taken in the seed and the mod:
  bullet105.japl.fg 2.3 -> 2.52 (blast 6.5 -> 6.6), mortar90.fg 1.0 -> 1.5 ([H] 1.05; blast 5.7 -> 5.9),
  mortar150.fg 4.07 -> 7.0 (blast 7.9 -> 10.2).
- Still open: mortar150.fg at 7.0 kg sits in the fg_heavy tier by mass (4.9-8.6 kg); fg_medium_v2 kept.
- Seed tier and status columns were not changed: rows that were "gap" keep that status.
- Rocket heads still approximated: 8cm_wurfgranate, calliope, lm_ammo, 20cm_rocket, 30cm_rocket, nebel.fg, swg41.

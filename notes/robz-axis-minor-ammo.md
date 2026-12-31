# RobZ Axis minor shell loads: audit by historical cases, cannons by German class

Job axisminorammo, wave 23, 2026-12-05. Not run in the game: every row is [T].
Owner, 2026-12-05: "Check that axis minor have accurate amount of shells in total and of each type in their
inventory by historical cases. Cannon classes have fixed amount use Germany as a reference".
Script (re-runnable, prints both tables, --apply writes the FIX rows): build/axisminorammo/axisminorammo.js.

## Scope

- Army: axis_minor (army id 10, title mp/army/axis_minor), one buy list set/multiplayer/units/axis_minor/
  vehicles.set. It holds Italian, Hungarian, Romanian, Finnish and Bulgarian breeds. Japan is a major army with
  its own lists and is out.
- Year: the list is tagged 44 only (as423 42-45). Every row is read as 1944; no year split is needed.
- Units: every buy-list vehicle with a shell-firing gun and every towed gun or mortar emplacement of the list.
  Out: csaba40m, Lancia1ZM (machine guns only), L35LF (flame), bredasafat77_stan, bredaM31 (MG), trucks,
  tractors and ammunition boxes; commented-out cards (solothurn_hun, 44m_buzoganyveto, l335, l335c).

## Method

- Vehicles: total = historical stowage of the variant where a source gives it. Split = the historical split
  where given, else the share of the comparable German vehicle in the mod (same role, same year).
- Towed guns: class = role + calibre band; total and split = the German towed gun of that class in the mod.
  The robz_gun_g0..g4 props are weight (crash) classes, not load classes; the mod had no load class before.
- Types: only rounds the gun fired and that exist as mod items the gun loads. No special round (APCR, HVAP,
  HEAT, incendiary, WP) is added. A German special or smoke share the gun has no item for goes to AP (anti-tank
  and dual-role guns) or HE (howitzers, field guns, assault guns), as pak36_41 did (BALANCE 0zi, X7).
- Special rounds already carried stay at most at the German count of the same class (German units carry
  2-5 APCR / HEAT in the standard load, see the owner question at the end).
- No stowage-type factor. Prices: vehicle and gun card prices do not read the inventory; pricecheck and
  scorecheck stay OK.

## German reference scheme (towed guns, read from the mod defs)

| class                      | German def          | total | split                                  |
|----------------------------|---------------------|-------|----------------------------------------|
| AA 20 mm single            | 2cm_flak38          |   240 | 90 AP / 60 APCR / 90 HE                |
| AA 20 mm quad              | 2cm_flakvierling38  |   400 | 160 AP / 80 APCR / 160 HE              |
| AA 37 mm                   | 37mm_flak_36        |   160 | 80 APHE / 80 HE                        |
| AT 37 mm (1942 on)         | pak36               |    21 | 6 AP / 5 HE / 5 APCR / 5 HEAT          |
| AT 50 mm                   | pak38               |    20 | 5 AP / 5 HE / 5 APCR / 5 HEAT          |
| AT 75 mm                   | pak40               |    19 | 5 AP / 5 HE / 4 APCR / 5 HEAT          |
| AA/AT 88-90 mm dual role   | flak36a (body inc)  |    20 | 5 AP / 6 HE / 4 APCR / 5 HEAT          |
| AT 88-128 mm heavy         | pak43 (pak44 7)     |     6 | 3 AP / 3 HE                            |
| Light infantry gun 75 mm   | 75mm_leig18         |    11 | 6 HE / 5 HEAT                          |
| Heavy infantry gun 150 mm  | 15_cm_sig33         |    18 | 6 HE / 6 HEAT / 6 smoke                |
| Field howitzer 105 mm      | lefh18              |    15 | 8 HE / 4 smoke / 3 HEAT                |
| Heavy howitzer 150-155 mm  | sfh18               |    12 | 6 HE / 6 smoke                         |
| Heavy gun 149-170 mm       | k18 (17 cm K 18)    |     3 | 3 HE                                   |
| Super-heavy howitzer 210   | morser18            |     2 | 2 HE                                   |
| Mortar 81-120 mm           | sgrw_34, sgrw_42    |    12 | 6 HE / 6 smoke                         |

## Audit table

Counts are main-gun rounds: total (AP / HE / other). Year 1944 on every row (as423 42-45).

| unit                | gun                   | was                | now                | verdict | source / reference |
|---------------------|-----------------------|--------------------|--------------------|---------|--------------------|
| csaba39m            | 20 mm 36M             | 1350 (675/675)     | 200 (120/80)       | FIX     | H1, G222           |
| panhard_rom         | 25 mm SA 35           | 500 (400/100)      | 150 (90/60)        | FIX     | H2, G222           |
| ab41                | 20 mm Breda 35        | 456 (228/228)      | 456                | OK      | H3                 |
| nimrod              | 40 mm 36M             | 160 (80/80)        | 640 (320/320)      | FIX     | H4, Ostwind 1:1    |
| m1139               | 37 mm 37/40           | 84 (42/42)         | 84                 | OK      | H5                 |
| m7518               | 75 mm 75/18           | 36 (11/20/5 EP)    | 44 (14/25/5 EP)    | FIX     | H6, stug3e         |
| bt42                | 114 mm H/18           | 24 (-/21/3 HEAT)   | 50 (-/47/3 HEAT)   | FIX     | H7                 |
| toldi1              | 20 mm 36M             | 320 (160/160)      | 208 (120/88)       | FIX     | H8, pz2f           |
| toldi2              | 40 mm 42M (Toldi IIa) | 57 (30/27)         | 55 (28/27)         | FIX     | W1, pz3 M          |
| zrinyi2             | 105 mm 40/43M         | 36 (-/26/10 HEAT)  | 52 (-/46/6 HEAT)   | FIX     | H9, stuh42 HEAT 6  |
| turan1              | 40 mm 41M             | 57 (30/27)         | 101 (52/49)        | FIX     | H10, pz3 M         |
| turan2              | 75 mm 41M short       | 60 (35/25)         | 52 (26/26)         | FIX     | H11, pz4e          |
| pz6e_hungarian      | 88 mm KwK 36          | 91 (40/40/6/5)     | 91 (43/41/2/5)     | FIX     | German pz6e        |
| panther5g_hungarian | 75 mm KwK 42          | 81 (35/36/10 APCR) | 82 (37/41/4 APCR)  | FIX     | German pz5g        |
| tacam_t60           | 76.2 mm F-22          | 63 (31/32)         | 44 (13/31)         | FIX     | H12, R-2 split [I] |
| tacam_r2            | 76.2 mm ZiS-3         | 63 (31/32)         | 30 (9/21)          | FIX     | H13                |
| m9053, m9053_vet    | 90 mm 90/53           | 26 (20/6)          | 8 (6/2)            | FIX     | H14, marder_3m     |
| as423               | 47 mm 47/32           | 40 (18/20/2 EP)    |--------------------| UNSURE  | U1                 |
| fiataa35            | 20 mm Scotti (truck)  | 480 (240/240)      |--------------------| UNSURE  | U2                 |
| m15_contraereo      | 4 x 20 mm Scotti      | 1600 (800/800)     |--------------------| UNSURE  | U3                 |
| turan3, turan3_vet  | 75 mm 43M long        | 82 (50/27/5 APCR)  |--------------------| UNSURE  | U4                 |
| zrinyi1             | 75 mm 43M long        | 82 (50/27/5 APCR)  |--------------------| UNSURE  | U4                 |
| 3ro                 | 90 mm 90/53 (truck)   | 30 (20/10)         |--------------------| UNSURE  | U5                 |
| m149, m149_vet      | 149 mm 149/40         | 20 (-/20)          |--------------------| UNSURE  | U6                 |
| pz6e_ace            | 88 mm KwK 36          | 91 (40/40/6/5)     |--------------------| UNSURE  | U7                 |
| karlthor            | 60 cm Karl            | 2                  | 2                  | OK      | German def         |
| 22                  | 20 mm Scotti          | 108 (54/54)        | 240 (150/90)       | FIX     | AA 20 single       |
| 37mm_bofors         | 37 mm Bofors (fin)    | 105 (47/58)        | 21 (16/5)          | FIX     | AT 37              |
| resita              | 75 mm Resita M1943    | 60 (45/10/5 APCR)  | 19 (10/5/4 APCR)   | FIX     | AT 75              |
| elite_resita        | 75 mm Resita M1943    | 35 (20/10/5 APCR)  | 19 (10/5/4 APCR)   | FIX     | AT 75              |
| cannone9053         | 90 mm 90/53           | 30 (20/10)         | 20 (14/6)          | FIX     | AA/AT 88-90        |
| flak36a_fin         | 88 mm Flak 36         | 20 (5/6/4/5)       | 20                 | OK      | German body inc    |
| pak43               | 88 mm PaK 43          | 6 (3/3)            | 6                  | OK      | German def         |
| skoda_75mm_gebirg.  | 75 mm Skoda M.15      | 11 (-/6/5 HEAT)    | 11                 | OK      | leIG 18 [I]        |
| 155mm_mle1917       | 155 mm C 17 S         | 5 (-/5)            | 12 (-/12)          | FIX     | heavy howitzer     |
| obice14940          | 149 mm 149/40         | 20 (-/20)          | 3 (-/3)            | FIX     | heavy gun, D1      |
| obice210            | 210 mm 210/22         | 18 (-/18)          | 2 (-/2)            | FIX     | super-heavy        |
| sgrw_34, sgrw_42    | 81 / 120 mm mortars   | 12 (6 HE/6 smoke)  | 12                 | OK      | German defs        |
| brixia45            | 45 mm Brixia mortar   | 20 (-/20)          |--------------------| UNSURE  | U8                 |

Counts: 43 units audited (rows joined above: m9053 + vet, turan3 + vet, m149 + vet, two mortars),
8 OK, 24 fixed, 11 unsure.

## Sources and reasons

- H1  Wikipedia 39M Csaba: 200 rounds of 20 mm in 40 five-round magazines; MG 3000 [H].
- H2  Wikipedia Panhard 178: 150 rounds of 25 mm; MG 3750 of which 1500 AP [H].
- H3  Wikipedia, Comando Supremo AB 41: 456 rounds of 20 mm, 1992 of 8 mm [H] (Tanks Encyclopedia 2600 MG).
- H4  Wikipedia 40M Nimrod: 640 rounds in four stowage areas of 160 [H]. Split 1:1 as the German Ostwind [E].
- H5  Wikipedia M11/39: 84 rounds of 37 mm, 2808 of 8 mm [H].
- H6  Wikipedia Semovente 75/18: 44 rounds, 1108 of 8 mm [H]. Split from the StuG III E (14 AP / 20 HE /
      4 smoke / 6 HEAT): no Italian smoke item, smoke to HE, EP kept at 5 (not raised) [E].
- H7  BT-42 manual quoted by the Parola museum (Wikipedia): 50 rounds [H]; Finnish HEAT kept at 3, rest HE.
      GoH bt42 43 HE + 6 HEAT [G] noted only.
- H8  Quartermaster Section and Tank Archives: 208 rounds of 20 mm, 2400 of 8 mm [H]; OnWar 52, War Thunder 200.
      Split from the German Pz II F share (AP + APCR 58 %) [E].
- W1  War Thunder wiki only: Toldi IIa 55 rounds [W] (last resort). Split from the Pz III M (AP + APCR 52 %) [E].
- H9  Wikipedia 43M Zrinyi: Zrinyi II 52 rounds [H]. HEAT set to the German StuH 42 count 6 (was 10).
- H10 1941 Hungarian AFV table, Warfare History Network, Wikipedia: Turan I 101 rounds, about 3000 MG [H].
- H11 J. C. M. Probst, AFV News Jan. 1977: Turan II 52 rounds [H]; Quartermaster Section and OnWar give 56.
      Split from the Pz IV E (AP + HEAT 49 %, smoke to HE) [E].
- H12 Wikipedia TACAM T-60: 44 rounds [H]. Split [I] from the TACAM R-2 standard load (30 % AP), the same army
      and role; the German Marder share (about 70 % AP) would give 31 / 13.
- H13 Wikipedia TACAM R-2: 30 rounds, 21 HE and 9 AP [H].
- H14 Wikipedia Semovente 90/53: eight rounds on board; 26 more in the L6/40 carrier and 40 in its trailer [H].
      Split from the Marder III M (AP-side 70 %) [E].
- D1  Defect fixed: obice14940 had the weapon 210mm_gun (filling bullet210_ita), which cannot load its
      bullet149_ita rounds. Now 149mm_obice, the mod 149/40 gun file the Semovente 149/40 uses.

## Follow-up: job vehloads (2026-12-05)

Owner 2026-12-05: "Use historical loads for the vehicles." Script build/vehloads/vehloads.js; German part and
the counting rule: notes/robz-vehicle-loads.md. Not run in the game [T].
- Counting rule corrected: on board = box + the rounds loaded in the weapons at spawn ({weapon .. filling N},
  or a full magazine with "filled"). German defs follow it (Tiger E box 91 + 1 = 92). The table above set the
  box to the total, so each unit was one round high (one clip: Nimrod, Csaba, Toldi I 4, AB 41 8). Now exact.
- Nimrod 640 kept [H]: Bonhardt 2019 via en.wikipedia (640 in 4 bins of 160); hu.wikipedia (160 clips of 4).
  The 160 of the Quartermaster Section and tank-afv counts clips. Box 316 AP + 320 HE, 4 in the gun.
- Toldi IIa 55 kept [H]: Quartermaster Section 55 x 40 mm and 3200 x 8 mm; War Thunder 55 [W].
- U4 closed [E]: turan3, turan3_vet, zrinyi1 52 from the nearest production relative (Turan II, Zrinyi II):
  box AP 30 / HE 16 / APCR 5 kept, 1 AP in the gun; turan3 MG 1800 as the Turan II.
- U1, U2, U3, U5 still without a source, kept: as423 40, fiataa35 480, m15_contraereo 1600 (War Thunder 640
  [W] only), 3ro 30 (it.wikipedia: 210 rounds per battery ammunition truck, not per gun carrier).
- U7 pz6e_ace: 92 on board already (box 91 + 1), special counts kept; no change.
- Machine guns set to the sourced totals (box + loaded MG): csaba39m 3000, panhard_rom 3750 (1500 AP, new
  reibel_belt ap line), ab41 1992, m7518 1108, m1139 2808 (was 2856), toldi2 3200, turan1 3000, turan2 1800;
  toldi1 2400 already. No common factor: German tanks carry 30 to 105 % of their historical MG ammunition.

## Unsure (owner)

- U1  as423: no stowage figure for the AS.42 with 47/32 (War Thunder 312 is game data; the AS mod. 43
      prototype 160 is a forum figure). Kept 40.
- U2  fiataa35: no figure for the Fiat truck with 20 mm Scotti. Kept 480.
- U3  m15_contraereo: prototype, no figure. Kept 1600 (German Wirbelwind carried 3200 [H] as a hint).
- U4  turan3 / turan3_vet / zrinyi1: prototypes, no figure. Kept 82 (Turan II 52 as a floor hint).
- U5  3ro: no figure for the Lancia 3Ro 90/53. Kept 30.
- U6  m149 / m149_vet: the Semovente 149/40 carried no rounds on board as far as found. Kept 20.
- U7  pz6e_ace: also used by the ger_ss 43-45 lists, so it is a German unit: 40/40/6/5 against the German pz6e
      43/41/2/5. Left (German list).
- U8  brixia45: no German light mortar emplacement to give the class. Kept 20 HE.

## Machine-gun totals (set by vehloads, see the follow-up above)

| unit        | mod now                    | source                         |
|-------------|----------------------------|--------------------------------|
| csaba39m    | 700                        | 3000 [H1]                      |
| panhard_rom | 2750                       | 3750, 1500 AP [H2]             |
| ab41        | 1560 (1488 + 72 AP)        | 1992 [H3]                      |
| toldi1      | 2300                       | 2400 [H8]                      |
| m7518       | 1104                       | 1108 [H6]                      |
| turan1      | 3150                       | about 3000 [H10]               |
| turan2      | 3150                       | 1800 [QMS, OnWar]              |
| m1139       | 2808                       | 2808 [H5] OK                   |

## German inconsistencies met (Germany is the reference, not changed)

- flak18a carries 11 (5 AP / 6 HE), flak36a 20 (5 / 6 / 4 APCR / 5 HEAT): the same 88 mm Flak family.
- flak38 (quad, item "bullet20 ger zenite" with no type word) 720 against 2cm_flakvierling38 400.
- flak41 100 against flak36a 20 (both 88 mm Flak).
- pz2f 380 rounds of 20 mm (Pz II F [H] 180); sdkfz222 200 ([H] 180).
- pz6e 91 against the Tiger E [H] 92; pz6e_ace 40/40/6/5 against pz6e 43/41/2/5.
- pak43 and pak44 list one item line per round (count 1), all other guns one line per type.

## Game checks [T]

- Spawn each FIX unit, open the inventory: counts as above, every stack fits the box, nothing missing.
- obice14940: the gun fires its 149 mm rounds now (before: 210mm_gun could not load them).
- Nimrod 640 and Turan I 101: the box shows all stacks; resupply fills up to the new loads.
- Towed guns with smaller loads (resita 19, 37mm_bofors 21, cannone9053 20, obice14940 3, obice210 2) resupply
  from trucks and boxes as before.

## Added 2026-12-30: Buzoganyveto, Nebelwerfer 41, Obice 210

Owner: "The buzogany needs reuspllied now too". Not run in the game [T]. Rules: notes/robz-resupply.md.

- 44M Buzoganyveto: 21.5 cm rocket in the Axis minor artillery truck and crate, value 15, max 4 (its own load).
- Nebelwerfer 41: HE value 10 and smoke value 5, max 12, in the same two lists. German issue, home price.
- Obice 210: starts with 3 rounds of 210 mm (were 149 mm, the round of another gun).
- Prices, owner "1a": 210 mm 5 -> 40, 149 mm 5 -> 15, three French 155 mm 2 -> 20.

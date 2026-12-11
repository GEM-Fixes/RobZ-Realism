# Armour sheet review: summary of the 2026-12-10 findings

What this is: one merge of the 22 findings files in this folder. Each file was written by one reviewer who looked at
the armour sheet images of one list of RobZ Realism units and wrote down what feels off.

Date:     2026-12-10
Status:   review only. Nothing was changed: no game file, def, sheet, tool or note. Nothing is committed.
Basis:    the 22 findings files only. No real armour thickness was looked up, here or by the reviewers;
          every "expected" figure comes from the sheet itself, a sister sheet or the review guide.
Totals:   22 lists, 682 sheets, 1418 findings as the files count them.

About the findings count: the files do not count the same way. Some count one row per finding, some count a finding
again on every identical sister sheet. Where a file gives no total, the figure below is the sum of the Findings column
of its summary table ("summed"). Treat 1418 as a rough size, not an exact count.

| File         | Sheets | Findings | Count   | What the list covers                                         |
|--------------|--------|----------|---------|--------------------------------------------------------------|
| heavy-01.md  | 33     | 39       | file    | tank_heavy, black_prince to jagdtiger_ger2                   |
| heavy-02.md  | 33     | 102      | summed  | kv1 to veteran_tiger                                         |
| medium-01.md | 34     | 58       | file    | achilles to jagdpanzer_iv                                    |
| medium-02.md | 34     | 99       | file    | jagdpanzer_iv_l48 to m4a3m                                   |
| medium-03.md | 34     | 106      | summed  | m4a3m_eng to pz3_m_flamer                                    |
| medium-04.md | 34     | 108      | file    | pz3_m_ss to stug4g                                           |
| medium-05.md | 34     | 65       | summed  | stug4g_vet to zrinyi2                                        |
| light-01.md  | 33     | 93       | summed  | tank_light, P40 to marder_3m                                 |
| light-02.md  | 32     | 73       | summed  | tank_light, marder_3m_ss to zsu37                            |
| btr-01.md    | 29     | 84       | summed  | ab41 to mk2daimler_lj                                        |
| btr-02.md    | 29     | 74       | file    | np_m15a1 to sdkfz234                                         |
| btr-03.md    | 29     | 87       | file    | sdkfz234_1 to zgkw303f                                       |
| cannon-01.md | 32     | 44       | file    | 120mm_l50 to bs3                                             |
| cannon-02.md | 32     | 63       | summed  | bs3_guard to m115_vet                                        |
| cannon-03.md | 32     | 61       | summed  | m1_57mm to np_ml20                                           |
| cannon-04.md | 32     | 28       | file    | np_pak40 to sfh18_ger2                                       |
| cannon-05.md | 28     | 43       | file    | sgrw42 to zis3_guard                                         |
| car-01.md    | 28     | 62       | summed  | 3ro to fiat626                                               |
| car-02.md    | 28     | 33       | file    | fiat626_art to m72                                           |
| car-03.md    | 27     | 54       | file    | np_bm31 to zis5inf                                           |
| other-01.md  | 28     | 24       | file    | airborne (5), marine (2), mg_tripods (21)                    |
| other-02.md  | 27     | 18       | file    | mg_tripods, mortars, single_only copies                      |
| Total        | 682    | 1418     |         |                                                              |

Words used below, as in the files: sure = sure / likely / unsure; severity = big / small / question. "S10" = an
interior box drawn solid outside the hull (not in the sheet's INTERIOR PARTS table). "Plane group?" = a face may read
the value of the first face in its plane group, not a data fault.

## 2. Turret and hull gaps

Every unit the files place in one of the three gap groups. Units with "no gap" or "no turret" are only in the totals
table at the end of this section. Gap sizes are the reviewers' estimates from the sheets.

### 2.1 Has a ring volume (7 units)

| Unit(s)                                      | List       | Note                                                     |
|----------------------------------------------|------------|----------------------------------------------------------|
| mk2a                                         | medium-03  | ring volume turret1, a 53 mm band, covers the base       |
| mk6, mk6_42                                  | medium-03  | box2 / box3 band 6 mm, thinner than hull sides 14 and    |
|                                              |            | turret 23.5 (question)                                   |
| t34_3_43, t34_3_elite, t34_3_fin,            | medium-05  | turret1 band reaches the hull roof                       |
| t34_3_fin_vet                                |            |                                                          |

Note: other reviewers counted a base band as "no gap", not as a ring: kv2 (own base band, heavy-02), m10wolverine
family (body4 20 mm band) and m36, m36_vet (body4 19.5 band, medium-02), ot34_2 (turret1 base band, medium-03). The
ring count therefore depends on the reviewer.

### 2.2 Uncovered gap (9 units)

| Unit(s)                        | List       | Note                                                                   |
|--------------------------------|------------|------------------------------------------------------------------------|
| m26_pershing, m26_pershing_vet | heavy-02   | open slot behind and under the mantlet, about 10 x 7 cm in LEFT and    |
|                                |            | RIGHT (sure, big)                                                      |
| m26e4, m26e4_ace               | heavy-02   | same slot under the mantlet, larger than on m26 (sure, big)            |
| m4sherman                      | medium-03  | wedge gap 5 to 10 cm under the turret rear, hull roof one slope, no    |
|                                |            | ring (likely, big)                                                     |
| mk3, mk3_43                    | medium-03  | ring area is only interior boxes (inbody, inturret 2 mm) plus body1    |
|                                |            | 0.1 (sure, big)                                                        |
| pzkpfw38t_b                    | light-02   | turret 5 to 6 cm above the hull in all four side views; 1 mm crew box  |
|                                |            | seen through the gap (sure, big)                                       |
| t26                            | light-02   | about 5 cm white gap in all four side views, nothing in it (sure, big) |

### 2.3 Raised with no ring (35 units)

heavy-02 and btr-03 note that "raised, no ring" also means the slot is open: a shot through it meets nothing. light-01
notes that on its five units the gap holds only a 1 to 2 mm interior box or no-hit holes.

| Unit(s)                            | List       | Note                                                               |
|------------------------------------|------------|--------------------------------------------------------------------|
| kv1_40                             | heavy-02   | slot about 7 cm in FRONT, wedge about 8 cm in LEFT (sure, big)     |
| kv1_41, kv8_41                     | heavy-02   | as kv1_40, same hull folder (sure, big)                            |
| kv1s, kv1s_42, kv1s_guard          | heavy-02   | about 6 cm in LEFT, 3 cm in FRONT (sure, big)                      |
| pzkpfw756                          | heavy-02   | about 12 cm in FRONT and LEFT; only the no-hit ram box is behind   |
|                                    |            | it (sure, big)                                                     |
| sdkfz182b                          | heavy-02   | white slot in LEFT (sure, big)                                     |
| challenger_a30, challenger_a30_43  | medium-01  | turret box 0.1 to 0.15 m above the roof, gap on all sides (sure,   |
|                                    |            | big)                                                               |
| m4a1, m4a1_eng                     | medium-02  | 5 to 15 cm, widest at the rear (sure, big)                         |
| m4a2                               | medium-02  | 4 to 11 cm (sure, big)                                             |
| m4a2_76w                           | medium-02  | 4 to 8 cm, still open side to side (likely, big)                   |
| mk4, mk4_42                        | medium-03  | 6 to 15 cm, open front and rear, sides hidden by track tops        |
|                                    |            | (likely, big)                                                      |
| bt42, bt5                          | light-01   | gap filled by the 1 mm crew box (sure, big)                        |
| bt7a                               | light-01   | gap filled by the 2 mm inturret box (sure, big)                    |
| lvt4                               | light-01   | ring area only no-hit hole_ring and 2 mm inturret (likely, big)    |
| m15_contraereo                     | light-01   | 1 mm crew strip between turret and hull (sure, big)                |
| pz1, pz1_ger2                      | light-02   | gap filled by inturret 6 mm drawn solid (likely, big)              |
| t60                                | light-02   | slight; grey hole_tur and highlights_mto strips under the base     |
|                                    |            | (likely, big)                                                      |
| lancia1ZM                          | btr-01     | flat turret a few cm above the roof, white slot in all side views  |
|                                    |            | (likely, big)                                                      |
| m20                                | btr-01     | MG ring plate 6.4 raised about 0.3 m on a no-hit post; may be      |
|                                    |            | right (question)                                                   |
| staghound                          | btr-03     | wedge under the turret rear, 0.1 to 0.15 m at the rear (sure,      |
|                                    |            | small)                                                             |
| staghound_e1                       | btr-03     | as staghound                                                       |
| staghound_mk3                      | btr-03     | small wedge, about 10 cm in LEFT (likely, small)                   |
| sdkfz4                             | btr-03     | launcher box about 0.5 m above the roof on a small pedestal        |
|                                    |            | (likely, small)                                                    |
| zgkw303f                           | btr-03     | gun box about 0.5 m above the small turret (likely, small)         |
| 22                                 | cannon-01  | turret box about 0.2 m above the stands and cross base (likely,    |
|                                    |            | small)                                                             |
| 37mm_flak_36_fix                   | cannon-01  | turret and shields about 7 cm above the base; 37mm_flak_36 on the  |
|                                    |            | same model looked touching (likely, small)                         |
| mk10                               | cannon-03  | turret is a shield-like plate about 7 cm above the pedestal        |
|                                    |            | (likely, small)                                                    |
| mk10_single                        | other-02   | as mk10 (likely, question)                                         |

Open mounts: btr-02 puts 9 units in its own group "open mount with no ring" (pedestal or shield on an open bay):
np_m15a1, np_sdkfz251_10, np_sdkfz251_17, np_sdkfz8_flak, np_t15, np_t19, np_t48, np_t48_en, np_t48_us. None shows a
gap finding.

### 2.4 Totals per list

| List      | Ring | Uncovered | Raised no ring | No gap | No turret | Note                           |
|-----------|------|-----------|----------------|--------|-----------|--------------------------------|
| heavy-01  | 0    | 0         | 0              | 19     | 14        |                                |
| heavy-02  | 0    | 4         | 8              | 19     | 2         |                                |
| medium-01 | 0    | 0         | 2              | 20     | 12        | file: "uncovered / raised 2"   |
| medium-02 | 0    | 0         | 4              | 23     | 7         |                                |
| medium-03 | 3    | 3         | 2              | 16     | 10        |                                |
| medium-04 | 0    | 0         | 0              | 25     | 9         |                                |
| medium-05 | 4    | 0         | 0              | 18     | 12        |                                |
| light-01  | 0    | 0         | 5              | 17     | 11        |                                |
| light-02  | 0    | 2         | 3              | 16     | 11        |                                |
| btr-01    | 0    | 0         | 2              | 11     | 16        |                                |
| btr-02    | 0    | 0         | 0              | 9      | 11        | + 9 open mount, no ring        |
| btr-03    | 0    | 0         | 5              | 3      | 21        |                                |
| cannon-01 | 0    | 0         | 2              | 8      | 22        |                                |
| cannon-02 | 0    | 0         | 0              | 1      | 31        |                                |
| cannon-03 | 0    | 0         | 1              | 5      | 26        |                                |
| cannon-04 | 0    | 0         | 0              | 1      | 31        |                                |
| cannon-05 | 0    | 0         | 0              | 0      | 28        |                                |
| car-01    | 0    | 0         | 0              | 5      | 23        | no gap = gun or launcher mount |
| car-02    | 0    | 0         | 0              | 0      | 28        |                                |
| car-03    | 0    | 0         | 0              | 0      | 27        |                                |
| other-01  | 0    | 0         | 0              | 0      | 28        |                                |
| other-02  | 0    | 0         | 1              | 0      | 26        | 120mm_l50_single: turret, no   |
|           |      |           |                |        |           | hull                           |
| Total     | 7    | 9         | 35             | 216    | 406       | + 9 open mount = 682           |

## 3. Top findings across all lists

Ranked by: sure or big first; then holes a shot passes through; values that look like typing slips; parts with names
the game would not recognise; left / right swaps; then other big findings. Rows marked "known" repeat a first-find the
reviewer confirmed.

| #  | Unit(s)                      | What                                               | List       | Sure, severity |
|----|------------------------------|----------------------------------------------------|------------|-------------|
| 1  | turan3, turan3_vet           | body2 top is a 0.1 "inner face" in the def but     | medium-05  | likely, big |
|    |                              | shows as a wide band across the whole nose between |            |             |
|    |                              | two 75 mm plates; a frontal shot at the joint      |            |             |
|    |                              | meets 0.1. Reviewer: worst of the list             |            |             |
| 2  | m4a3e8_fury                  | outer engine volume reads 0.1 over the whole       | medium-02  | sure, big   |
|    |                              | engine deck and most of the rear plate; m4a3e8 on  |            |             |
|    |                              | the same model reads 19.5 / 38.1                   |            |             |
| 3  | a6m_m21_86,                  | fuselage, cockpit, tail, hatch and gear read 0 on  | other-01,  | sure, big   |
|    | a6m_m21_86_single            | every face; shots at most of the plane pass        | other-02   |             |
|    |                              | through                                            |            |             |
| 4  | np_t48_en, np_t48_us         | gun shield reads 0 on every face; np_t48 on the    | btr-02     | sure, big   |
|    |                              | same model reads 10                                |            |             |
| 5  | m4a1, m4a1_eng, m4a2,        | turret 4 to 15 cm above the roof, no ring: open    | medium-02  | sure, big   |
|    | m4a2_76w                     | slot side to side (older Sherman model; one fix    |            |             |
|    |                              | likely covers all four)                            |            |             |
| 6  | kv1_40, kv1_41, kv8_41,      | turret raised with no ring, slot open; on          | heavy-02   | sure, big   |
|    | kv1s, kv1s_42, kv1s_guard,   | pzkpfw756 a no-hit ram box makes it look covered   |            |             |
|    | pzkpfw756, sdkfz182b         |                                                    |            |             |
| 7  | m26_pershing,                | open slot behind and under the mantlet             | heavy-02   | sure, big   |
|    | m26_pershing_vet, m26e4,     |                                                    |            |             |
|    | m26e4_ace                    |                                                    |            |             |
| 8  | challenger_a30,              | turret floats 5 to 15 cm over the roof with        | medium-01, | sure, big   |
|    | challenger_a30_43,           | nothing in the gap; on 38t_b the 1 mm crew box     | light-02   |             |
|    | pzkpfw38t_b, t26             | shows through                                      |            |             |
| 9  | mk3, mk3_43                  | band round the turret base is only 2 mm interior   | medium-03  | sure, big   |
|    |                              | boxes and body1 0.1                                |            |             |
| 10 | m12gmc, m12gmc_vet           | body4 0.1 strip about 1.6 m x 10 cm on both lower  | medium-02  | sure, big   |
|    |                              | hull sides                                         |            |             |
| 11 | grille                       | right hull side: the outer face is the inventory   | light-01   | sure, big   |
|    |                              | box at 0.1; the left reads 15                      |            |             |
| 12 | cometa34, cometa34_elite_gun | body4 right lower front reads 0.1, the same spot   | medium-01  | likely, big |
|    |                              | on the left 42.5                                   |            |             |
| 13 | marder_3m, marder_3m_ss      | body1_vol01 is a large 0.1 area on the right side  | light-01,  | likely, big |
|    |                              | of the fighting compartment; left only a thin      | light-02   |             |
|    |                              | strip                                              |            |             |
| 14 | kv1s, kv1s_42, kv1s_guard    | mantlet2 front and top 4 mm, beside mantlet 83.8   | heavy-02   | likely, big |
|    |                              | and turret 75.3                                    |            |             |
| 15 | brummbar, brummbar_early,    | mantlet 250 mm, 2 to 2.5 times the casemate front; | heavy-01,  | likely, big |
|    | ho-ri, ho-ri_1               | medium-01 calls it a likely typing slip (25.0 or   | medium-01  |             |
|    |                              | doubled)                                           |            |             |
| 16 | karlthor                     | gun 192 mm on all faces; the 155 mm guns read 53   | cannon-02  | likely, big |
|    |                              | to 65                                              |            |             |
| 17 | ss-d, ss-ki, ss-ki_single    | front tool fork / fork1 800 mm on every face       | light-02   | likely, big |
|    |                              | (fork2 / fork3 read 0); a slip unless meant as a   |            |             |
|    |                              | shield                                             |            |             |
| 18 | sdkfz234, sdkfz234_ger2      | gun over the mantlet reads 80.6 / 40.3 against     | btr-02,    | see note    |
|    |                              | turret front 30                                    | btr-03     |             |
| 19 | m5                           | barrel gun / gun1 7 mm, the trail figure; the same | cannon-03  | likely, big |
|    |                              | gun on np_m5cannon reads 34                        |            |             |
| 20 | 120mm_l50, 120mm_l50_single, | big gun barrels at 7 mm (120 mm gun house too)     | cannon-01, | likely,     |
|    | mk10, mk10_single            |                                                    | cannon-03, | small       |
|    |                              |                                                    | other-02   |             |
| 21 | blitz3_6eng_ger2             | every value differs from blitz3_6eng on the same   | car-01     | sure, big   |
|    |                              | model (class defaults); inventory 8 mm, thicker    |            |             |
|    |                              | than any outer plate                               |            |             |
| 22 | pzkpfw756                    | hull front body4-6 reads 25 / 20.7 against 90      | heavy-02   | likely, big |
|    |                              | sides                                              |            |             |
| 23 | stug4g                       | whole front 30, no thicker than sides and rear;    | medium-04  | likely, big |
|    |                              | stug3g reads 80                                    |            |             |
| 24 | crusaderaa1, crusaderaa2,    | large upper front face body2 9 mm, thinner than    | medium-01  | likely, big |
|    | crusaderi, crusaderics,      | sides 14 and rear 28.2                             |            |             |
|    | crusaderii                   |                                                    |            |             |
| 25 | Pz III family and stug3g     | hull rear 50, as thick as the front                | medium-03, | likely, big |
|    | family (13 sheets, see 4.8)  |                                                    | medium-04  |             |
| 26 | 5_cm_granatwerfer_36         | barrel named "goon", not "gun"; gun scripts and    | other-02   | likely, big |
|    |                              | the gun* class miss it                             |            |             |
| 27 | m7518 (also m1139, m149,     | capitalised Crew / Inventory not treated as        | medium-03, | likely, big |
|    | m149_vet)                    | interior; on m7518 they show solid through a front | medium-02  |             |
|    |                              | seam                                               |            |             |
| 28 | type41_mountaingun           | both wheels on the tank-left side, wheelright      | cannon-05  | sure, big   |
|    |                              | labelled there; the right side has no wheel        |            |             |
| 29 | flak38                       | four guns and both shields face the rear;          | cannon-02  | sure, big   |
|    |                              | shield_left / shield_right swapped (known)         |            |             |
| 30 | 44m_buzoganyveto             | shield runs fore and aft along the left side; the  | cannon-01  | sure, big   |
|    |                              | front is open                                      |            |             |
| 31 | k18                          | "turret" is a 3.9 x 2.3 m, 7 mm wall across the    | cannon-02  | likely, big |
|    |                              | front; no body, wheels or trails                   |            |             |
| 32 | sdkfz303                     | interior boxes float 0.4 to 0.5 m above the        | light-02   | sure, big   |
|    |                              | Goliath body, solid in every view                  |            |             |
| 33 | lcvp                         | 0.3 to 0.4 m gap between side plates and           | other-01   | likely, big |
|    |                              | body_rear, filled only by no-hit boxes             |            |             |
| 34 | tacam_t60                    | 0.4 m slot between the gun shields; a frontal shot | light-02   | likely, big |
|    |                              | goes into the compartment                          |            |             |
| 35 | centurion, su152, bt42, bt5, | crew box (centurion also inventory) solid outside  | heavy-01,  | sure, big   |
|    | bt7_35, bt7_35k, bt7_37_0,   | the hull, met before any plate                     | heavy-02,  | (su152      |
|    | bt7_37_1, m9053, m9053_vet,  |                                                    | light-01,  | likely)     |
|    | panhard_rom                  |                                                    | medium-03, |             |
|    |                              |                                                    | btr-02     |             |
| 36 | su85, su85_guard, su100,     | incasemate 2 mm pokes out at the casemate base     | medium-05  | likely, big |
|    | su100_guard, su122           |                                                    |            |             |
| 37 | pz4g, pz4g_42, pz4g_ger2     | inturret 2 mm pokes through the turret roof edge;  | medium-04  | likely, big |
|    |                              | pz4h lists it as interior                          |            |             |
| 38 | k50_tractor                  | 15 mm gun_breech outside on a tractor with no gun; | car-02     | sure, big   |
|    |                              | thickest face on the sheet                         |            |             |
| 39 | bedford_eng                  | 1 mm inventory box forms the right side of the     | car-01     | sure, big   |
|    |                              | bed; the left side is bodyback                     |            |             |
| 40 | stug4g_vet                   | body2 top and bottom set 0.1 as "not exposed" but  | medium-05  | likely, big |
|    |                              | seen from outside                                  |            |             |
| 41 | fiat35, fiat35_ai,           | no engine volume at all                            | car-01,    | likely, big |
|    | fiat35_art, fiat35_bomb,     |                                                    | car-02     |             |
|    | fiat35_eng, fiat35_inf,      |                                                    |            |             |
|    | fiataa35                     |                                                    |            |             |
| 42 | gun_carrier_3_inch, maxson,  | no gun, barrel or shield volume (3-inch gun and    | btr-01,    | likely, big |
|    | maxson_fix, np_sdkfz250_10   | shield; quad .50 barrels; 3.7 cm gun shield)       | cannon-03, |             |
|    |                              |                                                    | btr-02     |             |
| 43 | ot34_2                       | turret roof reads the 70 front figure from above;  | medium-03  | likely, big |
|    |                              | turret sides and rear 20                           |            |             |

Note to row 18: the files disagree on how bad it is. btr-02 (sdkfz234) marks it unsure, question; btr-03
(sdkfz234_ger2) marks it likely, big.

## 4. Patterns that repeat across lists

### 4.1 Interior boxes showing outside (S10)

Interior boxes drawn solid outside the skin, or left out of the INTERIOR PARTS table, so a shot meets them before a
plate. light-02 calls it the most common fault in its list.

- crew (1 mm): centurion (also inventory) [heavy-01]; kv1_40, kv1_41, kv8_41, kv1s, kv1s_42, kv1s_guard, su152
  [heavy-02]; m149, m149_vet, m4a3e8_fury [medium-02]; m7518, m9053, m9053_vet [medium-03]; bt42, bt5, bt7_35,
  bt7_35k, bt7_37_0, bt7_37_1, m15_contraereo [light-01]; pzkpfw38t_b [light-02]; panhard_rom [btr-02].
- inturret / inbody / incasemate (2 mm; pz1 6 mm): chi-ri, chi-ri_2 [heavy-01]; m4a3_105, m4a3_75, m4a3_zippo, m4a3c
  (turret rear seam), m19 [medium-02]; mk3, mk3_43 [medium-03]; pz4g, pz4g_42, pz4g_ger2 [medium-04]; su85,
  su85_guard, su100, su100_guard, su122, and t34_2, t34_2_ger, t34_2_guard (doubt: gap or poke-out) [medium-05]; bt7a,
  lvt4, m5a1, m5a1_eng, m8, ha-go, ho-ni_3, m24 [light-01]; mk7, mk7_43, pz1, pz1_ger2 [light-02]; ho-ha3mgun,
  ho-ha3mgun_single, mk2daimler, mk2daimler_43, mk2daimler_lj [btr-01]; sdkfz251_1, sdkfz251_1_late,
  sdkfz251_1_late_single, sdkfz251_1_late_ss, sdkfz251_1_single, sdkfz251_1_stuka, universal_carrier,
  universal_carrier_ptrs [btr-03]; bedford, bedford_art, bedford_inf, blitz3_6, blitz3_6_ger2, blitz3_6art,
  blitz3_6art_ger2, blitz3_6inf, blitz3_6eng, blitz3_6eng_ger2, blitz3_6f, dodgewc55 [car-01]; zis5, zis5art, zis5inf
  [car-03].
- inventory: centurion [heavy-01]; m12gmc, m12gmc_vet (open bay), m4a3e8_fury [medium-02]; grille, marder_3m
  [light-01]; marder_3m_ss [light-02]; m2halftrack [btr-01]; np_m5, np_t48 (seen through the open bay, question)
  [btr-02]; sdkfz8, t20, t20_fin, universal_carrier, universal_carrier_ptrs, zgkw303f [btr-03]; 280br5 [cannon-01];
  karlthor (floats 0.4 m) [cannon-02]; bedford_eng, blitz3_6m, bm13, fiat35 family (6) [car-01]; fiataa35, gazaaa4m,
  isuzutx40_aa, isuzutx40_eng, isuzutx40_mort (open beds) [car-02]; universal, zis5eng [car-03].
- gun_breech: l335, l335c [light-01]; pz1, pz1_ger2, t60 [light-02]; gun_carrier_3_inch [btr-01]; sdkfz301wanze,
  steyr_rso, t20, t20_fin, universal_carrier, universal_carrier_ptrs, wasp (25 mm from the tank_unarmed area values,
  one source) [btr-03]; k50_tractor [car-02].
- engine, fuel and other boxes: engine faces under the nose on jagdpanzer_iv_l48, jagdpanzer_iv_l48_ss, m4a2
  [medium-02] and pz5a, pz5d [medium-04]; su76 engine past the right side [light-02]; csaba39m, csaba40m engine strip
  out of the rear, fuel on ho-ha3mgun, lancia1ZM, m3a1scout, ot_floor on ha-to [btr-01]; wasp engine [btr-03]; engine
  25 on 203b4, 280br5 (guns with no engine) [cannon-01]; pg1, pg1_single engine and fuel at deck level [other-01,
  other-02]; zis_30 ot_floor, pzkpfw38t_aufk plate_mantlet [light-02]; staghound, staghound_e1 plate_mantlet [btr-03];
  l35lf internal_components [light-01]; sdkfz303 all interior boxes [light-02].

### 4.2 Outer faces at 0.1 mm or 0 mm

Many may be edges seen side-on or the plane-group rule; the reviewers ask for a --json re-run or one game shot per
family. The large areas are in section 3.

- heavy-01: unlabelled 0.1 body# in the legend of chi-ri, chi-ri_2, churchill_avre, churchill_kangaroo (also engine),
  is122, is122_guard; ho-ri_1 slot between hull and track filled only by highlights_mto at 0.
- heavy-02: kv1_40, kv1_41, kv8_41, kv1s, kv1s_42, kv1s_guard, su152, pzkpfw756 (likely, big); strips on m26_pershing,
  m26_pershing_vet, m26e4, m26e4_ace; sdkfz182b belly.
- medium-01: achilles, achilles_elite_gun (sponson undersides), archer, cometa34, cometa34_elite_gun, all five
  Crusaders (engine underside), crusaderi, crusaderics, hummel; hidden 0.1 on grant_m3, grant_m3r.
- medium-02: kblitz, m1139, m149, m149_vet, m12gmc, m12gmc_vet, m36b1 (belly rear, full width), m4a1, m4a1_eng,
  m4a1_76w, m4a1_76w_eng, m4a2, m4a2_76w, m4a3_105, m4a3_75, m4a3_zippo, m4a3c, m4a3e2_jumbo, m4a3e2_jumbo_76,
  m4a3e2_jumbo_76_vet, m4a3e8, m4a3e8_fury. 0 mm: shieldl1 / shieldr1 on m4a1_76w and m4a1_76w_eng (m4a1: 5).
- medium-03: m4a4_firefly family, m4a4_firefly_tulip, m7, m7_eng, m7518, m9053, m9053_vet, mk2a, mk3, mk3_43, mk6,
  mk6_42 (belly strips nearly full length), nashorn, nashorn_ger2, nashorn_ss, ostwind, ostwind_ger2.
- medium-04: pz3e (hidden), pz3f, pz3f_ger2, pz4d, pz4e, pz4f, pz5d, sdkfz138_1 (whole compartment roof), sig33b,
  stug3e, stug4g.
- medium-05: stug4g_vet, turan1, turan1_44, turan2, turan2_vet, turan3, turan3_vet, welberwind, zrinyi1, zrinyi2;
  tilted spare track back faces on su100 (detail1) and su85 (detail5); su122 zipl1 0 on every face.
- light-01: P40, bt42, bt7_35, bt7_35k, bt7_37_0, bt7_37_1, grille, ha-go, ho-ro, ke-nu, l335, l335c, l35lf, m18,
  m3stuart_early, m3stuart_eng, m8, marder_3h, marder_3m.
- light-02: marder_3m_ss, t26, tacam_r2, tacam_t60, toldi1, toldi1_rocket, toldi2, zis_30.
- btr-01: ab41, ba11 (turret edges), ha-to, ho-ha3mgun, ho-ha3mgun_single, m16, m2halftrack, m2halftrack_2, the eight
  m3 sheets, m4halftrack (lower rear band on every US halftrack).
- btr-02: np_m15a1, np_m5, np_t15, np_t19, np_t48, np_t48_en, np_t48_us, np_sdkfz231, np_sdkfz250_1, np_sdkfz250_10,
  np_sdkfz250_9, the seven np_sdkfz251 sheets, panhard_rom. 0 mm: np_t48_en, np_t48_us shield.
- btr-03: sdkfz234_1 (roof area larger than the open ring), sdkfz251_1 family, sdkfz301wanze, staghound, staghound_mk3
  (belly), t20, t20_fin, universal_carrier, universal_carrier_ptrs.
- car-03: np_sdkfz251_1, np_sdkfz251_1_late_single, np_sdkfz251_hun, np_sdkfz251_10, np_sdkfz251_16, np_sdkfz251_1w
  (nose, belly, driver roof); glass 0 on np_sdkfz8, np_sdkfz8_single.
- cannon and other lists, 0 mm: 155mm_mle1917 limber [cannon-01]; inventory 0 on bl72 [cannon-01] and the flak36a
  family, longtom_155mm, m115 [cannon-02] (interior, likely harmless); a6m fuselage, il-2 propeller1 / propeller2 and
  cabin, ju-52 flaps, p-51mustang body1, details, flaps, lamp1, and p-51 cabine 0.1 [other-01, other-02].

### 4.3 Default values on wheels, body and engine

Cars and trucks: car-02 explains the split. Defs without their own "area" lines fall back to
resource/properties/car.ext: body 4, engine 6 as an outer box, wheels 2, cabin 1.5 (owner decision 59.1 b, tagged [I]
there). Defs with area lines read body 2 or 1.5, engine 1.5 inside, wheels 0.5. The guide says car body 3 mm or less
and wheels 0.5. One owner answer settles all of these rows.

- 4 / 6 / 2 set: blitz3_6eng_ger2, blitz3_6m, dodge [car-01]; gaz67, gmc_cckw, gmc_fuel, horch, kfz15, kubel [car-02];
  willysat, universal [car-03].
- Sisters on the 2 / 1.5 / 0.5 set: blitz3_6eng, dodgewc55, gaz67b, gmc, kfz15_gun, kubel_mgun, np_willysmb.
- Wheels 2 only: guzzi-sa500, hd, m72 [car-02]; r12, r12_34, r12_ger2, type97 [car-03]; most armoured cars [btr-01];
  the whole sdkfz234 family against 0.5 on sdkfz231, sdkfz222, sdkfz223, sdkfz232 [btr-02].

Gun wheels: the guide gives 4 for towed guns; the sheets use five figures.

- 0.5: bofors, the 37 mm guns, bl45, bl6, bl72, 75mm_leig18, the 2 cm flak [cannon-01]; elite_resita, cannone9053,
  flak18 and flak36a families, longtom_155mm, m114, m115 [cannon-02]; m1_57mm, m2a1l, m3cannon, m5, m8_howitzer,
  np_m5cannon, nebelwerfer41 [cannon-03]; pak36 family and the rest of cannon-04; skoda_75mm_gebirgskanone, swg41,
  type2_20mm, type4_75mm, type4_75mm_elite, type4_200mm, type4_200mm_elite, type_89, vickers [cannon-05].
- 1: 76mm_m1909, 76mm_m1909_bul, 76mm_m1909_fin [cannon-01]; cannone7527 [cannon-02]; t91_105m, type41_mountaingun
  [cannon-05].
- 3: dshk_stank [cannon-02]; maxim [cannon-03].
- 4: bs3, 15_cm_sig33, 17cm_kanone [cannon-01]; bs3, d1, lefh18, k61 [cannon-02]; m30_1938, m37 family, np_52k,
  np_ml20, morser18 [cannon-03]; pak38, pak40, sfh18 [cannon-04]; t90_75m, type96_150mm, zis family [cannon-05].
- 6: 155gpf, 155mm_mle1917 [cannon-01].

Tracks read 20 mm mod-wide, also on unarmoured tractors and trucks (btr-03, car-03, car-02 k50_tractor); on
full-height track boxes this makes the lower side the thickest face of a soft vehicle.

### 4.4 Gun barrels with very thin values

- 7 mm: 120mm_l50 and 120mm_l50_single gun1 / gun2 [cannon-01, other-02]; m5 gun / gun1, against 34 on np_m5cannon
  [cannon-03]; mk10 and mk10_single [cannon-03, other-02]; oerlikon_fix gun / gun1, against 10 on oerlikon
  [cannon-04]; flak38 2 cm barrels, against 10 on flak38_wheeled [cannon-02].
- Other low ones: nebelwerfer41 tube 3, against 5 on nebelwerfer42 [cannon-03]; pak57 18 below pak47 24 and pak36 19
  [cannon-04]; type2_20mm and type2_20mm_stand 10, thin for a 2 cm (first-find) [cannon-05].
- The other way, for balance: karlthor 192 [cannon-02]; sdkfz234 / sdkfz234_ger2 80.6 / 40.3 [btr-02, btr-03]; as423
  24 on a 2 cm gun [car-01]; obice14940 67, same as obice210, while sfh18 reads 48 [cannon-04]; wespe gun 34
  [light-02]; nimrod gun 21 [light-02]; solothurn_hun whole rifle one 10 mm box [cannon-05].
- Cradle or recoil cylinders named gun2 (or gun1-3) at the full barrel figure: bs3_guard, lefh18, lefh18_ger2
  [cannon-02]; m2a1l, m2a1l_vet, m30_1938, m30_1938_41, np_m5cannon, np_m5cannon_43 [cannon-03]; pak38, pak38_elite,
  pak38_ger2, pak43, pak43_vet [cannon-04]; type96_150mm [cannon-05].

### 4.5 Missing parts

- Cupolas: is1, is1_guard, is122, is122_guard [heavy-01]; kv1s, kv1s_42, kv1s_guard, kv85, kv85_guard, m26_pershing,
  m26_pershing_vet, m26e4, m26e4_ace, pz6e_hun, pz6e_hun_vet, pzkpfw756, sdkfz182b [heavy-02]; challenger_a30,
  challenger_a30_43 [medium-01]; m4a1, m4a1_eng [medium-02]; m4sherman [medium-03]; pz4j, pz4j_vet, pz5a, pz5d, stug4g
  [medium-04].
- Mantlets: cromwell_mk_iv, cromwell_mk_vi, cromwell_mk_vii, cromwell_mk_viii, challenger_a30, challenger_a30_43
  [medium-01]; m7518 (no mantlet or gun shield) [medium-03]; t34_3_43, t34_3_elite, t34_3_fin, t34_3_fin_vet, t34_41
  (def sets armor_mantlet, model has none), t34_42, t34_42m, zrinyi1, zrinyi2 [medium-05]; bt7a, m3stuart_early,
  m3stuart_eng [light-01]; pz1b, pz1b_ger2 [light-02]; pz_turret [cannon-04].
- Gun or barrel volumes, "gun" named in the def but not in the model: crusaderaa2 [medium-01]; kblitz, m19, m4a3_zippo
  [medium-02]; welberwind [medium-05]; l335 [light-01]; t60 [light-02].
- Gun or barrel volumes, none at all: matildamk1, toldi1_rocket [light-02]; ba64, csaba40m, lancia1ZM,
  gun_carrier_3_inch, m4halftrack (mortar), ho-ha3mgun (three MGs), m20 [btr-01]; np_sdkfz250_7 (mortar) [btr-02];
  2cm_flakvierling38, 2cm_flakvierling38_fix, browning_stan, browning_stan_fix, bredasafat77_stan (gun is no hit)
  [cannon-01]; degtyarev_stan, degtyarev_stan_fix, dshk_stan, dshk_zenit [cannon-02]; maxson, maxson_fix, mg34_stan,
  mg34_tower, mg42_stan, mg42_stan_fix [cannon-03]; type1hmg_stan, type1hmg_stan_fix, vickers_stan, vickers_stan_fix
  [cannon-05]; 19 of 21 tripods incl. besa_stan and the mg34 / mg42 lafette sheets (only maxim_1910_30 and
  sg43_goryunov have one) [other-01]; zb53_stan [other-02]; kfz15_gun, kubel_mgun, kubel_mgun_34 [car-02];
  np_willys50, np_willysat, willysat, np_sdkfz251_16 (flamethrower) [car-03].
- Shields: np_sdkfz250_10 [btr-02]; bl45, browning_stan_fix [cannon-01]; cannone9053, degtyarev_stan_fix [cannon-02];
  mg42_stan_fix, np_ml20 (known) [cannon-03]; obice14940, obice210 (question), pak44 (shield named gun_rot)
  [cannon-04]; type1hmg_stan_fix, vickers_stan_fix [cannon-05]; np_willysmb_50 [car-03]. Bipods: bm37, sgrw42,
  type_97_150mm, solothurn_hun [cannon-01, cannon-05]; m1mortar, ml3 [cannon-03].
- Engine volumes: fiat35, fiat35_ai, fiat35_art, fiat35_bomb, fiat35_eng, fiat35_inf [car-01]; fiataa35 [car-02];
  ju-52 (named, not in the model, known) [other-01].
- Interior parts (no crew, inbody or inventory, so no crew loss or ammo fire): is122, is122_guard [heavy-01];
  brummbar_early, flammpz38, hetzer, hetzer_ss, challenger_a30, challenger_a30_43 [medium-01]; m4a1, m4a1_eng
  [medium-02]; m4sherman, pz3_l, pz3_m, pz3_m_flamer [medium-03]; stug3f, stug3f_8, stug4g, pz4j and pz4j_vet partly
  [medium-04]; su76 [light-02]; m2halftrack, m4halftrack (no interior table at all), m2halftrack_2 (inventory only)
  [btr-01]; most np_ sheets [btr-02]; sdkfz234_ger2, staghound, staghound_e1, staghound_mk3, zgkw303f [btr-03]; 3ro
  [car-01]; the six np_sdkfz251 car sheets [car-03].
- Fuel or inventory missing: 3ro, bm8-48, dodge, dodgewc55, fiat626 [car-01]. A name in the def with no shape: crew on
  ba11, ba64, m20, m8grayhound [btr-01], sdkfz234_1 [btr-03], as423 [car-01]; Fuel on zsu37 [light-02].
- Other parts: left front skirt shieldl1 (and shieldr2) on jagdpanzer_iv_l48, jagdpanzer_iv_l48_ss [medium-02]; skirts
  on stuh42, stuh42_vet [medium-05]; zip1, plates and highlights_mto on m4a4_firefly_tulip [medium-03]; sidecar wheel
  on guzzi-sa500 [car-02]; front legs on pak43, pak43_vet [cannon-04]; body, wheels and trails on k18 [cannon-02].

### 4.6 Same value on front, sides and rear

- btr-01: ab41 15, ba11 13, humber 10, lancia1ZM 9, mk2daimler (3 sheets) 14, gun_carrier_3_inch 10, ha-to 12,
  m3a1scout 6.4, m8grayhound turret 19.1. The reviewer reads it as one value per hull, not per face.
- btr-03: sdkfz4 8, zgkw303f 20 (floor and roof too); cab roof and floor equal to the front on sdkfz7_2 (14.5) and
  sdkfz8.
- btr-02: np_sdkfz8_flak 14.5 on every face, floor and flatbed included (likely, big).
- Tanks: bishop casemate 60 all round [medium-01]; stug4g 30 [medium-04]; kv85, kv85_guard turret 94.7 on every side
  [heavy-02]; bt5 13 and most of the bt7_35 front equal to the sides [light-01]; tacam_r2 17 and the nimrod open
  turret 28 all round [light-02]; turan3 kupola 60 on every face, a cylinder volume [medium-05].
- Guns: every carriage part 25 on 17cm_kanone (model morser18) [cannon-01] and morser18 [cannon-03].

### 4.7 Mantlets at 250 mm

- brummbar (casemate front 100) and ho-ri (front 125) [heavy-01]; ho-ri_1 mantlet1 and mantlet2, mantlet2 a wedge on
  the deck that turns hull hits into 250 [heavy-01]; brummbar_early, 250 on every face [medium-01].
- heavy-01 notes elefant (123.3 against 200) and jagdtiger (200 against 250) do not do this. medium-01 reads it as a
  typing slip (25.0 or a doubled figure).

### 4.8 Pz III hull rear 50 mm

- pz3, pz3_ger2, pz3_l, pz3_m, pz3_m_flamer [medium-03]; pz3_m_ss, pz3j, pz3n, pz3n_42, pz3n_ss [medium-04]. The
  engine area rear also reads 50.
- stug3g, stug3g_ace, stug3g_vet: hull rear 50 over 30 sides [medium-04].
- The early pz3e and pz3f read 20 at the rear. medium-04: "one copied value on the later hulls".

### 4.9 Sister sheets that disagree

- heavy-01: churchill_kangaroo hull far thinner than churchill_mk_vii; ho-ri gun_breech 0 against 46 on ho-ri_1, ho-ri
  tracks 20 against 30 on the other heavies.
- heavy-02: tracks 20 on kv1 / kv1s against 30 on kv85 and su152; pz6bh against pz6bh_ace / pz6bh_vet (engine
  convention); pz6e body2 26 against 62 on pz6h; pz6h turret front 130 against 100 on the pz6e family; kv1 identical
  to kv1_42 (question).
- medium-01: cromwell_mk_iv side, rear and floor against cromwell_mk_vi / mk_vii; hetzer and hetzer_ss against
  hetzer_ger2 (volume set).
- medium-02: jagdpanzer_iv_l48 front 60 against 80 on jagdpanzer_iv_ss / _vet; m10wolverine_42 counterweights no hit
  against 43.3; m4a1_76w shields 0 against 5 on m4a1; m4a3e8_fury against m4a3e8; Sherman lower nose 44.1 / 96.4 /
  103.5 / 139.7 by mark; m4a3m belly 12.5 against 25.4.
- medium-03: m4a4 fenders 5 against 10 on the Firefly; m4a4_firefly_tulip against m4a4_firefly; m7 mantlet 12.7
  against 13 on m7_eng; pz3_m_flamer front 80 against 50 on pz3_m.
- medium-04: pz3e engine against pz3f; pz4e engine against pz4d; pz5g belly 25 and roof 30 against pz5a / pz5d;
  inturret outer on pz4g but interior on pz4h.
- medium-05: su85 / su100 without the 94.7 nose beam su122 has; t34_3_fin / t34_3_elite engine sides 60 against 45;
  t34_42m engine set against t34_41 / t34_42; turan2 rear 20 against 25 on turan1; su122 zipl1 0 against 6.
- light-01: m5a1 engine 25 against 10 on m8 (same armor.inc:59 line); l35lf tracks 20 against 15 on l335 / l335c.
- light-02: pz1 turret 6 to 8 against 13 to 15 on pz1b; pzkpfw38t_aufk turret 8 against 15 on pzkpfw38t_b; tacam_t60
  lower hull 10 against 20 on t60.
- btr-01 / btr-02 / btr-03: csaba40m no gun against 10 on csaba39m; np_sdkfz250_9 front 8 against 10 on np_sdkfz250_1
  / _7; np_t48 shield 10 against 0 on np_t48_en / _us; sdkfz234_ger2 no interior table against its 234 sisters.
- cannon: 37mm_flak_36 against 37mm_flak_36_fix (gap) and browning_stan against browning_stan_fix (shield)
  [cannon-01]; dshk_stan against dshk_stank (shield 4 / 8, wheels 0.5 / 3), degtyarev_stan against _fix (shield),
  flak38 against flak38_wheeled (barrel 7 / 10) [cannon-02]; m5 against np_m5cannon (barrel 7 / 34, shields 4 / 8),
  m42 shield 7 against 4.5 on m37 / m43, mg42_stan against _fix, nebelwerfer41 against 42 [cannon-03]; oerlikon
  against oerlikon_fix, pak57 against pak47 [cannon-04]; t91_105m wheels 1 against 4 on t90_75m, type_89 gun 52
  against 53 on the same 155gpf model, type1hmg_stan against _fix [cannon-05].
- car: blitz3_6eng against blitz3_6eng_ger2, dodge against dodgewc55, bedford_eng inventory 1 against 0.2 [car-01];
  gmc against gmc_cckw / gmc_fuel, gaz67 against gaz67b, kfz15 against kfz15_gun, kubel against kubel_mgun [car-02];
  willysat shields 5 against 6 on np_willysat, np_willysmb_50 without the shield kit np_willys50 has [car-03].
- other-02: type97mortar gun 5.5 against 5 on 81mm_brandt_usa. Every _vet, _guard and _single copy in other-02 matches
  its base.

### 4.10 Name typos, odd names and left / right swaps

- Typos: ba11 "wheellleft3" (known) [btr-01]; willysat "shiel2" [car-03]; 5_cm_granatwerfer_36 barrel "goon"
  [other-02].
- Names a rule may not match: dshk_stank barrel named "barrel" [cannon-02]; sdkfz7 wheel volumes with a "_volume"
  suffix [btr-03]; capitalised Crew / Inventory / Engine on m1139, m149, m149_vet [medium-02], m7518, m9053, m9053_vet
  [medium-03], m15_contraereo [light-01]; welberwind unit against the wirbelwind model (name only) [medium-05].
- Covers named as armour: canvas shieldr1 on botond, botond2 [car-01]; canvas "shield" on steyr_rso [btr-03]; bay roof
  "shield" 0.3 on m2halftrack_2 [btr-01]; shield_front, a truck canvas name in the guide, used as the gun shield on
  flak18, flak37, flak18a, flak36a, flak36a_fin, flak36a_vet, flak41 [cannon-02].
- Gun parts under another part's name, which decides the damage rows in cannon.inc: shield named turret on
  37mm_bofors, 75mm_leig18, 37mm_flak_36, 37mm_flak_36_fix [cannon-01], np_m5cannon, np_m5cannon_43 [cannon-03],
  raketenwerfer [cannon-04], type41_mountaingun [cannon-05]; shield named body1 on skoda_75mm_gebirgskanone, gun_rot
  on pak44; trail named turret on 155mm_mle1917, 76mm_m1909 family [cannon-01], pdr25, pdr25_vet [cannon-04]; trail
  named body on 15_cm_sig33, 75mm_leig18, bl6 [cannon-01], cannone7527, land_mattress [cannon-02], m8_howitzer,
  nebelwerfer42 [cannon-03], qf2, qf2_40, raketenwerfer [cannon-04], swg41, type41_mountaingun, type4_75mm arms, skoda
  [cannon-05]. m3grant: the 75 mm sponson mount is "gun2_rot", names look swapped [medium-02].
- Left / right names swapped: strutr / strutl on churchill_avre, churchill_crocodile, churchill_mk_vii [heavy-01];
  standl / standr on 22 [cannon-01]; shields on flak38, flak38_wheeled and wheels on k61, k61_fix [cannon-02];
  pz_turret side plates point-mirrored [cannon-04]; wheels and stands on vickers, both wheels on one side on
  type41_mountaingun [cannon-05]; t34_3_elite screens all shieldl1-6 [medium-05]; right skirts labelled in the LEFT
  view on stug3g [medium-04] and turan1_44 shieldr7 [medium-05].
- Left and right counts differ: pz4h family and pz4j family 6 / 5, pz3_m_ss 7 / 6, pz3n family names shared by hull
  and turret skirts [medium-04]; pz3_l, pz3_m, pz3_m_flamer [medium-03]; turan1_44, turan2, turan2_vet 6 / 7 turret
  screens [medium-05]; m3a1scout shieldl1-2 against shieldr3 [btr-01].
- Left and right values differ: cometa34 (0.1 / 42.5) [medium-01]; centurion engine 80 / 32-51 [heavy-01]; marder_3m,
  marder_3m_ss [light-01, light-02]; staghound front 19 / 8, sdkfz222 and sdkfz223 rear 6 / 9 [btr-02, btr-03];
  sdkfz138_1 body3 6 / 15 [medium-04]; m26e4 shield3 / shield4 [heavy-02]; willysat shield1 / shield3 [car-03];
  bedford_eng bed sides [car-01].

### 4.11 Where the files disagree

- sdkfz234 gun 80.6 / 40.3: btr-02 says unsure, question; btr-03 (sdkfz234_ger2) says likely, big.
- np_sdkfz251_1w rack supports sup1-6 at 15 mm: btr-02 says likely, small; car-03 says likely, big.
- Turret base bands: medium-03 and medium-05 count them as ring volumes; heavy-02 (kv2), medium-02 (m10wolverine
  family, m36) and medium-03 itself (ot34_2) count a band as "no gap".
- Gaps filled by an interior box: light-01 counts them "raised, no ring"; medium-02 counts the m4a3 inturret seam "no
  gap" plus an interior finding; medium-05 counts t34_2 family "no gap (see finding)".
- Open mounts: btr-02 uses its own group "open mount, no ring"; car-01 writes truck gun mounts as "no gap"; car-02
  writes truck AA mounts as "no turret".
- 120mm_l50: cannon-01 counts "no gap (no hull)"; other-02 counts 120mm_l50_single "turret, no hull".
- Off-centre turrets flagged by a scan in first-finds: not confirmed on 37mm_flak_36 (cannon-01) or np_m5cannon
  (cannon-03); np_sdkfz251_17 looks slightly off centre (btr-02).
- t34_0 "stray 94.7" (first-finds) is cleared by medium-05 as the deliberate cast nose beam.
- Gun wheels: the guide says 4, while cannon-03 and cannon-05 say most of their guns use 0.5.

## 5. Units with no findings (84)

| List      | Units                                                                                              |
|-----------|----------------------------------------------------------------------------------------------------|
| heavy-01  | is2, is2_44, is2_elite, is2_elite_44, is2_guard, is2_guard_44, isu122, isu122_44, isu122_guard,    |
|           | isu122_guard_44, isu152, isu152_guard                                                              |
| medium-01 | chi-nu, jagdpanther, jagdpanther_ss, jagdpanther_vet, jagdpanzer_iv                                |
| medium-02 | jagdpanzer_iv_ss, jagdpanzer_iv_vet, m10wolverine, m10wolverine_eng                                |
| medium-03 | panther5g_hungarian                                                                                |
| medium-05 | t34_0                                                                                              |
| btr-03    | type93scout                                                                                        |
| cannon-01 | 2cm_flak38 (known first-finds only), 2cm_flak38_fix, brixia45, bs3                                 |
| cannon-02 | d1                                                                                                 |
| cannon-04 | np_pak40, pak36, pak36_41, pak36_ger2, pak40, pak40_ger2, pak47 (see pak57), qf17, qf17_43, qf6,   |
|           | qf6_42, qf6_43, resita, sfh18 (see obice14940), sfh18_ger2                                         |
| cannon-05 | t90_75m                                                                                            |
| car-02    | fiat626_art, fiat626_inf, gaz67b, gmc, gmc_art, gmc_inf, isuzutx40, isuzutx40_inf, isuzutx40art    |
| car-03    | np_willysmb, np_willysmb_en, schwimmwagen                                                          |
| other-01  | 303_bren_tripod, 303_vickers_mki, 30_browning_m1919a4, browning_30cal, maxim_1910_30,              |
|           | mg34_lafette, mg34_lafette_ger2, mg34_lafette_ss, mg42_lafette, mg42_lafette_ger2,                 |
|           | mg42_lafette_ss, mg42_lafette_vet, sg43_goryunov, type1_stan, type92_stan, type92_stan_mohpa       |
| other-02  | zb53_stan, 4_2_inch_mk_ii, 4_2_inch_mortar_m_2, 60mm_brandt_usa, 81mm_brandt_usa, bm_37,           |
|           | bm_37_guard, ml_3_inch_mk_ii, sgrw_34, sgrw_34_vet, flak41_single                                  |

heavy-02, medium-04, light-01, light-02, btr-01, btr-02, cannon-03 and car-01 have a finding on every unit. Several
other-01 and other-02 tripods are "no findings beyond pattern 1": they still have no gun volume (see 4.5).

## 6. Open questions for the owner

Raised by the reviewers in their "not covered by the guide" parts. One answer each would settle many rows.

 1. Turret seats: should every turret have a ring volume? Does a base band, an interior box (crew, inturret) or a
    no-hit box in the gap count as closing it? What should a ring band read (mk6 has 6 mm)?
 2. Cars: keep the car.ext fallback body 4 / engine 6 / wheels 2 (decision 59.1 b, [I]) or the guide's body 3 or less
    and wheels 0.5?
 3. Gun wheels: which one figure (0.5, 1, 3, 4 or 6)?
 4. Gun part names: one rule for trails (standl / standr) and shields (shield#), since body and turret names run
    crew-kill and gun-break rows?
 5. Should cradle and recoil cylinders (gun2, gun1-3) carry the full barrel figure?
 6. Should MG tripods, mounts and car weapons (MG, recoilless, flamethrower) have a gun volume?
 7. Interior engine boxes with hull figures (75 to 82 mm, kv85 70 on top): is a second thick layer meant?
 8. Do capitalised names (Crew, Inventory, Engine) count as interior parts? One game test settles it.
 9. Stacked add-on plates and big stowage boxes in front of plates (stug3f_8, detail13, detail16, zip1): does the game
    add both volumes or stop at the first?
10. Aircraft: one skin figure (a6m 0, fighters 5) and one propeller rule (0.5 or 10, disc or blades)?
11. Open tops and open bays: is 0.1 on an open top the wanted way; is a raised plate over it right (m8grayhound, m20,
    m2halftrack_2); is a solid inventory box in an open truck bed a fault?
12. Is the 800 mm fork on the ss-d family a deliberate shot stopper?
13. Pixel-identical variant sheets (is2 _44 copies, kv1 / kv1_42, mk3_43, mk2daimler x3, the eight m3 sheets): should
    the later marks differ?
14. Models reused across nations or calibres (bm37, m1mortar, ml3 on sgrw42; type94 on the 81 mm Brandt; hd and type97
    on bmw-r12; browning_m2hb on the .30 model; 303_vickers_mkiv on the MkI): finding or fine?
15. Faces hidden in every view (ho-i mantlet 10, staghound_mk3 turret 50.8, hidden 0.1 body# faces): these need a
    --json re-run; the .json files are not in current/.
16. Mixed poses (limber between open trails on longtom_155mm and m115, flak41 gun elevated at rest, wheels laid flat
    on 20mm_breda_1935 and 22): how should the volumes stand?

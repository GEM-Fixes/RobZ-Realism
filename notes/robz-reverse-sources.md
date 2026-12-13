# RobZ Realism: sources for the reverse speeds (N-811, N-814)

What: the sources found for the real reverse speeds of the 69 gearbox families whose reverse figure was an estimate
[E], and the answer on the six-wheeled Sd.Kfz. 231 and the other rear-driver vehicles. Research only: no mod data
was changed. Written 2026-12-12 for RobZ Realism 1.31.0.
Owner, 2026-12-12: "have open code find sources for those first 2 open" (open items N-811 and N-814).
Open items: notes/robz-open-items.md N-811, N-814, N-815. Gearbox note: notes/robz-gearboxes-and-slopes.md
(section 4 families, section 9 the reverse rule of 2026-12-12).
Raw research: E:\arsenal-tmp\reverse-sources\ (brief.md, efamilies.tsv, parts\*.tsv and *.log.md, REPORT.md).
Two independent research sets were merged: set 1 (german_tracked, german_wheeled, soviet, british, us, axis_minor,
rear_driver) and set 2 (B_soviet, C_german_wheeled, E_us, F_axis_minor, G_reardriver; from a cancelled run, partly
incomplete). Every figure below is a claim with its source, picked by the rank in "How to read".

How to read:
- Tags: [H] a reverse speed (or "same speed both ways", or "no reverse") stated by the source; [H1] derived from
  sourced gear ratios, the sum is in the remark; [E] still an estimate. "[H] game-studio sheet" = an IL-2 Great
  Battles vehicle sheet (a game studio page that names its book sources): stated, but not a period document.
  "[WT backup]" = War Thunder wiki or forum, last backup only: a figure resting on it alone stays [E].
- Source rank (best first): 1 period manual or test report read directly (archive.org text, Lone Sentry, TM);
  2 reference book, or a page quoting one with a page or table; 3 museum or encyclopedia page; 4 IL-2 sheet;
  5 War Thunder (not used for a figure).
- km/h are real-world. "notes" = the real reverse km/h now in the mod for the family's sample def (first def of the
  family in efamilies.tsv); "found" is scaled to that def's real top speed (the share of top the source gives),
  with the figure as stated in brackets.
- Scaling, said once: the notes write the top speed of each def (for some the governed top), so a family's real
  reverse in this note can be lower than the figure in the gearbox note text. Example: kv_5sp is 4.2 km/h in the
  text (at 35 km/h top) and 3.4 here (kv1 at 28 km/h top). Same share, not a contradiction.
- RearGears share = real reverse km/h / game MaxSpeed (forward stays 2/3 of real), as in section 9 of the gearbox
  note; for a def at 2/3 the share is 1.5 x (reverse / top) of the source and the same for every def of a family.
- Def counts come from efamilies.tsv: 374 defs in 69 families (N-811 said 373: the Goliath at 1:1 was not counted).

## 1. Summary

| result                       | families | defs |
|------------------------------|----------|------|
| [H] stated                   | 15       | 146  |
| [H1] derived from ratios     | 8        | 36   |
| [E] still an estimate        | 46       | 192  |

- Of the [H] defs, 66 (ssg76, ssg77, ak7200, mb_h4_churchill) rest on IL-2 game-studio sheets only, and 15 of the
  [H1] defs (olvar_tiger2, variorex_250) are derived from IL-2 sheets of a related vehicle.
- dualdrive_ac_generic is counted [H] with 5 defs: AB 41, Csaba (2) and Panhard are sourced; the AS 42 has a sourced
  layout (one reverse gear) but no speed.
- Five set 1 tags of [H] or [H1] rest on War Thunder alone and were lowered to [E]: hanomag_u50, srg_variorex,
  zf_ssg46, porsche_electric, chi_4x2. torqmatic_m26 stays [E] as suspect.
- Section 4 lists 20 families and 5 single defs (or pairs) ready for a later data pass; 15 rows change the reverse
  by more than 10 percent, the rest confirm the notes.

The ten findings that matter most:
1. T-34, both boxes (24 defs): the 1949 T-34-85 manual states reverse 7.50 km/h (5-speed) and 6.90 km/h (4-speed)
   at 1700 rpm. The 5-speed reverse is a little faster than its 1st gear; the notes were 15 percent low on it.
2. IS, KV-1S, KV-85, ISU, SU-152 (22 defs): the 1944 IS manual gives reverse 4.2 km/h in the low range and 14.7 km/h
   in the high range. The notes had 5.4 and 8.0; the high reverse may not have been usable in service.
3. Panzer III, IV, StuG and their relatives on the ZF SSG 76 / 77 (47 defs): no period figure; IL-2 sheets give
   reverse at 0.138 of the top speed, 25 percent above the notes.
4. Churchill (9 defs): the IL-2 sheet gives 1.7 km/h reverse at 29.3 km/h top, about half of the notes.
5. M5 half-track family (7 defs): TM 9-707 states reverse 9.6 mph, faster than 1st gear; the notes were 27 percent
   low.
6. Kuebelwagen (3 defs): TM E9-803 states reverse 9 km/h, not 15.1. The Schwimmwagen box has the same reverse and
   1st ratios, so about 9.7 km/h, not 12.
7. M18 Hellcat: TM 9-755, quoted on Wikipedia, gives a reverse cruising speed of 20 mph (32 km/h); the notes had 21.7.
   M8 / M20: TM 9-1743 ratios give 12.7 km/h, not 15.2. CCKW and US6 speed plates confirm the 9.6 of the notes.
8. Six-wheeled Sd.Kfz. 231 (N-814): it had a rear driver and reversed fast: 52 km/h on the Daimler-Benz chassis,
   32 km/h on the Buessing-NAG, 62 km/h (= forward) on the Magirus. One slow 9.3 km/h gear is wrong.
9. The "reverse = forward" group is partly wrong: the AS 42 had no rear driver (one reverse gear); the AB 41 rear
   driver had only 4 gears (38.5 km/h); the Panhard 178 reversed through its 4 off-road gears (42 km/h). Confirmed:
   Csaba, Daimler, Sd.Kfz. 234, Sd.Kfz. 232. New candidates: BA-11 (full rear post, up to 90 percent of forward) and
   the Turan (six speeds both ways, one encyclopedia).
10. The Goliath Sd.Kfz. 303 had no reverse at all (only the electric 302 had one). The Elefant 30 km/h reverse is War
   Thunder game modelling and the M26 reverse comes from a page whose forward figures do not fit the tank: neither
   is used.

## 2. All 69 families (most defs first)

| family                 | defs | F/R notes -> found                                  | reverse km/h notes   | reverse km/h found (at the notes top)                                                       | tag                       | source                                                                                                                                                        | remark |
|------------------------|------|-----------------------------------------------------|----------------------|---------------------------------------------------------------------------------------------|---------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------|--------|
| ssg76                  | 29   | 6/1 -> 6/1                                          | 4.4                  | 5.5 (stated 6.7 at 48.5 top, 3000 rpm)                                                      | [H] game-studio sheet     | IL-2 Pz IV G sheet https://il2sturmovik.com/museum/vehicles/pzkpfwiv-ausfg ; F/R TM-E 30-451 https://collection.lonesentry.com/manuals/tme30/ch7sec5sub2.html | Share 6.7/48.5 = 0.138 x 40 = 5.5 (+25 %). Reverse = 1.24 x 1st. No period figure found. [WT backup] 7 at 40. Only set 1 covered it. |
| kv_4x2                 | 22   | 8/2 -> 8/2                                          | 5.4 8.0              | 4.1 and 14.4 (stated 4.2 and 14.7 at 37.7 top, 1800 rpm)                                    | [H]                       | IS manual "Tyazhelyi tank. Rukovodstvo" 1944 https://archive.org/download/pyroclastes1066_gmail_1944 ; ru.wikipedia KV-1S, IS-2                               | Set 2 (manual) over set 1 ([E], nothing found). Check 37.7 x 0.49 / 4.40 = 4.20; OCR shows 14.7 as "И 7", ratio check 37.7 x 0.49 / 1.25 = 14.8. ru.wikipedia: the high-range reverse existed "only theoretically". Same box KV-1S, KV-85, IS, SU-152, ISU (scale by top). |
| hanomag_u50            | 20   | 4/1 x2 (8/2) -> 8/2                                 | 9.3                  | not found; [WT backup] 11.1 (11 at 52)                                                      | [E]                       | F/R Vanguard 32 https://archive.org/details/vanguard-32-sdkfz-251-images ; AFV Weapons Profile 57; TM-E 30-451                                                | Set 1 tagged [H] on the WT figure alone: lowered to [E] by the rules. Set 2 found nothing. Low-range reverse not found. |
| ssg77                  | 18   | 6/1 -> 6/1                                          | 4.4                  | 5.5 (stated 5.9 at 42.8 top, 3000 rpm)                                                      | [H] game-studio sheet     | IL-2 Pz III M and StuG III G sheets https://il2sturmovik.com/museum/vehicles/pzkpfwiii-ausfm , https://il2sturmovik.com/museum/vehicles/stug-iii-ausfg        | Share 5.9/42.8 = 0.138 x 40 = 5.5 (+25 %), same share as SSG 76. [WT backup] Pz III M 10 at 53. sig33b (top 20) takes the same share. |
| t34_5sp                | 12   | 5/1 -> 5/1                                          | 6.5                  | 7.45 (stated 7.50 at 48.3 top, 1700 rpm)                                                    | [H]                       | T-34-85 manual (1949) https://archive.org/stream/nikita_201905/rukovodstvo-po-materialnoj-chasti-tanka-t-34-85-ch.1_%5Barmyman.info%5D_djvu.txt               | Both sets agree. Check 48.3 x 0.756 / 4.95 = 7.38. Reverse a little faster than 1st (6.65). +15 %. Set 2 scaled to 53 (t34_3) = 8.2: same share. |
| t34_4sp                | 12   | 4/1 -> 4/1                                          | 7.6                  | 7.9 (stated 6.90 at 48.3 top, 1700 rpm)                                                     | [H]                       | T-34-85 manual (1949), 4-speed column, same address                                                                                                           | Both sets agree. Check 48.3 x 0.756 / 5.35 = 6.83. Reverse a little slower than 1st (7.40). +3 %. |
| truck_4x2range_generic | 11   | 4/1 x2 -> 8/2 (Lancia 3Ro, Dovunque 33)             | 6.4                  | not found                                                                                   | [E]                       | it.wikipedia Lancia 3Ro, Fiat Dovunque 33                                                                                                                     | Ho-Ha, SOMUA MCG, Dovunque 35 counts not found. Text 7.7 at 60 top = 6.4 at 50 (scaling). |
| chiha_4x2              | 11   | 4/1 x2 -> 4/1 x2 (8/2)                              | 6.0                  | not found                                                                                   | [E]                       | ja.wikipedia Type 97 Chi-Ha; MIS https://lonesentry.com/manuals/japanese-tanks/medium-tanks.html                                                              | MIS text also says 5F1R (conflict inside one document). A WT forum game figure 11/19 not used. |
| opel_blitz             | 10   | 5/1 -> 5/1                                          | 5.3                  | 5.4 (11.5 at 85 top: R 7.39, 5th 1:1)                                                       | [H1]                      | Opel Getriebe-Hauptdaten table p.51 https://archive.org/details/werkstatt-schulungs-leitfaden-1934-1937-4.-auflage-ausgabe                                    | Set 2 (factory table) over set 1 (reverse ratio "?"). Sum 85 / 7.39 = 11.50; x 40/85 = 5.41. Read from the OCR layer: check the scan. Its 1st 7.84 and 4th 1.58 do not fit the notes forward split. |
| ak7200                 | 10   | 7/1 -> 7/1                                          | 3.5                  | 3.4 (stated 4.1 at 55.2 top, 3000 rpm)                                                      | [H] game-studio sheet     | IL-2 Panther D sheet https://il2sturmovik.com/museum/vehicles/pzkpfwv-ausfd ; F/R panther1944.de                                                              | Share 0.074 x 46 = 3.4 (-3 %), the notes hold. [WT backup] 3 at 46. |
| mb_h4_churchill        | 9    | 4/1 -> 4/1                                          | 2.1                  | 1.0 (stated 1.7 at 29.3 top, 2550 rpm)                                                      | [H] game-studio sheet     | IL-2 Churchill IV sheet https://il2sturmovik.com/museum/vehicles/churchill-iv/                                                                                | Sheet names Baryatinsky 1996/2009, Perrett 2002. Share 0.058 x 17.7 = 1.0 (-52 %). Reverse about half of 1st (3.3). Top 29.3 at 2550 rpm fits a forum quote of the instruction book. |
| chi_4x2                | 9    | 8/2 -> not confirmed (Chi-To 4/1 synchromesh)       | 5.0 9.0              | not found; [WT backup] 6.4 12.9 (Ka-Chi)                                                    | [E]                       | ja.wikipedia Type 4 Chi-To; forum.warthunder.com thread 60449 p.93 [WT backup]                                                                                | Set 1 tagged [H1] on a WT forum post quoting Mitsubishi data for the Type 3 Ka-Chi, another vehicle: lowered to [E]. Set 2 [E]. |
| warner_t93             | 8    | 5/1 -> 5/1                                          | 9.6                  | 9.6 (stated 6 mph at 45 mph top, 2750 rpm)                                                  | [H]                       | TM 9-807 https://archive.org/details/TM9-807 ; TM 9-801 https://archive.org/details/TM9-801-Truck2.5Ton6x6GMCCCKW-352353                                      | Set 2 read the speed plates; set 1 [E] (plate not in its OCR text). Reverse = 1st on both plates; low range 2 mph. 72 x 6/45 = 9.6: notes confirmed. |
| tatra_234              | 8    | 6/6 -> 6/6                                          | = forward (90)       | = forward, 90                                                                               | [H]                       | de.wikipedia Sd.Kfz. 234; Catalog of Enemy Ordnance Materiel https://archive.org/details/CatalogOfEnemyOrdnanceMateriel-nsia                                  | Set 2; set 1 [E]. de.wikipedia: "bis zu 90 km/h (vorwaerts wie rueckwaerts)". Catalog: 6 forward, 6 reverse, top 50 mph. Mirror stays. |
| turan_6sp              | 8    | 6/1 -> 6 forward and 6 back (one encyclopedia)      | 7.1                  | not found                                                                                   | [E]                       | ru.wikipedia Turan (tank) https://ru.wikipedia.org/wiki/Туран_(танк) ; onwar 3F3R                                                                             | Set 1 rear-driver part; set 2 found nothing (en/hu wikipedia silent). Section 3. |
| olvar_tiger2           | 8    | 8/4 -> 8/4                                          | 2.0 3.0 4.4 6.4      | 2.8 4.2 6.1 9.1 (Tiger I: 3.7 5.5 8.1 12.0 at 45.0 top)                                     | [H1] game-studio sheet    | IL-2 Tiger I sheet https://il2sturmovik.com/museum/vehicles/pzkpfwvi-ausfh1                                                                                   | Sum: shares 3.7/45 = 0.082, 0.122, 0.180, 0.267, x 34. Assumes the Tiger II box shares equal the Tiger I ones (as the notes do). +40 %. [WT backup] 9 at 38. |
| mb_z5_cromwell         | 8    | 5/1 -> 5/1                                          | 3.0                  | not found                                                                                   | [E]                       | none                                                                                                                                                          | Only a WT value (about 3) in search summaries, not opened. |
| kv_5sp                 | 8    | 5/1 -> 5/1                                          | 3.4                  | not found                                                                                   | [E]                       | ru.wikipedia KV-1; jaegerplatoon.net                                                                                                                          | Gearbox note text 4.2 is at 35 top; 3.4 is at 28 (kv1): scaling, not a conflict. |
| truck_4sp_generic      | 8    | 4/1 -> 4/1 (Japanese trucks)                        | 7.7                  | not found                                                                                   | [E]                       | MIS handbook (lonesentry); ja.wikipedia Type 94 truck                                                                                                         | Lancia 1ZM, Type 93 not found. |
| nuffield_crusader      | 7    | 4/1 -> 4/1                                          | 6.5                  | not found                                                                                   | [E]                       | onwar Crusader I                                                                                                                                              | - |
| m5ht_ihc               | 7    | 4/1 x2 -> 4/1 x2                                    | 12.2                 | 15.5 (stated 9.6 mph at 42 mph top; low range 3.8 mph)                                      | [H]                       | TM 9-707 https://archive.org/details/TM9-707_201405                                                                                                           | Both sets. Reverse faster than 1st (8.5 mph). 68 x 9.6/42 = 15.5 (+27 %). The notes forward steps fit the TM. |
| variorex_250           | 7    | 7/3 -> 7/3                                          | 6.0 9.2 14.0         | 6.4 10.5 15.2 (Sd.Kfz. 10/5: 5.9 9.6 13.9 at 69.6 top)                                      | [H1] game-studio sheet    | IL-2 Sd.Kfz. 10/5 sheet https://il2sturmovik.com/museum/vehicles/sdkfz105 ; same box per TM-E 30-451                                                          | Set 1; set 2 found nothing. Sum: shares 0.085 0.138 0.200 x 76. +7 to +14 %. |
| praga_wilson_cv        | 6    | 5/1 -> 5/1                                          | 4.2                  | not found                                                                                   | [E]                       | en.wikipedia Panzer 38(t)                                                                                                                                     | Panzer Tracts 18 not online. |
| bt7_3sp                | 6    | 3/1 -> 3/?                                          | 13.3                 | not found                                                                                   | [E]                       | t34inform.ru 1939 letter; ru.wikipedia BT-7                                                                                                                   | Box history conflicts (jaegerplatoon says the reverse); the 1939 letter wins: 3-speed from 1937. |
| truck_5sp_generic      | 5    | 5/1 -> Fiat 626 4/1 (conflict), Botond 5-speed      | 8.0                  | not found                                                                                   | [E]                       | it.wikipedia Fiat 626; truck-encyclopedia Botond                                                                                                              | Fiat 626 count needs a second source. |
| dualdrive_ac_generic   | 5    | 5/5 -> AB 41 6/4, Csaba 5/5, Panhard 8/4, AS 42 6/1 | = forward            | AB 41 38.3 top (9.9 11.4 21.4 38.3); Csaba = forward; Panhard 42; AS 42 one gear, not found | [H] per car (AS 42 [E])   | British report https://axisafvs.blogspot.com/p/british-report-on-italian-armoured-cars.html ; en.wikipedia Panhard 178; hu.wikipedia 39M Csaba                | Section 3. Panhard 42 (en.wikipedia, littlewars) against 65 (fr.wikipedia infobox): 42 kept. Family should be split. |
| praga_wilson           | 5    | 5/1 -> 5/1                                          | 4.0                  | not found                                                                                   | [E]                       | tanks-encyclopedia Hetzer (snippet)                                                                                                                           | - |
| moto_4sp               | 5    | 4/0 -> M-72 4/0 stated; R12 by silence              | 4.2 (push)           | none: M-72 had no reverse                                                                   | [E] (M-72 no reverse [H]) | ru.wikipedia M-72; BMW Rundschreiben Getriebe 1942 (wehrmachtsgespann.de)                                                                                     | The push speed is a game choice: no change. |
| torqmatic_m26          | 4    | 3/1 -> 3/1                                          | 10.0                 | 14.5 stated (0-9 mph): SUSPECT                                                              | [E]                       | usautoindustryworldwartwo.com GM Detroit Transmission page                                                                                                    | WARNING: the page gives 3rd 12-20 mph for a 30 mph tank and its ratio labels look inverted. Both sets used this one page. |
| toldi_l60              | 4    | 5/1 -> 5 forward, reverse count not stated          | 6.0                  | not found                                                                                   | [E]                       | hu.wikipedia 38M Toldi I                                                                                                                                      | - |
| bedford_oy             | 4    | 4/1 -> not checked                                  | 8.3                  | not found                                                                                   | [E]                       | -                                                                                                                                                             | Driver handbook on fliphtml5 refused (403). |
| meadows_valentine      | 4    | 5/1 -> 5/1                                          | 4.8                  | not found                                                                                   | [E]                       | -                                                                                                                                                             | A WT value (about 3 at 24) seen in summaries only. |
| ital_4x2               | 4    | 8/2 -> 8/2 (M13/40)                                 | 3.6 6.4              | not found                                                                                   | [E]                       | it.wikipedia M13/40 (Falessi 1976 p.67)                                                                                                                       | - |
| zf_12t                 | 4    | 4/1 x2 -> 8/2                                       | 9.1                  | not found                                                                                   | [E]                       | en.wikipedia Sd.Kfz. 8                                                                                                                                        | TM-E 30-451 leaves the box blank. |
| ford_4sp               | 4    | 4/1 -> not checked                                  | 6.1                  | not found                                                                                   | [E]                       | -                                                                                                                                                             | Ford AA ratios only in a refused forum snippet. |
| daimler_preselector    | 3    | 5/5 -> 5/5                                          | = forward (80)       | = forward, 80                                                                               | [H1]                      | en.wikipedia Daimler armoured car; historyofwar; qrhmuseum                                                                                                    | "5 speed (both directions)": equal speeds follow from the same ratios (derived, not stated). Commercial Motor 1944 page came back empty. Mirror stays. |
| vw_typ82               | 3    | 4/1 -> 4/1                                          | 15.1                 | 9.0 (stated 5.5 mph, 9 km/h at 80 top)                                                      | [H]                       | TM E9-803 German Volkswagen (1944) https://www.ibiblio.org/hyperwar/USA/ref/TM/pdfs/TME9-803.pdf                                                              | Both sets. R 6.6 against 1st 3.60: reverse 0.55 of 1st. -40 %. |
| l3_4x2                 | 3    | 4/1 (+range) -> not found                           | 6.3                  | not found                                                                                   | [E]                       | it.wikipedia L3/35, CV35                                                                                                                                      | - |
| horch_901              | 3    | 5/1 -> 4/1 x2 (TM-E 30-451)                         | 12.0                 | not found                                                                                   | [E]                       | TM-E 30-451 https://archive.org/details/TME-30-4511945                                                                                                        | Normal and cross-country ratios: two reverse speeds, not 5/1. |
| srg_variorex           | 3    | 10/1 -> 10/1                                        | 2.6                  | not found; [WT backup] 6.8 (12 at 71)                                                       | [E]                       | wiki.warthunder.com Pz III E [WT backup]                                                                                                                      | Set 1 tagged [H] on WT alone: lowered. WT share 0.169 against 0.066 in the notes. |
| zf_ssg46               | 3    | 6/1 -> 6/1                                          | 4.0                  | not found; [WT backup] 7.3 (8 at 44)                                                        | [E]                       | wiki.warthunder.com Pz II F [WT backup]                                                                                                                       | Set 1 tagged [H] on WT alone: lowered. |
| staghound_hydramatic   | 3    | 4/1 x2 -> 4/1 x2                                    | 20.7                 | 20.7 or 23.6 (89/4.30 or 89/3.77): unsettled                                                | [E]                       | 1949 Oldsmobile shop manual, 1940 Hydra-Matic instructions (archive.org); ateupwithmotor.com Hydramatic history                                               | Set 1 [H1] 23.6 (R 3.77, "Early Cadillac/Military"); set 2 [H1] 20.7 (civil R 4.30, its forward ratios fit the notes). TM 9-741 prints no ratios and TM 9-729 shows a third set for the M24: kept [E]. |
| synchro5_light         | 3    | 5/1 -> 5/1                                          | 4.1                  | not found                                                                                   | [E]                       | TM 9-726                                                                                                                                                      | - |
| gaz_aa_demult          | 3    | 4/1 x2 -> 4/1 x2 (8/2)                              | 6.4                  | 6.4 (top / 7.82)                                                                            | [H1]                      | ru.wikipedia GAZ-67B infobox and AS1A page (6.40 3.09 1.69 1.00 R 7.82)                                                                                       | Set 2; set 1 [E] (ratios only in a refused forum snippet). Sum 50 / 7.82 = 6.39. Ratios of the modernised GAZ-AA box. Low range not found. No change. |
| universal_carrier      | 2    | 4/1 -> 4/1                                          | 6.1                  | not found                                                                                   | [E]                       | -                                                                                                                                                             | Instruction book on fliphtml5 refused (403). |
| zf_fg31                | 2    | 5/1 -> 5/1                                          | 4.8                  | not found                                                                                   | [E]                       | -                                                                                                                                                             | Pz I is in neither WT nor IL-2. |
| zf_fg35                | 2    | 5/1 -> 5/1                                          | 4.4                  | not found                                                                                   | [E]                       | -                                                                                                                                                             | - |
| zf_g55_8t              | 2    | 4/1 x2 -> not confirmed                             | 8.9                  | not found                                                                                   | [E]                       | TM-E 30-451 (ZG 55, no counts)                                                                                                                                | - |
| zis6_demult            | 2    | 4/1 x2 -> 8/2; BA-11 9/6                            | 8.1                  | 8.1 high, 5.3 low (ZiS-6); BA-11 up to 90 % of forward                                      | [H1] (BA-11 [H])          | ru.wikipedia ZiS-6, ZiS-5, BA-11; armor.kiev.ua BA-11                                                                                                         | Both sets. 62 / 7.63 = 8.13; low 8.13 / 1.53 = 5.31. BA-11 had a full rear driving post: section 3. |
| rso01                  | 2    | 4/1 -> 4/1                                          | 2.2                  | not found                                                                                   | [E]                       | en.wikipedia Raupenschlepper Ost                                                                                                                              | - |
| porsche_electric       | 2    | 1/1 -> electric                                     | 9.0                  | not found; [WT backup] 30 (= forward)                                                       | [E]                       | wiki.warthunder.com Ferdinand [WT backup]                                                                                                                     | WARNING: WT game modelling, not a source. Set 1 tagged [H]: lowered. |
| moto_3sp               | 2    | 3/0 -> hd 3/0; type97 3/1                           | 4.2 (push)           | hd none; type97 not found                                                                   | [E] (hd no reverse [H])   | TM 9-879 https://archive.org/stream/TM9-879/TM9-879_djvu.txt ; ja.wikipedia Type 97 sidecar                                                                   | The Rikuo Type 97 has a real reverse gear: own figure later. |
| meadows_tetrarch       | 2    | 5/1 -> 5/1                                          | 7.7                  | not found                                                                                   | [E]                       | -                                                                                                                                                             | A WT value (about 7) in summaries only. |
| hago_4x2               | 2    | 4/1 -> 4/1, no range named                          | 6.8                  | not found                                                                                   | [E]                       | lonesentry Japanese light tanks                                                                                                                               | A lost-document figure (10) on a WT forum, not opened. |
| m8_m20                 | 2    | 4/1 x2 -> 4/1 x2                                    | 15.2                 | 12.7 (89 / 6.987)                                                                           | [H1]                      | TM 9-1743 https://archive.org/details/TM9-1743                                                                                                                | Set 2; set 1 [E]. Ratios 6.499 3.543 1.752 1.000 R 6.987: reverse = 0.93 x 1st. The notes forward shares do not fit (1st 13.7, not 17.8). -16 %. |
| horch_801_ac           | 2    | 5/1 -> 5/1 (TTT No. 38)                             | 10.7                 | not found                                                                                   | [E]                       | lonesentry TTT No. 38                                                                                                                                         | A WT value (15-16) not used. |
| sixrad_231             | 1    | 5/1 -> rear driver; 6/6 (one weak page)             | 9.3                  | DB 52, Buessing 32, Magirus 62 (= forward)                                                  | [H]                       | de.wikipedia Schwerer Panzerspaehwagen; panzerworld.com/sd-kfz-231-sd-kfz-232 ; historyofwar.org                                                              | Section 3. |
| bt5_4sp                | 1    | 4/1 -> 4/1                                          | 7.8                  | not found                                                                                   | [E]                       | ru.wikipedia BT-5; jaegerplatoon                                                                                                                              | - |
| goliath303             | 1    | 1/1 -> 1/0                                          | = forward 11.5 (1:1) | none: no reverse on the 303                                                                 | [H]                       | en.wikipedia Goliath tracked mine                                                                                                                             | Section 3. |
| humber_4x2             | 1    | 4/1 x2 -> not checked                               | 9.2                  | not found                                                                                   | [E]                       | en.wikipedia Humber FWD (another vehicle)                                                                                                                     | Humber FWD box has R = 1st; the armoured car used another box: not applied. |
| leyland_matilda        | 1    | 6/1 -> 6 forward                                    | 3.6                  | not found                                                                                   | [E]                       | -                                                                                                                                                             | - |
| vw_typ166              | 1    | 5/1 -> 4/1 + Gelaendegang                           | 12.0                 | 9.7 (80 x 0.80 / 6.60)                                                                      | [H1]                      | de.wikipedia Volkswagen Typ 166 (ratio table); TM E9-803 (Typ 82: same 1st 3.60 and R 6.6)                                                                    | Set 2; set 1 [E] (a kit-seller figure of about 9 seen only in a summary). The ratio row stands under the Typ 128 with the 166 row blank: same box assumed (stated). Sum 17.8 x 3.60 / 6.60 = 9.71. Gelaendegang 5.86 gives a crawler of 10.9, not the notes 6. -19 %. |
| m13_4x2                | 1    | 4/1 (+range) -> 8/2                                 | 6.0                  | not found                                                                                   | [E]                       | it.wikipedia M13/40                                                                                                                                           | - |
| t26_5sp                | 1    | 5/1 -> 5/1                                          | 3.7                  | not found                                                                                   | [E]                       | ru.wikipedia T-26                                                                                                                                             | Gear count now sourced (was [I]). |
| mb_z51r_centurion      | 1    | 5/2 -> 5/2                                          | 3.1 6.6              | high reverse "similar to second gear" = 6.6                                                 | [E]                       | en.wikipedia Centurion                                                                                                                                        | Relation sourced; the figure rests on the estimated 2nd gear. Low reverse not found. |
| zf_ssg48               | 1    | 6/1 -> 6/1                                          | 6.0                  | not found                                                                                   | [E]                       | -                                                                                                                                                             | Luchs is in neither WT nor IL-2. |
| torqmatic_900t         | 1    | 3/1 -> 3/1                                          | 21.7                 | 32 (20 mph cruising)                                                                        | [H]                       | en.wikipedia M18 Hellcat, citing TM 9-755 (1945) p.10                                                                                                         | Both sets. A cruising speed, not the maximum; scaled by the 60 mph range top it would be 29.5. +47 %. |
| vz35_6x6               | 1    | 6/6 -> contested (6/6 ru/en, 6/1 de, 5/1 ro)        | = forward (30)       | not found                                                                                   | [E]                       | ru.wikipedia LT vz.35; de.wikipedia LT vz. 35; ro.wikipedia TACAM R-2                                                                                         | Section 3. |
| p26_5sp                | 1    | 5/1 -> not found                                    | 4.8                  | not found                                                                                   | [E]                       | it.wikipedia P26/40                                                                                                                                           | - |

## 3. N-814 and the rear-driver group

### 3.1 Six-wheeled Sd.Kfz. 231 (np_sdkfz231, family sixrad_231)

Answer [H]: the 6-Rad had a second, rear driving position with full controls, and it reversed far faster than one
truck reverse gear allows. Stated reverse top speeds by chassis maker:

| chassis                 | forward km/h | reverse km/h | share of forward | sources agreeing                              |
|-------------------------|--------------|--------------|------------------|-----------------------------------------------|
| Daimler-Benz G 3 a/p    | 70           | 52           | 0.74             | de.wikipedia table; historyofwar (75 %)       |
| Buessing-NAG G 31 p     | 70           | 32           | 0.46             | de.wikipedia; historyofwar (50 %, 19 mph); panzerworld (32) |
| Magirus M 206 a         | 62           | 62           | 1.00             | de.wikipedia; panzerworld (62, 100 %); historyofwar |

- Sources: de.wikipedia "Schwerer Panzerspaehwagen", 6-Rad table (no inline reference; the section cites Spielberger,
  Die gepanzerten Radfahrzeuge Bd. 4, pp. 47-48), https://de.wikipedia.org/wiki/Schwerer_Panzersp%C3%A4hwagen ;
  panzerworld.com/sd-kfz-231-sd-kfz-232 (cites the Geraetbeschreibung D-manual, HWA 1936): "32 km/h, 62 km/h";
  historyofwar.org 6-Rad page; Tactical and Technical Trends No. 39 on lonesentry ("may be driven from either end").
- Conflict settled: panzerworld gives Buessing 75 % and Daimler-Benz 50 %; de.wikipedia (figures) and historyofwar
  (percentages) both give the other way round. Two against one: Daimler-Benz 52, Buessing 32.
- Not found: how many gears worked backwards and the reversing unit. One weak page (quartermastersection) says
  6 forward and 6 reverse; tanks-encyclopedia gives the Magirus base box as 4F 1R (probably without the reverser).
  The per-gear spread backwards is inferred [I]. Panzer Tracts 13 was not reachable.
- The def: np_sdkfz231 has 70 km/h real top (MaxSpeed 46.67), which fits Daimler-Benz or Buessing, not the Magirus.
  Which chassis the model shows is not stated in the def. Proposal in section 4: Daimler-Benz (the most built,
  per historyofwar) = mirror of its Gears, since 52 real is above the game forward top; Buessing = 0.197 0.343 0.686.
  Owner decision; data not changed.

### 3.2 The 18 "reverse = forward" defs of section 9

| def(s)                         | verdict       | evidence and strength                                                                 |
|--------------------------------|---------------|---------------------------------------------------------------------------------------|
| ab41                           | CONTRADICTED  | British report on Italian armoured cars (period test report, transcribed on axisafvs.blogspot.com, rank 1-2): the rear driver can engage up to 4th, 38.5 km/h; the reverse box reverses all gears, 5th and 6th forward only. tanks-encyclopedia: 37 km/h; en.wikipedia: 6 forward, 4 reverse. Strong. [WT backup] 39 agrees. |
| csaba39m, csaba40m             | confirmed     | hu.wikipedia: 5 speeds forward and back; tanks-encyclopedia: "equally as fast in reverse". Encyclopedia, two pages. |
| panhard_rom                    | CONTRADICTED  | en.wikipedia Panhard 178: rear driver used "all four off-road gears", 42 km/h top; littlewars.se repeats 42. fr.wikipedia infobox (no source) says 65 km/h via a reverser. Medium: encyclopedia pages that disagree; 42 kept (two pages, gears named). |
| as423                          | CONTRADICTED  | tanks-encyclopedia and tank-afv: only the front wheels steered, the rear driving position of the AB series was removed; en.wikipedia: 6 forward, 1 reverse. Strong on the layout; reverse speed not found. |
| mk2daimler, _43, _lj           | confirmed     | en.wikipedia: "5 speed (both directions)"; historyofwar and qrhmuseum: second steering wheel at the rear. Equal speeds derived from the same ratios [H1]. |
| sdkfz234 family (8 defs)       | confirmed     | de.wikipedia: up to 90 km/h "vorwaerts wie rueckwaerts"; Catalog of Enemy Ordnance Materiel: 6 forward, 6 reverse. Strong. |
| sdkfz232 (8-Rad)               | confirmed     | TTT No. 32 / eight-wheeled report on lonesentry: "either direction at approximately the same speed", 6 forward 6 reverse; tanks-encyclopedia per-gear table both ways (cites Jentz). Strong. |
| tacam_r2                       | not settled   | ru.wikipedia and en.wikipedia: 6 forward 6 reverse; de.wikipedia LT vz. 35: 6 forward 1 reverse; ro.wikipedia TACAM R-2: 5 forward 1 reverse. No rear driver, no reverse speed. Weak; keep as is until a better source. |

### 3.3 Vehicles that should join the group

- BA-11 (ba11, family zis6_demult): ru.wikipedia BA-11 and armor.kiev.ua: a reverser in the range box gave 9 forward
  and 6 reverse speeds, reverse "up to 90 % of forward", and a full rear driving post. Encyclopedia plus one
  specialist page, set 2 only (set 1 read en.wikipedia, which is silent). Medium. 90 % of 62 = 55.8 real, above the
  game forward top, so the mirror would apply. Its chassis (ZiS-34 line) also differs from the ZiS-6 of bm13.
- Turan I, II, III (turan1, turan1_44, turan2, turan2_vet, turan3, turan3_vet): ru.wikipedia "six speeds forward and
  backward" (planetary box with reduction); onwar 3 forward 3 reverse. en and hu wikipedia are silent; no reverse
  speed anywhere. Weak to medium: a reverse range is likely, its speeds are not known. No rear driver (a tank).
- Zrinyi I, II (zrinyi1, zrinyi2): on the Turan chassis, so probably the same box. Inferred only [I], no source.
- Checked and not joining (single reverse gear, layout sourced): Sd.Kfz. 222 / 223, BA-64, Staghound, M8 / M20,
  Hetzer, Valentine and Archer (driver faces the hull front), Sd.Kfz. 250 (7F 3R, no rear driver). Not settled for
  lack of data: Lancia 1ZM, Humber, Type 93, Toldi, Matilda I and II, Ho-Ha.

### 3.4 Goliath (sdkfz303)

- en.wikipedia "Goliath tracked mine": left, right, forwards and reverse "on the electric driven 302 version only".
  So the petrol Sd.Kfz. 303 had no reverse [H] (encyclopedia, rank 3; no period document found).
- The mod now: MaxSpeed 11.5 at 1:1 with a reverse share of 1, so it reverses at 11.5 km/h, as fast as forward.
- The engine has no "no reverse" (one RearGears list per vehicle): the nearest is a very small share. Owner choice.

## 4. Ready for a later data pass

Only families and defs whose new figure rests on sources of rank 1 to 4. Not applied: the data pass is N-815.
Shares are for every def of the family (same share of top); the km/h are for the sample def.

Applied 2026-12-12 (owner: "Manuals and IL-2"): the rows marked in the last column, 15 families, 151 defs, 138
RearGears lines. Loose tree only, not packed, not run in the game [T]. Records: E:arsenal-tmpeverse-apply.

| family or def           | sample def    | game MaxSpeed | reverse km/h now -> proposed               | RearGears now -> proposed                                        | source rank         | note                                  | applied 2026-12-12              |
|-------------------------|---------------|---------------|--------------------------------------------|------------------------------------------------------------------|---------------------|---------------------------------------|---------------------------------|
| ssg76 (29 defs)         | brummbar      | 26.67         | 4.4 -> 5.5                                 | 0.165 -> 0.207                                                   | 4                   | IL-2 sheet; one share for every def   | applied, 29 defs                |
| ssg77 (18)              | pz3           | 26.67         | 4.4 -> 5.5                                 | 0.165 -> 0.207                                                   | 4                   | IL-2 sheets; sig33b too               | applied, 18 defs                |
| kv_4x2 (22)             | is1           | 24.67         | 5.4 8.0 -> 4.1 14.4                        | 0.219 0.324 -> 0.167 0.585                                       | 1                   | if the high reverse is dropped: 0.167 | applied, 22 defs, both gears    |
| t34_5sp (12)            | su100         | 32            | 6.5 -> 7.5                                 | 0.204 -> 0.233                                                   | 1                   |                                       | applied, 12 defs                |
| t34_4sp (12)            | su122         | 36.67         | 7.6 -> 7.9                                 | 0.209 -> 0.214                                                   | 1                   |                                       | applied, 12 defs                |
| ak7200 (10)             | jagdpanther   | 30.67         | 3.5 -> 3.4                                 | 0.112 -> 0.111                                                   | 4                   | within rounding                       | applied, 10 defs                |
| opel_blitz (10)         | sdkfz4        | 26.67         | 5.3 -> 5.4                                 | 0.2 -> 0.203                                                     | 1 (derived)         | OCR figure: look at the scan first    | applied, 10 defs (scan not seen)|
| mb_h4_churchill (9)     | black_prince  | 11.8          | 2.1 -> 1.0                                 | 0.18 -> 0.087                                                    | 4                   | about half of the notes               | applied, 9 defs                 |
| warner_t93 (8)          | bm8-48        | 48            | 9.6 -> 9.6                                 | 0.2 -> 0.2                                                       | 1                   | no change, now sourced                | no change                       |
| olvar_tiger2 (8)        | jagdtiger     | 22.67         | 2.0 3.0 4.4 6.4 -> 2.8 4.2 6.1 9.1         | 0.087 0.134 0.192 0.282 -> 0.123 0.183 0.27 0.4                  | 4 (derived)         | from the Tiger I sheet                | applied, 8 defs                 |
| tatra_234 (8)           | sdkfz234      | 60            | = forward -> = forward                     | mirror kept                                                      | 3                   | no change                             | no change                       |
| m5ht_ihc (7)            | m3            | 45.33         | 12.2 -> 15.5                               | 0.268 -> 0.343                                                   | 1                   |                                       | applied, 7 defs                 |
| variorex_250 (7)        | np_sdkfz250_1 | 50.67         | 6.0 9.2 14.0 -> 6.4 10.5 15.2              | 0.119 0.182 0.276 -> 0.127 0.207 0.3                             | 4 (derived)         | from the Sd.Kfz. 10/5 sheet           | applied, 7 defs                 |
| daimler_preselector (3) | mk2daimler    | 53.33         | = forward -> = forward                     | mirror kept                                                      | 3                   | no change                             | no change                       |
| vw_typ82 (3)            | kubel         | 53.33         | 15.1 -> 9.0                                | 0.284 -> 0.169                                                   | 1                   |                                       | applied, 3 defs                 |
| gaz_aa_demult (3)       | t20           | 33.33         | 6.4 -> 6.4                                 | 0.192 -> 0.192                                                   | 3 (derived)         | no change, now sourced                | no change                       |
| zis6_demult: bm13       | bm13          | 36.67         | 7.2 -> 7.2 (low range 4.7)                 | 0.197 -> 0.197 (or 0.128 0.197)                                  | 3 (derived)         | no change unless low reverse added    | not applied (owner: leave)      |
| m8_m20 (2)              | m20           | 59.33         | 15.2 -> 12.7                               | 0.257 -> 0.215                                                   | 1 (derived)         |                                       | applied, 2 defs                 |
| vw_typ166 (1)           | schwimmwagen  | 53.33         | 12.0 -> 9.7                                | 0.225 -> 0.182                                                   | 3 (derived)         | same box as Typ 82 assumed (stated)   | applied, 1 def                  |
| torqmatic_900t (1)      | m18           | 59.33         | 21.7 -> 32                                 | 0.366 -> 0.539                                                   | 2                   | cruising figure                       | applied, 1 def                  |
| def ab41                | ab41          | 52            | 52 (mirror) -> 38.3                        | 0.132 0.228 0.444 0.799 1 -> 0.191 0.22 0.411 0.736              | 1 (report via blog) | owner decision                        | not applied (owner decision)    |
| def panhard_rom         | panhard_rom   | 48            | 48 (mirror) -> 42                          | 0.132 0.228 0.444 0.799 1 -> 0.198 0.342 0.667 0.875             | 3                   | owner decision; 42 vs 65              | not applied (owner decision)    |
| defs csaba39m, csaba40m | csaba39m      | 43.33         | = forward -> = forward                     | mirror kept                                                      | 3                   | confirmed                             | no change                       |
| def np_sdkfz231         | np_sdkfz231   | 46.67         | 9.3 -> DB 52 / Buessing 32                 | 0.2 -> DB mirror / Buessing 0.197 0.343 0.686                    | 2 to 3              | owner decision: chassis unknown       | not applied (owner decision)    |
| def ba11                | ba11          | 41.33         | 8.1 -> up to 55.8                          | 0.197 -> mirror of its Gears                                     | 3                   | owner decision; joins the mirror group| not applied (owner decision)    |

Found but not good enough to apply:
- hanomag_u50, srg_variorex, zf_ssg46: the only figure is War Thunder (11.1, 6.8, 7.3 km/h at the notes top).
- porsche_electric: 30 km/h (= forward) is War Thunder game modelling of the electric drive; no period figure.
- torqmatic_m26: 14.5 km/h from a page whose forward figures do not fit a 30 mph tank. Suspect.
- chi_4x2: 6.4 / 12.9 km/h rests on one WT forum post about the Type 3 Ka-Chi, another vehicle.
- staghound_hydramatic: three Hydra-Matic ratio sets, none tied to the T17E1; 20.7 (as now) to 23.6 km/h.
- mb_z51r_centurion: high reverse "similar to second gear" only ties it to an estimated gear.
- as423: one reverse gear is sourced, its speed is not; an estimate would be needed (owner decision).
- turan_6sp and the Zrinyi: a reverse range is likely, no speeds; Zrinyi inferred only.
- goliath303: no reverse is sourced; the engine cannot express it (owner picks a small share).
- tacam_r2 (vz35_6x6): gear layout contested between four wikipedias.
- moto_3sp type97: the Rikuo Type 97 sidecar has a real reverse gear; its speed was not found.
- Outside the 69 [E] families (side finds, not checked against the notes in full): the IL-2 Tiger I sheet gives
  reverse 3.7 5.5 8.1 12.0 at 45 km/h, about 1.32 x forward 1-4 where olvar_tiger1 uses 0.93 x (9 defs); TM 9-729
  says the M24 Hydra-Matic has no reverse of its own, reverse is in the transfer (2.44 against low 2.34), so the
  4.30 reverse assumed for hydramatic_m24 (and probably hydramatic_m5) is wrong.

## 5. Searched and not found; sites that refused

- No reverse figure (two or more searches each, English and the vehicle's language): hanomag_u50 (period),
  truck_4x2range_generic, chiha_4x2, chi_4x2 (period), turan_6sp, mb_z5_cromwell, kv_5sp, truck_4sp_generic,
  nuffield_crusader, praga_wilson_cv, praga_wilson, bt7_3sp, bt5_4sp, t26_5sp, truck_5sp_generic, toldi_l60,
  bedford_oy, meadows_valentine, meadows_tetrarch, leyland_matilda, ital_4x2, m13_4x2, l3_4x2, p26_5sp, zf_12t,
  zf_g55_8t, zf_fg31, zf_fg35, zf_ssg46 and zf_ssg48 (period), srg_variorex (period), ford_4sp, universal_carrier,
  horch_901, horch_801_ac, rso01, synchro5_light, humber_4x2, hago_4x2, porsche_electric (period).
- Wanted but not online: Spielberger and Jentz Panzer Tracts tables (Panzer III, IV, Panther, 38(t), half-tracks,
  6-Rad), TM 9-735 (M26), TM 9-743 (M8 operator), TM 9-1726 / 9-775 (M3 light, LVT), KV-1 manual, Opel D 669/19,
  Horch D 663/1 (title page only).
- Refused or broken (noted and skipped): tanks-encyclopedia.com (HTTP 403 for most agents; one agent read article
  pages listed in its sitemap), fliphtml5.com (403: Bedford and Universal Carrier handbooks), forum.axishistory.com
  (403), ford-trucks.com (403), m.ww2db.com (403), ww2aircraft.net (403), old-wiki.warthunder.com (401),
  DuckDuckGo (captcha), community.battlefront.com (refused before), wardrawings.be (certificate error), Commercial
  Motor archive 1944 and comandosupremo.com (empty pages), Scribd (not tried). The set 2 agents had no web search
  tool (every query cancelled) and worked from direct page reads and the archive.org search.

## 6. A second reading of the same research

A run of the local opencode program worked the same brief at the same time and wrote its own note. It is kept
as E:arsenal-tmpeverse-sources
ote-opencode-version.md (report: REPORT.md there). Where it differs:

- It treats the IL-2 game-studio sheets as pointers only, so ssg76, ssg77 and variorex_250 stay [E] there.
  The owner chose "Manuals and IL-2", so this note and the data use them.
- Churchill reverse: 1.6 km/h there, 1.0 here (the sheet figure taken as a share of the sheet top speed).
- Tiger II top reverse gear: 9.0 km/h there, 9.1 here.
- Check before relying on either: the two Churchill readings (open item N-815).

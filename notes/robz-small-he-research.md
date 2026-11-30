# RobZ: how far small HE kills, research of 2026-11-29

Asked by the owner: "For 34.1 and more broadly he between nothing and 81mm is this blast accurate based on real
things, should it be toned down towards where it was". A research job read manuals, bulletins and reference
pages on the web. Nothing in the mod was changed by it. Not checked by a second reader.
Decisions it serves: robz-open-items.md N-40 (sets 34, 35) and Set 37 (mortar factor).

Tags: [V] read in a fetched source, [?] seen quoted without a source.
Source kinds: P primary (manual, bulletin), S secondary (cites a primary), F forum, hobby site or interview.

------------------------------------------------------------------------------------------------------------

## 1. What was found

- The sources are thin. Almost no wartime manual gives a near-certain "kill" radius. They give "effective",
  "lethal" or "bursting" radii, which are casualty rings: about 9 to 15 m for hand grenades, 18 to 25 m for
  81 / 82 mm mortar bombs.
- The one manual that gives both rings (US FM 3-23.30, M67 grenade, modern) puts the killing radius at one
  third of the casualty radius: 5 m against 15 m.
- Nothing sourced for 20 mm or 25 mm HE, for the 60 mm bomb, for German or British mortar bombs, for rifle
  grenades, or for 45, 57, 75 and 76 mm shells. No British lethal-area report was reached.
- Claude's figures given to the owner from memory before this research (lethal areas per round, a Soviet
  "continuous destruction" radius of 6 m for the 82 mm bomb) were neither confirmed nor contradicted: no
  source for them was reached.

------------------------------------------------------------------------------------------------------------

## 2. Figures (m unless said)

| kind       | round                    | figure                 | what the source calls it            | src | tag |
|------------|--------------------------|------------------------|-------------------------------------|-----|-----|
| grenade    | Soviet F-1               | 15 yd (13.7)           | lethal radius                       | 1   | V   |
| grenade    | Soviet F-1               | 7                      | radius of continuous destruction    | 2   | ?   |
| grenade    | Soviet F-1               | up to 200              | reach of fragments that still wound | 3   | V   |
| grenade    | RG-42 / RGD-5            | 25                     | fragment reach                      | 3,4 | V   |
| grenade    | RGD-33                   | 10 yd / 15 yd          | lethal bare / effective with jacket | 1   | V   |
| grenade    | US Mk 2                  | 10 yd (9.1)            | "quite effective"; fragments 100 yd | 5   | V   |
| grenade    | US M67 (modern)          | 5 kill / 15 casualty   | killing radius / casualty radius    | 6   | V   |
| grenade    | German M39 egg           | 16 yd (14.6)           | effective blast radius              | 7   | V   |
| grenade    | M24 with fragment ring   | 30                     | fragment reach, throw from cover    | 8   | V   |
| grenade    | British No. 36 Mills     | 20 to 35 yd            | danger area                         | 9   | ?   |
| grenade    | Italian OTO / Breda 35   | 10 to 15               | blast radius, uncited               | 10  | ?   |
| discharger | Japanese 50 mm Type 89   | 30 ft (9.1)            | effective bursting radius           | 11  | V   |
| launcher   | US 40 mm M406 (modern)   | 5                      | casualty radius                     | 12  | V   |
| mortar     | US 81 mm M43A1 light     | 25 yd (23)             | "80% frag radius", meaning unclear  | 13  | V   |
| mortar     | US 81 mm M45 heavy       | as a 105 mm howitzer   | bursting radius, in words           | 13  | V   |
| mortar     | 82 mm (modern bombs)     | 18; standing men 30    | radius of damage; "guaranteed"      | 15  | V   |
| mortar     | 82 mm (modern standard)  | 198 / 70 / 41 pieces   | fragments hitting at 5 / 10 / 15 m  | 16  | V   |
| mortar     | 120 mm (modern bombs)    | prone 25, standing 60  | "guaranteed" hit                    | 15  | V   |
| mortar     | US 81 mm (modern)        | 34 to 40 across        | effective bursting area             | 17  | V   |
| autocannon | 40 mm Bofors             | 99% 2, 66% 5, 33% 13   | kill chance, infantry in the open   | 18  | V   |
| gun        | 37 mm M63 / Soviet 37 mm | 99% 0, 66% 0-1, 33% 2-3| same rings                          | 18  | V   |
| gun        | 105 mm M1                | 99% 4, 66% 8, 33% 20   | same rings                          | 18  | V   |

Source 18 does not say how its rings were worked out.

------------------------------------------------------------------------------------------------------------

## 3. Which factor fits (rule: kill radius = Q x 4.24 x metal^0.35, Q 1 for gun shells)

Corrected 2026-11-29, owner: "the amount of metal should make the chance of damage/kill rings larger. The overall kill
range was supposed to stay about the same as when filler was just being factored in". The metal figure is the reach of
the chance rings, not the kill radius; the blast rework waits for the owner's choice of option (robz-open-items.md
N-42).

"Kill" in the mod is the inner, near-certain zone; the wounding zone is a separate chance ring (planned, W8).

| kind             | best fit | why                                                              | how sure   |
|------------------|----------|------------------------------------------------------------------|------------|
| automatic cannon | Q 1      | 40 mm: 3.9 m sits between the 99% ring (2) and the 66% ring (5); | medium for |
|                  |          | Q 2.82 gives 11 m, the 33% ring. 37 mm: 3.4 to 3.8 m is already  | 37 / 40 mm,|
|                  |          | generous. 20 mm: nothing sourced; Q 1 gives 1.9 m.               | low 20 mm  |
| hand and rifle   | Q 1.5    | Q 2.42 lands on the wartime "effective / lethal" figures, which  | medium-low |
| grenades, 50 mm  |          | are casualty rings (Mk 2 9.1 m against 10 yd). One third of the  |            |
| discharger       |          | casualty ring gives about 3 m (Q 0.8); the F-1 "continuous" 7 m  |            |
|                  |          | gives Q 2.0. Q 1.5 sits between (F-1 5.1 m) and keeps the 82 mm  |            |
|                  |          | bomb at 1.5 x a grenade, as the sources' own radii do.           |            |
| mortars          | Q 1.29   | 81 mm 7.7 m and 82 mm 7.8 m against casualty rings of 18 to 23 m;| low-medium |
|                  | (1.0 is  | one third of those is 6 to 8 m = Q 1.0 to 1.3. No wartime        |            |
|                  | possible)| primary kill figure.                                             |            |
| gun shells       | Q 1      | 105 mm 10.4 m sits between the 66% ring (8) and the 33% ring     | low        |
|                  |          | (20): for a near-certain kill Q 1 is on the high side.           |            |

Cautions: blast grenades (M24, M39, OTO, Breda) have much filler and little metal, so a rule on metal alone
cannot match them; there is no kill figure for them. The US 1946 bulletin gives 15 yd for both the F-1 and
the RGD-33 with jacket, which shows how rough the wartime radii are.

------------------------------------------------------------------------------------------------------------

## 4. Sources

1.  US Intelligence Bulletin June 1946, Soviet grenades (P)
    https://3g.lonesentry.com/articles/sovgrenades/index.html
2.  ru.wikipedia, article on the F-1 grenade (S; the 7 m sentence is not cited)
3.  Soviet small-arms manual on hand grenades, 1987, as quoted in a search snippet (S; scan not readable)
4.  ru.wikipedia, article on the RG-42 (S; cites Gusak and Rogachev 1975)
5.  Mk II data sheet citing FM 23-30 (S)  https://www.scribd.com/document/542421308/grenades-us
6.  FM 3-23.30 (2000) (P, snippet)  https://ciehub.info/ref/FM/3-23x30_2000_html.pdf
7.  US Bulletin No. 59, 7 March 1944, German grenades (P)
    https://lonesentry.com/manuals/german-grenades/stick-hand-grenade.html
8.  US Intelligence Report, stick grenade with fragmentation ring (P, snippet)
    https://lonesentry.com/articles/intelligence-report/stick-grenade.html
9.  Bernards manual of grenades (S, snippet)
    https://www.worldradiohistory.com/UK/Bernards-And-Babani/Bernards/Bernards-23-manual-of-grenades.pdf
10. Wikipedia, SRCM / OTO / Breda Mod. 35 (S, uncited)  https://en.wikipedia.org/wiki/SRCM_Mod._35
11. US Intelligence Bulletin May 1943, grenade dischargers (P)
    https://lonesentry.com/articles/intelligence-report/grenade-dischargers.html
12. M406 reference pages (S)  https://man.fas.org/dod-101/sys/land/m406.htm
13. Wikipedia, M1 mortar (S; cites TM 9-1904, 1944)  https://en.wikipedia.org/wiki/M1_mortar
14. FM 17-27, 30 July 1942, para 10 (P; 81 mm WP bursting radius 10 yd)
    https://ibiblio.org/hyperwar/USA/ref/FM/PDFs/FM17-27.PDF
15. ArmiyaInform interview, 2021 (F; modern bombs)
    https://armyinform.com.ua/2021/09/17/shho-treba-znaty-pid-chas-minometnogo-obstrilu/
16. Mezha, 82 mm bomb standard, 2023 (S)  https://mezha.ua/2023/01/12/ukroboronprom-82-mm-mine
17. Gary's reference guide, 81 mm (S; cites FM 23-90)
    https://www.inetres.com/gp/military/infantry/mortar/81mm.html
18. WWII Vehicle and Gun Database (F; method for the radii not stated)
    https://wwiitanks.co.uk/FORM-Gun_Data.php?I=12

------------------------------------------------------------------------------------------------------------

## 5. Not found, where to look next

- No radius for: 20 mm (2 cm Sprgr, Oerlikon, ShVAK), 25 mm, 37 mm AA rounds, the 60 mm M49A2, 5 cm and 8 cm
  German bombs, British 2 inch and 3 inch bombs, Hungarian 36M / 42M, Japanese Type 97 / 99, rifle grenades,
  45 / 57 / 75 / 76 mm shells; no Soviet "continuous / effective destruction" table; no British lethal area.
- Several sites refused the fetch (403) or were over the size limit (FM 23-30 of 1944, TM 9-1904 of 1944).
- Next: BRL "Terminal Ballistic Data" vol. II (1945), the No. 2 ORS North-West Europe report, TM 9-1904,
  Soviet artillery firing tables.

# RobZ: canister muzzle velocity, research of 2026-11-29

Asked by the owner (30.1, 30.2): "do some more research online, general ballistics works".
A research job read manuals, tables and ballistics texts on the web. Nothing in the mod was changed by it.
Not checked by a second reader. Open decisions: robz-open-items.md, Set 32.

Tags: [V] read in a fetched source, [I] worked out here, [?] seen quoted without a source.
Source kinds: P primary (manual, firing table), S secondary (cites a primary), F forum or personal site.

------------------------------------------------------------------------------------------------------------

## 1. What was found

- Only ONE canister velocity has a real source: US 37 mm Canister M2, 2500 ft/s (762 m/s), TM 9-1901 (1944)
  para 44 [V, P]. Same gun's HE M63: 2600 ft/s (792 m/s). Ratio canister / HE = 0.962.
- No Soviet canister velocity anywhere: every Soviet table seen prints "?" in that cell.
- The ratio 0.81 x HE (550 / 680), used in the mod until now, has no source.
- The 76 mm regimental gun M1943 (OB-25) had NO canister: four round types only [V, S, source 6].
- The ZiS-3 probably could not fire canister (muzzle brake) [V, S / F, sources 3 and 7]; one page seen only in
  a search result lists canister for the ZiS-3S [?]. Disputed.
- The 76 mm regimental gun M1927 did have canister: UShch-353, 549 balls, table range 200 m [V, S, source 4].
- No canister found for: Italian 37/40 and 47/32, Japanese 37 and 75 mm, Soviet 57 and 85 mm, wartime US 57,
  75 and 105 mm, German 7.5 cm, British 6-pdr. British 2-pdr case shot: trials only [F].

------------------------------------------------------------------------------------------------------------

## 2. Rounds (m/s, kg)

| gun                       | round                 | HE speed    | canister speed | ratio | source | tag  |
|---------------------------|-----------------------|-------------|----------------|-------|--------|------|
| US 37 mm M3, M3A1, M6     | Canister M2           | 792 (M63)   | 762            | 0.962 | 1      | V, P |
| US 37 mm M5, M5A1         | Canister M2           | 782         | 752            | 0.962 | 2      | V, S |
| US 37 mm M3, against AP   | M2 vs AP M74 (0.87)   | AP 884      | 762            | 0.862 | 1      | V, P |
| SU 76 mm M1902/30         | UShch-354 / Shch-350  | 680         | "?"            | -     | 3      | V, S |
| SU 76 mm M1927 regimental | UShch-353, 549 balls  | 387         | "?"            | -     | 4      | V, S |
| SU KT-28 tank gun         | canister not listed   | 262 (7 kg)  | -              | -     | 5      | V, S |
| SU 76 mm M1943 regimental | none                  | 262         | none           | -     | 6      | V, S |
| SU ZiS-3                  | none (muzzle brake)   | 680         | not allowed    | -     | 3, 7   | V    |
| SU 45 mm (19-K, 53-K ...) | Shch-240 (UShch-243)  | 343 (O-240) | not found      | -     | 7, 8   | -    |

| round              | mass                  | balls                 | reach                          | source  |
|--------------------|-----------------------|-----------------------|--------------------------------|---------|
| US M2, 37 mm       | projectile 0.88       | 122 steel (5/16 or    | bursts within 100 ft of muzzle | 1, 2    |
|                    |                       | 3/8 inch, disputed)   |                                |         |
| US HE M63, 37 mm   | projectile 0.73       | -                     | -                              | 1, 2    |
| SU Shch-240, 45 mm | 1.55 card, 2.15 steel | 137 x 12.7 mm, 10.8 g | 150 x 30 m [F]; 400 x 60 m [8] | 7, 8    |
| SU Shch-350, 76 mm | 6.23 card             | 549 x 12.7 mm, 10.8 g | 200 m table; to 250 x 50 m [7] | 3, 4, 7 |
| SU shrapnel Sh-354 | 6.5, 260 bullets      | -                     | speed 624 in the M1902/30      | 3       |
| SU shrapnel Sh-353 | 6.5, 260 bullets      | -                     | speed 381 (regimental)         | 4       |

Charges [V, S]: 76 mm divisional HE 1.08 kg, shrapnel 0.90 kg (source 14). Regimental gun: one charge for
every round, 0.455 kg.

------------------------------------------------------------------------------------------------------------

## 3. The rule (general ballistics)

    v_canister = v_ref x (m_ref / m_canister)^0.25        exponent band 0.2 to 0.5

- v_ref = the same gun's round on the same charge class, normally its HE round.
- Upper bound 0.5: energy balance of Robins / Hutton, v ~ sqrt(C / (m + C/3)) (source 12).
- Anchored on a full-power AP round: multiply by a further 0.86 (US 37 mm canister / AP at equal mass).
- Tests: US 37 mm 792 x (0.73 / 0.88)^0.25 = 756 against 762 real (-0.8 percent). Regimental shrapnel
  387 x (6.2 / 6.5)^0.25 = 382 against 381 real. Divisional shrapnel on the reduced charge: 624 / 672 = 0.93.
- Weak point: one canister round and two shrapnel cases carry the rule.
- Ball flight, Soviet 12.7 mm 10.8 g ball, sphere drag [I]:

      start speed   at 100 m   at 200 m   at 300 m
          680          340        220        150
          550          315        200        135
          390          285        165        115
          262          230        125         90

  The speeds converge with distance, and the mod's ring carrier flies at 100 m/s whatever the shell speed,
  so these changes alter little in play.

------------------------------------------------------------------------------------------------------------

## 4. Proposed speeds for the mod's canister blocks

| file                             | gun                 | was | proposed            | how sure | state              |
|----------------------------------|---------------------|-----|---------------------|----------|--------------------|
| 37mm_m3                          | US 37 mm M3 / M6    | 762 | 762                 | high     | no change          |
| 37mm_m5                          | 37 mm of the M3 Lee | 762 | 762 (752 if M5 gun) | high     | no change          |
| 76mm_f32, f34, f34_vet, zis5_vet | F-32, F-34, ZiS-5   | 550 | 680                 | medium   | applied 2026-11-29 |
| 76mm_l11                         | L-11                | 550 | 615                 | medium   | applied 2026-11-29 |
| 76mm_kt26                        | KT-28               | 390 | 390 (rule: 385-387) | medium   | no change          |
| 76mm_zis3, 76mm_zis3_vet         | ZiS-3               | 550 | remove, or 680      | low      | removed 2026-11-29 |
| 76mm_m43                         | M1943 regimental    | 262 | remove the block    | high     | removed 2026-11-29 |
| 45mm_20k                         | 45 mm 20-K / 53-K   | 550 | 640 (AP anchor)     | low      | applied 2026-11-29 |
| 45mm_m42                         | 45 mm M-42          | 550 | 735 (AP anchor)     | low      | applied 2026-11-29 |
| 37mm_l40                         | Italian 37/40       | 792 | 762, or remove      | low      | removed 2026-11-29 |

- Long 76 mm: if the canister used the shrapnel's reduced charge the figures would be about 631 and 571 [I].
  The old 550 is below both readings.
- 45 mm: anchored on its HE (itself a reduced-charge round) the rule gives 372; on AP 640 / 735.
- "being applied": the build job sets the state to "applied" with the date when the mod files carry it.
- "removed": owner Set 32 (2026-11-29) took the canister block off that gun and its canister loads back to HE:
  32.1 "drop canister off of it" (M1943), 32.2 "drop the zis then" (ZiS-3), 32.4 "drop it" (37/40).
  Supply, checked 2026-11-29 (closed): a supply zone gives an ammo row to a weapon only when the item's FILE NAME
  words hold the filling words (eSupplyZoneExtender.cpp:330, :391; eStuffs.cpp:192-196), and the main gun takes
  at most the unit def's own stock of that item (:394-400, :435-473). The ZiS-3 and M1943 are the main gun of
  every unit that mounts them and those units hold no canister now, so they get none [V code, T in game].
  The same rule meant the US 37 mm guns were never refilled: bullet37.canister.ammo had no "us" in its name.
  It is now bullet37.us.canister.ammo (text key "bullet37 us canister"). The 37/40 filling "bullet37_ita" matches
  no canister item. Tables: E:\arsenal-tmp\wave7\af\canmatrix.*.tsv, unitcheck.after.tsv (PASS).

------------------------------------------------------------------------------------------------------------

## 5. Sources

1.  TM 9-1901 Artillery Ammunition, War Department 1944, para 41-44 (P)
    https://archive.org/stream/Tm9-1901/Tm9-1901_djvu.txt
2.  37 mm gun M3, Wikipedia (S; cites Hunnicutt "Stuart" p. 496, FM 23-81, TM 9-1901)
    https://en.wikipedia.org/wiki/37_mm_gun_M3
3.  76 mm divisional gun M1902/30, ru.wikipedia (S; cites Shirokorad 2000, GAU 1949 ammunition guide)
4.  76 mm regimental gun M1927, ru.wikipedia (S; cites Shirokorad)
5.  KT-28, ru.wikipedia (S; cites Solyankin and others 2002)
6.  76 mm regimental gun M1943, ru.wikipedia (S; cites Shirokorad p. 569-572, the gun's firing tables p. 5-7)
7.  "From the history of canister", pages 006-008, personal site (F; cites GAU 1949, Klyuev 1959)
    https://ser-sarajkin.narod2.ru/ALL_OUT/TiVOut10/Kartech/Kartech007.htm
8.  45 mm anti-tank gun M1937 (53-K), ru.wikipedia (S; canister text unsourced)
9.  Soviet explosive ordnance 57 mm, ww2data blog 2015 (F)
    https://ww2data.blogspot.com/2015/07/soviet-explosive-ordnance-57mm.html
10. 2pr case shot, BOCN forum 2021 (F)  https://www.bocn.co.uk/threads/2pr-case-shot.104791/
11. TM-E 30-480 Handbook on Japanese Military Forces, ch. IX, 1944 (P)
    https://ibiblio.org/hyperwar/Japan/IJA/HB/HB-9.html
12. Smooth Bore Cannon Ballistics, A. R. Collins (S; cites Robins 1805)
    https://www.arc.id.au/CannonBallistics.html
13. Cannonball Aerodynamic Drag, A. R. Collins (S; Miller and Bailey 1979)
    https://www.arc.id.au/CannonballDrag.html
14. F-34 tank gun, page 2, battlefield.ru (S; cites Shirokorad, Svirin 1999)
    https://battlefield.ru/f34/stranitsa-2.html
15. ZiS-3 ammunition page, battlefield.ru (S; canister speed "?", range 200 m)
    https://battlefield.ru/zis3/stranitsa-4-boepripasi.html

------------------------------------------------------------------------------------------------------------

## 6. Not found, weak points

- The primaries behind the Soviet tables were not reached (GAU 1949 76 mm guide; firing tables No. 105 for the
  45 mm and No. 125 / 126 for the ZiS-3).
- No source says whether Soviet canister used the full charge or the shrapnel's reduced charge.
- KT-28 HE speed is disputed: 262 on its ru.wikipedia page, 387 in the M1927 table; the mod has 390 from
  Gates of Hell (owner 10.1 "use goh").
- Several sites refused or failed (403, certificate error, paywall, size limit); Hayes and Hatcher not read.

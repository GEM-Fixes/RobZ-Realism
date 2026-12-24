# Rocket launchers: strength against each other, howitzers and the real weapons

**State: DONE 2026-12-24, on main, not run in the game: Stuka zu Fuss of Kampfgruppe Ost (725b7a375), Land Mattress reload 480 s (e25c9d516),
8 cm Raketen-Vielfachwerfer 813 MP and 21 CP. The BM-13 suggestion is withdrawn.** Tables and prices below show the state before these changes.
**Corrected 2026-12-24 after the study of all explosives (notes/robz-blast-realism-check.md):** the BM-13 is not too strong against vehicles,
and its suggestion is withdrawn. The first version took tracks as broken directly by the blast. Since 2026-12-22 the near miss rule
(robz_nearmiss_cap.inc) mends such a break at once and rolls a chance instead.

**Second correction 2026-12-24 (chance rings):** the kill figures in section 3 count only the sure kill line of one wave. The fragment rings
(30 to 45 % wounds outside it), the sum of the waves and the higher loss of player-owned men are in robz-blast-realism-check.md, sections 2.1,
4 and 8. They raise all launchers in much the same way (kill radius +0.5 to +1.4 m), the 15 cm Nebelwerfer 41 more: 14.2 to 14.9 m, not 12.0 m.
Its row here is therefore too low. The Land Mattress reload of 480 s is on main (e25c9d516).

Date 2026-12-24. Every mod value was read at RobZ commit db37afce3, every engine rule at AS64 (as2) commit f3973046 (1.3.0). All results
are calculated from these files. No mod file was changed and nothing here has run in the game. Mark [E] = estimate or judgement.
Launcher breaking and reload clocks: notes/robz-rocket-launchers.md.

## 1. Result

| Launcher | Judgement | Reason |
|---|---|---|
| **Land Mattress** | Too strong for its price, by its reload [E] | Reloads in 330 s. The real one took 10 to 15 minutes. Best effect per MP of the launchers with more than 10 rockets, both per salvo and per minute |
| BM-13 | In line (corrected) | Against infantry normal. Against vehicles it gets the near miss chances of a 150 mm shell, to 5.5 m against 5.7 m |
| **Stuka zu Fuss, Kampfgruppe Ost** | Slightly too strong | Same launcher and rockets as the Wehrmacht and SS one, but 250 m range against 230 m and 210 s reload against 250 s |
| **8 cm Raketen-Vielfachwerfer** | Too weak for its price | Same effect as the BM-8-48, but 938 MP against 813 MP |
| All others | In line | See section 3 |

As a class the launchers are not too strong. A salvo is a heavy single blow, but over time a howitzer does 2 to 4 times as much for each MP.

## 2. The Land Mattress in detail

| Value | Now | Compared with | Judgement |
|---|---|---|---|
| Warhead 3.18 kg, blast value 8.0 | Kills standing men to 11.1 m | 105 mm US shell (2.18 kg) 10.8 m, 15 cm Nebelwerfer 12.0 m, BM-13 14.3 m | Correct. Not copied from a heavier warhead |
| Spread radius | 25, that is 25 m at 250 m and 30 m at 315 m | 22 to 28 for the other large launchers | Correct, and it grows with range |
| Salvo | 32 rockets in 8 s, 4 a second | Real: 4 a second | Correct |
| Rockets carried | 32 loaded and 32 spare | BM-13 and Calliope also have spare rockets | Correct, not counted twice |
| Range | 315 m | Same scale as the other rockets | Correct |
| **Reload** | **330 s** | **Real 10 to 12, or 10 to 15 minutes** | **About half of the real time. The BM-13 has 300 s against 3 to 4 real minutes, the Nebelwerfer 41 has 180 s against about 90 real seconds, so those two reload slower than in reality** |
| Price | 813 MP in the 1944 and 44-45 presets, 938 MP in 1945 | BM-13 1063, Calliope 1125 | Cheapest large salvo. The two presets differ without a noted reason |

- **For it:** one salvo kills 91 % of standing men in a circle of 25 m radius. That is as good as the BM-13 (89 %) and nearly as good as the Calliope (96 %), for 813 MP against 1063 and 1125.
- **Against it:** it is a towed launcher with a crew of 2, no armour and thin tubes, and it needs a tractor. The other launchers with more than 10 rockets drive by themselves. The price should be lower for that; how much is a judgement [E].
- **History:** reload, spread, burst and blast value are the same as in the first import of the mod (16 November). Later commits changed only flight speed, mass, class tags and price. No note gives a reason for 330 s.

## 3. Comparison

Assumptions: flat ground, range 250 m or the launcher's own maximum if that is less, men standing in the open, each man dies where the blast is over 0.59, no fragments counted. "Ground" is the area in which a man dies, each spot counted once within a salvo. "Per minute" includes the reload. Prices are the 1944-45 ones. Expect about 2 % random error.

| Launcher | Rockets | Salvo s | Reload s | Spread m | HE kg a salvo | Kill radius m | Men killed in 25 m circle | Ground a salvo m2 | Ground a minute m2 | MP | **m2 a minute per 100 MP** |
|---|---|---|---|---|---|---|---|---|---|---|---|
| **Land Mattress** | 32 | 8 | 330 | 24.8 | 102 | 11.1 | 91 % | 5450 | 970 | 813 | **119** |
| Calliope | 60 | 9 | 400 | 24.0 | 139 | 9.3 | 96 % | 5570 | 820 | 1125 | 73 |
| BM-13 | 16 | 5 | 300 | 22.6 | 78 | 14.3 | 89 % | 4990 | 980 | 1063 | 92 |
| BM-8-24 | 24 | 3 | 190 | 23.0 | 15 | 6.0 | 46 % | 2070 | 640 | 625 | 103 |
| BM-8-48 | 48 | 7 | 290 | 23.0 | 31 | 6.0 | 71 % | 3240 | 650 | 813 | 80 |
| 8 cm R-Vielfachwerfer | 48 | 16 | 300 | 22.7 | 29 | 5.8 | 70 % | 3090 | 590 | 938 | 62 |
| BM-31-12 | 12 | 6 | 300 | 30.6 | 347 | 25.1 | 96 % | 10650 | 2090 | 1813 | 115 |
| 15 cm Nebelwerfer 41 | 6 | 5 | 180 | 18.1 | 15 | 12.0 | 58 % | 2030 | 660 | 450 | 146 |
| Panzerwerfer 42 | 10 | 5 | 240 | 18.1 | 25 | 12.0 | 75 % | 2730 | 670 | 650 | 103 |
| 28/32 cm Nebelwerfer | 6 | 5 | 250 | 30.0 | 299 | 30.1 | 87 % | 10440 | 2460 | 1300 | 189 |
| Stuka zu Fuss, Wehrmacht and SS | 6 | 5 | 250 | 31.2 | 299 | 30.1 | 86 % | 10730 | 2530 | 1500 | 168 |
| Stuka zu Fuss, Kampfgruppe Ost | 6 | 5 | 210 | 30.0 | 299 | 30.1 | 91 % | 9860 | 2750 | 1500 | 183 |
| Type 4, 20 cm | 1 | 0 | 75 | 23.6 | 16 | 20.6 | 29 % | 1330 | 1060 | 600 | 177 |
| *M2A1 105 mm* | 4 | 36 | 12 | 19.1 | 9 | 10.8 | 34 % | 1300 | 1630 | 495 | *329* |
| *M-30 122 mm* | 4 | 48 | 16 | 19.1 | 15 | 11.8 | 34 % | 1500 | 1410 | 500 | *282* |
| *sFH 18 150 mm* | 3 | 40 | 20 | 19.1 | 13 | 14.8 | 39 % | 1820 | 1820 | 660 | *276* |
| *M114 155 mm* | 3 | 40 | 20 | 19.1 | 21 | 17.9 | 40 % | 2530 | 2530 | 810 | *312* |
| *4.2 inch mortar* | 1 | - | 7.5 | 24.3 | 4 | 12.3 | 82 % in the first minute | 480 | 3840 | 775 | *495* |
| *PM-38, 120 mm* | 1 | - | 8.5 | 22.9 | 3 | 11.1 | 73 % in the first minute | 390 | 2740 | 863 | *314* |

- **Reading the last column:** it is a comparison, not a prediction. It favours guns that fire all the time at one place, because it does not take off ground that a later salvo hits again.
- **One salvo per 100 MP:** Land Mattress 670 m2, BM-31 590, Calliope 495, BM-13 470, BM-8-48 400, BM-8-24 and 8 cm 330. The 28 cm launchers give 660 to 800, with a range of only 230 to 250 m.
- **sFH 18 and M114 prices:** only sold with a tractor. 90 and 85 MP were taken off, as for the 105 mm guns.
- **Men in cover:** the game divides the kill radius by 1.25 lying down, by 1.5 behind cover and by 1.75 to 2 for a man who sees it coming. Land Mattress behind cover: 7.4 m. This is the same rule for all weapons. Trenches and houses also block the blast itself; that was not calculated.
- **Reload:** it starts by itself when the last rocket is out. The crew does not change its length. Since 1.3.0 an empty launcher also reloads by itself after a resupply.

### Vehicles (corrected)

Chance in percent that one near burst breaks the near track of a medium tank, by the near miss rule of 2026-12-22.

| Round | 0.8 m | 2 m | 3 m | 5 m | 7.5 m | 10 m | 14 m |
|---|---|---|---|---|---|---|---|
| Land Mattress | 16 | 16 | 2 | 2 | 2 | 0 | 0 |
| Calliope | 16 | 16 | 2 | 2 | 0 | 0 | 0 |
| 15 cm Nebelwerfer 41 | 34 | 34 | 5 | 5 | 5 | 0 | 0 |
| BM-13 | 34 | 34 | 34 | 34 | 5 | 5 | 0 |
| BM-31 | 75 | 75 | 75 | 72 | 62 | 52 | 8 |
| **28 cm** | 75 | 75 | 75 | 75 | **75** | 62 | 52 |
| 105 mm US shell | 45 | 26 | 16 | 2 | 2 | 0 | 0 |
| 150 / 152 mm shell | 50 | 34 | 34 | 34 | 5 | 5 | 5 |
| 203 mm shell | 75 | 68 | 62 | 62 | 62 | 52 | 8 |

The 28 cm rocket and the BM-31 keep the highest chance over a zone about twice as wide as a shell with the same explosive would. They, not
the BM-13, are out of line.

### Direct fire rockets

| Unit | Rockets | Reload | Range | Judgement |
|---|---|---|---|---|
| Sherman Tulip and Firefly Tulip | 2 | 60 s | 180 m | In line. Blast 1 to 2.5 m centre, fits 5.45 kg |
| Staghound with rockets | 4 | 120 s | 180 m | In line, same rocket |

Left out: Ha-To and Sturmtiger (a mortar and a gun in this mod) and the Buzoganyveto (hollow charge).

## 4. Cards, 1944-45

| Launcher | MP and score | CP | Cooldown | Earliest buy, about | Crew | Moves by itself | Supply for a salvo |
|---|---|---|---|---|---|---|---|
| Land Mattress | 813 | 25 | 60 s | 20 min | 2 | No | 184 |
| Calliope | 1125 | 31 | 60 s | 20 min | 4 | Yes, a tank with a 75 mm gun | 225 |
| BM-13 | 1063 | 31 | 60 s | 22 min | 2 | Yes, truck | 240 |
| BM-8-24 | 625 | 16 | 60 s | 17 min | 2 | Yes, light tank | 90 |
| BM-8-48 | 813 | 16 | 60 s | 17 min | 2 | Yes, truck | 180 |
| BM-31-12 | 1813 | 31 | 60 s | 22 min | 2 | Yes, truck | 360 |
| 8 cm R-Vielfachwerfer | 938 | 24 | 60 s | 17 min | 2 | Yes, halftrack | 180 |
| 15 cm Nebelwerfer 41 | 450 | 15 | 60 s | 17 min | 2 | No | 60 |
| Panzerwerfer 42 | 650 | 25 | 60 s | 17 min | 2 | Yes, halftrack | 100 |
| 28/32 cm Nebelwerfer | 1300 (1100 in the other presets) | 15 | 60 s | 20 min | 2 | No | 150 |
| Stuka zu Fuss, Wehrmacht and SS | 1500, SS 1600 | 15 | 60 s | 22 min | 3 | Yes, halftrack | 150 |
| Stuka zu Fuss, Kampfgruppe Ost | 1500 | 20 | 60 s | 20 min | 2 | Yes, halftrack | 150 |
| Type 4, 20 cm | 600 | 20 | 60 s | 10 min | 2 | No | 20 |

The effect per supply point is highest for the 28 cm launchers (about 70 m2 a point), then for the Land Mattress and the BM-31 (30). Calliope 25, BM-13 21, BM-8-48 18, 8 cm 17.

## 5. Suggested values

| Change | File | From | To | Effect |
|---|---|---|---|---|
| Land Mattress reload | `set/stuff/reactive/lm.weapon` | 330 | **480** | Per minute and 100 MP 119 to 83, between the BM-8-48 (80) and the BM-13 (92). The single salvo stays as it is. **Done** 2026-12-24 (e25c9d516), BALANCE.md 0zzzzzzzzzZ |
| ~~BM-13 blast centre~~ | `fg_rocket_heavy` in `set/stuff/reactive/.presets` | 2 to 6 m | ~~1 to 3 m~~ | Withdrawn: 1 to 3 m would make it weaker than a 150 mm shell |
| Stuka zu Fuss, Kampfgruppe Ost | `wurfrahmen40.weapon` | 250 m, 210 s | **230 m, 250 s** | Same as the Wehrmacht and SS one. **Done** 2026-12-24 (725b7a375), BALANCE.md 0zzzzzzzzzY |
| 8 cm R-Vielfachwerfer price | card and score row | 938 MP | **813 MP** | Per 100 MP 62 to 71. Same price as the BM-8-48. CP 24 to 21. **Done** 2026-12-24, BALANCE.md 0zzzzzzzzz5 |

- **With the Land Mattress reload** the tag `robz_rlt_330` in `land_mattress.def` and its two rows in `robz_rocket_launchers.inc` have to change to 480, or the scripts count the launcher as loaded too early.
- **Why not the full 10 minutes:** most launchers in the mod are not on a real reload time, and 600 s would leave it at 67, near the bottom of its class.
- **Why not the price instead:** it went up by 25 % on 23 December, and a price does not touch the reload. A price change alone, 938 MP in all presets, gives 105.
- **The 28 cm launchers' range of 250 m** (Kampfgruppe Ost's Stuka and the sWG 41 hero card) was already an open question in BALANCE.md section 0zg. The Wehrmacht's Stuka went to 230 m on 13 December.

## 6. Other findings

- **Root and as64 copies:** the weapon and rocket files exist only once. The as64 copies of the launcher units differ from the root files only in the driving values.
- **Automatic barrage of AS64 1.3.0:** off by default, and RobZ main does not switch it on. The branch `barrage-weapon-list` lists the Land Mattress and all the other launchers. With the feature on, only a crew at fire at will uses it, and in multiplayer the launchers start on hold fire. If it is switched on, launchers fire more often.
- **15 cm Nebelwerfer 41** has two extra blast rings that no other rocket has. They raise its kill radius from 9.8 to 12.0 m. By its 2.5 kg of HE about 10.8 m would fit. Small, and the launcher is cheap, so no change is suggested.
- **Card text:** the Land Mattress is called "76mm RP-3 rockets". The real rocket is a 3 inch motor with a 5 inch naval warhead of 29 lb.

## 7. What a match has to show

- How often a launcher gets a second salvo before it is found and destroyed. That decides how much the reload matters.
- How much of the 25 m circle is really filled with men, and how fast they lie down or run.
- How much a towed launcher suffers from its slow move and its open crew.
- Damage to tanks, trenches and houses with all of RobZ's scripts running.

## 8. Sources for the real weapons

- Land Mattress, reload 10 to 12 minutes, 32 tubes, quarter second interval: https://friends-amis.org/wp-content/uploads/2020/10/FS04_land_mattress_E.pdf
- Land Mattress, reload 10 to 15 minutes, battery effect: https://www.flamesofwar.com/hobby.aspx?art_id=3779
- Land Mattress, 3.18 kg warhead, 7.2 km, 1118 kg: https://en.wikipedia.org/wiki/Mattress_(rocket)
- Land Mattress, half of the rockets in 215 by 219 m (a forum post, weak source): https://www.ww2f.com/threads/british-land-mattress.61310
- One fan page gives 10 minutes for each single rocket. That does not fit the other two and was not used: https://ww2-history.fandom.com/wiki/Projector,_Rocket_3-inch,_No._8,_Mk._I
- 15 cm Nebelwerfer 41, about 90 s to load and fire: https://lonesentry.com/manuals/tme30/ch7sec7.html
- BM-13, 3 to 4 minutes, and warheads of M-8, M-13 and M-31: https://en.wikipedia.org/wiki/Katyusha_rocket_launcher
- M8 rocket, 2.31 kg in the M8A3: https://en.wikipedia.org/wiki/M8_(rocket)
- No reliable reload time was found for the Calliope, BM-8, BM-31, 8 cm and 28/32 cm launchers.

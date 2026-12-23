# Plan: armour wear by direct HE hits of 75 to 128 mm guns

Part of [the fix plan of 2026-12-22](../robz-fix-plan-2026-12-22.md). **State: BUILT 2026-12-22 with stronger numbers, not run in the game** (N-864).

**Read this first.** The build uses the numbers of section 9 (added at the end), not those of the plan below. Superseded in the plan: "3 x ...
at most 4 of the 10 steps", every table of hits, the hit counts of the game test in section 8, and "Nothing is built". The hits as
built are in BALANCE.md, topic 0zzzzzzzzzM. Still valid: the six plates per vehicle, the engine and mantlet rule, the lists of
unsure and hand-set plates (section 3) and the risks (section 7). The game test with the new counts is in N-864.


Date 2026-12-22. Nothing is built. Paths without a drive are in `E:/RobZ Realism/robz realism mod 1.31.0`.

## Summary

- **No plate is immune any more.** Every direct HE hit of a 75 to 128 mm gun adds wear, and enough hits always finish the vehicle.
- **Thicker plate = more hits, bigger shell = fewer hits.** Only the plate and the shell count, never a class word like medium_tank.
- **Hull and turret get their own plates:** front, side and rear for each. Today both use the hull front, and every side hit counts as the rear plate.
- **Some plates now last longer,** because today they are read as a thinner plate: Jumbo side and turret, Churchill VII side, T-34/85 and M4A3 turret front (section 1).
- 20 to 57 mm HE keeps its stop. Mortar bombs, rockets and near bursts keep their rule, but read the corrected plates.

Hits to knock out by wear alone, now -> new (medium tank, 10th to 90th percentile; one number = no change):

| Plate hit | 75 to 94 mm | 95 to 105 mm | 114 to 128 mm |
|---|---|---|---|
| 13 mm | 7-8 -> **3-4** | 4-5 -> **3-4** | 4-5 -> **3-4** |
| 20 mm | 7-8 -> **3-4** | 4-5 -> **3-4** | 4-5 -> **3-4** |
| 30 mm | 9-10 -> **4-5** | 4-5 -> **3-4** | 4-5 -> **3-4** |
| 40 mm | 14-15 -> **5-6** | 5-6 -> **4-5** | 4-5 -> **3-4** |
| 45 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
| 50 mm | never -> **7-8** | 5-6 | 5-6 -> **4-5** |
| 60 mm | never -> **9-10** | never -> **6-7** | 5-6 |
| 70 mm | never -> **11-12** | never -> **8-9** | never -> **6-7** |
| 80 mm | never -> **13-14** | never -> **9-10** | never -> **7-8** |
| 90 mm | never -> **15-16** | never -> **10-11** | never -> **8-9** |
| 100 mm | never -> **17-19** | never -> **12-13** | never -> **9-10** |
| 120 mm | never -> **20-22** | never -> **15-16** | never -> **11-12** |
| 150 mm | never -> **29-32** | never -> **20-22** | never -> **15-16** |
| 180 mm | never -> **34-37** | never -> **25-28** | never -> **19-20** |
| 220 mm | never -> **50-55** | never -> **34-37** | never -> **23-25** |
| 260 mm | never -> **67-74** | never -> **40-44** | never -> **29-32** |

- "never" = not out after 150 hits. Holes, fire, tracks, gun and crew come on top.
- 75 to 88 mm on a light tank is already full wear today: 4-5 hits at 13 to 25 mm. The new rule gives 3-4 there.

**The rule:** steps per hit = 3 x (plate the shell breaks / plate hit) ^ 1.3, at most 4 of the 10 steps. Plate the shell breaks: 29 mm (75 to 94 mm guns), 38 mm (95 to 105 mm), 49 mm (114 to 128 mm). The last step is 1 in 2 per hit and certain on the next hit, as today.

**Why 1.3:** 10 steps divided by the wear of one 75 mm hit:

| Power | 40 mm | 60 mm | 80 mm | 100 mm | 150 mm |
|---|---|---|---|---|---|
| 1 | 4.6 | 6.8 | 9.1 | 11.4 | 17.1 |
| 1.15 | 4.8 | 7.6 | 10.6 | 13.7 | 21.9 |
| 1.3 | 5 | 8.5 | 12.4 | 16.5 | 28 |
| 1.5 | 5.3 | 9.8 | 15.1 | 21.1 | 38.8 |

With 1.0 a 150 mm front is worn out too soon, and with 1.5 it is nearly immune again. 1.3 keeps them apart.

History: the first plan (2026-12-22) kept a stop at step 8 for light wear, so thick plates stayed immune. That stop is gone. The old text is in `E:/arsenal-tmp/robzplan/work/midhe-plan.v1.md`.

## 1. Named examples

Hits to knock out, now -> new:

| Vehicle | Part, plate | 75 to 94 mm | 95 to 105 mm | 114 to 128 mm |
|---|---|---|---|---|
| **Jumbo** | hull front, 101.6 mm | never -> **17-19** | never -> **12-13** | never -> **9-10** |
|  | hull side, 76.2 mm | 14-15 -> **13-14** | 5-6 -> **9-10** | 4-5 -> **7-8** |
|  | hull rear, 38.1 mm | 14-15 -> **5-6** | 5-6 -> **4-5** | 4-5 -> **3-4** |
|  | turret front, 152.4 mm | never -> **29-32** | never -> **20-22** | never -> **15-16** |
|  | turret side, 152.4 mm | 14-15 -> **29-32** | 5-6 -> **20-22** | 4-5 -> **15-16** |
| **M4A3 75** | hull front, 63.5 mm | 14-15 -> **9-10** | 5-6 -> **6-7** | 4-5 -> **5-6** |
|  | hull side, 38.1 mm | 14-15 -> **5-6** | 5-6 -> **4-5** | 4-5 -> **3-4** |
|  | hull rear, 38.1 mm | 14-15 -> **5-6** | 5-6 -> **4-5** | 4-5 -> **3-4** |
|  | turret front, 69.2 mm | 14-15 -> **11-12** | 5-6 -> **8-9** | 4-5 -> **6-7** |
|  | turret side, 44.3 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
| **M4A1** | hull front, 44.1 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
|  | hull side, 38.1 mm | 14-15 -> **5-6** | 5-6 -> **4-5** | 4-5 -> **3-4** |
|  | hull rear, 38.1 mm | 14-15 -> **5-6** | 5-6 -> **4-5** | 4-5 -> **3-4** |
|  | turret front, 69.2 mm | 14-15 -> **11-12** | 5-6 -> **8-9** | 4-5 -> **6-7** |
|  | turret side, 44.3 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
| **T-34/76 (1942)** | hull front, 45 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
|  | hull side, 40 mm | 14-15 -> **5-6** | 5-6 -> **4-5** | 4-5 -> **3-4** |
|  | hull rear, 40 mm | 14-15 -> **5-6** | 5-6 -> **4-5** | 4-5 -> **3-4** |
|  | turret front, 46.2 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
|  | turret side, 46.2 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
| **T-34/85** | hull front, 45 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
|  | hull side, 45 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
|  | hull rear, 45 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
|  | turret front, 83.8 mm | 14-15 -> **13-14** | 5-6 -> **9-10** | 4-5 -> **7-8** |
|  | turret side, 68 mm | 14-15 -> **11-12** | 5-6 -> **8-9** | 4-5 -> **6-7** |
| **Panther G** | hull front, 82 mm | never -> **13-14** | never -> **9-10** | never -> **7-8** |
|  | hull side, 50 mm | 14-15 -> **7-8** | 5-6 | 4-5 |
|  | hull rear, 40 mm | 14-15 -> **5-6** | 5-6 -> **4-5** | 4-5 -> **3-4** |
|  | turret front, 100 mm | never -> **17-19** | never -> **12-13** | never -> **9-10** |
|  | turret side, 45 mm | 14-15 -> **6-7** | 5-6 | 4-5 -> **3-4** |
| **Tiger I** | hull front, 102 mm | never -> **17-19** | never -> **12-13** | never -> **9-10** |
|  | hull side, 82 mm | never -> **13-14** | never -> **9-10** | never -> **7-8** |
|  | hull rear, 82 mm | never -> **13-14** | never -> **9-10** | never -> **7-8** |
|  | turret front, 129.3 mm | never -> **20-22** | never -> **15-16** | never -> **11-12** |
|  | turret side, 82 mm | never -> **13-14** | never -> **9-10** | never -> **7-8** |
| **Tiger II** | hull front, 150 mm | never -> **29-32** | never -> **20-22** | never -> **15-16** |
|  | hull side, 80 mm | never -> **13-14** | never -> **9-10** | never -> **7-8** |
|  | hull rear, 80 mm | never -> **13-14** | never -> **9-10** | never -> **7-8** |
|  | turret front, 185 mm | never -> **34-37** | never -> **25-28** | never -> **19-20** |
|  | turret side, 80 mm | never -> **13-14** | never -> **9-10** | never -> **7-8** |
| **KV-1** | hull front, 94 mm | never -> **15-16** | never -> **10-11** | never -> **8-9** |
|  | hull side, 90 mm | never -> **15-16** | never -> **10-11** | never -> **8-9** |
|  | hull rear, 70 mm | never -> **11-12** | never -> **8-9** | never -> **6-7** |
|  | turret front, 100.2 mm | never -> **17-19** | never -> **12-13** | never -> **9-10** |
|  | turret side, 100.2 mm | never -> **17-19** | never -> **12-13** | never -> **9-10** |
| **IS-2** | hull front, 94.7 mm | never -> **15-16** | never -> **10-11** | never -> **8-9** |
|  | hull side, 83.8 mm | never -> **13-14** | never -> **9-10** | 5-6 -> **7-8** |
|  | hull rear, 60 mm | never -> **9-10** | never -> **6-7** | 5-6 |
|  | turret front, 94.7 mm | never -> **15-16** | never -> **10-11** | never -> **8-9** |
|  | turret side, 94.7 mm | never -> **15-16** | never -> **10-11** | 5-6 -> **8-9** |
| **Churchill VII** | hull front, 139.7 mm | never -> **29-32** | never -> **20-22** | 5-6 -> **15-16** |
|  | hull side, 95.25 mm | 7-8 -> **17-19** | 4-5 -> **12-13** | 4-5 -> **9-10** |
|  | hull rear, 50.8 mm | 7-8 | 4-5 -> **5-6** | 4-5 |
|  | turret front, 152.4 mm | never -> **29-32** | never -> **20-22** | 5-6 -> **15-16** |
|  | turret side, 89.4 mm | 7-8 -> **15-16** | 4-5 -> **10-11** | 4-5 -> **8-9** |
| **Pz IV H** | hull front, 80 mm | never -> **13-14** | 5-6 -> **9-10** | 5-6 -> **7-8** |
|  | hull side, 30 mm | 7-8 -> **4-5** | 4-5 -> **3-4** | 4-5 -> **3-4** |
|  | hull rear, 20 mm | 7-8 -> **3-4** | 4-5 -> **3-4** | 4-5 -> **3-4** |
|  | turret front, 50 mm | never -> **7-8** | 5-6 | 5-6 -> **4-5** |
|  | turret side, 30 mm | 7-8 -> **4-5** | 4-5 -> **3-4** | 4-5 -> **3-4** |
| **StuG III G** | hull front, 80 mm | never -> **13-14** | never -> **9-10** | never -> **7-8** |
|  | hull side, 30 mm | never -> **4-5** | 5-6 -> **3-4** | 5-6 -> **3-4** |
|  | hull rear, 50 mm | never -> **7-8** | 5-6 | 5-6 -> **4-5** |

- **Jumbo:** the front goes from never to 17-19 hits of 75 mm. Side and turret side take more 105 and 122 mm hits than today, because today they are read as the 38 mm rear plate.
- StuG III G has no turret. Its side is 30 mm and was read as the 50 mm rear.

## 2. Other places that could still make a vehicle immune

| Place | Today | In the plan |
|---|---|---|
| Stop at step 6, 8 or 9 | on for 75 to 128 mm at thicker plates | off for direct gun hits |
| Halving of 75 to 94 mm on medium and heavy tanks | on | off for direct gun hits; still used by mortar bombs of that size |
| Engine and transmission hits | wear only that part, so the vehicle was never worn out there | wear the part and the hull |
| Mantlet hits | wear only the mantlet, so never out | wear the mantlet; once the gun no longer works they also wear the turret (or the hull, without a turret) |
| Track, wheel and gun hits | wear only that part | unchanged: these are not armour. The burst still counts on the plate beside it |
| Repair | hull and turret wear is never repaired | unchanged |
| Vehicle without plate tags | plate by class | unchanged as a fall-back, but no unit needs it: all 393 get tags |
| `bullet114_fin.fg.ammo` | a typo in the shell class, so this shell gives no wear at all | fixed (A1) |

| Vehicle | Engine hit: out after, 75 / 105 / 122 mm | Mantlet hit: gun out after, 75 / 105 / 122 mm | Mantlet hit: vehicle out after |
|---|---|---|---|
| Jumbo | 5-6 / 4-5 / 3-4 | 67 -> 29 / 34 -> 20 / 34 -> 15 | 58-61 / 40-42 / 30-31 |
| M4A3 75 | 5-6 / 4-5 / 3-4 | 10 -> 11 / 5 -> 8 / 4 -> 6 | 22-23 / 16-17 / 12-13 |
| M4A1 | 5-6 / 4-5 / 3-4 | 10 -> 11 / 5 -> 8 / 4 -> 6 | 22-23 / 16-17 / 12-13 |
| T-34/76 (1942) | 5-6 / 4-5 / 3-4 | 10 -> 6 / 5 -> 5 / 4 -> 3 | 12-13 / 10-11 / 6-7 |
| T-34/85 | 6-7 / 5-6 / 3-4 | 10 -> 13 / 5 -> 9 / 4 -> 7 | 26-27 / 18-19 / 14-15 |
| Panther G | 5-6 / 4-5 / 3-4 | 34 -> 17 / 34 -> 12 / 10 -> 9 | 34-36 / 24-25 / 18-19 |
| Tiger I | 13-14 / 9-10 / 7-8 | 67 -> 20 / 34 -> 15 / 34 -> 11 | 40-42 / 30-31 / 22-23 |
| Tiger II | 13-14 / 9-10 / 7-8 | 34 -> 34 / 34 -> 25 / 10 -> 19 | 68-71 / 50-53 / 38-39 |
| KV-1 | 11-12 / 8-9 / 6-7 | 67 -> 17 / 34 -> 12 / 20 -> 9 | 34-36 / 24-25 / 18-19 |
| IS-2 | 9-10 / 6-7 / 5-6 | 67 -> 15 / 34 -> 10 / 20 -> 8 | 30-31 / 20-21 / 16-17 |
| Churchill VII | 7-8 / 5-6 / 4-5 | 34 -> 29 / 10 -> 20 / 5 -> 15 | 58-61 / 40-42 / 30-31 |
| Pz IV H | 3-4 / 3-4 / 3-4 | 20 -> 7 / 5 -> 5 / 5 -> 4 | 14-15 / 10-11 / 8-9 |
| StuG III G | 7-8 / 5-6 / 4-5 | 34 -> 7 / 34 -> 5 / 10 -> 4 | 14-15 / 10-11 / 8-9 |

"out after" on the mantlet counts all hits, including those that broke the gun first.

**20 to 57 mm HE:** stops at step 6 as today. The stop is lifted under 15 mm of plate, now read from the plate that was hit.

**Near bursts** keep their own rule and stops.
- The burst of a direct hit does not count twice on a part that the hit already wore. It neither blocks nor doubles.
- On another part it adds a little by the near burst table, as today.
- Bursts read the corrected plates too, so they get weaker on fronts that were read too thin. Steps per burst, now -> new, for burst energy 8 and 20:

| Vehicle | Hull front | Hull rear | Turret front |
|---|---|---|---|
| `pz4h` | 2 -> 0.5, 3 -> 2 | 3 -> 3, 3 -> 3 | 2 -> 2, 3 -> 3 |
| `churchill_mk_vii` | 1 -> 0.15, 3 -> 0.3 | 3 -> 2, 3 -> 3 | 1 -> 0.15, 3 -> 0.3 |
| `pz6bh` | 0.5 -> 0.15, 2 -> 0.3 | 0.5 -> 0.5, 2 -> 2 | 0.5 -> 0.05, 2 -> 0.3 |
| `m4a3_75` | 2 -> 1, 3 -> 3 | 3 -> 3, 3 -> 3 | 2 -> 0.5, 3 -> 3 |
| `t34_42` | 2 -> 2, 3 -> 3 | 3 -> 3, 3 -> 3 | 2 -> 2, 3 -> 3 |
| `pz5g` | 0.5 -> 0.5, 2 -> 2 | 3 -> 3, 3 -> 3 | 0.5 -> 0.3, 2 -> 1 |
| `stug4g` | 3 -> 0.5, 3 -> 2 | 3 -> 3, 3 -> 3 | 3 -> 2, 3 -> 3 |
| `m4a3e2_jumbo` | 0.3 -> 0.3, 1 -> 1 | 3 -> 3, 3 -> 3 | 0.3 -> 0.15, 1 -> 0.3 |

**149 mm and up** keeps its rule. Checked in 455 cases (5 classes, 13 plates, 7 hit places): a 150 mm shell never needs more hits than a 122 mm one. The closest case is still 0.5 hit better. For this an engine hit by 149 mm and up also wears the hull; before that change it lost to 122 mm on heavy tanks.

**Plate break system:** not touched. A shell that breaks the plate still does its own damage first; wear comes on top.

**Fire check at step 8:** a one-time 5 % chance of an electrical fire, once per vehicle. Not touched. Thick tanks can reach step 8 more often now, so they can roll it too.

## 3. Plates of all vehicles

393 vehicles were calculated from their models: the figure that covers most of that side, seen from that side, with tracks and wheels hiding what is behind them. A turret front that is mostly mantlet uses the mantlet.

| New tag | Thicker than the plate read today | Thinner | Same |
|---|---|---|---|
| hull side | 125 | 23 | 234 |
| turret front | 132 | 42 | 134 |
| turret side | 178 | 8 | 65 |
| turret rear | 158 | 11 | 80 |

**Hull front changes, 108 vehicles:** `bt7a` 16 -> 20, `l335` 13 -> 5, `l335c` 13 -> 5, `m3stuart_early` 30 -> 45, `m3stuart_eng` 30 -> 45, `marder_3h` 10 -> 50, `marder_3m` 10 -> 16, `marder_3m_ss` 10 -> 16, `pz1` 8 -> 13, `pz1_ger2` 8 -> 13, `pz2f` 16 -> 35, `pzkpfw38t_aufk` 30 -> 50, `sdkfz303` 5 -> 10, `t60` 16 -> 20, `toldi2` 13 -> 20, `achilles` 45 -> 40, `achilles_elite_gun` 45 -> 40, `cromwell_mk_vi` 30 -> 60, `cromwell_mk_viii` 30 -> 90, `cromwell_mk_iv` 25 -> 60, `cromwell_mk_vii` 30 -> 90, `crusaderaa1` 5 -> 20, `grant_m3` 30 -> 45, `grant_m3r` 30 -> 45, `ho-i` 25 -> 50, `hummel` 10 -> 30, `kblitz` 20 -> 80, `m10wolverine` 45 -> 40, `m10wolverine_42` 45 -> 40, `m10wolverine_eng` 45 -> 40, `m36b1` 30 -> 60, `m4a3_75` 45 -> 60, `m4a3_zippo` 45 -> 60, `m4a3c` 45 -> 60, `m4a3m` 45 -> 50, `m4a3m_eng` 45 -> 50, `m4a3m_eng_single` 45 -> 50, `m7` 13 -> 45, `m7_eng` 13 -> 45, `mk2a` 60 -> 70, `mk6` 20 -> 35, `mk6_42` 20 -> 35, `pz3_m_flamer` 50 -> 80, `pz4e` 30 -> 50, `pz4g` 50 -> 80, `pz4g_ger2` 50 -> 80, `pz4h` 50 -> 80, `pz4h_ger2` 50 -> 80, `pz4h_vet` 50 -> 80, `pz4j` 50 -> 80, `pz4j_vet` 50 -> 80, `stug3f_8` 30 -> 80, `stug4g` 30 -> 80, `stug4g_vet` 30 -> 80, `churchill_crocodile` 60 -> 150, `churchill_mk_vii` 60 -> 150, `kv1_40` 70 -> 90, `kv1_41` 80 -> 90, `kv8_41` 80 -> 90, `kv2` 80 -> 90, `pz6bh` 80 -> 150, `pz6bh_ger2` 80 -> 150, `pz6bh_ss` 80 -> 150, `pz6bh_ace` 80 -> 150, `pz6bh_vet` 80 -> 150, `sdkfz182b` 100 -> 150, `ba64` 10 -> 16, `ha-to` 10 -> 13, `m16` 8 -> 13, `m20` 8 -> 16, `m2halftrack` 8 -> 13, `m2halftrack_2` 8 -> 13, `m4halftrack` 8 -> 13, `m3` 8 -> 13, `m3_rus` 8 -> 13, `m3_rus_single` 8 -> 13, `m3_single` 8 -> 13, `np_m15a1` 8 -> 13, `np_m5` 8 -> 13, `np_t15` 8 -> 13, `np_t19` 8 -> 13, `np_t48` 8 -> 13, `np_t48_en` 8 -> 13, `np_t48_us` 8 -> 13, `m3_eng` 8 -> 13, `m3_eng_single` 8 -> 13, `m3_usa` 8 -> 13, `m3_usa_single` 8 -> 13, `np_sdkfz234_4` 8 -> 30, `np_sdkfz250_7` 8 -> 10, `np_sdkfz250_9` 8 -> 10, `np_sdkfz251_1` 10 -> 8, `np_sdkfz251_10` 10 -> 8, `np_sdkfz251_16` 10 -> 8, `np_sdkfz251_1_late` 10 -> 8, `np_sdkfz251_1w` 10 -> 8, `np_sdkfz251_4` 10 -> 8, `np_sdkfz251_9` 10 -> 8, `np_sdkfz8_flak` 10 -> 16, `sdkfz7_2` 8 -> 16, `sdkfz8` 8 -> 16, `type93scout` 8 -> 10, `np_sdkfz251_1#2` 10 -> 8, `np_sdkfz251_10#2` 10 -> 8, `np_sdkfz251_16#2` 10 -> 8, `np_sdkfz251_1_late_single` 10 -> 8, `np_sdkfz251_1w#2` 10 -> 8, `np_sdkfz251_hun` 10 -> 8.

**Hull rear changes, 39 vehicles:** `m8` 30 -> 25, `pz1` 5 -> 13, `pz1_ger2` 5 -> 13, `su76` 16 -> 8, `su76_guard` 16 -> 8, `cromwell_mk_vi` 40 -> 25, `cromwell_mk_viii` 40 -> 25, `cromwell_mk_iv` 30 -> 25, `cromwell_mk_vii` 40 -> 25, `crusaderaa1` 5 -> 13, `m36b1` 25 -> 40, `pz3` 30 -> 50, `pz3_ger2` 30 -> 50, `pz3_l` 30 -> 50, `pz3j` 30 -> 50, `pz3_m` 30 -> 50, `pz3_m_flamer` 30 -> 50, `pz3_m_ss` 30 -> 50, `pz3n` 30 -> 50, `pz3n_42` 30 -> 50, `pz3n_ss` 30 -> 50, `skink` 20 -> 40, `ot34_2` 20 -> 40, `churchill_crocodile` 20 -> 50, `churchill_mk_vii` 20 -> 50, `ab41` 8 -> 16, `ba64` 10 -> 5, `ha-to` 10 -> 13, `m20` 8 -> 10, `mk2daimler` 10 -> 13, `mk2daimler_43` 10 -> 13, `mk2daimler_lj` 10 -> 13, `np_sdkfz231` 5 -> 8, `np_sdkfz234_1` 8 -> 10, `np_sdkfz8_flak` 10 -> 16, `sdkfz222` 10 -> 5, `sdkfz223` 10 -> 5, `sdkfz7_2` 8 -> 16, `sdkfz8` 10 -> 16.

**No tag today, 11 vehicles** (front/side/rear): `bt42` 20/16/13, `bt7_35` 20/16/13, `bt7_35k` 20/16/13, `bt7_37_0` 20/16/13, `bt7_37_1` 20/16/13, `matildamk1` 70/60/60, `zsu37` 35/16/10, `bishop` 40/40/40, `black_prince` 150/100/50, `centurion` 120/50/50, `sdkfz232` 8/16/8.

**Unsure, 26 vehicles.** Two figures cover nearly the same area; the first is used: `m8` front 28.5 or 63.5; `marder_3h` side 15 or 10; `cromwell_mk_vi` rear 25 or 38; `cromwell_mk_viii` rear 25 or 38; `cromwell_mk_vii` rear 25 or 38; `flammpz38` rear 20 or 8; `hetzer` rear 20 or 8; `hetzer_ss` rear 20 or 8; `hetzer_ger2` rear 20 or 8; `hummel` front 30 or 10; `jagdpanzer_iv_l48` side 30 or 40; `jagdpanzer_iv_l48_ss` side 30 or 40; `m1139` turret front 30 or 14; `m12gmc` rear 38.1 or 10; `m12gmc_vet` rear 38.1 or 10; `m4sherman` front 50.8 or 103.5; `m4a1` side 38.1 or 32.3; `m4a1_eng` side 38.1 or 32.3; `m4a2_76w` front 63.5 or 103.5; `m7518` front 50 or 30; `m7` front 44.1 or 12.7; `m7_eng` front 44.1 or 12.7; `mk2a` turret front 68 or 53; `sig33b` side 50 or 30; `skink` side 32.3 or 38.1; `brummbar` side 30 or 50.

**Also unsure:**
- `pzkpfw756`: 75 mm plus a thin added plate, set to 75 by hand.
- `stug3f_8`, `stug4g`, `stug4g_vet`: 50 + 30 mm bolted plates in two layers, set to 80 by hand.
- `m4a1_76w`, `m4a3m`, their engineer versions and `p40`: set by hand, reasons are in edit R3.
- 13 vehicles use the label "right" for the nose. A hit on "right" counts as front there: `l335`, `l335c`, `su76`, `su76_guard`, `t70`, `t70_guard`, `m26_pershing`, `m26_pershing_vet`, `m26e4`, `m26e4_ace`, `np_sdkfz234_3`, `np_sdkfz234_4`, `np_sdkfz8_flak`.

### Check against 34 known vehicles

Published figures are from memory, not looked up for this plan. Cast plates stand lower in the mod on purpose. Tags are rounded to the nearest table plate.

| Vehicle | Published hull F/S/R | New hull tags | Published turret F/S/R | New turret tags | Remark |
|---|---|---|---|---|---|
| Jumbo | 102/76/38 | 100/80/40 | 152/152/152 | 150/150/150 |  |
| M4A1 | 51/38/38 | 45/40/40 | 76/51/51 | 70/45/45 | cast front and turret count less |
| M4A3 75 | 64/38/38 | 60/40/40 | 76/51/51 | 70/45/45 | cast turret |
| M4A3E8 | 64/38/38 | 60/40/40 | 64/64/64 | 60/60/60 | cast turret |
| M5A1 | 29/29/25 | 30/30/25 | 51/32/32 | 50/30/30 |  |
| M24 | 25/25/19 | 25/25/20 | 38/25/25 | 40/25/25 |  |
| M10 | 38/19/19 | 40/20/20 | 57/25/25 | 60/25/25 |  |
| M26 | 102/76 to 51/51 | 100/70/50 | 102/76/76 | 100/70/70 | cast; side 76 is the front half only |
| T-34/76 1942 | 45/45 to 40/40 | 45/40/40 | 45 to 52 | 45/45/45 |  |
| T-34/85 | 45/45/45 | 45/45/45 | 90/75/52 | 80/70/45 | cast turret |
| KV-1 | 75 (90 to 100 with added plates)/75/70 | 90/90/70 | 75 to 100 | 100/100/100 | mod model has added plates, tag follows it |
| IS-2 | 100 to 120/90/60 | 90/80/60 | 100/100/100 | 90/90/90 | cast |
| SU-85 | 45/45/45 | 45/45/45 | - | 50/-/- |  |
| SU-100 | 75/45/45 | 80/45/45 | - | 70/-/- |  |
| ISU-152 | 90/75/60 | 90/80/60 | - | 90/-/- |  |
| T-70 | 35 to 45/15/25 | 35/16/16 | 50/35/35 | 45/35/35 | **rear 15 in the mod, 25 published** |
| Churchill VII | 152/95/51 | 150/100/50 | 152/95/95 | 150/90/90 |  |
| Churchill IV | 89 to 76/64/51 | 80/50/50 | 89/76/76 | 80/70/70 | side: 51 inner plate, outer 13 is separate |
| Cromwell IV | 64/32 + 14/32 | 60/40/25 | 76/64/57 | 70/60/50 | **rear 25 in the mod, 32 published** |
| Comet | 76/32 to 43/32 | 80/35/30 | 102/64/57 | 100/60/60 |  |
| Matilda II | 78/65 to 70/55 | 70/35/60 | 75/75/75 | 70/70/70 | **side 34 is the plate behind the skirt** |
| Valentine III | 60/60 to 50/60 to 17 | 60/50/16 | 65/60/65 | 70/60/70 |  |
| Pz III J | 50/30/50 | 50/30/50 | 50/30/30 | 50/30/30 |  |
| Pz IV D | 30/20/20 | 30/30/20 | 30/20/20 | 30/20/20 | **side 30 is the larger area in the model (20 + 20 bolted on some)** |
| Pz IV H | 80/30/20 | 80/30/20 | 50/30/30 | 50/30/30 |  |
| Panther D | 80/40/40 | 80/40/40 | 100/45/45 | 100/45/45 |  |
| Panther G | 80/50/40 | 80/50/40 | 100/45/45 | 100/45/45 |  |
| Tiger I | 100/80/80 | 100/80/80 | 100 to 120/80/80 | 120/80/80 | lower side 60 behind the wheels |
| Tiger II | 150/80/80 | 150/80/80 | 180/80/80 | 180/80/80 |  |
| StuG III G | 80/30/50 | 80/30/50 | - | 50/-/- |  |
| Jagdpanther | 80/50/40 | 80/50/40 | - | -/-/- |  |
| Hetzer | 60/20/20 to 8 | 60/16/20 | - | 50/-/- |  |
| Jagdtiger | 250 (hull 150)/80/80 | 260/80/80 | - | 220/-/- |  |
| Elefant | 200/80/80 | 220/80/80 | - | 100/-/- |  |

Rows in bold differ from the published figure because the armour in the mod differs. The tag follows the mod. Nothing in the armour itself is changed here.

## 4. What is real and what is estimated

- **Real:** thick plate that is not holed still fails. In the 1944 Tiger II trial, 122 mm HE on the 150 mm front made no hole, but 300 x 300 mm of spall, burst seams and a fire. Reports on 75 and 76 mm HE show torn welds, bolts and hatches (`robz-heavy-he-and-mine-sources.md`).
- **From the mod:** the plate a shell breaks, 32 mm x cube root of the filler in kg.
- **My estimates:** the 3 steps, the power 1.3 and the limit of 4. No source gives a hit count.

## 5. Build order

1. Apply the L, R, P and A edits of section 6. Undo copies go beside the mod, never in it.
2. From `C:/dev/as64/src`: `node tools/safetygen/safetygen.js write "E:/RobZ Realism/robz realism mod 1.31.0"` (preview), then the same with `--write`. It changes 393 .def files (one tag line each) and `safety_rungs.inc`. A note at the end of a tag line is lost unless `--note` is used.
3. **Must run after step 2, from `E:/RobZ Realism`:** `node build/as64twin/as64twin.js --sync --write`, then `--check`. Without it the AS64 copies of the .def files keep the old tags.
4. Table, tags and pool script ship together. Half of it raises alerts.
5. Tool test: update 8 expectations in `tools/safetygen/test/test.js`. They compare the exact tag line, which is now longer. Run on a scratch copy, the other 35 pass. Add one test for the wear tags, and the new rule names to `tools/safetygen/README.md`.
6. Notes: `CHANGES.md`, `BALANCE.md` (hits table), `robz-open-items.md` (unsure vehicles) and `robz-script-alerts.md` with three new alerts:

| Alert | Raised in | Meaning |
|---|---|---|
| `robz_pool_turret_tag_missing` | safety_pool.inc, robz_wp_plate_pick | turret without plate tags, the hull plate is used |
| `robz_pool_side_tag_missing` | safety_pool.inc, robz_wp_plate_pick | no side tag, the rear plate is used |
| `robz_wp_level_missing` | safety_pool.inc, robz_wp_feed | a gun shell of 75 to 128 mm found no wear tag, no wear for that hit |

7. Pack and deploy the RobZ game copy as usual.

## 6. Exact edits

39 edits. Each old text was found exactly once in the files as they are now.

### C:/dev/as64/src/tools/safetygen/lib.js

**L1. new rule names**

Old:
```
'tag_part', 'band_tag', 'table',
```
New:
```
'tag_part', 'tag_side', 'tag_turret', 'tag_right_front', 'mantlet_volumes', 'mask_volumes', 'wear', 'band_tag', 'table',
```

**L2. defaults**

Old:
```
tagPart: null, bandTag
```
New:
```
tagPart: null, tagSide: null, tagTurret: null, tagRightFront: null, mantletRe: [], maskRe: [], wear: null, bandTag
```

**L3. figures an exception row can fix**

Old:
```
rear: subNum(b, 'rear', 'exception ' + n + ' rear', true), why:
```
New:
```
rear: subNum(b, 'rear', 'exception ' + n + ' rear', true), side: subNum(b, 'side', 'exception ' + n + ' side', true), turret_front: subNum(b, 'turret_front', 'exception ' + n + ' turret_front', true), why:
```

**L4. figures an exception row can fix**

Old:
```
if (e.front == null && e.rear == null) add(b.line, 'SG_RULES_BAD_VALUE', `exception ${n}: {front mm} and/or {rear mm}`);
```
New:
```
if (e.front == null && e.rear == null && e.side == null && e.turret_front == null) add(b.line, 'SG_RULES_BAD_VALUE', `exception ${n}: {front mm}, {rear mm}, {side mm} and/or {turret_front mm}`);
```

**L5. read the new rules**

Old:
```
    } else if (k === 'tag_front' || k === 'tag_rear' || k === 'tag_part' || k === 'band_tag') {
```
New:
```
    } else if (k === 'mantlet_volumes') R.mantletRe = re(b, 'mantlet_volumes');
    else if (k === 'mask_volumes') R.maskRe = re(b, 'mask_volumes');
    else if (k === 'tag_turret') {                                               // three prefixes: turret front, side, rear
      const v = vals(b).map(String);
      if (v.length !== 3 || new Set(v).size !== 3 || v.some(x => !/^[a-z][a-z0-9_]*$/.test(x))) { add(b.line, 'SG_RULES_BAD_VALUE', 'tag_turret: three different lower-case tag prefixes (front side rear)'); continue; }
      R.tagTurret = v;
    } else if (k === 'wear') {                                                   // direct hit: steps = k x (plate broken / plate hit)^power, at most max
      const w = { k: subNum(b, 'k', 'wear k', true), power: subNum(b, 'power', 'wear power', true), max: subNum(b, 'max', 'wear max', true), classes: (sub(b, 'classes') ? vals(sub(b, 'classes')) : []).map(lc), tag: subStr(b, 'tag') };
      if (w.k == null || w.power == null || !(w.max >= 1 && w.max <= 4) || !w.classes.length || !/^[a-z][a-z0-9_]*$/.test(w.tag || '')) { add(b.line, 'SG_RULES_BAD_VALUE', 'wear: {k} {power} {max 1 to 4} {classes ...} {tag "prefix"}'); continue; }
      R.wear = w;
    } else if (k === 'tag_front' || k === 'tag_rear' || k === 'tag_part' || k === 'tag_side' || k === 'tag_right_front' || k === 'band_tag') {
```

**L6. read the new rules**

Old:
```
k === 'tag_part' ? 'tagPart' : 'bandTag'] = v;
```
New:
```
k === 'tag_part' ? 'tagPart' : k === 'tag_side' ? 'tagSide' : k === 'tag_right_front' ? 'tagRightFront' : 'bandTag'] = v;
```

**L7. rule checks**

Old:
```
  need(!R.tagPart || (R.tagPart !== R.tagFront
```
New:
```
  need(!R.tagSide === !R.tagTurret, 'SG_RULES_BAD_VALUE', 'tag_side and tag_turret go together');
  need(!R.wear || (R.tagPart && R.wear.classes.every(n => R.classes.some(c => c.name === n))), 'SG_RULES_BAD_VALUE', 'wear needs tag_part and classes that have a {class} row');
  need(!R.tagPart || (R.tagPart !== R.tagFront
```

**L8. six plates of a unit**

Old:
```
// one def -> unit { name, rel,
```
New:
```
// six plates of a unit (rules {tag_side} {tag_turret}; 2026-12-22): hull front, side, rear and turret front, side, rear.
//   Each = the figure covering the largest area seen from that face, on plates that carry the label of that face. Tracks and
//   wheels hide what is behind them (a shell meets them first), so the side is the hull above the tracks.
//   No labelled plate of 0.05 m2: any label; no hull plate at all: the engine volume. Turret front with less than 0.1 m2 of
//   plate of its own = the mantlet; a vehicle without a turret gets the turret front tag from its mantlet or gun shield.
//   rightFront: the label "right" is used for the nose, not for a side (hit_side right = a front hit on that unit).
function sixPlates(A, R, geo) {
  const G = { hull: [], turret: [], mantlet: [], mask: [], engine: [] }, M2 = 1 / 400;   // engine units squared to m2
  for (const v of Object.values(A.volumes)) {
    if (!v.inModel) continue;
    const k = lc(v.name), g = R.hullRe.some(r => r.test(k)) ? 'hull' : R.turretRe.some(r => r.test(k)) ? 'turret' : R.mantletRe.some(r => r.test(k)) ? 'mantlet' : R.maskRe.some(r => r.test(k)) ? 'mask' : /^engine[0-9]*$/.test(k) ? 'engine' : null;
    if (g) for (const tris of geo.get(k) || []) if (tris) G[g].push({ name: v.name, th: v.effectiveSides, tris });
  }
  const hide = xs => xs.map(x => ({ name: x.name, tris: x.tris, th: [0, 0, 0, 0, 0, 0] }));
  const VIEW = { front: [[0, 1]], rear: [[0, -1]], side: [[1, 1], [1, -1]] }, SIDES = { front: [0], rear: [4], side: [2, 3] };
  const area = (items, face, wants) => { const m = new Map(); for (const [ax, sg] of VIEW[face]) for (const w of wants) for (const [f, a] of visible(items, ax, sg, R.minFace, w).byFig) m.set(f, (m.get(f) || 0) + a * M2); return m; };
  const sum = m => [...m.values()].reduce((a, b) => a + b, 0);
  const top = m => { let b = null; for (const [f, a] of m) if (!b || a > b.a + 1e-9 || (Math.abs(a - b.a) <= 1e-9 && f < b.mm)) b = { mm: f, a }; return b && { mm: b.mm, share: r2(b.a / sum(m)), area: r2(b.a), all: [...m].sort((x, y) => y[1] - x[1]).slice(0, 3).map(x => x[0]) }; };
  const face = (items, f, least) => { let m = area(items, f, SIDES[f]); if (sum(m) < least) { const n = area(items, f, [null]); if (sum(n) > sum(m)) m = n; } return top(m); };
  const hull = G.hull.concat(hide(G.mask), hide(G.engine)), eng = G.engine.concat(hide(G.mask)), tur = G.turret.concat(hide(G.mantlet)), man = G.mantlet.concat(hide(G.turret));
  const P = {}; for (const f of ['front', 'side', 'rear']) P[f] = face(hull, f, 0.05) || face(eng, f, 0.05);
  if (G.turret.length) { P.turret_side = face(tur, 'side', 0.05); P.turret_rear = face(tur, 'rear', 0.05); }
  const own = area(tur, 'front', SIDES.front), mnt = area(man, 'front', [null]);
  P.turret_front = sum(own) >= 0.1 ? top(own) : sum(mnt) >= 0.1 ? Object.assign(top(mnt), { mantlet: true }) : G.turret.length ? face(tur, 'front', 0.05) : null;
  P.rightFront = sum(area(hull, 'front', [3])) >= 0.2 && sum(area(hull, 'side', [3])) < 0.05;
  return P;
}
// one def -> unit { name, rel,
```

**L9. six plates of a unit**

Old:
```
  for (const h of ['front', 'rear']) {
    if (exc &&
```
New:
```
  if (R.tagSide && geo) u.six = sixPlates(A, R, geo);
  for (const h of R.tagSide ? ['front', 'rear', 'side', 'turret_front', 'turret_side', 'turret_rear'] : ['front', 'rear']) {
    if (u.six && !(exc && exc[h] != null)) { u.half[h] = u.six[h] ? { mm: u.six[h].mm, from: 'plate' } : null; if (!u.half[h] && u.hull && !u.hull.empty && !/^turret/.test(h)) u.problems.push({ code: 'SG_FACE_MISSING', msg: `no ${h} plate of the hull found` }); }
    else if (R.tagSide && !(exc && exc[h] != null)) { const p = /^turret/.test(h) ? u.turret : u.hull, f = h.replace('turret_', ''); u.half[h] = p && p[f] != null ? { mm: p[f], from: 'common' } : null; if (!u.half[h] && u.hull && !u.hull.empty && !/^turret/.test(h)) u.problems.push({ code: 'SG_FACE_MISSING', msg: `no ${h} plate of the hull found` }); }
    else if (exc &&
```

**L10. wear of a hit**

Old:
```
function bandTagOf(b, R) { return R.bandTag + b.name; }
```
New:
```
function bandTagOf(b, R) { return R.bandTag + b.name; }
// wear of a direct hit (rules {wear}) as tags: steps sg_w_s<1-4> plus twentieths sg_w_q<10 6 5 3 2 1>, never less than one twentieth
function wearQ(filler, t, R) { const w = R.wear; return Math.max(1, Math.min(20 * w.max, Math.round(20 * w.k * Math.pow(tDef(filler, R.c) / t, w.power)))); }
function wearTags(cls, t, R) {
  const w = R.wear; if (!w || !w.classes.includes(cls.name)) return '';
  let q = wearQ(cls.filler, t, R); const out = [w.tag + 'on'];
  if (q >= 20) { out.push(w.tag + 's' + Math.floor(q / 20)); q %= 20; }
  for (const x of [10, 6, 5, 3, 2, 1]) if (q >= x) { out.push(w.tag + 'q' + x); q -= x; }
  return out.join(' ');
}
```

**L11. wear tags beside the band tag**

Old:
```
const cells = R.classes.map(c => ({ c, b: bandOf(tDef(c.filler, R.c) / t, R) })).filter(x => x.b);
```
New:
```
const cells = R.classes.map(c => { const b = bandOf(tDef(c.filler, R.c) / t, R); return { c, tags: [b ? bandTagOf(b, R) : '', h === 'part' ? wearTags(c, t, R) : ''].filter(Boolean).join(' ') }; }).filter(x => x.tags);
```

**L12. wear tags beside the band tag**

Old:
```
{tags add "${bandTagOf(x.b, R)}"}`).join(' ')}}`);
```
New:
```
{tags add "${x.tags}"}`).join(' ')}}`);
```

**L13. unit tags**

Old:
```
${R.tagRear}${u.rung.rear.mm}` : null; }
```
New:
```
${R.tagRear}${u.rung.rear.mm}${R.tagSide ? sixTags(u, R) : ''}` : null; }
function sixTags(u, R) {
  const [f, s, r] = R.tagTurret, g = u.rung;
  return [[R.tagSide, g.side], [f, g.turret_front], [s, g.turret_side], [r, g.turret_rear]].map(([p, x]) => x ? ` ${p}${x.mm}` : '').join('') + (R.tagRightFront && u.six && u.six.rightFront ? ' ' + R.tagRightFront : '');
}
```

**L14. unit line comment**

Old:
```
rear ${u.rung.rear.mm} mm (tools
```
New:
```
rear ${u.rung.rear.mm} mm${R.tagSide && u.rung.side ? `, side ${u.rung.side.mm} mm` : ''}${R.tagSide && u.rung.turret_front ? `, turret front ${u.rung.turret_front.mm} mm` : ''}${R.tagSide && u.rung.turret_side ? `, side ${u.rung.turret_side.mm} mm` : ''}${R.tagSide && u.rung.turret_rear ? `, rear ${u.rung.turret_rear.mm} mm` : ''} (tools
```

### C:/dev/as64/src/tools/safetygen/rules/robz.seed.inc

**R1. wear rule and volumes**

Old:
```
	{half "rear"  {faces "rear"}}
```
New:
```
	{half "rear"  {faces "rear"}}
	; 2026-12-22 owner: "Armor should degrade more no? And not be invincible from mid sized hits no?": wear of a direct hit of a 75 to 128 mm gun shell
	;   = k x (plate broken / plate hit)^power steps of the 10, at most max, in twentieths of a step; plate broken = c x filler^(1/3).
	;   No plate is free of wear. Was: band table, halved for 75 to 94 mm on medium and heavy tanks, stopped at step 6 or 8 on thick plate
	{wear {k 3} {power 1.3} {max 4} {classes "size_small" "shell_big" "shell_verybig"} {tag "sg_w_"}}
	; 2026-12-22: six plates per unit (hull front, side, rear; turret front, side, rear). Was: two, front and rear, the thinner of hull and turret
	{mantlet_volumes "^mantle" "^fill_mantlet" "^hole_man$"}
	{mask_volumes "^track" "^wheel"}
```

**R2. tag names**

Old:
```
	{tag_rear "sgr_"}
```
New:
```
	{tag_rear "sgr_"}
	; 2026-12-22: + rung mm: sgs_80 = hull side, sgtf_ sgts_ sgtr_ = turret front, side, rear; sg_rf = the label right is the nose. Was: none
	{tag_side "sgs_"}
	{tag_turret "sgtf_" "sgts_" "sgtr_"}
	{tag_right_front "sg_rf"}
```

**R3. plates the area pick reads wrong**

Old:
```
	{exception "churchill_avre" {front 76.2} {rear 50.8} {why "38.1 mm pannier fronts outweigh the 76.2 mm nose"}}
```
New:
```
	{exception "churchill_avre" {front 76.2} {rear 50.8} {why "38.1 mm pannier fronts outweigh the 76.2 mm nose"}}
	; 2026-12-22: plates the largest-area pick reads wrong. Was: no row
	{exception "m4a1_76w"            {front 56.4} {side 38.1} {why "103 mm transmission cover outweighs the hull front, thinned cast corners the side"}}
	{exception "m4a1_76w_eng"        {front 56.4} {side 38.1} {why "103 mm transmission cover outweighs the hull front, thinned cast corners the side"}}
	{exception "m4a3m"               {front 50.8} {why "the mine roller hides the hull front"}}
	{exception "m4a3m_eng"           {front 50.8} {why "the mine roller hides the hull front"}}
	{exception "m4a3m_eng_single"    {front 50.8} {why "the mine roller hides the hull front"}}
	{exception "stug3f_8"            {front 80} {why "50 mm front with 30 mm plates bolted on, two layers in the model"}}
	{exception "stug4g"              {front 80} {why "50 mm front with 30 mm plates bolted on, two layers in the model"}}
	{exception "stug4g_vet"          {front 80} {why "50 mm front with 30 mm plates bolted on, two layers in the model"}}
	{exception "p40"                 {turret_front 60} {why "60 mm turret front is labelled right in the model"}}
```

### resource/set/interaction_entity/tank/safeties/safety_pool.inc

**P1. plate of the part, wear of a gun shell**

Old:
```
{on "robz_wp_steps_body"
	{if tagged "sg_cap6"
```
New:
```
; ---- 2026-12-22 owner: "Armor should degrade more no? And not be invincible from mid sized hits no?" ----
; robz_wp_plate: the plate tag %t_<mm> of this unit (safetygen) as the scratch rung sgx_<mm>; sg_px = found.
(define "robz_wp_plate"
		{if tagged "%t_5" {tags add "sgx_5 sg_px"}
		else tagged "%t_8" {tags add "sgx_8 sg_px"}
		else tagged "%t_10" {tags add "sgx_10 sg_px"}
		else tagged "%t_13" {tags add "sgx_13 sg_px"}
		else tagged "%t_16" {tags add "sgx_16 sg_px"}
		else tagged "%t_20" {tags add "sgx_20 sg_px"}
		else tagged "%t_25" {tags add "sgx_25 sg_px"}
		else tagged "%t_30" {tags add "sgx_30 sg_px"}
		else tagged "%t_35" {tags add "sgx_35 sg_px"}
		else tagged "%t_40" {tags add "sgx_40 sg_px"}
		else tagged "%t_45" {tags add "sgx_45 sg_px"}
		else tagged "%t_50" {tags add "sgx_50 sg_px"}
		else tagged "%t_60" {tags add "sgx_60 sg_px"}
		else tagged "%t_70" {tags add "sgx_70 sg_px"}
		else tagged "%t_80" {tags add "sgx_80 sg_px"}
		else tagged "%t_90" {tags add "sgx_90 sg_px"}
		else tagged "%t_100" {tags add "sgx_100 sg_px"}
		else tagged "%t_120" {tags add "sgx_120 sg_px"}
		else tagged "%t_150" {tags add "sgx_150 sg_px"}
		else tagged "%t_180" {tags add "sgx_180 sg_px"}
		else tagged "%t_220" {tags add "sgx_220 sg_px"}
		else tagged "%t_260" {tags add "sgx_260 sg_px"}
	}
)
; robz_wp_plate_pick: the plate of the hull part or mantlet of this event, from sg_p_* and the face tag sg_h_*:
;   mantlet = turret front; turret = its own front, side or rear; everything else = the hull front, side or rear.
;   sg_hs = a real side (left, right or a side fitting); roof and floor read the rear plate as before. Run by {call}, once per event.
;   Was: front hits the front tag, every other face the rear tag, hull and turret alike.
; ALERT robz_pool_turret_tag_missing (2026-12-22): a turret was hit and the unit has no turret plate tag (safetygen not run on it):
;   its hull plate is used. Once per unit (sg_okt).
; ALERT robz_pool_side_tag_missing (2026-12-22): a unit has a rear tag of its own but no side tag: its rear plate is used. Once per
;   unit (sg_oks). A unit on the class plate (sg_fb) is not told again.
{on "robz_wp_plate_pick"
	{if tagged "sg_p_mantlet" ("robz_wp_plate" t(sgtf))
		else tagged "sg_p_turret"
		{if tagged "sg_h_front" ("robz_wp_plate" t(sgtf))
			else tagged "sg_hs" ("robz_wp_plate" t(sgts))
			else ("robz_wp_plate" t(sgtr))
		}
		{if not tagged "sg_px" {if not tagged "sg_okt" {if not tagged "sg_fb"
			{tags add "sg_okt"}
			{con "ROBZ-ALERT robz_pool_turret_tag_missing: a unit has no turret plate tag, its hull plate is used, in safety_pool.inc robz_wp_plate_pick"}
		}}}
	}
	{if not tagged "sg_px"
		{if tagged "sg_h_front" ("robz_wp_plate" t(sgf))
			else tagged "sg_hs" ("robz_wp_plate" t(sgs))
			else ("robz_wp_plate" t(sgr))
		}
	}
	{if not tagged "sg_px"
		{if tagged "sg_hs" {if not tagged "sg_oks" {if not tagged "sg_fb"
			{tags add "sg_oks"}
			{con "ROBZ-ALERT robz_pool_side_tag_missing: a unit has no side plate tag, its rear plate is used, in safety_pool.inc robz_wp_plate_pick"}
		}}}
		("robz_wp_plate" t(sgr))
	}
	{tags remove "sg_px"}
}
; robz_wp_plate_off: all scratch tags of the plate and of the wear of one event off.
(define "robz_wp_plate_off"
	{tags remove "sgx_5 sgx_8 sgx_10 sgx_13 sgx_16 sgx_20 sgx_25 sgx_30 sgx_35 sgx_40 sgx_45 sgx_50 sgx_60 sgx_70 sgx_80 sgx_90 sgx_100 sgx_120 sgx_150 sgx_180 sgx_220 sgx_260 sg_px sg_hs sg_lev sg_also_b sg_also_t sg_w_on sg_w_s1 sg_w_s2 sg_w_s3 sg_w_s4 sg_w_q10 sg_w_q6 sg_w_q5 sg_w_q3 sg_w_q2 sg_w_q1"}
)
; robz_wp_levels: wear of a direct hit of a 75 to 128 mm gun shell on part p: whole steps sg_w_s<n> plus twentieths sg_w_q<n>,
;   set by sg_hit_part of safety_rungs.inc from shell size and plate. No stop below step 10: every hit counts, enough hits
;   always finish the pool. Was: the band tables below, with sg_capr, sg_cap6 and the stops at step 8 and 9.
(define "robz_wp_levels"
	{if tagged "sg_w_s4" ("robz_wp_add" p(%p) steps(4) cap(10))
		else tagged "sg_w_s3" ("robz_wp_add" p(%p) steps(3) cap(10))
		else tagged "sg_w_s2" ("robz_wp_add" p(%p) steps(2) cap(10))
		else tagged "sg_w_s1" ("robz_wp_add" p(%p) steps(1) cap(10))
	}
	{if tagged "sg_w_q10" ("robz_wp_addq" p(%p) q(10) cap(10))}
	{if tagged "sg_w_q6" ("robz_wp_addq" p(%p) q(6) cap(10))}
	{if tagged "sg_w_q5" ("robz_wp_addq" p(%p) q(5) cap(10))}
	{if tagged "sg_w_q3" ("robz_wp_addq" p(%p) q(3) cap(10))}
	{if tagged "sg_w_q2" ("robz_wp_addq" p(%p) q(2) cap(10))}
	{if tagged "sg_w_q1" ("robz_wp_addq" p(%p) q(1) cap(10))}
)
{on "robz_wp_steps_body"
	{if tagged "sg_lev" ("robz_wp_levels" p(body))
		else tagged "sg_cap6"
```

**P2. turret: wear of a gun shell**

Old:
```
{on "robz_wp_steps_turret"
	{if tagged "sg_cap6"
```
New:
```
{on "robz_wp_steps_turret"
	{if tagged "sg_lev" ("robz_wp_levels" p(turret))	; 2026-12-22: 75 to 128 mm gun shell, see robz_wp_levels. Was: none
		else tagged "sg_cap6"
```

**P3. engine: wear of a gun shell**

Old:
```
{on "robz_wp_steps_engine"
	{if tagged "sg_cap6"
```
New:
```
{on "robz_wp_steps_engine"
	{if tagged "sg_lev" ("robz_wp_levels" p(engine))	; 2026-12-22: 75 to 128 mm gun shell, see robz_wp_levels. Was: none
		else tagged "sg_cap6"
```

**P4. transmission: wear of a gun shell**

Old:
```
{on "robz_wp_steps_transmission"
	{if tagged "sg_cap6"
```
New:
```
{on "robz_wp_steps_transmission"
	{if tagged "sg_lev" ("robz_wp_levels" p(transmission))	; 2026-12-22: 75 to 128 mm gun shell, see robz_wp_levels. Was: none
		else tagged "sg_cap6"
```

**P5. mantlet: wear of a gun shell**

Old:
```
{on "robz_wp_steps_mantlet"	; face rung, hull step numbers, cap 10 for every band
	{if tagged "sg_b_d"
```
New:
```
{on "robz_wp_steps_mantlet"	; turret front plate, hull step numbers, cap 10 for every band
	{if tagged "sg_lev" ("robz_wp_levels" p(mantlet))	; 2026-12-22: 75 to 128 mm gun shell, see robz_wp_levels. Was: none
		else tagged "sg_b_d"
```

**P6. gun shell mark**

Old:
```
		else stuff "shell_verybig"
		else stuff "shell_big"
		else stuff "size_small" {tags add "sg_c_mid"}
```
New:
```
		; 2026-12-22: sg_c_gun = a gun shell of 75 to 128 mm (itemin2hands; mortar bombs and rockets lack it): wear by plate. Was: none
		else stuff "shell_verybig" {if stuff "itemin2hands" {tags add "sg_c_gun"}}
		else stuff "shell_big" {if stuff "itemin2hands" {tags add "sg_c_gun"}}
		else stuff "size_small" {tags add "sg_c_mid"}{if stuff "itemin2hands" {tags add "sg_c_gun"}}
```

**P7. gun shell mark cleared**

Old:
```
(define "robz_wp_class"
	{tags remove "sg_c_small sg_c_mid sg_c_big"}
```
New:
```
(define "robz_wp_class"
	{tags remove "sg_c_small sg_c_mid sg_c_big sg_c_gun"}
```

**P8. stop of the 20 to 57 mm shells: plate of the part**

Old:
```
	{if tagged "sg_h_front"
		{if tagged "sgf_5" else tagged "sgf_8" else tagged "sgf_10" else tagged "sgf_13" else {tags add "sg_cap6"}}
		else
		{if tagged "sgr_5" else tagged "sgr_8" else tagged "sgr_10" else tagged "sgr_13" else {tags add "sg_cap6"}}
	}
```
New:
```
	; 2026-12-22: the plate of the part that was hit. Was: sgf_ on a front hit, else sgr_
	{if tagged "sgx_5" else tagged "sgx_8" else tagged "sgx_10" else tagged "sgx_13" else {tags add "sg_cap6"}}
```

**P9. wear of a gun shell in the feed**

Old:
```
	{if tagged "sg_c_big" {tags add "sg_cap10"}
		else tagged "sg_c_small"
```
New:
```
	; 2026-12-22 owner: "Armor should degrade more no? And not be invincible from mid sized hits no?": a direct hit of a 75 to 128 mm gun shell on a hull part
	;   or mantlet wears by shell size and plate (sg_lev). Was: 75 to 94 mm by vehicle class, halved on medium and heavy tanks.
	;   Engine and transmission plates are hull plates: the hit wears that part and the body (sg_also_b). A mantlet hit wears the mantlet;
	;   once the gun no longer works it wears the turret too (sg_also_t; the body when the unit has no turret). Was: never the vehicle.
	; ALERT robz_wp_level_missing (2026-12-22): such a hit found no wear tag (no plate tag, or an old safety_rungs.inc): no wear.
	{tags remove "sg_lev sg_also_b sg_also_t"}
	{if tagged "sg_c_gun" {if tagged "sg_wdir" {if tagged "sg_p_face" {tags add "sg_lev"}}}}
	{if tagged "sg_lev"
		{if not tagged "sg_w_on"
			{con "ROBZ-ALERT robz_wp_level_missing: a direct hit of a 75 to 128 mm shell found no wear tag, no wear, in safety_pool.inc robz_wp_feed"}
		}
		{if tagged "sg_p_mantlet"
			{if not work "gun" 1
				{if work "turret" 1 {tags add "sg_also_t"}
					else broken "turret" 1 {tags add "sg_also_t"}
					else {tags add "sg_also_b"}
				}
			}
		}
	}
	{if tagged "sg_wdir"	; 149 mm and up as well, so a 150 mm hit there is never weaker than a 122 mm one
		{if tagged "sg_lev" {tags add "sg_also_e"} else tagged "sg_c_big" {tags add "sg_also_e"}}
		{if tagged "sg_also_e"
			{tags remove "sg_also_e"}
			{if tagged "sg_p_engine" {tags add "sg_also_b"} else tagged "sg_p_transmission" {tags add "sg_also_b"}}
		}
	}
	{if tagged "sg_lev"
		else tagged "sg_c_big" {tags add "sg_cap10"}
		else tagged "sg_c_small"
```

**P10. the second pool**

Old:
```
	; 2026-11-29 W3: the module rules of this wear event,
```
New:
```
	; 2026-12-22: the vehicle behind the engine, transmission or mantlet plate, see above. Was: none
	{if tagged "sg_also_b" {call "robz_wp_steps_body"}
		else tagged "sg_also_t" {call "robz_wp_steps_turret"}
	}
	; 2026-11-29 W3: the module rules of this wear event,
```

**P11. direct hit: real sides**

Old:
```
			{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_h_front sg_h_rear sg_h_side sg_hf"}
			{tags add "sg_wdir"}
			("robz_wp_class")
			{if hit_side front {tags add "sg_h_front sg_hf"}
				else hit_side back {tags add "sg_h_rear sg_hf"}
				else hit_side left {tags add "sg_h_side sg_hf"}
				else hit_side right {tags add "sg_h_side sg_hf"}
```
New:
```
			{tags remove "sg_b_d sg_b_h sg_b_l2 sg_b_l1 sg_b_f3 sg_b_f2 sg_b_f1 sg_h_front sg_h_rear sg_h_side sg_hf"}
			("robz_wp_plate_off")
			{tags add "sg_wdir"}
			("robz_wp_class")
			; 2026-12-22: sg_hs = a side plate; sg_rf = on this unit the label right is the nose. Was: left and right read the rear plate
			{if tagged "sg_sv" {tags add "sg_h_side sg_hs sg_hf"}
				else hit_side front {tags add "sg_h_front sg_hf"}
				else hit_side back {tags add "sg_h_rear sg_hf"}
				else hit_side left {tags add "sg_h_side sg_hs sg_hf"}
				else hit_side right
				{if tagged "sg_rf" {if tagged "sg_p_turret" {tags add "sg_h_side sg_hs sg_hf"} else {tags add "sg_h_front sg_hf"}}
					else {tags add "sg_h_side sg_hs sg_hf"}
				}
```

**P12. direct hit: plate of the part**

Old:
```
					{if tagged "sg_h_front" ("sg_hit_front") else ("sg_hit_rear")}
					else
					("robz_wp_rung_part")
					("sg_hit_part")
				}
```
New:
```
					{call "robz_wp_plate_pick"}	; 2026-12-22: the plate of the part. Was: sg_hit_front or sg_hit_rear
					else
					("robz_wp_rung_part")
				}
				("sg_hit_part")
```

**P13. direct hit: tags off after use**

Old:
```
			{tags remove "sg_h_front sg_h_rear sg_h_side sg_hf sg_wdir sgx_16 sgx_20 sgx_25 sgx_30 sgx_35 sgx_40"}
```
New:
```
			; 2026-12-22: the vehicle was worn too: its own burst does not count again on that part. Was: none
			{if tagged "sg_lev" {if tagged "sg_also_b" {tags add "sg_dh_body"} else tagged "sg_also_t" {tags add "sg_dh_turret"}}}
			{tags remove "sg_h_front sg_h_rear sg_h_side sg_hf sg_wdir"}
			("robz_wp_plate_off")
```

**P14. gun shell mark off**

Old:
```
sg_c_small sg_c_mid sg_c_big"}}	; the class stays for the contact burst
```
New:
```
sg_c_small sg_c_mid sg_c_big sg_c_gun"}}	; the class stays for the contact burst
```

**P15. blast: a side fitting is a real side**

Old:
```
			{if tagged "sg_sv" {tags add "sg_h_side sg_hf"}
				else hit_side front
```
New:
```
			("robz_wp_plate_off")
			{if tagged "sg_sv" {tags add "sg_h_side sg_hs sg_hf"}	; 2026-12-22: the side plate. Was: the rear plate
				else hit_side front
```

**P16. blast: plate of the part**

Old:
```
					{if tagged "sg_h_front" ("sg_blast_front") else ("sg_blast_rear")}
					else
					("robz_wp_rung_part")
					("sg_blast_part")
				}
```
New:
```
					{call "robz_wp_plate_pick"}	; 2026-12-22: the plate of the part. Was: sg_blast_front or sg_blast_rear
					else
					("robz_wp_rung_part")
				}
				("sg_blast_part")
```

**P17. blast: tags off after use**

Old:
```
			{tags remove "sg_h_front sg_h_rear sg_h_side sg_hf sgx_16 sgx_20 sgx_25 sgx_30 sgx_35 sgx_40"}
```
New:
```
			{tags remove "sg_h_front sg_h_rear sg_h_side sg_hf"}
			("robz_wp_plate_off")
```

**P18. header: plate of the part**

Old:
```
;     body, turret, engine, transmission: the rung of the vehicle face (front hit = front rung sgf_, every other face =
;       rear rung sgr_; a blast is front or back by position, a named side fitting = rear rung). This is the face weight:
;       side, rear and roof plates sit on the lower rung, so they climb faster.
```
New:
```
;     body, turret, engine, transmission, mantlet: the plate of that part on the side that was hit, from the unit tags
;       (hull sgf_ sgs_ sgr_, turret sgtf_ sgts_ sgtr_, mantlet = turret front). A blast is front or back by position, a
;       named side fitting = side plate, roof and floor = rear plate.
;       Was (until 2026-12-22): hull and turret shared the front and rear plate of the hull; the side counted as rear.
```

**P19. header: wear of a gun shell**

Old:
```
;   Class floor: size_minimum (20 to 50 mm HE) cannot lift the body or turret pool past step 6 unless the
;   face rung is under 15 mm (sgf_ / sgr_ 5 8 10 13). shell_maximum, size_maximum and shell_super lift every cap to 10.
;   2026-12-10 build E (owner: "side hits should still do wear"): size_small (75 to 88 mm HE) that reaches the plate
;   (band d, h, l2): cap 10, light tank and armoured car the full table, medium and heavier the reduced table sg_capr;
;   band l1 and thinner: cap 6 as size_minimum. Was: size_small capped at 6 like size_minimum.
```
New:
```
;   Class floor: size_minimum (20 to 50 mm HE) cannot lift the body or turret pool past step 6 unless the
;   plate hit is under 15 mm (5 8 10 13). shell_maximum, size_maximum and shell_super lift every cap to 10.
;   Gun shells of 75 to 128 mm, direct hit (2026-12-22 owner: "Armor should degrade more no? And not be invincible from
;   mid sized hits no?"): no stop on any plate. Wear = 3 x (plate the shell breaks / plate hit) ^ 1.3 steps, at most 4,
;   from the tags sg_w_* of sg_hit_part (safety_rungs.inc). Plate the shell breaks: 29 mm (75 to 94 mm shell),
;   38 mm (95 to 105 mm), 49 mm (114 to 128 mm). A hit on the engine or transmission wears that part and the body.
;   Mortar bombs, rockets and blasts keep the band table.
;   Was: step 8 at most on thick plate; 75 to 88 mm by vehicle class (light tank full table, others half).
```

**P20. header: scratch tags**

Old:
```
;     marks, 0.1 s), sg_own, sg_go,
```
New:
```
;     marks, 0.1 s), sg_c_gun (gun shell of 75 to 128 mm, 0.1 s), sg_lev (wear by plate), sg_w_* (that wear), sg_hs (side
;     plate), sg_also_b / sg_also_t (body / turret worn too), sg_own, sg_go,
```

**P21. header: alert list**

Old:
```
;   robz_floor_break_missing, robz_pool_ko_twice. Each is described where it is raised.
```
New:
```
;   robz_floor_break_missing, robz_pool_ko_twice, robz_pool_side_tag_missing, robz_pool_turret_tag_missing,
;   robz_wp_level_missing. Each is described where it is raised.
```

### resource/set/stuff/shell/bullet114_fin.fg.ammo

**A1. typo, this shell gives no wear today**

Old:
```
"shell_verybigfg"
```
New:
```
"shell_verybig"
```

## 7. Risks

- Medium tanks die about 2.5 times as fast to 75 to 88 mm HE: a 40 mm side in 5-6 hits instead of 14-15. HE from tank guns becomes a real weapon against sides.
- Some plates last longer against 105 and 122 mm than today: 80 mm sides that were read as 40 mm, and 70 to 85 mm turret fronts that were read as the 45 mm hull.
- Near bursts wear corrected fronts less, for example Pz IV H and Churchill VII.
- A thinner patch in a thick plate, such as the lower side of the Jumbo, uses the figure of the main plate.
- Sub-mods with their own .def copies lack the new tags. They fall back to the old plates and raise an alert.
- Checked by simulation of the script text only. Not run in the game.

## 8. Short game test (you run it)

1. M4A1 side, 75 mm HE: out after about 5-6 hits.
2. Tiger I front, 75 mm HE: about 17-19 hits. Side: 13-14.
3. Jumbo front, 122 mm HE: about 9-10.
4. Tiger I mantlet, 105 mm HE: gun out after about 15.
5. M4A1 side, 37 mm HE: never out by wear.
6. `game.log`: none of the three new alerts.

Tracks, crew and fire can end a test sooner than the wear.


## 9. HE wear, stronger numbers: what the owner said yes to (2026-12-22)

Owner words: "Is the plan still under representing blast wear from a realistic perspective?" and, after the table below, "Do the he system fixes."

Hits to knock out, direct HE hits on the plate, by wear alone:

| Plate | 75-94 mm | 95-105 mm | 114-128 mm |
|---|---|---|---|
| 30 mm | 2-3 | 1-2 | 1 |
| 60 mm | 10 | 4-5 | 2-3 |
| 100 mm | 17 | 8 | 4-5 |
| 150 mm | 27 | 12 | 6-8 |

Also said to the owner: 150 mm guns are raised so they are never weaker than 122 mm on the same plate. No plate is ever immune.

Rule that gives this (work/strong.js, work/strong.txt = every plate):
- steps per hit = k x (plate broken / plate hit)^1.3 of the 10 steps; k = 3 for 75-94 mm, 5 for 95-105 mm, 7 for 114-128 mm; plate broken 29.2 / 38.4 / 49 mm as in the plan.
- the shell can break that plate (broken / hit is 0.95 or more): x 1.75.
- 18 steps or more: sure knock-out on that hit, no last-step roll.
- else the last step keeps its 1 in 2 roll, as today.
- the old limit of 4 steps a hit is gone; nothing stops early.

Real tests behind it: 122 mm HE on Tiger II front, 1 hit: spall, burst welds, fire inside; 76 mm HE on Pz IV engine side, 1 hit: hole 130 x 350 mm; 90 mm HE on Panther front, 1 hit: cracked welds only; 75 mm HE on Panther front, 3 rounds: no damage. No test gives a hit count: the counts are estimates.

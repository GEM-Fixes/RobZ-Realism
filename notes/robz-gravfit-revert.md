# RobZ: gravity fit of the direct barrage guns, what to revert (2026-11-28)

Owner ruling of 2026-11-28: a gun reaches its max range at 45 degrees, max ranges do not increase, only gravity is adjusted. Not run in the game.

## Revert

- Search `resource/set/stuff` for `GRAVFIT` and delete each line that holds the word (one per file). Nothing else was changed in these files.
- Or copy the files back from `robz realism mod 1.31.0.arsenal-undo/gravfit-20261128/`.
- Then remove topic 0g from BALANCE.md and the entry in CHANGES.md.

## Per file

| File | Units | Line added | Gravity before (inherited or from the preset) | Max range (m) |
|---|---|---|---|---|
| `set/stuff/gun/152mm_ml20a_2` | isu152,su152 | `{gravity 8.21}` | 8 | 580 |
| `set/stuff/gun/152mm_ml20a_2_vet` | isu152_guard | `{gravity 8.21}` | 8 | 580 |
| `set/stuff/gun/90mm_m3_m36_2` | m36,m36b1 | `{gravity 12.86}` | 10 | 580 |
| `set/stuff/gun/90mm_m3_m36_2_vet` | m36_vet | `{gravity 12.86}` | 10 | 580 |
| `set/stuff/gun/88mm_flak36_2` | np_sdkfz8_flak,flak36a,flak36a_fin | `{gravity 15.23}` | 12 | 490 |
| `set/stuff/gun/88mm_flak37_2` | sdkfz8 | `{gravity 15.23}` | 12 | 490 |
| `set/stuff/gun/88mm_flak18_2` | flak18a | `{gravity 15.23}` | 12 | 490 |
| `set/stuff/gun/88mm_flak36_2_vet` | flak36a_vet | `{gravity 15.23}` | 12 | 490 |
| `set/stuff/gun/76mm_m1a2_2` | m18,m4a1_76w,m4a1_76w_eng,m4a2_76w,m4a3e8,m4a3e8_fury | `{gravity 15.78}` | 12 | 450 |
| `set/stuff/gun/76mm_m7_2` | m10wolverine,m10wolverine_42,m10wolverine_eng | `{gravity 15.78}` | 12 | 450 |
| `set/stuff/gun/75mm_dt_2_elite` | elite_resita | `{gravity 11.66}` | 10 | 440 |
| `set/stuff/gun/75mm_dt_2` | resita | `{gravity 11.66}` | 10 | 440 |
| `set/stuff/gun/76mm_zis3_2` | zis3,zis3_41,zis3_42,su76 | `{gravity 11.66}` | 10 | 440 |
| `set/stuff/gun/76mm_zis3_2_vet` | zis3_guard,su76_guard | `{gravity 11.66}` | 10 | 440 |
| `set/stuff/gun/122mm_m30s_2` | su122 | `{gravity 7.54}` | 8 | 390 |
| `set/stuff/gun/105mm_m4a3_2` | m4a3_105 | `{gravity 6.5}` | 6 | 380 |
| `set/stuff/gun/75mm_m3_2` | m4sherman,m4a1,m4a1_eng,m4a2,m4a3_75,m4a3_zippo,m4a4,m4a4_tulip | `{gravity 6.99}` | 6 | 340 |
| `set/stuff/gun/75mm_m2_2` | m8_howitzer,lvt4,m8 | `{gravity 5.17}` | 5 | 310 |
| `set/stuff/gun/75mm_type41_2` | type41_mountaingun | `{gravity 7}` | 5 | 300 |

## Not in this list

- `128mm_pak44_2`: fitted below 45 degrees because of the shell ceiling (gravity 8 -> 9.51); marked SKYFIX, see `robz-skyfix-revert.md`.
- `75mm_type90_2`: fitted below 45 degrees because of the shell ceiling (gravity 10 -> 10.25); marked SKYFIX, see `robz-skyfix-revert.md`.
- `290mm_mortar`: spigot mortar fired direct at 80 m, not a barrage gun; not changed.

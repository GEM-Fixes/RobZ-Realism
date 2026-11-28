# RobZ: launch below 45 degrees for the units that hit the sky box, what to revert (2026-11-28)

Owner decision of 2026-11-28: "launch angle below 45 degrees only for sky box hitting units". The engine removes a shell above 204.8 m of world height, and at a 45 degree launch the top of the arc is a quarter of the range whatever the gravity. So these units reach their max range below 45 degrees. No max range was changed. Revert when the ceiling is lifted (engine or map side) or when a range changes. Not run in the game.

## Revert all at once

- Copy the 20 files back from the undo folder `robz realism mod 1.31.0.arsenal-undo/skyfix-20261128/resource/set/stuff/gun/` to `robz realism mod 1.31.0/resource/set/stuff/gun/`.
- Or by hand: search the gun folder for `SKYFIX`. In each file delete every line that holds the word. In the 18 howitzer files also put the old `{range R R}` line back (table below). Nothing else was changed in these files.
- Then remove topic 0s from BALANCE.md and the entry in CHANGES.md, and rescan: `node tools/gunaxis/gunaxis.js <mod> --game <dir> --exe mowas_2 --ground 40 --sky-safety 5 --format arty`.

## Howitzers, per file (`resource/set/stuff/gun/`)

| File | Units | Line now | Revert to | Pin lines to delete (per-ammo aim range) | Launch angle at max range now (was 45) |
|---|---|---|---|---|---|
| `155mm_longtom` | cannon/longtom_155mm | `{range 1040 760}` | `{range 760 760}` | `{parameters "fg" {aimRange 760}}` `{parameters "wp" {aimRange 760}}` `{parameters "aphe" {aimRange 760}}` `{parameters "aphebc" {aimRange 760}}` `{parameters "sm" {aimRange 760}}` | 32.88 deg |
| `155mm_longtom_vet` | cannon/longtom_155mm/longtom_155mm_vet | `{range 1105 790}` | `{range 790 790}` | `{parameters "fg" {aimRange 790}}` `{parameters "wp" {aimRange 790}}` `{parameters "aphe" {aimRange 790}}` `{parameters "aphebc" {aimRange 790}}` `{parameters "sm" {aimRange 790}}` | 32.17 deg |
| `170mm_kanone_18` | cannon/morser18/17cm_kanone | `{range 1040 760}` | `{range 760 760}` | `{parameters "fg" {aimRange 760}}` | 32.88 deg |
| `149mm_obice` | tank_medium/m149, tank_medium/m149/m149_vet | `{range 945 710}` | `{range 710 710}` | `{parameters "fg" {aimRange 710}}` | 33.81 deg |
| `150mm_type_89` | cannon/155gpf/type_89 | `{range 870 670}` | `{range 670 670}` | `{parameters "fg" {aimRange 670}}` `{parameters "wp" {aimRange 670}}` | 34.66 deg |
| `155mm_m12` | tank_medium/m12gmc | `{range 840 650}` | `{range 650 650}` | `{parameters "fg" {aimRange 650}}` `{parameters "wp" {aimRange 650}}` `{parameters "aphe" {aimRange 650}}` `{parameters "aphebc" {aimRange 650}}` `{parameters "sm" {aimRange 650}}` | 34.82 deg |
| `155mm_m12_vet` | tank_medium/m12gmc/m12gmc_vet | `{range 840 650}` | `{range 650 650}` | `{parameters "fg" {aimRange 650}}` `{parameters "wp" {aimRange 650}}` `{parameters "aphe" {aimRange 650}}` `{parameters "aphebc" {aimRange 650}}` `{parameters "sm" {aimRange 650}}` | 34.82 deg |
| `203mm_gun` | cannon/203b4 | `{range 770 600}` | `{range 600 600}` | `{parameters "fg" {aimRange 600}}` | 35.06 deg |
| `114mm_bl45` | cannon/bl45 | `{range 770 600}` | `{range 600 600}` | `{parameters "fg" {aimRange 600}}` | 35.06 deg |
| `183mm_bl72` | cannon/bl72 | `{range 770 600}` | `{range 600 600}` | `{parameters "fg" {aimRange 600}}` | 35.06 deg |
| `152mm_ml20` | cannon/np_ml20 | `{range 740 580}` | `{range 580 580}` | `{parameters "fg" {aimRange 580}}` `{parameters "aphebc" {aimRange 580}}` `{parameters "heat" {aimRange 580}}` | 35.27 deg |
| `203mm_m115` | cannon/longtom_155mm/m115 | `{range 630 560}` | `{range 560 560}` | `{parameters "fg" {aimRange 560}}` | 40 deg |
| `203mm_m115_vet` | cannon/longtom_155mm/m115_vet | `{range 630 560}` | `{range 560 560}` | `{parameters "fg" {aimRange 560}}` | 40 deg |
| `210mm_mrs18` | cannon/morser18 | `{range 630 560}` | `{range 560 560}` | `{parameters "fg" {aimRange 560}}` | 40 deg |
| `210mm_gun` | cannon/obice14940, cannon/obice210 | `{range 630 560}` | `{range 560 560}` | `{parameters "bullet210_ita" {aimRange 560}}` | 40 deg |
| `155mm_gpf` | cannon/155gpf | `{range 565 500}` | `{range 500 500}` | `{parameters "fg" {aimRange 500}}` `{parameters "wp" {aimRange 500}}` `{parameters "aphe" {aimRange 500}}` `{parameters "aphebc" {aimRange 500}}` `{parameters "sm" {aimRange 500}}` | 39.82 deg |
| `155mm_m114` | cannon/m114 | `{range 565 500}` | `{range 500 500}` | `{parameters "fg" {aimRange 500}}` `{parameters "wp" {aimRange 500}}` `{parameters "aphe" {aimRange 500}}` `{parameters "aphebc" {aimRange 500}}` `{parameters "sm" {aimRange 500}}` | 39.82 deg |
| `155mm_m114_vet` | cannon/m114/m114_vet | `{range 565 500}` | `{range 500 500}` | `{parameters "fg" {aimRange 500}}` `{parameters "wp" {aimRange 500}}` `{parameters "aphe" {aimRange 500}}` `{parameters "aphebc" {aimRange 500}}` `{parameters "sm" {aimRange 500}}` | 39.82 deg |

- `149mm_obice_vet` has no range line of its own and follows `149mm_obice`: nothing to revert there.
- The vet files have their own range line and carry their own SKYFIX lines.

## Direct barrage guns, per file

| File | Units | Line added | Gravity before (inherited) | Gravity of the 45 degree fit | Launch angle at max range now (before) |
|---|---|---|---|---|---|
| `128mm_pak44_2` | pak44,jagdtiger,jagdtiger_ger2 | `{gravity 9.51}` | 8 | 10.74 | 31.13 deg (24.1) |
| `75mm_type90_2` | t90_75m | `{gravity 10.25}` | 10 | 10.26 | 43.39 deg (38.5) |

- Revert: delete the one SKYFIX line; the gravity falls back to the inherited value.

## What the values rest on

- Ground under the gun up to 40 m of world height plus 5 m of safety (my assumption). Maps with higher ground: 3v3_mud 100.5 m, 3v3_vapi 83.05 m, 3v3_alexandria 70 m, 8v8_sand_and_steel_v3 45.85 m, 6v6_transylvanian pass 42.35 m.
- The worst spread roll as the tool models it from the engine code. Before: 20 weapon places lost shells; after: 0. Numbers per place: `robz-skyfix.tsv`; reasons: `robz-gunaxis.md`, Finding 2b.
- If a range in one of these files changes, the value must be fitted again: for a howitzer the tool prints the aim range as `fitAimRange` on every row with GA_SKY; for a direct gun raise the gravity until GA_SKY shows and step back.

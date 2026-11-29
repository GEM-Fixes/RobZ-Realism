# RobZ Realism 1.31.0: filler audit, part "other" (rockets, launchers, grenades, mines, charges, bombs)

Date: 2026-11-29. Read-only audit. No game data or tool code was changed. Nothing was run in the game.
Mod tree: `E:\RobZ Realism\robz realism mod 1.31.0\resource` (paths below are relative to `resource/`).
Brief: `E:\arsenal-tmp\filler\BRIEF.md`. Scratch: `E:\arsenal-tmp\filler\other\`.

## Counts

| section                        | entries |
|--------------------------------|---------|
| 1. OFF                         | 7       |
| 2. Differs on purpose          | 1       |
| 3. No reference found          | 4       |
| 4. Checked and fine            | 6       |
| 5. Orphans (no weapon fires)   | 2       |
| 6. Outside the filler scheme   | about 45 files, listed by group |

## The convention (what the number means) [V] unless tagged

- The "filler value" is NOT a mass. It is a blast-energy number: the macros in `set/stuff/reactive/.presets`
  (lines 36-140) and `properties/robz/weapon.inc` (lines 10-70) put it into the anti-tank `{damage blastwave {energy}}`
  layer (x1.15 for `fg_minimum`, `fg_medium_v2`, `fg_v3`, `fg_medium_v3`; x1.2 for `fg_rocket_medium`; x1.0 for
  `fg_rocket_heavy`) and scale the anti-personnel areas by `(value + 5)`.
- Big rockets that do not call a macro ("custom" in the author's table) write the same number straight in as the
  first `{energy}` of the anti-tank layer.
- The kg -> value mapping is the author's own design table, copied into `set/stuff/reactive/.presets` lines 4-34
  (from `tings to do.txt` lines 632-691). It states the real filler in kg (plain filler mass, no TNT factor) and the
  chosen value. Read off those points, the rocket convention is [I]:
  - small rocket in `fg_minimum` (M-8 point): value = 3.78 x cube root of kg (0.5 kg -> 3.0);
  - medium rockets 2-5 kg (`fg_rocket_medium` / `fg_rocket_heavy`): value = about 2.5 x kg
    (4.5in M8 2.56, Land Mattress 2.52, 15 cm Wgr 41 2.60, M-13 2.41 per kg);
  - large custom rockets 28-50 kg: value = 0.80 x kg (M-31 0.796, 28 cm WK 0.802 per kg);
  - between 5 and 16 kg the table has no point; there I give the band between the two lines.
- Grenades, AT grenades, charges, mines, infantry launchers and rifle grenades do NOT use a filler-scaled macro.
  Their raw energies carry a vanilla comment `; kg` that is not a mass (vanilla AS2 `grenade_ap.pattern` has
  `{energy 2.0} ; kg`, vanilla `calliope.ammo` `{energy 5} ; kg`). They are listed in section 6, not judged.
- Tolerance: 10 %. The mod stores values in steps of 0.05 to 0.5 on values of 2.9 and up, so its rounding step is
  never larger than 10 % of the value for the macro entries; 10 % is the larger rule and was used throughout.

## 1. OFF

| entry | file:line | mod value | reference (converted) | diff | reference source | what looks wrong |
|---|---|---|---|---|---|---|
| 21 cm Nebelwerfer 42 fires the 28 cm rocket | `set/stuff/reactive/nebel42.weapon:3` -> `nebel.fg.ammo:15` | 40 (28 cm WK, 49.9 kg) | 10.17 kg -> 8.1 (0.8 line) to 25.4 (2.5 line) | +57 % over the top of the band | GoH `gamelogic.pak set/stuff/reactive/210mm_nebelwerfer.ammo:15` filler(10.17); MACE `210mm_werfer_21.ammo:15` filler(9.5) agrees | weapon filling `"ammo nebel"` gives the 21 cm launcher the 28 cm Wurfkoerper blast (and the 32 cm Flamm as second type). Vanilla AS2 wired it to `"ammo nebel42"`; the mod's `nebel42.ammo` (energy 15) is now fired by nothing. No note in BALANCE.md / CHANGES.md [V]. |
| 8 cm R-Sprgr (8 cm Raketen-Vielfachwerfer) | `set/stuff/reactive/8cm_wurfgranate.ammo:14` | `fg_rocket_medium` 5.0 | 0.6 kg -> 3.2 (`fg_minimum`, M-8 point) | +56 % | source: Wikipedia "8 cm Raketen-Vielfachwerfer", filling weight 0.6 kg (no mod or GoH figure) | copy of the Calliope 4.5in M8 entry: same macro, same 5.0, same `{mass 20.3}`. A 0.6 kg rocket should sit with the M-8 (`fg_minimum` ~3.2). |
| Tulip (RP-3 60 lb head) | `set/stuff/reactive/tulip.ammo:15` | 9 | 5.45 kg -> 13.1 (2.41/kg, M-13 point); band 4.4-13.6 | -31 % vs the nearest table point [I] | Valour (AS2) `mods/# v a l o u r/resource/set/stuff/reactive/76mm.arl.ammo:15` "5.45kg TNT"; GoH `76mm_rp3.he.ammo:14` filler(6) and Wikipedia RP-3 6.35 kg agree within 15 % | a 5.5-6 kg rocket gets less than the M-13 (4.9 kg -> 11.8). Valour GoH `tulip.ammo` filler(2.31) is a copy of the M8 (weight 18.143 too), not used. |
| Sturmtiger 38 cm R Sprgr 4581 | `set/stuff/reactive/sturmtiger.ammo:15` | 50 | 125 kg -> 100 (0.8 line) | -50 % | GoH `380mm_rw61.ammo:14` filler(125); Wikipedia Sturmtiger 125 kg agrees | 2.5 x the 28 cm filler but only 1.25 x its value. A cube-root scale from the 28 cm point would give 54 (-7 %), so this depends on which rule the author meant [I]. Fired by `380mm_rw61.weapon` and `380mm_rw61_2.weapon`. |
| 32 cm Wurfkoerper Flamm (incendiary) | `set/stuff/reactive/nebel.incendiary.ammo:15` | 25 (HE-style blast, plus fire) | no HE filler (45 kg Flammoel; burster not given) | n/a | source: Wikipedia "28/32 cm Nebelwerfer 41": 50 l = 45 kg incendiary oil | the design table (`reactive/.presets:33`, "32cm wurfkoerper MF1 50 = 39,8kg -> 25") counts the oil mass as explosive filler. 25 equals a ~31 kg HE rocket on the 0.8 line. Could be a deliberate stand-in, but nothing says so [I]. |
| Type 4 20 cm rocket | `set/stuff/reactive/20cm_rocket.ammo:15` | 25 | 16.2-16.5 kg -> 13 (0.8 line) | +92 % | source: Wikipedia "Type 4 20 cm rocket launcher" 16.5 kg TNT (Ness), 16.2 kg (Chamberlain & Gander); Valour GoH `jap.pak 20cm_rocket.ammo` filler(4.5) with weight 109.6 is a 21 cm template copy, not used | the mass in the design table (16.2 kg, `reactive/.presets:17`) is right, but the value ranks above the M-31 (28.9 kg -> 23). The table contradicts itself; one of the two is off. Fired by `t4_20cm.weapon`, `t4_20cm_elite.weapon`. |
| M18 57 mm recoilless HE | `set/stuff/bazooka/m18recoilless.fg.ammo:9` | raw energy 1 (no macro) | 0.27 kg -> 2.9 (`fg_minimum_low`, 57 mm T18 point 0.17 kg -> 2.5, cube root) | -65 % | GoH `set/stuff/bazooka/recoilless.he.ammo:9` filler(0.270) | an HE round with a real filler gets the infantry-launcher energy 1. The mod's own 57 mm gun HE (`shell/bullet57.us-eng.us.fg.ammo:6`) has `fg_minimum_low` 2.4. Gun-shell scope overlap: same calibre, different round (M306 vs T18). |

## 2. Differs on purpose

- Calliope 4.5in M8, `set/stuff/reactive/calliope.ammo:14`, `fg_rocket_medium` 5.0 = 1.95 kg. Mods (MACE `114mm_m8.he.ammo:14`,
  Valour GoH `usaf.pak calliope.ammo:14`) and GoH (`114mm_m8.ammo:14`) give 2.31 kg -> 5.9 (-15 %). The design table
  (`reactive/.presets:27`, "4.5-in HE M8 = 1,95kg") names the plain M8; Wikipedia "M8 (rocket)": M8 4.3 lb (1.95 kg),
  M8A3 5.1 lb (2.31 kg). The other files use the M8A3. Variant choice, documented in the table.

## 3. No reference found (or no conversion rule)

| entry | file:line | mod value | what was found |
|---|---|---|---|
| Type 4 Ha-To 30 cm (weapon `t4_30cm`; a mortar per BALANCE.md 0x, so shared with the mortar part) | `set/stuff/reactive/30cm_rocket.ammo:15` | 35 | design table "300mm rocket = ~30kg?" (author unsure). Wikipedia: 170 kg projectile, no filler. Valour GoH `jap.pak 30cm_rocket.ammo` filler(28.9) weight(127) is the M-30 figure on a 30 cm WK weight: a copy, not used. |
| Goliath Sd.Kfz. 303 (100 kg charge, `{mass 100}`) | `set/stuff/reactive/goliath.ammo:10` | 30 | GoH `explosive/goliath.100kg.ammo` has no filler key. On the 0.8 line 100 kg would be 80, but no table point covers demolition charges [I]. |
| Off-map 240 mm strike | `set/stuff/bombing/artillery_explosion_240.ammo:6` | 16 | GoH `bombing/artillery_single_240.ammo:6` filler(24.52). No mod rule for off-map; on-map heavy shells (gun part) use `fg_maximum` 28 for 210 mm (`shell/bullet210.ammo`) and 42 for 280 mm, so 16 looks low [I]. For the gun-shell part to judge. |
| Off-map "mega" strike | `set/stuff/bombing/artillery_explosion_mega.ammo:6` | 15 | projectile not named; no reference. Smaller first-layer energy than the 240 mm strike. |

## 4. Checked and fine

| entry | mod value | reference | step |
|---|---|---|---|
| BM-13 M-13 `reactive/katusha.ammo:14` | `fg_rocket_heavy` 11.8 | 4.9 kg (Horten's Frontline `mrls_bm13_single_132.ammo:6`; GoH `132mm_bm13.ammo:14`) -> 11.8 (table point) | 1 |
| 15 cm Wgr 41 `reactive/nebel41.fg.ammo:14` (Nebelwerfer 41 and Panzerwerfer 42, same rocket) | `fg_rocket_medium` 6.5 | 2.5 kg (Horten's `150mm_nebelwerfer.he.ammo:15`; GoH `150mm_nebelwerfer.ammo:15`) -> 6.5 | 1 |
| 28 cm WK Spreng `reactive/nebel.fg.ammo:15` (Wurfrahmen 40, sWG 41) | 40 | 50 kg (GoH `280mm_nebelwerfer.ammo:14`; Wikipedia 50 kg) -> 40 | 2 |
| M-31 300 mm `reactive/m31.ammo:15` (BM-31-12) | 23 | 28.9 kg (Horten's `300mm_bm31.ammo:14`; GoH `300mm_bm30.ammo:14`) -> 23.1 | 1 |
| Land Mattress `reactive/lm_ammo.ammo:14` | `fg_rocket_medium` 8.0 | 3.18 kg (Valour GoH `britain.pak lm_ammo.ammo:14`; Wikipedia 3.18 kg "warhead") -> 8.0. GoH base `76mm_landmattress.ammo:14` says 2.67 kg (-16 %), the only dissent | 1 |
| BM-8 M-8 82 mm `reactive/bm8.ammo:14` | `fg_minimum` 3.5 | 0.64 kg (Horten's `82mm_rs82.ammo:14`; GoH `82mm_bm8.ammo:14`; Wikipedia BM-8) -> 3.26, +7 %. Note: the mod's own table says 0.5 kg -> 3.0 (`reactive/.presets:24`); the file (3.5) disagrees with its table by 17 % but is the one nearer the 0.64 kg reference | 1 |

## 5. Orphans (in the mod, fired by no weapon) [V]

- `set/stuff/reactive/nebel42.ammo:15`, energy 15 (vanilla 21 cm round; `nebel42.weapon` now fires `"ammo nebel"`, see OFF).
- `set/stuff/reactive/panzerwerfer42.ammo:15`, energy 10 (`panzerwerfer42.weapon` fires `"ammo nebel41"`, which is right).

## 6. Outside the filler scheme (raw energies, no filler-scaled macro): not judged

- Hand grenades AP (`set/stuff/grenade/01 grenade_ap/*.grenade`, 11 files): first energy 1.0-1.3, ordering broadly follows
  real filler (Type 97/99 1.0, F1/Mk1/M61 1.1, M39 1.2, M24/Breda/OTO/Hungarian 1.3).
- AT grenades and bundles (`grenade/02 grenade_at/`): hohlladung 4.0, m24x5 5.0, rg42x3 5.0, type99at 30, rest inherit patterns.
- Charges: satchel 20, dynamite 20, Geballte Ladung 3 kg (`explosive/dynamite_ladung`) 30, Kasapanos 4 kg 20 (2 kg one inherits
  RPG-40). Remark [I]: the 4 kg Kasapanos is below the 3 kg Ladung, and the Type 99 magnetic mine (well under 1 kg filler) equals
  the 3 kg Ladung at 30.
- Mines: `explosive/s_mine.antipersonnel.mine` 1.5; other mines come from vanilla, not in the mod.
- Infantry AT launchers (`set/stuff/bazooka/*.ammo`: bazooka, panzerfaust, panzershreck, piat, type 4, boom): all energy 1 from
  `rpg_ammo.pattern` whatever the warhead (0.23-0.8 kg real). Rifle grenades (`set/stuff/ammo/*grenade*.ammo`): 1.0-1.1.
- Hungarian Buzoganyveto 215 mm HEAT (`set/stuff/missile/buzoganyveto215.ammo`): 15.
- Air bombs: not overridden by the mod (vanilla data), not audited.

## Found outside the obvious folders (other parts' scope) [V]

The grep for `("fg...` over `resource/set` found filler macros only in `set/stuff/shell/` and `set/stuff/reactive/`. Items for the
other parts in unexpected places:
- `set/stuff/ammo/brixia45.fg.ammo` - Brixia 45 mm mortar bomb in the small-arms ammo folder, raw energy 1.0, no macro (mortar part).
- `set/stuff/reactive/(broken)brixia45.fg.ammo` - a disabled copy beside it (mortar part).
- `set/stuff/reactive/5cm_grenade.fg.ammo`, `5cm_grenade_brixia.fg.ammo` - Type 89 knee mortar / Brixia rounds in the rocket root (mortar part).
- `set/stuff/reactive/mortar150.fg.ammo:12` - 150 mm Type 97 mortar in the rocket root, `fg_medium_v2` 7.9 (mortar part).
- `set/stuff/reactive/werfer42.weapon` fires vanilla `"ammo mortar fg"` (energy 2, no mod copy) (mortar part).
- `set/stuff/reactive/30cm_rocket.ammo` - Ha-To 30 cm mortar under a rocket name (audited here, section 3).
- `set/stuff/bombing/mortar_explosion.ammo` (2), `mortar_explosion_60.ammo` (1.2) - off-map mortar strikes (mortar part).
- `set/stuff/shell/bullet183/203/210/280*.ammo` - heavy howitzer shells with `fg_maximum`: gun part, normal place.

## References used

- Mods: Valour AS2 (`F:\...\Men of War Assault Squad 2\mods\# v a l o u r`, comments in `reactive/*.arl.ammo`); Valour GoH
  (workshop 2537987794, `britain.pak`, `jap.pak`, `usaf.pak`); MACE (workshop 2905667604, `gamelogic.pak`); Horten's Frontline
  (workshop 3359417100, `gamelogic.pak`). Key in GoH-based mods: `("rocket_level_N" weight(kg) filler(kg))`.
- GoH base: `E:\SteamLibrary\steamapps\common\Call to Arms - Gates of Hell\resource\gamelogic.pak`, `set/stuff/reactive/*.ammo`,
  `set/stuff/bazooka/recoilless.he.ammo`, `set/stuff/bombing/artillery_single_*.ammo` (same `filler(kg)` key).
- Sources (web, Wikipedia pages): "M8 (rocket)", "Land Mattress", "RP-3", "28/32 cm Nebelwerfer 41", "21 cm Nebelwerfer 42",
  "Sturmtiger", "Type 4 20 cm rocket launcher", "Type 4 Ha-To", "BM-8", "8 cm Raketen-Vielfachwerfer", "Katyusha rocket launcher".
  A general web search was refused by the search tool; only these pages were read.

## Not verified

- Nothing run in the game. The kg -> value rules above are read off the author's table points [I]; the author never wrote a formula.
- The 5-16 kg gap (Tulip) and the >50 kg range (Sturmtiger, Goliath) have no table point, so those verdicts depend on the rule chosen.
- Which ammo type a `"ammo nebel"` filling picks first (fg or incendiary) was not checked in the engine.

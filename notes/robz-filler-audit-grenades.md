# RobZ Realism 1.31.0: filler audit, part "grenades" (grenades, throwables, charges, mines, Goliath)

Date: 2026-11-29. Read-only audit. No game data or tool code was changed. Nothing was run in the game.
Mod tree: `E:\RobZ Realism\robz realism mod 1.31.0\resource` (paths below are relative to `resource/`).
"vanilla" = base AS2 `F:\...\Men of War Assault Squad 2\resource\gamelogic.pak` (files the mod does not replace).
Brief: `E:\arsenal-tmp\filler\BRIEF.md`. Scratch: `E:\arsenal-tmp\filler\grenades\` (extracted vanilla, GoH and mod data).
Owner's order: "Lookup goliath. Also check grenades and throwables as well".

## Counts

| section                               | entries |
|---------------------------------------|---------|
| 0. Goliath                            | 1 (OFF) |
| 1. OFF (besides Goliath)              | 12      |
| 2. Differs on purpose                 | 0       |
| 3. No reference found                 | 2       |
| 4. Checked and fine                   | 25      |
| 5. Orphans (in data, carried by none) | 3       |

## The convention [V] unless tagged

- No grenade, charge or mine uses a filler-scaled macro. All are raw `{damage blastwave {energy} {area}}` blocks; the
  `; kg` comment after `{energy}` is a vanilla leftover, not a mass.
- Hand grenades: the author left a table, `tings to do.txt` lines 589-599 (weight, real filler in g, range, energy and
  areas). Read off it: offensive / small-fragment grenades 58-65 g -> 1.0, 112 g -> 1.2, 165 g -> 1.3, i.e. about
  energy = 0.83 + 0.0029 x g [I]; defensive / big-fragment grenades (F1, Mk2, Mills, 52-70 g) -> 1.1 with a wider
  single area (4.3-9 m). Offensive grenades (M24, M39) get a small inner area (2-4.5 m) plus a 0.5 layer to 7.5-8.5 m.
  Rifle grenades: `tings to do.txt` 601-624 (filler and penetration per type); frag rifle grenades copy the hand
  grenade they are built on.
- Thrown AT grenades: `set/stuff/grenade/grenade_at.pattern` gives a flat 5.0 (area 0.2-0.4) + 2.0 (2-8 m) and
  cumulative 20; each file sets its own cumulative. The real fillers of this family are 0.5-0.85 kg [V refs below].
- Charges (thrown or placed): about 10 x kg: dynamite (item mass 2) 20, Geballte Ladung 3 kg 30, satchel (2 kg ref) 20.
- Big charges and rockets (other part's fit): 0.80 x kg for 28-50 kg; author points 28 cm WK 49.9 kg -> 40 / 18,
  Ha-To 30 cm 50 kg -> 40 / 18 (owner fixed point), Sturmtiger 125 kg -> 50 / 18.9.
- Tolerance: 10 % or the mod's step of 0.1 on values near 1.0, whichever is larger (for hand grenades the step is the
  rule: a 1.3 where the trend gives 1.1 is off).
- Incendiaries and smoke: checked for no HE-sized blast only.

## 0. Goliath (Sd.Kfz. 303)

| item | value |
|---|---|
| unit | buy card `goliath_hero(ger)`, `vehicle1(sdkfz303)` in `set/multiplayer/units/ger/vehicles_42.set:111`, `_43:124`, `_44:151`, `_45:135` [V] |
| entity | `entity/-vehicle/tank_light/sdkfz303/sdkfz303.def` (mod copy): petrol FuelBag 12 l, maxspeed 18, weapon "weapon goliath" (vanilla `reactive/goliath.weapon`), box `{item "ammo goliath" 1}` [V] |
| variant | Sd.Kfz. 303 (petrol; the 302 was electric). The ammo carries `{mass 100}` = the 100 kg charge, so 303a/303b as Wikipedia gives them [V]; a 75 kg figure for the 303a seen in other literature was not checked [T] |
| mod explosion | `set/stuff/reactive/goliath.ammo:10` energy 30 (area 5-10), `:14` 15 (15-20), `:18` 1.5 (25-35), `:22` 0.1 (45). No macro. Vanilla had one layer of 150 (area 10-15) |
| reference | 1. mods: none with a figure (Project Realism `goliath.weapon` only). 2. GoH `gamelogic.pak set/stuff/explosive/goliath.100kg.ammo` `{mass 100}` and `goliath.60kg.ammo` `{mass 60}` (302) - no filler key, the name and mass state the charge. 3. Wikipedia "Goliath tracked mine": 302 60 kg, 303a/b 100 kg |
| mod rule | 0.80 x 100 = 80 (rocket line); between the author's points 50 kg -> 40 and 125 kg -> 50: 47 (linear) to 50 (cube root) |
| verdict | OFF: 30 is -36 % to -63 % below what the mod's own points give, and it is below the 50 kg rockets (40 / 18) on both the anti-tank (30 < 40) and anti-building (15 < 18) layers. Even a 60 kg 302 would rate 41-48. Nothing in BALANCE.md / CHANGES.md explains the cut from vanilla 150 |

## 1. OFF

| entry | file:line | mod value | reference (converted) | diff | reference source | what looks wrong |
|---|---|---|---|---|---|---|
| OTO Mod. 35 hand grenade | `grenade/01 grenade_ap/oto_mod35.grenade:16` | 1.3 (+0.5 layer) | 36 g TNT -> 0.93, floor 1.0 | +30 % or more | Valour GoH `ita.pak oto_mod35.grenade:2` 0.036 kg; Wikipedia "OTO Mod. 35" 36 g | an M24 copy (same energies and areas) for a grenade with a fifth of the M24 filler |
| Breda Mod. 35 hand grenade | `grenade/01 grenade_ap/breda35.grenade:16` | 1.3 | 63 g -> 1.0 | +30 % | no mod or GoH figure; Wikipedia "Breda Mod. 35" 63 g TNT | M24 copy; should sit with Type 97 / Type 99 (1.0) |
| Hungarian 36M | `grenade/01 grenade_ap/hungarian_36m.grenade:15` | 1.3 | 85 g -> 1.07 (1.1) | +0.2 (+21 %) | Valour GoH `hun.pak hungarian_36m.grenade:2` 0.085 kg | M24 copy. Valour gives 36M and 42M the same 0.085, possibly a template value [I] |
| Hungarian 42M | `grenade/01 grenade_ap/hungarian_42m.grenade:15` | 1.3 | 85 g -> 1.1 | +0.2 (+21 %) | Valour GoH `hun.pak hungarian_42m.grenade:2` 0.085 kg | same as 36M |
| Kasapanos 2 kg | `grenade/kasapanos_2kg.grenade:1` (from "grenade rpg40" -> `grenade_at.pattern:4`) | 5.0 | 2 kg -> 20 (charge family; satchel 2 kg = 20) | -75 % | Valour GoH `hun.pak kasapanos.grenade:2` 2.0 kg; the item name says 2 kg | a 2 kg bundle charge gets the RPG-40 (0.76 kg) values |
| Kasapanos 4 kg | `grenade/kasapanos_4kg.grenade:7` | 20 | 4 kg -> 40 | -50 % | item name (no reference states the 4 kg one); Valour AS2 `kasapanos_4kg.grenade:7` had 30 | below the 3 kg Geballte Ladung (30), equal to the 2 kg dynamite. The cut 30 -> 20 is not in BALANCE.md / CHANGES.md |
| No. 73 AT grenade | `grenade/02 grenade_at/n73at.grenade:1` (`grenade_at.pattern:4`), cumulative `:5` 51 | 5.0 + cumulative 51 | 1.6 kg -> 16 (charge family); in reality a blast grenade, no shaped charge | -69 % | Valour GoH `britain.pak uk-n73at.grenade:2` 1.6 kg; GoH `no73.grenade:3` 1.6 kg; Wikipedia "No. 73 grenade" 1.6 kg nitrogelatine, no liner | HE blast grenade treated as a shaped-charge grenade, with the small 0.2-0.4 m blast of the 0.6 kg class |
| Type 3 AT grenade, two files | vanilla `grenade/02 grenade_at/type3at.grenade:15` vs vanilla `type3at_a.grenade:1` (-> mod `grenade_at.pattern:4`) | 16 (area 1-1.5 +1 to 8-12, no cumulative) vs 5.0 (+ cumulative 20) | 0.69 kg and 0.853 kg -> both the thrown-AT class (5) | +220 % / ok | Valour GoH `jap.pak type3at.grenade:2` 0.69 kg, `type3at_a.grenade:2` 0.853 kg | two models of one grenade with a factor 3 apart; the one with less filler has the big blast and no shaped charge. Both carried (13 and 77 breeds) |
| Hafthohlladung | `grenade/02 grenade_at/hohlladung.grenade:4` | 4.0 | 1.5 kg; the 0.52-0.76 kg grenades get 5.0 | order | GoH `hafthohlladung.grenade:3` 1.5 kg; Project Realism same; Wikipedia 1.5 kg TNT | the biggest shaped charge of the family has the smallest blast [I] |
| Lunge mine | `bazooka/lunge_mine.weapon:5` fires `bazooka/boom.ammo:11` | 1 (area 8-8) | 3 kg -> 30 (as the 3 kg Ladung) | -97 % | Valour GoH `jap.pak lunge_mine.grenade:2` 3 kg TNT; Wikipedia "Lunge mine" 3.0 kg | a 3 kg charge gets the infantry-launcher energy 1 (plus `projectileDamageTable {15 150}`). Carried by `jap/jap_kamikaze`, `jap/ki_at_stick` |
| RG-42 x3 bundle vs Geballte Ladung | `grenade/02 grenade_at/rg42x3.grenade:9` and `m24x5.grenade:9` | 5.0 and 5.0 | 3 x 110 g = 0.33 kg vs 7 x 165 g = 1.155 kg | x3.5 filler, same value | Horten's `rg42.grenade:2` 0.110 kg; GoH `m24_geballteladung.grenade:4` 1.155 kg | same blast for 3.5 x the filler. Both are HE bundles, yet carry cumulative (15 / 40) [I] |
| AT mine (vanilla, not replaced) | vanilla `explosive/antitank.mine:11` | 6.1 (area 0.5-0.51) + 1 (3-6) | generic AT mine, 5.5 kg (Teller) or 2.8 kg (TM-35) -> 28-55 | order | GoH `explosive/antitank.pattern:10` 9 (no filler key); filler from general references, not a file | an AT mine with 3-5 kg TNT has less blast than a 2 kg dynamite bundle (20). Carried as "mine antitank" by 50 breeds. Vanilla value, the mod never touched it [I] |

## 2. Differs on purpose

None found. BALANCE.md and CHANGES.md say nothing about grenade, charge or Goliath blasts (they cover the Calliope and
Ha-To rockets only, BALANCE.md 0zd).

## 3. No reference found

| entry | file:line | mod value | what was found |
|---|---|---|---|
| Breda 42 AT grenade (`breda42at`) | `grenade/02 grenade_at/breda42at.grenade:1` (from "grenade rpg40") | 5.0, cumulative 25 | no mod, GoH or web figure; Valour AS2 has the same RPG-40 inheritance. Carried by `axm_ita_bersaglieri_smg`, `axm_ita_paratrooper_mgun` |
| OTO 42 incendiary (`oto42flam`) | `grenade/02 grenade_at/oto42flam.grenade:1` (from molotov) | fire only | no agent mass found; no blast, so fine for HE purposes |

## 4. Checked and fine

| entry | mod value | reference | step |
|---|---|---|---|
| F1 `01 grenade_ap/f1.grenade:14` | 1.1 (4.5-8) | 60 g TNT, defensive (GoH `f1.grenade:2`, Horten's) | 2 |
| M24 `m24.grenade:14` | 1.3 + 0.5 | 165 g (GoH `m24.grenade:2`; author 170 g) | 2 |
| M39 `m39.grenade:14` | 1.2 + 0.5 | 110 g (Horten's `m39_early.grenade:2`; author 112 g) | 1 |
| Mk2 `m61.grenade:14` (entity grenade_mk2) | 1.1 (4.3-7.8) | 52 g (GoH `mk2.grenade:2`) | 2 |
| Mills `mk1.grenade:14` | 1.1 (5-9) | 70 g (GoH `no36m.grenade:2`) | 2 |
| Type 97 `type97.grenade:14` | 1.0 | 65 g (Valour GoH `jap.pak type97.grenade:2`; MACE 60 g) | 1 |
| Type 99 `type99.grenade:14` | 1.0 | 58 g (Valour GoH; Wikipedia 58 g picric) | 1 |
| RPG-40 `rpg40.grenade` (pattern 5.0, cum 25) | 5.0 | 0.76 kg (GoH `rpg40.grenade:3`) | 2 |
| RPG-43 `rpg43.grenade` | 5.0, cum 75 | 0.61 kg (GoH `rpg43.grenade:3`) | 2 |
| PWM 1 `pwm1.grenade` | 5.0, cum 150 | 0.524 kg RDX/TNT (GoH `pwm_l.grenade:3`) | 2 |
| Type 99 magnetic mine `type99at.grenade` (blast lines 20-27 commented, so pattern 5.0) | 5.0 | 0.68 kg TNT/RDX (Wikipedia "Type 99 mine"); Valour GoH 2.0 kg is a satchel template | 3 |
| Geballte Ladung 3 kg `explosive/dynamite_ladung:19` | 30 | 3 kg (GoH `geballteladung_3kg` mass 3) - anchor of the 10/kg charge rule | 2 |
| Satchel `01 grenade_ap/satchel.grenade:16` (US and Soviet sappers, US airborne) | 20 | 2.0 kg (Valour GoH `usaf.pak us-satchel.grenade:2`; GoH `m32_satchel.grenade:4`) -> 20 | 1 |
| Dynamite `explosive/dynamite:19` | 20 | item mass 2 kg, no filler reference -> 20 on the charge rule [I] | - |
| AP mine (vanilla `explosive/antipersonnel.mine:11`) | 1.5 | about 0.2 kg TNT class (generic); above the 165 g M24 (1.3) | [I] |
| S-mine `explosive/s_mine.antipersonnel.mine:11` | 1.5 + 1.2 (3-6) | 0.18 kg TNT class; energy fine. Remark [I]: a bounding fragmentation mine gets a smaller area (3-6 m) than a hand grenade | [I] |
| Gewehrsprenggranate `ammo/k98_grenade.fg.ammo:9` | 1.0 (3-6) | author's 31 g PETN / 51 g TNT (`tings to do.txt:602`) | table |
| M17 rifle grenade `ammo/m1garand_grenade.fg.ammo:9` | 1.1 (4.3-7.8) | Mk2 body, 52-57 g (author 57 g) - same as the Mk2 | table |
| No. 36 on cup discharger `ammo/rifle_grenade.ammo:9` | 1.1 (5-9) | same as Mills ("same as nades") | table |
| HEAT rifle grenades `k98_grenade.ap/ap2/ap3.ammo:10`, `m1garand_grenade.ap.ammo:10`, `rifle_grenade_at.ammo:9` | 1.0 (2-5 m) | 50-246 g shaped charges (Project Realism `k98_grenade.heata.ammo:5` 0.130 kg; `usa_grenade.heat.ammo:3` 110 g pentolite; MACE `type2_grenade.heata.ammo:4` 0.050 kg) - not above a frag grenade's blast | 1 |
| M19 WP rifle grenade `m1garand_grenade.wp.ammo:14` | 0.5 (0.5-1) + fire | WP, burster only (MACE: 13.5 g tetryl) | 1 |
| Molotov `02 grenade_at/molotov_coctail.grenade` | fire r 4, no blast | no HE (GoH molotov `energy 0`) | 2 |
| M15 WP / No. 77 WP smoke `00 grenade_smoke/m15_smoke.grenade`, `n77_smoke.grenade` | fire r 6, no blast | no HE. Agent: M15 about 0.43 kg WP, No. 77 about 0.23 kg [I, general]; the mod gives both the same fire | - |
| Smoke grenades (`smoke`, `ccm34smoke`, `smoke_candle`, `smoke_paradrop_ammo*`) | no damage block | no HE | - |
| AZh-1 ampoule `ammo/bullet_azh1.ammo:11` | fire r 2, no blast | incendiary liquid, no HE | - |

## 5. Orphans (in the data, carried by no breed) [V by grep of set/breed, set/multiplayer]

- `grenade/02 grenade_at/kasapanos.grenade` (entity grenade_kasapanos, pattern 5.0; Valour GoH says 2.0 kg).
- vanilla `explosive/mine_antitank_jap` (energy 50 + 50, item mass 2) - only its entity is reused by `type99at`.
- vanilla `explosive/dynamite_clockwork` (energy 50) - no breed found.

## Corrections to the "other" note

- `type99at` is 5.0 (inherited pattern), not 30: the 30 block is commented out (`type99at.grenade:20-23`) [V].
- The Kasapanos oddity stands and is wider: the 2 kg one is 5.0, the 4 kg one 20, against Ladung 3 kg 30 and satchel 2 kg 20.

## References used

- Mods: Valour GoH 2537987794 (`hun.pak`, `ita.pak`, `jap.pak`, `britain.pak`, `usaf.pak`), MACE 2905667604, Horten's
  Frontline 3359417100, Project Realism 3659617668 (all `; Explosive filling` comments), Valour AS2 (loose, no figures).
- GoH base `resource/gamelogic.pak`: `set/stuff/grenade/*/*.grenade` (filling comments), `set/stuff/explosive/goliath.*.ammo`.
- Web (Wikipedia): "Goliath tracked mine", "Breda Mod. 35", "OTO Mod. 35", "Type 99 grenade", "Type 99 mine",
  "Lunge mine", "No. 73 grenade", "Hafthohlladung". "Kasapanos" and "Type 3 anti-tank grenade" pages do not exist.

## Not verified

- Nothing run in the game. The grenade trend line and the 10/kg charge rule are read off the author's points [I].
- Whether the thrown-AT family (flat 5.0) and the charge family (10/kg) are meant as two scales is not written anywhere.
- AT mine and S-mine fillers are general figures, not read in a file. 303a 75 kg vs 100 kg not settled.

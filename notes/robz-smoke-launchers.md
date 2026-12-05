# RobZ smoke launchers: scale, fit list, patterns (job launchers, 2026-12-05)

Owner 2026-12-05: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games
scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the
smoke launchers. Add bones as needed".

Research: C:/dev/as64/src/plan/reports/smoke/reports/WW2 vehicle smoke dischargers.md (+ research_notes). Survey of
the old launchers: E:/arsenal-tmp/wave23/smokesurvey. Generator and fit table: E:/arsenal-tmp/wave23/launchers
(fit.js, gen1.js, phase2_apply.js).

Status: BUILT and WIRED (phase 1 files + phase 2 apply, same day). All [T]: nothing run in game.

## 1. The launcher scale

```
real <= 30 m          game = real                      hand throw, 1 to 1 (mod smoke grenades 22-32 m)
30 < real <= 110 m    game = 30 + (real - 30) / 3       knee 1 at 30 m
real > 110 m          game = 56.7 + (real - 110) / 5    knee 2 at 110 m (the 2-inch thrower)
cap                   never above the light mortar of the same army (mod: crew light mortars 130, Type 89 110)
```

Why: short real ranges stay 1 to 1 like hand throws; longer ones are compressed, in order (longer real = longer game).
Checks on the same line: rifle grenade real 250 -> 84.7 (mod 95), 2-inch mortar real 460 -> 126.7 (mod 130), leGrW 36
real 520 -> 138.7 (mod 130): the line runs under the rifle grenade and meets the light mortar band, no jump.
Ballistics: vacuum, g 9.81 m/s2, 20 units = 1 m [I]; the thrown candle drag is not known [T].

```
device                                   real m            game m  speed m/s  elevation         height
rear drop (DE rack, HU, IT box, SU MDSh)  0 [H]             0       8          15 up, backwards  1.5 m
hand throw (reference)                   30                30      -          -                 -
4-inch discharger (GB)                   35 [E]            32      17.1       45                2.5 m
Nahverteidigungswaffe (DE)               40 [E]            33      17.6       50 [H]            2.5 m/2.25
Nebelwurfgeraet cups (DE)                45 [E] (30-60)    35      17.9       45 [H]            2.5 m
cups on side bones (DE)                  45 [E]            35      17.7       45.5 (bone)       3.3 m
cups on StuG front (DE)                  45 [E]            35      18         45                2.25 m
2-inch thrower / M3 mortar (GB, US)      110 [H] (18-110)  57      23.1       45 [E]            2.5 m
Type 99 candle mount (JP)                280 [H] (120-280) 91      29.5       45 [E]            2.5 m
```

Old launchers for comparison: ger_turret / ger_hull 20 m/s at 50 deg (about 40-42 m), usa_turret 16 m/s at 35 deg
(about 25-29 m), 3_sides 15 m/s (about 26 m). Not changed: gravity of any gun, blast scaling, the smoke cloud
(grenade.inc smoke_launcher_grenade: 1 s fuze after landing, 7.5 m then 15 m, about 90 s). Japanese candle: 4.4 s
flight + 1 s fuze = smoke 5.4 s after launch (real 4-5 s), so no new grenade entity was needed.

## 2. Patterns (resource/set/interaction_entity/robz_smoke_launchers.inc)

- robz_smoke_ger_rack: 5 shots, reload none, from body, backwards; real drop 0 m [H]; Sept 1938 to Apr 1942 factory
  fit (M-H). German NKAV rear rack: 5 candles dropped one at a time behind the hull
- robz_smoke_hun_rack: 5 shots, reload none, from body, backwards; real drop 0 m [H]; wall 20 x 40 x 80 m real; Turan
  I 1942 on (M); Turan II probable (L). Hungarian Turan rear bins: 5 candles dropped one at a time
- robz_smoke_ita_box: 4 shots, reload none, from body, backwards; real drop 0 m [I]; M15/42 and M42 hulls from 1943
  (M). Italian rear smoke box: candles dropped behind (count not sourced, 4 [E])
- robz_smoke_sov_mdsh: 2 shots, reload none, from body, 10 drops 5 s apart; real trail 0 m; real 9-11 min a canister,
  500-600 m of smoke for the pair [H]; T-34 Factory 183 holder from Jan 1944, not all tanks (H device, L-M spread).
  Soviet two MDSh canisters on the rear: each press lights one, a trail of 10 drops 5 s apart while the tank moves
- robz_smoke_ger_cups: 6 shots, reload none, from turret, fanned 10/25/40 deg; real 45 m [E] (no source; 30-60 m
  estimate); Oct 1942 to June/July 1943 (M). German Nebelwurfgeraet: 6 cups, 3 per turret side, fired one at a time,
  fanned forward and outward, no reload
- robz_smoke_ger_cups_sides: 6 shots, reload none, from side bones; real 45 m [E]; as ger_cups; Puma Sept 1943 to Sept
  1944 (L/M). German Nebelwurfgeraet on models with side launcher bones (smoke_launcher_left / _right): the corrected
  3_sides
- robz_smoke_ger_cups_hull: 6 shots, reload none, from body; real 45 m [E]; Feb to May 1943 (L/M). German
  Nebelwurfgeraet on the superstructure front (StuG III G): 6 cups from the body bone
- robz_smoke_ger_nvw: 10 shots, reload 4 s, from turret, -15/0/+15; real 40 m [E] (no source; tens of m); from Mar
  1944 (M). German Nahverteidigungswaffe: roof, 360 deg, loaded under armour; the corrected ger_turret
- robz_smoke_ger_nvw_hull: 10 shots, reload 4 s, from body, -15/0/+15; real 40 m [E]; from Mar 1944 (M). German
  Nahverteidigungswaffe on a casemate roof (body bone); the corrected ger_hull
- robz_smoke_gb_4inch: 2 shots, reload none, from turret, +-20 deg; real 35 m [E] (no source); Matilda II, A13 1940-42
  [I]; Daimler AC (L). British 4-inch dischargers: one per turret side, fixed forward-outward, reloaded only outside
- robz_smoke_gb_2inch: 30 shots, reload 4 s, from turret; real 110 m [H] (18-110 m); about 1940-45 (M/L). British
  2-inch bomb thrower: one tube, loaded under armour, aimed with the turret, 30 bombs (Churchill VII)
- robz_smoke_us_m3: 18 shots, reload 3 s, from turret; real 110 m [H]; late 1943 to early 1945 (M). US 2-inch mortar
  M3 (and British Shermans): roof, aimed with the turret, 18 rounds; the corrected usa_turret
- robz_smoke_us_m3_105: 12 shots, reload 3 s, from turret; real 110 m [H]; late 1943 to early 1945 (M). US 2-inch
  mortar M3 on the M4 105 mm: 12 rounds
- robz_smoke_us_m3_m24: 12 shots, reload 3 s, from turret; real 110 m [H]; 1944-45 (M). US 2-inch mortar M3 on the
  M24: rounds not found, 12 [E]
- robz_smoke_jp_candle: 2 shots, reload none, from turret, +-15 deg; real 280 m [H] (ground launch 120-280 m; tank
  mount angle unknown); field fit about 1940-45 (M Ha-Go, L-M Chi-Ha). Japanese unit-built mount of Type 99
  self-projecting candles on the turret sides: long throw, smoke 4-5 s after launch
- robz_smoke_none: no launcher and no auto smoke, for prop children of a fitted name that had no device

Corrected old patterns: 3_sides -> robz_smoke_ger_cups_sides (wrong "Smoke launched" on empty fixed); ger_turret ->
robz_smoke_ger_nvw; ger_hull -> robz_smoke_ger_nvw_hull; usa_turret -> robz_smoke_us_m3 (18 rounds, real 110 m). The
old four stay in vehicle.inc marked RETIRED, no caller.
Rules kept from the old defines: counter tags smoke1_launched .. smokeN_launched (never refilled), reload tag
smoke_reloading, messages "Smoke reloading..." and "Smoke grenades empty". New: the handler is overload (a vehicle
reached at two levels spends one charge), the message shows "(k of N)", and every define expands ("robz_asv"
last(smokeN_launched)) so auto smoke works on every pattern.
Soviet MDSh: the existing means can do a trail: each press lights one canister = 10 rear drops 5 s apart (stops if
destroyed), so a moving tank lays a line. Real burn 9-11 min a canister; the game cloud per drop is the standard 90 s
one [E].

## 3. Bones

No bone was added and no .mdl was changed. Every pattern fires from bones the fitted models already have: turret,
body, and smoke_launcher_left / _right (sdkfz234, sdkfz234_ger2, pz3_m, pz3_m_flamer, pz3_m_ss, pz6h). Checked against
the survey (every fitted turret pattern has a turret bone, every hull pattern a body bone). Rear drops use the body
bone with a backwards throw (lands about 6 m behind the body bone) instead of a rear bone. Dead cases fixed without
bones: pz3n / pz3n_42 now use the turret cups (no side bones needed); zrinyi1 / zrinyi2 lose the launcher (no turret,
and historically smoke only from the gun). A missing bone cannot be detected in script.

## 4. Fit list (carded vehicles, all armies, year variants)

Tags: [H] the report names this vehicle or type and date (report confidence in the reason), [I] inferred from the
report, [E] my estimate, [K] report silent, the mod had a launcher: kept, type changed. Everything else: none (report:
no device (M or L, absence of evidence) or not researched; the mod had none [I]).

- pz1b (PzKpfw I Ausf. B; ger ger_ss): ger_rack [H] Pz I on the NKAV photo list (M-H)
- pz1b_ger2 (PzKpfw I Ausf. B; ger2): ger_rack [H] Pz I on the NKAV photo list (M-H)
- pz2f (PzKpfw II Ausf. F; ger ger_ss): ger_rack [H] Pz II, NKAV 1938-42 (M-H)
- pz3e (PzKpfw III Ausf. E; ger ger_ss): ger_rack [H] Pz III E, NKAV cut-in E to early J (L per Ausf)
- pz3f (PzKpfw III Ausf. F; ger ger_ss): ger_rack [H] Pz III F, NKAV E to early J (L per Ausf)
- pz3 (PzKpfw III Ausf. J1; ger ger_ss): ger_rack [H] Pz III J1 (1941-42), NKAV to early J (L per Ausf)
- pz3_ger2 (PzKpfw III Ausf. J; ger2): ger_rack [H] Pz III J, NKAV to early J (L per Ausf)
- pz3j (PzKpfw III Ausf. J; ger ger_ss): ger_rack [H] Pz III J, NKAV to early J (L per Ausf)
- pz4d (PzKpfw IV Ausf. D; ger ger_ss): ger_rack [H] Pz IV D, NKAV B to early F (L per Ausf)
- pz4e (PzKpfw IV Ausf. F1; ger ger_ss): ger_rack [H] Pz IV F1 (mod name pz4e), NKAV B to early F (L per Ausf)
- pzkpfw38t_b (PzKpfw 38(t) Ausf. B; ger ger_ss): ger_rack [H] Pz 38(t) on the NKAV photo list (M-H)
- pz3_l (PzKpfw III Ausf. L; ger ger_ss): ger_cups [I] Pz III L built June-Dec 1942: late L got the cups (Oct 1942 on)
- pz3n (PzKpfw III Ausf. N; ger ger_ss): ger_cups [H] Pz III late (N from June 1942), cups Oct 1942-June 1943 (M); was
  3_sides with no side bones (dead), now turret bone
- pz3n_42 (PzKpfw III Ausf. N; ger ger_ss): ger_cups [H] as pz3n; was 3_sides with no side bones (dead), now turret
  bone
- pz3n_ss (PzKpfw III Ausf. N; ger_ss): ger_cups [H] as pz3n (had none)
- pz3_m (PzKpfw III Ausf. M; ger ger_ss): ger_cups_sides [H] Pz III M (Oct 1942 on), cups (M); model has the side
  bones
- pz3_m_flamer (Flammpanzer III; ger ger_ss): ger_cups_sides [H] Flammpanzer III on the M hull (1943), cups (M); side
  bones
- pz3_m_ss (PzKpfw III Ausf. M; ger_ss): ger_cups_sides [H] as pz3_m; model had launcher bones but no launcher
- pz4g (PzKpfw IV Ausf. G; ger ger_ss): ger_cups [H] Pz IV G, cups Oct 1942-June 1943 (M)
- pz4g_42 (PzKpfw IV Ausf. G; ger ger_ss): ger_cups [H] Pz IV G 1942, late 1942 G got cups (M)
- pz2l (PzKpfw II Ausf. L Luchs; ger ger2 ger_ss): ger_cups [H] Pz II Luchs on the cups list (M)
- pz6e (PzKpfw VI Tiger Ausf. E; ger ger_ss): ger_cups [H] Tiger I, cups to July 1943 (M); was ger_turret (10 shots,
  reload)
- pz6e_ger2 (PzKpfw VI Tiger Ausf. E [Veteran]; ger2): ger_cups [H] as pz6e
- pz6e_ace (PzKpfw VI Tiger Ausf. E Tiger Ace; axis_minor ger_ss): ger_cups [H] as pz6e
- veteran_tiger (PzKpfw VI Tiger Ausf. E [Veteran]; ger ger_ss): ger_cups [H] as pz6e
- pz6h (PzKpfw VI Tiger Ausf. H; ger ger_ss): ger_cups_sides [H] Tiger I (H1) cups to July 1943 (M); side bones
- pz5d (PzKpfw V Panther Ausf. D; ger ger_ss): ger_cups [H] Panther D cups early/mid production (L); model had cup
  meshes but no launcher
- sdkfz234 (SdKfz 234/2 Puma; ger ger_ss): ger_cups_sides [H] Sd.Kfz. 234/2 Puma 3 per turret side, Sept 1943-Sept
  1944 (L/M); side bones
- sdkfz234_ger2 (SdKfz 234 Puma; ger2): ger_cups_sides [H] as sdkfz234; was a doubled block (two charges a press)
- stug3g (StuG III Ausf. G; ger ger_ss): ger_cups_hull [H] StuG III G 2 x 3 on the superstructure front, Feb-May 1943
  (L/M); was ger_hull 10 shots
- stug3g_vet (StuG III Ausf. G [Veteran]; ger2 ger_ss): ger_cups_hull [H] as stug3g
- stug3g_ace (StuG III Ausf. G [Ace]; ger2): ger_cups_hull [H] as stug3g
- stuh42 (StuH 42; ger ger_ss): ger_cups_hull [I] StuH 42 from Mar 1943 on the StuG G superstructure: same window; was
  ger_hull
- stuh42_vet (StuH 42 [Veteran]; ger2): ger_cups_hull [I] as stuh42
- pz5g (PzKpfw V Panther Ausf. G; ger ger_ss): ger_nvw [H] Panther (first, Mar 1944) NVW (M); was ger_turret
- pz5g_veteran (PzKpfw V Panther Ausf. G [Veteran]; ger): ger_nvw [H] as pz5g
- pz5g_ace (PzKpfw V Panther Ausf. G [Ace]; ger_ss): ger_nvw [H] as pz5g
- pz5g_ger2 (PzKpfw V Panther Ausf. G [Veteran]; ger2): ger_nvw [H] as pz5g
- panther5g_hungarian (PzKpfw V Panther Ausf. G; axis_minor): ger_nvw [H] as pz5g (German-built)
- pz5a (PzKpfw V Panther Ausf. A; ger ger_ss): ger_nvw [H] Panther A from Mar 1944 NVW (M); Panther A never had cups
  (cups: D only); was 3_sides. Model keeps its cup meshes
- pz6bh (PzKpfw VI Tiger Ausf. B Henschel Turret; ger ger_ss): ger_nvw [H] Tiger II NVW (M); was ger_turret
- pz6bh_ace (PzKpfw VI Tiger Ausf. B Henschel Turret [Ace]; ger): ger_nvw [H] as pz6bh
- pz6bh_vet (PzKpfw VI Tiger Ausf. B Henschel Turret [Veteran]; ger_ss): ger_nvw [H] as pz6bh
- pz6bh_ss (PzKpfw VI Tiger Ausf. B Henschel Turret; ger_ss): ger_nvw [H] as pz6bh
- pz6bh_ger2 (PzKpfw VI Tiger Ausf. B Tiger II Production Turret [Veteran]; ger2): ger_nvw [H] as pz6bh
- sdkfz182b (PzKpfw VI Tiger Ausf. B Porsche Turret; ger ger2): ger_nvw [H] Tiger II (Porsche turret) NVW (M); had
  none
- pz6e_hungarian (PzKpfw VI Ausf. E; axis_minor): ger_nvw [I] Tigers reached Hungary in 1944: late Tiger I NVW (M);
  was ger_turret
- pz4j (PzKpfw IV Ausf. J; ger ger_ss): ger_nvw [H] Pz IV late (J) NVW (M); was ger_turret
- pz4j_vet (PzKpfw IV Ausf. J [Veteran]; ger2 ger_ss): ger_nvw [H] as pz4j
- jagdpanther (Jagdpanzer V Jagdpanther; ger ger_ss): ger_nvw_hull [H] Jagdpanther NVW (M); was ger_hull
- jagdpanther_ss (Jagdpanzer V Jagdpanther; ger_ss): ger_nvw_hull [H] as jagdpanther
- jagdpanther_vet (Jagdpanzer V Jagdpanther [Veteran]; ger2 ger_ss): ger_nvw_hull [H] as jagdpanther
- sturmtiger (380mm Sturmtiger rocket; ger): ger_nvw_hull [H] Sturmtiger NVW (M); was ger_hull
- jagdtiger (Panzerjager Tiger Ausf. B Jagdtiger; ger): ger_nvw_hull [K] report silent; mod had ger_hull: roof NVW of
  the Tiger II family [I]
- jagdtiger_ger2 (Panzerjager Tiger Ausf. B Jagdtiger [Veteran]; ger2): ger_nvw_hull [K] as jagdtiger
- jagdpanzer_iv (Jagdpanzer IV L/70; ger ger_ss): ger_nvw_hull [K] report silent; mod had ger_hull; built 1944 (NVW
  era) [I]
- jagdpanzer_iv_ss (Jagdpanzer IV L/70; ger_ss): ger_nvw_hull [K] as jagdpanzer_iv
- jagdpanzer_iv_vet (Jagdpanzer IV L/70 [Veteran]; ger_ss): ger_nvw_hull [K] as jagdpanzer_iv
- jagdpanzer_iv_l48 (Jagdpanzer IV L/48; ger ger_ss): ger_nvw_hull [K] as jagdpanzer_iv
- jagdpanzer_iv_l48_ss (Jagdpanzer IV L/48; ger_ss): ger_nvw_hull [K] as jagdpanzer_iv
- stug4g (StuG IV Ausf. G; ger ger_ss): ger_nvw_hull [K] report silent; mod had ger_hull; StuG IV from Dec 1943 (NVW
  era) [I]
- stug4g_vet (no name; (no card)): ger_nvw_hull [K] as stug4g (no card)
- brummbar (Sturmpanzer IV Stupa (Late); ger2): ger_nvw_hull [K] report silent; mod had ger_hull; late Brummbar 1944
  (NVW era) [I]
- turan1 (Turan I; axis_minor): hun_rack [H] Turan I 5 candles in rear bins (M); was ger_turret
- turan2 (Turan II; axis_minor): hun_rack [H] Turan II same bins, probable (L); was ger_turret
- turan3 (Turan III; axis_minor): hun_rack [K] report silent; mod had ger_turret; Turan hull bins [I]
- turan3_vet (Turan III [Veteran]; axis_minor): hun_rack [K] as turan3
- m15_contraereo (Semovente M15/42 Contraereo; axis_minor): ita_box [I] Semovente M15/42 Contraereo on the M15/42 hull
  (1943 on): rear box (M for M15/42, L for this variant)
- t34_3 (T-34-85 1944; rus): sov_mdsh [H] T-34-85 1944: Factory 183 MDSh holder from Jan 1944 (H device), by no means
  all (L-M)
- t34_3_guard (T-34-85 [Veteran]; rus_guard): sov_mdsh [H] as t34_3
- t34_3_elite (T-34-85 [Elite]; rus_guard): sov_mdsh [H] as t34_3
- mk2a (Matilda Mk.IIA; eng): gb_4inch [H] Matilda II twin 4-inch (M)
- matildamk1 (Matilda Mk.I; eng): gb_4inch [I] Matilda I: report silent; the model has a smoke_dispenser bone; Matilda
  pattern
- mk2daimler (Daimler AC Mk.I; eng): gb_4inch [H] Daimler armoured car 4-inch throwers (L)
- mk2daimler_43 (Daimler AC Mk.I; eng): gb_4inch [H] as mk2daimler
- mk2daimler_lj (Daimler AC Mk.II Littlejohn; eng): gb_4inch [H] as mk2daimler
- mk3 (Valentine Mk.III; eng): gb_2inch [H] Valentine 2-inch through the mantlet (L, conflict with 4-inch)
- mk3_43 (Valentine Mk.III; eng): gb_2inch [H] as mk3
- crusaderi (Crusader Mk.I; eng): gb_2inch [H] Crusader I 2-inch (L)
- crusaderics (Crusader Mk.I CS; eng): gb_2inch [H] Crusader I CS (II CS 29 bombs) (L)
- crusaderii (Crusader Mk.II; eng): gb_2inch [H] Crusader II 2-inch (L)
- mk4 (Churchill Mk.IV; eng): gb_2inch [H] Churchill IV 2-inch through the roof (M)
- mk4_42 (Churchill Mk.IV; eng): gb_2inch [H] as mk4
- churchill_mk_vii (Churchill Mk.VII; eng): gb_2inch [H] Churchill VII, 30 bombs (M)
- churchill_mk_ix (Churchill Mk.IX; eng): gb_2inch [I] Churchill turret family (M)
- churchill_mk_v_cs (Churchill Mk.VIII CS; eng): gb_2inch [I] Churchill VIII CS, Churchill turret family (M)
- churchill_crocodile (Churchill Crocodile; eng): gb_2inch [I] on the Churchill VII
- cromwell_mk_iv (Cruiser Mk.VIII Cromwell IV; eng): gb_2inch [H] Cromwell 2-inch roof (L)
- cromwell_mk_vi (Cruiser Mk.VIII Cromwell VI CS; eng): gb_2inch [H] as cromwell_mk_iv
- cromwell_mk_vii (Cruiser Mk.VIII Cromwell VII; eng): gb_2inch [H] as cromwell_mk_iv
- cromwell_mk_viii (Cruiser Mk.VIII Cromwell VIII CS; eng): gb_2inch [H] as cromwell_mk_iv
- cometa34 (Comet I (A34); eng): gb_2inch [H] Comet 2-inch roof (L)
- cometa34_elite_gun (Comet I (A34) [Elite Gunner]; eng): gb_2inch [H] as cometa34
- m4a3_75 (M4A3 Sherman; usa): us_m3 [H] late 75 mm turrets, 18 rounds, late 1943 to early 1945 (M); was usa_turret 12
- m4a3e8 (M4A3E8(76)W Sherman; usa): us_m3 [H] 76 mm T23 turret, 18 rounds (M)
- m4a3e8_fury (M4A3E8(76)W Sherman Fury; usa): us_m3 [H] as m4a3e8
- m4a3e2_jumbo_76 (M4A3E2(76)W Jumbo; usa): us_m3 [H] 76 mm T23 turret (M)
- m4a3e2_jumbo_76_vet (M4A3E2(76)W Jumbo [Veteran]; usa): us_m3 [H] as m4a3e2_jumbo_76
- m4a3e2_jumbo (M4A3E2 Jumbo; usa): us_m3 [K] report silent (Jumbo 75 mm turret); mod had usa_turret
- m4a3_zippo (M4A3R2 Crocodile; usa): us_m3 [K] report silent; mod had usa_turret; 75 mm turret
- m4a3_105 (M4A3(105) Sherman; usa): us_m3_105 [H] M4 105 mm, 12 rounds (M)
- m24 (M24 grenade; usa): us_m3_m24 [H] M24 roof mortar right front (M); rounds not found, 12 [E]
- m4a2_76w (M4A2(76)W Sherman Emcha; rus_guard): us_m3 [K] report silent (Lend-Lease 76 mm turret); mod had usa_turret
  twice (doubled block)
- m4a4 (Sherman V; eng): us_m3 [H] Sherman in British service: 2-inch roof on later turrets (M/L); 18 rounds [I]
- m4a4_tulip (Sherman V Tulip; eng): us_m3 [H] as m4a4; was a doubled block
- m4a4_firefly (Sherman VC Firefly; eng): us_m3 [H] as m4a4
- m4a4_firefly_elite_gun (Sherman VC Firefly [Elite Gunner]; eng): us_m3 [H] as m4a4
- m4a4_firefly_tulip (Sherman VC Firefly Tulip [Veteran]; eng): us_m3 [H] as m4a4
- m4a4_firefly_vet (no name; (no card)): us_m3 [H] as m4a4 (no card)
- m4a1_76w_eng (Sherman IIA; eng): us_m3 [H] 76 mm T23 turret (M)
- m4a1_76w (no name; (no card)): us_m3 [H] 76 mm T23 turret (M) (no card)
- ha-go (Ha-Go; jap): jp_candle [H] Type 95 Ha-Go turret-side mounts of 1, 2 or 4 candles, field fit (M); 2 [E]
- chi-ha57 (Chi-Ha; jap): jp_candle [H] Type 97 Chi-Ha mounts beside the cupola, field fit (L-M)
- chi-ha47 (Chi-Ha Kai; jap): jp_candle [H] Shinhoto Chi-Ha, Type 97 mounts (L-M)
- chi-ha120 (SNLF Chi-Ha (120); jap): jp_candle [H] SNLF Chi-Ha 120, Type 97 mounts (L-M)
- zrinyi1 (Zrinyi I 44M; axis_minor): none, REMOVED [H] Zrinyi made smoke only with its gun (6 smoke rounds) (M); was
  ger_turret with no turret bone (dead)
- zrinyi2 (Zrinyi II 43M; axis_minor): none, REMOVED [H] as zrinyi1
- m26_pershing (M26 Pershing; usa): none, REMOVED [H] M26 Pershing had none (M, one weak source); was usa_turret
- m26_pershing_vet (M26 Pershing [Veteran]; usa): none, REMOVED [H] as m26_pershing
- m26e4 (M26E4 Super Pershing; usa): none, REMOVED [H] as m26_pershing
- t34_3_ger2, t34_3_43, t34_3_fin (captured / 1943 T-34-85): robz_smoke_none [I] the t34_3 block also matches them

Counts (carded vehicles; a vehicle on several army cards counts in each army):

| army | carded | with launcher before | after | by pattern |
|---|---|---|---|---|
| ger | 94 | 22 | 37 | ger_cups_sides 4, ger_nvw_hull 6, ger_nvw 7, ger_cups 9, ger_rack 9, ger_cups_hull 2 |
| ger_ss | 99 | 29 | 45 | ger_cups_sides 5, ger_nvw 8, ger_cups 11, ger_rack 9, ger_nvw_hull 9, ger_cups_hull 3 |
| ger2 | 42 | 11 | 15 | ger_cups_sides 1, ger_nvw_hull 3, ger_nvw 4, ger_cups 2, ger_rack 2, ger_cups_hull 3 |
| axis_minor | 38 | 9 | 8 | ger_nvw 2, ger_cups 1, ita_box 1, hun_rack 4 |
| usa | 50 | 12 | 9 | us_m3_m24 1, us_m3 7, us_m3_105 1 |
| eng | 67 | 6 | 28 | gb_4inch 5, gb_2inch 17, us_m3 6 |
| rus | 55 | 0 | 1 | sov_mdsh 1 |
| rus_guard | 38 | 1 | 3 | us_m3 1, sov_mdsh 2 |
| jap | 29 | 0 | 4 | jp_candle 4 |

Vehicles with no launcher, by army (cars, trucks, half-tracks included):

- ger: sdkfz222 sdkfz223 sdkfz251_1 sdkfz4 steyr_rso blitz3_6eng blitz3_6 blitz3_6art blitz3_6inf kubel_mgun r12
elefant marder_3h pz1 sdkfz303 wespe hetzer hummel nashorn ostwind pz4h welberwind np_sdkfz231 np_sdkfz234_1
np_sdkfz234_3 np_sdkfz234_4 np_sdkfz250_1 np_sdkfz250_10 np_sdkfz250_7 np_sdkfz250_9 np_sdkfz251_1 np_sdkfz251_10
np_sdkfz251_1w np_sdkfz251_1_late np_sdkfz251_17 np_sdkfz251_9 np_sdkfz8_flak sdkfz251_1_late kubel_mgun_34 r12_34
np_sdkfz251_1 np_sdkfz251_10 np_sdkfz251_1w np_sdkfz251_1_late_single np_sdkfz8 np_sdkfz8_single schwimmwagen grille
marder_3m brummbar_early flammpz38 kblitz pz4f sig33b stug3e stug3f stug3f_8
- ger_ss: sdkfz222 sdkfz223 sdkfz251_1 sdkfz4 blitz3_6eng blitz3_6 blitz3_6art kubel_mgun r12 marder_3h pz1 wespe
hetzer hummel nashorn pz4h np_sdkfz231 np_sdkfz234_1 np_sdkfz234_3 np_sdkfz250_1 np_sdkfz250_10 np_sdkfz250_7
np_sdkfz250_9 np_sdkfz251_1 np_sdkfz251_10 np_sdkfz251_16 np_sdkfz251_1w np_sdkfz251_1_late np_sdkfz251_17
np_sdkfz251_9 np_sdkfz8_flak sdkfz251_1_late sdkfz251_1_late_ss zgkw303f kubel_mgun_34 r12_34 np_sdkfz251_1
np_sdkfz251_10 np_sdkfz251_16 np_sdkfz251_1w np_sdkfz8 np_sdkfz8_single schwimmwagen marder_3m marder_3m_ss
brummbar_early flammpz38 hetzer_ss nashorn_ss pz4f pz4h_vet stug3e stug3f stug3f_8
- ger2: sdkfz234_1 sdkfz234_3 sdkfz234_4 sdkfz250_11 sdkfz250_1 sdkfz251_1_stuka sdkfz7_2 sdkfz8 blitz3_6eng_ger2
blitz3_6art_ger2 blitz3_6_ger2 kfz15_gun r12_ger2 elefant_ger2 pz1_ger2 wespe_ger2 hetzer_ger2 nashorn_ger2
ostwind_ger2 sdkfz138_1 t34_3_ger2 sdkfz250_1_single sdkfz251_1_late np_sdkfz8 pzkpfw756 pzkpfw38t_aufk t34_2_ger
- axis_minor: t20 ab41 csaba39m csaba40m lancia1zm panhard_rom 3ro as423 botond fiat35 fiat626_art fiat626_inf
fiataa35 guzzi-sa500 k50_tractor bt42 l35lf nimrod tacam_r2 tacam_t60 toldi1 toldi2 m1139 m149 m149_vet m7518 m9053
m9053_vet zrinyi1 zrinyi2
- usa: m16 m20 m3_usa m8grayhound gmc gmc_art gmc_inf gmc_eng m26e4 m26_pershing lvt4 m18 m5a1 m8 grant_m3
m10wolverine m12gmc m36 m4a3c m4a3m m7 m2halftrack m4halftrack np_m15a1 np_t15 np_t19 np_t48 m3_usa_single np_willys50
np_willysat np_willysmb np_willysmb_50 m26_pershing_vet m3stuart_early m10wolverine_42 m12gmc_vet m36_vet m4sherman
m4a1 m4a3m_eng_single m36b1
- eng: m3_eng universal_carrier bedford bedford_art bedford_inf bedford_eng dodgewc55 dodge willysmb_eng centurion
churchill_avre mk7 achilles archer bishop crusaderaa1 crusaderaa2 m4a3m m4a3m_eng m7_eng mk6 gun_carrier_3_inch humber
m3_eng_single staghound staghound_e1 staghound_mk3 wasp churchill_kangaroo m3stuart_eng m5a1_eng mk7_43
achilles_elite_gun challenger_a30 m10wolverine_eng m3grant m4a1_eng m4a3m_eng_single mk6_42
- rus: ba11 ba64 m3 bm13 gaz67b gaz67 m72 zis5eng zis5 zis5art is1 is2 isu122 isu152 kv1 kv2 kv85 bm_8_24 bt7a su76
t26 t60 t70 zis_30 zsu37 su100 su122 su85 t34m t34_0 t34_1 t34_2 m3_rus m3_rus_single m3a1scout bm8-48 gazaaa4m
np_bm31 is122 is2_44 isu122_44 kv1_42 kv1s kv1s_42 kv1_41 kv8_41 su152 bt5 bt7_37_1 grant_m3r t34m_single ot34_2
t34_41 t34_42
- rus_guard: ba64 bm13 gaz67b gaz67 m72 zis5eng zis5 zis5art bm_8_24 t60 su122 t34m m3_rus m3_rus_single m3a1scout
universal_carrier_ptrs bm8-48 np_bm31 is1_guard is2_elite is2_elite_44 is2_guard is2_guard_44 isu122_guard
isu122_guard_44 isu152_guard kv1s_guard kv85_guard su76_guard t70_guard m4a2 su100_guard su85_guard t34m_single
t34_2_guard
- jap: ha-to ho-ha3mgun type93scout isuzutx40 isuzutx40art isuzutx40_aa isuzutx40_eng isuzutx40_mort type97 chi-ri
ho-ri_1 ho-ni1 ho-ni2 ho-ni_3 ho-ro ke-nu ss-d chi-he chi-nu chi-to ho-i ho-ha3mgun_single chi-ri_2 ss-ki ss-ki_single

## 5. Wiring (phase 2, done 2026-12-05)

- entity.set: (include "robz_smoke_launchers.inc") right after vehicle.inc (it expands robz_asv; before tank.inc).
- tank.inc (42), new/tank_sounds.inc (13), new/tank_sounds_year.inc (4): all 59 old launcher calls commented out with
a dated comment. This ends the doubled blocks (sdkfz234_ger2, m4a4_tulip, m4a2_76w: two charges a press) and the dead
np_sdkfz234 blocks.
- vehicle.inc: a RETIRED comment above each of the 4 old defines (kept for other mods).
- The fit blocks {"<def name>" ("robz_smoke_<pattern>")} at the end of robz_smoke_launchers.inc are now the only place
that gives a vehicle a launcher. A block matches the def by its name and every def whose props carry that name; base
names come first, prop children after them (higher level).

## 6. Game checks [T]

- Load a skirmish: game.log has no error for robz_smoke_launchers.inc or robz_smoke_launch_*.def.
- Pz III J (rear rack): 5 presses drop 5 candles behind the hull, 6th says empty; the candle lands behind the rear
plate, not on the deck.
- Pz IV G (cups): 6 presses throw right/left alternately, fanned, about 35 m; Puma and Pz III M: from the side bones.
- Panther G (NVW): 10 shots, 4 s reload message, about 33 m in the turret direction; Jagdpanther: from the hull.
- Churchill VII (2-inch): about 57 m forward with the turret; 30 shots. Sherman M4A3: 18; M4A3(105): 12.
- Ha-Go (Type 99): 2 candles about 91 m out, smoke about 5 s after launch; check they do not hit the sky or a tree
line.
- T-34-85 1944 (MDSh): a press while driving leaves a line of 10 clouds over 45 s; second press the same; third says
empty.
- Matilda II (4-inch): 2 shots, about 32 m, one per side.
- Auto smoke: hit a fitted vehicle with a shell: one charge spent, the counter goes on; ON/OFF button works on the new
types.
- Doubled blocks gone: sdkfz234_ger2, m4a4_tulip, m4a2_76w spend one charge a press.
- Zrinyi I/II, M26: the button says "No smoke launcher". T-34-85 captured (t34_3_ger2): no launcher, no auto smoke.
- Measure the real game range of one throw of each speed (the scale assumes g 9.81 and no drag).

## 7. Open questions (my pick in brackets)

- Japanese candle range: the ground launch 280 m max or a shorter tank-mount figure? [280 real -> 91 game; the owner
asked for long range]
- Japanese mounts: 1, 2 or 4 candles? [2 on every fitted Japanese tank]
- Rear emitters (British No 8 box on Churchill/Comet) and a second launcher per vehicle: one button only now [left
out]
- Cup dischargers fired one per press or all at once? [one per press, as the real six push-buttons]
- Panther A model shows cup meshes but gets the NVW (A never had cups) [NVW; the meshes stay]
- Turan III and the Jagdpanzer IV / StuG IV / Brummbar / Jagdtiger: report silent, mod had launchers [kept, closest
real type]


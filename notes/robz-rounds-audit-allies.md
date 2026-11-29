# RobZ Realism - Allied rounds audit (missing and wrong rounds, 1944-45 service)

Date     : 2026-11-29
Mod      : RobZ Realism 1.31.0 (resource/set/stuff/shell, entity/-vehicle defs, set/multiplayer/units)
Scope    : Allied guns, mortars and launchers: USSR (rus, rus_guard), USA (usa), Britain and
           Commonwealth (eng), lend-lease guns in Soviet service. French and Polish guns sit on
           the axis_minor side and are left to the Axis audit.
Status   : read-only audit. No game data or tool code changed. Nothing run in game.

## Method

- A gun loads every ammo whose file-name tags hold ALL words of the gun's `{filling "..."}`
  (humans/inventory:18, eStuff.cpp:250-264, reload by filling tags eActorWeaponry.cpp:82) [V].
- A vehicle `{weapon "X" filling "..." 1}` only sets the starting round; the loadout is the
  inventory `{item "ammo ..." N}` lines [V]. Lines starting with ";" are commented out [V].
- Unit sides and years come from set/multiplayer/units/*/vehicles_YY.set `tags(41 42 ...)` [V].
- 203 Allied units joined: sides | years | guns | carried rounds (scratch:
  E:\arsenal-tmp\rounds\allies\allied-units.tsv).
- Each loadout compared with the rounds issued and used in 1944-45.
- Reference order: other AS2 mods, then base Gates of Hell, then the web. A mod carrying a
  round is not proof of service.

"Saw service" = issued to troops and used in combat in the stated year. A round that came
later than a year set is reported as "not available before X", not as "never served".

Tags: [V] read in a file or a cited source, [I] inferred.

## Counts

| Section                     | Rows |
|-----------------------------|------|
| 1 MISSING                   |    6 |
| 2 WRONG (never served/type) |    1 |
| 2 WRONG (too early for set) |    4 |
| 3 Doubtful / owner's call   |   20 |
| 4 Checked and fine          |  ~30 groups |

## 1. MISSING

| Weapon                      | Round, model                     | Service and use                                          | Reference                                   | Units (def:line of ammo block)                                   |
|-----------------------------|----------------------------------|----------------------------------------------------------|---------------------------------------------|------------------------------------------------------------------|
| 75 mm M3 / QF 75 mm         | M61 APC(BC), bullet75.us.eng.apcbc (file exists, used by m4a4) | M61 replaced M72 AP as standard AP; QF 75 fired US ammo; 1943-45 [V web] | GoH Churchill VII, Croc, Staghound III, Shermans carry M61 apcbc [V]; Wikipedia 75mm M2/M3/M6 [V] | cromwell_mk_iv.def:162, churchill_mk_vii.def:6, churchill_crocodile.def:173, staghound_mk3.def:49, m4a1_eng.def:74, m4a2.def:66 (rus_guard 43-45). All carry only M72 AP + HE [V] |
| 76 mm M1                    | M62 APC (APCBC-HE)               | M62A1 standard AP, M79 only substitute standard; 1944-45 [V web] | Wikipedia 76mm M1 [V]; GoH M18 apcbche [V]  | m4a1_76w_eng.def:63 (eng 44-45), m4a2_76w.def:66 (rus_guard 44-45): M79 AP + HE only [V]. m4a1_76w has M62/HVAP commented out (:64, :66) [V] |
| 37 mm M5/M6 (tank), M3 (AT) | M2 canister                      | Issued and used, Pacific and Marines heavily, 1942-45 [V web] | forgottenweapons, warfarehistorynetwork, Wikipedia M2 light tank [V]; GoH has no canister [V] | M5A1, M3 Stuart, M8, Staghound, 37mm M3 gun, Dodge. gun 37mm_m3 has a {parameters "canister"} block, but bullet37.canister.ammo is a bare {bullet} with no damage and no "us" tag, so no US gun can load it [V] |
| 95 mm tank howitzer (QF 95) | smoke                            | CS role mainly smoke; stowage mostly smoke [I forum post quoting Bovington] | GoH churchill_mk5 bulleteng_95 sm [V]; Valour AS2 bullet95_eng.wp [V] | Cromwell VI/VIII :159, Churchill V CS :5 - HE + HEAT only [V] |
| 75 mm (Allied, general)     | M61 on m4sherman / m4a1 (usa)    | as row 1                                                 | as row 1                                    | m4sherman, m4a1 - 1942 set only, so see doubtful list            |
| 2-pdr                       | HE Mk II / Littlejohn APCNR      | HE from late 1942; Littlejohn (Mk X-B) late war [V web]  | Wikipedia QF 2-pdr [V]; GoH late Daimler/Tetrarch/Mk VIII HE + APCBC [V]; Valour AS2 bullet40_eng.fg/apcr [V] | mk2daimler.def:116-117, mk7.def:106-107, mk3.def:142-143, mk2a.def:162-163: HE/APCR commented out by the author [V]. base bullet40.fg and bullet40.apcr lack the "eng" tag, so filling "bullet40 eng" can not load them anyway [V]. Owner's call on whether to restore |

## 2. WRONG

| Weapon                  | Round in mod, file:line                              | What is wrong                                                        | Reference                                              |
|-------------------------|------------------------------------------------------|----------------------------------------------------------------------|--------------------------------------------------------|
| 155 mm howitzer M1 (M114) | bullet155.us.aphe, m114.def:40, m114_vet.def:40    | AP M112 (mass 45) is the 155 mm GUN M1 (Long Tom) shell; the howitzer had no AP round [V] | Wikipedia M114 ammo table lists no AP [V]; GoH 155mm_m1 he/wp/sm only [V] |
| ZiS-3 76 mm (1942 set)  | BP-350M HEAT, zis3_42.def:42                         | Not available before May 1943 [V web]                                 | Wikipedia ZiS-3 [V]                                    |
| KV-1 / KV-1S 76 mm      | BR-350P APCR, kv1.def:138 (years 42-45), kv1s.def:68 (42-43) | Not available before April 1943; wrong for 42 sets [V web]     | Wikipedia ZiS-3 / F-34 ammo [V]                        |
| D-25T / A-19 122 mm     | BR-471B (122 aphebc), is2.def:133, is2_guard :133, is2_elite :133, isu122 :120, isu122_guard :120 | "from early 1945"; wrong for 44 sets, fine for 45 [V web] | Wikipedia D-25T [V]; GoH also puts it on is2_44 [V] (so GoH shares the error) |
| M-30 122 mm             | BP-460A HEAT, m30_1938.def:51 (years 41-45)          | Introduced 1943; wrong for 41-42 sets [V web]                          | Wikipedia M-30 [V]                                     |

## 3. Doubtful / owner's call

- 75 M61 on m4sherman / m4a1 (usa, 1942 set only): M61 early service date not confirmed.
- 2-pdr HE and Littlejohn: author commented them out on purpose; restore for 43-45 sets? (row 6 above).
- Matilda / Valentine / Daimler / Tetrarch in 43-45 sets carry AP only, no APCBC [V]; APCBC 2-pdr existed [I].
- 37 mm M51 APC is the main US 37 mm AP round; mod has only "ap"; GoH gives M5A1/M8/Staghound apcbc [V].
- Crusader CS (crusaderics, 41-42) :105, 3-inch howitzer HE only, no smoke. Pre-1944, low priority.
- 203 mm B-4 G-620 concrete-piercing absent (HE only); GoH also HE only [V]. bullet203.ammo is "pattern ap" with "fg" tag [V].
- 45 mm and 57 mm canister (Shch-271 etc.): Wikipedia table entry has "citation needed" - not confirmed.
- Soviet 76 mm shrapnel and smoke absent; Valour AS2 has sr [V]. Service use 44-45 not confirmed.
- BR-412B on su100 and bs3: late 1944 at best; source is a forum post only - not confirmed.
- BR-540 152 mm "aphebc" pattern on isu152 :121 and su152: wartime BR-540 was sharp-nosed [I]; GoH uses aphebc too [V].
- 76 mm tank-gun HEAT on KV-1 / KV-1S / T-34 1943 :139: GoH gives HEAT to t3476_43, kv1s, su76 [V]; tank issue date not confirmed.
- 85 mm BR-365P APCR on kv85:146 and is1:177 (43 sets): date not confirmed.
- 57 mm APCR on zis_30:138 (41-43) and t34_1:140 (41-45): date not confirmed.
- 45 mm APCR on m37:39 (41-43): date not confirmed.
- 6-pdr HE on 1942 sets: mk4_42:62, mk6_42:152, qf6_42:38. US 57 mm HE authorised March 1944 [V web]; British Mk 10T date not found.
- 17-pdr HE on qf17_43:41: date not found.
- 105 mm M67 HEAT on 42 sets: m2a1l:42, m7:163 - date not confirmed.
- 280 mm Br-5: files bullet280.f674 and bullet280.f674k [V]; F-674K designation not confirmed; Br-5 also had G-675 concrete-piercing [I].
- 3.7 in (93mm_vickers) bullet94.eng.apds: no wartime 3.7 in APDS known [I]; 0 units carry it [V], so harmless.
- m1_57mm (usa 42-45) carries APDS: US got British APDS from 1944 [I]; wrong for 42-43 sets.
- M10 eng (42-45) has M79 AP only, no M62: minor.
- crusaderaa1 carries "bullet40 us zenite": nation tag only, same round [V]. Cosmetic.

## 4. Checked and fine

| Group                                  | Notes                                             |
|----------------------------------------|---------------------------------------------------|
| Soviet 45/57/76/85/122/152 HE and AP   | sets match service                                |
| M-30 / SU-122 HEAT (BP-460A) 43+       | fine from 1943                                    |
| SU-76, M18, M36, M26 HVAP              | fine                                              |
| M4A3 / M4A3E2 / M4A3E8                 | fine                                              |
| 105 mm M2A1, M7, M4 105                | fine (M67 date in doubtful list)                  |
| 75 mm pack M8 / LVT(A)-4 (M66 HEAT)    | fine                                              |
| 17-pdr / 77 mm APCBC + APDS + HE 44-45 | fine                                              |
| 6-pdr APDS (Mar 1944), APCR qf6_43     | fine                                              |
| 25-pdr HE / smoke / AP                 | fine                                              |
| Mortars 2in, 3in, 4.2in US+eng, 60, 81, 82, 120 incl. incendiary | fine                    |
| Rockets BM-8, BM-13, BM-31, Calliope   | fine                                              |
| Bazooka, PIAT, M18 RR                  | fine                                              |
| 20 mm Oerlikon / TNSh, 37 mm 61-K, 40 mm Bofors | fine                                     |
| Petard, Humber 15 mm                   | fine                                              |
| Long Tom / M12 AP M112                 | fine (M112 belongs to the gun)                    |
| 203 mm M115                            | fine                                              |
| ISU-152 HEAT                           | correctly commented out by the author             |
| KV-2 G-530 as "ap"                     | fine (concrete-piercing modelled as ap)           |

## References that served

- AS2 mods: Valour (workshop 455424236, game.pak), RobZ 1.30.10 (610304528), RobZ Godny (3449886519), JaBeN (3271697856).
- Gates of Hell base: gamelogic.pak shell names, -vehicle.pak defs.
- Web: Wikipedia (ZiS-3, D-25T, BS-3, 76mm M1, 75mm M2/M3/M6, 155mm gun M1, M114, QF 2-pdr,
  QF 6-pdr, QF 17-pdr, ZiS-2, 53-K, 52-K), forgottenweapons, warfarehistorynetwork,
  a War Thunder forum post (BR-412B), a search summary on 95 mm stowage.

## Not verified

- Nothing run in game.
- Soviet APCR dates for 45 / 57 / 85 mm; BR-412B; BR-540 shape; tank-gun 76 HEAT dates.
- British 6-pdr HE and 17-pdr HE first-issue dates.
- GoH workshop mods (Valour-GoH, MACE, Horten's, Project Realism) not checked this pass.

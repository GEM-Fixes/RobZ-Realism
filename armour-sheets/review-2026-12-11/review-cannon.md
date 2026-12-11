# Review: cannon fix (RobZ Realism 1.31.0, cannonfix, 2026-12-11)

Independent review, read only on the mod. Nothing was run in the game: every verdict here is from the files, the
engine source, the repo tools and the builder's simulator output. Tags: [V] read in the file or engine code,
[I] inferred, [T] needs an in-game test.

Owner speed order honoured: no new armorview run. Placement was read from the existing sheet JSON
(E:\arsenal-tmp\wave28\CFIX\avjson, written by the builder at 03:03) and the simulator unit JSON
(E:\arsenal-tmp\wave28\CFIX\after\units). Second-wave edits (batches 04-06): none were in the 156 files at check time.

Scratch and raw output: E:\arsenal-tmp\wave28\CFIX\review\ (nopart.txt, gunpart.txt, badmap.txt, hyg.txt,
avchk.txt, flag.txt, summ-after-interim.tsv, ialint-now.txt; scripts nopart.js gunpart.js hyg.js avchk.js flag.js).

## Verdict per check

| check                        | verdict | short reason                                                            |
|------------------------------|---------|-------------------------------------------------------------------------|
| 1 alignment (parts, volumes) | FAIL    | flag 3 parts do not reach their volumes; 40 MG units have no part gun   |
| 1 alignment (placement)      | PASS    | barrels along the barrel, forward, at bore height; nothing at origin    |
| 2 scripts, rules A-E         | FAIL    | logic matches the report, but trails wired as part body get rule B      |
| 2 scripts, small HE near     | PASS    | no code path found that turns a gun black on a gated near burst [I]     |
| 2 scripts, tags and alerts   | PASS    | all tags lower case, ialint clean, all 7 alerts named in the notes      |
| 3 hygiene                    | PASS    | 156 of 156 files: line ends kept, no new high bytes, no apostrophes     |
| 3 no backups in the mod      | PASS    | only old (2025 / 2026-11) backup-named files, none from this job        |
| 4 before / after sim run     | OPEN    | not finished; two copies of some slices run at once (see 4)             |

Counts: checks 4 PASS, 2 FAIL, 1 OPEN (plus the placement half of 1 PASS). Sampled defs: 20 PASS, 19 FAIL, 4 WARN.

## 1. Alignment

How a volume finds its part [V]: game/entity/eGameEntityVolume.cpp:167 - the part named by the volume's own
`{component}`, else the part named by the volume's FIRST TAG; a volume with no tags has its name as tag
(eGameEntityVolume.cpp:49). Part lookup is by exact name. `component "gun"` tests the part's tags
(game/interaction/eIA_If.cpp:282-294). So `{component "shield"} ; volume shield1, shield2` in a def does NOT
link shield1 or shield2: their first tag is shield1 / shield2. armorsim (after.partOf) agrees: in the after
unit JSON these volumes read `vol:<name>` (no part).

### F1 flag 3 parts declared but not linked (137 volumes in 40 defs, list review\nopart.txt)

The shape list claims these volumes now belong to a part; in the files they still have none. Examples:
- zis3.def:7 `{component "shield"}` "volume shield1, shield": shield1 has no part (zis3.mdl:294 no tags).
- 2cm_flak38.def:5 / 2cm_flak38_fix: part shield, volumes shield1..shield13 not linked (13 each).
- pak40.def:7 declares part shieldb, but volume shieldb (pak40.def:20) and shield1 (pak40.def:12-13) say
  `{component "shield"}` and no part shield exists: three shield volumes with no part, part shieldb unused.
- pak38 / _elite / _ger2: shield, shield1, shieldb, shieldbl, shieldbr no part.
- 20mm_breda_1935 support01-03, 303_bren_tripod / browning tripods support1-3, nebelwerfer41 sup1-2,
  oerlikon standl1_1 .. standr2_1, m1_57mm / qf6 shield1-2, flakvierling38 shield1-9, 76mm_m1909 (9 each).
Effect: hits on these plates still never turn red or black (the flag 3 aim), and robz_tear_gun_shield_blast
rows that test the part do nothing. Not dangerous for rule C (no part = nothing to the gun).

### F2 MG stands: gun volume points to a part that does not exist (40 units, review\gunpart.txt)

properties/cannon_mgun.ext:92 and :111 declare only parts shield and body; no MG def declares
`{component "gun"}`. The new barrel volumes (e.g. mg42_stan.def:42-43, 303_bren_tripod.def:70-71) and
sg43_goryunov.def:21,23 set `{component "gun"}` -> part lookup null [V]. Then:
- rule A never fires on an MG (cannon.inc:1861 `component "gun"` false); `work/broken/destroyed "gun"` find no
  part; robz_cf_held always ends in robz_cf_held_no_gun (cannon.inc:1732) on every held burst.
- the old shell-on-stand explosion rows were removed (cannon.inc:963-969, 993-999), so an AP kill of an MG
  stand now only comes from the blast_hit 1.1 row (cannon.inc:971-975, 1004-1008), i.e. the AP blastwave.
- sim: besa_stan and zb53_stan read 0 kills from every threat; dshk_stan 0 AP kills (review\flag.txt) [I].
Units: all *_lafette, *_stan (except dshk_stank, maxson), 303_*, 30_/50_browning, browning_*, ds39,
maxim, maxim_1910_30, sg43_goryunov, type1/type92, vickers_mgun, bredaM31, zb53/besa. dshk_zenit has part gun.
Note: the simulator does not load def-level shape volumes (the new MG `{Volume "gun" {Cylinder ..}}` lines are
missing from its volume list), so its MG numbers do not test the new barrels at all [I].

### Placement (sheet JSON, metres, x forward)

All 34 sampled defs that have a sheet: notInModel empty, no failing data problem, no volume at the model origin
or of zero size; every gun / barrel box starts at or behind the trunnion and ends at the front of the span at
bore height (pak40 x -0.93..3.06 z 0.94..1.09; k18 x 3.42..7.85; 120mm_l50 x -0.01..3.88; MG barrels about
0.45 m long at z 0.54-1.31 in front of the receiver). Eight sampled defs have no sheet in avjson (marked n/s).
Shield volumes were not checked against the shield mesh (no mesh bounds without a new run) [T].

### Sampled defs

| def                  | kind     | parts (volumes -> part)                             | place | verdict |
|----------------------|----------|-----------------------------------------------------|-------|---------|
| pak36                | AT       | all linked                                          | ok    | PASS    |
| pak38                | AT       | 5 shield volumes no part (F1)                       | ok    | FAIL    |
| pak40                | AT       | shield, shield1, shieldb no part; shieldb part dead | ok    | FAIL    |
| zis3                 | AT       | shield1 no part (F1)                                | ok    | FAIL    |
| m1_57mm              | AT       | shield1, shield2 no part                            | ok    | FAIL    |
| qf6                  | AT       | shield1, shield2 no part                            | ok    | FAIL    |
| qf17                 | AT       | all linked                                          | ok    | PASS    |
| sfh18                | howitzer | gun_rot -> gun after rename                         | ok    | PASS    |
| 155gpf               | howitzer | all linked                                          | ok    | PASS    |
| 155mm_mle1917        | howitzer | shield, shield1-2, peredok no part, not addressed   | n/s   | FAIL    |
| 15_cm_sig33          | howitzer | trail volume body is part body (rule B on a trail)  | ok    | WARN    |
| pdr25                | howitzer | trail turret1-3 are part body: rule B on legs (F3)  | ok    | FAIL    |
| morser18             | howitzer | body5 -> turret, gun2 / gunback -> gun              | ok    | PASS    |
| 2cm_flak38           | flak     | 13 shield + 5 lafet volumes no part                 | ok    | FAIL    |
| 2cm_flakvierling38   | flak     | 8 shield + 2 lafet no part                          | ok    | FAIL    |
| 37mm_flak_36         | flak     | lafet, lafet1 no part                               | n/s   | WARN    |
| flak18a              | flak     | standl/r part body, but the volume list wins (C ok) | n/s   | PASS    |
| 20mm_breda_1935      | flak     | support01-03 no part (claimed)                      | ok    | FAIL    |
| oerlikon             | flak     | standl1_1 .. standr2_1 no part (claimed)            | ok    | FAIL    |
| k61                  | flak     | all linked                                          | n/s   | PASS    |
| k18                  | flak     | stand -> body (platform deck)                       | ok    | PASS    |
| mg42_stan            | MG       | gun volume, no part gun (F2)                        | ok    | FAIL    |
| mg42_lafette         | MG       | no part gun (F2)                                    | ok    | FAIL    |
| 303_bren_tripod      | MG       | no part gun; support1-3 no part                     | ok    | FAIL    |
| sg43_goryunov        | MG       | mgun1/2 -> gun, no part gun                         | ok    | FAIL    |
| maxim                | MG       | no part gun                                         | ok    | FAIL    |
| vickers_stan         | MG       | no part gun                                         | n/s   | FAIL    |
| browning_m2hb        | MG       | no part gun; support1-3 no part                     | n/s   | FAIL    |
| dshk_zenit           | MG       | part gun exists (gun volume def level)              | ok    | PASS    |
| dshk_stank           | MG       | barrel -> gun rename, linked                        | ok    | PASS    |
| maxson               | MG       | gun1-4 -> gun                                       | ok    | PASS    |
| sgrw_34              | mortar   | linked (stoika no part, harmless)                   | ok    | PASS    |
| pm_38                | mortar   | linked                                              | ok    | PASS    |
| 120mm_l50            | mortar   | gun1/2 -> gun, new body boxes                       | ok    | PASS    |
| 5_cm_granatwerfer_36 | mortar   | goon -> gun linked                                  | n/s   | PASS    |
| nebelwerfer41        | rocket   | sup1, sup2 no part (claimed)                        | ok    | FAIL    |
| nebelwerfer42        | rocket   | trails named body -> part body (rule B on trails)   | n/s   | WARN    |
| land_mattress        | rocket   | trails named body -> part body (rule B on trails)   | n/s   | WARN    |
| 44m_buzoganyveto     | rocket   | gun2, rocket_a00/01 -> gun                          | n/s   | PASS    |
| cannone9053 (spec.)  | flak     | big_weapons added; class rgs_s5 (by weight, 90 mm)  | ok    | PASS    |
| pz_turret (spec.)    | fixed    | robz_gun_fixed + wear g2; rgs_s3                    | ok    | PASS    |
| brixia45 (spec.)     | mortar   | small_weapons + truck_mortar, nebelwerfer gone      | ok    | PASS    |
| k61_fix (spec.)      | flak     | wheell/wheelr parts out; wheel volumes own parts    | ok    | PASS    |

## 2. Scripts

Read: cannon.inc tail 1612-2014 and the edited rows 96-116, 149-153, 959-1009, 1041-1047;
robz_redblack.inc:76-89; robz_rocket_launchers.inc:215-241; robz_gun_wear.inc:79-89. ialint on the whole mod:
no finding in these files (review\ialint-now.txt). Block layering checked against entity.set order: the tail
`{"cannon"}` is above every earlier gun block; the later `{"vehicle"}` of robz_nearmiss_cap.inc:627-744 passes
blast_hit, explosion and destroy_energy_overload down with {inherited}, so the cf gate is reached.

Rules A-E against the report: the code does what section 2 of the report says (tiers 1-3, carriage 0.5 / 0.3
then black 0.3 for 75 mm and up, shield / wheel / leg volumes do nothing, cf_gh / cf_ch one roll per shell).

Small HE near bursts (no path to black found):
- engine blast only sets parts broken (game/damage/edamageblastwave.cpp:344-351) and calls blast_hit before
  blast and break_armor (:327, :330, :345), so cf_sn is open before any break row [V];
- robz_redblack.inc:83-88 gates the red-to-black roll on cf_sn without a direct-hit mark [V];
- explosion and destroy_energy_overload are held (cannon.inc:1988-2013); robz_gw_ko calls explosion [V];
- upper carriage tear (robz_tear.inc robz_tear_gun_turret_blast, E 9 and up) needs more than the largest
  small HE argument found (8.0, lm_ammo; CFIX\ammo-he.tsv) [I];
- robz_nm_deg_h p(gun) runs only in the 150 / 203 near-miss window (rz_nm) [I].

Findings:
- F3 FAIL rule C: cannon.inc:1906-1907 roll the carriage rule B for any volume of part body / turret that is
  not in the name list :1869-1904. Trails wired as part body therefore can turn the gun red and, for 75 mm and
  up, black (0.5 x 0.3 per shell): pdr25 / pdr25_vet turret1-3, 15_cm_sig33 body, nebelwerfer42,
  land_mattress, m8_howitzer trails (the report's A5 note), k18 stand. Owner rule: legs do not kill the gun.
- W1 owner question: a small HE that strikes a shield is a direct hit (cannon.inc:1958-1967 set cf_dh), so the
  explosion is let through; sim he37 / he50 on shield: gun black 0.02-0.03 first hit, 0.33-0.43 over the row.
  Combined with "shot through a shield into the gun = gun hit" (owner kept for AP) this may be intended.
- W2 robz_cf_gun_no_part (cannon.inc:1823) is unreachable: `component "gun"` is only true when a gun part
  exists, and work / broken / destroyed cover every state. Harmless dead alert.
- W3 gun class by crash weight, not calibre (robz_gun_bighit_hits.inc:12-21): the _fix MG mounts (mg42_stan_fix,
  browning_stan_fix, ...) read rgs_s3 (75 mm class), so a 20 mm AP is tier 3 (red only) on an MG barrel;
  cannone9053 (90 mm) reads rgs_s5, so a 50 mm AP is tier 2. Rule A's half-calibre intent is off for these.
- W4 robz_cf_out sends mgun_tripod / small_weapons into {call "explosion"} (cannon.inc:1758-1759); inside an
  open small HE window with no direct-hit mark it is held, and robz_cf_out_failed fires 1 s later.
- W5 noise: with F2, robz_cf_held_no_gun fires on every held burst on every MG stand (40 units).
- Alerts: all 7 cf alerts and the changed robz_gw_ko_failed are named in notes/robz-script-alerts.md and in the
  cannon.inc header :1653-1662; each `con` line carries its name.

## 3. Hygiene (156 files: 143 def, 6 mdl, 7 inc; review\hyg.txt)

| item                                   | result                                                     |
|----------------------------------------|------------------------------------------------------------|
| line ends vs backup                    | same style in all 156 (CRLF stays CRLF, LF stays LF)       |
| new bytes 0x80-0xFF on added lines     | none; old cp1251 lines unchanged (no such line removed)    |
| apostrophes in added comments          | none                                                       |
| upper-case volume names on added lines | none (k18 Gun / Gun_rot and sfh18 Gun_rot now lower case)  |
| removed lines                          | 111, all replaced by a dated commented "Was" or new value  |
| backup / .bak files inside the mod     | none from this job (old: human_backup.inc 2026-11-18 etc.) |

## 4. Simulator run

Not finished at review time. before\units 64 of 198; after\units 198 files but being rewritten. Running
copies (process list 04:1x): after slice 1/6 twice (PID 59948 since 02:56 and 16272 since 04:09); before slices
1-5 twice (03:44 set and 04:09 set, plus slice 0). Two copies write the same unit files: the coordinator should
stop the older copies (59948 and the 03:44 before set) before trusting the numbers. No second copy was started.

Interim, after only (node summ.js after -> review\summ-after-interim.tsv, all classes, first hit / row):
- small HE near bursts (m81_near1, he75_near1): gun black 0.00 / 0.00, no wreck, no explosion. PASS.
- he105_near1/3, he150_near3: black 0.00 / 0.01 overall; the 0.01 is 203b4 and 280br5 only (black 1.0 and
  quiet wreck on the first 105 mm near burst). Report section 6 puts them under the H near-miss rules; the
  sim shells carry no gc_he tags, so this needs the H owner's look and a game test [T].
- no shell kills: besa_stan, zb53_stan (nothing), dshk_stan (no AP) - see F2.
- AP on wheel 75 mm and up: gun black 0.03 first hit (the ray goes on into the carriage / gun) [I].

## Fix orders

1. F1: link the flag 3 volumes to their parts: add `{component "<part>"}` to each `{volume "<name>"}` line
   (as pak40.def:20 does), or name the part after the volume. pak40 / pak40_ger2 / np_pak40: declare part shield
   (not shieldb). Re-check with armorsim partOf: no claimed volume may read `vol:`. 40 defs, review\nopart.txt.
2. F2: declare `{component "gun" {RepairTime 10}}` for every MG stand that has a gun volume (in
   cannon_mgun.ext once, or per def), then re-run the MG rows; check besa_stan / zb53_stan / dshk_stan can die.
3. F3: keep trails out of rule B: give the trail volumes their own part (standl / standr / trail) or add their
   names to the rule C list in cannon.inc:1869-1904 and :1918-1954 (pdr25 turret1-3, 15_cm_sig33 body,
   nebelwerfer42 / land_mattress / m8_howitzer trails, k18 stand if the owner counts the deck as a leg).
4. W1: owner to say whether a small HE strike on the shield counts as a direct hit on the gun.
5. W3: owner / H to decide whether rule A should use calibre for _fix MG mounts and cannone9053.
6. Sim: stop duplicate ct2 copies, finish before / after, run `node summ.js before after`; teach the simulator
   def-level shape volumes so the MG barrels are tested.
7. In game [T]: one AP and one 75 mm HE near burst on zis3 shield1, mg42_stan barrel, pdr25 trail; read
   game.log for ROBZ-ALERT robz_cf_* lines.

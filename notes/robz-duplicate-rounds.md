# RobZ Realism 1.31.0: duplicate round files (same gun, same rounds)

Date: 2026-11-29. Part `merge` of wave 1. Status: ANALYSIS ONLY, no mod file changed, not run in the game.

Owner (2026-11-29): "Merge the rounds if they are the exact same gun and rounds", then "Is there no reason to
merge the m42a1 shells?" and "No continue the mod wide search".

Rule used: MERGE = two files for the same real gun firing the same real round, one can go.
KEEP = other gun, other cartridge case, or another real projectile. ASK = the owner's call.
Tags: [V] read in a file, [I] inferred or from a secondary source, [T] needs a game run.

Scratch and scripts: `E:\arsenal-tmp\wave1\merge\` (scan.js, analyze.js, fileref.js, refs.js, apply-merge.js;
families.txt = every calibre group with the weapons that fire each file; fileref.txt = references per file).

## 1. Summary

```
groups checked          every calibre group with 2+ ammo files under set/stuff (59 groups, 283 shell .ammo files)
MERGE                   2 groups, 4 files: generic 40 mm Bofors ap/fg, generic 20 mm FlaK ap/fg
ASK                     3 groups, 5 files: Nimrod 40 mm (hun), Type 2 20 mm (jap), generic 37 mm AA HE
KEEP                    15 groups (other gun or cartridge, other projectile, or base-game stub)
US 76 mm M1 / 3-inch    KEEP two families (other cartridge case); the sister files are already identical
full apply              4 files moved out + 18 lines in 6 files = 22 changes (script, preview tested)
```

How the game matches rounds [V]: a stuff file's tags are its file name split on "." (PORT-83, eStuff.cpp:128).
`{filling "bullet76 us"}` takes every file whose tags hold all the words, so `bullet76 us` takes
`bullet76.us.*` but not `bullet76.us3inch.*` (tag `us3inch` is not `us`). An `{item "..."}` string that matches
several files gets the first one read [V PORT-83].

## 2. All pairs

```
#    files (calibre, round)                          fired by (mod weapon files)                  verdict  evidence
M1   bullet40.zenite.ap / bullet40.us.zenite.ap        40mm_bofors / 40mm_bofors, 40mm_m19          MERGE    same Bofors L/60, same shot; files differ only by tag "shell"; no unit carries the generic
M2   bullet40.zenite.fg / bullet40.us.zenite.fg        40mm_bofors / 40mm_bofors, 40mm_m19          MERGE    byte-identical files; no unit carries the generic
M3   bullet20.zenite.ap / bullet20.ger.zenite.ap       none / 20mm_flak38(+x4), kwk30, kwk38         MERGE    generic copy of the 20x138B Flak 38 round, same values; no gun can fire it
M4   bullet20.zenite.fg / bullet20.ger.zenite.fg       none / same                                   MERGE    same; only entity, tracer and inventory size differ
A1   bullet40_hun.zenite(.fg) / bullet40.us.zenite.*   40mm_bofors_36m (Nimrod) / Bofors             ASK      licence Bofors 36M, 40x311R, Hungarian-made rounds + own 42M HEAT; GoH keeps the Finnish Bofors rounds apart
A2   bullet20.jap.zenite.ap/fg / bullet20.ger.zenite.* 20mm_type2 / 20mm_flak38                     ASK      Type 2 is a licence Flak 38 (20x138B), Japanese-made rounds; values equal, only entity and size differ
A3   bullet37.zenite.fg / bullet37.ger.zenite.fg       none / 37mm_flak43, flak_36                   ASK      mod-only generic 37 mm AA HE, values equal to the Flak 36 file; its AP partner is the base-game bullet37.zenite
K1   bullet76.us.* / bullet76.us3inch.* (ap apcbc hvap fg)  M1A1/M1A2 76 mm / 3-inch M7           KEEP     76x539R against 76x585R case (section 3)
K2   bullet57.us-eng.us.* / .eng.* (ap apcbc fg)       57mm_m1 and 57mm_oqf take both                 KEEP     one gun, two national projectile lines (US M70 / M86 / HE, British AP / APCBC / HE); GoH 57x441 usa and eng files, HE filler 0.17 vs 0.22 kg
K3   bullet75.us.apcbc / bullet75.us.eng.apcbc         75mm_m3, mk5, m1897a4 take both                KEEP     M61 with HE filler vs M61 as inert shot; GoH bulletusa_75x350 apcbche and apcbc
K4   bullet20 eng / rus / hun / ita / pol vs ger       Oerlikon, TNSh, Solothurn, Breda/Scotti, FK-A  KEEP     other guns (20x110, 20x99R, other 20x138B guns)
K5   bullet37 ger / ger.zenite / us / us.zenite / fin / ita / jap / rus.zenite  PaK 36, Flak 36/43, M3/M5/M6, M1A2, Bofors 37, ...  KEEP  other guns; M3 37x223R vs M1A2 37x223SR
K6   bullet40.eng / bullet40_hun (ap apcr fg)          2-pdr / 40 mm 41M, 42M                         KEEP     other guns
K7   bullet50.ger / bullet50.gerl                      KwK 38 L/42 / PaK 38, KwK 39 L/60              KEEP     50x289R vs 50x419R
K8   bullet75 ger / gerl / gerp / gers / gerlg         KwK 40-StuK 40-PaK 39 / KwK 42 / PaK 40 / KwK 37 / le.IG 18  KEEP  75x495R, 75x640R, 75x714R, 75x243R, IG case
K9   bullet75 jap / japl / japs, us.art / usm8.art, hun, ita  Type 90-Type 3 / Type 5 / Type 41-99, M3 / M1A1 pack howitzer  KEEP  other guns
K10  bullet76 eng / engs / rus / _rus, bullet77.eng    17-pdr / QF 3-in-13-pdr / ZiS-3 family / F-22, M1909 / 77 mm HV  KEEP  other guns (rus and _rus: same 76.2x385R, other guns)
K11  bullet88 ger / gerl / eng / jap, bullet90 us / usl / ita  Flak 36 / KwK 43 / 25-pdr / Type 99; M3 / T15  KEEP  88x571R vs 88x822R, 90 M3 vs T15 case
K12  bullet105-155 nation files, bullet203 / .us, 210 / _ita  howitzers and guns of each army         KEEP     other guns
K13  bullet280.f674 / f674k, bullet600 light / heavy   K5 (E) / Karl                                  KEEP     two different real rounds of one gun
K14  base-game generic files beside nation files: bullet37.ap/fg, 37.zenite, 40.fg, 45/47/50/57/75/77/85/88/89/90/93/95.fg,
     150.fg, 155.fg, 203                               no mod gun (203: 203mm_gun)                    KEEP     stub: the base game ships the same name (gamelogic.pak), vanilla maps and the generic
                                                                                                               resupply rows name them; removing the mod copy would bring the vanilla values back
K15  bullet25.zenite.ap/fg (mod-only generic)          none                                           KEEP     no twin: no 25 mm AA gun in the mod
```

## 3. The US 76 mm pair (the owner's question)

Reality [I, Wikipedia "76 mm gun M1" and "3-inch gun M5"; GoH files V]:
- 76 mm M1 / M1A1 / M1A2 (Sherman 76, M18): case 76.2x539R. 3-inch M7 (M10) and the towed 3-inch M5: case
  76.2x585R. Same projectiles (M79 AP, M62 APC, M93 HVAP, M42A1 HE, M88 smoke), other cartridge case, so the
  rounds do not chamber in the other gun. Velocities are the same: AP and APC 792 m/s, HVAP 1036 m/s.
- GoH keeps two families with identical contents: `bulletusa_76x539.*` (76mm_m1a1, m1a2) and `bulletusa_76x585.*`
  (76mm_m5 "M5 AT gun", 76mm_m7 from it); both guns have the same velocity line ap(792) apcr(1036) he(820) [V].
- Under the owner's rule: same rounds, NOT the same gun or cartridge. Verdict KEEP, two files, same values.

The mod [V]:
```
weapon file      filling                    speed (speed_all)          range  reload  units (defs)
76mm_m5          "bullet76 us"              792 / apcr 1036 / fg 800   200    7       np_m5cannon, np_m5cannon_43 (towed 3-inch M5)
76mm_m1a2(+vet)  from 76mm_m5               same                       200    8.5     m18, m4a1_76w, m4a1_76w_eng, m4a2_76w, m4a3e2_jumbo_76(+vet), m4a3e8
76mm_m1a2_fury   from 76mm_m5               same                       220    5.95    m4a3e8_fury
76mm_m1a2_2      "bullet76 us fg" 6         lowarc 800                 450    8.5     indirect mode of the Shermans and M18
76mm_m7          "bullet76 us3inch"         from 76mm_m5               200    7       m10wolverine, m10wolverine_42, m10wolverine_eng
76mm_m7_2        "bullet76 us3inch fg" 6    lowarc 800                 450    7       indirect mode of the M10s
```
Units: 11 defs carry `bullet76 us`, 3 defs carry `bullet76 us3inch`; resupply_generic.inc 16 / 13 rows;
3 vanilla skirmish maps name us3inch.

Key-by-key diff of the sister files [V]: ap, apcbc, hvap are byte-identical (tags, `{mass 12.2}`, nation
macro, entity). fg differs only in its comment: both `("fg_minimum" args 2.0)` (Q4 applied), `us_he 0.8`, `{mass 13}`,
entity shell_fg_76. `bullet76.us` also has sm and wp; us3inch has none. Localization: same names, label
"(M1A2/M5)" against "(3-inch M7)"; HVAP called "T4" in one and "M93" in the other.

Differences with no real basis, proposed to align (not changed):
1. The towed 3-inch M5 (np_m5cannon, np_m5cannon_43) fires the M1 family: 76mm_m5 has `{filling "bullet76 us"}`
   and both defs carry `bullet76 us ap/apcbc/fg/hvap`. Real and GoH: 76x585R, the M7's family. Fix: 76mm_m5 filling
   to "bullet76 us3inch", explicit `{filling "bullet76 us"}` in 76mm_m1a2 and 76mm_m1a2_fury (both inherit from it),
   the 2 x 4 item lines and 2 weapon lines in the np_m5cannon defs to us3inch, label "(M1A2/M5)" to "(M1)" and
   "(3-inch M7)" to "(3-inch M5/M7)". This touches unit defs: after the load agents are done.
2. HVAP: the same M93 shot (T4 was its trial name) at the same 1036 m/s has two penetration tables: 76mm_m5
   ("T4") 223/182/149/122/99, 76mm_m7 ("M93") 239/208/175/147/124. GoH gives the M1A1 and the M5 the same
   239/208/175/147/124 line [V]. Proposal: one table for both, and one name "M93 HVAP".
3. Masses (for the mass wave): AP, APC and HVAP all `{mass 12.2}`; GoH rounds 11 / 11.14 / 7.6, HE 10.03.
   HVAP at 12.2 has no basis; the same values go into both families.
4. Smoke: us3inch has no sm file; GoH has `bulletusa_76x585.sm`. Missing round, not a merge (rounds parts).

## 4. MERGE plans

All four files are mod-only (not in the base gamelogic.pak) and tracked in git [V]. No unit, breed, squad,
crate or mission carries them by their exact tags [V fileref.txt]. Strings that name them only with fewer
tags (vanilla skirmish maps `"bullet40" "zenite"`, `"bullet40" "ap"`, `"bullet20" "zenite"`, the generic rows in
resupply_generic.inc 2685-2694) also match the twins and the base-game `bullet40.zenite.ammo` /
`bullet20.zenite.ammo`, so they keep working without a change. No ammo.set or interaction rule names these
files: the interaction rules match on class tags (shell_minimum, pierce), which the twins carry too.

M1 + M2  Bofors 40 mm, generic -> US file
  stays   shell/bullet40.us.zenite.ap.ammo, shell/bullet40.us.zenite.fg.ammo (carried by bofors.def,
          crusaderaa1.def, m19.def; fired by 40mm_bofors and 40mm_m19)
  goes    shell/bullet40.zenite.ap.ammo, shell/bullet40.zenite.fg.ammo
  values  fg identical. ap: the US file has the extra tag "shell", which the generic lacks; the US file wins
          (it is the one every unit carries, so nothing in play changes).
  refs    localization/desc/mod/ammo/usa/shell.inc: 2 keys + 2 comment lines removed;
          localization/_dropped/desc.inc: the 2 keys parked under {"ammo" (README "Dropped keys");
          localization/_dropped/dead-keys.tsv: 2 rows kept -> dead.
          40mm_bofors `{filling "bullet40 zenite"}` stays (it still takes the US file and the base-game file).
  left    localization/desc/mod/weapon/usa/gun.inc:6 is a generated comment that lists the old file; harmless.

M3 + M4  20 mm generic FlaK -> German Flak 38 file
  stays   shell/bullet20.ger.zenite.ap.ammo, shell/bullet20.ger.zenite.fg.ammo
  goes    shell/bullet20.zenite.ap.ammo, shell/bullet20.zenite.fg.ammo
  values  blast, mass, tags, penetration identical; entity (ap_20mm_zenite / fg_20mm_zenite vs shell_*_20x138b),
          tracer and inventory size (2x2 vs 2x1) differ; the German file wins (the Flak 38 fires only it).
  refs    resource/entity/-vehicle/tank_light/pz1/pz1.def:76 `{item "bullet20 zenite" 320}` -> "bullet20 ger zenite"
          (the pz1 mounts 20mm_flak38, which takes only "bullet20 ger zenite"; today the string can resolve to a
          file the gun cannot fire [T]);
          resource/entity/inventory/-ammo/fg_20mm_zenite/fg_20mm_zenite.def:5 `{item "bullet20 zenite fg"}`
          -> "bullet20 ger zenite fg" (the ground model's pick-up item);
          localization/desc/mod/ammo/ger/shell.inc: 2 keys + 2 comment lines removed, parked in _dropped/desc.inc,
          2 dead-keys.tsv rows kept -> dead.

Maps and saves: no map in the mod names the four files by their full tags, so no map edit. A save made with
the old item in an inventory may load without it [T]. No stub is needed: the base game has no file of these names.

Apply: `node E:\arsenal-tmp\wave1\merge\apply-merge.js` (preview), `--write` to apply. Byte-safe (latin1 Buffer
round trip, each line keeps its own CRLF/LF, a line not found exactly once stops the run before any write);
removed files are moved to `E:\arsenal-tmp\wave1\merge\removed\`, not deleted. Preview result: 4 files removed,
18 lines changed in 6 files.

## 5. ASK (owner)

- A1 Nimrod: licence Bofors 36M with Hungarian rounds. Merge its ap/fg into the US Bofors files, or keep the
  Hungarian family (it also holds the 42M HEAT)? Either way two values have no basis: 40mm_bofors_36m speed 1150
  vs 40mm_bofors 881 (same L/60 barrel, about 850-880 m/s), and the Hungarian AP has a live blastwave 0.5 that
  the US AP shot has commented out.
- A2 Type 2: licence Flak 38 with Japanese rounds; values already equal. Merge into the German files, or keep the
  nation tag (X5 just narrowed the Type 2 filling to "bullet20 jap zenite")? Speed 829 vs 780 for the same gun.
- A3 generic 37 mm AA HE: same values as the Flak 36 HE, no gun fires it. Fold into bullet37.ger.zenite.fg, or
  leave it beside its base-game AP partner bullet37.zenite?

## 6. Seen on the way (not merges, not changed)

- Fillings wider than the gun: 76mm_kt26 "bullet76 fg" (any nation's 76 mm HE), 203mm_gun "bullet203" (also the
  M115's bullet203.us), 37mm_m3/m5/m6 "bullet37 us" (also the M1A2 AA rounds bullet37.us.zenite) [V].
- Items that name a generic string a gun cannot always fire: np_t48_en/us.def "ammo bullet57 fg" (5 files),
  155gpf.def "bullet155 fg" (2 files), 203b4.def "ammo bullet203" (2 files) [V, T which file wins].
- 57 mm US vs British HE files are identical apart from the entity, while the real shells differ (GoH filler
  0.17 vs 0.22 kg): a reason to split values, not to merge.

## 7. Applied 2026-11-29 (loose tree only, not run in the game)

- M1-M4, A3 (now M7): bullet40.zenite.ap/fg, bullet20.zenite.ap/fg, bullet37.zenite.fg moved out of the tree
  (kept in E:\arsenal-tmp\wave1\merge\removed\); pz1.def and fg_20mm_zenite.def point at the German 20 mm family;
  5 localization keys parked in localization/_dropped/ (desc.inc, dead-keys.tsv) [V].
- A1 Nimrod 36M: speed 1150 -> 881 (real L/60 MV 850-880 m/s, Wikipedia; as 40mm_bofors); the Hungarian 40 mm AP
  shot's live blast commented out (solid shot, as bullet40.us.zenite.ap) [V file, T game].
- A2 Type 2 20 mm: speed 829 and Flak 38 780 left; the real Type 2 MV is given as 950 m/s (Wikipedia, shell not
  named) - owner question [I].
- Section 3: towed 3-inch M5 (76mm_m5) fires bullet76 us3inch; 76mm_m1a2 and 76mm_m1a2_fury set "bullet76 us"
  themselves; np_m5cannon / _43 loads, box_ammo_small_us_76mm and the card text follow [V].
- M93 HVAP: one row 239 208 175 147 124 (at20..at250) in 76mm_m5, _m1a2_vet, _m1a2_fury and 76mm_m7: the real
  0 deg RHA figures at 100/500/1000/1500/2000 m (Wikipedia "3-inch gun M5"), the distances this mod's M79 row
  already uses (mod 155 133 110 90 74 = real 154 131 107 88 72). Not copied from GoH [V source, T game].
- Section 6 narrowing: 76mm_kt26 "bullet76 rus"; T48 GMC en/us "ammo bullet57 us-eng eng|us X"; 155gpf.def
  "bullet155 us fg". Left: 203mm_gun / 203b4 (no tag set separates them); 37mm_m3/m5/m6 (canister part).

### 7b. Phase 3, 2026-11-29 (owner: "1 whatever actual / 2 it probably had its own rounds check goh / 3 whatever actual")

- AA speeds (applied): 20mm_flak38 780 -> 800 (AP-T 800 m/s), its quad follows; 20mm_type2 829 -> 830 (Type 98
  barrel and 20x142 rounds, 830 m/s); 20mm_scotti_x4 gets its own 830 (Scotti 20/77). TSV real rows filled for
  these and for 40mm_bofors_36m [V source, T game].
- 3.7-inch APCBC: no source for the round; GoH has only AP shot (filler 0) and SAP shot (filler 254 g). Owner
  2026-11-29 "3.7-inch APCBC to solid and semi then": APPLIED. bullet94.eng.apcbc removed (merge\removed\); new
  bullet94.eng.aphe (SAP, shell_big, 22.68 kg, burster 0.254 kg); 93mm_vickers main row = real AP shot 150 137 123
  109 97 (wwiitanks.co.uk, 0 deg) [K], SAP row 135 117 101 87 77 = shot x GoH SAP/AP ratio per cell [I]; vickers.def
  apcbc 5 -> ap 3 + aphe 2; 2 resupply rows split; texts, _dropped key, masses row.

Short Soviet 76 mm (76mm_kt26), PLAN, not applied (waits for the canister part):
- Real: the KT-28 tank gun is the tank form of the 1927 regimental gun; the regimental round is fixed 76.2x167R,
  same projectiles as the divisional guns with a reduced charge and a changed flange, so divisional rounds do not
  chamber (Wikipedia "76 mm regimental gun M1927") [V]. The 1943 regimental gun used the same barrel and rounds.
  KT-28 rounds named in one source: OF-350M, Sh-353 shrapnel, BR-350A [I].
- GoH: no own family; 76mm_kt26, 76mm_m1927 and 76mm_m1943 fire bulletrus_76 with their own speeds. Loads:
  BT-7A aphebc 19 + he 30 (its kt26 aphebc slot is the Sh-353 shrapnel; BR-350A "not issued to T-28"), T-35
  he 59 / aphebc 36 (late 47 / 48), M1927 he 40 + aphebc 10 (late: he 40 + heat 10, HEAT "issued in '43") [V].
- Mod today: no regimental family. 76mm_kt26 (filling "bullet76 rus") is mounted only by bt7a.def (item
  "ammo bullet76 rus fg" 75, weapon filling the same = divisional bullet76.rus.fg.art). The 1943 gun 76mm_m43
  ("bullet76 rus") and 76mm_m43_2 ("bullet76 rus fg") are mounted by cannon/m37/m43.def (fg 6, heat 5). Both
  guns accept every divisional file (br350a/b/sp, apcr, wp) [V].
- Fix: new files with their own tag `rusreg` (76x167R), no renames:
  bullet76.rusreg.fg.ammo (OF-350, content as bullet76.rus.fg.art), bullet76.rusreg.br350a.ammo (as
  bullet76.rus.br350a, the 1943 gun only), bullet76.rusreg.heat.ammo (BP-350M, 1943 on, as bullet76.rus.heat).
  Guns: 76mm_kt26 and 76mm_m43 {filling "bullet76 rusreg"}, 76mm_m43_2 {filling "bullet76 rusreg fg" 6}.
  Speeds and penetration: real figures (MV of OF-350 / BR-350A / BP-350M from the short barrel, BR-350A
  penetration at 100/500/1000/1500/2000 m) placed with speed_all and damage_170; still to source [T].
  Loads: bt7a.def "ammo bullet76 rusreg fg" (count kept, the GoH split by year only if a later BT-7A def exists);
  m43.def fg 6 / heat 5 to rusreg. Resupply: rusreg fg / heat (/ br350a) rows beside the bullet76 rus rows of
  resupply_generic.inc (lines about 1889, 1950, 1997, 2283, 2375). Texts: 3 keys in localization/desc/mod/ammo/
  rus/shell.inc. A canister round the canister part gives these units moves into the family only if the real
  gun had one.

Short Soviet 76 mm, APPLIED 2026-11-29 (after the canister part finished; replaces the plan above where they differ):
- New bullet76.rusreg.fg.ammo (OF-350) and bullet76.rusreg.heat.ammo (BP-350M); 76mm_kt26 and 76mm_m43 fill
  "bullet76 rusreg", 76mm_m43_2 "bullet76 rusreg fg"; 76mm_kt26 got the HEAT block of 76mm_m43; bt7a.def and
  m43.def loads moved with counts kept; 5 resupply rows; 2 text keys; 2 rows in notes/robz-shell-masses.tsv [V].
- Not made: the BR-350A regimental file (no unit carries one, no real penetration row sourced), a shrapnel round
  (owner open), a canister round (none given to these units). Speeds kept (kt26 370 unsourced, m43 262/311).

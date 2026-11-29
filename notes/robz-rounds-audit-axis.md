# RobZ Realism 1.31.0: rounds audit, part Axis (Germany, Italy, Japan, Hungary, Finland, Romania)

Date:      2026-11-29
Scope:     every gun, mortar, rocket launcher and infantry AT launcher that an Axis unit of the mod
           carries (German army, SS, ger2 "ost" roster, Japan, axis_minor = Italy / Hungary / Finland /
           Romania). Allies are in the other part (robz-rounds-audit-allies, other agent).
Order:     owner's words: "find rounds you think are missing or are wrong based on 44-45 and saw service".
Method:    read-only. Nothing changed, nothing run in the game.
           1. Script (E:\arsenal-tmp\rounds\axis\s2_table.js): mod loose tree over the base
              gamelogic.pak; every weapon's {filling} tags matched against stuff file names (tags = file
              name split on '.', the engine's rule, PORT-83 / eActorWeaponry.cpp:82); then every
              entity .def and breed with {weapon}/{item}/filling lines, giving the rounds each unit
              really carries. Output: table.tsv / table.json (389 weapons, 3170 unit files).
           2. References in the owner's order: mods on this PC (GoH: Valour 2537987794 hun/ita/jap/
              general/pacific paks, MACE 2905667604, Horten's Frontline 3359417100, Project Realism
              3659617668; AS2: Valour, Godny, JaBeN, MoW WW2 patch have no minor-nation shells), then
              GoH base gamelogic.pak (gun -> rounds list), then web sources (named per row).
           3. Judged per weapon. The filler audits (robz-filler-audit-*.md) were not redone.
"Saw service": issued to troops and used in 1944-45 with that weapon. A round that a mod or GoH
           carries is only evidence that it existed. Where the web did not confirm service, the row
           says "not confirmed" and sits in section 3.
Year sets: German rosters have year sets 40..45 (units/ger/vehicles_40..45.set); axis_minor units are
           all tagged 44 (some 44 45); Japan has 42-43 and 44-45 sets. "Not available before year X" is
           kept apart (section 2b).
Tags:      [V] read in a file, [I] inferred.

Counts:    MISSING 7 | WRONG 5 (+1 year-set row) | doubtful / owner's call 16 | checked and fine 45 rows

## 1. MISSING (in service and used in 1944-45, absent in the mod or not loaded)

```
 #  weapon (mod file)                      round, model name                         service and use                                   reference                                                  units that would carry it
 1  15 cm sFH 18 (gun/150mm_sfh18,         15 cm Gr. 39 FES Hl/A HEAT, 24.57 kg,     HEAT shell of the sFH 18 (also sFH 13); issue      Wikipedia "15 cm sFH 18" ammunition table [web];           sfh18, sfh18_ger2, hummel (vehicles_43..45)
    150mm_sfh18_2)                         460 m/s. Mod has only bullet150.ger.fg/sm  date not given by the source: existence [V-web],   GoH base 150mm_sfh18 -> bulletger_150_l30.heat [V]
                                           [V]                                         1944-45 use not confirmed
 2  15 cm sIG 33 on Grille / sdkfz138_1    I Gr 39 Hl/A HEAT, 25.5 kg: the file       standard HEAT of the sIG 33; the towed gun and      Wikipedia "15 cm sIG 33" ammunition table [web]            grille, sdkfz138_1 (have fg 6 + sm 2 only)
    (gun/150mm_sig33a, _2)                 bullet150.gers.heat exists and the gun     Brummbaer carry it, the Grille does not [V]
                                           accepts it, but the Grille loads none [V]
 3  47/32 M35 and 47/40 (gun/47mm_m47_40,  47 mm EP ("effetto pronto") hollow-charge  Italian 47 mm HEAT, 112 mm at 0-100 m             miniatures.de "Italian anti-tank weapons" table [web];     as423 (AS42 Sahariana); 47mm_m47_32 unused
    47mm_m47_32)                           Mod: bullet47_ita.ap/fg only [V]                                                               Valour-GoH ita.pak bullet47_ita.heat on 47/32, 47/40 [V]
 4  75/18 (Semovente, gun/75mm_m75_18)     75 mm EP hollow charge, about 5.2 kg       the 75/18's main anti-tank round 1942-45; 70-120    Wikipedia "Semovente da 75/18" (80 mm at 500 m) [web];     m7518 (m7518_seq, m7518_seqx2)
                                           Mod: bullet75_ita.ap/fg only [V]           mm by source (figures disagree)                    miniatures.de (120 mm); Valour-GoH bullet75_ita.heat [V]
 5  75/34 (P26/40, gun/75mm_m75_34)        75 mm EP hollow charge                     listed for the 75/34 tank gun, 120 mm              miniatures.de table [web]; Valour-GoH 75mm_m75_34 heat [V]  p40
 6  20 mm Breda 20/65 M35, Scotti          20 mm HE (granata, HE-T) round             AP was used on ground targets, HE on aircraft;      comandosupremo.com / Wikipedia-derived search text [web];  20mm_breda_1935, fiataa35, m15_contraereo, "22"
    (gun/20mm_breda_m35, 20mm_m35,         Mod: bullet20_ita.zenite.ammo:1 is "pattern  HE was the normal AA load                         Valour-GoH ita.pak 20mm_m35 -> bullet20_ita.he + .ap [V];  (any Italian 20 mm AA unit)
    20mm_scotti, _x4)                      ap", the only round [V]                                                                        same gap as filler-audit guns-small OFF 21
 7  114 mm QF 4.5 in howitzer, BT-42       114 mm HEAT (Finnish copy of a German      Finland ordered 2,000, 500 delivered in 1944;       Wikipedia "BT-42" [web]; GoH base 114mm_psvh18 and         bt42 (loads bullet114_fin.fg 24 only)
    (gun/qf45)                             design). Mod: bullet114_fin.fg only [V]    used at Viipuri 1944 with poor results               Project Realism bullet_114x86.fin.heat [V]
```

## 2. WRONG

```
 #  weapon                                 round in the mod, file:line                                  what is wrong                                                   reference
 1  "Nebelwerfer 42" launcher              reactive/nebel42.weapon:11  {speed 105.6} "one third of the   the model has 6 rocket bones (rocket00-05) and the ammo is      Wikipedia "28/32 cm Nebelwerfer 41": six frames, 28 cm Wk
    (entity cannon/nebelwerfer42)          real muzzle velocity 320 m/s"; ammo nebel.fg (83 kg, 28 cm   the 28/32 cm Wurfkoerper (82 / 79 kg), so this is the 28/32 cm  Spreng 82 kg, 32 cm Wk Flamm 79 kg, MV 145 m/s [web];
                                           Spreng) + nebel.incendiary (32 cm Flamm) [V]                  Nebelwerfer 41. 320 m/s is the 21 cm Wgr 42's; the same rounds  model nebelwerfer42.mdl, nebel.weapon:11 [V]
                                                                                                         fired from Wurfrahmen 40 use 145 m/s (nebel.weapon {speed 47.85}).
                                                                                                         Wrong MV for these rounds (flatter, faster arc). [I] identity
 2  40 mm Bofors 36M, Nimrod               shell/bullet40_hun.zenite.heat.ammo:1-7  pattern heat,        a HEAT round for a 40 mm Bofors AA gun; model is a mortar bomb.  Valour-GoH hun.pak 40mm_bofors_36m -> ap + he only [V];
    (gun/40mm_bofors_36m)                  {entity "mortar_ammo"}; nimrod item "bullet40_hun zenite" 80  No such service round found. Absence not confirmed by a source  GoH base and other mods: no 40 mm HEAT [V]
                                           matches zenite / zenite.fg / zenite.heat [V]
 3  37 mm PaK 36, KwK 36, KwK 38(t),       items "bullet37 ger fg" in pak36.def, pak36_ger2.def, pz3e,   the tag set "bullet37 ger fg" also matches                      tag rule PORT-83 [V]; Flak 36/37 fire 37x263B, PaK 36 /
    PaK 35 on sdkfz250_10 / 251_10         pzkpfw38t_b, np_sdkfz250_10, np_sdkfz251_10; gun filling      bullet37.ger.zenite.fg (Flak 36 HE, entity shell_fg_37_flak36);   KwK 36 fire 37x249R (GoH keeps them apart:
    (gun/37mm_pak36, 37mm_kwk36,           "bullet37 ger" [V]                                            the gun filling "bullet37 ger" also accepts Flak 36/37 HE and     bulletger_37 vs bulletger_37_auto) [V]
    37mm_kwk38t, 37mm_pak35)                                                                             AP-HE from boxes. Which file the item spawns is engine order [I]
 4  fillings without a nation tag          20mm_flak38_x4 ("bullet20 zenite"), 20mm_type2 (same),       the gun reloads any nation's round of that calibre: the German  tag match in table.tsv [V]
                                           57mm_type2 ("bullet57": accepts Soviet BR-271, British APDS,  Flakvierling and Japanese Type 2 take Soviet / British 20 mm,
                                           US M86), 47mm_type1 ("bullet47": generic ap / apcr / fg) [V]  the Japanese 57 mm AT gun takes 6-pdr APDS
 5  Brixia M35 infantry weapon             ammo/brixia45.fg.ammo:2-3  tag "ammo ap ... cumulative_tiny   a copy of the rifle AT grenade (model gewehrpanzergranate,       Valour-GoH brixia45_m35 -> brixia45.he [V]; the vehicle
    (rifle/brixia45_m35)                   pierce", {entity "gewehrpanzergranate"} [V]                    AP/HEAT tags) for a 45 mm HE mortar bomb. Unused: no breed      form reactive/brixia45.weapon uses 5cm_grenade_brixia.fg
                                                                                                         carries brixia45_m35 [V]; fix only if revived                   (HE, model brixia_ammo), which is right
```

### 2b. Not available before year X (year sets, kept apart from "never saw service")

```
weapon / unit                round                                  mod year sets             real                                               reference
pak36, pak36_ger2            bullet37.ger.heat (Stielgranate 41)    vehicles_40/41.set tags   designed 1941, produced 1942-1943                  Wikipedia "Stielgranate 41" [web]; pak36.def items [V]
                             loaded 5                               40 and 41 [V]
```

## 3. Doubtful / owner's call

```
 #  weapon                                 round / point                                         why doubtful
 1  Finnish 37 mm Bofors (37mm_bofors)     bullet37_fin.apcr (loaded 1)                           GoH base, Project Realism, Horten: Finnish 37x257 AP + HE only [V]; no Finnish 37 mm APCR found. Not confirmed
 2  Hungarian 40 mm 41M / 42M              bullet40_hun.apcr (turan1, turan1_44: 5)               Valour-GoH: 40mm_41M/42M ap + he only [V]. Not confirmed. (zenite.fg in the tank is plausible: same ammo as the 36M Bofors [I])
 3  Hungarian 75 mm 43M                    bullet75_hun.apcr (turan3, zrinyi1, turan3_vet: 5)     Valour-GoH 43M: apcbc, he, heat [V]. Turan III and Zrinyi I were never mass-produced (Wikipedia "40M Turan") [web]
 4  Hungarian 75 mm 41M / 43M              HEAT absent                                            Valour-GoH carries bullet75_hun_l25.heat (41M) and bullet75_hun.heat (43M) [V]; no web source found
 5  Japanese 57 mm Type 97 (chi-ha57, ke-nu)  bullet57.jap.heat                                   MACE, Valour, Project Realism all carry 57 mm HEAT [V]; service not confirmed (web search refused this query)
 6  Japanese 105 Type 91 / 120 "Type 97"   bullet105.jap.heat (ho-ni2, t91_105m), bullet120.jap.heat (chi-ha120)  105: MACE + Valour carry HEAT [V]; 120: MACE's naval short gun has no HEAT, Valour has [V]. Not confirmed
 7  Japanese 75 mm Type 5 (chi-to, type4_75mm)  bullet75.japl.aphe3 uses {entity "shell_apcr_75"}  APCR model on an APHE file; gun itself prototype only. MACE: ap / aphe / aphe2 / he [V]
 8  Japanese 90 mm Type 97 mortar          only mortar90.fg                                       MACE 90mm_type97 has he, ic, wp [V]; smoke not web-confirmed
 9  5 cm PaK 38 (pak38, pak38_ger2, elite) bullet50.gerl.heat, {entity "mortar_ammo"}, inline blast 1.2  GoH base carries bulletger_50_l60.heat [V]; no 5 cm HEAT found on the web; model is a placeholder
10  10.5 cm leFH 18 / Wespe                bullet105.ger.apc exists, not loaded (lefh18, wespe)    GoH carries bulletger_105.aphe (10.5 cm PzGr) [V]; issue to leFH batteries not web-checked
11  7.5 cm KwK 37 / StuK 37 / K 51        no smoke round                                         GoH 75mm_kwk37 has bulletger_75_l24.sm [V]; minor
12  Skoda 75 mm mountain gun               fires the leIG 18 rounds (bullet75 gerlg)               a round of another gun (Skoda M15 vs leIG 18); speed is set on the weapon, so only model / HEAT choice matter. Not checked in GoH
13  Raketenwerfer 43 "Puppchen"            fires the Panzerschreck rocket (pen 160 on the weapon)  real Puppchen fired its own cased RPzBGr 4312 with the same warhead [I]; penetration class fine
14  Japanese rifle grenadier               only rifle_grenade_at (Type 2 HEAT)                    no HE rifle grenade (Type 91 / 99 from the Type 100 launcher) [I]; owner's call
15  captured T-34 / ZiS-3                  t34_3_fin (BR-365P apcr 5), tacam_t60 / tacam_r2 (apcr 5)  captured Soviet APCR in Finnish / Romanian hands: possible, not confirmed
16  prototypes as units                    Ho-Ri (105mm_type6), Chi-To (75mm_type5), Turan III / Zrinyi I (75mm_43m)  rounds of guns that never reached troops; unit-level, owner's call
```

Also seen, not judged: German k98 rifle grenades ap (70) / ap3 (90) / ap2 (130) match the large
Gewehr-Panzergranate, G.Pzgr 46 and 61 by penetration [I]; no web check. Unused weapon files with
generic fillings: 75mm_lg40, 150mm_sig33_how, 37mm_flak36, 20mm_oerlikon_x2, 57mm_type1, 88mm_type99,
88mm_flak41, 105mm_k18, 128mm_kwk44, 128mm_l61, 150mm_sig33b, werfer42, 5cm_type89.weapon [V].

## 4. Checked and fine (compact)

```
weapon (units)                                   rounds carried                         reference
20 mm KwK 30/38, Flak 38, Flakvierling           ap, apcr (PzGr 40), fg                 GoH bulletger_20_auto ap/apcr/he [V]
28 mm sPzB 41 (sdkfz250_11)                      apcr, fg                               GoH bulletger_28 apcr/he [V]
30 mm MK 103 (kblitz)                            ap, apcr, fg                           GoH bulletger_30_auto apcr/he [V]
37 mm Flak 36/43 (sdkfz7_2, ostwind)             aphe, fg                               GoH bulletger_37_auto ap/he [V]
37 mm PaK 36 / KwK 36 / KwK 38(t)                ap/apcbc, apcr, fg, heat (PaK 36)      GoH bulletger_37 aphe/apcr/he/heat [V] (see WRONG 3, 2b)
50 mm KwK 38 / KwK 39 / PaK 38                   apc, apcr, fg (+heat PaK 38)           GoH 50_l42 / 50_l60 [V] (heat: doubtful 9)
75 mm KwK 37 / StuK 37 / K 51                    apc, fg, Gr 38 HL /A /B /C             GoH 75_l24 [V]
75 mm KwK 40 / StuK 40 / PaK 39 / PaK 40         apcbc, apcr, fg, Gr 38 HL/B, HL/C      GoH 75_l43 [V]
75 mm KwK 42 / StuK 42 (Panther, JgPz IV/70)     apcbc, apcr, fg (no HEAT)              GoH 75_l70 [V]
75 mm Resita (resita)                            German apcbc, apcr, fg                 fired PaK 40 projectiles [I]
75 mm leIG 18                                    gerlg fg, heat                         GoH 75mm_leig18 he/heat [V]
88 mm Flak 18/36/37, KwK 36                      apcbc, apcr, fg, Gr 39 HL              GoH 88_l56 [V]
88 mm KwK 43 / PaK 43                            apcbc, apcr, fg, Gr 39/43 HL           GoH 88_l71 apcbche/he [V]; extras existed [I]
10.5 cm leFH 18 / Wespe / StuH 42                fg, sm, heat (+apc StuH 42)            GoH bulletger_105 [V]
12.8 cm PaK 44 (Jagdtiger, pak44)                apcbc, fg                              GoH bulletger_128 [V]
15 cm sIG 33 / StuH 43 (Brummbaer)               fg, sm, heat                           Wikipedia sIG 33 [web]
17 cm K 18, 21 cm Mrs 18                         fg                                     GoH 170_k18 / 210 he only [V]
38 cm RW 61 (Sturmtiger)                         rocket HE                              GoH [V]
15 cm Nebelwerfer 41, Panzerwerfer 42            Wgr 41 fg, sm                          [I]
Wurfrahmen 40 (sdkfz251_1_stuka), nebel.weapon   28 cm Spreng, 32 cm Flamm, MV 145      Wikipedia 28/32 cm NbW 41 [web]
5 cm leGrW 36, 8 cm GrW 34, 12 cm GrW 42         fg (+sm 8 / 12 cm)                     GoH mortarger_50/80/120 [V]
Panzerschreck, Panzerfaust 30/60/100, Faustpatrone  one HEAT each; pen 140 / 200 on weapon  [I]
Goliath, lunge mine                              charge                                 [I]
Captured T-34/76 (t34_2_ger), T-34/85 (t34_3_ger2)  Soviet rounds                       captured use [I]
Italian 37/40, 90/53, 149/13, 149/40, 210/22     ap/fg, ap/fg, fg, fg, fg               Valour-GoH 37 aphe, 90 apcbc/he, 210 [V]
Italian 75/27 (cannone7527)                      ap, fg (no EP)                         miniatures.de lists no EP for 75/27 [web]
Brixia 45 (vehicle form, brixia45)               HE bomb                                Valour-GoH brixia45.he [V]
Hungarian 105 mm 40/43M (Zrinyi II)              fg, heat                               Valour-GoH bullet105_hun he/heat [V]
Hungarian 20 mm 36M / S18-100                    AP (+fg S18-100)                       Valour-GoH 20mm_solothurn zenite only [V]
Hungarian 44M Buzoganyveto                       HEAT rocket                            [I]
Hungarian Tiger E, Panther G                     German rounds                          [I]
Finnish 76 K/02 (76mm_m1909_fin)                 fg (ap/apbc present, not loaded)       MACE 75mm_kan02 aphe/he [V]
Japanese 20 mm Type 98/2                         ap, fg                                 Valour-GoH ap/he [V] (see WRONG 4)
Japanese 37 mm Type 94/98 (ha-go, chi-ri)        aphe, fg                               MACE / Valour 37 aphe/he [V]
Japanese 47 mm Type 1 (chi-he, chi-ha47, pak47)  aphe, fg                               MACE 47 aphe/he [V]
Japanese 75 mm Type 90 / Type 3 (ho-ni, chi-nu)  aphe, aphe2, fg (no HEAT)              MACE 75_l38 aphe/aphe2/he [V]
Japanese 75 mm Type 99 short / Type 41 mountain  aphe, fg, heat (+wp Type 41)           MACE 75_l18 aphe/he/heat [V]
Japanese 150 mm Type 38 / 96, Type 89            fg (+wp Type 96)                       MACE 150 he/wp [V]
Japanese 150 mm Type 97 mortar, knee mortar      fg                                     MACE mortarjap_150 he, 50 he [V]
Japanese Type 4 AT rocket, 20 / 30 cm rockets    one round each                         Valour-GoH type_4 [V]
```

## Not verified

- Nothing run in the game. Penetration, mass and muzzle velocity were not compared round by round
  (only where a row says so); the filler audits cover HE/HEAT energy.
- Web searches about Japanese and Hungarian ammunition (HEAT "Ta-dan", Turan ammunition) were refused
  by the search tool; those rows stay "not confirmed". Valour-GoH pools rounds per nation and calibre
  (it gives EP to the 75/27 and 75/32, which miniatures.de does not), so it was not used alone for
  MISSING rows.
- Issue dates: sFH 18 Gr 39 Hl/A date not found; KwK 37 Gr 38 HL dates against the 40/41 sets not
  checked.
- Which of two files an ambiguous {item} tag spawns (WRONG 3, Nimrod) depends on engine read order [I].

Scratch: E:\arsenal-tmp\rounds\axis\ (s2_table.js, table.tsv/json, s5_loads.js, s6_goh.js,
goh\goh_guns.txt, s8_modguns.js, refguns.txt, refnames.txt).

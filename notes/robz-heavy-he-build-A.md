# RobZ heavy HE build, worker A: class tags on guns, launchers, ammo and mines (step 1 A)

Date: 2026-12-10. Plan: notes/robz-heavy-he-mines-shrapnel-plan.md (Shared mechanism, points 1, 3, 4).
Data tags only. No blast value, range, speed or other number changed. Not run in the game [T].
Script: E:\arsenal-tmp\wave27\A\apply.js (latin1, one inserted line per file, CRLF kept, lengths checked).
Backups of the 132 originals: E:\RobZ Realism\backups\heavyhe\A\resource\set\stuff\...

## How the tag is written [V code]

- Each file gets ONE added line `{tag "<class>"}` right after its opening `{from ...` / `{weapon_bullet` / `{bullet`
  line, with a dated comment quoting the owner and a "Was:" note.
- `{tag}` is additive: eStuff::ReadKeyword -> m_extraTags.Read (eStuff.cpp:197), eTags::Read never clears unless
  the word `clear` is given, and eTags::Apply adds a name or removes it when it starts with `-` (eTags.cpp:77-137).
  The mod already uses this (bullet280.f674.ammo has two {tag} lines; arl_il2 has "-gun").
- `{from "X"}` copies X's extra tags (eStuff::CopyFrom, eStuff.cpp:154), so derived files inherit the class.
  Derived files were still tagged too (harmless, clearer). The one cross-class case: arl_il2 and arl_mustang
  are `{from "weapon katusha"}`, so they get `-gc_he150` (and arl_mustang `gc_he105`).
- Tags are not read for the text key (desc key uses file-name tags only, eStuff.cpp:128), so names do not change.
- That a blast `stuff` test sees the gun tags is taken from the plan / COMMON [V] (edamageblastwave.cpp:317-319);
  not checked again here.
- shell_super is ADDED; shell_maximum stays on those rounds, so today s scripts behave the same until the
  safetygen classes (worker C) test shell_super first.

## Class rule used

- gc_he105 105-128 mm, gc_he150 149-170 mm, gc_he203 180 mm and up, by calibre of the HE round.
- Rounds in the 129-148 gap or odd rockets follow the filler group already on their ammo [I]:
  katusha (M-13 132 mm, ammo shell_maximum, 4.9 kg) -> gc_he150; lm (Land Mattress, ammo shell_verybig,
  3.18 kg) -> gc_he105.
- shell_super (plan point 1): 280 mm and up, Sturmtiger, Karl, 28/32 cm rockets, bombs. The 300 mm rockets
  (30cm_rocket, m31) count as 28/32 cm class. The 200 mm rocket and 203-210 shells do not (they keep size_maximum).
- Guns of 105+ that fire both HE and AP (128 mm, 122 mm tank guns) are tagged; the tag describes the HE class.

## Files tagged (132)

```
file (under resource/set/stuff/)          calibre (mm)        tag
----------------------------------------  ------------------  ------------------
gun/105mm_40_43m                          105                 gc_he105
gun/105mm_k18                             105                 gc_he105
gun/105mm_l31                             105                 gc_he105
gun/105mm_l31_2                           105                 gc_he105
gun/105mm_m2a1                            105                 gc_he105
gun/105mm_m2a1_2                          105                 gc_he105
gun/105mm_m2a1_2_vet                      105                 gc_he105
gun/105mm_m2a1_vet                        105                 gc_he105
gun/105mm_m4a3                            105                 gc_he105
gun/105mm_m4a3_2                          105                 gc_he105
gun/105mm_stuh42                          105                 gc_he105
gun/105mm_stuh42_vet                      105                 gc_he105
gun/105mm_type6                           105                 gc_he105
gun/105mm_type91                          105                 gc_he105
gun/105mm_type91_2                        105                 gc_he105
gun/114mm_bl45                            114                 gc_he105
gun/114mm_bl45_2                          114                 gc_he105
gun/120mm_l50                             120                 gc_he105
gun/120mm_type97                          120                 gc_he105
gun/122mm_a19s                            122                 gc_he105
gun/122mm_a19s_vet                        122                 gc_he105
gun/122mm_d25                             122                 gc_he105
gun/122mm_d25_elite                       122                 gc_he105
gun/122mm_d25_vet                         122                 gc_he105
gun/122mm_m30                             122                 gc_he105
gun/122mm_m30_2                           122                 gc_he105
gun/122mm_m30s                            122                 gc_he105
gun/122mm_m30s_2                          122                 gc_he105
gun/128mm_kwk44                           128                 gc_he105
gun/128mm_l61                             128                 gc_he105
gun/128mm_pak44                           128                 gc_he105
gun/128mm_pak44_2                         128                 gc_he105
gun/128mm_pak44_vet                       128                 gc_he105
gun/qf45                                  114                 gc_he105
gun/149mm_obice                           149                 gc_he150
gun/149mm_obice_vet                       149                 gc_he150
gun/m149_40                               149                 gc_he150
gun/150mm_sfh18                           150                 gc_he150
gun/150mm_sfh18_2                         150                 gc_he150
gun/150mm_sig33                           150                 gc_he150
gun/150mm_sig33_2                         150                 gc_he150
gun/150mm_sig33a                          150                 gc_he150
gun/150mm_sig33a_2                        150                 gc_he150
gun/150mm_sig33b                          150                 gc_he150
gun/150mm_stuh43                          150                 gc_he150
gun/150mm_type_89                         150                 gc_he150
gun/150mm_type_89_2                       150                 gc_he150
gun/150mm_type38                          150                 gc_he150
gun/150mm_type38_2                        150                 gc_he150
gun/150mm_type96                          150                 gc_he150
gun/150mm_type96_2                        150                 gc_he150
gun/152mm_bl6                             152                 gc_he150
gun/152mm_bl6_2                           152                 gc_he150
gun/152mm_d1                              152                 gc_he150
gun/152mm_d1_2                            152                 gc_he150
gun/152mm_m10t                            152                 gc_he150
gun/152mm_ml20                            152                 gc_he150
gun/152mm_ml20_2                          152                 gc_he150
gun/152mm_ml20a                           152                 gc_he150
gun/152mm_ml20a_2                         152                 gc_he150
gun/152mm_ml20a_2_vet                     152                 gc_he150
gun/152mm_ml20a_vet                       152                 gc_he150
gun/155mm_c17s                            155                 gc_he150
gun/155mm_gpf                             155                 gc_he150
gun/155mm_longtom                         155                 gc_he150
gun/155mm_longtom_2                       155                 gc_he150
gun/155mm_longtom_2_vet                   155                 gc_he150
gun/155mm_longtom_vet                     155                 gc_he150
gun/155mm_m114                            155                 gc_he150
gun/155mm_m114_2                          155                 gc_he150
gun/155mm_m114_2_vet                      155                 gc_he150
gun/155mm_m114_vet                        155                 gc_he150
gun/155mm_m12                             155                 gc_he150
gun/155mm_m12_2                           155                 gc_he150
gun/155mm_m12_2_vet                       155                 gc_he150
gun/155mm_m12_vet                         155                 gc_he150
gun/170mm_kanone_18                       170                 gc_he150
gun/170mm_kanone_18_2                     170                 gc_he150
gun/183mm_bl72                            183                 gc_he203
gun/183mm_bl72_2                          183                 gc_he203
gun/203mm_gun                             203                 gc_he203
gun/203mm_gun_2                           203                 gc_he203
gun/203mm_m115                            203                 gc_he203
gun/203mm_m115_2                          203                 gc_he203
gun/203mm_m115_2_vet                      203                 gc_he203
gun/203mm_m115_vet                        203                 gc_he203
gun/210mm_gun                             210                 gc_he203
gun/210mm_mrs18                           210                 gc_he203
gun/210mm_mrs18_2                         210                 gc_he203
gun/280mm_gun                             280                 gc_he203
gun/280mm_gun_2                           280                 gc_he203
gun/290mm_mortar                          290                 gc_he203
gun/600mm_gun                             600                 gc_he203
reactive/12cm_sgrw42.weapon               120 mortar          gc_he105
reactive/12cm_sgrw42_vet.weapon           120 mortar          gc_he105
reactive/pm38.weapon                      120 mortar          gc_he105
reactive/pm38_vet.weapon                  120 mortar          gc_he105
reactive/4_2_inch_m2.weapon               107 mortar          gc_he105
reactive/4_2_inch_mortar.weapon           107 mortar          gc_he105
reactive/calliope.weapon                  114 rocket          gc_he105
reactive/lm.weapon                        LandMattress [I]    gc_he105
reactive/arl_mustang                      127 HVAR            -gc_he150 gc_he105
reactive/arl_il2                          82 RS-82            -gc_he150 (none)
reactive/katusha.weapon                   132 M-13 [I]        gc_he150
reactive/mortar150.weapon                 150 mortar          gc_he150
reactive/nebel41.weapon                   150 rocket          gc_he150
reactive/panzerwerfer42.weapon            150 rocket          gc_he150
reactive/tulip.weapon                     152 RP-3 head       gc_he150
reactive/tulip1.weapon                    152 RP-3 head       gc_he150
reactive/nebel.weapon                     280/320 rocket      gc_he203
reactive/nebel42.weapon                   280/320 rocket      gc_he203
reactive/swg41.weapon                     280/320 rocket      gc_he203
reactive/wurfrahmen40.weapon              280/320 rocket      gc_he203
reactive/t4_20cm.weapon                   200 rocket          gc_he203
reactive/t4_20cm_elite.weapon             200 rocket          gc_he203
reactive/t4_30cm.weapon                   300 rocket          gc_he203
reactive/bm31.weapon                      300 M-31            gc_he203
reactive/380mm_rw61.weapon                380 Sturmtiger      gc_he203
reactive/380mm_rw61_2.weapon              380 Sturmtiger      gc_he203
shell/bullet280.f674.ammo                 280                 shell_super
shell/bullet280.f674k.ammo                280                 shell_super
shell/bullet290.ammo                      290 Petard          shell_super
shell/bullet600.60cm_heavy.ammo           600 Karl            shell_super
shell/bullet600.60cm_light.ammo           600 Karl            shell_super
reactive/sturmtiger.ammo                  380                 shell_super
reactive/nebel.fg.ammo                    280 rocket          shell_super
reactive/30cm_rocket.ammo                 300 rocket          shell_super
reactive/m31.ammo                         300 rocket          shell_super
bombing/air_bombju87.ammo                 SC 250 bomb         shell_super
bombing/air_bomb_500lb.ammo               500 lb bomb         shell_super
bombing/air_new_bomb.ammo                 SC 250 bomb         shell_super
explosive/antitank.mine                   AT mine 4 kg TNT    mine_heavy
```

## Mines (plan point 3)

- The mod has ONE AT mine item: set/stuff/explosive/antitank.mine (tags antitank, mine; every AT miner breed
  gives "mine antitank"). Generic 4 kg TNT (its own comment: Teller 5.5, TM-41 4, M1A1 2.7, TM-35 2.8 kg)
  -> mine_heavy. There is no separate Teller 35/42/43, Riegel 43, TM-41, US M1 or Hawkins file, so no
  mine_light is given anywhere. A mine_light needs a new mine item first (owner call).
- s_mine.antipersonnel.mine: AP mine, not tagged.
- type99at.grenade (entity mine_antitank_jap): a thrown magnetic charge (pattern grenade_at), not tagged.
- Vanilla-only set/stuff/explosive/mine_antitank_jap (not in the mod, 50 E): untagged; worker F fallback applies.

## Not tagged, and why (for the coordinator)

- Plane bombs: planes drop through VANILLA weapons bomb_dropper (a6m_m21_86, p-51mustang, single copies) and
  bomb_dropper_il2 (il-2), which fill vanilla ammo air_bomb (50 kg, E 25) and air_bomb_il2 (E 20). None of
  these files is in the mod, so no gun tag; blasts from plane bombs use the plan s energy fallback. To tag
  them, add mod copies set/stuff/bombing/bomb_dropper and bomb_dropper_il2 (vanilla text plus
  `{tag "gc_he203"}`) - a new-file decision for the owner. The mod s own bomb ammo (air_bombju87,
  air_bomb_500lb, air_new_bomb) got shell_super.
- Do NOT tag vanilla air_bomb.ammo via a mod copy: artillery_explosion_240/_mega and mortar_explosion(_60)
  are `{from "air_bomb"}` and would inherit the tag.
- goliath.ammo (100 kg charge, shell_maximum): fired by vanilla goliath.weapon (not in mod); not named in
  point 1, so no shell_super and no gun tag. Owner call.
- 600mm_gun fills "bullet600": that matches the mod s 60cm_heavy / 60cm_light AND vanilla bullet600.ammo
  (no shell_super, E 90). Which one loads is not checked [T].
- buzoganyveto / buzoganyveto2 (215 mm HEAT rocket, ammo cumulative pierce): not HE, not tagged.
- nebel.incendiary.ammo (32 cm Flamm, burster 1.2): not HE, no shell_super.
- nebel42.ammo (21 cm, shell_maximum) and 20cm_rocket.ammo: below 280, no shell_super.
- artillery_explosion_240.ammo (off-map 240 mm, no class): below 280, untouched.
- werfer42.weapon (fills vanilla mortar.fg, E 2, no longer used by mod mortars), 125mm_ampulomet (incendiary),
  rockets and mortars below 105: no tag.
- Vanilla-only guns 150mm_sig33_how and 305mm_gun: no mod unit uses them; not added.

## Checks

- 132 files, each +1 line, byte length = old + line + CRLF; no other byte changed (git diff: 132 insertions).
- ialint (tools/ialint, mod + game): 8 findings, none in set/stuff (all older, in interaction_entity).
- No alert added: data tags only, no script.
- No new include needed. No file outside the brief touched.

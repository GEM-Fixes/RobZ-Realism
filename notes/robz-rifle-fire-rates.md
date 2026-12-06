# RobZ Realism: rifle fire rates (shot time, reload, history, interim timings)

Owner, 2026-12-05: "store this as a note. For now just move all bolts actions to 1.4 seconds except the lee enfield.
Adjust for veteran appropriately. Adjust snipers to the similar rifles. SKS and johnson to 0.4 fire rate. Then
recalculate the rifle firepower and apply the pricing table. Show me firepower and price of an array of german squads"

Source study: job riflerate, 2026-12-05 (read only, E:\arsenal-tmp\wave23\riflerate.records.md). Interim change:
job boltprice, 2026-12-05 (build/boltprice/boltprice.js). Tree: robz realism mod 1.31.0, paths under
resource/set/stuff/rifle/ unless named. Tags: [V] read in data or engine code, [I] inferred, [H] historical
source, [T] needs an in-game test. Everything changed by job boltprice is [T] until timed in game.

Contents
  1. How the engine times a shot
  2. Historical sources
  3. Fire rates by firing type, as they were on
     2026-12-05 before job boltprice (with historical bands, verdicts and suggested timings)
  4. Inconsistencies found
  5. Suggested historical timings (kept for later, not applied)
  6. Interim timings applied 2026-12-05 (job boltprice)

## 1. How the engine times a shot

- recoveryTime t (s): time between two shots inside one magazine. eAmmo::OnShot sets the next-shot time to
  now + params->recoveryTime (game/entity/eWeaponAmmo.cpp:293-306). Nothing scales it: no skill, no veterancy, no
  stance. It is per ammo only if a {parameters} block sets it (none of the rifles do).
- ("recoveryTime" r(N)) = recoveryTime 60 / N (properties/robz/weapon.inc:73-75): N is rounds per minute.
- rechargeTime R (s): one timer per reload, the whole magazine / clip set at once (eAmmo::StartTimer,
  eWeaponAmmo.cpp:440-452). Shortened by the soldier's veterancy rank: R x (1 - weapon_reload). set/ability/
  veterancy.set: lvl_1 0.05, lvl_2 0.10, lvl_3 0.15, lvl_4 0.20, lvl_5 0.25. Vehicles use crew efficiency instead.
- weapon_skill (veterancy +1..+3) and the perk level ("rifle" lvl_N) move only the accuracy table row
  (eAbility_Weapon.cpp:86-125: accuracy per stand / squat / crawl / cover). They never touch t or R.
  So skill level does NOT scale fire rate; only the reload gets up to 25 % faster. No skill level makes a rifle
  slower; every rifle is already at or above the historical rapid rate at level 1 (section 3), so "well trained"
  needs no skill mapping: the base rate is already a trained (or better) rate.
- burst {short n dev}{long n dev}: shots per AI trigger pull, n +/- dev at random (eWeapon.cpp:27-33, 185-219).
  Bolt rifles 1/1; semi-autos 1/1 via ("sa_zeroing") (.presets:6-11); carbines and auto rifles 2-3 / 3-5.
  The pause between AI bursts is set by the AI fire loop, not by a key: not measured [T].
- {Automatic}: the weapon keeps cycling recoveryTime while the trigger is held (eWeapon.cpp:217-223).
- Bolt animation tags bolt_rNNN (set/interaction_entity/human.inc:1850-1871, 2235-2370) only pick an animation
  speed that ends before the next shot; they do not gate firing [I from the comments].
- Aimed shot (ability aimedshot, set/ability/aimedshot.set) and snipers' {special {mode aim}{PrepareTime 3.5}}
  are a separate player-ordered mode, not the normal cycle.

Formulas used in the tables:
  rpmM  = 60 / t                          aimed rounds per minute inside a magazine
  rpmS  = 60 x mag / (mag x t + R)        sustained, reloads included, regular soldier [I: reload counted after
                                          the last shot's recovery]; L5 = same with R x 0.75 (veterancy lvl_5)
  hist  = rounds per minute, rapid aimed fire, trained soldier, reloads included (all historical figures are
          per minute of fire with reloading); s/sh = 60 / hist = historical seconds per aimed shot incl. reload
  verdict: rpmS against hist band: ACCURATE within band +/- 15 %, TOO FAST above hi x 1.15, TOO SLOW below
          lo x 0.85. Auto weapons: cyclic 60/t against the historical cyclic, sustained marked [T].
  sugT / sugR = recoveryTime / rechargeTime that give the band's top ("well trained, rapid") as rpmS:
          sugT = 60 / target - sugR / mag. sugR = a realistic reload [I]: stripper clip 5 rds 5 s, two clips 6 s,
          en-bloc 3 s, box magazine 4 s, single rounds (scope blocks the clip guide) 2 s per round.
  Caveat [T]: the in-game rate is a ceiling. Real cadence = t plus any AI re-aim / target pause; measure one
  rifleman firing at a static target for 60 s before applying changes.

## 2. Historical sources

S1  Musketry Regulations Part I 1909 (1912 reprint), Practice 22 rapid fire: 15 aimed rounds in 1 min at 300 yd,
    4 in the magazine then 5-round clips (the "mad minute"); records 36 hits (Wallingford 1908), 38 (Snoxall,
    disputed). Lee-Enfield. [H strong] en.wikipedia.org/wiki/Mad_minute, lee-enfield.org (the mad minute)
S2  FM 23-6 (1942, US rifle M1917): a well-trained soldier 10 to 15 shots per minute; same drill for M1903.
    [H strong for US bolt rifles] FM 23-6 1942 (archive.org FM23-61943)
S3  FM 23-5 (M1 rifle; 1951 and 1965 editions, superseding 30 Jul 1943): trained rifleman 16 to 24 aimed rounds
    per minute. [H strong] archive.org FM 23-5 1951; ibiblio FM 23-5 1943
S4  FM 23-15 (BAR M1918A2, 1940 / 1943): cyclic slow ~350, normal ~550 (other refs 300-450 / 500-650); most
    effective 120-150 rpm; sustained 40-60 rpm. [H strong] archive.org Fm23-15; patcosta.com FM 23-15 1943
S5  US Intelligence Bulletin 1944 (Lone Sentry): MP 43 semi-automatic 40-50 rds/min. [H medium]
S6  Arisaka Type 99: practical 15, max 30 rpm (quartermastersection.com); Type 38 10-15 (Wikipedia). [H weak]
S7  Steyr M95: practical 15 rpm (quartermastersection.com); straight-pull + en-bloc reputed faster. [H weak]
S8  Soviet: Mosin 91/30 practical 10 rpm, SVT-40 20-25 rpm, SKS 35-40 rpm (figures as quoted from Soviet
    manuals in secondary refs: historyrise.com SVT-40 20-25, Mosin 10-15; manual text not fetched). [H weak]
S9  G43: 30-40 rpm in one secondary ref; owner brief 20-30. Band used 20-30. [H weak]
S10 FG 42: cyclic FG42/1 ~750-900, FG42/2 ~600-750 (quartermastersection.com); StG 44 / MP 43: cyclic 500-600,
    practical auto ~100 (Wikipedia, IMFDB). Johnson M1941 LMG: cyclic adjustable 300-900 [H medium / weak]
S11 M1 / M1A1 carbine: semi-automatic only (TM 9-1276); M2 / M3 select-fire cyclic 750-775. Aimed semi rate
    40-60 (no manual figure found; Wikipedia cites more). [H medium for the mode, weak for the rate]
S12 Kar 98k and other Mauser-system rifles (ZB vz.24, FEG 43M), Carcano: 10-15 aimed rpm in general references;
    no manual figure found; Carcano and FEG by analogy. [H weak / I]
Scoped bolt rifles: M1903A4 and Mosin PU scopes sit over the action and block stripper clips (single-round
loading) -> 8-10 rpm [I]; Type 97 scope is offset to keep clip loading [I]; No.4 (T) loading not confirmed [I].

## 3. Fire rates by firing type, before job boltprice (2026-12-05)

Columns: mag = rounds per load; load = how it loads; t = recoveryTime s; R = rechargeTime s; rpmM, rpmS, L5 as in
section 1; hist = historical band rpm; s/sh = historical s per aimed shot (incl. reload); sugT / sugR = proposed keys.
Tier: rif low / med / high / vet = rifles tables, carb = carbines, auto = auto_rifle, snipers
(set/multiplayer/units/price_model.inc:107-128, 308-354, 423-486). Armies: axm = axis_minor. "none" = no mp breed.
Values in this section are the state before job boltprice. Section 6 lists what changed.

### Bolt action and straight-pull (rifles, carbines)

    item                    tier     mag load        t  rpmM    R  rpmS    L5   hist     s/sh  verdict   sugT sugR
    mauzer                  rif low    5 clip     1.40  42.9  7.5  20.7  23.8  10-15  4.0-6.0  TOO FAST  3.00    5
    mauzer_vet              rif vet    5 clip     1.05  57.1  7.5  23.5  27.6  10-15  4.0-6.0  TOO FAST  3.00    5
    zb_24rifle              rif low    5 clip     2.20  27.3    6  17.6  19.4  10-15  4.0-6.0  TOO FAST  3.00    5
    feg_35m                 rif low    5 en-bloc  2.20  27.3    6  17.6  19.4  10-15  4.0-6.0  TOO FAST  3.20    4
    feg_43m                 rif low    5 clip     2.20  27.3    6  17.6  19.4  10-15  4.0-6.0  TOO FAST  3.00    5
    mannlicher_m1895        rif low    5 en-bloc  2.20  27.3    6  17.6  19.4  15-20  3.0-4.0  ACCURATE  2.75    3
    carcano_m91             rif low    6 en-bloc  2.20  27.3    6  18.7  20.3  10-15  4.0-6.0  TOO FAST  3.50    3
    m91_carcano             -          6 en-bloc  2.20  27.3    6  18.7  20.3  10-15  4.0-6.0  TOO FAST  3.50    3
    m38_carcano             rif low    6 en-bloc  2.20  27.3    6  18.7  20.3  10-15  4.0-6.0  TOO FAST  3.50    3
    m9138_carcano           rif low    6 en-bloc  2.20  27.3    6  18.7  20.3  10-15  4.0-6.0  TOO FAST  3.50    3
    mosin                   rif low    5 clip     1.40  42.9  7.5  20.7  23.8  10-12  5.0-6.0  TOO FAST  4.00    5
    mosin_vet               rif vet    5 clip     1.05  57.1  7.5  23.5  27.6  10-12  5.0-6.0  TOO FAST  4.00    5
    mosin_fin               rif low    5 clip     2.20  27.3    6  17.6  19.4  10-12  5.0-6.0  TOO FAST  4.00    5
    mosin_fin_vet           rif vet    5 clip     1.65  36.4    6  21.1  23.5  10-12  5.0-6.0  TOO FAST  4.00    5
    m1903                   rif low    5 clip     2.20  27.3    6  17.6  19.4  10-15  4.0-6.0  TOO FAST  3.00    5
    m1903_vet               rif vet    5 clip     1.65  36.4    6  21.1  23.5  10-15  4.0-6.0  TOO FAST  3.00    5
    type38rifle             rif low    5 clip     2.20  27.3    6  17.6  19.4  10-15  4.0-6.0  TOO FAST  3.00    5
    type38rifle_vet         rif vet    5 clip     1.65  36.4    6  21.1  23.5  10-15  4.0-6.0  TOO FAST  3.00    5
    type38rifle_bayonet     rif low    5 clip     2.20  27.3    6  17.6  19.4  10-15  4.0-6.0  TOO FAST  3.00    5
    type38rifle_bayonet_vet rif vet    5 clip     1.65  36.4    6  21.1  23.5  10-15  4.0-6.0  TOO FAST  3.00    5
    type99rifle             rif low    5 clip     1.40  42.9  7.5  20.7  23.8  10-15  4.0-6.0  TOO FAST  3.00    5
    type99rifle_vet         rif vet    5 clip     1.05  57.1  7.5  23.5  27.6  10-15  4.0-6.0  TOO FAST  3.00    5
    type99rifle_bayonet     rif low    5 clip     1.40  42.9  7.5  20.7  23.8  10-15  4.0-6.0  TOO FAST  3.00    5
    type99rifle_bayonet_vet rif vet    5 clip     1.05  57.1  7.5  23.5  27.6  10-15  4.0-6.0  TOO FAST  3.00    5
    type2rifle              rif low    5 clip     2.20  27.3    6  17.6  19.4  10-15  4.0-6.0  TOO FAST  3.00    5
    type2rifle_vet          rif vet    5 clip     1.65  36.4    6  21.1  23.5  10-15  4.0-6.0  TOO FAST  3.00    5
    type44_carbine          carb low   5 clip     2.20  27.3    6  17.6  19.4  10-15  4.0-6.0  TOO FAST  3.00    5
    em3                     rif med   10 2 clips  1.00  60.0  7.5  34.3  38.4  15-20  3.0-4.0  TOO FAST  2.40    6
    em3_vet                 rif vet   10 2 clips  0.75  80.0  7.5  40.0  45.7  15-20  3.0-4.0  TOO FAST  2.40    6
    de_lisle                rif med    7 box      0.60 100.0    6  41.2  48.3  15-20  3.0-4.0  TOO FAST  2.75    4

### Semi-automatic

    item                    tier     mag load        t  rpmM    R  rpmS    L5   hist     s/sh  verdict   sugT sugR
    garand                  rif high   8 en-bloc  0.40 150.0    6  52.2  62.3  16-24  2.5-3.8  TOO FAST  2.15    3
    type_4_rifle            rif high  10 2 clips  0.40 150.0   10  42.9  52.2  16-24  2.5-3.8  TOO FAST  1.90    6
    johnson                 rif high  10 2 clips  0.60 100.0    7  46.2  53.3  16-24  2.5-3.8  TOO FAST  1.90    6
    svt40                   rif high  10 box      0.40 150.0  4.5  70.6  81.4  20-25  2.4-3.0  TOO FAST  2.00    4
    g43                     rif high  10 box      0.40 150.0  4.5  70.6  81.4  20-30  2.0-3.0  TOO FAST  2.00    4
    g41                     rif high  10 2 clips  0.40 150.0  7.5  52.2  62.3  20-30  2.0-3.0  TOO FAST  1.80    6
    g41b                    -         10 box      0.40 150.0  4.5  70.6  81.4  20-30  2.0-3.0  TOO FAST  2.00    4
    sks                     ?         10 clip     0.60 100.0  4.5  57.1  64.0  35-40  1.5-1.7  TOO FAST  1.30    4
    scottix                 rif high   6 en-bloc  1.20  50.0    6  27.3  30.8  20-25  2.4-3.0  ACCURATE  1.90    3
    vsg                     carb low  30 box      0.40 150.0  4.5 109.1 117.1  20-30  2.0-3.0  TOO FAST  2.25    4
    m1_carbine              carb low  15 box      0.12 500.0  4.5 142.9 173.9  40-60  1.0-1.5  TOO FAST  1.15    3
    m1a1_carbine            carb low  15 box      0.12 500.0  4.5 142.9 173.9  40-60  1.0-1.5  TOO FAST  1.15    3

### Scoped / sniper (bolt and semi)

    item                    tier     mag load        t  rpmM    R  rpmS    L5   hist     s/sh  verdict   sugT sugR
    mauzer_s                snipers    5 clip     1.40  42.9  7.5  20.7  23.8   8-12  5.0-7.5  TOO FAST  4.00    5
    mauzer_s_vet            snipers    5 clip     1.05  57.1  7.5  23.5  27.6   8-12  5.0-7.5  TOO FAST  4.00    5
    mosin_s                 snipers    5 single   1.40  42.9  7.5  20.7  23.8   8-10  6.0-7.5  TOO FAST  4.00   10
    mosin_s_vet             snipers    5 single   1.05  57.1  7.5  23.5  27.6   8-10  6.0-7.5  TOO FAST  4.00   10
    mosin_s_elite           snipers    5 single   0.84  71.4  7.5  25.6  30.5   8-10  6.0-7.5  TOO FAST  4.00   10
    mosin_s_fin             snipers    5 single   1.40  42.9  7.5  20.7  23.8   8-10  6.0-7.5  TOO FAST  4.00   10
    m1903a4                 snipers    5 single   1.40  42.9  7.5  20.7  23.8   8-10  6.0-7.5  TOO FAST  4.00   10
    m1903a4_vet             snipers    5 single   1.05  57.1  7.5  23.5  27.6   8-10  6.0-7.5  TOO FAST  4.00   10
    em2                     snipers   10 single?  1.00  60.0  7.5  34.3  38.4  10-15  4.0-6.0  TOO FAST  3.20    8
    em2_vet                 snipers   10 single?  0.75  80.0  7.5  40.0  45.7  10-15  4.0-6.0  TOO FAST  3.20    8
    type97sniper            snipers    5 clip     1.40  42.9  7.5  20.7  23.8  10-15  4.0-6.0  TOO FAST  3.00    5
    type99sniper            snipers    5 clip     1.40  42.9  7.5  20.7  23.8  10-15  4.0-6.0  TOO FAST  3.00    5
    carcano_m91_scoped      snipers    6 en-bloc  1.40  42.9  7.5  22.6  25.7  10-15  4.0-6.0  TOO FAST  3.50    3
    zb24_s                  snipers    5 clip     1.40  42.9  7.5  20.7  23.8  10-15  4.0-6.0  TOO FAST  3.00    5
    svt40_s                 snipers   10 box      0.40 150.0  4.5  70.6  81.4  20-25  2.4-3.0  TOO FAST  2.00    4
    svt40_s_vet             snipers   10 box      0.30 200.0  4.5  80.0  94.1  20-25  2.4-3.0  TOO FAST  2.00    4
    g43_scope               snipers   10 box      0.40 150.0  4.5  70.6  81.4  20-30  2.0-3.0  TOO FAST  2.00    4

### Automatic and select-fire (auto rifles, assault rifles, M2/M3 carbines)

    item                tier      mag      t  cyc    R  rpmS     hCyc    hSus  cyc verdict sus verdict 
    bar_rifle           auto med   20 0.0923  650  4.5   189  500-650 120-150  ACCURATE    TOO FAST [T]
    fg42_rifle          auto high  20 0.0800  750    5   182  600-900 120-150  ACCURATE    TOO FAST [T]
    fg42_sc             auto high  20 0.0800  750    5   182  600-900 120-150  ACCURATE    TOO FAST [T]
    johnson_m1941_rifle rif high   20 0.0667  900    5   189  300-900 120-150  ACCURATE    TOO FAST [T]
    m2_carbine          carb med   30 0.0774  775  4.5   264  750-775 100-150  ACCURATE    TOO FAST [T]
    m3_carbine          carb high  30 0.0774  775  4.5   264  750-775 100-150  ACCURATE    TOO FAST [T]
    mkb42               carb high  30 0.1200  500  4.5   222  500-600  40-100  ACCURATE    TOO FAST [T]
    mp43                carb high  30 0.1200  500  4.5   222  500-600  40-100  ACCURATE    TOO FAST [T]
    sg44                carb high  30 0.1200  500  4.5   222  500-600  40-100  ACCURATE    TOO FAST [T]
    sg44_scope          -          30 0.1200  500  4.5   222  500-600  40-100  ACCURATE    TOO FAST [T]
    sg44b               -          30 0.1200  500  4.5   222  500-600  40-100  ACCURATE    TOO FAST [T]

## 4. Inconsistencies found (riflerate, before job boltprice)

1. Same real rifle, different timing: type99rifle 1.4 / 7.5 against type2rifle (Type 99 paratrooper takedown)
   2.2 / 6; mosin 1.4 / 7.5 against mosin_fin (M39, same action) 2.2 / 6; mauzer 1.4 against zb_24rifle and
   feg_43m (both Mauser 98 actions) 2.2; type38rifle 2.2 against type97sniper (Type 38 base) 1.4.
2. Scoped faster than plain: carcano_m91_scoped, zb24_s, mosin_s_fin, type97sniper, m1903a4 all 1.4 against
   2.2 for the plain rifle. History is the reverse for M1903A4 and Mosin PU (single-round loading).
3. Mosin is in the fast group (1.4) though history makes it the slowest bolt rifle (S8: 10 rpm); Lee-Enfield
   1.0 is fastest, which history supports.
4. M1 / M1A1 carbine carry {Automatic}, r(500) and AI bursts 2 / 5 (m1_carbine:8-17, 30): a semi-only weapon
   fires 500 rpm bursts; 143 rpm sustained against 40-60.
5. de_lisle: a bolt-action carbine with {Automatic}, tag autorifle and 0.6 s (100 rpm in the magazine).
6. feg_43m has tag autorifle next to tag bolt (feg_43m:3, 8).
7. scottix: {Automatic} with long burst 5 (scottix:13-16) and healthDamage 200; rate itself (1.2 s) is fine.
8. johnson_m1941_rifle is the Johnson LMG (20 rds, 900 rpm bursts) but priced in rifles high.
9. sks is in no price tier (falls to rifles "undetermined" as medium); zb_24rifle {filling ... 5 5} carries a
   maximum of 5 rounds where other rifles carry 30 (zb_24rifle:3) [I: check whether intended].
10. type_4_rifle reload 10 s for two clips against 6 s for the Garand's en-bloc and 7 for the Johnson.
11. Bolt-tag note: the 1.65 s vet rifles use the bolt_r140 animation (no 1.65 class, human.inc:1850); cosmetic.

Still open after job boltprice: 2 (scoped faster than plain is gone for the bolt rifles, since both are now
1.4 s; the M1903A4 / Mosin PU single loading is still not modelled), 3 (Mosin in the fast group), 4 (M1 carbine
{Automatic}), 6, 7, 8, 9 (sks price tier), 10. Closed: 1 (same action, same timing, except Lee-Enfield), 5 (de_lisle
single shots at 1.4 s), 11 (vet classes now bolt_r105).

## 5. Suggested historical timings (kept for later, not applied)

1. Every rifle fires faster than a well trained soldier firing rapidly; only Steyr M95 and Scotti are inside the
   band. Bolt rifles run +17 % (2.2 s group) to +38 % (1.4 s group) over the top of the band, semi-autos 2-3 x.
2. Skill does not change shot time (only reload, up to -25 % at lvl_5), so match history through recoveryTime
   and rechargeTime per item (sugT / sugR), then a 60 s in-game timing test [T] before applying.
3. Bolt rifles: Lee-Enfield 2.4 / 6, Mauser-family / Springfield / Arisaka 3.0 / 5, Carcano 3.5 / 3, Steyr M95
   2.75 / 3, Mosin 4.0 / 5; this keeps the historical order (Enfield > Mauser group > Mosin). _vet x0.75 kept.
4. Semi-autos: Garand 2.15 / 3, SVT-40 and G43 2.0 / 4, SKS 1.3 / 4; M1 carbine: drop {Automatic} and bursts,
   t 1.15 / R 3. Snipers: no faster than their plain rifle; single-loaded M1903A4 / Mosin PU 4.0 / 10.
5. Auto weapons: cyclic already matches (keep t); judge the sustained rate after an in-game burst test.

The sugT / sugR columns of section 3 hold the per-item values. Apply only after the 60 s in-game timing
test of section 6 has shown how much the AI re-aim pause adds to the shot time.

## 6. Interim timings applied 2026-12-05 (job boltprice)

Rule (owner order above): every bolt action at 1.4 s except the Lee-Enfield family (em3 1.0 / em3_vet 0.75 and
the scoped em2 1.0 / em2_vet 0.75 stay); veteran items x0.75 = 1.05 s; snipers take the timing of their plain rifle
(1.4 s, vets 1.05 s); SKS and Johnson M1941 rifle 0.4 s. Only recoveryTime changed: reload (rechargeTime) and
magazine sizes are unchanged. Each changed file carries the owner quote and a "(boltprice)" comment. [T]

    item                      was     now   bolt class          reload R (s)  mag
    zb_24rifle                2.2     1.4   bolt_r220 -> r140   6             5
    feg_35m                   2.2     1.4   bolt_r220 -> r140   6             5
    feg_43m                   2.2     1.4   bolt_r220 -> r140   6             5
    mannlicher_m1895          2.2     1.4   bolt_r220 -> r140   6             5
    carcano_m91               2.2     1.4   bolt_r220 -> r140   6             6
    m91_carcano               2.2     1.4   bolt_r220 -> r140   6             6
    m38_carcano               2.2     1.4   bolt_r220 -> r140   6             6
    m9138_carcano             2.2     1.4   bolt_r220 -> r140   6             6
    mosin_fin                 2.2     1.4   bolt_r220 -> r140   6             5
    m1903                     2.2     1.4   bolt_r220 -> r140   6             5
    type38rifle               2.2     1.4   bolt_r220 -> r140   6             5
    type38rifle_bayonet       2.2     1.4   bolt_r220 -> r140   6             5
    type2rifle                2.2     1.4   bolt_r220 -> r140   6             5
    type44_carbine            2.2     1.4   bolt_r220 -> r140   6             5
    mosin_fin_vet             1.65    1.05  bolt_r140 -> r105   6             5
    m1903_vet                 1.65    1.05  bolt_r140 -> r105   6             5
    type2rifle_vet            1.65    1.05  bolt_r140 -> r105   6             5
    type38rifle_vet           1.65    1.05  bolt_r140 -> r105   6             5
    type38rifle_bayonet_vet   1.65    1.05  bolt_r140 -> r105   6             5
    de_lisle                  0.6     1.4   none (see note)     6             7
    sniper/mosin_s_elite      0.84    1.05  bolt_r084 -> r105   7.5           5
    sks                       0.60    0.4   -                   4.5           10
    johnson                   0.60    0.4   -                   7             10

Notes on the table:
- The 2.2 s items inherited 2.2 from rifle.pattern; they now set {recoveryTime 1.4} on the item.
- de_lisle: {Automatic} is commented out (single shots, it is a bolt action). Its tag "autorifle" is kept (no script
  reads it); no bolt animation class was added. Open: add bolt_r140 after an in-game look [T].
- johnson = Johnson M1941 rifle. johnson_m1941_rifle (the Johnson LMG, r(900)) and mgun/johnson_m1941 are unchanged.

Unchanged on purpose:
- Already 1.4 / 1.05: mauzer, mosin, type99rifle, type99rifle_bayonet and their _vet items.
- Lee-Enfield family: em3 1.0, em3_vet 0.75; scoped em2 1.0, em2_vet 0.75.
- Snipers: every other scoped bolt rifle is already 1.4 (sniper/sniper_rifle.pattern or own line), vets 1.05.
  Vanilla-only type99rifle_s and sniper/g41 inherit the mod sniper_rifle.pattern 1.4.
- Scoped semi-autos svt40_s 0.4 / svt40_s_vet 0.3 and g43_scope 0.4 (their plain rifles are 0.4).
- Rifle grenade launchers (rifle_grenade.pattern 2.2: em3_mark1, k98_gewehrgranat, garand_grenade,
  type99rifle_at, type99rifle_he), M1 carbines, all automatic weapons, the AT rifles.

Reload values (rechargeTime, unchanged): 2.2 group from rifle.pattern 6; mauzer, mosin, type99rifle (and _bayonet)
7.5; em3 7.5; de_lisle 6; snipers (pattern), m1903a4, em2 7.5; sks 4.5; johnson 7; g43 / svt40 4.5; garand 6;
g41 7.5; type_4_rifle 10. The 1.4 s items that came from 2.2 keep reload 6, so they now sustain slightly more than
the Mauser (60 x 5 / (5 x 1.4 + 6) = 23.1 rpm against 20.7 for the Mauser at 7.5) [I]. Carcanos (6 rounds):
25.0 rpm.

Sustained rates after the change (rpmS, regular soldier, formula of section 1) [I]:
    1.4 s group, reload 6, 5 rounds   23.1 rpm     vets 1.05 s   26.7 rpm
    sks 0.4 s, reload 4.5, 10 rounds  70.6 rpm     johnson 0.4 s, reload 7, 10 rounds  54.5 rpm
    de_lisle 1.4 s, reload 6, 7 rds   26.6 rpm     mosin_s_elite 1.05 s, reload 7.5    23.5 rpm

Firepower and price follow-up: robz-price-model-current.md (rifle MP tables, rule B) and BALANCE.md.
Game checks: robz-open-items.md (time one rifleman for 60 s per changed group).

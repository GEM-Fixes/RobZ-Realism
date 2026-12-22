# RobZ ammunition load counts (AP and HEAT on the HE scale)

Built 2026-12-04 by job "loadgate B1" (generator and its table: E:\arsenal-tmp\wave23\loadgate\b1\b1gen.js, b1-table.json).
Owner, 2026-12-04: "make sure heat and ap rounds have a realistic ammo load and scales with the he system well".

## What the count is

- The load gates and the cook-off and fire ladders read explosive_amount: the sum, over every carried item,
  of count x the energy of every blastwave layer of the round (eIA_GameEntity.cpp GetExplosiveAmount) [V].
- A layer with area 0 0 does nothing at the target (edamageblastwave.cpp GetDamageAt) [V code] but is counted.
- Rule: an AP, APHE or HEAT round counts what an HE shell of the same real explosive counts on the HE line,
  count = 8.39 x kg^0.49 (fit over 116 HE shells). Solid shot, APCR and bursters under 10 g: 0.
- Only the dead layer moves: shell/.presets AP macros (ap, us, rus, ger, jap) dead layer set to 0; each round under
  its target gets one generated layer {damage add blastwave {energy add} {area 0 0}} marked "loadgate B1".
- No negative layers: a round whose live layers count more than its target keeps them (residual > 0).
- HE, mortar, rocket, grenade, mine, smoke, WP, canister and shrapnel rounds are not changed.
- Tags: [H] historical figure, [E] estimate. kg = filler (burster or shaped charge), not propellant.

## Table

live = count of the layers that act at the target (unchanged). now = live + generated layer. residual = now - target.
defs = vehicle and gun defs that carry the round.

| round (set/stuff/...)                        | type      | kg     | src  | before  | now    | residual  | defs  |
|----------------------------------------------|-----------|--------|------|---------|--------|-----------|-------|
| bazooka/bazooka.ammo                         | heat      | 0.23   | H    | 1       | 4.08   | 0         | 5     |
| bazooka/panzershreck.ammo                    | heat      | 0.662  | H    | 1       | 6.85   | 0         | 2     |
| missile/buzoganyveto215.ammo                 | heat      | 4.2    | H    | 15      | 15     | -1.95     | 2     |
| shell/bullet100.rus.aphe.ammo                | aphe      | 0.065  | E    | 3.4     | 2.2    | 0         | 1     |
| shell/bullet100.rus.aphebc.ammo              | aphe      | 0.065  | E    | 3.4     | 2.2    | 0         | 8     |
| shell/bullet105.ger.apc.ammo                 | aphe      | 0.074  | E    | 3.4     | 2.34   | 0         | 2     |
| shell/bullet105.ger.heat.ammo                | heat      | 2.359  | H    | 7.7     | 12.78  | 0         | 6     |
| shell/bullet105.jap.heat.ammo                | heat      | 2      | H    | 7.7     | 11.78  | 0         | 2     |
| shell/bullet105.japl.aphe.ammo               | aphe      | 0.185  | E    | 3.4     | 3.67   | 0         | 2     |
| shell/bullet105.us.heat.ammo                 | heat      | 1.768  | H    | 7.7     | 11.09  | 0         | 5     |
| shell/bullet105_hun.heat.ammo                | heat      | 2.3    | H    | 7.7     | 12.62  | 0         | 1     |
| shell/bullet114_fin.heat.ammo                | heat      | 2.5    | E    | 7.7     | 13.14  | 0         | 1     |
| shell/bullet120.jap.heat.ammo                | heat      | 2.4    | H    | 7.7     | 12.88  | 0         | 1     |
| shell/bullet122.rus.heat.ammo                | heat      | 1.682  | H    | 7.2     | 10.82  | 0         | 2     |
| shell/bullet122.rusl.aphe.ammo               | aphe      | 0.156  | H    | 3.94    | 3.38   | 0         | 7     |
| shell/bullet122.rusl.aphebc.ammo             | aphe      | 0.156  | H    | 3.94    | 3.38   | 0         | 5     |
| shell/bullet128.ger.apc.ammo                 | aphe      | 0.134  | E    | 4       | 3.13   | 0         | 0     |
| shell/bullet128.ger.apcbc.ammo               | aphe      | 0.134  | E    | 4       | 3.13   | 0         | 5     |
| shell/bullet150.gers.heat.ammo               | heat      | 2      | E    | 19.2    | 19.2   | 7.42      | 6     |
| shell/bullet152.rus.ap.ammo                  | aphe      | 0.48   | E    | 4.26    | 5.86   | 0         | 1     |
| shell/bullet152.rusl.aphebc.ammo             | aphe      | 0.48   | E    | 4.26    | 5.86   | 0         | 3     |
| shell/bullet152.rusl.heat.ammo               | heat      | 3      | E    | 15.2    | 15.2   | 0.83      | 0     |
| shell/bullet155.us.aphe.ammo                 | aphe      | 0.596  | E    | 0       | 6.51   | 0         | 4     |
| shell/bullet20.eng.zenite.ap.ammo            | ap_solid  | 0      | H    | 0       | 0      | 0         | 2     |
| shell/bullet20.ger.zenite.ap.ammo            | aphe      | 0.001  | E    | 0       | 0      | 0         | 17    |
| shell/bullet20.ger.zenite.apcr.ammo          | apcr      | 0      | H    | 0       | 0      | 0         | 14    |
| shell/bullet20.jap.zenite.ap.ammo            | aphe      | 0.001  | E    | 0       | 0      | 0         | 3     |
| shell/bullet20.rus.zenite.ap.ammo            | aphe      | 0.003  | E    | 0       | 0      | 0         | 1     |
| shell/bullet20_hun.zenite.ap.ammo            | ap_solid  | 0      | H    | 0.25    | 0.25   | 0.25      | 3     |
| shell/bullet20_ita.zenite.ap.ammo            | ap_solid  | 0      | H    | 0.25    | 0.25   | 0.25      | 5     |
| shell/bullet20_pol.zenite.ammo               | ap_solid  | 0      | E    | 0.25    | 0.25   | 0.25      | 0     |
| shell/bullet20x105b_hun.ap.ammo              | ap_solid  | 0      | H    | 1.56    | 1.2    | 1.2       | 1     |
| shell/bullet25.zenite.ap.ammo                | ap_solid  | 0      | H    | 0       | 0      | 0         | 0     |
| shell/bullet25_fra.ap.ammo                   | ap_solid  | 0      | H    | 1.64    | 1.2    | 1.2       | 1     |
| shell/bullet28.apcr.ammo                     | apcr      | 0      | H    | 1.68    | 1.2    | 1.2       | 1     |
| shell/bullet30.ger.zenite.ap.ammo            | aphe      | 0.002  | E    | 0       | 0      | 0         | 1     |
| shell/bullet30.ger.zenite.apcr.ammo          | apcr      | 0      | H    | 0       | 0      | 0         | 1     |
| shell/bullet37.ap.ammo                       | ap_solid  | 0      | H    | 1.74    | 1.2    | 1.2       | 0     |
| shell/bullet37.ger.ap.ammo                   | aphe      | 0.003  | E    | 1.74    | 1.2    | 1.2       | 6     |
| shell/bullet37.ger.apcbc.ammo                | aphe      | 0.003  | E    | 1.74    | 1.2    | 1.2       | 1     |
| shell/bullet37.ger.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 6     |
| shell/bullet37.ger.heat.ammo                 | heat      | 2.42   | H    | 1.2     | 12.94  | 0         | 2     |
| shell/bullet37.ger.zenite.aphe.ammo          | aphe      | 0.003  | E    | 0       | 0      | 0         | 5     |
| shell/bullet37.jap.aphe.ammo                 | aphe      | 0.008  | E    | 1.74    | 1.2    | 1.2       | 5     |
| shell/bullet37.rus.zenite.ap.ammo            | ap_solid  | 0      | E    | 0       | 0      | 0         | 1     |
| shell/bullet37.us.ap.ammo                    | ap_solid  | 0      | H    | 1.74    | 1.2    | 1.2       | 12    |
| shell/bullet37.us_aa.zenite.ap.ammo          | ap_solid  | 0      | H    | 0       | 0      | 0         | 1     |
| shell/bullet37_fin.ap.ammo                   | ap_solid  | 0      | H    | 1.74    | 1.2    | 1.2       | 1     |
| shell/bullet37_fin.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 0     |
| shell/bullet37_ita.ap.ammo                   | ap_solid  | 0      | H    | 1.74    | 1.2    | 1.2       | 1     |
| shell/bullet40.eng.ap.ammo                   | ap_solid  | 0      | H    | 1.74    | 1.2    | 1.2       | 6     |
| shell/bullet40.eng.apcbc.ammo                | ap_solid  | 0      | H    | 1.74    | 1.2    | 1.2       | 5     |
| shell/bullet40.us.zenite.ap.ammo             | ap_solid  | 0      | H    | 0       | 0      | 0         | 3     |
| shell/bullet40_hun.ap.ammo                   | ap_solid  | 0      | H    | 1.74    | 1.2    | 1.2       | 3     |
| shell/bullet40_hun.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 2     |
| shell/bullet40_hun.zenite.ap.ammo            | ap_solid  | 0      | H    | 0       | 0      | 0         | 1     |
| shell/bullet40_hun.zenite.heat.ammo          | heat      | 0.081  | E    | 1.2     | 2.45   | 0         | 0     |
| shell/bullet40lj.eng.apcr.ammo               | apcr      | 0      | H    | 1       | 1      | 1         | 1     |
| shell/bullet45.rus.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 5     |
| shell/bullet45.rus.aphebc.ammo               | aphe      | 0.019  | E    | 1.9     | 1.2    | 0         | 13    |
| shell/bullet47.jap.aphe.ammo                 | aphe      | 0.017  | E    | 1.9     | 1.2    | 0.06      | 3     |
| shell/bullet47_ita.ap.ammo                   | ap_solid  | 0      | H    | 2       | 1.2    | 1.2       | 1     |
| shell/bullet47_ita.cu.ammo                   | heat      | 0.132  | E    | 3.4     | 3.4    | 0.29      | 1     |
| shell/bullet50.ger.apc.ammo                  | aphe      | 0.008  | E    | 2       | 1.2    | 1.2       | 3     |
| shell/bullet50.ger.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 3     |
| shell/bullet50.gerl.apc.ammo                 | aphe      | 0.008  | E    | 2       | 1.2    | 1.2       | 10    |
| shell/bullet50.gerl.apcr.ammo                | apcr      | 0      | H    | 1       | 1      | 1         | 10    |
| shell/bullet50.gerl.heat.ammo                | heat      | 2.42   | E    | 1.2     | 12.94  | 0         | 3     |
| shell/bullet57.jap.aphe.ammo                 | aphe      | 0.03   | E    | 2       | 1.51   | 0         | 3     |
| shell/bullet57.jap.heat.ammo                 | heat      | 0.303  | H    | 3.6     | 4.67   | 0         | 3     |
| shell/bullet57.rus.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 4     |
| shell/bullet57.rus.aphebc.ammo               | aphe      | 0.041  | E    | 2.2     | 1.75   | 0         | 4     |
| shell/bullet57.us-eng.eng.ap.ammo            | ap_solid  | 0      | H    | 2.2     | 1.2    | 1.2       | 4     |
| shell/bullet57.us-eng.eng.apc.ammo           | ap_solid  | 0      | H    | 2.2     | 1.2    | 1.2       | 2     |
| shell/bullet57.us-eng.eng.apcbc.ammo         | ap_solid  | 0      | H    | 2.2     | 1.2    | 1.2       | 5     |
| shell/bullet57.us-eng.eng.apcr.ammo          | apcr      | 0      | H    | 1       | 1      | 1         | 2     |
| shell/bullet57.us-eng.eng.apds.ammo          | apcr      | 0      | H    | 1       | 1      | 1         | 5     |
| shell/bullet57.us-eng.us.ap.ammo             | ap_solid  | 0      | H    | 2.2     | 1.2    | 1.2       | 3     |
| shell/bullet57.us-eng.us.apcbc.ammo          | ap_solid  | 0      | H    | 2.2     | 1.2    | 1.2       | 2     |
| shell/bullet75.ger.apcbc.ammo                | aphe      | 0.018  | H    | 2.76    | 1.2    | 0.03      | 24    |
| shell/bullet75.ger.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 24    |
| shell/bullet75.ger.heatb.ammo                | heat      | 0.894  | H    | 5.1     | 7.94   | 0         | 4     |
| shell/bullet75.ger.heatc.ammo                | heat      | 0.536  | H    | 4.7     | 6.18   | 0         | 17    |
| shell/bullet75.gerl.apcbc.ammo               | aphe      | 0.018  | H    | 2.92    | 1.2    | 0.03      | 10    |
| shell/bullet75.gerl.apcr.ammo                | apcr      | 0      | H    | 1       | 1      | 1         | 10    |
| shell/bullet75.gerlg.heat.ammo               | heat      | 0.536  | E    | 4.7     | 6.18   | 0         | 2     |
| shell/bullet75.gerlg.heata.ammo              | heat      | 0.536  | E    | 4.7     | 6.18   | 0         | 0     |
| shell/bullet75.gerlg.heatb.ammo              | heat      | 0.894  | E    | 5.1     | 7.94   | 0         | 0     |
| shell/bullet75.gerlg.heatc.ammo              | heat      | 0.536  | E    | 4.7     | 6.18   | 0         | 0     |
| shell/bullet75.gerp.apcbc.ammo               | aphe      | 0.018  | H    | 2.76    | 1.2    | 0.03      | 8     |
| shell/bullet75.gerp.apcr.ammo                | apcr      | 0      | H    | 1       | 1      | 1         | 8     |
| shell/bullet75.gerp.heatb.ammo               | heat      | 0.894  | E    | 5.1     | 7.94   | 0         | 4     |
| shell/bullet75.gerp.heatc.ammo               | heat      | 0.536  | E    | 4.7     | 6.18   | 0         | 4     |
| shell/bullet75.gers.apc.ammo                 | aphe      | 0.027  | E    | 2.76    | 1.43   | 0         | 7     |
| shell/bullet75.gers.heat.ammo                | heat      | 0.536  | E    | 4.7     | 6.18   | 0         | 3     |
| shell/bullet75.gers.heata.ammo               | heat      | 0.536  | E    | 4.7     | 6.18   | 0         | 1     |
| shell/bullet75.gers.heatb.ammo               | heat      | 0.894  | E    | 5.1     | 7.94   | 0         | 1     |
| shell/bullet75.gers.heatc.ammo               | heat      | 0.536  | E    | 4.7     | 6.18   | 0         | 4     |
| shell/bullet75.jap.aphe.ammo                 | aphe      | 0.068  | E    | 2.76    | 2.25   | 0         | 3     |
| shell/bullet75.jap.aphe2.ammo                | aphe      | 0.068  | E    | 2.76    | 2.25   | 0         | 2     |
| shell/bullet75.japl.aphe.ammo                | aphe      | 0.068  | E    | 2.76    | 2.25   | 0         | 2     |
| shell/bullet75.japl.aphe2.ammo               | aphe      | 0.068  | E    | 2.76    | 2.25   | 0         | 3     |
| shell/bullet75.japl.aphe3.ammo               | aphe      | 0.068  | E    | 2.76    | 2.25   | 0         | 5     |
| shell/bullet75.japs.aphe.ammo                | aphe      | 0.068  | E    | 2.76    | 2.25   | 0         | 2     |
| shell/bullet75.japs.heat.ammo                | heat      | 0.4    | E    | 4.7     | 5.36   | 0         | 2     |
| shell/bullet75.us.ap.ammo                    | ap_solid  | 0      | H    | 2.76    | 1.2    | 1.2       | 15    |
| shell/bullet75.us.apcbc.ammo                 | aphe      | 0.067  | H    | 2.76    | 2.23   | 0         | 9     |
| shell/bullet75.us.eng.apcbc.ammo             | ap_solid  | 0      | H    | 2.76    | 1.2    | 1.2       | 8     |
| shell/bullet75.usm8.heat.ammo                | heat      | 0.479  | H    | 4.3     | 5.85   | 0         | 3     |
| shell/bullet75_hun.ap.ammo                   | ap_solid  | 0      | H    | 2.76    | 1.2    | 1.2       | 5     |
| shell/bullet75_hun.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 3     |
| shell/bullet75_ita.ap.ammo                   | ap_solid  | 0      | H    | 2.76    | 1.2    | 1.2       | 3     |
| shell/bullet75_ita.cu.ammo                   | heat      | 0.536  | E    | 4.7     | 6.18   | 0         | 2     |
| shell/bullet76.eng.ap.ammo                   | ap_solid  | 0      | H    | 2.8     | 1.2    | 1.2       | 2     |
| shell/bullet76.eng.apc.ammo                  | ap_solid  | 0      | H    | 2.8     | 1.2    | 1.2       | 3     |
| shell/bullet76.eng.apcbc.ammo                | ap_solid  | 0      | H    | 2.8     | 1.2    | 1.2       | 9     |
| shell/bullet76.eng.apds.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 9     |
| shell/bullet76.rus.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 13    |
| shell/bullet76.rus.br350a.ammo               | aphe      | 0.155  | H    | 2.8     | 3.37   | 0         | 5     |
| shell/bullet76.rus.br350b.ammo               | aphe      | 0.119  | H    | 2.8     | 2.96   | 0         | 19    |
| shell/bullet76.rus.br350sp.ammo              | ap_solid  | 0      | H    | 2.8     | 1.2    | 1.2       | 12    |
| shell/bullet76.rus.heat.ammo                 | heat      | 0.699  | H    | 4.7     | 7.04   | 0         | 11    |
| shell/bullet76.rusreg.heat.ammo              | heat      | 0.699  | E    | 4.7     | 7.04   | 0         | 1     |
| shell/bullet76.us.ap.ammo                    | ap_solid  | 0      | H    | 2.8     | 1.2    | 1.2       | 5     |
| shell/bullet76.us.apcbc.ammo                 | aphe      | 0.065  | H    | 2.8     | 2.2    | 0         | 7     |
| shell/bullet76.us.hvap.ammo                  | apcr      | 0      | H    | 1       | 1      | 1         | 5     |
| shell/bullet76.us3inch.ap.ammo               | ap_solid  | 0      | H    | 2.8     | 1.2    | 1.2       | 4     |
| shell/bullet76.us3inch.apcbc.ammo            | aphe      | 0.065  | H    | 2.8     | 2.2    | 0         | 3     |
| shell/bullet76.us3inch.hvap.ammo             | apcr      | 0      | H    | 1       | 1      | 1         | 2     |
| shell/bullet76_rus.ap.ammo                   | aphe      | 0.155  | E    | 2.8     | 3.37   | 0         | 0     |
| shell/bullet76_rus.apbc.ammo                 | aphe      | 0.155  | E    | 2.8     | 3.37   | 0         | 0     |
| shell/bullet77.eng.apcbc.ammo                | ap_solid  | 0      | H    | 2.8     | 1.2    | 1.2       | 2     |
| shell/bullet77.eng.apds.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 2     |
| shell/bullet85.rus.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 11    |
| shell/bullet85.rus.aphe.ammo                 | aphe      | 0.164  | E    | 2.92    | 3.46   | 0         | 7     |
| shell/bullet85.rus.aphebc.ammo               | aphe      | 0.164  | H    | 2.92    | 3.46   | 0         | 12    |
| shell/bullet88.eng.ap.ammo                   | ap_solid  | 0      | H    | 3       | 1.2    | 1.2       | 1     |
| shell/bullet88.ger.apcbc.ammo                | aphe      | 0.059  | H    | 3       | 2.1    | 0         | 13    |
| shell/bullet88.ger.apcr.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 12    |
| shell/bullet88.ger.heat.ammo                 | heat      | 1.43   | H    | 6.7     | 10     | 0         | 12    |
| shell/bullet88.gerl.apcbc.ammo               | aphe      | 0.05   | E    | 3       | 1.93   | 0         | 20    |
| shell/bullet88.gerl.apcr.ammo                | apcr      | 0      | H    | 1       | 1      | 1         | 8     |
| shell/bullet88.gerl.heat.ammo                | heat      | 1.43   | H    | 6.7     | 10     | 0         | 11    |
| shell/bullet88.jap.aphe.ammo                 | aphe      | 0.109  | E    | 3       | 2.83   | 0         | 0     |
| shell/bullet90.us.apcbc.ammo                 | aphe      | 0.062  | H    | 3.1     | 2.15   | 0         | 5     |
| shell/bullet90.us.hvap.ammo                  | apcr      | 0      | H    | 1       | 1      | 1         | 5     |
| shell/bullet90.usl.apcbc.ammo                | aphe      | 0.062  | H    | 3.1     | 2.15   | 0         | 2     |
| shell/bullet90.usl.hvap.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 2     |
| shell/bullet90_ita.ap.ammo                   | ap_solid  | 0      | H    | 3.1     | 1.2    | 1.2       | 4     |
| shell/bullet94.eng.ap.ammo                   | ap_solid  | 0      | H    | 3.2     | 1.2    | 1.2       | 1     |
| shell/bullet94.eng.apds.ammo                 | apcr      | 0      | H    | 1       | 1      | 1         | 0     |
| shell/bullet94.eng.aphe.ammo                 | aphe      | 0.133  | E    | 3.2     | 3.12   | 0         | 1     |
| shell/bullet95.eng.heat.ammo                 | heat      | 2      | H    | 7.2     | 11.78  | 0         | 3     |

## Source of each filler figure

- bazooka/bazooka.ammo: 0.23 kg [H] M6A1 rocket, 0.23 kg pentolite (standard figure, not reread today)
- bazooka/panzershreck.ammo: 0.662 kg [H] RPzB Gr 4322, 0.662 kg (standard figure, not reread today)
- missile/buzoganyveto215.ammo: 4.2 kg [H] Buzoganyveto 44M 215 mm HEAT head (2026-12-22; was 1.5 kg [E], assumed)
- shell/bullet100.rus.aphe.ammo: 0.065 kg [E] BR-412 / BR-412B, about 65 g as commonly given, not confirmed by a source read today; survey E 0.352
- shell/bullet100.rus.aphebc.ammo: 0.065 kg [E] BR-412 / BR-412B, about 65 g as commonly given, not confirmed by a source read today; survey E 0.352
- shell/bullet105.ger.apc.ammo: 0.074 kg [E] German PzGr about 0.3-0.6 %, projectile 18.52 kg
- shell/bullet105.ger.heat.ammo: 2.359 kg [H] blastscale seed V
- shell/bullet105.jap.heat.ammo: 2 kg [H] blastscale seed V
- shell/bullet105.japl.aphe.ammo: 0.185 kg [E] Japanese APHE about 1 %, projectile 18.52 kg
- shell/bullet105.us.heat.ammo: 1.768 kg [H] blastscale seed V
- shell/bullet105_hun.heat.ammo: 2.3 kg [H] blastscale seed V
- shell/bullet114_fin.heat.ammo: 2.5 kg [E] 4.5 in HEAT, about the 105 mm HEAT charges (1.8-2.4 kg) x (114/105)^3, low end
- shell/bullet120.jap.heat.ammo: 2.4 kg [H] blastscale seed V
- shell/bullet122.rus.heat.ammo: 1.682 kg [H] blastscale seed V
- shell/bullet122.rusl.aphe.ammo: 0.156 kg [H] BR-471 / BR-471B, 156 g TNT (standard Soviet figure, not reread today); survey E 0.639
- shell/bullet122.rusl.aphebc.ammo: 0.156 kg [H] BR-471 / BR-471B, 156 g TNT (standard Soviet figure, not reread today); survey E 0.639
- shell/bullet128.ger.apc.ammo: 0.134 kg [E] German PzGr about 0.3-0.6 %, projectile 33.55 kg
- shell/bullet128.ger.apcbc.ammo: 0.134 kg [E] German PzGr about 0.3-0.6 %, projectile 33.55 kg
- shell/bullet150.gers.heat.ammo: 2 kg [E] blastscale seed I
- shell/bullet152.rus.ap.ammo: 0.48 kg [E] BR-540, about 0.48 kg as recalled, not confirmed; survey E 1.236
- shell/bullet152.rusl.aphebc.ammo: 0.48 kg [E] BR-540, about 0.48 kg as recalled, not confirmed; survey E 1.236
- shell/bullet152.rusl.heat.ammo: 3 kg [E] blastscale seed I
- shell/bullet155.us.aphe.ammo: 0.596 kg [E] US APC about 1 %, projectile 59.58 kg
- shell/bullet20.ger.zenite.ap.ammo: 0.001 kg [E] German PzGr about 0.3-0.6 %, projectile 0.13 kg
- shell/bullet20.jap.zenite.ap.ammo: 0.001 kg [E] Japanese APHE about 1 %, projectile 0.13 kg
- shell/bullet20.rus.zenite.ap.ammo: 0.003 kg [E] Soviet APHE about 2-2.5 % of projectile, projectile 0.13 kg
- shell/bullet20_pol.zenite.ammo: 0 kg [E] 20 mm round, any burster under 10 g
- shell/bullet30.ger.zenite.ap.ammo: 0.002 kg [E] German PzGr about 0.3-0.6 %, projectile 0.43 kg
- shell/bullet37.ger.ap.ammo: 0.003 kg [E] German PzGr about 0.3-0.6 %, projectile 0.81 kg
- shell/bullet37.ger.apcbc.ammo: 0.003 kg [E] German PzGr about 0.3-0.6 %, projectile 0.81 kg
- shell/bullet37.ger.heat.ammo: 2.42 kg [H] blastscale seed V
- shell/bullet37.ger.zenite.aphe.ammo: 0.003 kg [E] German PzGr about 0.3-0.6 %, projectile 0.81 kg
- shell/bullet37.jap.aphe.ammo: 0.008 kg [E] Japanese APHE about 1 %, projectile 0.81 kg
- shell/bullet37.rus.zenite.ap.ammo: 0 kg [E] BR-167 of the 61-K taken as a solid shot; survey E 0.018
- shell/bullet40_hun.zenite.heat.ammo: 0.081 kg [E] 40 mm HEAT: 7.5 cm Gr 38 HL/C charge x (40/75)^3
- shell/bullet45.rus.aphebc.ammo: 0.019 kg [E] BR-240, about 18-20 g as commonly given (1.3 % of 1.43 kg); survey E 0.032
- shell/bullet47.jap.aphe.ammo: 0.017 kg [E] Japanese APHE about 1 %, projectile 1.66 kg
- shell/bullet47_ita.cu.ammo: 0.132 kg [E] Italian 47 mm EP: 7.5 cm Gr 38 HL/C charge x (47/75)^3
- shell/bullet50.ger.apc.ammo: 0.008 kg [E] German PzGr about 0.3-0.6 %, projectile 2 kg
- shell/bullet50.gerl.apc.ammo: 0.008 kg [E] German PzGr about 0.3-0.6 %, projectile 2 kg
- shell/bullet50.gerl.heat.ammo: 2.42 kg [E] Stielgranate-type round (8.6 kg, mortar_ammo look, as bullet37.ger.heat): charge as Stielgranate 41
- shell/bullet57.jap.aphe.ammo: 0.03 kg [E] Japanese APHE about 1 %, projectile 2.96 kg
- shell/bullet57.jap.heat.ammo: 0.303 kg [H] blastscale seed V
- shell/bullet57.rus.aphebc.ammo: 0.041 kg [E] BR-271, 1.3 % of the projectile as BR-240 (no figure found); survey E 0.065
- shell/bullet75.ger.apcbc.ammo: 0.018 kg [H] PzGr 39 7.5 cm, about 17-18 g
- shell/bullet75.ger.heatb.ammo: 0.894 kg [H] blastscale seed V
- shell/bullet75.ger.heatc.ammo: 0.536 kg [H] blastscale seed V
- shell/bullet75.gerl.apcbc.ammo: 0.018 kg [H] PzGr 39 7.5 cm, about 17-18 g
- shell/bullet75.gerlg.heat.ammo: 0.536 kg [E] blastscale seed I
- shell/bullet75.gerlg.heata.ammo: 0.536 kg [E] blastscale seed I
- shell/bullet75.gerlg.heatb.ammo: 0.894 kg [E] blastscale seed I
- shell/bullet75.gerlg.heatc.ammo: 0.536 kg [E] blastscale seed I
- shell/bullet75.gerp.apcbc.ammo: 0.018 kg [H] PzGr 39 7.5 cm, about 17-18 g
- shell/bullet75.gerp.heatb.ammo: 0.894 kg [E] blastscale seed I
- shell/bullet75.gerp.heatc.ammo: 0.536 kg [E] blastscale seed I
- shell/bullet75.gers.apc.ammo: 0.027 kg [E] German PzGr about 0.3-0.6 %, projectile 6.75 kg
- shell/bullet75.gers.heat.ammo: 0.536 kg [E] blastscale seed I
- shell/bullet75.gers.heata.ammo: 0.536 kg [E] blastscale seed I
- shell/bullet75.gers.heatb.ammo: 0.894 kg [E] blastscale seed I
- shell/bullet75.gers.heatc.ammo: 0.536 kg [E] blastscale seed I
- shell/bullet75.jap.aphe.ammo: 0.068 kg [E] Japanese APHE about 1 %, projectile 6.75 kg
- shell/bullet75.jap.aphe2.ammo: 0.068 kg [E] Japanese APHE about 1 %, projectile 6.75 kg
- shell/bullet75.japl.aphe.ammo: 0.068 kg [E] Japanese APHE about 1 %, projectile 6.75 kg
- shell/bullet75.japl.aphe2.ammo: 0.068 kg [E] Japanese APHE about 1 %, projectile 6.75 kg
- shell/bullet75.japl.aphe3.ammo: 0.068 kg [E] Japanese APHE about 1 %, projectile 6.75 kg
- shell/bullet75.japs.aphe.ammo: 0.068 kg [E] Japanese APHE about 1 %, projectile 6.75 kg
- shell/bullet75.japs.heat.ammo: 0.4 kg [E] blastscale seed I
- shell/bullet75.us.apcbc.ammo: 0.067 kg [H] M61 APC, 0.148 lb Explosive D
- shell/bullet75.usm8.heat.ammo: 0.479 kg [H] blastscale seed V
- shell/bullet75_ita.cu.ammo: 0.536 kg [E] Italian 75 mm EP (effetto pronto): as the German 7.5 cm Gr 38 HL/C
- shell/bullet76.rus.br350a.ammo: 0.155 kg [H] BR-350A, 155 g TNT
- shell/bullet76.rus.br350b.ammo: 0.119 kg [H] BR-350B, 119 g TNT
- shell/bullet76.rus.heat.ammo: 0.699 kg [H] blastscale seed V
- shell/bullet76.rusreg.heat.ammo: 0.699 kg [E] blastscale seed I
- shell/bullet76.us.apcbc.ammo: 0.065 kg [H] M62 APC, 0.144 lb Explosive D
- shell/bullet76.us3inch.apcbc.ammo: 0.065 kg [H] M62 APC, 0.144 lb Explosive D
- shell/bullet76_rus.ap.ammo: 0.155 kg [E] old Soviet 76 mm AP round taken as BR-350A (155 g)
- shell/bullet76_rus.apbc.ammo: 0.155 kg [E] old Soviet 76 mm AP round taken as BR-350A (155 g)
- shell/bullet85.rus.aphe.ammo: 0.164 kg [E] as BR-365 (blunt BR-365K figure not found); survey E 0.216
- shell/bullet85.rus.aphebc.ammo: 0.164 kg [H] BR-365, 164 g TNT equivalent (War Thunder shell table as quoted by a web search 2026-12-04); survey E 0.216
- shell/bullet88.ger.apcbc.ammo: 0.059 kg [H] PzGr 39 8.8 cm L56, 59 g
- shell/bullet88.ger.heat.ammo: 1.43 kg [H] blastscale seed V
- shell/bullet88.gerl.apcbc.ammo: 0.05 kg [E] PzGr 39/43 8.8 cm L71
- shell/bullet88.gerl.heat.ammo: 1.43 kg [H] blastscale seed V
- shell/bullet88.jap.aphe.ammo: 0.109 kg [E] Japanese APHE about 1 %, projectile 10.9 kg
- shell/bullet90.us.apcbc.ammo: 0.062 kg [H] M82 APC, 0.137 lb Explosive D (standard US figure, not reread today); survey E 0.117
- shell/bullet90.usl.apcbc.ammo: 0.062 kg [H] M82 APC, 0.137 lb Explosive D (standard US figure, not reread today); survey E 0.117
- shell/bullet94.eng.aphe.ammo: 0.133 kg [E] US APC about 1 %, projectile 13.29 kg
- shell/bullet95.eng.heat.ammo: 2 kg [H] blastscale seed V

## Base-game rounds changed through the macro only (no mod file)

| round                                        | type      | before | now  | defs |
|----------------------------------------------|-----------|--------|------|------|

## Rerun

- After a change to an AP or HEAT round or to shell/.presets: `node b1gen.js --plan`, look at the table, then `--apply`.
- `node b1gen.js --check` recomputes every count from the files and fails on any difference with the table.

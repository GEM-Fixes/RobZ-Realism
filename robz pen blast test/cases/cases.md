# pbtest cases

made 2026-12-06T16:22:31.308Z  mod E:\RobZ Realism\robz realism mod 1.31.0  blast rules C:\dev\as64\src\tools\blastscale\rules\robz.seed.inc (kill e 0.62)

| system | cases | shots / bursts | batch |
|--------|-------|----------------|-------|
| E01 | 2 | 70 | 1 |
| E11 | 1 | 5 | 1 |
| E13 | 1 | 10 | 1 |
| E18 | 1 | 10 | 1 |
| E19 | 1 | 10 | 1 |
| E21 | 2 | 35 | 1 |
| E24 | 2 | 10 | 1 |
| E25 | 2 | 20 | 1 |
| E28 | 2 | 20 | 1 |
| E32 | 7 | 38 | 1 |
| E38 | 5 | 19 | 1 |
| E39 | 3 | 3 | 1 |
| E40 | 2 | 4 | 1 |
| E41 | 1 | 3 | 1 |
| S01 | 1 | 3 | 1 |
| S10 | 3 | 100 | 1 |
| S13 | 2 | 20 | 1 |
| S17 | 13 | 61 | 1,2 |
| S29 | 13 | 89 | 1 |
| S33 | 1 | 0 | 0 |

| id | batch | grade | shooter | target | d m | N | expected | source | tolerance |
|----|-------|-------|---------|--------|-----|---|----------|--------|-----------|
| S01-001 (control) | 1 | pen | pz6bh 88mm_kwk43 bullet88 apcbc | t34_0 body az 0 x3 | 100 | 3 | {"pen":219,"vol":"body1","side":"right","mm":94.7,"angle":26.6,"eff":105.9,"verdict":"penetrate"} | armorsim sim.shoot | exact |
| S10-001 | 1 | effect | pak40 75mm_pak40 | pz6bh body az 0 x10 | 100 | 60 | {"must":true,"popups":["Internal spalling"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| S10-002 | 1 | effect | pak40 75mm_pak40 | pz6bh turret az 0 x10 | 100 | 20 | {"must":false,"popups":["Internal spalling"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| S10-003 | 1 | effect | pak40 75mm_pak40 | pz6bh mantlet az 0 x10 | 100 | 20 | {"must":false,"popups":["Internal spalling"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| S13-001 | 1 | effects | pak36 37mm_pak36 bullet37 ap | t34_2 trackleft az 90 x10 | 50 | 10 | {"p":0.35,"what":"track broken"} | armorsim effects (40 seeded runs of the unit's interaction scripts) | binomial |
| S13-002 | 1 | effect | mp/ger/rifle | kubel wheelright1 az 270 | 50 | 10 | {"must":true,"popups":["Tyre flat"]} | effects-131.md (RobZ 1.31 scripts read) | min |
| S29-001 | 1 | effect | pak40 75mm_pak40 | pz4h inventory az 90 x10 | 100 | 20 | {"must":true,"popups":["Ammunition fire: knocked out"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| S29-002 | 1 | effect | pak40 75mm_pak40 | t34_3 inventory az 90 x10 | 100 | 20 | {"must":true,"popups":["Ammunition fire: knocked out"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| S29-003 | 1 | effect | pak40 75mm_pak40 | m4sherman inventory az 90 x10 | 100 | 20 | {"must":true,"popups":["Ammunition fire: knocked out"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| S29-004 | 1 | effect | pak40 75mm_pak40 | kv2 inventory az 90 x10 | 100 | 20 | {"must":true,"popups":["Ammunition fire: knocked out"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| S17-001 (control) | 1 | kill | post robz_test_blast_he_075 | 48 men | - | 1 | {"layers":"4.0249999999999995/0.1-0.2 1.2/4.25-7.65 0.1/9.350000000000001-9.350000000000001","rk":5.89} | blastscale itemOf resource/set/stuff/shell/bullet75.ger.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-002 | 2 | kill | post robz_test_blast_he_037 | 48 men | - | 5 | {"layers":"1.4400000000000002/0.1-0.2 1/2.32-4.64 0.1/5.8-5.8","rk":3.2} | blastscale itemOf resource/set/stuff/shell/bullet37.us.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-003 | 2 | kill | post robz_test_blast_he_050 | 48 men | - | 5 | {"layers":"2/0.1-0.2 1/2.6-5.2 0.1/6.5-6.5","rk":3.59} | blastscale itemOf resource/set/stuff/shell/bullet50.ger.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-004 | 2 | kill | post robz_test_blast_he_075 | 48 men | - | 5 | {"layers":"4.0249999999999995/0.1-0.2 1.2/4.25-7.65 0.1/9.350000000000001-9.350000000000001","rk":5.89} | blastscale itemOf resource/set/stuff/shell/bullet75.ger.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-005 | 2 | kill | post robz_test_blast_he_088 | 48 men | - | 5 | {"layers":"6.324999999999999/0.4-0.5 3.6/1.5-2 1.2/5.25-9.450000000000001 0.1/12.6-12.6","rk":7.28} | blastscale itemOf resource/set/stuff/shell/bullet88.ger.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-006 | 2 | kill | post robz_test_blast_he_105 | 48 men | - | 5 | {"layers":"6.785/0.8-1 3.6/2.5-3 1.5/7.63-11.990000000000002 0.1/14.170000000000002-14.170000000000002 3.5/4-5","rk":10.19} | blastscale itemOf resource/set/stuff/shell/bullet105.ger.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-007 | 2 | kill | post robz_test_blast_he_122 | 48 men | - | 5 | {"layers":"8.625/0.8-1 3.6/2.5-3 1.5/8.75-13.750000000000002 0.1/16.25-16.25 3.5/4-5","rk":11.68} | blastscale itemOf resource/set/stuff/shell/bullet122.rus.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-008 | 2 | kill | post robz_test_blast_he_150 | 48 men | - | 5 | {"layers":"10.7/0-2 2.14/5.5-6 1.5/10.989999999999998-17.27 0.1/20.41-20.41","rk":14.67} | blastscale itemOf resource/set/stuff/shell/bullet150.ger.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-009 | 2 | kill | post robz_test_blast_he_203 | 48 men | - | 5 | {"layers":"26/0-2.5 11.700000000000001/7.8-13 1.5/20.150000000000002-29.45 0.1/37.199999999999996-37.199999999999996","rk":25.61} | blastscale itemOf resource/set/stuff/shell/bullet203.us.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-010 | 2 | kill | post robz_test_blast_mor_081 | 48 men | - | 5 | {"layers":"3.7949999999999995/0.1-0.2 1.2/4.15-7.470000000000001 0.1/9.13-9.13","rk":5.75} | blastscale itemOf resource/set/stuff/reactive/mortar81/mortar81.ger.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-011 | 2 | kill | post robz_test_blast_mor_120 | 48 men | - | 5 | {"layers":"7.819999999999999/0.4-0.5 1.5/8.26-12.980000000000002 0.1/15.340000000000002-15.340000000000002","rk":11.03} | blastscale itemOf resource/set/stuff/reactive/mortar120/mortar120.ger.fg.ammo (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-012 | 2 | kill | post robz_test_blast_gr_m24 | 48 men | - | 5 | {"layers":"1.3/2-4.5 0.5/3.5-8.5","rk":3.31} | blastscale itemOf resource/set/stuff/grenade/01 grenade_ap/m24.grenade (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S17-013 | 2 | kill | post robz_test_blast_gr_f1 | 48 men | - | 5 | {"layers":"1.1/4.5-8","rk":6.03} | blastscale itemOf resource/set/stuff/grenade/01 grenade_ap/f1.grenade (layers as the file holds them); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S29-005 | 1 | blast | post robz_test_blast_veh_nx1 | 12 men, pz4h@6 | - | 1 | {"layers":"3/3-8 13.7/1-2.5 6.2/2.5-5","rk":6.97} | spawner note energy line (gen.js read the script); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S29-006 | 1 | blast | post robz_test_blast_veh_nx3 | 12 men, pz4h@6 | - | 1 | {"layers":"3/3-8 23.4/2-4.5 10.5/4.5-9","rk":8.73} | spawner note energy line (gen.js read the script); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S29-007 | 1 | blast | post robz_test_blast_veh_nx5 | 12 men, pz4h@6 | - | 1 | {"layers":"3/3-8 37.1/3-7.5 16.7/7.5-14","rk":13.76} | spawner note energy line (gen.js read the script); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S29-008 | 1 | blast | post robz_test_blast_veh_nx7 | 12 men, pz4h@6 | - | 1 | {"layers":"3/3-8 58.9/4.5-12 26.5/12-22","rk":21.77} | spawner note energy line (gen.js read the script); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S29-009 | 1 | blast | post robz_test_blast_veh_fuel_burn | 12 men, pz4h@6 | - | 1 | {"layers":"","rk":null} | spawner note energy line (gen.js read the script); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S29-010 | 1 | blast | post robz_test_blast_veh_fuel_blast | 12 men, pz4h@6 | - | 1 | {"layers":"5/4-15","rk":13.64} | spawner note energy line (gen.js read the script); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S29-011 | 1 | blast | post robz_test_blast_veh_ammo_box | 12 men, pz4h@6 | - | 1 | {"layers":"3/3-8 22.1/0.5-0.5 6.6/3-12","rk":11.15} | spawner note energy line (gen.js read the script); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S29-012 | 1 | blast | post robz_test_blast_veh_old_medium | 12 men, pz4h@6 | - | 1 | {"layers":"3/3-8 10/2.5-10 2/10-15","rk":13.45} | spawner note energy line (gen.js read the script); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| S29-013 | 1 | blast | post robz_test_blast_veh_old_heavy | 12 men, pz4h@6 | - | 1 | {"layers":"3/3-8 15/2.5-10 2/10-20","rk":16.9} | spawner note energy line (gen.js read the script); kill radius blastscale killOf(layers, kill e 0.62) | BLAST2 eFree = layer ramp at the logged distance within 1 % |
| E01-001 | 1 | effect | pak40 75mm_pak40 | pz6bh body az 0 x10 | 100 | 60 | {"must":true,"popups":["Internal spalling"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E01-002 | 1 | effect | pak40 75mm_pak40 | pz4h trackleft az 0 x10 | 100 | 10 | {"must":false,"popups":["Internal spalling","Knocked out","Ammunition fire: knocked out","Burnt out","Engine fire"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| E11-001 | 1 | effect | pak40 75mm_pak40 | pz4h body az 90 x5 | 100 | 5 | {"must":true,"popups":[]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E13-001 | 1 | effect | is2 122mm_d25 | pz4h turret az 0 x10 | 100 | 10 | {"must":true,"popups":["Fittings damaged: vision blocks, periscopes, hatches"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E18-001 | 1 | effect | is2 122mm_d25 | pz4h body az 0 x10 | 100 | 10 | {"must":true,"popups":["Suspension damaged: torsion bars broken"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E19-001 | 1 | effect | is2 122mm_d25 | pz4h engine az 180 x10 | 100 | 10 | {"must":true,"popups":["Engine destroyed"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E21-001 | 1 | effect | pak36 37mm_pak36 | bm13 gun az 90 x5 | 100 | 5 | {"must":true,"popups":["Main gun damaged"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E21-002 | 1 | effect | mp/ger/rifle | bm13 body az 90 | 50 | 30 | {"must":false,"popups":["Main gun damaged"]} | effects-131.md (RobZ 1.31 scripts read) | zero |
| E24-001 | 1 | effect | pak40 75mm_pak40 | marder_3m ot_floor az 180 x5 | 15 | 5 | {"must":true,"popups":["Burst inside the fighting compartment"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E24-002 | 1 | effect | pak40 75mm_pak40 | pz4h turret az 180 x5 | 15 | 5 | {"must":false,"popups":["Burst inside the fighting compartment"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| E25-001 | 1 | effect | mp/rus/rifle | marder_3m top az 180 | 6 | 10 | {"must":true,"popups":["Fire bottle broke inside the fighting compartment"]} | effects-131.md (RobZ 1.31 scripts read) | min |
| E25-002 | 1 | effect | mp/rus/rifle | pz4h top az 180 | 6 | 10 | {"must":false,"popups":["Fire bottle broke inside the fighting compartment"]} | effects-131.md (RobZ 1.31 scripts read) | zero |
| E28-001 | 1 | effect | mp/ger/rifle | kubel wheelright1 az 270 | 50 | 10 | {"must":true,"popups":["Tyre flat"]} | effects-131.md (RobZ 1.31 scripts read) | min |
| E28-002 | 1 | effect | mp/ger/rifle | pak40 wheel az 90 | 50 | 10 | {"must":false,"popups":["Tyre flat"]} | effects-131.md (RobZ 1.31 scripts read) | zero |
| E32-001 | 1 | effect | pak38 50mm_pak38 | pz4g body az 0 x3 | 100 | 3 | {"must":true,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E32-002 | 1 | effect | mp/ger/rifle | pz4g body az 0 | 50 | 30 | {"must":false,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read) | zero |
| E32-003 | 1 | effect | pak38 50mm_pak38 | pz4g body az 0 | 100 | 1 | {"must":true,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E32-004 | 1 | effect | pak38 50mm_pak38 | pz4g body az 0 | 100 | 1 | {"must":false,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| E32-005 | 1 | effect | pak36 37mm_pak36 | pz2f turret az 0 | 100 | 1 | {"must":true,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E32-006 | 1 | effect | pak38 50mm_pak38 | pz4g body az 0 | 100 | 1 | {"must":false,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| E32-007 | 1 | effect | pak38 50mm_pak38 | pz4g body az 0 | 100 | 1 | {"must":false,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| E38-001 | 1 | effect | mp/ger/rifle | bm13 gun az 90 | 50 | 10 | {"must":true,"popups":[]} | effects-131.md (RobZ 1.31 scripts read) | min |
| E38-002 | 1 | effect | pak40 75mm_pak40 | bm13 gun az 90 | 100 | 2 | {"must":true,"popups":[]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E38-003 | 1 | effect | is2 122mm_d25 | bm13 rel:0,3,0 az 90 | 100 | 3 | {"must":true,"popups":["Main gun damaged"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E38-004 | 1 | effect | is2 122mm_d25 | bm13 rel:0,3,0 az 90 | 100 | 3 | {"must":false,"popups":[]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| E38-005 | 1 | effect | pak40 75mm_pak40 | bm13 gun az 180 | 100 | 1 | {"must":false,"popups":[]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| E39-001 | 1 | effect | pak38 50mm_pak38 | pz4g body az 0 | 100 | 1 | {"must":false,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | zero |
| E39-002 | 1 | effect | pak38 50mm_pak38 | pz4g body az 0 | 100 | 1 | {"must":true,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E39-003 | 1 | effect | pak38 50mm_pak38 | pz4g body az 0 | 100 | 1 | {"must":true,"popups":["Auto smoke"]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E40-001 | 1 | effect | pak36 37mm_pak36 | is2 body az 0 | 100 | 1 | {"popups":[]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E40-002 | 1 | effect | is2 122mm_d25 | kv1 turret az 0 | 60 | 3 | {"popups":[]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| E41-001 | 1 | effect | is2 122mm_d25 | pz2f body az 0 x3 | 100 | 3 | {"popups":[]} | effects-131.md (RobZ 1.31 scripts read, file:line there) | min |
| S33-001 | 0 | zero | - | - | - | 0 | {"allowed":["robz_test"]} | robz-script-alerts.md s6 | zero |

## Not expressed (with the alternative)

- S29: 4 load levels of one tank. Why: a mission cannot set a vehicle load level (no inventory remove by load step proven). Instead: g14 veh_nx1..7 spawners as blast cases (observe)
- E29: bleeding from rifle hits (E29-001, E29-002). Why: DROPPED (owner 2026-12-06): bleeding works and is dropped from the test. Instead: -
- E30: fragment wounds (E30-001, E30-002). Why: DROPPED (owner 2026-12-06): bleeding works and is dropped from the test. Instead: -
- E31: infantry auto smoke. Why: arming is a player button. Instead: a pipe command that presses the button
- E35: Karl / Thor damage. Why: call-in unit. Instead: -
- E28: run-flat shredded. Why: needs the car to drive > velocity 5 for 3 checks. Instead: a move order after the flat
- S06: bazooka M1, Panzerfaust 60, PIAT as fired shots. Why: launcher men: breed names that carry each launcher are not proven; armorsim has no launcher breed map. Instead: S27 g03 heat_* spawners (warhead blast at the plate); S06 keeps the 75 HEAT shell
- S14: rifle, SMG, pistol, MG, HMG on men at 50 m: health loss histogram. Why: rand_damage rows of human.inc have no offline reader; infantry weapons need breed names per weapon. Instead: observe cases from dbg_health / HEALTH2 lines: S14-S16 are run inside the S31 infantry lanes and recorded
- S15: helmet death share by class. Why: as S14. Instead: HEALTH2 vol=head lines are listed per case
- S16: bleeding start share. Why: bleeding is a script state with no con line. Instead: none until a bleeding con line exists
- S23: world row (fence, sandbag, brick, concrete, house, trench, hedgehog, barrels). Why: world object def names and their break distances (blast-world s8) have no offline reader. Instead: add the defs to the matrix and re-run plan; the blast grader then checks the energies
- S20: the wall lane. Why: wall def name not chosen. Instead: one man behind a 12 m offset marker; wall to be placed with place-entity

## Expected-value source failures


## Findings while computing the expected values


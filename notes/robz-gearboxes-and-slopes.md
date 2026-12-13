# RobZ Realism: gearboxes, slopes and the 2/3 speeds

Owner, 2026-12-04: "Move vehicle speeds to 2/3 of real, except goliath can be 1:1 of real. Add their historical
gear ratios and slope modifiers and limits as well"

Built in wave 23 job speed23 (loose tree, not packed). NOTHING in this note has run in the game [T].
2026-12-12: reverse gears now give the full real reverse speed (1:1) while forward stays 2/3: section 9.
Open items: notes/robz-open-items.md N-181, N-808 to N-812. Balance: BALANCE.md 0zzzw. Records: E:\arsenal-tmp\wave23\speed23\
(speed23.records.md, loco.tsv, loco.report.tsv, untouched.tsv, research\families_*.tsv).
Tags: [V] read in engine code, [I] inferred, [H] historical source, [H1] one source or a near variant,
[E] estimate (class figure, relative to a related vehicle, or scaled), [T] needs a game test.

## 1. What the engine reads (AS64 code, C:\dev\as64\src\game\entity\eChassisVehicle.cpp) [V]

1. {Gears a b c d e} and {RearGears ...} (lines 345-350): at most 5 values each, ascending (1358-1372). No list =
   0.2 0.3 0.5 0.7 1.0 for both directions (1349-1356).
2. A gear value is the SHARE OF MaxSpeed that gear reaches: gear speed = MaxSpeed x min(share, load ratio)
   (653-654, 1088-1089). It is not a torque ratio.
3. Pull in a gear = sa / share (672, 1035, 1073), with sa = MaxSpeed / StartTime + sd and sd = MaxSpeed /
   StopTime (538-553). A low gear pulls harder in the same proportion as it is slower. Shift: ShiftGear (1027-1044).
4. Uphill: the pull is multiplied by 1 - (min(angle, MaxSlope) / MaxSlope)^2 (681-684, 1107-1113). At MaxSlope
   the pull is zero: the vehicle cannot climb past it (limits web MOV-21 [V]). Gravity g x sin(angle) acts too.
5. Above the gear speed the vehicle slows only at sd (702-706); under direct control the friction is sd as well
   (1066-1157). So StopTime is at once the rolling resistance and the coasting / over-speed slow-down.
6. Hold speed on a grade A = the speed of the highest gear whose pull sa/share - sd - g sin(A) is above zero.
7. MaxSpeed, StartTime and StopTime scale together: the 2/3 speeds (part 1) alone would have cut every
   acceleration in m/s2 by a third and weakened every climb. Part 3 sets StartTime and StopTime from power and
   weight so the climbs come from the vehicle, not from the old figures.

Engine limits (cannot be expressed, not faked):
- at most 5 forward and 5 reverse gears; boxes with more lose middle gears (152 defs);
- one reverse list per vehicle, no "no reverse": bikes get a walking pace of about 4 km/h real [E];
- no torque converter: its stall multiplication is shown as an extra low gear at half the 1st gear speed [E];
- no stepless drive: the Porsche petrol-electric drive (Elefant) is 5 shares on a log spread from 0.1 [E];
- one StopTime serves rolling resistance and coasting, so low gears pull a little more than real;
- MaxSlope only shapes the pull; the real climb limit comes from power in 1st gear (section 6);
- ground, mud and snow speed is per pather profile, not per vehicle (section 8, proposal only).

## 2. Part 1: the 2/3 speeds

- MaxSpeed = real road top speed x 2/3 on 471 defs (tank, carrier, car rows of the 2026-12-04 top speed job);
  Goliath (sdkfz303) at 1:1. Normal = Fast = MaxSpeed, Slow = 0.45 x MaxSpeed, in the default and the mp view.
- Flat tyre cap: uses the modes, so it scales by itself (no edit).
- set/interaction_entity/robz_crash.inc: the crash bands are real km/h entered at 2/3 (real 5 / 10 / 20 / 40 =
  game 3.33 / 6.67 / 13.33 / 26.67): 144 vehicle rows (speed args x 2/3, chance and die args kept), 42 gun rows,
  {if min_speed 20} of robz_crash_gun_chain -> 13.33. min_speed and effector_velocity are km/h
  (eIA_If.cpp:418-430, 583-599) [V].
- Not changed, listed: car.inc 315-316 effector_velocity 5 / 3 (debris), car.inc 1749 velocity 5 (tyre shred),
  explosive.inc 420 / 425 / 439, construction parts, railway 66 / 68 / 78, human 249, cannon.inc 608 / 844,
  vehicle.inc 901, dummy.inc: they are not vehicle drive speeds.

Not scaled (todays speed kept), 267 Locomotion rows; full list with every figure: untouched.tsv in the records:

| class and chassis        | rows | MaxSpeed now km/h |
|--------------------------|------|-------------------|
| airborne airborne        | 11   | 95 to 95          |
| airborne water           | 1    | 0 to 0            |
| airborne wheel           | 11   | 25 to 25          |
| airdrop track            | 3    | 2000 to 2000      |
| ammo_box human_carrier   | 18   | 15 to 15          |
| cannon human_carrier     | 23   | 6 to 15           |
| cannon track             | 126  | 1.5 to 15         |
| car water                | 1    | 10 to 10          |
| marine water             | 16   | 0 to 65           |
| mg_tripods human_carrier | 22   | 15 to 15          |
| mortars human_carrier    | 17   | 15 to 15          |
| off_map track            | 1    | 2000 to 2000      |
| tank_heavy track         | 1    | 27 to 27          |
| tank_light water         | 1    | 0 to 0            |
| tank_medium track        | 2    | 18 to 18          |
| train railway            | 13   | 0 to 20           |

- airborne airborne: a6m_m21_86, bf109g, cg-4a, do-24t, do-24t_1, hamilcar, il-2, ju-52, ju-52_destroyed, ju-87,
    p-51mustang
- airborne water: do-24t
- airborne wheel: a6m_m21_86, bf109g, cg-4a, do-24t, do-24t_1, hamilcar, il-2, ju-52, ju-52_destroyed, ju-87,
    p-51mustang
- airdrop track: airborne_spawner, airborne_spawner_m1_57mm, airborne_spawner_m8_howitzer
- ammo_box human_carrier: ammo_box_axm_art, ammo_box_axm_inf, ammo_box_axm_special, ammo_box_eng_art, ammo_box_eng_inf,
    ammo_box_eng_special, ammo_box_ger_art, ammo_box_ger_inf, ammo_box_ger_special, ammo_box_jap_art, ammo_box_jap_inf,
    ammo_box_jap_special, ammo_box_rus_art, ammo_box_rus_inf, ammo_box_rus_special, ammo_box_us_art, ammo_box_us_inf,
    ammo_box_us_special
- cannon human_carrier: 44m_buzoganyveto, bredam31, bredasafat77_stan, brixia45, browning_stan, vickers_stan,
    degtyarev_stan, dshk_stan, maxim, mg34_stan, mg42_stan, type1hmg_stan, bm37, m1mortar, ml3, sgrw42, sgrw42_ger2,
    type94, svarka_move, type4_200mm, type4_200mm_elite, type_97_150mm, vickers_mgun
- cannon track: 155gpf, type_89, 155mm_mle1917, 15_cm_sig33, 203b4, 280br5, 20mm_breda_1935, 2cm_flak38,
    2cm_flakvierling38, 37mm_bofors, 37mm_flak_36, 44m_buzoganyveto, k61, k61_fix, 75mm_leig18, 76mm_m1909,
    76mm_m1909_bul, 76mm_m1909_fin, bl45, bl6, bl72, bofors, bs3, bs3_guard, cannone7527, cannone9053, d1, dshk_stan,
    dshk_stank, dshk_zenit, flak18, flak37, flak37_ger2, flak18a, flak36a, flak36a_fin, flak36a_vet, flak38_wheeled,
    flak38_wheeled_ger2, karlthor, land_mattress, lefh18, lefh18_ger2, lg_40, longtom_155mm, longtom_155mm_vet, m115,
    m115_vet, m114, m114_vet, m2a1l, m2a1l_vet, m30_1938, m30_1938_41, m37, m42, m42_guard, m43, m3cannon, m5,
    m8_howitzer, maxim, maxson, maxson_fix, 17cm_kanone, morser18, nebelwerfer41, nebelwerfer41_2, nebelwerfer42,
    np_52k, np_52k_43, np_52k_43_guard, np_m5cannon, np_m5cannon_43, np_ml20, np_pak40, obice14940, obice210, oerlikon,
    pak36, pak36_41, pak36_ger2, pak38, pak38_elite, pak38_ger2, pak40, pak40_ger2, pak43, pak43_vet, pak44, pak47,
    pak57, pdr25, pdr25_vet, qf17, qf17_43, qf2, qf2_40, m1_57mm, qf6, qf6_42, qf6_43, raketenwerfer, elite_resita,
    resita, 22, sfh18, sfh18_ger2, skoda_75mm_gebirgskanone, solothurn_hun, svarka_move, swg41, t90_75m, t91_105m,
    type2_20mm, type41_mountaingun, type4_75mm, type4_75mm_elite, type96_150mm, vickers, zis2, zis2_guard, zis3,
    zis3_41, zis3_42, zis3_guard
- car water: schwimmwagen
- marine water: adn_destroyer, afp, air-bag, armor_barge, armor_barge_cs1, armor_barge_cs2, armor_barge_eng, bk1124_k,
    coaster_ship, destroyer_k, lci(l), lcvp, pg1, s100_k, u-boat, ya5_k
- mg_tripods human_carrier: 303_bren_tripod, 303_vickers_mki, 303_vickers_mkiv, browning_30cal, browning_m2hb,
    30_browning_m1919a4, 50_browning_m2hb, ds39_degtyaryov, maxim_1910_30, mg34_lafette, mg34_lafette_ger2,
    mg34_lafette_ss, mg42_lafette, mg42_lafette_ger2, mg42_lafette_ss, mg42_lafette_vet, sg43_goryunov, type1_stan,
    type92_stan, type92_stan_mohpa, besa_stan, zb53_stan
- mortars human_carrier: 2_inch_mk_ii, 4_2_inch_mk_ii, 4_2_inch_mortar_m_2, 5_cm_granatwerfer_36, 60mm_brandt_usa,
    81mm_brandt_usa, bm_37, bm_37_guard, ml_3_inch_mk_ii, pm_38, pm_38_vet, sgrw_42, sgrw_42_vet, sgrw_34, sgrw_34_vet,
    type94, type97mortar
- off_map track: 84_smoke_off_map
- tank_heavy track: is3
- tank_light water: lvt4
- tank_medium track: pz3m, pz3m_ger2
- train railway: cistern, crane_m, crane_rail, crane_rail1, passengervan, platform, platform_can, steam_locomotive,
    tendor, tradevan, tradevan_explosive, tradevan_big, tramway_driveable

## 3. Part 2 and 3: how each figure was set

- Gears: the historical box of the vehicle family (section 4), each gear as its real speed / real top speed.
  More than 5 gears: keep 1st and top plus the 3 nearest an even log spread. Low range or converter added in
  front for the families named in section 4 (1st / factor). Reverse: the real reverse speeds the same way.
  2026-12-12: reverse is now at the full real speed (1:1), not 2/3: section 9.
- MaxSlope: the historical gradient (wave 23 mob research, grade_deg) on 427 defs; else a class figure [E] on
  44: tracked 30, half-track 24, all-wheel drive 25, rear drive 17, motorcycle 20, wheeled drive unknown 20.
- StartTime and StopTime from power and weight (450 defs):
  efficiency 0.75 tracked, 0.8 half-track, 0.85 wheeled; rolling resistance 0.05 / 0.045 / 0.035 x g, never
  more than 75 percent of the power at the real top speed; pull at the middle of the top gear
  ap = eff x P / (m x V real x (second top share + 1) / 2); StartTime = game top / (ap - rolling), 1 to 120 s;
  StopTime = game top / rolling, at most 30 s.
- Check: game hold speed on 10 deg against 2/3 of the real figure: mean -0.10 km/h, mean of the gap 1.79 km/h.
- StartTime clamped: Opel Blitz family (8 defs) at 120 s, k50_tractor and Goliath at 1 s.
- 21 defs have no power or weight figure and keep StartTime and StopTime: ab41, gun_carrier_3_inch, np_sdkfz231,
  sdkfz232, sdkfz4, universal_carrier, universal_carrier_ptrs, wasp, fiat626, fiat626_art, fiat626_inf, guzzi-sa500,
  horch, isuzutx40, isuzutx40_inf, isuzutx40art, isuzutx40_aa, isuzutx40_eng, isuzutx40_mort, type97, universal.

## 4. Gearbox families (85 researched, 83 used)

Real km/h per gear as found or estimated; the game keeps the shares (gear km/h / top km/h) x MaxSpeed.

| family                 | F/R  | tag  | defs | forward km/h (real)                            |
|------------------------|------|------|------|------------------------------------------------|
| olvar_tiger1           | 8/4  | [H1] | 9    | 2.8 4.3 6.2 9.2 14.1 20.9 30.5 45.4            |
| olvar_tiger2           | 8/4  | [E]  | 8    | 2.6 3.9 5.7 8.4 12.9 19.1 27.9 41.5            |
| porsche_electric       | 1/1  | [E]  | 2    | 30.0                                           |
| ak7200                 | 7/1  | [E]  | 10   | 4.1 8.0 13.0 19.5 28.5 39.5 55.0               |
| ssg76                  | 6/1  | [E]  | 29   | 4.5 8.4 13.6 20.4 29.4 42.0                    |
| ssg77                  | 6/1  | [E]  | 18   | 4.3 8.0 13.0 19.4 28.0 40.0                    |
| srg_variorex           | 10/1 | [E]  | 3    | 4.4 6.0 8.1 10.9 14.8 20.0 27.0 36.6 49.5 67.0 |
| praga_wilson           | 5/1  | [E]  | 5    | 4.4 9.0 16.0 26.5 42.0                         |
| m4_synchro             | 5/1  | [H]  | 40   | 4.1 9.9 17.2 27.6 42.0                         |
| torqmatic_m26          | 3/1  | [E]  | 4    | 13.0 26.0 48.0                                 |
| hydramatic_m24         | 8/4  | [E]  | 2    | 14.7 21.3 38.6 56.0                            |
| mb_h4_churchill        | 4/1  | [E]  | 9    | 3.5 8.0 14.4 24.9                              |
| mb_z5_cromwell         | 5/1  | [E]  | 8    | 5.8 12.2 23.0 39.7 64.0                        |
| mb_z51r_centurion      | 5/2  | [E]  | 1    | 3.1 6.6 12.5 21.5 34.6                         |
| nuffield_crusader      | 4/1  | [E]  | 7    | 7.3 14.2 24.9 43.0                             |
| meadows_valentine      | 5/1  | [E]  | 4    | 3.6 6.5 10.8 16.3 24.0                         |
| leyland_matilda        | 6/1  | [E]  | 1    | 3.6 5.3 7.7 11.2 16.4 24.0                     |
| t34_4sp                | 4/1  | [E]  | 12   | 7.5 15.0 25.0 54.0                             |
| t34_5sp                | 5/1  | [E]  | 12   | 7.2 13.5 21.5 33.5 53.0                        |
| kv_5sp                 | 5/1  | [E]  | 8    | 5.3 9.5 15.8 24.2 35.0                         |
| kv_4x2                 | 8/2  | [E]  | 22   | 5.4 8.0 9.9 14.4 15.7 22.9 25.3 37.0           |
| chi_4x2                | 8/2  | [E]  | 9    | 4.9 8.8 9.0 14.7 16.3 24.4 26.4 44.0           |
| turan_6sp              | 6/1  | [E]  | 8    | 7.1 10.3 15.1 22.0 32.2 47.0                   |
| ital_4x2               | 8/2  | [E]  | 4    | 3.6 6.4 6.6 10.7 11.8 17.8 19.2 32.0           |
| ital_m15               | 8/2  | [H1] | 2    | 4.2 7.6 7.8 12.7 14.1 21.1 22.8 38.0           |
| gaz51_4sp              | 4/1  | [H1] | 3    | 6.9 14.2 26.0 44.0                             |
| zis5_4sp               | 4/1  | [H1] | 9    | 6.8 12.0 24.5 45.0                             |
| gaz_aa_demult          | 4/1  | [E]  | 3    | 7.8 16.2 29.6 50.0                             |
| ford_4sp               | 4/1  | [E]  | 4    | 7.5 15.6 28.4 48.0                             |
| hydramatic_m5          | 4/1  | [H1] | 3    | 15.2 22.1 40.0 58.0                            |
| hydramatic_m24         | 8/4  | [H1] | 2    | 14.7 21.3 38.6 56.0                            |
| synchro5_light         | 5/1  | [E]  | 3    | 5.6 13.6 23.8 38.3 58.0                        |
| torqmatic_900t         | 3/1  | [E]  | 1    | 21.7 38.1 89.0                                 |
| praga_wilson_cv        | 5/1  | [E]  | 6    | 5.0 9.2 16.0 26.0 42.0                         |
| zf_fg35                | 5/1  | [E]  | 2    | 4.4 8.1 14.1 22.9 37.0                         |
| zf_fg31                | 5/1  | [E]  | 2    | 4.8 8.8 15.2 24.8 40.0                         |
| zf_ssg46               | 6/1  | [E]  | 3    | 4.0 6.8 11.2 18.0 27.2 40.0                    |
| zf_ssg48               | 6/1  | [E]  | 1    | 6.0 10.2 16.8 27.0 40.8 60.0                   |
| borgward_b4            | 1/1  | [H1] | 1    | 38.0                                           |
| goliath303             | 1/1  | [E]  | 1    | 11.5                                           |
| rso01                  | 4/1  | [E]  | 2    | 2.7 5.5 10.1 17.0                              |
| bt5_4sp                | 4/1  | [E]  | 1    | 7.8 17.2 31.2 52.0                             |
| bt7_3sp                | 3/1  | [E]  | 6    | 13.0 28.6 52.0                                 |
| t26_5sp                | 5/1  | [E]  | 1    | 3.7 6.8 11.8 19.2 31.0                         |
| l3_4x2                 | 4/1  | [E]  | 3    | 6.3 13.9 25.2 42.0                             |
| m13_4x2                | 4/1  | [E]  | 1    | 6.0 13.2 24.0 40.0                             |
| p26_5sp                | 5/1  | [E]  | 1    | 4.8 8.8 15.2 24.8 40.0                         |
| meadows_tetrarch       | 5/1  | [E]  | 2    | 7.7 14.1 24.3 39.7 64.0                        |
| toldi_l60              | 5/1  | [E]  | 4    | 6.0 11.0 19.0 31.0 50.0                        |
| vz35_6x6               | 6/6  | [E]  | 1    | 3.4 5.8 9.5 15.3 23.1 34.0                     |
| hago_4x2               | 4/1  | [E]  | 2    | 6.8 14.9 27.0 45.0                             |
| chiha_4x2              | 4/1  | [E]  | 11   | 5.7 12.5 22.8 38.0                             |
| willys_t84             | 3/1  | [H]  | 8    | 38.6 66 104.6                                  |
| dodge_wc_4sp           | 4/1  | [H1] | 2    | 13.6 28.2 51.5 87                              |
| warner_t93             | 5/1  | [E]  | 8    | 9.5 16.4 32 57.5 72                            |
| m3ht_spicer3461        | 4/1  | [H]  | 12   | 14.5 27.4 41.8 72.4                            |
| m5ht_ihc               | 4/1  | [E]  | 7    | 13.5 25.5 39.1 67.6                            |
| m3a1_scout             | 4/1  | [H]  | 1    | 17.9 28.3 52 89.3                              |
| m8_m20                 | 4/1  | [E]  | 2    | 17.8 28.2 51.8 89                              |
| staghound_hydramatic   | 4/1  | [E]  | 3    | 23.3 33.8 61.4 89                              |
| eight_rad              | 6/6  | [H1] | 1    | 8 14.5 22.5 30.6 53.1 80.5                     |
| tatra_234              | 6/6  | [E]  | 8    | 9.8 17.6 25.9 34.2 61.1 90                     |
| sixrad_231             | 5/1  | [E]  | 1    | 9.2 16 31.1 55.9 70                            |
| horch_801_ac           | 5/1  | [E]  | 2    | 10.5 18.3 35.5 63.9 80                         |
| horch_901              | 5/1  | [E]  | 3    | 11.9 20.5 40 71.9 90                           |
| opel_blitz             | 5/1  | [E]  | 10   | 11.2 19.4 37.7 67.9 85                         |
| hanomag_u50            | 4/1  | [E]  | 20   | 10.5 19.8 30.3 52.5                            |
| variorex_250           | 7/3  | [E]  | 7    |                                                |
| zf_g55_8t              | 4/1  | [E]  | 2    | 10 18.9 28.9 50                                |
| zf_12t                 | 4/1  | [E]  | 4    | 10.2 19.3 29.5 51                              |
| zis5_4sp               | 4/1  | [H1] | 9    | 9.1 16 32.6 60                                 |
| zis6_demult            | 4/1  | [E]  | 2    | 8.3 14.7 29.9 55                               |
| gaz_aa_4sp             | 4/1  | [H1] | 4    | 14.1 29.1 53.3 90                              |
| daimler_preselector    | 5/5  | [E]  | 3    | 10.5 18.3 35.5 63.9 80                         |
| humber_4x2             | 4/1  | [E]  | 1    | 11.3 23.3 42.6 72                              |
| bedford_oy             | 4/1  | [E]  | 4    | 10.2 21 38.5 65                                |
| truck_4sp_generic      | 4/1  | [E]  | 8    | 9.4 19.4 35.5 60                               |
| truck_5sp_generic      | 5/1  | [E]  | 5    | 8.6 14.8 28.9 51.9 65                          |
| truck_4x2range_generic | 4/1  | [E]  | 11   | 9.4 19.4 35.5 60                               |
| dualdrive_ac_generic   | 5/5  | [E]  | 5    | 10.3 17.8 34.6 62.3 78                         |
| universal_carrier      | 4/1  | [E]  | 2    | 7.5 15.5 28.4 48                               |
| vw_typ82               | 4/1  | [E]  | 3    | 17.8 30.9 51.2 80                              |
| vw_typ166              | 5/1  | [E]  | 1    | 6 17.8 30.9 51.2 80                            |
| moto_4sp               | 4/0  | [E]  | 5    | 28.1 46.8 65.5 85                              |
| moto_3sp               | 3/0  | [E]  | 2    | 40 68 100                                      |

Low range or converter gears added in front: willys_t84 x2.0 [H] (TM 9-803 low range 12 mph against 24),
warner_t93 x2.6, m3ht_spicer3461 x1.9, hydramatic_m24 x1.67, torqmatic_m26 and torqmatic_900t x2.0 (converter),
and x2.0 [E] for m5ht_ihc, m3a1_scout, m8_m20, staghound_hydramatic, hanomag_u50, zf_g55_8t, zf_12t, zis6_demult,
humber_4x2, truck_4x2range_generic, gaz_aa_demult, hydramatic_m5, l3_4x2, m13_4x2, chiha_4x2.
variorex_250: no per-gear data: 7 gears on a log spread from 6 to 76 km/h [E].

### Sources and notes per family

- olvar_tiger1 ([H1]): Maybach Olvar OG 40 12 16 (preselector, semi-automatic). Reverse km/h (real): 2.6 4.0 5.8 8.6.
    Sources: panzerbasics.com Tiger E driving page (top gear 0.98, total reduction 10.339, 45.265 km/h at 3000 rpm,
    37.72 at 2500); per-gear list via search snippet of community.battlefront.com topic 49301 (site refused direct
    fetch)
    note: forward [H1]; reverse speeds [E] = forward gears 1-4 x0.93 (reverse idler), no reverse figure found. Governed
    2500 rpm gives 37.7 km/h top with the same shares
- olvar_tiger2 ([E]): Maybach Olvar OG 40 12 16 B. Reverse km/h (real): 3.4 5.1 7.5 11.1 [H1] (IL-2 Tiger I sheet shares, at 41.5 top), sourced 2026-12-12 (robz-reverse-sources.md), was 2.4 3.7 5.3 7.8. Sources: gear count 8F 4R:
    Wikipedia Tiger II; speeds from relative olvar_tiger1 scaled to 41.5 km/h top
    note: relative olvar_tiger1, same box family with heavier final drive; shares identical
- porsche_electric ([E]): Porsche-Siemens petrol-electric drive (no gearbox). Reverse km/h (real): 9.0. Sources:
    electric drive per Wikipedia Elefant; no per-step data found
    note: stepless; for the game use evenly spread shares (0.2 0.4 0.6 0.8 1.0) or one gear. Reverse 9 km/h is an
    estimate (about 0.3 of top)
- ak7200 ([E]): ZF AK 7-200 (7F 1R synchromesh). Reverse km/h (real): 4.1 [H] (IL-2 Panther D sheet, at 55 top), sourced 2026-12-12 (robz-reverse-sources.md), was 4.1 [E], the same. Sources: gear count: panther1944.de motor and
    transmission page, Wikipedia Panther; speeds = typical ZF synchromesh spread
    note: no per-gear source reachable (Spielberger Panther appendix holds it). Governed 2500 rpm (Ausf A/G, Jagdpanther
    46 km/h) = same shares
- ssg76 ([E]): ZF SSG 76 (6F 1R synchromesh). Reverse km/h (real): 5.8 [H] (IL-2 Pz IV G sheet, at 42 top), sourced 2026-12-12 (robz-reverse-sources.md), was 4.6. Sources: gear count: Wikipedia StuG IV, WW2 ZF
    gearbox draft page (Spielberger p143); 6th gear 1:1 and final ratios from forum.il2sturmovik.com 78767 citing
    Spielberger/Doyle/Jentz Panzer IV und seine Abarten
    note: top 40.5 km/h at 3000 rpm in 6th (same post); lower gear shares are a typical spread estimate
- ssg77 ([E]): ZF SSG 77 (6F 1R synchromesh). Reverse km/h (real): 5.5 [H] (IL-2 Pz III M / StuG III G sheets, at 40 top), sourced 2026-12-12 (robz-reverse-sources.md), was 4.4. Sources: gear count 6F 1R: WW2 ZF gearbox draft
    page (Chamberlain p64; Jentz Pz Tracts 3-2 p84) - a redesigned SSG 76
    note: relative ssg76 shares; Pz III top 40 km/h was a wear limit, last 2 gears used as Schongaenge per
    forum.warthunder.com 239576
- srg_variorex ([E]): Maybach SRG 328 145 Variorex (10F 1R preselector). Reverse km/h (real): 4.4. Sources: gear count
    10+1: WW2 ZF gearbox draft page (Chamberlain p72, Jentz Pz Tracts 3-2 pp11-12); 67 km/h theoretical top per
    forum.warthunder.com 239576 poster
    note: geometric spread estimate 4.4..67 km/h; in service governed to 40 km/h (about 8th gear). Game keeps 5 gears:
    use the upper 5 below 40 or rescale
- praga_wilson ([E]): Praga-Wilson Typ CV (5F 1R preselector). Reverse km/h (real): 4.0. Sources: gear count 5+1
    Praga-Wilson Typ CV: quartermastersection.com Hetzer, tank-afv.com Hetzer, Wikipedia Panzer 38(t)
    note: speeds = typical preselector spread; same box in Pz 38(t), Marder III, Grille
- m4_synchro ([H]): Spicer synchromesh 5F 1R (M3/M4 medium family). Reverse km/h (real): 5.4. Sources:
    theshermantank.com transmission page (ratios, final drive 2.84, Jumbo 3.36); forum.warthunder.com 1388 (M4A3 42 fwd
    / 5.4 rev, R975 38 / 4.9) agrees with the ratios
    note: speeds computed from ratios at 42 km/h (Ford GAA 2600 rpm); R975 2400 rpm and GM diesel tops differ, shares
    identical. M3 Lee, M7, M12, M10, M36, Achilles use the same box
- torqmatic_m26 ([E]): Torqmatic: torque converter + 3F 1R planetary. Reverse km/h (real): 10.0. Sources: type and 3F
    1R: Hunnicutt Pershing (recalled, not re-checked online)
    note: converter multiplies torque so steps are soft; speeds are an estimate
- hydramatic_m24 ([E]): Twin Hydra-Matic 4F 1R + 2-range transfer (8F 4R). Reverse km/h (real): 13.0. Sources: M24
    chassis drive type: Hunnicutt Stuart (recalled); Hydra-Matic ratios recalled, not re-checked online
    note: fwd_kmh lists the 4 high-range speeds only; low range about x0.6 of these [E]
- mb_h4_churchill ([E]): Merritt-Brown H4 (4F 1R, regenerative steer). Reverse km/h (real): 1.4 [H] (IL-2 Churchill IV sheet, at 24.9 top), sourced 2026-12-12 (robz-reverse-sources.md), was 3.0. Sources: gear count 4F
    1R: Science Museum Group object co24578, Wikipedia Churchill
    note: shares are a typical spread; Churchill top differs by variant (20-25 km/h), shares the same. Black Prince =
    strengthened H41 same family
- mb_z5_cromwell ([E]): Merritt-Brown Z5 (5F 1R). Reverse km/h (real): 3.8. Sources: gear count 5F 1R: Wikipedia
    Cromwell (recalled)
    note: shares a typical spread; 3.7 final drive 64 km/h, reduced final drive 51 km/h same shares. Comet and
    Challenger use the Z5
- mb_z51r_centurion ([E]): Merritt-Brown Z51R (5F 2R). Reverse km/h (real): 3.1 6.6. Sources: gear count 5F 2R:
    Wikipedia Centurion (recalled)
    note: relative mb_z5_cromwell shares
- nuffield_crusader ([E]): Nuffield 4F 1R constant mesh. Reverse km/h (real): 6.5. Sources: gear count 4F 1R: Wikipedia
    Crusader (recalled)
    note: shares a typical spread
- meadows_valentine ([E]): Meadows Type 22 5F 1R. Reverse km/h (real): 3.6. Sources: gear count 5F 1R: Wikipedia
    Valentine (recalled)
    note: shares a typical spread; Bishop and Archer on the Valentine chassis
- leyland_matilda ([E]): Leyland/Wilson 6F 1R preselector. Reverse km/h (real): 3.6. Sources: gear count 6F 1R:
    Wikipedia Matilda II (recalled)
    note: geometric spread estimate
- t34_4sp ([E]): T-34 4F 1R sliding-mesh. Reverse km/h (real): 7.7 [H] (T-34-85 manual 1949, at 54 top), sourced 2026-12-12 (robz-reverse-sources.md), was 7.5. Sources: gear count 4F: ru.wikipedia T-34 (T-34M
    brief: replace 4-speed by 5-speed), chris-intel-corner.blogspot.com 2013/01 (4-speed, hard 2nd-3rd shift)
    note: large gap 3rd to 4th is historical; speeds are an estimate
- t34_5sp ([E]): T-34 5F 1R constant mesh (from 1943). Reverse km/h (real): 8.2 [H] (T-34-85 manual 1949, at 53 top), sourced 2026-12-12 (robz-reverse-sources.md), was 7.2. Sources: gear count 5F: ru.wikipedia
    T-34, chris-intel-corner.blogspot.com 2013/01 (5-speed standard from 1943, some T-34-85 still 4-speed)
    note: speeds an estimate; the T-34-85 manual on archive.org (rukovodstvo po materialnoj chasti T-34-85) has the
    table, scanned PDF not read
- kv_5sp ([E]): KV 5F 1R tractor-type. Reverse km/h (real): 4.2. Sources: gear count: ru.wikipedia KV-1 (five-speed
    tractor-type box)
    note: shares a typical spread; KV-2 and KV-8 same box
- kv_4x2 ([E]): KV-1S / IS 4F 1R + 2-range demultiplier (8F 2R). Reverse km/h (real): 4.1 14.4 [H] (IS manual 1944, at 37 top; high range doubted as usable), sourced 2026-12-12 (robz-reverse-sources.md), was 5.4 8.0. Sources: tankarchives.com
    2016/05 IS-2 vs IS-3 (gearbox 8 gear); ru.ruwiki IS-2 (four-stage box) via search snippet
    note: speeds = 4-speed typical spread x range step 1.46 (estimate). KV-1S/SU-152 top 43, KV-85 40, IS 37: same
    shares
- chi_4x2 ([E]): Japanese 4F 1R x high/low range (8F 2R). Reverse km/h (real): 4.9 8.8. Sources: none found online
    (Wikipedia Chi-He silent, tanks-encyclopedia refused automated reading); relative Type 97 Chi-Ha layout (recalled)
    note: whole row an estimate
- turan_6sp ([E]): Turan preselector box (Skoda T-21 origin). Reverse km/h (real): 7.1. Sources: none found online
    (en/hu Wikipedia silent, tanks-encyclopedia refused)
    note: gear count doubtful: some recall a 6F 6R Wilson preselector; verify before relying on reverse
- ital_4x2 ([E]): Fiat-Ansaldo 4F 1R x 2-range (8F 2R) (M11/39 to M14/41). Reverse km/h (real): 3.6 6.4. Sources: none
    reached online (it.wikipedia M14/41 silent); relative M15/42 which it.wikipedia gives as 8F 2R
    note: whole row an estimate
- ital_m15 ([H1]): M15/42 manual 8F 2R. Reverse km/h (real): 4.2 7.6. Sources: it.wikipedia M15/42 (cambio manuale con
    otto marce avanti e due retromarce)
    note: gear count [H1], speeds [E] (relative ital_4x2 shares)
- gaz51_4sp ([H1]): GAZ-51 truck type 4F1R (T-60). Reverse km/h (real): 5.6. Sources: https://ru.wikipedia.org/wiki/?-60
    (gearbox from GAZ-51); https://ru.wikipedia.org/wiki/???-51 (ratios)
    note: speeds = ratios scaled to 44 km/h top; ru wiki T-60 also says "with demultiplier" (doubt: maybe 8F2R, low
    range ratio unknown)
- zis5_4sp ([H1]): ZiS-5 truck type 4F1R (T-70; SU-76M two boxes). Reverse km/h (real): 5.9. Sources:
    https://ru.wikipedia.org/wiki/?-70 (4F1R from ZiS-5 parts); https://ru.wikipedia.org/wiki/???-5_(??????????)
    (ratios)
    note: truck ratios assumed carried over; speeds scaled to 45 km/h real top (T-70, SU-76M ~44-45)
- gaz_aa_demult ([E]): GAZ-AA 4F1R + GAZ-AAA range unit (8F2R). Reverse km/h (real): 6.4. Sources:
    https://ru.wikipedia.org/wiki/?-20_???????????? (4-speed + GAZ-AAA demultiplier, crawl 2-2.5 km/h)
    note: high range only; shares from GAZ-51/GAZ-MM ratio line 6.40/3.09/1.69/1.00 R7.82 (GAZ-AA lineage); low range
    crawl 2-2.5 km/h [H1]
- ford_4sp ([E]): Ford (Canada/UK) truck 4F1R. Reverse km/h (real): 6.1. Sources:
    https://en.wikipedia.org/wiki/Universal_Carrier (Ford V8, 4-speed)
    note: shares assumed = Ford heavy truck 4-speed 6.40/3.09/1.69/1.00 R7.82 (same line as GAZ-51), not confirmed;
    Matilda I (Fordson 4-speed) same shares at 13 km/h top
- hydramatic_m5 ([H1]): twin Hydra-Matic 4F1R + transfer (M5/M5A1). Reverse km/h (real): 13.5. Sources:
    https://en.wikipedia.org/wiki/Hydramatic (ratios); https://afvdatabase.com/usa/m5stuart.html (4F1R twin)
    note: high-range speeds scaled to 58 km/h; reverse [E] assumes Hydra-Matic reverse 4.30; transfer low range not
    included
- hydramatic_m24 ([H1]): twin Hydra-Matic + 2-speed transfer (8F4R). Reverse km/h (real): 13.0. Sources:
    https://en.wikipedia.org/wiki/Hydramatic (ratios); https://tankmuseum.org/tank-nuts/tank-collection/m24-chaffee (35
    mph)
    note: high range 4 gears given (low range ratio unknown); reverse [E] assumes 4.30; 8F4R per afvdatabase/Wikipedia
- synchro5_light ([E]): synchromesh 5F1R (M3 light tank, LVT). Reverse km/h (real): 7.5. Sources: estimate from relative
    M4 Synchromesh 7.56/3.11/1.78/1.11/0.73 R5.65
    note: M3 light 5F1R synchromesh known; per-gear spread borrowed from M4 box; LVT-4 same shares at 32 km/h
- torqmatic_900t ([E]): Torqmatic 900T converter + 3F1R (M18). Reverse km/h (real): 32 [H] (TM 9-755 via en.wikipedia, reverse cruising), sourced 2026-12-12 (robz-reverse-sources.md), was 21.7. Sources:
    https://www.usautoindustryworldwartwo.com/General%20Motors/detroit-transmission.htm (3F1R; M26 Torqmatic ratios
    4.105/2.337/1.0)
    note: shares borrowed from M26 Torqmatic; torque converter blurs gear speeds; reverse assumed = 1st
- praga_wilson_cv ([E]): Praga-Wilson Typ CV preselector 5F1R. Reverse km/h (real): 5.0. Sources:
    https://en.wikipedia.org/wiki/Panzer_38(t) (5+1 Praga-Wilson CV);
    https://de.wikipedia.org/wiki/Panzerkampfwagen_38(t)
    note: gear count [H]; per-gear speeds not found (in Panzer Tracts 18): typical 5-speed spread; Grille M / Marder III
    M same box, engine governed lower
- zf_fg35 ([E]): ZF FG 35 5F1R (Pz I A). Reverse km/h (real): 4.4. Sources:
    https://en.wikipedia.org/wiki/User:MinorProphet/Draft_subpages/WW2_ZF_gearboxes
    note: gear count [H1]; per-gear typical 5-speed spread
- zf_fg31 ([E]): ZF FG 31 5F1R (Pz I B). Reverse km/h (real): 4.8. Sources:
    https://en.wikipedia.org/wiki/User:MinorProphet/Draft_subpages/WW2_ZF_gearboxes
    note: gear count [H1]; per-gear typical 5-speed spread
- zf_ssg46 ([E]): ZF SSG 46 6F1R (Pz II F). Reverse km/h (real): 4.0. Sources:
    https://en.wikipedia.org/wiki/User:MinorProphet/Draft_subpages/WW2_ZF_gearboxes;
    https://en.wikipedia.org/wiki/Panzer_II
    note: gear count [H1]; per-gear typical 6-speed spread; game takes 5 (drop 1st or merge)
- zf_ssg48 ([E]): ZF SSG 48 6F1R (Luchs). Reverse km/h (real): 6.0. Sources:
    https://en.wikipedia.org/wiki/User:MinorProphet/Draft_subpages/WW2_ZF_gearboxes
    note: gear count [H1]; per-gear typical 6-speed spread
- borgward_b4 ([H1]): Borgward B IV single ratio 1F1R. Reverse km/h (real): 10.0. Sources:
    https://en.wikipedia.org/wiki/Borgward_IV (1 forward, 1 reverse)
    note: single forward gear (share 1.0); reverse speed [E] guess ~1/4 of forward
- goliath303 ([E]): Goliath Sd.Kfz. 303 (Zuendapp SZ 7) unknown. Reverse km/h (real): 11.5. Sources: none found
    note: no gearbox data; treated like B IV single ratio, reverse = forward (remote demolition vehicle)
- rso01 ([E]): Steyr RSO/01 truck-type 4F1R. Reverse km/h (real): 2.2. Sources:
    https://de.wikipedia.org/wiki/Raupenschlepper_Ost (17 km/h; manual D 638/1 not online)
    note: no gearbox data found; truck 4-speed spread (GAZ-51 line) assumed
- bt5_4sp ([E]): BT 4F1R (BT-5, BT-7 1935). Reverse km/h (real): 7.8. Sources: https://ru.wikipedia.org/wiki/??-7 (1935:
    4-speed, 1937: 3-speed)
    note: gear count [H1]; per-gear typical 4-speed spread
- bt7_3sp ([E]): BT-7 1937 3F1R. Reverse km/h (real): 13.0. Sources: https://ru.wikipedia.org/wiki/??-7 (1937 model:
    3-speed replaced 4-speed)
    note: gear count [H1]; per-gear typical 3-speed spread
- t26_5sp ([E]): T-26 (Vickers 6-ton) 5F1R. Reverse km/h (real): 3.7. Sources: Vickers 6-ton lineage (5F1R, not
    re-checked this run)
    note: gear count [I]; per-gear typical 5-speed spread
- l3_4x2 ([E]): L3 4F1R + reduction (8F2R). Reverse km/h (real): 6.3. Sources: none found this run
    note: Italian 4-speed with range unit assumed; high range only
- m13_4x2 ([E]): M13/40-M15/42 4F1R + range (8F2R). Reverse km/h (real): 6.0. Sources: none found this run
    note: Semovente M15/42 chassis; high range only
- p26_5sp ([E]): P26/40 5F1R. Reverse km/h (real): 4.8. Sources: none found this run
    note: gear count [I]
- meadows_tetrarch ([E]): Meadows 5F1R (Tetrarch). Reverse km/h (real): 7.7. Sources: none found this run
    note: gear count [I]
- toldi_l60 ([E]): Landsverk L-60 type 5-speed planetary (Toldi). Reverse km/h (real): 6.0. Sources:
    https://en.wikipedia.org/wiki/Landsverk_L-60 (five-speed planetary)
    note: relative L-60; one source says Toldi had another (automatic?) box: conflict; Nimrod (L-62 hull) mapped here
- vz35_6x6 ([E]): Skoda LT vz.35 pneumatic-servo 6F6R. Reverse km/h (real): 3.4 5.8 9.5 15.3 23.1 34.0. Sources:
    https://en.wikipedia.org/wiki/LT_vz._35 (six-speed, table "6 x 6")
    note: gear count [H1]; reverse assumed same 6 speeds as forward; per-gear typical 6-speed spread
- hago_4x2 ([E]): Type 95 Ha-Go 4F1R (+range?). Reverse km/h (real): 6.8. Sources:
    https://lonesentry.com/manuals/japanese-tanks/medium-tanks.html (Chi-Ha relative)
    note: relative Chi-Ha box; range unit for Ha-Go unconfirmed
- chiha_4x2 ([E]): Type 97 Chi-Ha 4F1R high-low range (8F2R). Reverse km/h (real): 5.7. Sources:
    https://lonesentry.com/manuals/japanese-tanks/medium-tanks.html (MIS 1943: 4F1R high low range; text also says 5F1R)
    note: gear count [H1] with conflict; high range only; per-gear typical 4-speed spread
- willys_t84 ([H]): Warner T-84 3F1R + Spicer 18 two-speed transfer. Reverse km/h (real): 29. Sources: TM 9-803 (1944)
    par.3 performance: max allowable speeds per gear
    note: high range; low range 12 21 33 mph, rev 9 mph = factor ~1.97 slower
- dodge_wc_4sp ([H1]): New Process 4F1R, single-speed transfer (WC-51..55). Reverse km/h (real): 11.1. Sources:
    dodgepowerwagon.com spec (postwar Power Wagon, same box) + ford-trucks forum; TM 9-808 says 4F1R; TM 9-2800 M6 max
    54 mph
    note: kmh derived from ratios with top 54 mph (TM 9-2800 M6); no low range on WC (transfer 1:1)
- warner_t93 ([E]): Warner T93 5F1R (overdrive 5th) + two-speed transfer. Reverse km/h (real): 9.6. Sources:
    en.wikipedia GMC CCKW + Studebaker US6 (T93 5-speed, direct 4th, overdrive 5th, 2-speed transfer); ratios not
    confirmed online this run
    note: ratios = commonly published T93 set, from memory, check TM 9-801/TM 9-1801; high range; CCKW low range ~2.6x
    slower, US6 Timken T-79 low ~1.5-2x [E]
- m3ht_spicer3461 ([H]): Spicer 3461 constant mesh 4F1R + two-speed transfer (White 160AX). Reverse km/h (real): 12.9.
    Sources: TM 9-2800 (1943) pages M2, M3A1, M16 (Lone Sentry transcription): cruising speed per gear 9 17 26 45 mph;
    afvdatabase gearbox name
    note: TM gives cruising speed per gear (high range); reverse [E] ~8 mph (near 1st); low range factor not found [E]
    ~1.9
- m5ht_ihc ([E]): IHC 4F1R + two-speed transfer (M5/M5A1/M14/M17). Reverse km/h (real): 15.5 [H] (TM 9-707, at 67.6 top), sourced 2026-12-12 (robz-reverse-sources.md), was 12.1. Sources: TM 9-2800 M5
    page: 4 speeds, max 42 mph, governed 2600 rpm; per-gear not given
    note: shares from relative M3 half-track (TM 9-2800), scaled to 42 mph
- m3a1_scout ([H]): Spicer/Clark 4F1R + two-speed transfer (Hercules JXD). Reverse km/h (real): 15.3. Sources: TM 9-2800
    scout car M3A1 (cruising speed per gear); TM 9-705 (rev 9.5/5.05 mph, 4th 55.5/29.5 mph high/low)
    note: high range; low range factor 1.88 (TM 9-705)
- m8_m20 ([E]): Warner Gear synchronized 4F1R + two-speed transfer (Hercules JXD). Reverse km/h (real): 12.7 [H1] (TM 9-1743 ratios, at 89 top), sourced 2026-12-12 (robz-reverse-sources.md), was 15.2. Sources:
    afvdatabase M8 (gearbox name, 4F1R); per-gear not found (TM 9-743 not readable here)
    note: shares from relative M3A1 scout car (same Hercules JXD engine), scaled to 89 km/h; low range ~1.9 [E]
- staghound_hydramatic ([E]): 2x GM Hydramatic 4F1R + two-speed transfer (8F2R). Reverse km/h (real): 20.7. Sources:
    ratios = 1940s civil Hydramatic set from memory; not confirmed online this run
    note: automatic; high range shown; low range factor unknown [E] ~2
- eight_rad ([H1]): 3-speed x 2-range constant mesh, 6F6R, dual drive (Sd.Kfz. 231/232 8-Rad). Reverse km/h (real): 8
    14.5 22.5 30.6 53.1 80.5. Sources: Tactical and Technical Trends No.32 (Aug 1943) via lonesentry.com: overall ratios
    and road speeds at 3000 rpm
    note: ratios are OVERALL (incl. final drive 5.222); 6F > game max 5: drop 1st (5 mph) or 2nd; reverse = same 6
    ratios (rear driver) [E]
- tatra_234 ([E]): 6F6R dual drive (Sd.Kfz. 234, Tatra 103 diesel). Reverse km/h (real): 9.8 17.6 25.9 34.2 61.1 90.
    Sources: en.wikipedia Sd.Kfz. 234 / Tank Museum: six forward and six reverse; per-gear not found
    note: shares from relative 8-Rad (TTT No.32), scaled to 90 km/h; reverse = forward [E]
- sixrad_231 ([E]): Daimler-Benz/Bussing-NAG/Magirus 6x4 truck box, front + rear driver. Reverse km/h (real): 9.3.
    Sources: none found this run
    note: typical 5-speed truck spread (relative Warner T93 shares); real 6-Rad had a rear driving position, reverse
    speed may equal a low forward gear
- horch_801_ac ([E]): Horch 5F1R crash (Sd.Kfz. 221/222/223). Reverse km/h (real): 10.7. Sources: TTT No.38 (Nov 1943)
    via lonesentry.com: crash gearbox 5 speed and 1 reverse (gear count [H1]); speeds not given
    note: speeds = typical 5-speed spread (relative Warner T93 shares) scaled to 80; 1st is an off-road crawler gear
- horch_901 ([E]): Horch 4F + Gelandegang 1R (Kfz 15, Horch 901). Reverse km/h (real): 12. Sources: none found this run
    note: relative Horch 801 armoured car box (same maker); typical 5-speed shares
- opel_blitz ([E]): Opel Blitz 3.6 5F1R. Reverse km/h (real): 11.5 [H1] (Opel table 1934-37, OCR, at 85 top), sourced 2026-12-12 (robz-reverse-sources.md), was 11.3. Sources: de.wikipedia Opel Blitz 3,6: 5-Gang, 85
    km/h (gear count [H1]); per-gear not found (D 669/19 cited)
    note: shares from relative Warner T93 (also GM 5-speed with tall top); Maultier uses same box, scale to its top
- hanomag_u50 ([E]): Hanomag U 50 4F1R x 2 ranges (8F2R), Sd.Kfz. 11 / 251. Reverse km/h (real): 9.3. Sources:
    en.wikipedia Sd.Kfz. 11 (Hanomag U 50, 4F1R, high/low) = gear count [H1]; per-gear not found
    note: high range shares from relative M3 half-track (TM 9-2800); low range factor unknown [E] ~2
- variorex_250 ([E]): Maybach Variorex SRG 102 128 H semi-automatic 7F3R (Sd.Kfz. 10 / 250). Reverse km/h (real): 6.4 10.5 15.2 at 76 top [H1] (IL-2 Sd.Kfz. 10/5 sheet shares), sourced 2026-12-12 (robz-reverse-sources.md), was none.
    Sources: MinorProphet ZF-gearbox draft (wikipedia user page) lists Sd.Kfz.10 D7 Variorex 7/3; per-gear not found
    note: game max 5: use top 5 forward; suggest shares 0.25 0.4 0.55 0.75 1.0 [E] typical; reverse ~8 km/h [E]
- zf_g55_8t ([E]): ZF G 55 4F1R x 2 ranges (8F2R), Sd.Kfz. 7. Reverse km/h (real): 8.9. Sources: MinorProphet ZF draft
    citing Panzer Tracts 22-4 (G 55 4/1 x2) = count [H1]; ww2db/oocities: range 3.5-50 km/h
    note: high range shares from relative M3 half-track; lowest gear in low range ~3.5 km/h
- zf_12t ([E]): ZF 4F1R x 2 ranges (8F2R), Sd.Kfz. 8 DB 10. Reverse km/h (real): 9.1. Sources: MinorProphet ZF draft (DB
    10 manual: ZF 4+1 x2) = count [H1]
    note: shares from relative M3 half-track; low range ~2x [E]
- zis5_4sp ([H1]): ZIS-5 4F1R. Reverse km/h (real): 7.9. Sources: ru.wikipedia ZIS-5 (avtomobil) spec table
    note: conflict: Za Rulem article gives 5.95 2.84 1.76 1.00 (maybe AMO-3 / early box); no low range
- zis6_demult ([E]): ZIS-5 4F1R + 2-speed demultiplier (ZIS-6, 8F2R). Reverse km/h (real): 7.2. Sources: gearbox ratios
    ru.wikipedia ZIS-5 [H1]; demultiplier ratio not found
    note: high range shown; low range factor unknown, ~1.5 [E] (relative ZIS-6 typical)
- gaz_aa_4sp ([H1]): GAZ-AA / GAZ-MM 4F1R (Ford AA type). Reverse km/h (real): 11.5. Sources: ru.wikipedia GAZ-67
    (gearbox = modernised GAZ-AA box, ratios listed)
    note: kmh shown for top 90 (GAZ-67); scale to each vehicle top; GAZ-67 and BA-64 single-speed transfer, no low range
- daimler_preselector ([E]): Wilson 5-speed preselector + fluid flywheel, fwd/rev transfer (5F5R). Reverse km/h (real):
    10.5 18.3 35.5 63.9 80. Sources: Commercial Motor 4 Feb 1944 (Daimler scout car: all five ratios in both directions)
    = count [H1]; per-gear not found
    note: typical 5-speed spread (relative Warner T93 shares); reverse = forward speeds
- humber_4x2 ([E]): Humber 4F1R + two-speed transfer (8F2R). Reverse km/h (real): 9.2. Sources: none found this run
    note: typical 4-speed truck spread (relative GAZ-AA ratios); low range ~2 [E]
- bedford_oy ([E]): Bedford 4F1R. Reverse km/h (real): 8.3. Sources: none found this run
    note: typical 4-speed truck spread (relative GAZ-AA ratios)
- truck_4sp_generic ([E]): 4F1R truck box (Isuzu TX40, Lancia 1ZM, Type 93 AC, Fiat 626 base). Reverse km/h (real): 7.7.
    Sources: none found this run
    note: typical 4-speed truck spread (relative GAZ-AA ratios), kmh at 60 top; scale per vehicle
- truck_5sp_generic ([E]): 5F1R truck box (Fiat 626 NLM, Botond 38M). Reverse km/h (real): 8.7. Sources: none found this
    run
    note: typical 5-speed spread (relative Warner T93), kmh at 65 top; Botond also had low range [E]
- truck_4x2range_generic ([E]): 4F1R x 2 ranges (8F2R) off-road truck (SPA Dovunque 35, Lancia 3Ro, SOMUA MCG, Ho-Ha).
    Reverse km/h (real): 7.7. Sources: none found this run
    note: high range, typical 4-speed spread (relative GAZ-AA); low range ~2 [E]; gear counts not verified
- dualdrive_ac_generic ([E]): dual-drive armoured car box, reverse = forward (AB 41, Csaba, Panhard 178, AS.42). Reverse
    km/h (real): 10.3 17.8 34.6 62.3 78. Sources: none found this run
    note: from memory: AB 41 6F4R, Csaba 5F5R(?), Panhard 178 4F4R; typical 5-speed spread; scale per vehicle
- universal_carrier ([E]): Ford 4F1R (Ford V8). Reverse km/h (real): 6.1. Sources: en.wikipedia Universal Carrier: Ford
    V8 with four-speed gearbox (count [H1]); per-gear not found
    note: typical 4-speed spread (relative GAZ-AA, also Ford-type box)
- vw_typ82 ([E]): VW unsynchronised 4F1R + portal hubs. Reverse km/h (real): 9.0 [H] (TM E9-803, at 80 top), sourced 2026-12-12 (robz-reverse-sources.md), was 15.1. Sources: de.wikipedia VW Kubelwagen:
    unsynchronised 4-speed, ca. 80 km/h (count [H1]); ratios from memory, not confirmed
    note: reverse ~ 0.85 of 1st [E]
- vw_typ166 ([E]): VW 4F + Gelandegang 1R, 4WD (Schwimmwagen). Reverse km/h (real): 9.7 [H1] (de.wikipedia Typ 166 ratios and TM E9-803, at 80 top), sourced 2026-12-12 (robz-reverse-sources.md), was 12. Sources: none found this run
    note: relative Typ 82 box plus a crawler gear (~6 km/h) engaged with 4WD
- moto_4sp ([E]): motorcycle 4F, no reverse (BMW R12, M-72, Guzzi Alce). Reverse km/h (real): none. Sources: none found
    this run
    note: typical motorcycle spread; no reverse gear (game needs one: push speed ~3 km/h)
- moto_3sp ([E]): motorcycle 3F (Harley WLA no reverse; Rikuo Type 97 3F1R sidecar). Reverse km/h (real): none. Sources:
    none found this run
    note: typical spread; Rikuo 97 sidecar has a reverse gear [E] ~8 km/h

## 5. Examples (from loco.report.tsv)

The example table (real, 2/3, game km/h per gear, reverse, family, MaxSlope, StartTime, 10 deg hold) is in
BALANCE.md 0zzzw; every def is in loco.report.tsv of the records.

## 6. Slopes

climb = steepest grade the vehicle holds by power in its 1st gear (section 1 item 6). Rows with climb
below MaxSlope are short by power: section 7.

| vehicle                                      | MaxSlope deg | tag  | climb deg | defs |
|----------------------------------------------|--------------|------|-----------|------|
| 15 cm StuIG 33B                              | 30           | [H1] | 90        | 1    |
| 17pdr SP Achilles (M10 GMC hull, GM 6046 twi | 26.6         | [H]  | 38.8      | 2    |
| 38/42M Botond B                              | 20           | [H1] | 90        | 2    |
| 38M Toldi I                                  | 36           | [H1] | 46.1      | 2    |
| 38M Toldi II                                 | 36           | [H1] | 44        | 1    |
| 39M Csaba                                    | 30           | [H1] | 27.4      | 1    |
| 40M Csaba (command)                          | 30           | [E]  | 27.4      | 1    |
| 40M Nimrod (SPAAG on Toldi chassis)          | 40           | [H1] | 35.3      | 1    |
| 40M Turan I                                  | 45           | [H1] | 26.3      | 2    |
| 41M Turan II                                 | 45           | [H1] | 24.9      | 2    |
| 43M Turan III (prototype)                    | 45           | [E]  | 22.6      | 2    |
| 43M Zrinyi II                                | 45           | [H1] | 24.1      | 1    |
| 44M Zrinyi I                                 | 45           | [E]  | 26.1      | 1    |
| 8.8 cm Flak 18 (Sfl.) auf Zgkw 12t           | 24           | [E]  | 30.2      | 1    |
| Archer SP 17pdr (Valentine chassis, GMC dies | 32           | [H1] | 37        | 1    |
| Aufklaerungspanzer 38(t) (2 cm, Sd.Kfz. 140/ | 29           | [E]  | 51.1      | 1    |
| BA-11 (petrol)                               | 22           | [H1] | 48.2      | 1    |
| BA-64B                                       | 36           | [H1] | 34.4      | 1    |
| Bedford OYD 3 t                              | 17           | [E]  | 20.4      | 4    |
| Bishop (25-pdr on Valentine II)              | 32           | [H1] | 27.4      | 1    |
| BM-13-16 on ZiS-6                            | 18           | [E]  | 90        | 1    |
| BM-31-12 on Studebaker US6                   | 25           | [E]  | 90        | 1    |
| BM-8-24 (82 mm rocket launcher on T-60 chass | 34           | [E]  | 24.1      | 1    |
| BM-8-48 (model on a CCKW-type chassis)       | 30           | [E]  | 90        | 1    |
| BMW R12 with sidecar                         | 40           | [H1] | 62.5      | 3    |
| Borgward B IV Ausf C Panzerjaeger Wanze      | 24           | [E]  | 5.8       | 1    |
| BT-42 (Finnish assault gun on BT-7 hull)     | 35           | [H1] | 38        | 1    |
| BT-5                                         | 37           | [H]  | 90        | 1    |
| BT-7 (1935 / 1935 commander / 1937)          | 40           | [H]  | 32.4      | 4    |
| BT-7A (76 mm artillery tank)                 | 42           | [H1] | 33.7      | 1    |
| Carro Armato M11/39 (37 mm L/40 hull gun, tw | 40           | [H1] | 38.3      | 1    |
| Carro Armato P26/40                          | 30           | [E]  | 38.4      | 1    |
| Centurion Mk 1 (17-pdr)                      | 25           | [H1] | 83        | 1    |
| Churchill AVRE (Mk III/IV hull)              | 34           | [H1] | 36.7      | 1    |
| Churchill Crocodile (Mk VII)                 | 34           | [H1] | 47.8      | 1    |
| Churchill Kangaroo (turretless Mk III/IV)    | 34           | [E]  | 37.2      | 1    |
| Churchill Mk IX (Mk III/IV re-turreted, appl | 34           | [E]  | 42.3      | 1    |
| Churchill Mk V CS (Mk IV hull, 95 mm)        | 34           | [H1] | 37.2      | 1    |
| Churchill Mk VII                             | 34           | [H1] | 47.8      | 1    |
| Comet I A34 (Meteor)                         | 31           | [H1] | 59.9      | 2    |
| Cromwell Mk IV (75 mm, Meteor, 3.7:1 final d | 25           | [H1] | 61.9      | 1    |
| Cromwell Mk VI (95 mm CS, Meteor, early 3.7: | 25           | [H1] | 61.9      | 1    |
| Cromwell Mk VII (75 mm, Meteor, reduced fina | 25           | [H1] | 90        | 1    |
| Cromwell Mk VIII (95 mm CS, Meteor, reduced  | 25           | [H1] | 90        | 1    |
| Cruiser Mk VIII Challenger A30 (Meteor)      | 31           | [H1] | 76.8      | 2    |
| Crusader I / II / CS (Liberty engine, govern | 30           | [H1] | 36.3      | 3    |
| Crusader III (Cruiser Mk VI, 6pdr; crusader_ | 32           | [H1] | 33.5      | 2    |
| Crusader III AA Mk I (Bofors 40 mm), Crusade | 32           | [E]  | 33.5      | 1    |
| Crusader III AA Mk II (twin Oerlikon 20 mm), | 32           | [E]  | 33.5      | 1    |
| Daimler armoured car Mk I                    | 30           | [H1] | 25.9      | 2    |
| Daimler armoured car Mk II, Littlejohn       | 30           | [E]  | 25.9      | 1    |
| Dodge WC-51/52 3/4-ton weapons carrier       | 31           | [H]  | 63.2      | 1    |
| Dodge WC-55 M6 37 mm GMC                     | 31           | [H]  | 44.2      | 1    |
| Fiat 626 NLM                                 | 25           | [E]  | -         | 3    |
| Fiat-Ansaldo AB 41                           | 23           | [H1] | -         | 1    |
| Flakpanzer I (2 cm Flak 38 on Panzer I Ausf. | 30           | [H]  | 35.7      | 2    |
| Flakpanzer IV Kugelblitz (Pz IV chassis, HL1 | 30           | [H1] | 47.4      | 1    |
| Flakpanzer IV Ostwind                        | 30           | [H1] | 50        | 2    |
| Flakpanzer IV Wirbelwind                     | 30           | [H]  | 49.5      | 1    |
| Flammpanzer 38 (Hetzer hull, flamethrower)   | 25           | [E]  | 32.3      | 1    |
| Flammpanzer III Ausf. M                      | 30           | [H]  | 51.7      | 1    |
| GAZ-67 / 67B                                 | 38           | [E]  | 59.8      | 1    |
| GAZ-67B                                      | 38           | [H1] | 68        | 1    |
| GAZ-AAA with 4M quad Maxim                   | 27           | [H1] | 35        | 1    |
| GMC CCKW 2.5-ton 6x6                         | 30           | [H1] | 90        | 1    |
| GMC CCKW 353                                 | 30           | [H1] | 90        | 4    |
| GMC CCKW 750-gallon fuel tanker              | 30           | [H1] | 90        | 1    |
| Goliath Sd.Kfz. 303 (petrol)                 | 30           | [E]  | 19        | 1    |
| Grille Ausf. M (15 cm sIG 33 on 38(t) Ausf.  | 30           | [H]  | 46.7      | 1    |
| Grille Ausf. M (Sd.Kfz. 138/1, 15 cm sIG 33) | 30           | [H]  | 55.6      | 1    |
| Hanomag K 50 crawler tractor                 | 30           | [E]  | 90        | 1    |
| Harley-Davidson WLA                          | 20           | [E]  | 44.3      | 1    |
| Horch 901 (medium car, 4 seats)              | 17           | [E]  | -         | 1    |
| Horch 901 Kfz 15                             | 31           | [H1] | 48.8      | 2    |
| Humber armoured car Mk II                    | 26           | [E]  | 53        | 1    |
| Hummel Sd.Kfz. 165 (HL120)                   | 30           | [H1] | 46.2      | 1    |
| Infantry Tank A43 Black Prince               | 30           | [E]  | 41.9      | 1    |
| Infantry Tank Mk II A12 Matilda II [I] from  | 30           | [H1] | 25.6      | 1    |
| Infantry Tank Mk III Valentine III [I] from  | 32           | [H1] | 27.7      | 2    |
| Infantry Tank Mk IV Churchill IV (6pdr; mkiv | 34           | [H1] | 37        | 2    |
| IS-1 (IS-85)                                 | 38           | [H1] | 30.2      | 2    |
| IS-2 model 1943 (IS-122, early)              | 36           | [H]  | 28.9      | 2    |
| IS-2 model 1944                              | 36           | [H]  | 28.9      | 6    |
| ISU-122                                      | 36           | [H1] | 28.9      | 4    |
| ISU-152                                      | 36           | [H]  | 28.9      | 2    |
| Isuzu TX40 / Type 94 truck                   | 17           | [E]  | -         | 4    |
| Isuzu Type 94 with AA gun                    | 17           | [E]  | -         | 1    |
| Isuzu Type 94 with mortar                    | 17           | [E]  | -         | 1    |
| Jagdpanther Sd.Kfz. 173 (HL230)              | 30           | [H1] | 90        | 3    |
| Jagdpanzer 38(t) Hetzer (Praga AC/2800)      | 25           | [H1] | 32.3      | 2    |
| Jagdpanzer 38(t) Hetzer (veteran def)        | 25           | [H1] | 32.3      | 1    |
| Jagdpanzer IV Ausf. F (75 mm L/48)           | 30           | [H1] | 42.1      | 2    |
| Jagdtiger                                    | 35           | [H]  | 90        | 2    |
| KV-1 model 1940 (L-11)                       | 36           | [H1] | 36.1      | 1    |
| KV-1 model 1941 (F-32)                       | 36           | [H1] | 34.2      | 1    |
| KV-1 model 1942 (cast turret, ZiS-5)         | 36           | [H1] | 42.5      | 3    |
| KV-1S                                        | 36           | [H1] | 31.3      | 3    |
| KV-2                                         | 36           | [H]  | 43.8      | 1    |
| KV-8 (flame tank on KV-1 M1941 hull)         | 36           | [E]  | 33.3      | 1    |
| KV-85                                        | 36           | [H1] | 31.1      | 2    |
| L3/35 (twin Breda 38 MG)                     | 40           | [H1] | 90        | 1    |
| L3/35 Lf (flamethrower)                      | 40           | [H1] | 90        | 1    |
| L3/35 with 20 mm Solothurn (L3 cc)           | 40           | [H1] | 90        | 1    |
| Lancia 1ZM                                   | 17           | [E]  | 19.9      | 1    |
| Lancia 3Ro                                   | 26           | [E]  | 90        | 1    |
| LVT-4 Water Buffalo                          | 31           | [H1] | 90        | 1    |
| M-72 with sidecar                            | 20           | [E]  | 36.1      | 1    |
| M10 GMC (GM 6046 twin diesel)                | 26.6         | [H]  | 38.4      | 3    |
| M12 GMC 155 mm (M3 chassis, R975)            | 31           | [H]  | 90        | 2    |
| M15A1 CGMC                                   | 31           | [H]  | 45.3      | 1    |
| M16 MGMC                                     | 31           | [H]  | 45.8      | 1    |
| M18 Hellcat (76 mm GMC)                      | 31           | [H1] | 43.6      | 1    |
| M19 MGMC twin 40 mm (M24 chassis)            | 31           | [H]  | 19.3      | 1    |
| M2 / M2A1 halftrack car                      | 31           | [H]  | 50.2      | 2    |
| M20 armored utility car                      | 31           | [E]  | 44        | 1    |
| M24 Chaffee                                  | 31           | [H1] | 18        | 1    |
| M26 Pershing                                 | 30           | [H]  | 24        | 2    |
| M3 Grant / Lee (R975 radial)                 | 31           | [H]  | 64.6      | 2    |
| M3 Lee / Grant (R975 radial)                 | 31           | [H]  | 64.6      | 1    |
| M3 Stuart (early)                            | 31           | [H1] | 54.6      | 2    |
| M36 GMC 90 mm (M10A1 hull, Ford GAA)         | 31           | [H]  | 51.1      | 2    |
| M36B1 (M4A3 hull, Ford GAA)                  | 31           | [H1] | 56        | 1    |
| M3A1 halftrack                               | 31           | [H]  | 48        | 2    |
| M3A1 scout car                               | 31           | [H]  | 59.5      | 1    |
| M4 81 mm mortar carrier                      | 31           | [E]  | 50.2      | 1    |
| M4 Sherman (R975 radial), early              | 31           | [H]  | 53.1      | 1    |
| M4A1 (R975 radial)                           | 31           | [H]  | 53.1      | 1    |
| M4A1 (Sherman II, British) (R975)            | 31           | [H]  | 53.1      | 1    |
| M4A1(76)W (R975)                             | 31           | [H1] | 49.6      | 1    |
| M4A1(76)W (Sherman IIA, British) (R975)      | 31           | [H1] | 49.6      | 1    |
| M4A2 (GM 6046 twin diesel)                   | 31           | [H]  | 40.8      | 2    |
| M4A3 flame tank (Ford GAA) [I] from name     | 31           | [E]  | 64.5      | 1    |
| M4A3 with T1E3 "Aunt Jemima" mine exploder ( | 31           | [E]  | 64.5      | 3    |
| M4A3 with T34 Calliope rocket launcher (prop | 31           | [E]  | 64.5      | 1    |
| M4A3(105) (Ford GAA)                         | 31           | [H]  | 64.5      | 1    |
| M4A3(75)W (Ford GAA)                         | 31           | [H]  | 64.5      | 1    |
| M4A3E2 Jumbo (Ford GAA)                      | 31           | [H]  | 63.9      | 1    |
| M4A3E2 Jumbo, 76 mm field refit (Ford GAA)   | 31           | [H]  | 63.9      | 2    |
| M4A3E8 "Fury" (Ford GAA)                     | 31           | [H1] | 57.5      | 1    |
| M4A3E8 (M4A3(76)W HVSS) (Ford GAA)           | 31           | [H1] | 57.5      | 1    |
| M4A4 (Chrysler A57 multibank)                | 31           | [H]  | 57.3      | 1    |
| M5 / M5A1 halftrack (IHC), in game name M5A1 | 31           | [H]  | 46.1      | 6    |
| M5A1 halftrack (assumed from folder)         | 31           | [H]  | 46.1      | 1    |
| M5A1 Stuart                                  | 31           | [H1] | 25.1      | 2    |
| M7 Priest 105 mm (M3 chassis, R975)          | 31           | [H]  | 90        | 2    |
| M8 Greyhound                                 | 31           | [H1] | 44        | 1    |
| M8 HMC Scott (75 mm howitzer)                | 31           | [H1] | 24.3      | 1    |
| Marder III Ausf. H (7.5 cm Pak 40, Sd.Kfz. 1 | 30           | [H]  | 33.1      | 1    |
| Marder III Ausf. M (7.5 cm Pak 40/3)         | 30           | [H]  | 42.4      | 2    |
| Matilda I (A11)                              | 30           | [E]  | 48.1      | 1    |
| Moto Guzzi Alce 500 (desc: Guzzi 500)        | 20           | [E]  | -         | 1    |
| Nashorn (Sd.Kfz. 164)                        | 30           | [H1] | 49.4      | 3    |
| Opel Blitz 3.6-36S                           | 30           | [H1] | 26.9      | 8    |
| Opel Blitz Maultier (Sd.Kfz. 3) half-track   | 30           | [H1] | 39.2      | 1    |
| OT-34 flame tank (1942)                      | 35           | [E]  | 35.1      | 1    |
| OT-34-85 flame tank                          | 35           | [E]  | 30        | 1    |
| Panhard 178 (AMD 35)                         | 45           | [H1] | 24.3      | 1    |
| Panther Ausf. A/G (governed HL 230)          | 30           | [H]  | 90        | 6    |
| Panther Ausf. D                              | 30           | [H]  | 78.6      | 1    |
| Panzer 38(t) Ausf. B                         | 29           | [H]  | 37.2      | 1    |
| Panzer I Ausf. B                             | 30           | [H]  | 59.3      | 2    |
| Panzer II Ausf. F                            | 30           | [H]  | 58.2      | 1    |
| Panzer II Ausf. L Luchs                      | 30           | [H1] | 35.6      | 1    |
| Panzer IV/70 (V) (75 mm L/70 StuK 42 [I] fro | 30           | [H1] | 46.1      | 3    |
| Panzerjager Tiger (P) Elefant                | 22           | [H1] | 49.6      | 2    |
| Pz.Kpfw. III Ausf. E/F (HL 120 TRM)          | 30           | [H]  | 90        | 3    |
| Pz.Kpfw. III Ausf. J/L                       | 30           | [H]  | 57.4      | 4    |
| Pz.Kpfw. III Ausf. M/N                       | 30           | [H]  | 51.7      | 5    |
| Pz.Kpfw. IV Ausf. D/E/F                      | 30           | [H]  | 60.7      | 3    |
| Pz.Kpfw. IV Ausf. G                          | 30           | [H]  | 50.8      | 3    |
| Pz.Kpfw. IV Ausf. H/J                        | 30           | [H]  | 48.2      | 5    |
| Pz.Kpfw. KV-1 756(r) (captured KV-1, 7.5 cm  | 36           | [E]  | 32        | 1    |
| Rikuo Type 97 with sidecar                   | 20           | [E]  | -         | 1    |
| Sd.Kfz. 232 (8-Rad), 8 wheels, 2 cm KwK 30   | 26           | [H1] | -         | 1    |
| SdKfz 222                                    | 26           | [H1] | 32        | 1    |
| SdKfz 223                                    | 26           | [H1] | 34.9      | 1    |
| SdKfz 231 (6-Rad)                            | 20           | [H1] | -         | 1    |
| SdKfz 234/1                                  | 30           | [H1] | 43        | 2    |
| SdKfz 234/2 Puma                             | 30           | [H1] | 42.3      | 2    |
| SdKfz 234/3                                  | 30           | [H1] | 42.2      | 2    |
| SdKfz 234/4                                  | 30           | [H1] | 43        | 2    |
| SdKfz 250 family                             | 24           | [H1] | 90        | 7    |
| SdKfz 251 family                             | 24           | [H1] | 38.1      | 20   |
| SdKfz 4/1 Panzerwerfer 42 (Maultier)         | 24           | [E]  | -         | 1    |
| SdKfz 7 8 t tractor                          | 24           | [H1] | 40.9      | 1    |
| SdKfz 7/2 (3.7 cm Flak)                      | 30           | [H1] | 49.4      | 1    |
| SdKfz 8 12 t tractor                         | 24           | [H1] | 43.8      | 2    |
| SdKfz 8 with 8.8 cm Flak (desc: SdKfz 8 Flak | 24           | [E]  | 30.2      | 1    |
| Semovente da 149/40 (modified M15/42 chassis | 40           | [E]  | 45.2      | 2    |
| Semovente da 75/18 M41 (M14/41 chassis) [I]  | 45           | [H1] | 48        | 1    |
| Semovente da 90/53 (M14/41 chassis)          | 45           | [H1] | 51.4      | 2    |
| Semovente M15/42 contraereo (20/70 quadruplo | 40           | [E]  | 90        | 1    |
| Sherman V with RP-3 "Tulip" rails (M4A4 hull | 31           | [H]  | 57.3      | 1    |
| Sherman VC Firefly (M4A4 hull) [I]           | 31           | [H]  | 57        | 4    |
| SOMUA MCG/MCL S303(f) with 8 cm R-Vielfachwe | 20           | [E]  | 90        | 1    |
| SPA Dovunque 35                              | 17           | [E]  | 49.1      | 6    |
| SPA Dovunque 35 with 20 mm Breda             | 17           | [E]  | 49.1      | 1    |
| SPA-Viberti AS.42 Sahariana (47 mm)          | 23           | [H1] | 28.1      | 1    |
| SS-Ki (Soko Sagyo Ki) engineer vehicle, flam | 30           | [E]  | 80.1      | 3    |
| Staghound Mk I (T17E1)                       | 29.7         | [H]  | 29.6      | 2    |
| Staghound Mk III                             | 29.7         | [E]  | 29.6      | 1    |
| Steyr RSO/01                                 | 30           | [H1] | 90        | 1    |
| StuG III Ausf. E                             | 30           | [H]  | 56.1      | 1    |
| StuG III Ausf. F and F/8                     | 30           | [H]  | 51        | 2    |
| StuG III Ausf. G                             | 30           | [H]  | 49        | 3    |
| StuG IV                                      | 30           | [H]  | 52.4      | 2    |
| StuH 42                                      | 30           | [H1] | 48.7      | 2    |
| Sturmpanzer IV Brummbaer early series (Pz IV | 30           | [H1] | 40.2      | 1    |
| Sturmpanzer IV Brummbar                      | 30           | [H]  | 40.2      | 1    |
| Sturmtiger (Sturmmorser Tiger)               | 35           | [H]  | 90        | 1    |
| SU-100                                       | 35           | [H]  | 35.7      | 2    |
| SU-122                                       | 35           | [H1] | 33.3      | 1    |
| SU-152 (KV-1S chassis)                       | 36           | [H]  | 29        | 1    |
| SU-76M                                       | 28           | [H1] | 42.8      | 2    |
| SU-85                                        | 35           | [H]  | 31.4      | 2    |
| T-20 Komsomolets                             | 32           | [H]  | 64.2      | 2    |
| T-26 model 1939                              | 40           | [H]  | 36.9      | 1    |
| T-34 recovery tractor (T-34-T, turretless)   | 35           | [E]  | 42        | 2    |
| T-34-57 (ZiS-4, 1941)                        | 35           | [E]  | 38.1      | 1    |
| T-34-76 (1941/1942, V-2-34)                  | 35           | [H1] | 35.1      | 5    |
| T-34-76 captured (Pz.Kpfw. T-34 747(r))      | 35           | [E]  | 35.1      | 1    |
| T-34-76 with applique armour (ekranami)      | 35           | [E]  | 33.8      | 1    |
| T-34-85                                      | 35           | [H1] | 30        | 4    |
| T-34-85 captured (Finnish / German)          | 35           | [E]  | 30        | 3    |
| T-60                                         | 34           | [H1] | 24.1      | 1    |
| T-70                                         | 32           | [H]  | 32.8      | 2    |
| T15 75 mm GMC (no source found; read as M3 7 | 31           | [E]  | 48        | 1    |
| T19 105 mm HMC                               | 31           | [E]  | 48        | 1    |
| T26E4 Super Pershing                         | 31           | [H1] | 32.5      | 2    |
| T48 57 mm GMC (SU-57)                        | 31           | [H]  | 44.1      | 3    |
| TACAM R-2 (ZiS-3 76 mm on R-2 / LT vz.35)    | 29           | [E]  | 53        | 1    |
| TACAM T-60 (F-22 76 mm on T-60)              | 29           | [H1] | 19.3      | 1    |
| Tetrarch Mk VII (A17)                        | 30           | [H1] | 41.8      | 2    |
| Tiger I Ausf E                               | 35           | [H]  | 90        | 7    |
| Tiger I early (Ausf H1, smoke dischargers)   | 35           | [H]  | 90        | 1    |
| Tiger II (Henschel turret)                   | 35           | [H]  | 90        | 5    |
| Tiger II (Porsche turret)                    | 35           | [H]  | 90        | 1    |
| Type 1 Chi-He (240 hp diesel)                | 33.7         | [E]  | 43.2      | 1    |
| Type 1 Ho-Ha halftrack                       | 20           | [E]  | 90        | 2    |
| Type 1 Ho-Ni I (75 mm SPG)                   | 34           | [H]  | 71.6      | 1    |
| Type 1 Ho-Ni II (105 mm SPG)                 | 34           | [H1] | 65.2      | 1    |
| Type 2 Ho-I (Chi-He chassis)                 | 33.7         | [E]  | 44.8      | 1    |
| Type 3 Chi-Nu                                | 33.7         | [H]  | 45        | 1    |
| Type 3 Ho-Ni III (75 mm tank destroyer)      | 34           | [H]  | 59.2      | 1    |
| Type 4 Chi-To (400 hp diesel)                | 30           | [E]  | 39.7      | 2    |
| Type 4 Ha-To 300 mm SP mortar                | 30           | [E]  | 41        | 1    |
| Type 4 Ho-Ro (150 mm SPG)                    | 34           | [H1] | 63.7      | 1    |
| Type 4 Ke-Nu (Ha-Go hull, Chi-Ha turret)     | 33           | [H1] | 33.8      | 1    |
| Type 5 Chi-Ri                                | 30           | [H1] | 45.5      | 2    |
| Type 5 Ho-Ri (Chi-Ri chassis, 105 mm casemat | 30           | [E]  | 45        | 2    |
| Type 93 armoured car (desc: Type 92)         | 20           | [E]  | 57.6      | 1    |
| Type 95 Ha-Go                                | 33           | [H1] | 34.2      | 1    |
| Type 97 Chi-Ha (57 mm)                       | 34           | [H1] | 77        | 1    |
| Type 97 Chi-Ha 120 mm short gun (navy)       | 34           | [H1] | 67.6      | 1    |
| Type 97 ShinHoto Chi-Ha (47 mm)              | 34           | [H1] | 67.6      | 1    |
| Universal Carrier                            | 30           | [H1] | -         | 1    |
| Universal Carrier                            | 20           | [E]  | -         | 1    |
| Universal Carrier Wasp flamethrower          | 30           | [E]  | -         | 1    |
| Universal Carrier with PTRS (Soviet lend-lea | 30           | [E]  | -         | 1    |
| Universal Carrier, 3-inch mortar             | 30           | [E]  | -         | 1    |
| VW Typ 82 Kuebelwagen                        | 40           | [H1] | 34.3      | 1    |
| VW Type 166 Schwimmwagen                     | 40           | [H1] | 90        | 1    |
| VW Type 82 Kuebelwagen                       | 40           | [H1] | 34.3      | 2    |
| Wespe (Sd.Kfz. 124)                          | 30           | [H]  | 46.8      | 2    |
| Willys MB                                    | 31           | [H]  | 63.6      | 5    |
| Willys MB with armour and .50 M2HB (field co | 31           | [H]  | 63.6      | 1    |
| Willys MB with AT gun                        | 31           | [H]  | 63.6      | 1    |
| Willys MB with twin bazooka                  | 31           | [H]  | 63.6      | 1    |
| ZiS-30 (57 mm on Komsomolets)                | 32           | [H1] | 80.1      | 1    |
| ZiS-5                                        | 15           | [H1] | 49.8      | 4    |
| ZSU-37 (SU-76M chassis)                      | 25           | [H1] | 41.3      | 1    |

### Slope sources (wave 23 mob research; grade, then the sources line)

- 15 cm StuIG 33B: 30 deg [H1]. QMS Sturminfanteriegeschuetz 33B
- 17pdr SP Achilles (M10 GMC hull, GM 6046 twin diesel): 26.6 deg [H]. quartermastersection.com Achilles (27 kph
    x-country, 31 deg, 29.6 t, ford 0.91); TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M10 (50% grade, 66,000 lb,
    13.5 psi, ford 36 in, ditch 72 in, wall 24 in); Wikipedia (en) 17pdr SP Achilles (375 hp, 29.6 t)
- 38/42M Botond B: 20 deg [H1]. Quartermaster Section 38M Raba Botond (20 deg, 0.70 m, 2000 kg, 6x4); Wikipedia 38M
    Botond (2000 kg, 70 hp, 6x4)
- 38M Toldi I: 36 deg [H1]. QMS 911 38M Toldi I (8.5 t, road 50, 36 deg, ford 0.7, trench 1.77, step 0.6, cc not given);
    ruWP ????? (8.5 t, 40 deg, ford 0.7, trench 1.75, step 0.6, 0.62); enWP 8.5 t 155-160 bhp; deWP 155 PS
- 38M Toldi II: 36 deg [H1]. QMS 912 / 913 Toldi II / IIA (8.7 / 9.35 t, road 50 / 48, 36 deg, ford 0.7, trench 1.77,
    step 0.6); enWP Toldi IIA 9.35 t
- 39M Csaba: 30 deg [H1]. Quartermaster Section 39M Csaba (5950 kg, 30 deg, 1.0 m ford, 0.50 m obstacle, 4x4); Wikipedia
    39M Csaba (5.95 t, Ford V8 90 hp)
- 40M Csaba (command): 30 deg [E]. Quartermaster Section 39M Csaba (5950 kg, 30 deg, 1.0 m ford, 0.50 m obstacle, 4x4);
    Wikipedia 39M Csaba (5.95 t, Ford V8 90 hp)
- 40M Nimrod (SPAAG on Toldi chassis): 40 deg [H1]. QMS 917 Nimrod (10.5 t, road 50, 40 deg, ford 0.7, trench 1.77, step
    0.6); enWP 10.9 t 155 hp; ruWP 10.5 t; deWP 10.5 t 155 PS
- 40M Turan I: 45 deg [H1]. QMS 40M Turan I; RUW Turan; ENW 40M Turan
- 41M Turan II: 45 deg [H1]. QMS 41M Turan II; RUW Turan
- 43M Turan III (prototype): 45 deg [E]. RUW Turan (project figures)
- 43M Zrinyi II: 45 deg [H1]. QMS 40/43M Zrinyi II; ENW 43M Zrinyi (via search)
- 44M Zrinyi I: 45 deg [E]. QMS Zrinyi II (base)
- 8.8 cm Flak 18 (Sfl.) auf Zgkw 12t: 24 deg [E]. Wikipedia Sd.Kfz. 8 (20 t for the 8.8 cm Flak 18 Sfl., cited
    Chamberlain and Doyle; 51/21 km/h); grade, hp, ford from Sd.Kfz 8 tractor (QS, Wikipedia)
- Archer SP 17pdr (Valentine chassis, GMC diesel): 32 deg [H1]. Wikipedia (en) Archer (8 mph / 13 off road, 192 bhp GMC
    6-71, 15 t); quartermastersection.com Archer (16 kph x-country, 32 deg, 16.3 t, ford 0.91, trench 2.36, obstacle
    0.84)
- Aufklaerungspanzer 38(t) (2 cm, Sd.Kfz. 140/1): 29 deg [E]. QMS 498 Flakpanzer 38(t) on the same Ausf M chassis (9.8
    t, Praga AC, road 42, cc 15, 29 deg, ford 0.9, trench 1.86, step 0.8)
- BA-11 (petrol): 22 deg [H1]. ru.wikipedia BA-11 (8.13 t, 80 hp table / 93 boosted, 73 km/h, 22 deg on dirt, 0.6 m
    ford, 6x4)
- BA-64B: 36 deg [H1]. ru.wikipedia BA-64 (2.43 t BA-64B, 54 hp, 36 deg, 0.9 m ford, 0.35 m ditch, 0.25 m wall, 4x4);
    Wikipedia BA-64 (2.4 t, 50 hp); Quartermaster Section 22 cross-country (speed job)
- Bishop (25-pdr on Valentine II): 32 deg [H1]. quartermastersection.com Bishop (24 road / 14 x-country kph, 32 deg,
    ford 0.91, trench 2.28, obstacle 0.83); Wikipedia (en) Bishop (artillery) (24 km/h, 131 hp AEC A190, 17.5 t)
- BM-13-16 on ZiS-6: 18 deg [E]. Quartermaster Section ZiS-6 (4230 kg, 55/20 kph, 18 deg, 0.60 m, 6x4); ru.wikipedia
    ZiS-6 (4230 kg curb, 73 hp, 6x4)
- BM-8-24 (82 mm rocket launcher on T-60 chassis): 34 deg [E]. ruWP ??-8-24 (5800 kg combat, 70 hp); rest = T-60
- BM-8-48 (model on a CCKW-type chassis): 30 deg [E]. Quartermaster Section GMC CCKW (7008 kg, 45/13 mph, 30 deg, 0.76
    m); armyvehicles.dk (0.76 m ford); Wikipedia GMC CCKW (4.0 t empty / 7.4 t loaded, 91.5 or 104 hp, 6x6)
- BMW R12 with sidecar: 40 deg [H1]. Quartermaster Section BMW R12 (188 kg, 85 kph, 40 deg, 0.25 m ford, combination);
    Wikipedia BMW R12 (162 kg dry solo, 18 hp single carb)
- BT-42 (Finnish assault gun on BT-7 hull): 35 deg [H1]. enWP BT-42 (15 t, M-17T 500 hp); deWP 15.5 t 500 PS; ruWP ??-42
    (14 t, 400 hp, 35 deg, ford 0.9, trench 2.0, step 0.55, 0.83)
- BT-5: 37 deg [H]. QMS 810 BT-5 (11.5 t, tracks cc 20, 40 deg, ford 0.9, trench 2.0, step 0.75); ruWP ??-5 (11.5 t, 400
    hp, 37 deg, ford 0.9, trench 2, step 0.55, 0.65 on tracks); enWP BT 11.5 t 400 hp
- BT-7 (1935 / 1935 commander / 1937): 40 deg [H]. ruWP ??-7 (13.9 t, 400 hp, cc 20, 42 deg, ford 1.2, trench 2.5, step
    0.75, 0.85 on tracks); QMS 811 BT-7 M1937 (13.9 t, 40 deg, ford 1.2, trench 2.0, step 0.75)
- BT-7A (76 mm artillery tank): 42 deg [H1]. ruWP ??-7 ?????????????? (14.0 t, 400 hp, 52 on tracks, 42 deg, ford 1.2,
    trench 2.5, step 0.75, 0.85)
- Carro Armato M11/39 (37 mm L/40 hull gun, twin Breda 38): 40 deg [H1]. quartermastersection.com M11/39 (33 road / 13
    x-country, 40 deg, 11.185 t, ford 1.0, trench 2.10, obstacle 0.80); Wikipedia (en) M11/39 (105 hp, 11,175 kg); FORM
    18 off road (speed job)
- Centurion Mk 1 (17-pdr): 25 deg [H1]. QMS 297-299 Centurion Mk I-III (43.2-50.7 t, Meteor, road 34, cc 24, ford
    1.3-1.43, trench 3.3, step 0.91-1.0, climb 25 deg Mk I, "60 deg" Mk II/III); enWP (Mk 3 50 LT, 650 hp, 21.5 mph);
    ruWP road 35 cc 25; deWP 51.8 t 34 km/h
- Churchill AVRE (Mk III/IV hull): 34 deg [H1]. QMS 340 Churchill AVRE (40 t, road 25, cc 13, 34 deg, ford 0.91, trench
    3.05, step 1.13); enWP Churchill 350 hp
- Churchill Crocodile (Mk VII): 34 deg [H1]. QMS 342 Churchill Crocodile Mk VII (40.6 t without trailer, road 21, cc 12,
    34 deg, ford 1.02, trench 3.05, step 1.13); ruWP Churchill Crocodile 40 t 350 hp
- Churchill Kangaroo (turretless Mk III/IV): 34 deg [E]. base QMS 317 Churchill Mk IV (39.6 t, road 25, cc 13, 34 deg,
    ford 0.8, trench 2.8, step 1.13)
- Churchill Mk IX (Mk III/IV re-turreted, appliqu?): 34 deg [E]. base QMS 316 Churchill Mk III (cc 13, 34 deg, ford
    0.91, trench 3.0, step 1.13); weight as Mk VII (heavier turret and applique)
- Churchill Mk V CS (Mk IV hull, 95 mm): 34 deg [H1]. QMS 318 Churchill Mk V CS (39.6 t, road 25, cc 13, 34 deg, ford
    0.8, trench 3.0, step 1.13); enWP Churchill 350 hp
- Churchill Mk VII: 34 deg [H1]. QMS 320 Churchill Mk VII (40.6 t, road 21, cc 13, 34 deg, ford 1.02, trench 3.05, step
    1.13); historyofwar Churchill VII (89,600 lb, 12.5 mph road, 8 mph cc, 350 hp, search result); deWP 20 / 13; ruWP
    ???????? (30 deg, ford 1.2, trench 3.65, step 0.75, 0.93)
- Comet I A34 (Meteor): 31 deg [H1]. Wikipedia (en) Comet (52.1 road / 23 cross country, 600 hp, 35 long t); Wikipedia
    (de) Comet (35,775 kg, 600 PS); quartermastersection.com Comet (47 road / 26 x-country, 31 deg, ford 1.0, trench
    2.44, obstacle 0.90, 33.2 t)
- Cromwell Mk IV (75 mm, Meteor, 3.7:1 final drive): 25 deg [H1]. Wikipedia (en) Cromwell (18 mph / 29 cross-country,
    600 hp, 28.0 t, ford 4 ft); quartermastersection.com Cromwell Mk IV (52 road / 29 x-country, 25 deg, 28 t, ford
    1.22, trench 2.25, obstacle 0.91); Wikipedia (de) Cromwell (600 PS)
- Cromwell Mk VI (95 mm CS, Meteor, early 3.7:1 final drive): 25 deg [H1]. Wikipedia (en) Cromwell (18 mph / 29
    cross-country, 600 hp, 28.0 t, ford 4 ft); quartermastersection.com Cromwell Mk IV (52 road / 29 x-country, 25 deg,
    28 t, ford 1.22, trench 2.25, obstacle 0.91); Wikipedia (de) Cromwell (600 PS)
- Cromwell Mk VII (75 mm, Meteor, reduced final drive): 25 deg [H1]. Wikipedia (en) Cromwell (18 mph / 29 cross-country,
    600 hp, 28.0 t, ford 4 ft); quartermastersection.com Cromwell Mk IV (52 road / 29 x-country, 25 deg, 28 t, ford
    1.22, trench 2.25, obstacle 0.91); Wikipedia (de) Cromwell (600 PS)
- Cromwell Mk VIII (95 mm CS, Meteor, reduced final drive): 25 deg [H1]. Wikipedia (en) Cromwell (18 mph / 29
    cross-country, 600 hp, 28.0 t, ford 4 ft); quartermastersection.com Cromwell Mk IV (52 road / 29 x-country, 25 deg,
    28 t, ford 1.22, trench 2.25, obstacle 0.91); Wikipedia (de) Cromwell (600 PS)
- Cruiser Mk VIII Challenger A30 (Meteor): 31 deg [H1]. quartermastersection.com Challenger (52 road / 24 x-country, 31
    deg, 33 t, ford 1.37, trench 2.59, obstacle 0.91); Wikipedia (en) Cruiser Mk VIII Challenger (600 hp, 32.0 t)
- Crusader I / II / CS (Liberty engine, governed): 30 deg [H1]. Wikipedia (en) Crusader (42 road / 24 off-road, 340
    bhp); Wikipedia (de) Crusader (Mk I 19.3 t, 43/24, Wattiefe 1 m, Graben 2.6, Klettern 0.69, 1.06 kg/cm2);
    quartermastersection.com Crusader Mk I (43/24, 30 deg, 19.1 t, ford 1.0, trench 2.29, obstacle 0.76) and Mk II (32
    deg, 19.3 t, obstacle 0.80)
- Crusader III (Cruiser Mk VI, 6pdr; crusader_mk6.mdl): 32 deg [H1]. quartermastersection.com Crusader Mk III (43/24
    [page says mph, clearly kph], 32 deg, 20.1 t, ford 0.99, trench 2.59, obstacle 0.67); Wikipedia (en) Crusader (24
    off-road, 340 bhp); Wikipedia (de) Crusader Mk III (22.12 t, 1.06 kg/cm2 for Mk I)
- Crusader III AA Mk I (Bofors 40 mm), Crusader III chassis: 32 deg [E]. as Crusader III (base chassis):
    quartermastersection.com Crusader Mk III; Wikipedia (en) Crusader
- Crusader III AA Mk II (twin Oerlikon 20 mm), Crusader III chassis: 32 deg [E]. as Crusader III (base chassis):
    quartermastersection.com Crusader Mk III; Wikipedia (en) Crusader
- Daimler armoured car Mk I: 30 deg [H1]. Quartermaster Section Daimler Armoured Car Mk I (7600 kg, 80/36 kph, 30 deg,
    1.42 m ford, 1.07 m trench, 0.69 m obstacle); Wikipedia Daimler AC (7.85 t, 95 hp text / 102 box, 1:2 inclines =
    26.6 deg, 4x4)
- Daimler armoured car Mk II, Littlejohn: 30 deg [E]. Quartermaster Section Daimler Armoured Car Mk I (7600 kg, 80/36
    kph, 30 deg, 1.42 m ford, 1.07 m trench, 0.69 m obstacle); Wikipedia Daimler AC (7.85 t, 95 hp text / 102 box, 1:2
    inclines = 26.6 deg, 4x4)
- Dodge WC-51/52 3/4-ton weapons carrier: 31.0 deg [H]. Quartermaster Section WC-51 (2315 kg, 54/13 mph, 30 deg, 0.60 m
    ford, 4x4); TM 9-2800 (1943, official, via Lone Sentry) M6 GMC on the WC-52 chassis (60 pct, 94 bhp); Wikipedia
    Dodge WC (2380 kg empty, 92 hp, 55 mph)
- Dodge WC-55 M6 37 mm GMC: 31.0 deg [H]. TM 9-2800 (1943, official, via Lone Sentry) 37 mm GMC M6 (7,050 lb gross, 94
    bhp, 54 mph, 60 pct, 35 in ford, 12 in obstacle, 4x4)
- Fiat-Ansaldo AB 41: 23 deg [H1]. Quartermaster Section AB 41 (7500 kg, 78/39 kph, 23 deg, 0.71 m, 0.40 m trench, 0.30
    m obstacle, 4x4); Italeri kit notes nearly 40 off road (speed job)
- Flakpanzer I (2 cm Flak 38 on Panzer I Ausf. A hull): 30 deg [H]. enWP Flakpanzer I (5.5 t, Krupp M 305 60 PS, 37
    km/h); deWP Flakpanzer I (30 deg, ford 0.6); QMS 494 (5.5 t, 30 deg, ford 0.58, trench 1.4, step 0.36, cc 18 with NL
    38 TR); QMS 425 Pz I Ausf A cc 16
- Flakpanzer IV Kugelblitz (Pz IV chassis, HL120 TRM): 30 deg [H1]. panzerworld.com Flakpanzer IV (Kugelblitz 23 t, 38
    max / 25 road / 20 x-country, 30 deg, 265 net hp, ford 0.80, trench 2.2, step 0.60, ground pressure 0.81 not clearly
    tied to Kugelblitz)
- Flakpanzer IV Ostwind: 30 deg [H1]. QMS Ostwind; RUW Ostwind
- Flakpanzer IV Wirbelwind: 30 deg [H]. QMS Wirbelwind; RUW Wirbelwind
- Flammpanzer 38 (Hetzer hull, flamethrower): 25 deg [E]. as Jagdpanzer 38(t): panzerworld.com Jagdpanzer 38; Wikipedia
    (de) Jagdpanzer 38(t) (no Flammpanzer figures)
- Flammpanzer III Ausf. M: 30 deg [H]. QMS Flammpanzer III
- GAZ-67 / 67B: 38 deg [E]. ru.wikipedia GAZ-67 (1320 kg, 54 hp, 38 deg, 0.55 m ford / 0.8 m prepared, 4x4); Wikipedia
    GAZ-67 (1320 kg, 54 hp)
- GAZ-67B: 38 deg [H1]. ru.wikipedia GAZ-67 (1320 kg, 54 hp, 38 deg, 0.55 m ford / 0.8 m prepared, 4x4); Wikipedia
    GAZ-67 (1320 kg, 54 hp)
- GAZ-AAA with 4M quad Maxim: 27 deg [H1]. ru.wikipedia GAZ-AAA (2475 kg, 50 hp GAZ-MM from 1937, 27 deg, 6x4)
- GMC CCKW 2.5-ton 6x6: 30 deg [H1]. Quartermaster Section GMC CCKW (7008 kg, 45/13 mph, 30 deg, 0.76 m);
    armyvehicles.dk (0.76 m ford); Wikipedia GMC CCKW (4.0 t empty / 7.4 t loaded, 91.5 or 104 hp, 6x6)
- GMC CCKW 353: 30 deg [H1]. Quartermaster Section GMC CCKW (7008 kg, 45/13 mph, 30 deg, 0.76 m); armyvehicles.dk (0.76
    m ford); Wikipedia GMC CCKW (4.0 t empty / 7.4 t loaded, 91.5 or 104 hp, 6x6)
- GMC CCKW 750-gallon fuel tanker: 30 deg [H1]. Quartermaster Section GMC CCKW (7008 kg, 45/13 mph, 30 deg, 0.76 m);
    armyvehicles.dk (0.76 m ford); Wikipedia GMC CCKW (4.0 t empty / 7.4 t loaded, 91.5 or 104 hp, 6x6)
- Grille Ausf. M (15 cm sIG 33 on 38(t) Ausf. M / K): 30 deg [H]. ruWP Grille (11.5 t, cc 20, 30 deg, ford 0.9, trench
    1.9, step 0.85, 0.75); enWP Grille (11.5 t, Praga AC 147 hp); QMS 475/476 Grille H / K (30 deg, ford 0.9, trench
    1.86, step 0.8, cc 12-13)
- Grille Ausf. M (Sd.Kfz. 138/1, 15 cm sIG 33): 30 deg [H]. RUW Grille; ENW Grille; QMS Grille Ausf K
- Horch 901 Kfz 15: 31.0 deg [H1]. de.wikipedia Horch 901 (2700 kg empty, 80 PS, 4x4); Quartermaster Section Kfz.15
    (2485 kg, 110/24 kph, climbing "60 deg", 0.40 ford)
- Humber armoured car Mk II: 26 deg [E]. Quartermaster Section Humber Mk I (72/40 marked mph but kph, 26 deg, 0.48 m
    ford; Mk II weight 7085 kg); Wikipedia Humber AC (6.3 t, 90 hp, 4x4)
- Hummel Sd.Kfz. 165 (HL120): 30 deg [H1]. Wikipedia (en) Hummel (42 km/h, 300 PS, 24 t); Quartermaster Section Hummel
    24 cross country (speed job); panzerworld.com Hummel (40 max / 25 road, 30 deg, 23 t, 265 net hp, ford 0.80, trench
    2.3, step 0.60, 0.82 kg/cm2)
- Infantry Tank Mk II A12 Matilda II [I] from name, 2pdr, crew 4: 30 deg [H1]. quartermastersection.com Matilda Mk II
    (25 road / 15 x-country, 30 deg, 26.5 t, ford 0.91, trench 2.10, obstacle 0.61); Wikipedia (de) Matilda II (24 / 15
    Gelaende, 27 t); Wikipedia (en) Matilda II (9 mph / 14 off-road, twin Leyland 190 bhp or AEC 188, 27 t)
- Infantry Tank Mk III Valentine III [I] from name, 2pdr, crew 4: 32 deg [H1]. arcaneafvs + FORM 8 mph (13) off road
    (speed job); quartermastersection.com Valentine Mk III (24 / 15 x-country, 32 deg, 17.272 t, ford 0.91, trench 2.36,
    obstacle 0.91); Wikipedia (en) Valentine (Mk II/III AEC A190 131 hp, 16 t)
- Infantry Tank Mk IV Churchill IV (6pdr; mkiv.mdl): 34 deg [H1]. quartermastersection.com Churchill Mk IV (25 / 13
    x-country, 34 deg, 39.6 t, ford 0.80, trench 2.80, obstacle 1.13); Wikipedia (de) Churchill (13 Gelaende, Mk III
    0.92 kg/cm2, ford 0.91); History of War 13 (speed job); Wikipedia (en) Churchill (325-350 hp, 39.1-40.7 t)
- IS-1 (IS-85): 38 deg [H1]. ruWP ??-1 (44.2 t, 520 hp, cc 10-15, 38 deg, ford 1.3, trench 2.5, 0.78); enWP IS-2 520 hp
- IS-2 model 1943 (IS-122, early): 36 deg [H]. deWP IS-2 19 cc; QMS 821 IS-2 (46 t, cc 19, 36 deg, ford 1.3, trench 2.5,
    step 1.0); ruWP ??-2 (46 t, 520 hp, cc 10-15, 36 deg, 0.8); enWP IS-2 46 t 520 PS
- IS-2 model 1944: 36 deg [H]. deWP IS-2 19 cc; QMS 821 IS-2 (46 t, cc 19, 36 deg, ford 1.3, trench 2.5, step 1.0); ruWP
    ??-2 (46 t, 520 hp, cc 10-15, 36 deg, 0.8); enWP IS-2 46 t 520 PS
- ISU-122: 36 deg [H1]. QMS 831 ISU-122 (46 t, cc 16, 36 deg, ford 1.3, trench 2.5, step 1.0); ruWP ???-122 (46 t, cc
    10-15, 40 deg, 0.81-0.82); enWP 45.5 t 520 hp; deWP 19 cc
- ISU-152: 36 deg [H]. deWP ISU-152 19 cc; ruWP ???-152 (46 t, 520 hp, cc 15-20, 36 deg, ford 1.3, trench 2.5, step 1.0,
    0.82); QMS 832 (36 deg, cc 16, 41.8 t); enWP 47.3 t max, 520 hp
- Jagdpanther Sd.Kfz. 173 (HL230): 30 deg [H1]. Wikipedia (de) Jagdpanther (46 Strasse / 24 Gelaende, 700 PS, 45.5 t);
    Lone Sentry 15-18 mph off road (speed job); panzerworld.com Jagdpanther (max road 30, sustained 25, x-country 15
    sustained, 30 deg up / 40 down, ford 1.55, trench 2.45, step 0.90, 0.85 kg/cm2, 700 PS, 46 t)
- Jagdpanzer 38(t) Hetzer (Praga AC/2800): 25 deg [H1]. panzerworld.com Jagdpanzer 38 (40 max / 25-30 road / 15
    x-country, 25 deg, 16 t, 150 net hp, ford 0.90, trench 1.30, step 0.65, 0.85 kg/cm2); Wikipedia (de) Jagdpanzer
    38(t) (42 / 16 Gelaende, 160 PS, 16 t, ford 1.00); tank-afv 15 off road (speed job)
- Jagdpanzer 38(t) Hetzer (veteran def): 25 deg [H1]. panzerworld.com Jagdpanzer 38 (40 max / 25-30 road / 15 x-country,
    25 deg, 16 t, 150 net hp, ford 0.90, trench 1.30, step 0.65, 0.85 kg/cm2); Wikipedia (de) Jagdpanzer 38(t) (42 / 16
    Gelaende, 160 PS, 16 t, ford 1.00); tank-afv 15 off road (speed job)
- Jagdpanzer IV Ausf. F (75 mm L/48): 30 deg [H1]. panzerworld.com Jagdpanzer IV (40 max / 25 road / 15-18 x-country, 30
    deg, 24 t, 265 net hp, ford 1.00, trench 2.20, step 0.60, 0.86 kg/cm2); armedconflicts (after Spielberger) 15-18
    (speed job); FORM 12 mph (19)
- Jagdtiger: 35 deg [H]. ruWP ??????? (71.7 t, 700 hp, cc 15.5, 35 deg, ford 1.75, trench 2.5, step 0.85, 1.06); QMS 491
    (70 t, cc 14, 35 deg, ford 1.8, trench 2.49, step 0.85); enWP 71.7 t; PW 75.2 t, 1.11
- KV-1 model 1940 (L-11): 36 deg [H1]. QMS 817 KV-1 M1941 (45 t, cc 13, 36 deg, ford 1.5, trench 2.7, step 1.0); ruWP
    ??-1 (43.1 t 1939-40, 47.5 t 1941, 0.77, 500 hp rated); enWP KV family 600 hp V-2K
- KV-1 model 1941 (F-32): 36 deg [H1]. QMS 817 KV-1 M1941 (45 t, cc 13, 36 deg, ford 1.5, trench 2.7, step 1.0); ruWP
    ??-1 (47.5 t 1941, 0.77); enWP KV family 600 hp
- KV-1 model 1942 (cast turret, ZiS-5): 36 deg [H1]. QMS 818 KV-1 M1942 (47.5 t, 36 deg, ford 1.5, trench 2.7, step
    1.0); ruWP ??-1 47.5 t; enWP KV family 600 hp
- KV-1S: 36 deg [H1]. ruWP ??-1? (42.5 t, 600 hp, road 43, cc 10-15, 36 deg, ford 1.6, trench 2.7, step 0.8, 0.77-0.79);
    enWP KV family 600 hp
- KV-2: 36 deg [H]. QMS 819 KV-2 M1940 (52 t, cc 12, 36 deg, ford 1.6, trench 2.7, step 1.2); ruWP ??-2 (52 t, 600 hp,
    cc 16, 36 deg, ford 1.6, trench 2.7, step 0.87); Tanks Encyclopedia 25/12 (speed job)
- KV-8 (flame tank on KV-1 M1941 hull): 36 deg [E]. ruWP ??-8 (46 t, 0.77, road 35); rest = KV-1 M1941 (QMS 817)
- KV-85: 36 deg [H1]. QMS 820 KV-85 (46 t, cc 12, 36 deg, ford 1.6, trench 2.7, step 1.2); ruWP ??-85 (46 t, 600 hp, cc
    10-15, 40 deg, ford 1.6, trench 2.7, step 0.8, 0.79-0.80)
- L3/35 (twin Breda 38 MG): 40 deg [H1]. QMS 765 CV-35 (3.25 t, road 42, cc 26, 45 deg, ford 1.40, trench 2.10, step
    0.71); QMS 910 35M Ansaldo (Hungarian L3, 3.46 t, cc 14, 40 deg, ford 1.47, trench 2.10, step 0.71); enWP L3/35 (3.2
    t, 43 hp, 42 road)
- L3/35 Lf (flamethrower): 40 deg [H1]. QMS 765 CV-35 (3.25 t, road 42, cc 26, 45 deg, ford 1.40, trench 2.10, step
    0.71); QMS 910 35M Ansaldo (Hungarian L3, 3.46 t, cc 14, 40 deg, ford 1.47, trench 2.10, step 0.71); enWP L3/35 (3.2
    t, 43 hp, 42 road)
- L3/35 with 20 mm Solothurn (L3 cc): 40 deg [H1]. QMS 765 CV-35 (3.25 t, road 42, cc 26, 45 deg, ford 1.40, trench
    2.10, step 0.71); QMS 910 35M Ansaldo (Hungarian L3, 3.46 t, cc 14, 40 deg, ford 1.47, trench 2.10, step 0.71); enWP
    L3/35 (3.2 t, 43 hp, 42 road)
- Lancia 3Ro: 26 deg [E]. Wikipedia Lancia 3Ro (5610 kg, 93 hp diesel, 45 km/h, 4x2); off-road and grade from
    Quartermaster Section 90/53 autocannone on Lancia 3Ro (12,000 kg, 45/15 kph, 26 deg)
- LVT-4 Water Buffalo: 31 deg [H1]. AFVDB LVT(4) (TM 9-776: 16.5 t, 250 net / 262 gross hp, land 15 mph / water 7 mph,
    60 %, trench 60 in, step 36 in, 0.69, floats); enWP LVT 36,400 lb 250 hp 20 mph land
- M10 GMC (GM 6046 twin diesel): 26.6 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M10 (66,000 lb, GMC
    6046, 29 mph, 50% grade, ford 36 in, ditch 72 in, wall 24 in, 13.5 psi); quartermastersection.com M10 GMC (27 kph
    x-country, 31 deg, 29.6 t, trench 2.30); Wikipedia (en) M10 (375 hp, 29.6 t); wwiitanks.co.uk FORM data M10 20 mph
    (32) x-country
- M12 GMC 155 mm (M3 chassis, R975): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M12 (58,000 lb,
    R975C-1 400 hp, 24 mph, 60%, ford 36 in, ditch 72 in, wall 24 in, 12 psi); quartermastersection.com M12 GMC (34 road
    / 19 x-country, 30 deg, 27 t); FORM 12 mph x-country (web search snippet); Wikipedia (en) (350 hp at 2400, 27 t)
- M15A1 CGMC: 31.0 deg [H]. TM 9-2800 (1943, official, via Lone Sentry) Multiple Gun Motor Carriage M15 (20,000 lb, 148
    bhp, 45 mph, 60 pct, 32 in, 12 in)
- M16 MGMC: 31.0 deg [H]. TM 9-2800 (1943, official, via Lone Sentry) Multiple Gun Motor Carriage M16 (19,800 lb, 148
    bhp, 45 mph, 60 pct, 32 in, 12 in)
- M18 Hellcat (76 mm GMC): 31 deg [H1]. AFVDB M18 (TM 9-755: 17.0 t, 400 net / 460 gross hp, road 80, 60 %, ford 48 in,
    trench 73 in, step 36 in, 0.835); enWP M18 (37,557 lb, 26 mph off road); ruWP M18 (17.7 t, 35 deg, ford 1.2, trench
    1.8, step 0.9, 0.88)
- M19 MGMC twin 40 mm (M24 chassis): 31 deg [H]. afvdatabase.com M19 (39,000 lb, 220 net / 296 gross hp, 35 mph, 60%,
    ford 42 in, trench 108 in, wall 40 in, 9.8 psi); Wikipedia (en) M19 (17,463 kg, 220 hp, 56 km/h); wwiitanks.co.uk
    FORM data M19 (25 mph x-country)
- M2 / M2A1 halftrack car: 31.0 deg [H]. TM 9-2800 (1943, official, via Lone Sentry) Car, Half-Track, M2 (17,800 lb
    gross, 148 bhp, 45 mph, 60 pct, 32 in ford, 12 in obstacle); Quartermaster Section 9 mph cross-country (speed job)
- M20 armored utility car: 31.0 deg [E]. Wikipedia M20/M8 (89 road / 51 off road); rest from afvdatabase.com M8 (same
    chassis)
- M24 Chaffee: 31 deg [H1]. AFVDB M24 (TM 9-729: 18.4 t, 220 net / 296 gross hp, 56 road, 60 %, ford 40 in, trench 96
    in, step 36 in, 0.793); deWP M24 (18.4 t, 56 / 40 cc); ruWP M24 (35 deg, ford 1.0, trench 2.4, step 0.9, 0.79)
- M26 Pershing: 30 deg [H]. AFVDB M26 (TM 9-735: 41.9 t, 450 net / 500 gross hp, 30 mph dash / 25 sustained, 60 %, ford
    48 in, trench 96 in, step 46 in, 0.878); ruWP M26 (43.1 t, 30 deg, ford 1.2, trench 2.45, step 0.9, 0.9); deWP (41.8
    t, ca. 40 road, ca. 18.5 cc); enWP 5.25 mph (8.4) off-road
- M3 Grant / Lee (R975 radial): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) Medium Tank M3 (60,000
    lb, R975-EC2 400 hp, 24 mph, 60%, ford 40 in, ditch 72 in, wall 24 in, 12.75 psi); Wikipedia (en) M3 Lee (26 mph /
    16 mph off-road); quartermastersection.com M3 Medium (25 kph x-country, 31 deg, 27.9 t, trench 2.30)
- M3 Lee / Grant (R975 radial): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) Medium Tank M3 (60,000
    lb, R975-EC2 400 hp, 24 mph, 60%, ford 40 in, ditch 72 in, wall 24 in, 12.75 psi); Wikipedia (en) M3 Lee (26 mph /
    16 mph off-road); quartermastersection.com M3 Medium (25 kph x-country, 31 deg, 27.9 t, trench 2.30)
- M3 Stuart (early): 31 deg [H1]. AFVDB M3 (TM 9-726: 12.7 t, 250 net / 262 gross hp, 58 road, 60 % grade, ford 36 in,
    trench 72 in, step 24 in, 0.723); enWP Ha-Go article: M3 20 mph cc (Zaloga); ruWP ?????? (12.7 t, 250 hp, 35 deg,
    ford 0.9, trench 1.8, step 0.6, 0.60)
- M36 GMC 90 mm (M10A1 hull, Ford GAA): 31 deg [H]. afvdatabase.com M36 (63,000 lb, 450 net / 500 gross hp, 26 mph, 60%,
    ford 36 in, trench 90 in, wall 24 in, 12.9 psi); quartermastersection.com M36 GMC (48 road / 29 x-country, 31 deg,
    29 t); tank-afv 18 mph (29) cross country (speed job); Wikipedia (en) M36 (450 hp, 29 t)
- M36B1 (M4A3 hull, Ford GAA): 31 deg [H1]. afvdatabase.com M36B1 (~68,000 lb, 450 net hp, 26 mph sustained, 60%, ford
    36 in, trench 90 in, wall 24 in); off-road from M4A3 (wwiitanks.co.uk FORM data 17 mph)
- M3A1 halftrack: 31.0 deg [H]. TM 9-2800 (1943, official, via Lone Sentry) Carrier, Personnel, Half-Track, M3A1 (18,425
    lb, 148 bhp, 45 mph, 60 pct, 32 in, 12 in)
- M3A1 scout car: 31.0 deg [H]. TM 9-2800 (1943, official, via Lone Sentry) Car, Scout, M3A1 (11,750 lb gross, 110 bhp,
    55.5 mph, 60 pct, 28 in ford, 4x4)
- M4 81 mm mortar carrier: 31.0 deg [E]. Quartermaster Section M4 9 mph cross-country (speed job); rest from TM 9-2800
    (1943, official, via Lone Sentry) M2 (same chassis)
- M4 Sherman (R975 radial), early: 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M4 / M4A1 (67,300 lb,
    R975-C1 400 hp, 24 mph, 60%, ford 36 in, ditch 72 in, wall 24 in, 13.4 psi); afvdatabase.com M4/M4A1 (350 net / 400
    gross, 60%, ford 40 in, trench 90 in, 13.7 psi); wwiitanks.co.uk FORM data M4 / M4A1 17 mph x-country;
    quartermastersection.com M4 Medium 24 kph x-country, 30 deg
- M4A1 (R975 radial): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M4 / M4A1 (67,300 lb, R975-C1 400
    hp, 24 mph, 60%, ford 36 in, ditch 72 in, wall 24 in, 13.4 psi); afvdatabase.com M4/M4A1 (350 net / 400 gross, 60%,
    ford 40 in, trench 90 in, 13.7 psi); wwiitanks.co.uk FORM data M4 / M4A1 17 mph x-country; quartermastersection.com
    M4 Medium 24 kph x-country, 30 deg
- M4A1 (Sherman II, British) (R975): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M4 / M4A1 (67,300
    lb, R975-C1 400 hp, 24 mph, 60%, ford 36 in, ditch 72 in, wall 24 in, 13.4 psi); afvdatabase.com M4/M4A1 (350 net /
    400 gross, 60%, ford 40 in, trench 90 in, 13.7 psi); wwiitanks.co.uk FORM data M4 / M4A1 17 mph x-country;
    quartermastersection.com M4 Medium 24 kph x-country, 30 deg
- M4A1(76)W (R975): 31 deg [H1]. afvdatabase.com M4A1(76)W (70,600 lb, 400 net / 460 gross hp, 60%, ford 40 in, trench
    90 in, wall 24 in, 14.5 psi); wwiitanks.co.uk FORM data M4A1 76mm 17 mph x-country
- M4A1(76)W (Sherman IIA, British) (R975): 31 deg [H1]. afvdatabase.com M4A1(76)W (70,600 lb, 400 net / 460 gross hp,
    60%, ford 40 in, trench 90 in, wall 24 in, 14.5 psi); wwiitanks.co.uk FORM data M4A1 76mm 17 mph x-country
- M4A2 (GM 6046 twin diesel): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M4A2 (70,100 lb, GMC 6046
    420 hp, 29 mph, 60%, ford 40 in, ditch 72 in, wall 24 in, 13.9 psi); afvdatabase.com M4A2 (375 net / 410 gross, 60%,
    13.2 psi); wwiitanks.co.uk FORM data M4A2 and M4A2 76mm 18 mph x-country
- M4A3 flame tank (Ford GAA) [I] from name: 31 deg [E]. as M4A3(75)W: TM 9-2800 (War Dept, 1 Sep 1943, archive.org text)
    M4A3; afvdatabase.com M4A3(75)W; wwiitanks.co.uk FORM data M4A3 17 mph x-country
- M4A3 with T1E3 "Aunt Jemima" mine exploder (props tractor, mine_exploder): 31 deg [E]. as M4A3(75)W: TM 9-2800 (War
    Dept, 1 Sep 1943, archive.org text) M4A3; afvdatabase.com M4A3(75)W; wwiitanks.co.uk FORM data M4A3 17 mph x-country
- M4A3 with T34 Calliope rocket launcher (prop m4calliope) (Ford GAA): 31 deg [E]. as M4A3(75)W: TM 9-2800 (War Dept, 1
    Sep 1943, archive.org text) M4A3; afvdatabase.com M4A3(75)W; wwiitanks.co.uk FORM data M4A3 17 mph x-country
- M4A3(105) (Ford GAA): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M4A3 105-mm (69,600 lb, 500 hp,
    60%, ford 36 in, ditch 72 in, wall 24 in, 13.8 psi); afvdatabase.com M4A3(105) (~68,500 lb, 14.1 psi); off-road from
    M4A3 (wwiitanks.co.uk FORM data 17 mph)
- M4A3(75)W (Ford GAA): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M4A3 (68,400 lb, Ford GAA 500 hp,
    28 mph, 60%, ford 36 in, ditch 72 in, 13.6 psi); afvdatabase.com M4A3(75)W (69,600 lb, 450 net / 500 gross, 60%,
    ford 36 in, trench 90 in, wall 24 in, 14.3 psi); wwiitanks.co.uk FORM data M4A3 17 mph x-country
- M4A3E2 Jumbo (Ford GAA): 31 deg [H]. afvdatabase.com M4A3E2 (84,000 lb, 450 net / 500 gross hp, 22 mph sustained, 60%,
    ford 36 in, trench 90 in, wall 24 in, 14.2 psi); quartermastersection.com M4A3E2 (39 road / 24 x-country, 30 deg, 38
    t)
- M4A3E2 Jumbo, 76 mm field refit (Ford GAA): 31 deg [H]. afvdatabase.com M4A3E2 (84,000 lb, 450 net / 500 gross hp, 22
    mph sustained, 60%, ford 36 in, trench 90 in, wall 24 in, 14.2 psi); quartermastersection.com M4A3E2 (39 road / 24
    x-country, 30 deg, 38 t)
- M4A3E8 "Fury" (Ford GAA): 31 deg [H1]. afvdatabase.com M4A3(76)W HVSS (74,200 lb, 450 net / 500 gross hp, 26 mph
    sustained, 60%, ford 36 in, trench 90 in, wall 24 in, 11.0 psi); off-road from wwiitanks.co.uk FORM data M4A3 76mm
    17 mph
- M4A3E8 (M4A3(76)W HVSS) (Ford GAA): 31 deg [H1]. afvdatabase.com M4A3(76)W HVSS (74,200 lb, 450 net / 500 gross hp, 26
    mph sustained, 60%, ford 36 in, trench 90 in, wall 24 in, 11.0 psi); off-road from wwiitanks.co.uk FORM data M4A3
    76mm 17 mph
- M4A4 (Chrysler A57 multibank): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M4A4 (71,900 lb,
    Chrysler A-57 460 hp, 23 mph, 60%, ford 42 in, ditch 78 in, wall 24 in, 13.3 psi); afvdatabase.com M4A4 (370 net /
    425 gross); wwiitanks.co.uk FORM data M4A4 17 mph x-country; quartermastersection.com Firefly VC 28 kph x-country
- M5 / M5A1 halftrack (IHC), in game name M5A1: 31.0 deg [H]. TM 9-2800 (1943, official, via Lone Sentry) M5A1 (19,675
    lb, 141 bhp, 42 mph, 60 pct, 32 in, 11 in); M5 18,900 lb
- M5A1 halftrack (assumed from folder): 31.0 deg [H]. TM 9-2800 (1943, official, via Lone Sentry) M5A1 (19,675 lb, 141
    bhp, 42 mph, 60 pct, 32 in, 11 in); M5 18,900 lb
- M5A1 Stuart: 31 deg [H1]. AFVDB M5A1 (TM 9-732: 15.2 t, 220 net / 296 gross hp, 58 road, 60 %, ford 36 in, trench 64
    in, step 18 in, 0.863); enWP M3 Stuart infobox (M5) 15.2 t 220 hp
- M7 Priest 105 mm (M3 chassis, R975): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M7 (52,000 lb,
    R975C1 400 hp, 25 mph, 60%, ford 42 in, ditch 72 in, wall 24 in, 10 psi); Wikipedia (en) M7 Priest (24 mph / 15 mph
    off-road, 22.97 t); quartermastersection.com M7 HMC (40 / 24 x-country, 30 deg, 23 t)
- M8 Greyhound: 31.0 deg [H1]. afvdatabase.com M8 (17,400 lb combat, 110 hp, 55 mph, 60 pct, 24 in ford, 18 in trench,
    12 in obstacle, 6x6); Wikipedia M8 (7.4 t, 110 hp, 89 road / 51 off road)
- M8 HMC Scott (75 mm howitzer): 31 deg [H1]. AFVDB M8 HMC (TM 9-732B: 15.7 t, 220 net / 295 gross hp, 60 %, ford 36 in,
    trench 64 in, step 18 in, 0.878); ruWP M8 (15.7 t, 35 deg, ford 0.9, trench 1.6, step 0.45, 0.88); enWP 34,600 lb
- Marder III Ausf. H (7.5 cm Pak 40, Sd.Kfz. 138): 30 deg [H]. QMS 485 Marder III Ausf H (10.8 t, Praga EPA/2, road 47,
    cc 20, 30 deg, ford 0.9, trench 1.8, step 0.84); deWP Marder III cc 19; ruWP Marder III (29 deg, ford 0.9, trench
    1.86, step 0.8, 0.61); enWP 125-150 PS
- Marder III Ausf. M (7.5 cm Pak 40/3): 30 deg [H]. QMS 486 Marder III Ausf M (10.5 t, Praga AC, cc 20, 30 deg, ford
    0.9, trench 2.08, step 0.84); deWP Marder III (10.5 t, 150 PS, cc 19); ruWP 29 deg
- Nashorn (Sd.Kfz. 164): 30 deg [H1]. QMS Nashorn; RUW Nashorn; ENW Nashorn; MRG (onwar 24)
- Opel Blitz 3.6-36S: 30 deg [H1]. Quartermaster Section Opel Blitz (Kfz 36S: 5800 kg, 85/35 kph, 30 deg, 0.50 m ford,
    medium 4x2 truck); Wikipedia Opel Blitz (75 hp OHV six from 1937)
- Opel Blitz Maultier (Sd.Kfz. 3) half-track: 30 deg [H1]. Quartermaster Section Opel Blitz (Kfz 36S: 5800 kg, 85/35
    kph, 30 deg, 0.50 m ford, medium 4x2 truck); Wikipedia Opel Blitz (75 hp OHV six from 1937)
- OT-34 flame tank (1942): 35 deg [E]. QMS T-34 M1942 (base)
- OT-34-85 flame tank: 35 deg [E]. QMS T-34/85 (base)
- Panhard 178 (AMD 35): 45 deg [H1]. Wikipedia Panhard 178 (8.2 t, 105 hp, 72.6 road / 42 off road, 60 cm ford and
    trench, 30 cm step, 4x4); Quartermaster Section AMD 178 (8200 kg, 73/35 kph, 45 deg, 0.60 m ford, 0.40 m trench,
    0.60 m obstacle)
- Panther Ausf. A/G (governed HL 230): 30 deg [H]. QMS Panther A; RUW Panther; ENW Panther
- Panther Ausf. D: 30 deg [H]. QMS Panther D; RUW Panther; ENW Panther
- Panzer 38(t) Ausf. B: 29 deg [H]. enWP Panzer 38(t) (9.725 t, 125 PS, off-road 15); QMS 461 (9.4 t, cc 15, 29 deg,
    ford 0.9, trench 1.86, step 0.8); ruWP LT vz.38 (9.7 t, 28.7 deg, ford 0.8, trench 2.1, step 0.8); PW (9.73 t, 0.64,
    cc 17, 37 deg, ford 0.8, trench 1.9)
- Panzer I Ausf. B: 30 deg [H]. QMS 426 Pz I Ausf B (5.8 t, cc 18, 30 deg, ford 0.58, trench 1.4, step 0.36, NL 38 TR);
    deWP 5.8 t 100 PS; PW Pz I (30 deg, ford 0.6, trench 1.4, step 0.37); enWP 100 PS
- Panzer II Ausf. F: 30 deg [H]. QMS 431 Pz II Ausf F (9.5 t, cc 19, 30 deg, ford 0.92, trench 1.7, step 0.42); ruWP
    Pz.Kpfw. II (9.5 t, 140 hp, 30 deg, ford 0.925, trench 1.8, step 0.63, 0.62); enWP 8.9 t 140 PS; PW Pz II 30 deg
- Panzer II Ausf. L Luchs: 30 deg [H1]. QMS 433 Luchs (13 t loaded, cc 44, 30 deg, ford 1.32, trench 1.66, step 0.41);
    enWP Luchs 11.8 t 180 PS 60 km/h; ruWP 11.8 t 180 hp
- Panzer IV/70 (V) (75 mm L/70 StuK 42 [I] from weapon): 30 deg [H1]. panzerworld.com Panzer IV/70 (V) (35 max / 25 road
    / 15-18 x-country, 30 deg, 25.5 t, 265 net hp, trench 2.20, step 0.60, 0.91 kg/cm2, ford listed 155 cm (V) / 120 cm
    (A))
- Panzerjager Tiger (P) Elefant: 22 deg [H1]. enWP Elefant (65 t, 2xHL120 600 PS, max 10 km/h off-road); ruWP ?????????
    (65 t, cc 10-15 / 5-10 soft plough, 22 deg in Soviet trials, ford 1.0, trench 2.64, step 0.78, 1.2); PW/QMS 490
    trench 2.64
- Pz.Kpfw. III Ausf. E/F (HL 120 TRM): 30 deg [H]. QMS Pz III E; RUW PzKpfw III table; PW Pz III
- Pz.Kpfw. III Ausf. J/L: 30 deg [H]. QMS Pz III J; RUW PzKpfw III table; PW Pz III
- Pz.Kpfw. III Ausf. M/N: 30 deg [H]. QMS Pz III N; RUW PzKpfw III table; PW Pz III
- Pz.Kpfw. IV Ausf. D/E/F: 30 deg [H]. QMS Pz IV D; RUW PzKpfw IV table; PW Pz IV
- Pz.Kpfw. IV Ausf. G: 30 deg [H]. QMS Pz IV G; RUW PzKpfw IV table; PW Pz IV
- Pz.Kpfw. IV Ausf. H/J: 30 deg [H]. QMS Pz IV H; RUW PzKpfw IV table; ENW Panzer IV
- Pz.Kpfw. KV-1 756(r) (captured KV-1, 7.5 cm KwK 40): 36 deg [E]. KV-1 M1941 (QMS 817, ruWP ??-1); mass 47.5 t from the
    speed job identification
- Sd.Kfz. 232 (8-Rad), 8 wheels, 2 cm KwK 30: 26 deg [H1]. Quartermaster Section SdKfz 232 Fu 8-Rad (8350 kg, 85/31 kph,
    26 deg, 1.0 m ford, 1.24 m trench, 0.48 m obstacle)
- SdKfz 222: 26 deg [H1]. Tanks Encyclopedia and Wikipedia 80/40 (speed job); Quartermaster Section Kfz 222 (4800 kg,
    85/28 kph, 26 deg, 0.60 m ford, 1.24 m trench, 0.25 m obstacle); de.wikipedia Sd.Kfz. 222 (4.8 t, 90 PS Ausf B)
- SdKfz 223: 26 deg [H1]. Quartermaster Section Kfz 223 (4400 kg, 85/28 kph, 26 deg, 0.60 m, 1.24 m, 0.25 m); off-road
    40 as for 222 (Wikipedia, Tanks Encyclopedia); hp from 222
- SdKfz 231 (6-Rad): 20 deg [H1]. Quartermaster Section SdKfz 231 6-Rad (5700 kg, 70/31 kph, 20 deg, 0.60 m ford, 1.81 m
    trench)
- SdKfz 234/1: 30 deg [H1]. Quartermaster Section SdKfz 234/1 (11.50 t, 90/33 kph, 30 deg, 1.20 m ford, 2.10 m trench,
    0.48 m obstacle); de.wikipedia Sd.Kfz. 234 (220 PS Tatra V12, 120 cm ford, 8x8)
- SdKfz 234/2 Puma: 30 deg [H1]. Quartermaster Section SdKfz 234/2 Puma (11.70 t, 90/33 kph, 30 deg, 1.20 m ford, 2.10 m
    trench, 0.48 m obstacle); de.wikipedia Sd.Kfz. 234 (220 PS Tatra V12, 120 cm ford, 8x8)
- SdKfz 234/3: 30 deg [H1]. Quartermaster Section SdKfz 234/3 (11.74 t, 90/33 kph, 30 deg, 1.20 m ford, 2.10 m trench,
    0.48 m obstacle); de.wikipedia Sd.Kfz. 234 (220 PS Tatra V12, 120 cm ford, 8x8)
- SdKfz 234/4: 30 deg [H1]. Quartermaster Section SdKfz 234/4 (11.50 t, 90/33 kph, 30 deg, 1.20 m ford, 2.10 m trench,
    0.48 m obstacle); de.wikipedia Sd.Kfz. 234 (220 PS Tatra V12, 120 cm ford, 8x8)
- SdKfz 250 family: 24 deg [H1]. Quartermaster Section Sd.Kfz 250 (5700 kg, 60/15 kph, 24 deg, 0.70 m ford, 1.49 m
    trench, 0.69 m obstacle); de.wikipedia Sd.Kfz. 250 (5 t, 100 PS, 700 mm ford, 65 km/h)
- SdKfz 251 family: 24 deg [H1]. Quartermaster Section SdKfz 251/1 Ausf D (8610 kg, 53/21 kph, 24 deg, 0.50 m ford, 1.98
    m trench, 0.80 m obstacle); de.wikipedia Sd.Kfz. 251 (8.5 t, 100 PS, 500 mm ford, 200 cm trench); 1943 manual quote
    21.2 cross-country (speed job)
- SdKfz 4/1 Panzerwerfer 42 (Maultier): 24 deg [E]. Wikipedia Sd.Kfz. 4 (7.1 t, 40 km/h); missing-lynx.com about 20 km/h
    off road (speed job); grade and ford from Quartermaster Section Maultier Sd.Kfz 3 (24 deg, 0.60 m, 38/26 kph)
- SdKfz 7 8 t tractor: 24 deg [H1]. Quartermaster Section Sd.Kfz 7 (11550 kg, 50/24 kph, 24 deg, 0.65 m ford, 0.31 m
    obstacle); Wikipedia Sd.Kfz. 7 (11.53 t, HL62 135 PS)
- SdKfz 7/2 (3.7 cm Flak): 30 deg [H1]. Quartermaster Section SdKfz 7/2 (10024 kg, 44/21 kph, 30 deg, 0.65 m ford, 1.90
    m trench, 0.31 m obstacle); hp from Wikipedia Sd.Kfz. 7
- SdKfz 8 12 t tractor: 24 deg [H1]. Quartermaster Section Sd.Kfz 8 (12150 kg, 51/21 kph, 24 deg, 0.63 m ford, 0.31 m
    obstacle); Wikipedia Sd.Kfz. 8 DB 10 (14.7 t, 185 PS, 51/21 km/h)
- SdKfz 8 with 8.8 cm Flak (desc: SdKfz 8 Flak 37): 24 deg [E]. Wikipedia Sd.Kfz. 8 (20 t for the 8.8 cm Flak 18 Sfl.,
    cited Chamberlain and Doyle; 51/21 km/h); grade, hp, ford from Sd.Kfz 8 tractor (QS, Wikipedia)
- Semovente da 149/40 (modified M15/42 chassis) [I] from 149 mm gun and Italian crew: 40 deg [E]. Wikipedia (en)
    Semovente da 149/40 (24 t, 250 hp, 35 km/h); ww2db 24 t (search snippet); wwiitanks.co.uk FORM data 149/40 11 mph
    x-country (search snippet); grade/ford/trench/step from quartermastersection.com M15/42 (40 deg, 1.0, 2.10, 0.80)
- Semovente da 75/18 M41 (M14/41 chassis) [I]: 45 deg [H1]. quartermastersection.com Semovente M41 75/18 (38 road / 14
    x-country, 45 deg, 14 t, ford 1.0, trench 2.10, obstacle 0.80); Wikipedia (en) Semovente da 75/18 (M41 145 CV, 13.1
    t)
- Semovente da 90/53 (M14/41 chassis): 45 deg [H1]. quartermastersection.com Semovente M41M 90/53 (35 road / 14
    x-country, 45 deg, 17 t, ford 1.0, trench 2.13, obstacle 0.89); Wikipedia (en) Semovente da 90/53 (17 t, 145 hp, 25
    km/h)
- Semovente M15/42 contraereo (20/70 quadruplo): 40 deg [E]. base QMS 770 M15/42 (15.5 t, SPA 15TB M42, road 40, cc 17,
    40 deg, ford 1.0, trench 2.1, step 0.8); enWP M15/42 (15.5 t, 192 hp)
- Sherman V with RP-3 "Tulip" rails (M4A4 hull): 31 deg [H]. TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M4A4
    (71,900 lb, Chrysler A-57 460 hp, 23 mph, 60%, ford 42 in, ditch 78 in, wall 24 in, 13.3 psi); afvdatabase.com M4A4
    (370 net / 425 gross); wwiitanks.co.uk FORM data M4A4 17 mph x-country; quartermastersection.com Firefly VC 28 kph
    x-country
- Sherman VC Firefly (M4A4 hull) [I]: 31 deg [H]. quartermastersection.com Firefly VC (40 road / 28 x-country, 31 deg,
    32.7 t, ford 1.0, trench 2.30, obstacle 0.61); TM 9-2800 (War Dept, 1 Sep 1943, archive.org text) M4A4 hull (60%,
    71,900 lb, 460 hp, ford 42 in, ditch 78 in, 13.3 psi); wwiitanks.co.uk FORM data M4A4 17 mph (27)
- SPA-Viberti AS.42 Sahariana (47 mm): 23 deg [H1]. Quartermaster Section AS42 (6000 kg, 90/37 kph, 23 deg, 0.71 m, 0.40
    m, 0.30 m, 4x4 scout car); Wikipedia AS.42 (4.5 t, 100 hp, 84 km/h, "2x4")
- Staghound Mk I (T17E1): 29.7 deg [H]. TM 9-741 (official: 32 in ford; 65 pct is the DESCENDING grade); afvdatabase.com
    T17E1 (57 pct, 32 in); Quartermaster Section Staghound Mk I (13,928 kg, 89/50 kph, "57", 0.81 m, 0.46 m trench, 0.53
    m obstacle); Wikipedia (14 t, 2 x 97 hp)
- Staghound Mk III: 29.7 deg [E]. TM 9-741 (official: 32 in ford; 65 pct is the DESCENDING grade); afvdatabase.com T17E1
    (57 pct, 32 in); Quartermaster Section Staghound Mk I (13,928 kg, 89/50 kph, "57", 0.81 m, 0.46 m trench, 0.53 m
    obstacle); Wikipedia (14 t, 2 x 97 hp)
- Steyr RSO/01: 30 deg [H1]. de.wikipedia Raupenschlepper Ost (17 km/h, 30 deg, 670/850 mm ford, 3700 kg empty RSO/01,
    Steyr 85 PS); Wikipedia RSO (85 PS)
- StuG III Ausf. E: 30 deg [H]. QMS StuG III E; RUW StuG III table
- StuG III Ausf. F and F/8: 30 deg [H]. QMS StuG III F; RUW StuG III
- StuG III Ausf. G: 30 deg [H]. QMS StuG III G; RUW StuG III table; ENW StuG III
- StuG IV: 30 deg [H]. QMS StuG IV; RUW StuG IV; ENW StuG IV
- StuH 42: 30 deg [H1]. QMS StuH 42
- Sturmpanzer IV Brummbaer early series (Pz IV chassis, HL120): 30 deg [H1]. Wikipedia (de) Sturmpanzer IV (40 road / 24
    Gelaende, 300 PS, 28.2 t); Wikipedia (en) Sturmpanzer (24 off road, per speed job); panzerworld.com Sturmpanzer
    (15-18 sustained medium terrain, 30 deg up / 40 down, ford 1.00, trench 2.20, step 0.60, 0.85 kg/cm2, 265 net hp, 24
    t)
- Sturmpanzer IV Brummbar: 30 deg [H]. enWP Brummbar (28.2 t, 300 PS, 40/24); deWP 40/24; QMS 478 (28.2 t, cc 15, 30
    deg, ford 0.95, trench 2.02, step 0.6); ruWP Sturmpanzer IV (30 deg, ford 1, trench 2.2, step 0.6, 0.85)
- Sturmtiger (Sturmmorser Tiger): 35 deg [H]. PW Panzersturmmorser (65 t, 1.24, cc 20-25, 35 deg, trench 2.3, step 0.79,
    ford 1.7, 650 PS); QMS 479 (65 t, cc 16, 35 deg, ford 1.56, trench 2.29); enWP 68 t 700 PS; ruWP 66 t 36 deg 1.18
- SU-100: 35 deg [H]. QMS SU-100; RUW SU-100
- SU-122: 35 deg [H1]. QMS SU-122; RUW SU-122
- SU-152 (KV-1S chassis): 36 deg [H]. QMS 830 SU-152 (45.5 t, cc 19, climb "0.36" = 36 deg, ford 1.5, trench 2.7, step
    1.0); ruWP ??-152 (45.5 t, cc 30, 36 deg, ford 0.9, trench 2.5, step 1.2); enWP/deWP 45.5 t 600 PS
- SU-76M: 28 deg [H1]. deWP SU-76 (road 31, cc 22); enWP SU-76 (28 deg, trench 1.6, wall 0.6, ford 0.9, after Chubachin
    2009); ruWP ??-76 (11.2 t, 2x70 hp, 30 deg, ford 0.9, trench 2.0, step 0.6); QMS 826 SU-76M (11.2 t, cc 32, 25 deg)
- SU-85: 35 deg [H]. QMS SU-85; RUW SU-85
- T-20 Komsomolets: 32 deg [H]. ru.wikipedia Komsomolets (3.5 t, 50 hp, 50 km/h, 8-11 km/h dirt/off road, 32 deg, 0.6 m
    ford, 1.4 m ditch, 0.47 m wall, 0.54 kg/cm2); Quartermaster Section T-20 (3460 kg, 48/12 kph, 30 deg, 0.60 m, 0.47
    m); military-review 8-10 (speed job)
- T-26 model 1939: 40 deg [H]. enWP T-26 (cc 16, climbs 40 deg, trench 2.1, step 0.75, ford 0.8, 97 hp for model 1939);
    ruWP ?-26 (8.0-10.28 t, 40 deg); QMS 805 T-26 M1939 (10.46 t, cc 18, 40 deg, trench 1.8, step 0.7)
- T-34 recovery tractor (T-34-T, turretless): 35 deg [E]. QMS T-34 M1942 (base)
- T-34-57 (ZiS-4, 1941): 35 deg [E]. QMS T-34 M1941 (base)
- T-34-76 (1941/1942, V-2-34): 35 deg [H1]. QMS T-34 M1942; RUW T-34; ENW T-34
- T-34-76 captured (Pz.Kpfw. T-34 747(r)): 35 deg [E]. QMS T-34 M1942 (base)
- T-34-76 with applique armour (ekranami): 35 deg [E]. QMS T-34 M1942 (base)
- T-34-85: 35 deg [H1]. QMS T-34/85; RUW T-34-85; MRG (ENW)
- T-34-85 captured (Finnish / German): 35 deg [E]. QMS T-34/85 (base)
- T-60: 34 deg [H1]. ruWP ?-60 (5.8-6.4 t, 70 hp, cc 20-25, 34 deg, ford 0.9, trench 1.7, step 0.6, 0.53-0.63); deWP
    20-25 cc; QMS 807/808 (cc 30, 29-30 deg); enWP 5.8 t 70 hp
- T-70: 32 deg [H]. ruWP ?-70 (9.2 t, 2x70 hp, cc 20-25, 34 deg, ford 1.0, trench 1.7, step 0.7, 0.7); QMS 809 T-70
    M1942 (9.2 t, cc 35, 32 deg, ford 0.9, trench 1.8, step 0.7); enWP 9.2 t
- T15 75 mm GMC (no source found; read as M3 75 mm GMC family): 31.0 deg [E]. all from TM 9-2800 (1943, official, via
    Lone Sentry) M3A1 (same chassis)
- T19 105 mm HMC: 31.0 deg [E]. all from TM 9-2800 (1943, official, via Lone Sentry) M3A1 (same chassis)
- T26E4 Super Pershing: 31 deg [H1]. AFVDB T26E4 (43.5 t, 450 net / 500 gross hp, 25 mph dash / 20 sustained, 60 %, ford
    48 in, trench 96 in, step 46 in, 0.913); enWP about 46 ST plus about 5 ST field armour on pilot 1
- T48 57 mm GMC (SU-57): 31.0 deg [H]. TM 9-2800 (1943, official, via Lone Sentry) T48 57 mm GMC (19,800 lb, 148 bhp, 45
    mph, 60 pct, 32 in, 12 in)
- TACAM R-2 (ZiS-3 76 mm on R-2 / LT vz.35): 29 deg [E]. enWP TACAM R-2 (12 t, Skoda T11/0 125 hp, 25-30 road, ditch 2
    m, obstacle 0.5 m, ford 0.8 m); ruWP TACAM R-2 (12 t, 125 hp, road 30, cc 15); base QMS 945 R-2 (29 deg, cc 15)
- TACAM T-60 (F-22 76 mm on T-60): 29 deg [H1]. enWP TACAM T-60 (9 t, GAZ 202 80 hp, 40 road / 20 off road, ditch 1.3,
    obstacle 0.5, ford 0.6); ruWP TACAM T-60 (32 deg, ford 0.6, trench 1.3, step 0.5); QMS 949 (9 t, road 40, cc 20, 29
    deg, ford 0.9, trench 1.7, step 0.6)
- Tetrarch Mk VII (A17): 30 deg [H1]. enWP Tetrarch (7.6 t, 165 hp, 40 mph / 28 mph off-road); QMS 265 (7.62 t, road 64,
    cc 45, 30 deg, ford 0.91, trench 1.52, step 0.5); ruWP ??????? (35 deg, ford 0.9, trench 1.5, step 0.5)
- Tiger I Ausf E: 35 deg [H]. enWP Tiger I (57 t, 700 PS, 45.4 road, cc 20-25 after Jentz/Doyle); deWP cc 20; PW Tiger
    Ausf E (57 t, 1.09, cc 15, 35 deg, trench 2.3, step 0.79, ford 1.6); QMS 459 (35 deg, ford 1.56, trench 2.49); ruWP
    ???? (35 deg, ford 1.2, 1.03)
- Tiger I early (Ausf H1, smoke dischargers): 35 deg [H]. as Tiger I Ausf E; HL 210 P45 650 PS (enWP Tiger I text, deWP
    650/700)
- Tiger II (Henschel turret): 35 deg [H]. PW Tiger Ausf B (69.8 t, 1.03, cc 15, 35 deg, trench 2.5, step 0.85, ford
    1.6); enWP cc 15-20; ruWP ???? II (68 t, cc 13, 35 deg, ford 1.6, trench 2.5, step 0.85, 1.02); deWP 69.7 t 700 PS
- Tiger II (Porsche turret): 35 deg [H]. as Tiger II; ruWP 68 t
- Type 1 Chi-He (240 hp diesel): 33.7 deg [E]. Wikipedia (en) + Wikipedia (ja) Type 1 Chi-He (240 hp, 17.2 t combat, 44
    km/h); estimates from Type 3 Chi-Nu (same chassis and engine)
- Type 1 Ho-Ni I (75 mm SPG): 34 deg [H]. QMS 713 Ho-Ni I (15.4 t, 170 hp, road 38, cc 26, 34 deg, ford 1.0, trench 2.5,
    step 0.9); ruWP ??-?? I (15.42 t, 30-35 deg, ford 1.0, trench 2.5, step 1.0); enWP 15.4 t 170 hp
- Type 1 Ho-Ni II (105 mm SPG): 34 deg [H1]. QMS 714 Ho-Ni II (16.1 t, 170 hp, road 38, cc 26, 34 deg, ford 1.0, trench
    2.5, step 0.9); enWP Ho-Ni I/II page 170 hp
- Type 2 Ho-I (Chi-He chassis): 33.7 deg [E]. Wikipedia (ja) Type 2 Ho-I (16.7 t combat, 240 hp, 0.69 kg/cm2); Wikipedia
    (en) Type 2 Ho-I (240 hp, 16.1 t); estimates from Chi-Nu
- Type 3 Chi-Nu: 33.7 deg [H]. quartermastersection.com Type 3 (39 road / 23 x-country, 34 deg, 18.8 t, ford 1.0, trench
    2.50, obstacle 0.90); Wikipedia (ja) Type 3 Chi-Nu (grade 2/3 = 33.7 deg, 18.8 t, ford 1 m, 0.7 kg/cm2, 240 hp);
    Wikipedia (en) (240 hp, 19 t)
- Type 3 Ho-Ni III (75 mm tank destroyer): 34 deg [H]. QMS 715 Ho-Ni III (17 t, 170 hp, road 38, cc 26, 34 deg, ford
    1.0, trench 2.5, step 0.9); ruWP ??-?? III (17 t, 30-35 deg, ford 1, trench 2.5, step 1); enWP/deWP 17 t 170 hp
- Type 4 Ho-Ro (150 mm SPG): 34 deg [H1]. QMS 716 Ho-Ro (16.3 t, 170 hp, road 38, cc 26, 34 deg, ford 1.0, trench 2.5,
    step 0.9); enWP/ruWP/deWP 16.3 t 170 hp
- Type 4 Ke-Nu (Ha-Go hull, Chi-Ha turret): 33 deg [H1]. ruWP ??-?? (8.4 t, 110 hp, road 40, 33 deg, ford 1, trench 2);
    enWP 8.4 t 120 hp; deWP 7.4 t 120 PS
- Type 5 Chi-Ri: 30 deg [H1]. ruWP ??-?? (37 t, 550 hp, road 45, 30-35 deg, ford 1.2, trench 2.8); enWP 37.6 t 550 hp;
    deWP 37 t 550 PS
- Type 5 Ho-Ri (Chi-Ri chassis, 105 mm casemate): 30 deg [E]. base Chi-Ri (ruWP ??-??); weight [E] about 40 t (casemate,
    figure not found)
- Type 95 Ha-Go: 33 deg [H1]. ruWP ??-?? (7.4 t, 120 hp, cc 26, 33 deg, ford 1.0, trench 1.85, step 0.8, 0.66); QMS 730
    (7.4 t, road 48, cc 26, 40 deg, ford 1.0, trench 2.0, step 0.6); enWP 7.4 t, 18 mph (29) cc after Zaloga
- Type 97 Chi-Ha (57 mm): 34 deg [H1]. QMS 734 Chi-Ha (15 t, road 38, cc 23, 34 deg, ford 1.0, trench 2.5, step 0.9);
    ruWP ??-?? (15.8 t, 170 hp, cc 19, 30-35 deg, ford 1, trench 2.5, step 1, 0.64); enWP 14.3-15.2 t 170 hp
- Type 97 Chi-Ha 120 mm short gun (navy): 34 deg [H1]. QMS 735 ShinHoto Chi-Ha (15.8 t, road 38, cc 23, 34 deg, ford
    1.0, trench 2.5, step 0.9); ruWP ??-?? 15.8 t 170 hp
- Type 97 ShinHoto Chi-Ha (47 mm): 34 deg [H1]. QMS 735 ShinHoto Chi-Ha (15.8 t, road 38, cc 23, 34 deg, ford 1.0,
    trench 2.5, step 0.9); ruWP ??-?? 15.8 t 170 hp
- Universal Carrier: 30 deg [H1]. Quartermaster Section Universal Carrier Mk I-III (4074/4287 kg, 47/26 kph, 30 deg,
    0.91 m ford); TM 9-2800 Universal Carrier T16 (US-built, different: 6.4 psi = 0.45 kg/cm2, 60 pct, 44 in ford)
- Universal Carrier Wasp flamethrower: 30 deg [E]. Quartermaster Section Universal Carrier Mk I-III (4074/4287 kg, 47/26
    kph, 30 deg, 0.91 m ford); TM 9-2800 Universal Carrier T16 (US-built, different: 6.4 psi = 0.45 kg/cm2, 60 pct, 44
    in ford)
- Universal Carrier with PTRS (Soviet lend-lease): 30 deg [E]. Quartermaster Section Universal Carrier Mk I-III
    (4074/4287 kg, 47/26 kph, 30 deg, 0.91 m ford); TM 9-2800 Universal Carrier T16 (US-built, different: 6.4 psi = 0.45
    kg/cm2, 60 pct, 44 in ford)
- Universal Carrier, 3-inch mortar: 30 deg [E]. Quartermaster Section Universal Carrier Mk I-III (4074/4287 kg, 47/26
    kph, 30 deg, 0.91 m ford); TM 9-2800 Universal Carrier T16 (US-built, different: 6.4 psi = 0.45 kg/cm2, 60 pct, 44
    in ford)
- VW Typ 82 Kuebelwagen: 40 deg [H1]. Wikipedia Volkswagen Kuebelwagen (725 kg empty, 1160 kg GVW, 25 PS from 1943, 80
    km/h, RR 4x2); Quartermaster Section Kuebelwagen (1175 kg, 84 kph, 40 deg, 0.45 m ford)
- VW Type 166 Schwimmwagen: 40 deg [H1]. Wikipedia VW Schwimmwagen (910 kg, 25 hp, 80 land / 10 water); Quartermaster
    Section Schwimmwagen (1362 kg, 40 deg, cross-country 10 kph)
- VW Type 82 Kuebelwagen: 40 deg [H1]. Wikipedia Volkswagen Kuebelwagen (725 kg empty, 1160 kg GVW, 25 PS from 1943, 80
    km/h, RR 4x2); Quartermaster Section Kuebelwagen (1175 kg, 84 kph, 40 deg, 0.45 m ford)
- Wespe (Sd.Kfz. 124): 30 deg [H]. QMS 492 Wespe (11 t, cc 20, 30 deg, ford 0.85, trench 1.7, step 0.56); PW Wespe (11
    t, 0.76, 30 deg, trench 1.7, step 0.42, ford 0.8, 140 PS); deWP cc 24; ruWP (30 deg, ford 0.8, trench 1.7, step
    0.42, 0.76)
- Willys MB: 31.0 deg [H]. TM 9-803 (official, 60 pct, 21 in ford, via search); Quartermaster Section Ford & Willys
    (1625 kg, 65 mph / 29 mph cross-country, 30 deg, 0.46 m); Wikipedia Willys MB (1113 kg curb, 60 hp gross / 54 net,
    4x4)
- Willys MB with armour and .50 M2HB (field conversion): 31.0 deg [H]. TM 9-803 (official, 60 pct, 21 in ford, via
    search); Quartermaster Section Ford & Willys (1625 kg, 65 mph / 29 mph cross-country, 30 deg, 0.46 m); Wikipedia
    Willys MB (1113 kg curb, 60 hp gross / 54 net, 4x4)
- Willys MB with AT gun: 31.0 deg [H]. TM 9-803 (official, 60 pct, 21 in ford, via search); Quartermaster Section Ford &
    Willys (1625 kg, 65 mph / 29 mph cross-country, 30 deg, 0.46 m); Wikipedia Willys MB (1113 kg curb, 60 hp gross / 54
    net, 4x4)
- Willys MB with twin bazooka: 31.0 deg [H]. TM 9-803 (official, 60 pct, 21 in ford, via search); Quartermaster Section
    Ford & Willys (1625 kg, 65 mph / 29 mph cross-country, 30 deg, 0.46 m); Wikipedia Willys MB (1113 kg curb, 60 hp
    gross / 54 net, 4x4)
- ZiS-30 (57 mm on Komsomolets): 32 deg [H1]. ruWP ???-30 (4.0 t, 50 hp, 32 deg, ford 0.6, trench 1.4, step 0.47); enWP
    4 t; deWP 4.5 t
- ZiS-5: 15 deg [H1]. Quartermaster Section ZiS-5 (3100 kg, 60/17 kph, 15 deg, 0.60 m, 4x2); ru.wikipedia ZiS-5 (3075 kg
    curb / 6100 gross, 73 hp, 4x2)
- ZSU-37 (SU-76M chassis): 25 deg [H1]. enWP ZSU-37 (11.5 t, road 45, cc 30, step 0.67, trench 2, ford 0.9, 25 deg, 160
    hp forced GAZ-203); ruWP ???-37 (2x70 hp, road 42, cc 20-25, ford 1.0, trench 1.7); deWP 11.5 t 45 km/h 180 PS

## 7. Short of MaxSlope by power (90 defs; reported, not bent)

MaxSlope is the historical figure; the pull in 1st gear from power and weight runs out first. Not raised.

| def                                      | climb deg | MaxSlope deg | gap  |
|------------------------------------------|-----------|--------------|------|
| btr/ba64/ba64                            | 34.4      | 36           | 1.6  |
| btr/csaba39m/csaba39m                    | 27.4      | 30           | 2.6  |
| btr/csaba40m/csaba40m                    | 27.4      | 30           | 2.6  |
| btr/mk2daimler/mk2daimler                | 25.9      | 30           | 4.1  |
| btr/mk2daimler/mk2daimler_43             | 25.9      | 30           | 4.1  |
| btr/mk2daimler/mk2daimler_lj             | 25.9      | 30           | 4.1  |
| btr/panhard_rom/panhard_rom              | 24.3      | 45           | 20.7 |
| btr/sdkfz301wanze/sdkfz301wanze          | 5.8       | 24           | 18.2 |
| btr/staghound/staghound                  | 29.6      | 29.7         | 0.1  |
| btr/staghound/staghound_e1               | 29.6      | 29.7         | 0.1  |
| btr/staghound_mk3/staghound_mk3          | 29.6      | 29.7         | 0.1  |
| car/blitz3_6/blitz3_6                    | 26.9      | 30           | 3.1  |
| car/blitz3_6/blitz3_6_ger2               | 26.9      | 30           | 3.1  |
| car/blitz3_6/blitz3_6art                 | 26.9      | 30           | 3.1  |
| car/blitz3_6/blitz3_6art_ger2            | 26.9      | 30           | 3.1  |
| car/blitz3_6/blitz3_6inf                 | 26.9      | 30           | 3.1  |
| car/blitz3_6eng/blitz3_6eng              | 26.9      | 30           | 3.1  |
| car/blitz3_6eng/blitz3_6eng_ger2         | 26.9      | 30           | 3.1  |
| car/blitz3_6f/blitz3_6f                  | 26.9      | 30           | 3.1  |
| car/kubel/kubel                          | 34.3      | 40           | 5.7  |
| car/kubel_mgun/kubel_mgun                | 34.3      | 40           | 5.7  |
| car/kubel_mgun/kubel_mgun_34             | 34.3      | 40           | 5.7  |
| tank_heavy/is1/is1                       | 30.2      | 38           | 7.8  |
| tank_heavy/is1/is122                     | 28.9      | 36           | 7.1  |
| tank_heavy/is1/is122_guard               | 28.9      | 36           | 7.1  |
| tank_heavy/is1/is1_guard                 | 30.2      | 38           | 7.8  |
| tank_heavy/is2/is2                       | 28.9      | 36           | 7.1  |
| tank_heavy/is2/is2_44                    | 28.9      | 36           | 7.1  |
| tank_heavy/is2/is2_elite                 | 28.9      | 36           | 7.1  |
| tank_heavy/is2/is2_elite_44              | 28.9      | 36           | 7.1  |
| tank_heavy/is2/is2_guard                 | 28.9      | 36           | 7.1  |
| tank_heavy/is2/is2_guard_44              | 28.9      | 36           | 7.1  |
| tank_heavy/isu122/isu122                 | 28.9      | 36           | 7.1  |
| tank_heavy/isu122/isu122_44              | 28.9      | 36           | 7.1  |
| tank_heavy/isu122/isu122_guard           | 28.9      | 36           | 7.1  |
| tank_heavy/isu122/isu122_guard_44        | 28.9      | 36           | 7.1  |
| tank_heavy/isu152/isu152                 | 28.9      | 36           | 7.1  |
| tank_heavy/isu152/isu152_guard           | 28.9      | 36           | 7.1  |
| tank_heavy/kv1_41/kv1_41                 | 34.2      | 36           | 1.8  |
| tank_heavy/kv1_41/kv1s                   | 31.3      | 36           | 4.7  |
| tank_heavy/kv1_41/kv1s_42                | 31.3      | 36           | 4.7  |
| tank_heavy/kv1_41/kv1s_guard             | 31.3      | 36           | 4.7  |
| tank_heavy/kv1_41/kv8_41                 | 33.3      | 36           | 2.7  |
| tank_heavy/kv1_41/su152                  | 29        | 36           | 7.0  |
| tank_heavy/kv85/kv85                     | 31.1      | 36           | 4.9  |
| tank_heavy/kv85/kv85_guard               | 31.1      | 36           | 4.9  |
| tank_heavy/m26_pershing/m26_pershing     | 24        | 30           | 6.0  |
| tank_heavy/m26_pershing/m26_pershing_vet | 24        | 30           | 6.0  |
| tank_heavy/pzkpfw756/pzkpfw756           | 32        | 36           | 4.0  |
| tank_light/bm_8_24/bm_8_24               | 24.1      | 34           | 9.9  |
| tank_light/bt7/bt7_35                    | 32.4      | 40           | 7.6  |
| tank_light/bt7/bt7_35k                   | 32.4      | 40           | 7.6  |
| tank_light/bt7/bt7_37_0                  | 32.4      | 40           | 7.6  |
| tank_light/bt7/bt7_37_1                  | 32.4      | 40           | 7.6  |
| tank_light/bt7a/bt7a                     | 33.7      | 42           | 8.3  |
| tank_light/m24/m24                       | 18        | 31           | 13.0 |
| tank_light/m5a1/m5a1                     | 25.1      | 31           | 5.9  |
| tank_light/m5a1/m5a1_eng                 | 25.1      | 31           | 5.9  |
| tank_light/m8/m8                         | 24.3      | 31           | 6.7  |
| tank_light/nimrod/nimrod                 | 35.3      | 40           | 4.7  |
| tank_light/sdkfz303/sdkfz303             | 19        | 30           | 11.0 |
| tank_light/t26/t26                       | 36.9      | 40           | 3.1  |
| tank_light/t60/t60                       | 24.1      | 34           | 9.9  |
| tank_light/tacam_t60/tacam_t60           | 19.3      | 29           | 9.7  |
| tank_medium/bishop/bishop                | 27.4      | 32           | 4.6  |
| tank_medium/m1139/m1139                  | 38.3      | 40           | 1.7  |
| tank_medium/m19/m19                      | 19.3      | 31           | 11.7 |
| tank_medium/mk2a/mk2a                    | 25.6      | 30           | 4.4  |
| tank_medium/mk3/mk3                      | 27.7      | 32           | 4.3  |
| tank_medium/mk3/mk3_43                   | 27.7      | 32           | 4.3  |
| tank_medium/su122/su122                  | 33.3      | 35           | 1.7  |
| tank_medium/su85/su85                    | 31.4      | 35           | 3.6  |
| tank_medium/su85/su85_guard              | 31.4      | 35           | 3.6  |
| tank_medium/t34_0/t34_0                  | 33.8      | 35           | 1.2  |
| tank_medium/t34_3/ot_t34_3               | 30        | 35           | 5.0  |
| tank_medium/t34_3/t34_3                  | 30        | 35           | 5.0  |
| tank_medium/t34_3/t34_3_elite            | 30        | 35           | 5.0  |
| tank_medium/t34_3/t34_3_guard            | 30        | 35           | 5.0  |
| tank_medium/t34_3_43/t34_3_43            | 30        | 35           | 5.0  |
| tank_medium/t34_3_fin/t34_3_fin          | 30        | 35           | 5.0  |
| tank_medium/t34_3_fin/t34_3_fin_vet      | 30        | 35           | 5.0  |
| tank_medium/t34_3_ger2/t34_3_ger2        | 30        | 35           | 5.0  |
| tank_medium/turan1/turan1                | 26.3      | 45           | 18.7 |
| tank_medium/turan1/turan1_44             | 26.3      | 45           | 18.7 |
| tank_medium/turan2/turan2                | 24.9      | 45           | 20.1 |
| tank_medium/turan2/turan2_vet            | 24.9      | 45           | 20.1 |
| tank_medium/turan3/turan3                | 22.6      | 45           | 22.4 |
| tank_medium/turan3/turan3_vet            | 22.6      | 45           | 22.4 |
| tank_medium/zrinyi1/zrinyi1              | 26.1      | 45           | 18.9 |
| tank_medium/zrinyi2/zrinyi2              | 24.1      | 45           | 20.9 |

Big gaps: Turan and Zrinyi family (22-26 against 45), Panhard 178 Rom (24 against 45), M24 (18 against 31), M19
(19 against 31), Goliath (19 against 30), M26 (24 against 30), BM-8-24 and T-60 (24 against 34), Wanze (5.8
against 24: one gear, cannot hold 10 deg). Likely causes: a low-range or first gear not in the family data, or a
power figure too low [I]. The owner may want these families researched again.

## 8. Pather profiles (proposal only, not written)

Ground speed off road comes from the pather profile of each chassis (set per profile, Height rows per slope),
not from the Locomotion. The owner profile plan is still open. Proposal: one profile per drive class (tracked,
half-track, all-wheel drive, rear drive, motorcycle) with off-road factors from the mob research offroad_kmh /
road_kmh ratios and slope rows that end at the class MaxSlope. Not built.


## 9. Reverse at the full real speed (2026-12-12)

Owner, 2026-12-12: "amend all entity reverse speeds to their full realistic value and to handle the issues found
here just now". Loose tree only, not packed, not run in the game [T]. Records and report: E:\arsenal-tmp\reverse-full\
(REPORT.md, defs.tsv = every def, loco.tsv, plan-default, plan-mp, orig = the files as they were).

Rule. Forward MaxSpeed stays 2/3 of real. Reverse share = real reverse km/h per gear / game MaxSpeed, so for a def
at 2/3 every share of the list is the old share x 1.5 (rounded to 3 places); a def at 1:1 (Goliath) is unchanged.
The real reverse figures are the ones of section 4 (old share x real top); no new figure was made up and every tag
stays on its line ([E] 373 defs, [H] 62, [H1] 34, "[H1] box, [E] fit" 2). Engine: reverse top = last RearGears share
x MaxSpeed x terrain factor (eChassisVehicle.cpp:198, 653, 1088); no reverse-only cap and no clamp on the share;
at most 5 shares, strictly ascending (1365 area) [V].

Reverse = forward boxes. 18 defs have a box that gives the same gears both ways (rear driver). Their RearGears
stay the mirror of their forward Gears, so reverse top = forward top at the game scale (2/3 of real), unchanged
from 2026-12-04. A x 1.5 list capped at share 1 was written first on 2026-12-12 and taken back at review: a
vehicle never reverses faster than its game forward top, and the mirror keeps the gear steps of both ways equal.

| def                                   | family               | tag  | RearGears (= Gears)        | game reverse top km/h |
|---------------------------------------|----------------------|------|----------------------------|-----------------------|
| btr/ab41/ab41                         | dualdrive_ac_generic | [E]  | 0.132 0.228 0.444 0.799 1  | 52                    |
| btr/csaba39m/csaba39m, csaba40m       | dualdrive_ac_generic | [E]  | 0.132 0.228 0.444 0.799 1  | 43.3                  |
| btr/panhard_rom/panhard_rom           | dualdrive_ac_generic | [E]  | 0.132 0.228 0.444 0.799 1  | 48                    |
| car/as423/as423                       | dualdrive_ac_generic | [E]  | 0.132 0.228 0.444 0.799 1  | 56                    |
| btr/mk2daimler (mk2daimler, _43, _lj) | daimler_preselector  | [E]  | 0.131 0.229 0.444 0.799 1  | 53.3                  |
| btr/sdkfz234 family (8 defs)          | tatra_234            | [E]  | 0.109 0.196 0.288 0.679 1  | 60                    |
| btr/sdkfz232/sdkfz232                 | eight_rad            | [H1] | 0.099 0.18 0.28 0.66 1     | 56.7                  |
| tank_light/tacam_r2/tacam_r2          | vz35_6x6             | [E]  | 0.1 0.171 0.279 0.679 1    | 20                    |

Open: np_sdkfz231 (six-wheeled, rear driving position) has one slow reverse gear; whether it belongs here needs a
source (open item N-814).

Sourced figures applied 2026-12-12 (owner: "Manuals and IL-2"). The reverse figures of section 4 of
notes/robz-reverse-sources.md that rest on period manuals, reference books, encyclopedia pages or IL-2 game-studio
sheets (rank 1 to 4) are in the data: 15 families, 151 defs, 138 RearGears lines (speedset loco-write, no hand
edit). Share per def = source reverse share of top x def real top / game MaxSpeed. Families: ssg76, ssg77, ak7200,
mb_h4_churchill, olvar_tiger2, variorex_250 (IL-2 sheets); kv_4x2 (IS manual 1944, both reverse gears, the high
one doubted as usable), t34_5sp, t34_4sp (T-34-85 manual 1949), m5ht_ihc (TM 9-707), vw_typ82 (TM E9-803),
m8_m20 (TM 9-1743), opel_blitz (Opel table), vw_typ166 (de.wikipedia ratios + TM E9-803), torqmatic_900t (TM 9-755).
The section 4 entries of these families give the new figure with the old one as "was". Not applied: the War
Thunder only and suspect families, the rear-driver defs waiting for the owner (ab41, panhard_rom, np_sdkfz231,
ba11), the mirror defs, and rows with no change (warner_t93, gaz_aa_demult, bm13). loco-check 151 ok in the
default and the mp view. Records: E:\arsenal-tmp\reverse-apply\ (rows.tsv, loco.tsv, orig). The table the pass
worked from is section 4 of notes/robz-reverse-sources.md, with the applied rows marked. Not run in the game [T].

Gear switch delay (owner 2026-12-12: "gear switch delay can go"). The wait at standstill after a reversal is off:
the GearSwitchDelay line is a comment in properties/tank_unarmed.ext:576 (macro "locomotion", was 2.0 s, read
through the base game tank.ext by tanks and other tracked vehicles) and properties/spawner.ext:116
("locomotion_v2", was 1.5 s). Engine default 0 (eChassisVehicle.cpp:159, 1102) [V]. Cars and armoured cars never
had it. Not run in the game [T] (N-813).

Left as they are (reason): 121 towed guns, kitchen and trailer read {RearGears 0.33 0.5} from
properties/cannon_armor.ext (class file, push speeds, not on the 2/3 scale, no figure); karlthor {RearGears 0.43}
(no figure, open item); Goliath (1:1, share 1); airborne_spawner x3 and 84_smoke_off_map (not driven). Not read by
any def: properties car.ext, car1.ext, armoredcar.ext, tank_unarmed.ext, spawner.ext (every def has its own line),
guzzi-sa500 wreck .inc copies (_x, _xx), pz1 / pz1_ger2 (commented out), sdkfz301wanze.def:99 (mp section line, a
later line wins). Planes (wheel chassis) and 203b4 / 280br5 have no RearGears: engine default 0.2 0.3 0.5 0.7 1.
Hand edits: the five moto.inc include lines (hd, type97, m72, r12_34, r12_body.inc) take reargears(..); skink got
the m4_synchro reverse (M4A1 chassis, 5.4 of 42 [H]) though its line had no comment.

Reverse acceleration (explained, not changed). Net pull in a gear = (MaxSpeed/StartTime + MaxSpeed/StopTime) /
share - MaxSpeed/StopTime (eChassisVehicle.cpp:541-543) [V]. With StopTime back at the 1.30.10 values (2 s on the
StuG, owner 2026-12-11) the MaxSpeed/StopTime part is large and a small share divides it, so reverse starts almost
at once. StuG III G (MaxSpeed 26.67 km/h = 7.41 m/s, StartTime 19.5, StopTime 2): sa = 0.38 + 3.70 = 4.08 m/s2;
reverse share 0.11 (before) 33.4 m/s2, share 0.165 (now) about 21 m/s2: 4.4 km/h is reached in about 0.06 s.
A larger share lowers the pull, so the full-speed reverse starts a little softer than before, but still near
instant. Only StartTime / StopTime could change that; they are not touched (owner decision of 2026-12-11).
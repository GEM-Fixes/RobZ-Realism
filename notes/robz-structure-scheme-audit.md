# RobZ Realism 1.31.0: vehicle damage scheme ("structure") audit

Made 2026-11-29 by structaudit.js (E:\arsenal-tmp\structaudit\), read-only, no game run.
Scope: every entity .def under resource/entity/ that has at least one top-level {component} (vehicles, guns,
mortars, MG tripods, boats, planes, trains, ammo boxes), RobZ 1.31.0 loose files laid over the vanilla game
(AS64 view, single player: (mod not "mp") blocks count). How the engine picks a scheme is written up in
E:\arsenal-tmp\structaudit\format.md.

## What is measured and what is a judgement

Measured (exact, from the files):
- which directory each unit resolves to (registry set/registry/unit.reg, else a directory named like the .def);
- for each part of the unit whether <dir>/<part>.mtl exists, sprites for parts the unit lacks, sprites whose
  alpharef value has no pixel in the scheme picture (never visible), turret/gun counts, tracks vs wheels;
- shape: length/width of the non-transparent area of the scheme picture (front is up) against length/width of
  the model's collision volumes seen from above. "shape" = scheme ratio / model ratio; 1.00 = same proportions.
  The limit (1.37x either way) is the 90th percentile of units that use a directory of their own
  name (n=259, median 1.10), so about 1 in 10 correct schemes still crosses it.
Judgement:
- who a directory "belongs" to: a unit whose .def name equals the directory name, else the unit whose model
  file name equals it, else the only user, else the user it fits best (fewest signs, closest shape);
- "fair sharing": another unit with the same model file, or a borrower with no sign at all (listed in the
  last table; look at those by eye before calling them fine);
- the shape number is rough for guns and mortars (the model may be in travel or firing pose, the picture in the
  other) and for units with few collision volumes. Planes, boats and trains are in the tables for completeness.

## Counts

| class           | units | detail                                                                               |
|-----------------|-------|--------------------------------------------------------------------------------------|
| NO SCHEME       | 136   | 22 untouched vanilla; 29 have a directory under their model name (one registry line) |
| BORROWED        | 202   | 50 misfit, 53 gaps only, 99 no sign; line added by RobZ: 93                          |
| WRONG           | 169   | 89 misfit, 80 gaps only; 38 untouched vanilla                                        |
| OWN AND FITTING | 222   | own or same-model directory, no sign                                                 |
| total           | 729   | 300 of 340 structure directories are used                                            |

Sign counts over all units: missing 208, extra 52, turret/gun-count 21, shape 46, no-part-mask 31, dead-sprite 18, track-vs-wheel 1, scheme-size 1.
"misfit" = at least one of: extra sprite, dead sprite, no part mask, turret/gun count, track vs wheel, scheme size,
shape. "gaps only" = the only sign is part sprites missing (those parts never light up when damaged).

## Findings that hold for many units

- RobZ part names that vanilla does not have: internal_components, transmission, turret_drive, vertical_drive, gun_breech, tarp, shield01, shield1, shield2, shield3, shield4, shieldl10, shieldr10, shieldl9, gun2, armor_turret, armor_hull.
  Of these, shield1, shield2, shield3, shield4 have a sprite in some directory; the rest (internal_components, transmission, turret_drive, vertical_drive, gun_breech, tarp, shield01, shieldl10, shieldr10, shieldl9, gun2, armor_turret, armor_hull)
  have a sprite in no scheme directory of the game or the mod, and the engine has no generic
  placement: a part is drawn only from <scheme dir>/<part name>.mtl (eActorComponent.cpp:62-83). So these
  modules are never shown on the module view, on any unit. Missing sprites for RobZ-only or never-drawn part
  names are listed per unit in audit.tsv (missingNewOrNeverDrawn) and do not count as a sign here.
- 149 part names have no sprite anywhere (also plane/boat/train parts and the shieldl*/shieldr* skirts).
- RobZ's components_tank macro (properties/tank_unarmed.ext) gives every tank a "turret" and a "gun" part, casemate
  guns included; schemes of casemate vehicles have no turret sprite, so "missing turret" shows up there.
- Registry (set/registry/unit.reg; the RobZ copy replaces the vanilla file): 320 units. Listed twice (the first
  wins): crusaderaa1 x2, bedford_eng x2, type1hmg_stan_fix x2.
  Lines for units that have no .def: t34_3_ger->t34_3, flak38_ger2->flak38, emil->nashorn, 303_bren_tripod_aa->mgun_stan, gmc_arm->truck6, blitz3_6arm->truck4, zis5arm->truck4, zis42_maxim->zis42, universal_carrier_usa->universal_carrier, platform_gun->platform, armored_locomotive->steam_locomotive.
- Directories no unit uses (40): air-bag, brixia45, cruisermk1, cruisermk3, dickermax, flak-38-1, flakt2_20_wheeled, flakt96_25_wheeled, ho-ha, ho-ha_inf, ho-ri2, is2_43, is2_44, isuzutx40_aa, isuzutx40_art, maus, mortar_ship, np_sdkfz135_1, np_sdkfz250_1, np_sdkfz250_11, np_sdkfz8, pak41-le, pg1, pz3f, pz4f_1, pz6b, r35, s100_backflak, s100_frontflak, s100_middleflak, sdkfz7_1, sg, sturer_emil, sturmpz1, t-38, t29, tank, tramway, u-boat, zis42.

## Ten worst cases

Units RobZ touched (def or scheme from the mod), ranked by the number of misfit signs plus how far the shape is
off (|ln shape|). Untouched vanilla misfits (e.g. dshk_stan, flak38) are in the class tables.

| #  | unit                   | class    | directory              | signs                                      | shape | vanilla as is |
|----|------------------------|----------|------------------------|--------------------------------------------|-------|---------------|
| 1  | sg43_goryunov          | WRONG    | sg43_goryunov          | missing,extra,dead-sprite,turret/gun-count | 1.37  | no            |
| 2  | as423                  | WRONG    | as423                  | missing,extra,dead-sprite,turret/gun-count | 0.90  | no            |
| 3  | type4_75mm             | BORROWED | flak18                 | extra,shape                                | 2.26  | no            |
| 4  | type4_75mm_elite       | BORROWED | flak18                 | extra,shape                                | 2.26  | no            |
| 5  | 2cm_flak38             | WRONG    | 2cm_flak38             | missing,extra,shape                        | 0.54  | no            |
| 6  | dshk_zenit             | WRONG    | dshk_zenit             | dead-sprite,shape                          | 1.63  | no            |
| 7  | 2_inch_mk_ii           | BORROWED | sgrw42                 | missing,shape                              | 4.00  | no            |
| 8  | 2cm_flakvierling38_fix | WRONG    | 2cm_flakvierling38_fix | extra,shape                                | 1.45  | no            |
| 9  | sdkfz8                 | BORROWED | sdkfz251_17            | extra,turret/gun-count                     | 0.75  | no            |
| 10 | ss-d                   | WRONG    | ss-d                   | missing,extra,dead-sprite                  | 0.80  | no            |

## 1. NO SCHEME

Nothing resolves: no registry line and no directory named like the .def (or the registry names a directory with
no scheme picture). In game the module view shows only the empty background and no part is ever drawn
(eGC_PanelVehicle.cpp:46-49, 107-109). "fix" = a directory named like the unit's model file that exists,
with the signs it would have; a line {"<unit>" {structure "<dir>"}} in unit.reg would use it.

| unit                         | kind         | from    | why              | fix: dir (signs, shape)                 |
|------------------------------|--------------|---------|------------------|-----------------------------------------|
| t20_fin                      | btr          | mod     | nothing resolves | t20 (missing, 1.10)                     |
| universal_carrier_ptrs       | btr          | mod     | nothing resolves | universal_carrier (missing, 1.10)       |
| flak36a_fin                  | cannon       | mod     | nothing resolves | flak36a (none, 1.09)                    |
| qf2_40                       | cannon       | mod     | nothing resolves | qf2 (dead-sprite, 0.96)                 |
| type4_200mm_elite            | cannon       | mod     | nothing resolves | type4_200mm (missing,dead-sprite, 0.96) |
| botond2                      | car          | mod     | nothing resolves | botond (missing, 0.86)                  |
| mg34_lafette_ger2            | mg_tripods   | mod     | nothing resolves | mg34_lafette (missing,no-part-mask, -)  |
| mg34_lafette_ss              | mg_tripods   | mod     | nothing resolves | mg34_lafette (missing,no-part-mask, -)  |
| mg42_lafette_ger2            | mg_tripods   | mod     | nothing resolves | mg34_lafette (missing,no-part-mask, -)  |
| mg42_lafette_ss              | mg_tripods   | mod     | nothing resolves | mg34_lafette (missing,no-part-mask, -)  |
| mg42_lafette_vet             | mg_tripods   | mod     | nothing resolves | mg34_lafette (missing,no-part-mask, -)  |
| type1_stan                   | mg_tripods   | mod     | nothing resolves | type92_stan (missing,no-part-mask, -)   |
| type92_stan_mohpa            | mg_tripods   | mod     | nothing resolves | type92_stan (missing,no-part-mask, -)   |
| chi-ri_2                     | tank_heavy   | mod     | nothing resolves | chi-ri (none, 0.97)                     |
| pz6bh_ss                     | tank_heavy   | mod     | nothing resolves | pz6bh (none, 0.84)                      |
| pz6e_hungarian               | tank_heavy   | mod     | nothing resolves | pz6e (none, 0.95)                       |
| ss-ki                        | tank_light   | mod     | nothing resolves | ss-d (missing,extra,dead-sprite, 0.80)  |
| ss-ki_single                 | tank_light   | mod     | nothing resolves | ss-d (missing,extra,dead-sprite, 0.80)  |
| grant_m3r                    | tank_medium  | mod     | nothing resolves | grant_m3 (none, 1.07)                   |
| hetzer_ss                    | tank_medium  | mod     | nothing resolves | hetzer (missing, 0.97)                  |
| jagdpanther_ss               | tank_medium  | mod     | nothing resolves | jagdpanther (none, 0.75)                |
| jagdpanzer_iv_ss             | tank_medium  | mod     | nothing resolves | jagdpanzer_iv (dead-sprite, 0.88)       |
| m149_vet                     | tank_medium  | mod     | nothing resolves | m149 (none, 1.02)                       |
| nashorn_ss                   | tank_medium  | mod     | nothing resolves | nashorn (missing, 0.81)                 |
| panther5g_hungarian          | tank_medium  | mod     | nothing resolves | pz5g (none, 1.01)                       |
| stug4g_vet                   | tank_medium  | mod     | nothing resolves | stug4g (missing, 1.15)                  |
| t34m_single                  | tank_medium  | mod     | nothing resolves | t34m (missing, 1.03)                    |
| turan2_vet                   | tank_medium  | mod     | nothing resolves | turan2 (none, 0.85)                     |
| tramway_driveable            | train        | vanilla | nothing resolves | tramway (none, 1.08)                    |
| a6m_m21_86                   | airborne     | vanilla | nothing resolves |                                         |
| cg-4a                        | airborne     | vanilla | nothing resolves |                                         |
| do-24t                       | airborne     | vanilla | nothing resolves |                                         |
| do-24t_1                     | airborne     | vanilla | nothing resolves |                                         |
| ju-52_destroyed              | airborne     | vanilla | nothing resolves |                                         |
| airborne_spawner             | airdrop      | mod     | nothing resolves |                                         |
| airborne_spawner_m1_57mm     | airdrop      | mod     | nothing resolves |                                         |
| airborne_spawner_m8_howitzer | airdrop      | mod     | nothing resolves |                                         |
| ammo_box_axm_art             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_axm_inf             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_axm_special         | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_eng_art             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_eng_inf             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_eng_special         | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_ger_art             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_ger_inf             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_ger_special         | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_jap_art             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_jap_inf             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_jap_special         | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_rus_art             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_rus_inf             | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_rus_special         | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_us_art              | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_us_inf              | ammo_box     | mod     | nothing resolves |                                         |
| ammo_box_us_special          | ammo_box     | mod     | nothing resolves |                                         |
| ho-ha3mgun_single            | btr          | mod     | nothing resolves |                                         |
| m3_single                    | btr          | mod     | nothing resolves |                                         |
| m3_usa_single                | btr          | mod     | nothing resolves |                                         |
| np_sdkfz234_4                | btr          | mod     | nothing resolves |                                         |
| np_t48_en                    | btr          | mod     | nothing resolves |                                         |
| np_t48_us                    | btr          | mod     | nothing resolves |                                         |
| sdkfz251_1_late_ss           | btr          | mod     | nothing resolves |                                         |
| sdkfz251_1_single            | btr          | mod     | nothing resolves |                                         |
| sdkfz301wanze                | btr          | mod     | nothing resolves |                                         |
| zgkw303f                     | btr          | mod     | nothing resolves |                                         |
| 120mm_l50                    | cannon       | vanilla | nothing resolves |                                         |
| 20mm_breda_1935              | cannon       | mod     | nothing resolves |                                         |
| 22                           | cannon       | mod     | nothing resolves |                                         |
| 44m_buzoganyveto             | cannon       | mod     | nothing resolves |                                         |
| 76mm_m1909                   | cannon       | mod     | nothing resolves |                                         |
| 76mm_m1909_bul               | cannon       | mod     | nothing resolves |                                         |
| 76mm_m1909_fin               | cannon       | mod     | nothing resolves |                                         |
| bredam31                     | cannon       | mod     | nothing resolves |                                         |
| bredasafat77_stan            | cannon       | mod     | nothing resolves |                                         |
| cannone7527                  | cannon       | mod     | nothing resolves |                                         |
| elite_resita                 | cannon       | mod     | nothing resolves |                                         |
| nebelwerfer41_2              | cannon       | mod     | nothing resolves |                                         |
| oerlikon_fix                 | cannon       | vanilla | nothing resolves |                                         |
| pak38_elite                  | cannon       | mod     | nothing resolves |                                         |
| resita                       | cannon       | mod     | nothing resolves |                                         |
| skoda_75mm_gebirgskanone     | cannon       | mod     | nothing resolves |                                         |
| svarka_move                  | cannon       | vanilla | nothing resolves |                                         |
| 3ro                          | car          | mod     | nothing resolves |                                         |
| fiat35                       | car          | mod     | nothing resolves |                                         |
| fiat35_ai                    | car          | mod     | nothing resolves |                                         |
| fiat35_art                   | car          | mod     | nothing resolves |                                         |
| fiat35_bomb                  | car          | mod     | nothing resolves |                                         |
| fiat35_eng                   | car          | mod     | nothing resolves |                                         |
| fiat35_inf                   | car          | mod     | nothing resolves |                                         |
| fiat626                      | car          | mod     | nothing resolves |                                         |
| fiat626_art                  | car          | mod     | nothing resolves |                                         |
| fiat626_inf                  | car          | mod     | nothing resolves |                                         |
| fiataa35                     | car          | mod     | nothing resolves |                                         |
| guzzi-sa500                  | car          | mod     | nothing resolves |                                         |
| k50_tractor                  | car          | mod     | nothing resolves |                                         |
| np_sdkfz251_1_late_single    | car          | mod     | nothing resolves |                                         |
| np_sdkfz251_hun              | car          | mod     | nothing resolves |                                         |
| np_willysmb_en               | car          | mod     | nothing resolves |                                         |
| crate6_b                     | construction | vanilla | nothing resolves |                                         |
| crate7_b                     | construction | vanilla | nothing resolves |                                         |
| crate8_art                   | construction | mod     | nothing resolves |                                         |
| crate8_inf                   | construction | mod     | nothing resolves |                                         |
| kitchen                      | construction | vanilla | nothing resolves |                                         |
| trailer                      | construction | vanilla | nothing resolves |                                         |
| adn_destroyer                | marine       | vanilla | nothing resolves |                                         |
| armor_barge_cs1              | marine       | vanilla | nothing resolves |                                         |
| armor_barge_cs2              | marine       | vanilla | nothing resolves |                                         |
| armor_barge_eng              | marine       | vanilla | nothing resolves |                                         |
| bk1124_k                     | marine       | vanilla | nothing resolves |                                         |
| coaster_ship                 | marine       | vanilla | nothing resolves |                                         |
| s100_k                       | marine       | vanilla | nothing resolves |                                         |
| ya5_k                        | marine       | vanilla | nothing resolves |                                         |
| ds39_degtyaryov              | mg_tripods   | mod     | nothing resolves |                                         |
| maxim_1910_30                | mg_tripods   | mod     | nothing resolves |                                         |
| bm_37                        | mortars      | mod     | nothing resolves |                                         |
| 84_smoke_off_map             | off_map      | mod     | nothing resolves |                                         |
| m26e4_ace                    | tank_heavy   | mod     | nothing resolves |                                         |
| pz6e_hun                     | tank_heavy   | mod     | nothing resolves |                                         |
| pz6e_hun_vet                 | tank_heavy   | mod     | nothing resolves |                                         |
| bt42                         | tank_light   | mod     | nothing resolves |                                         |
| m15_contraereo               | tank_light   | mod     | nothing resolves |                                         |
| marder_3m_ss                 | tank_light   | mod     | nothing resolves |                                         |
| p40                          | tank_light   | mod     | nothing resolves |                                         |
| tacam_r2                     | tank_light   | mod     | nothing resolves |                                         |
| toldi1_rocket                | tank_light   | mod     | nothing resolves |                                         |
| jagdpanzer_iv_l48_ss         | tank_medium  | mod     | nothing resolves |                                         |
| kblitz                       | tank_medium  | mod     | nothing resolves |                                         |
| m9053                        | tank_medium  | mod     | nothing resolves |                                         |
| m9053_vet                    | tank_medium  | mod     | nothing resolves |                                         |
| ot_t34_3                     | tank_medium  | mod     | nothing resolves |                                         |
| t34_3_fin                    | tank_medium  | mod     | nothing resolves |                                         |
| t34_3_fin_vet                | tank_medium  | mod     | nothing resolves |                                         |
| t34_3_ger2                   | tank_medium  | mod     | nothing resolves |                                         |
| turan1_44                    | tank_medium  | mod     | nothing resolves |                                         |
| turan3_vet                   | tank_medium  | mod     | nothing resolves |                                         |
| crane_rail1                  | train        | vanilla | nothing resolves |                                         |

## 2. BORROWED

The unit uses a directory that belongs to another unit with a different model. Grouped by directory, worst
group first; "owner" is who the directory belongs to and how that was decided. "registry" says whether the line
that sends the unit there is RobZ's own or the same as vanilla. "own dir" = a directory named after this unit or
its model that exists but is not used, with the signs it would have.

| directory           | owner               | owner decided by                | unit                   | kind        | signs                          | shape | registry        | own dir                      |
|---------------------|---------------------|---------------------------------|------------------------|-------------|--------------------------------|-------|-----------------|------------------------------|
| flak18              | flak18              | def stem = directory            | type4_75mm             | cannon      | extra,shape                    | 2.26  | same as vanilla |                              |
| flak18              | flak18              | def stem = directory            | type4_75mm_elite       | cannon      | extra,shape                    | 2.26  | added by mod    |                              |
| flak18              | flak18              | def stem = directory            | flak36a_vet            | cannon      | none                           | 1.09  | added by mod    | flak36a (none)               |
| sgrw42              | sgrw42              | def stem = directory            | 2_inch_mk_ii           | mortars     | missing,shape                  | 4.00  | added by mod    |                              |
| sgrw42              | sgrw42              | def stem = directory            | sgrw_34_vet            | mortars     | missing,shape                  | 1.61  | added by mod    | sgrw_34 (missing,shape)      |
| sgrw42              | sgrw42              | def stem = directory            | type_97_150mm          | cannon      | missing,shape                  | 1.60  | same as vanilla |                              |
| sgrw42              | sgrw42              | def stem = directory            | ml_3_inch_mk_ii        | mortars     | missing                        | 0.75  | added by mod    |                              |
| sgrw42              | sgrw42              | def stem = directory            | 5_cm_granatwerfer_36   | mortars     | missing                        | 0.77  | added by mod    |                              |
| sgrw42              | sgrw42              | def stem = directory            | 4_2_inch_mortar_m_2    | mortars     | missing                        | 1.22  | added by mod    |                              |
| sgrw42              | sgrw42              | def stem = directory            | bm_37_guard            | mortars     | missing                        | 0.90  | added by mod    |                              |
| sgrw42              | sgrw42              | def stem = directory            | 4_2_inch_mk_ii         | mortars     | missing                        | 0.96  | added by mod    |                              |
| sgrw42              | sgrw42              | def stem = directory            | sgrw_42_vet            | mortars     | none                           | 0.75  | added by mod    | pm_38 (none)                 |
| sdkfz251_17         | sdkfz7_2            | best fit of users (shape/parts) | sdkfz8                 | btr         | extra,turret/gun-count         | 0.75  | same as vanilla |                              |
| sdkfz251_17         | sdkfz7_2            | best fit of users (shape/parts) | np_sdkfz8              | car         | missing,extra,turret/gun-count | 0.91  | added by mod    | np_sdkfz8 (missing)          |
| sdkfz251_17         | sdkfz7_2            | best fit of users (shape/parts) | np_sdkfz8_single       | car         | missing,extra,turret/gun-count | 0.91  | added by mod    | np_sdkfz8 (missing)          |
| staghound           | staghound           | def stem = directory            | staghound_mk3          | btr         | extra,turret/gun-count         | 0.92  | added by mod    |                              |
| staghound           | staghound           | def stem = directory            | staghound_e1           | btr         | extra,turret/gun-count         | 1.01  | added by mod    |                              |
| mk2daimler          | mk2daimler          | def stem = directory            | humber                 | btr         | extra,turret/gun-count         | 1.00  | added by mod    |                              |
| 61k                 | k61                 | model name = directory          | k61_fix                | cannon      | shape                          | 0.54  | same as vanilla |                              |
| 61k                 | k61                 | model name = directory          | bofors                 | cannon      | none                           | 1.13  | same as vanilla |                              |
| nebelwerfer42       | nebelwerfer42       | def stem = directory            | brixia45               | cannon      | shape                          | 1.80  | added by mod    | brixia45 (missing,shape)     |
| nebelwerfer42       | nebelwerfer42       | def stem = directory            | nebelwerfer41          | cannon      | shape                          | 1.49  | same as vanilla |                              |
| nebelwerfer42       | nebelwerfer42       | def stem = directory            | swg41                  | cannon      | none                           | 1.02  | same as vanilla |                              |
| lg_40               | lg_40               | def stem = directory            | raketenwerfer          | cannon      | shape                          | 0.56  | added by mod    |                              |
| 75mm_leig18         | 75mm_leig18         | def stem = directory            | 15_cm_sig33            | cannon      | shape                          | 0.70  | added by mod    |                              |
| platform            | platform            | def stem = directory            | tendor                 | train       | shape                          | 1.43  | same as vanilla |                              |
| platform            | platform            | def stem = directory            | crane_m                | train       | missing,shape                  | 0.71  | same as vanilla |                              |
| platform            | platform            | def stem = directory            | platform_can           | train       | missing                        | 1.32  | same as vanilla |                              |
| platform            | platform            | def stem = directory            | cistern                | train       | missing                        | 1.11  | same as vanilla |                              |
| platform            | platform            | def stem = directory            | crane_rail             | train       | missing                        | -     | same as vanilla |                              |
| platform            | platform            | def stem = directory            | tradevan               | train       | none                           | 1.35  | same as vanilla |                              |
| platform            | platform            | def stem = directory            | tradevan_explosive     | train       | none                           | 1.35  | same as vanilla |                              |
| platform            | platform            | def stem = directory            | tradevan_big           | train       | none                           | 0.94  | same as vanilla |                              |
| platform            | platform            | def stem = directory            | passengervan           | train       | none                           | 0.95  | same as vanilla |                              |
| isuzutx40           | isuzutx40           | def stem = directory            | isuzutx40_aa           | car         | missing,shape                  | 0.71  | same as vanilla | isuzutx40_aa (missing,shape) |
| isuzutx40           | isuzutx40           | def stem = directory            | isuzutx40_eng          | car         | missing                        | 0.76  | same as vanilla |                              |
| isuzutx40           | isuzutx40           | def stem = directory            | isuzutx40_mort         | car         | missing                        | 0.80  | same as vanilla |                              |
| m26                 | m26_pershing        | best fit of users (shape/parts) | m26e4                  | tank_heavy  | shape                          | 0.71  | same as vanilla |                              |
| m37                 | m37                 | def stem = directory            | m43                    | cannon      | shape                          | 1.37  | added by mod    |                              |
| m37                 | m37                 | def stem = directory            | m42                    | cannon      | none                           | 1.01  | added by mod    |                              |
| m37                 | m37                 | def stem = directory            | m42_guard              | cannon      | none                           | 1.01  | added by mod    |                              |
| flak38              | flak38              | def stem = directory            | type2_20mm_stand       | cannon      | extra                          | 0.79  | same as vanilla |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | sdkfz7                 | btr         | extra                          | 0.80  | same as vanilla |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | np_sdkfz250_1          | btr         | missing,extra                  | 1.17  | added by mod    | np_sdkfz250_1 (none)         |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | sdkfz251_1_stuka       | btr         | missing                        | 1.22  | same as vanilla |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | sdkfz250_11            | btr         | missing                        | 1.15  | same as vanilla |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | np_sdkfz251_1          | btr         | none                           | -     | added by mod    |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | np_sdkfz251_1_late     | btr         | none                           | -     | added by mod    |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | np_sdkfz251_16         | btr         | none                           | -     | added by mod    |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | np_sdkfz251_4          | btr         | none                           | -     | added by mod    |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | sdkfz251_1             | btr         | none                           | -     | same as vanilla |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | sdkfz251_1_late        | btr         | none                           | -     | added by mod    |                              |
| sdkfz251            | sdkfz250_1          | best fit of users (shape/parts) | sdkfz251_1_late_single | btr         | none                           | -     | added by mod    |                              |
| truck6              | gmc_cckw            | best fit of users (shape/parts) | gazaaa4m               | car         | missing,extra                  | 1.10  | added by mod    |                              |
| truck6              | gmc_cckw            | best fit of users (shape/parts) | gmc_eng                | car         | missing                        | 0.91  | same as vanilla |                              |
| truck6              | gmc_cckw            | best fit of users (shape/parts) | gmc                    | car         | missing                        | 0.93  | same as vanilla |                              |
| truck6              | gmc_cckw            | best fit of users (shape/parts) | gmc_art                | car         | missing                        | 0.93  | same as vanilla |                              |
| truck6              | gmc_cckw            | best fit of users (shape/parts) | gmc_inf                | car         | missing                        | 0.93  | same as vanilla |                              |
| np_bm31             | np_bm31             | def stem = directory            | bm8-48                 | car         | missing,extra                  | 0.94  | added by mod    |                              |
| flak38_wheeled      | flak38_wheeled      | def stem = directory            | type2_20mm             | cannon      | extra                          | 1.06  | same as vanilla |                              |
| welberwind          | welberwind          | def stem = directory            | ostwind                | tank_medium | extra                          | 1.05  | same as vanilla |                              |
| welberwind          | welberwind          | def stem = directory            | ostwind_ger2           | tank_medium | extra                          | 1.05  | same as vanilla |                              |
| zis3                | zis3                | def stem = directory            | bs3                    | cannon      | missing,extra                  | 0.97  | same as vanilla |                              |
| zis3                | zis3                | def stem = directory            | bs3_guard              | cannon      | missing,extra                  | 0.97  | added by mod    |                              |
| grant_m3            | grant_m3            | def stem = directory            | m3grant                | tank_medium | turret/gun-count               | 0.99  | added by mod    |                              |
| ho-ni1              | ho-ni1              | def stem = directory            | ho-ni_3                | tank_light  | extra                          | 1.00  | same as vanilla |                              |
| 30_browning_m1919a4 | 30_browning_m1919a4 | def stem = directory            | browning_30cal         | mg_tripods  | missing,no-part-mask           | -     | added by mod    |                              |
| 50_browning_m2hb    | 50_browning_m2hb    | def stem = directory            | browning_m2hb          | mg_tripods  | missing,no-part-mask           | -     | added by mod    |                              |
| mg42_lafette        | mg42_lafette        | def stem = directory            | besa_stan              | mg_tripods  | missing,no-part-mask           | -     | added by mod    |                              |
| mg42_lafette        | mg42_lafette        | def stem = directory            | zb53_stan              | mg_tripods  | missing,no-part-mask           | -     | added by mod    |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | 303_bren_tripod        | mg_tripods  | missing,no-part-mask           | -     | added by mod    |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | browning_stan_fix      | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | degtyarev_stan         | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | degtyarev_stan_fix     | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | mg34_stan              | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | mg34_tower             | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | mg42_stan              | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | mg42_stan_fix          | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | type1hmg_stan          | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | type1hmg_stan_fix      | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| mgun_stan           | browning_stan       | best fit of users (shape/parts) | vickers_stan_fix       | cannon      | missing,no-part-mask           | -     | same as vanilla |                              |
| vickers_mgun        | vickers_mgun        | def stem = directory            | 303_vickers_mki        | mg_tripods  | missing,no-part-mask           | -     | added by mod    |                              |
| vickers_mgun        | vickers_mgun        | def stem = directory            | 303_vickers_mkiv       | mg_tripods  | missing,no-part-mask           | -     | added by mod    |                              |
| 203b4               | 203b4               | def stem = directory            | 280br5                 | cannon      | none                           | 0.73  | added by mod    |                              |
| m4a2                | m4a2                | def stem = directory            | m4a4_firefly           | tank_medium | none                           | 0.76  | same as vanilla |                              |
| m4a2                | m4a2                | def stem = directory            | m4a4_firefly_elite_gun | tank_medium | none                           | 0.76  | added by mod    |                              |
| m4a2                | m4a2                | def stem = directory            | m4a4_firefly_vet       | tank_medium | none                           | 0.76  | added by mod    |                              |
| m4a2                | m4a2                | def stem = directory            | m4a4_firefly_tulip     | tank_medium | none                           | 0.76  | added by mod    |                              |
| m4a2                | m4a2                | def stem = directory            | m4a3_105               | tank_medium | none                           | 1.12  | same as vanilla |                              |
| m4a2                | m4a2                | def stem = directory            | m4a3_zippo             | tank_medium | none                           | 1.12  | same as vanilla |                              |
| m4a2                | m4a2                | def stem = directory            | m4a3_75                | tank_medium | none                           | 1.04  | same as vanilla |                              |
| m4a2                | m4a2                | def stem = directory            | m4a4                   | tank_medium | none                           | 0.96  | same as vanilla |                              |
| m4a2                | m4a2                | def stem = directory            | m4a4_tulip             | tank_medium | none                           | 0.96  | same as vanilla |                              |
| mk4                 | mk4                 | def stem = directory            | black_prince           | tank_heavy  | none                           | 0.78  | same as vanilla |                              |
| mk4                 | mk4                 | def stem = directory            | churchill_kangaroo     | tank_heavy  | none                           | 0.87  | added by mod    |                              |
| mk4                 | mk4                 | def stem = directory            | churchill_mk_ix        | tank_heavy  | none                           | 0.87  | added by mod    |                              |
| mk4                 | mk4                 | def stem = directory            | churchill_mk_v_cs      | tank_heavy  | none                           | 0.87  | added by mod    |                              |
| mk4                 | mk4                 | def stem = directory            | churchill_avre         | tank_heavy  | none                           | 0.87  | same as vanilla |                              |
| mk4                 | mk4                 | def stem = directory            | churchill_crocodile    | tank_heavy  | none                           | 0.87  | same as vanilla |                              |
| mk4                 | mk4                 | def stem = directory            | churchill_mk_vii       | tank_heavy  | none                           | 0.87  | same as vanilla |                              |
| np_ml20             | np_ml20             | def stem = directory            | bl45                   | cannon      | none                           | 0.78  | added by mod    |                              |
| pz4g                | pz4g                | def stem = directory            | pz3f_ger2              | tank_medium | none                           | 1.28  | same as vanilla | pz3f (none)                  |
| pz4g                | pz4g                | def stem = directory            | pz4h                   | tank_medium | none                           | 1.20  | same as vanilla |                              |
| pz4g                | pz4g                | def stem = directory            | pz4h_ger2              | tank_medium | none                           | 1.20  | same as vanilla |                              |
| pz4g                | pz4g                | def stem = directory            | pz4h_vet               | tank_medium | none                           | 1.20  | added by mod    |                              |
| pz4g                | pz4g                | def stem = directory            | pz4j                   | tank_medium | none                           | 1.20  | added by mod    |                              |
| pz4g                | pz4g                | def stem = directory            | pz4j_vet               | tank_medium | none                           | 1.20  | added by mod    |                              |
| su85                | su85                | def stem = directory            | su100_guard            | tank_medium | none                           | 0.79  | added by mod    | su100 (none)                 |
| m114                | m114                | def stem = directory            | m2a1l                  | cannon      | none                           | 1.25  | same as vanilla |                              |
| m114                | m114                | def stem = directory            | m2a1l_vet              | cannon      | none                           | 1.25  | added by mod    |                              |
| pak40               | pak40               | def stem = directory            | pak43                  | cannon      | none                           | 1.24  | same as vanilla |                              |
| pak40               | pak40               | def stem = directory            | pak43_vet              | cannon      | none                           | 1.24  | added by mod    |                              |
| pak40               | pak40               | def stem = directory            | pak38                  | cannon      | none                           | 1.16  | same as vanilla |                              |
| pak40               | pak40               | def stem = directory            | pak38_ger2             | cannon      | none                           | 1.16  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | blitz3_6eng            | car         | missing                        | 0.81  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | blitz3_6eng_ger2       | car         | missing                        | 0.81  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | zis5                   | car         | missing                        | 0.88  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | zis5art                | car         | missing                        | 0.88  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | zis5inf                | car         | missing                        | 0.88  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | blitz3_6               | car         | missing                        | 0.88  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | blitz3_6_ger2          | car         | missing                        | 0.88  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | blitz3_6art            | car         | missing                        | 0.88  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | blitz3_6art_ger2       | car         | missing                        | 0.88  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | blitz3_6inf            | car         | missing                        | 0.88  | same as vanilla |                              |
| truck4              | zis5eng             | best fit of users (shape/parts) | blitz3_6m              | car         | missing                        | 0.90  | same as vanilla |                              |
| bedford             | bedford             | def stem = directory            | bedford_eng            | car         | missing                        | 0.81  | same as vanilla |                              |
| maxson              | maxson              | def stem = directory            | maxson_fix             | cannon      | none                           | 1.23  | same as vanilla |                              |
| is2                 | is2                 | def stem = directory            | is122_guard            | tank_heavy  | none                           | 0.82  | added by mod    | is122 (none)                 |
| sfh18               | sfh18               | def stem = directory            | type96_150mm           | cannon      | none                           | 0.82  | same as vanilla |                              |
| sfh18               | sfh18               | def stem = directory            | lefh18                 | cannon      | none                           | 1.07  | same as vanilla |                              |
| sfh18               | sfh18               | def stem = directory            | lefh18_ger2            | cannon      | none                           | 1.07  | same as vanilla |                              |
| hummel              | hummel              | def stem = directory            | marder_3h              | tank_light  | missing                        | 0.82  | same as vanilla |                              |
| hummel              | hummel              | def stem = directory            | wespe                  | tank_light  | missing                        | 1.04  | same as vanilla |                              |
| hummel              | hummel              | def stem = directory            | wespe_ger2             | tank_light  | missing                        | 1.04  | same as vanilla |                              |
| hummel              | hummel              | def stem = directory            | sdkfz138_1             | tank_medium | missing                        | 1.02  | same as vanilla |                              |
| centurion           | centurion           | def stem = directory            | cometa34               | tank_medium | none                           | 1.20  | same as vanilla |                              |
| centurion           | centurion           | def stem = directory            | cometa34_elite_gun     | tank_medium | none                           | 1.20  | added by mod    |                              |
| pz2l                | pz2l                | def stem = directory            | pzkpfw38t_aufk         | tank_light  | none                           | 0.83  | added by mod    |                              |
| m4a2_76w            | m4a2_76w            | def stem = directory            | m4a3e2_jumbo_76        | tank_medium | none                           | 0.83  | same as vanilla |                              |
| m4a2_76w            | m4a2_76w            | def stem = directory            | m4a3e2_jumbo_76_vet    | tank_medium | none                           | 0.83  | added by mod    |                              |
| m4a2_76w            | m4a2_76w            | def stem = directory            | m4a3e8_fury            | tank_medium | none                           | 0.88  | added by mod    |                              |
| m4a2_76w            | m4a2_76w            | def stem = directory            | m4a3e8                 | tank_medium | none                           | 0.91  | same as vanilla |                              |
| d1                  | d1                  | def stem = directory            | m30_1938               | cannon      | none                           | 1.20  | same as vanilla |                              |
| pz3                 | pz3                 | def stem = directory            | pz3f                   | tank_medium | none                           | 1.19  | changed by mod  | pz3f (none)                  |
| pz3                 | pz3                 | def stem = directory            | pz3_m_ss               | tank_medium | none                           | 1.18  | added by mod    | pz3_m (none)                 |
| pz3                 | pz3                 | def stem = directory            | pz3_l                  | tank_medium | none                           | 0.99  | added by mod    |                              |
| pz6bh               | pz6bh               | def stem = directory            | pz6bh_ace              | tank_heavy  | none                           | 0.84  | added by mod    |                              |
| pz6bh               | pz6bh               | def stem = directory            | pz6bh_vet              | tank_heavy  | none                           | 0.84  | added by mod    |                              |
| pz6bh               | pz6bh               | def stem = directory            | sdkfz182b              | tank_heavy  | none                           | 0.84  | added by mod    | pz6b (none)                  |
| longtom_155mm       | longtom_155mm       | def stem = directory            | m115                   | cannon      | none                           | 0.85  | added by mod    |                              |
| longtom_155mm       | longtom_155mm       | def stem = directory            | m115_vet               | cannon      | none                           | 0.85  | added by mod    |                              |
| t34_2               | t34_2               | def stem = directory            | ot34_2                 | tank_medium | none                           | 1.12  | added by mod    |                              |
| t34_2               | t34_2               | def stem = directory            | t34_0                  | tank_medium | none                           | 1.12  | same as vanilla |                              |
| t34_2               | t34_2               | def stem = directory            | t34_2_ger              | tank_medium | none                           | 1.12  | added by mod    |                              |
| t34_2               | t34_2               | def stem = directory            | t34_1                  | tank_medium | none                           | 1.02  | same as vanilla |                              |
| kubel               | kubel               | def stem = directory            | kubel_mgun             | car         | missing                        | 0.90  | same as vanilla |                              |
| kubel               | kubel               | def stem = directory            | kubel_mgun_34          | car         | missing                        | 0.90  | added by mod    |                              |
| kubel               | kubel               | def stem = directory            | kfz15                  | car         | missing                        | 0.90  | same as vanilla |                              |
| kubel               | kubel               | def stem = directory            | kfz15_gun              | car         | missing                        | 0.90  | same as vanilla |                              |
| m7                  | m7                  | def stem = directory            | m12gmc                 | tank_medium | missing                        | 0.90  | same as vanilla |                              |
| m7                  | m7                  | def stem = directory            | m12gmc_vet             | tank_medium | missing                        | 0.90  | added by mod    |                              |
| bt7a                | bt7a                | def stem = directory            | bt7_35                 | tank_light  | none                           | 0.91  | added by mod    |                              |
| bt7a                | bt7a                | def stem = directory            | bt7_35k                | tank_light  | none                           | 0.91  | added by mod    |                              |
| bt7a                | bt7a                | def stem = directory            | bt7_37_0               | tank_light  | none                           | 0.91  | added by mod    |                              |
| bt7a                | bt7a                | def stem = directory            | bt7_37_1               | tank_light  | none                           | 0.91  | added by mod    |                              |
| universal_carrier   | universal_carrier   | def stem = directory            | gun_carrier_3_inch     | btr         | missing                        | 1.09  | added by mod    |                              |
| universal_carrier   | universal_carrier   | def stem = directory            | wasp                   | btr         | missing                        | 1.09  | added by mod    |                              |
| ho-ri               | ho-ri               | def stem = directory            | ho-ri_1                | tank_heavy  | missing                        | 1.09  | same as vanilla |                              |
| crusaderi           | crusaderi           | def stem = directory            | crusaderics            | tank_medium | none                           | 0.92  | added by mod    |                              |
| sdkfz234            | sdkfz234            | def stem = directory            | sdkfz234_1             | btr         | none                           | 0.92  | same as vanilla |                              |
| sdkfz234            | sdkfz234            | def stem = directory            | sdkfz234_3             | btr         | none                           | 0.92  | same as vanilla |                              |
| sdkfz234            | sdkfz234            | def stem = directory            | sdkfz234_4             | btr         | none                           | 0.92  | same as vanilla |                              |
| achilles            | achilles            | def stem = directory            | m10wolverine           | tank_medium | none                           | 1.06  | same as vanilla |                              |
| achilles            | achilles            | def stem = directory            | m10wolverine_42        | tank_medium | none                           | 1.06  | added by mod    |                              |
| achilles            | achilles            | def stem = directory            | m10wolverine_eng       | tank_medium | none                           | 1.06  | added by mod    |                              |
| kv1                 | kv1                 | def stem = directory            | kv1s_guard             | tank_heavy  | none                           | 1.06  | added by mod    |                              |
| kv1                 | kv1                 | def stem = directory            | pzkpfw756              | tank_heavy  | none                           | 0.96  | added by mod    |                              |
| willysmb            | willysmb            | def stem = directory            | np_willys50            | car         | missing                        | 0.95  | added by mod    |                              |
| willysmb            | willysmb            | def stem = directory            | np_willysat            | car         | missing                        | 0.95  | added by mod    |                              |
| willysmb            | willysmb            | def stem = directory            | willysat               | car         | missing                        | 0.96  | same as vanilla |                              |
| isu152              | isu152              | def stem = directory            | isu122                 | tank_heavy  | missing                        | 0.95  | same as vanilla |                              |
| isu152              | isu152              | def stem = directory            | isu122_guard           | tank_heavy  | missing                        | 0.95  | added by mod    |                              |
| mk8                 | cromwell_mk_iv      | best fit of users (shape/parts) | cromwell_mk_vi         | tank_medium | none                           | 1.03  | same as vanilla |                              |
| mk8                 | cromwell_mk_iv      | best fit of users (shape/parts) | cromwell_mk_viii       | tank_medium | none                           | 1.03  | added by mod    |                              |
| searchlight         | searchlight         | def stem = directory            | searchlight2           | cannon      | none                           | 1.03  | same as vanilla |                              |
| gaz67               | gaz67               | def stem = directory            | gaz67b                 | car         | missing                        | 1.03  | same as vanilla |                              |
| t34_3               | t34_3               | def stem = directory            | t34_3_43               | tank_medium | none                           | 1.02  | added by mod    |                              |
| t34_3               | t34_3               | def stem = directory            | t34_3_elite            | tank_medium | none                           | 0.98  | added by mod    |                              |
| pz5g                | pz5g                | def stem = directory            | pz5d                   | tank_medium | none                           | 1.02  | added by mod    |                              |
| crusaderaa2         | crusaderaa2         | def stem = directory            | crusaderaa1            | tank_medium | none                           | 0.99  | same as vanilla |                              |
| stug4g              | stug4g              | def stem = directory            | stug3g                 | tank_medium | missing                        | 1.01  | same as vanilla |                              |
| stug4g              | stug4g              | def stem = directory            | stug3g_ace             | tank_medium | missing                        | 1.01  | added by mod    |                              |
| stug4g              | stug4g              | def stem = directory            | stug3g_vet             | tank_medium | missing                        | 1.01  | added by mod    |                              |
| stug4g              | stug4g              | def stem = directory            | stuh42                 | tank_medium | missing                        | 0.99  | same as vanilla |                              |
| stug4g              | stug4g              | def stem = directory            | stuh42_vet             | tank_medium | missing                        | 0.99  | added by mod    |                              |
| sdkfz222            | sdkfz222            | def stem = directory            | sdkfz223               | btr         | none                           | 1.00  | same as vanilla |                              |
| stug3f              | stug3f              | def stem = directory            | stug3f_8               | tank_medium | missing                        | 1.00  | added by mod    |                              |
| t60                 | t60                 | def stem = directory            | bm_8_24                | tank_light  | none                           | 1.00  | same as vanilla |                              |
| m2halftrack         | m2halftrack         | def stem = directory            | m4halftrack            | btr         | none                           | -     | added by mod    |                              |
| m3                  | m3                  | def stem = directory            | m3_eng                 | btr         | none                           | -     | same as vanilla |                              |
| m3                  | m3                  | def stem = directory            | m3_eng_single          | btr         | none                           | -     | added by mod    |                              |
| m3                  | m3                  | def stem = directory            | m3_usa                 | btr         | none                           | -     | same as vanilla |                              |

## 3. WRONG

The directory is the unit's own (or shared with the same model) but the scheme does not fit. Worst first;
misfits before gaps-only. missing = parts without a sprite (RobZ-only parts left out), extra = sprites for parts
the unit does not have, dead = sprites whose alpha value is not in the picture.

| unit                   | kind        | directory              | severity  | signs                                      | missing                                       | extra                                               | dead                   | shape | vanilla as is |
|------------------------|-------------|------------------------|-----------|--------------------------------------------|-----------------------------------------------|-----------------------------------------------------|------------------------|-------|---------------|
| dshk_stan              | cannon      | dshk_stan              | misfit    | missing,extra,turret/gun-count,shape       | shield                                        | gun turret                                          |                        | 1.85  | yes           |
| sg43_goryunov          | mg_tripods  | sg43_goryunov          | misfit    | missing,extra,dead-sprite,turret/gun-count | turret                                        | gun wheelleft wheelright                            | shield                 | 1.37  | no            |
| as423                  | car         | as423                  | misfit    | missing,extra,dead-sprite,turret/gun-count | bodyback cabin fuel                           | gun turret                                          | wheelright2 wheelleft2 | 0.90  | no            |
| 2cm_flak38             | cannon      | 2cm_flak38             | misfit    | missing,extra,shape                        | wheelright wheelleft                          | shield_left shield_right                            |                        | 0.54  | no            |
| flak38                 | cannon      | flak38                 | misfit    | extra,shape                                |                                               | shield_left shield_right                            |                        | 1.78  | yes           |
| dshk_zenit             | cannon      | dshk_zenit             | misfit    | dead-sprite,shape                          |                                               |                                                     | wheelright wheelleft   | 1.63  | no            |
| 2cm_flakvierling38_fix | cannon      | 2cm_flakvierling38_fix | misfit    | extra,shape                                |                                               | shield_left shield_right                            |                        | 1.45  | no            |
| ss-d                   | tank_light  | ss-d                   | misfit    | missing,extra,dead-sprite                  | turret gun                                    | flamer                                              | trackright             | 0.80  | no            |
| sdkfz7_2               | btr         | sdkfz251_17            | misfit    | extra,turret/gun-count                     |                                               | turret                                              |                        | 0.81  | no            |
| np_sdkfz250_9          | btr         | np_sdkfz250_9          | misfit    | missing,extra,turret/gun-count             | wheelright wheelleft                          | gun turret wheelleft1 wheelright1                   |                        | 1.07  | no            |
| maxim                  | cannon      | maxim                  | misfit    | missing,extra,turret/gun-count             | shield                                        | gun                                                 |                        | 0.94  | no            |
| np_sdkfz250_10         | btr         | np_sdkfz250_10         | misfit    | extra,turret/gun-count                     |                                               | turret                                              |                        | 0.95  | no            |
| np_sdkfz8_flak         | btr         | np_sdkfz8_flak         | misfit    | missing,extra,turret/gun-count             | cabin                                         | gun shield_left shield_right turret                 |                        | 1.03  | no            |
| panhard_rom            | btr         | panhard_rom            | misfit    | missing,extra,track-vs-wheel               | wheelright1 wheelleft1 wheelright2 wheelleft2 | trackleft trackright                                |                        | 1.02  | no            |
| staghound              | btr         | staghound              | misfit    | extra,turret/gun-count                     |                                               | gun                                                 |                        | 0.98  | no            |
| ab41                   | btr         | ab41                   | misfit    | extra,turret/gun-count                     |                                               | gun                                                 |                        | 1.02  | no            |
| sdkfz222               | btr         | sdkfz222               | misfit    | extra,turret/gun-count                     |                                               | turret                                              |                        | 1.00  | no            |
| np_m15a1               | btr         | np_m15a1               | misfit    | extra,turret/gun-count                     |                                               | gun turret                                          |                        | -     | no            |
| np_t15                 | btr         | np_t15                 | misfit    | missing,extra,turret/gun-count             | wheelright1 wheelleft1                        | gun turret wheelleft wheelright                     |                        | -     | no            |
| np_t48                 | btr         | np_t48                 | misfit    | missing,extra,turret/gun-count             | wheelright1 wheelleft1                        | gun turret wheelleft wheelright                     |                        | -     | no            |
| 155mm_mle1917          | cannon      | 155mm_mle1917          | misfit    | shape                                      |                                               |                                                     |                        | 0.43  | no            |
| 17cm_kanone            | cannon      | morser18               | misfit    | missing,shape                              | turret wheelright2 wheelleft2                 |                                                     |                        | 0.45  | no            |
| morser18               | cannon      | morser18               | misfit    | missing,shape                              | turret wheelright2 wheelleft2                 |                                                     |                        | 0.45  | no            |
| hamilcar               | airborne    | hamilcar               | misfit    | missing,shape                              | engine                                        |                                                     |                        | 2.11  | yes           |
| k61                    | cannon      | 61k                    | misfit    | shape                                      |                                               |                                                     |                        | 0.54  | no            |
| np_52k                 | cannon      | np_52k                 | misfit    | missing,shape                              | shield                                        |                                                     |                        | 0.54  | no            |
| np_52k_43              | cannon      | np_52k_43              | misfit    | missing,shape                              | shield                                        |                                                     |                        | 0.54  | no            |
| np_52k_43_guard        | cannon      | np_52k_43              | misfit    | missing,shape                              | shield                                        |                                                     |                        | 0.54  | no            |
| vickers                | cannon      | vickers                | misfit    | shape                                      |                                               |                                                     |                        | 1.81  | no            |
| ju-52                  | airborne    | ju-52                  | misfit    | missing,shape                              | engine cabin                                  |                                                     |                        | 1.79  | yes           |
| il-2                   | airborne    | il-2                   | misfit    | missing,shape                              | engine                                        |                                                     |                        | 1.64  | yes           |
| ju-87                  | airborne    | ju-87                  | misfit    | missing,shape                              | engine                                        |                                                     |                        | 1.60  | yes           |
| sgrw_34                | mortars     | sgrw_34                | misfit    | missing,shape                              | wheelright wheelleft                          |                                                     |                        | 1.57  | no            |
| flak18                 | cannon      | flak18                 | misfit    | shape                                      |                                               |                                                     |                        | 1.56  | no            |
| flak37                 | cannon      | flak18                 | misfit    | shape                                      |                                               |                                                     |                        | 1.56  | yes           |
| flak37_ger2            | cannon      | flak18                 | misfit    | shape                                      |                                               |                                                     |                        | 1.56  | yes           |
| m114                   | cannon      | m114                   | misfit    | shape                                      |                                               |                                                     |                        | 1.54  | no            |
| m114_vet               | cannon      | m114                   | misfit    | shape                                      |                                               |                                                     |                        | 1.54  | no            |
| type41_mountaingun     | cannon      | type41_mountaingun     | misfit    | shape                                      |                                               |                                                     |                        | 0.65  | no            |
| m36b1                  | tank_medium | m36b1                  | misfit    | shape                                      |                                               |                                                     |                        | 0.66  | no            |
| 37mm_flak_36           | cannon      | 37mm_flak_36           | misfit    | missing,shape                              | wheelright wheelleft                          |                                                     |                        | 0.69  | no            |
| p-51mustang            | airborne    | p-51mustang            | misfit    | missing,shape                              | engine                                        |                                                     |                        | 1.44  | yes           |
| steam_locomotive       | train       | steam_locomotive       | misfit    | missing,shape                              | engine                                        |                                                     |                        | 0.70  | yes           |
| np_sdkfz251_17         | btr         | np_sdkfz251_17         | misfit    | shape                                      |                                               |                                                     |                        | 1.43  | no            |
| bf109g                 | airborne    | bf109g                 | misfit    | missing,shape                              | engine                                        |                                                     |                        | 1.39  | yes           |
| cannone9053            | cannon      | cannone9053            | misfit    | shape                                      |                                               |                                                     |                        | 0.73  | no            |
| obice210               | cannon      | obice210               | misfit    | extra                                      |                                               | wheelleft3 wheelright3                              |                        | 1.36  | no            |
| karlthor               | cannon      | karlthor               | misfit    | dead-sprite                                |                                               |                                                     | turret                 | 0.75  | no            |
| 2cm_flakvierling38     | cannon      | 2cm_flakvierling38     | misfit    | missing,extra                              | wheelright wheelleft                          | shield_left shield_right                            |                        | 0.79  | no            |
| sdkfz303               | tank_light  | sdkfz303               | misfit    | missing,dead-sprite                        | turret gun                                    |                                                     | body                   | 0.86  | no            |
| welberwind             | tank_medium | welberwind             | misfit    | extra                                      |                                               | shield1 shield2 shield3 shield4                     |                        | 1.16  | no            |
| jagdpanzer_iv          | tank_medium | jagdpanzer_iv          | misfit    | dead-sprite                                |                                               |                                                     | turret                 | 0.88  | no            |
| jagdpanzer_iv_l48      | tank_medium | jagdpanzer_iv_l48      | misfit    | dead-sprite                                |                                               |                                                     | turret                 | 0.88  | no            |
| jagdpanzer_iv_vet      | tank_medium | jagdpanzer_iv          | misfit    | dead-sprite                                |                                               |                                                     | turret                 | 0.88  | no            |
| 2cm_flak38_fix         | cannon      | 2cm_flak38_fix         | misfit    | extra                                      |                                               | shield_left shield_right                            |                        | 0.89  | no            |
| pz1                    | tank_light  | pz1                    | misfit    | extra                                      |                                               | shield_left shield_right                            |                        | 0.91  | no            |
| pz1_ger2               | tank_light  | pz1                    | misfit    | extra                                      |                                               | shield_left shield_right                            |                        | 0.91  | no            |
| m1_57mm                | cannon      | qf6                    | misfit    | dead-sprite                                |                                               |                                                     | wheelright wheelleft   | 0.91  | no            |
| qf6                    | cannon      | qf6                    | misfit    | dead-sprite                                |                                               |                                                     | wheelright wheelleft   | 0.91  | no            |
| qf6_42                 | cannon      | qf6                    | misfit    | dead-sprite                                |                                               |                                                     | wheelright wheelleft   | 0.91  | no            |
| qf6_43                 | cannon      | qf6                    | misfit    | dead-sprite                                |                                               |                                                     | wheelright wheelleft   | 0.91  | no            |
| stug3e                 | tank_medium | stug3e                 | misfit    | missing,scheme-size                        | turret                                        |                                                     |                        | 1.09  | no            |
| flak41                 | cannon      | flak41                 | misfit    | extra                                      |                                               | shield_front                                        |                        | 1.07  | yes           |
| np_sdkfz234_3          | btr         | np_sdkfz234_3          | misfit    | dead-sprite                                |                                               |                                                     | turret                 | 0.94  | no            |
| type4_200mm            | cannon      | type4_200mm            | misfit    | missing,dead-sprite                        | body turret                                   |                                                     | wheelright wheelleft   | 0.96  | no            |
| sturmtiger             | tank_heavy  | sturmtiger             | misfit    | dead-sprite                                |                                               |                                                     | turret                 | 1.04  | no            |
| qf2                    | cannon      | qf2                    | misfit    | dead-sprite                                |                                               |                                                     | wheelright wheelleft   | 0.96  | no            |
| tacam_t60              | tank_light  | tacam_t60              | misfit    | missing,dead-sprite                        | turret                                        |                                                     | trackleft gun          | 1.02  | no            |
| flak38_wheeled         | cannon      | flak38_wheeled         | misfit    | extra                                      |                                               | shield_left shield_right                            |                        | 1.01  | no            |
| flak38_wheeled_ger2    | cannon      | flak38_wheeled         | misfit    | extra                                      |                                               | shield_left shield_right                            |                        | 1.01  | yes           |
| np_m5cannon            | cannon      | np_m5cannon            | misfit    | extra                                      |                                               | shield_left shield_left1 shield_right shield_right1 |                        | 1.00  | no            |
| np_m5cannon_43         | cannon      | np_m5cannon            | misfit    | extra                                      |                                               | shield_left shield_left1 shield_right shield_right1 |                        | 1.00  | no            |
| 20mm_u_boat            | cannon      | 20mm_u_boat            | misfit    | missing,no-part-mask                       | body turret gun                               |                                                     |                        | -     | yes           |
| 30_browning_m1919a4    | mg_tripods  | 30_browning_m1919a4    | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | no            |
| 50_browning_m2hb       | mg_tripods  | 50_browning_m2hb       | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | no            |
| 88mm_u_boat            | cannon      | 88mm_u_boat            | misfit    | missing,no-part-mask                       | body turret gun                               |                                                     |                        | -     | yes           |
| armor_barge            | marine      | armor_barge            | misfit    | missing,extra                              | cabin                                         | body_front body_rear                                |                        | -     | yes           |
| browning_stan          | cannon      | mgun_stan              | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | no            |
| lcvp                   | marine      | lcvp                   | misfit    | extra                                      |                                               | body                                                |                        | -     | no            |
| mg1_ju52               | cannon      | mg1_ju52               | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | yes           |
| mg2_ju52               | cannon      | mg2_ju52               | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | yes           |
| mg34_lafette           | mg_tripods  | mg34_lafette           | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | no            |
| mg42_lafette           | mg_tripods  | mg42_lafette           | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | no            |
| mk10                   | cannon      | mk10                   | misfit    | missing,no-part-mask                       | body turret gun                               |                                                     |                        | -     | yes           |
| np_t19                 | btr         | np_t19                 | misfit    | missing,extra                              | wheelright1 wheelleft1                        | wheelleft wheelright                                |                        | -     | no            |
| solothurn_hun          | cannon      | solothurn_hun          | misfit    | missing,no-part-mask                       | body turret gun wheelright wheelleft          |                                                     |                        | -     | no            |
| type92_stan            | mg_tripods  | type92_stan            | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | no            |
| vickers_mgun           | cannon      | vickers_mgun           | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | no            |
| vickers_stan           | cannon      | mgun_stan              | misfit    | missing,no-part-mask                       | shield body                                   |                                                     |                        | -     | no            |
| l335                   | tank_light  | l335                   | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.77  | no            |
| l35lf                  | tank_light  | l35lf                  | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.77  | no            |
| isuzutx40              | car         | isuzutx40              | gaps-only | missing                                    | fuel wheelright3 wheelleft3 shield            |                                                     |                        | 0.78  | no            |
| isuzutx40_inf          | car         | isuzutx40              | gaps-only | missing                                    | fuel wheelright3 wheelleft3 shield            |                                                     |                        | 0.78  | no            |
| isuzutx40art           | car         | isuzutx40              | gaps-only | missing                                    | fuel wheelright3 wheelleft3 shield            |                                                     |                        | 0.78  | no            |
| l335c                  | tank_light  | l335c                  | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.80  | no            |
| bedford                | car         | bedford                | gaps-only | missing                                    | fuel                                          |                                                     |                        | 0.80  | no            |
| bedford_art            | car         | bedford                | gaps-only | missing                                    | fuel                                          |                                                     |                        | 0.80  | no            |
| bedford_inf            | car         | bedford                | gaps-only | missing                                    | fuel                                          |                                                     |                        | 0.80  | no            |
| nashorn                | tank_medium | nashorn                | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.81  | no            |
| nashorn_ger2           | tank_medium | nashorn                | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.81  | no            |
| platform               | train       | platform               | gaps-only | missing                                    | wheelright1 wheelleft1 wheelright2 wheelleft2 |                                                     |                        | 1.22  | yes           |
| zrinyi1                | tank_medium | zrinyi1                | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.84  | no            |
| m20                    | btr         | m20                    | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 0.84  | no            |
| horch                  | car         | horch                  | gaps-only | missing                                    | bodyback cabin fuel                           |                                                     |                        | 0.85  | yes           |
| 60mm_brandt_usa        | mortars     | 60mm_brandt_usa        | gaps-only | missing                                    | wheelright wheelleft                          |                                                     |                        | 1.18  | no            |
| csaba40m               | btr         | csaba40m               | gaps-only | missing                                    | gun                                           |                                                     |                        | 0.85  | no            |
| pz3m                   | tank_medium | pz3m                   | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 0.85  | yes           |
| pz3m_ger2              | tank_medium | pz3m                   | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 0.85  | yes           |
| mk2daimler             | btr         | mk2daimler             | gaps-only | missing                                    | wheelright3 wheelleft3                        |                                                     |                        | 1.17  | no            |
| botond                 | car         | botond                 | gaps-only | missing                                    | fuel                                          |                                                     |                        | 0.86  | no            |
| pz1b                   | tank_light  | pz1b                   | gaps-only | missing                                    | gun                                           |                                                     |                        | 0.87  | no            |
| pz1b_ger2              | tank_light  | pz1b                   | gaps-only | missing                                    | gun                                           |                                                     |                        | 0.87  | no            |
| stug4g                 | tank_medium | stug4g                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.15  | no            |
| ho-ri                  | tank_heavy  | ho-ri                  | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.87  | no            |
| ho-ro                  | tank_light  | ho-ro                  | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.88  | no            |
| bm37                   | cannon      | sgrw42                 | gaps-only | missing                                    | wheelright wheelleft                          |                                                     |                        | 1.12  | yes           |
| m1mortar               | cannon      | sgrw42                 | gaps-only | missing                                    | wheelright wheelleft                          |                                                     |                        | 1.12  | yes           |
| ml3                    | cannon      | sgrw42                 | gaps-only | missing                                    | wheelright wheelleft                          |                                                     |                        | 1.12  | yes           |
| sgrw42                 | cannon      | sgrw42                 | gaps-only | missing                                    | wheelright wheelleft                          |                                                     |                        | 1.12  | yes           |
| sgrw42_ger2            | cannon      | sgrw42                 | gaps-only | missing                                    | wheelright wheelleft                          |                                                     |                        | 1.12  | yes           |
| type94                 | cannon      | type94                 | gaps-only | missing                                    | wheelright wheelleft                          |                                                     |                        | 1.12  | yes           |
| 81mm_brandt_usa        | mortars     | 81mm_brandt_usa        | gaps-only | missing                                    | wheelright wheelleft                          |                                                     |                        | 1.12  | no            |
| brummbar_early         | tank_medium | brummbar               | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.12  | no            |
| m4a3m                  | tank_medium | m4a3m                  | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 0.90  | no            |
| m4a3m_eng              | tank_medium | m4a3m                  | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 0.90  | no            |
| m4a3m_eng_single       | tank_medium | m4a3m                  | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 0.90  | no            |
| steyr_rso              | btr         | steyr_rso              | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 0.90  | no            |
| kubel                  | car         | kubel                  | gaps-only | missing                                    | bodyback cabin fuel shield                    |                                                     |                        | 0.91  | yes           |
| hummel                 | tank_medium | hummel                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.10  | no            |
| zis5eng                | car         | truck4                 | gaps-only | missing                                    | fuel                                          |                                                     |                        | 0.91  | no            |
| t20                    | btr         | t20                    | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 1.10  | no            |
| universal_carrier      | btr         | universal_carrier      | gaps-only | missing                                    | engine turret gun                             |                                                     |                        | 1.10  | no            |
| sg_small               | cannon      | sg_small               | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 1.09  | yes           |
| dodge                  | car         | dodge                  | gaps-only | missing                                    | bodyback cabin fuel shield                    |                                                     |                        | 1.09  | yes           |
| willysmb               | car         | willysmb               | gaps-only | missing                                    | bodyback cabin fuel                           |                                                     |                        | 0.92  | no            |
| willysmb_eng           | car         | willysmb               | gaps-only | missing                                    | bodyback cabin fuel                           |                                                     |                        | 0.92  | no            |
| type97mortar           | mortars     | type97mortar           | gaps-only | missing                                    | wheelright wheelleft                          |                                                     |                        | 0.93  | no            |
| marder_3m              | tank_light  | marder_3m              | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.93  | no            |
| schwimmwagen           | car         | schwimmwagen           | gaps-only | missing                                    | bodyback cabin fuel shield                    |                                                     |                        | 1.07  | no            |
| hetzer_ger2            | tank_medium | hetzer                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.94  | no            |
| grille                 | tank_light  | grille                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.06  | no            |
| np_willysmb            | car         | willysmb               | gaps-only | missing                                    | bodyback cabin fuel                           |                                                     |                        | 0.95  | no            |
| np_willysmb_50         | car         | willysmb               | gaps-only | missing                                    | bodyback cabin fuel                           |                                                     |                        | 0.95  | no            |
| brummbar               | tank_heavy  | brummbar               | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.05  | no            |
| su152                  | tank_heavy  | su152                  | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.95  | no            |
| m7                     | tank_medium | m7                     | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.96  | no            |
| m7_eng                 | tank_medium | m7                     | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.96  | no            |
| np_bm31                | car         | np_bm31                | gaps-only | missing                                    | fuel                                          |                                                     |                        | 1.04  | no            |
| gmc_cckw               | car         | truck6                 | gaps-only | missing                                    | fuel shield_front                             |                                                     |                        | 0.96  | yes           |
| isu152                 | tank_heavy  | isu152                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.04  | no            |
| isu152_guard           | tank_heavy  | isu152                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.04  | no            |
| zrinyi2                | tank_medium | zrinyi2                | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.96  | no            |
| gaz67                  | car         | gaz67                  | gaps-only | missing                                    | bodyback cabin fuel                           |                                                     |                        | 0.97  | yes           |
| flammpz38              | tank_medium | hetzer                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.97  | no            |
| hetzer                 | tank_medium | hetzer                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.97  | no            |
| sig33b                 | tank_medium | sig33b                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.03  | no            |
| t34m                   | tank_medium | t34m                   | gaps-only | missing                                    | turret gun                                    |                                                     |                        | 1.03  | no            |
| universal              | car         | traktor                | gaps-only | missing                                    | bodyback fuel                                 |                                                     |                        | 0.98  | yes           |
| 305mm                  | cannon      | 305mm                  | gaps-only | missing                                    | body                                          |                                                     |                        | 1.02  | yes           |
| bm13                   | car         | bm13                   | gaps-only | missing                                    | fuel                                          |                                                     |                        | 0.98  | no            |
| elefant                | tank_heavy  | elefant                | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.02  | no            |
| elefant_ger2           | tank_heavy  | elefant                | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.02  | no            |
| dodgewc55              | car         | dodgewc55              | gaps-only | missing                                    | bodyback cabin fuel                           |                                                     |                        | 1.01  | no            |
| m7518                  | tank_medium | m7518                  | gaps-only | missing                                    | turret                                        |                                                     |                        | 0.99  | no            |
| stug3f                 | tank_medium | stug3f                 | gaps-only | missing                                    | turret                                        |                                                     |                        | 1.00  | no            |
| afp                    | marine      | afp                    | gaps-only | missing                                    | cabin                                         |                                                     |                        | -     | yes           |
| lci(l)                 | marine      | ship                   | gaps-only | missing                                    | cabin                                         |                                                     |                        | -     | yes           |
| m2halftrack_2          | btr         | m2halftrack            | gaps-only | missing                                    | shield                                        |                                                     |                        | -     | no            |
| np_sdkfz251_1w         | btr         | np_sdkfz251_1w         | gaps-only | missing                                    | gun                                           |                                                     |                        | -     | no            |

## 4. OWN AND FITTING

| unit               | kind        | directory        | how        | shape |
|--------------------|-------------|------------------|------------|-------|
| ba11               | btr         | ba11             | own        | 0.99  |
| ba64               | btr         | ba64             | own        | -     |
| csaba39m           | btr         | csaba39m         | own        | 0.85  |
| ha-to              | btr         | ha-to            | own        | 0.95  |
| ho-ha3mgun         | btr         | ho-ha3mgun       | own        | -     |
| lancia1zm          | btr         | lancia1zm        | own        | 1.14  |
| m16                | btr         | m16              | own        | 0.80  |
| m2halftrack        | btr         | m2halftrack      | own        | -     |
| m3                 | btr         | m3               | own        | -     |
| m3_rus             | btr         | m3               | same model | -     |
| m3_rus_single      | btr         | m3               | same model | -     |
| m3a1scout          | btr         | m3a1scout        | own        | 0.89  |
| m8grayhound        | btr         | m8grayhound      | own        | 0.84  |
| np_m5              | btr         | np_m5            | own        | -     |
| np_sdkfz231        | btr         | np_sdkfz231      | own        | 0.92  |
| np_sdkfz234_1      | btr         | np_sdkfz234_1    | own        | 0.96  |
| np_sdkfz250_7      | btr         | np_sdkfz250_7    | own        | 1.02  |
| np_sdkfz251_10     | btr         | np_sdkfz251_10   | own        | -     |
| np_sdkfz251_9      | btr         | np_sdkfz251_9    | own        | -     |
| sdkfz232           | btr         | sdkfz232         | own        | 0.76  |
| sdkfz234           | btr         | sdkfz234         | own        | 0.95  |
| sdkfz234_ger2      | btr         | sdkfz234         | own        | 0.95  |
| sdkfz250_1         | btr         | sdkfz251         | own        | 1.15  |
| sdkfz250_1_single  | btr         | sdkfz251         | same model | 1.15  |
| sdkfz4             | btr         | sdkfz4           | own        | -     |
| type93scout        | btr         | type93scout      | own        | -     |
| 155gpf             | cannon      | 155gpf           | own        | 1.08  |
| 203b4              | cannon      | 203b4            | own        | 0.75  |
| 37mm_bofors        | cannon      | 37mm_bofors      | own        | 0.98  |
| 37mm_flak_36_fix   | cannon      | 37mm_flak_36_fix | own        | 0.93  |
| 75mm_leig18        | cannon      | 75mm_leig18      | own        | 0.90  |
| bl6                | cannon      | bl6              | own        | 1.01  |
| bl72               | cannon      | bl72             | own        | 0.85  |
| d1                 | cannon      | d1               | own        | 1.04  |
| dshk_stank         | cannon      | dshk_stank       | own        | 0.99  |
| flak18a            | cannon      | flak18a          | own        | 1.09  |
| flak36a            | cannon      | flak36a          | own        | 1.09  |
| k18                | cannon      | k18              | own        | 1.00  |
| land_mattress      | cannon      | land_mattress    | own        | 1.09  |
| lg_40              | cannon      | lg_40            | own        | 1.01  |
| longtom_155mm      | cannon      | longtom_155mm    | own        | 0.85  |
| longtom_155mm_vet  | cannon      | longtom_155mm    | same model | 0.85  |
| m37                | cannon      | m37              | own        | 1.21  |
| m3cannon           | cannon      | m3cannon         | own        | 0.88  |
| m5                 | cannon      | m5               | own        | 0.99  |
| m8_howitzer        | cannon      | m8_howitzer      | own        | 1.09  |
| maxson             | cannon      | maxson           | own        | 1.23  |
| nebelwerfer42      | cannon      | nebelwerfer42    | own        | 1.04  |
| np_ml20            | cannon      | np_ml20          | own        | 0.75  |
| np_pak40           | cannon      | np_pak40         | own        | 1.15  |
| obice14940         | cannon      | obice14940       | own        | 0.76  |
| oerlikon           | cannon      | oerlikon         | own        | 1.04  |
| pak36              | cannon      | pak36            | own        | 0.84  |
| pak36_ger2         | cannon      | pak36            | own        | 0.84  |
| pak40              | cannon      | pak40            | own        | 1.15  |
| pak40_ger2         | cannon      | pak40            | own        | 1.15  |
| pak44              | cannon      | pak44            | own        | 1.15  |
| pak47              | cannon      | pak47            | own        | 1.05  |
| pak57              | cannon      | pak57            | own        | 1.05  |
| pdr25              | cannon      | pdr25            | own        | 0.99  |
| pdr25_vet          | cannon      | pdr25            | own        | 0.99  |
| pz_turret          | cannon      | pz_turret        | own        | 0.93  |
| qf17               | cannon      | qf17             | own        | 0.96  |
| qf17_43            | cannon      | qf17             | own        | 0.96  |
| searchlight        | cannon      | searchlight      | own        | 1.05  |
| sfh18              | cannon      | sfh18            | own        | 1.03  |
| sfh18_ger2         | cannon      | sfh18            | own        | 1.03  |
| t90_75m            | cannon      | t90_75m          | own        | 0.76  |
| t91_105m           | cannon      | t91_105m         | own        | 0.84  |
| type_89            | cannon      | 155gpf           | own        | 1.08  |
| zis2               | cannon      | zis2             | own        | 0.91  |
| zis2_guard         | cannon      | zis2             | own        | 0.91  |
| zis3               | cannon      | zis3             | own        | 0.96  |
| zis3_41            | cannon      | zis3             | own        | 0.96  |
| zis3_42            | cannon      | zis3             | own        | 0.96  |
| zis3_guard         | cannon      | zis3             | own        | 0.96  |
| blitz3_6f          | car         | blitz3_6f        | own        | 0.91  |
| gmc_fuel           | car         | gmc_fuel         | own        | 1.03  |
| hd                 | car         | moto             | own        | 0.92  |
| m72                | car         | moto             | same model | 0.92  |
| r12                | car         | moto             | same model | 0.92  |
| r12_34             | car         | moto             | same model | 0.92  |
| r12_ger2           | car         | moto             | same model | 0.92  |
| type97             | car         | type97           | own        | 0.92  |
| pm_38              | mortars     | pm_38            | own        | 0.78  |
| pm_38_vet          | mortars     | pm_38            | own        | 0.78  |
| sgrw_42            | mortars     | sgrw_42          | own        | 0.78  |
| centurion          | tank_heavy  | centurion        | own        | 1.14  |
| chi-ri             | tank_heavy  | chi-ri           | own        | 0.97  |
| is1                | tank_heavy  | is1              | own        | 0.89  |
| is1_guard          | tank_heavy  | is1              | own        | 0.89  |
| is122              | tank_heavy  | is122            | own        | 0.82  |
| is2                | tank_heavy  | is2              | own        | 0.95  |
| is2_elite          | tank_heavy  | is2              | own        | 0.95  |
| is2_guard          | tank_heavy  | is2              | own        | 0.95  |
| is3                | tank_heavy  | is3              | own        | 0.81  |
| jagdtiger          | tank_heavy  | jagdtiger        | own        | 0.77  |
| jagdtiger_ger2     | tank_heavy  | jagdtiger        | own        | 0.77  |
| kv1                | tank_heavy  | kv1              | own        | 0.97  |
| kv1_40             | tank_heavy  | kv1_40           | own        | 1.08  |
| kv1_41             | tank_heavy  | kv1_41           | own        | 1.08  |
| kv1_guard          | tank_heavy  | kv1              | own        | 0.97  |
| kv1s               | tank_heavy  | kv1s             | own        | 1.06  |
| kv2                | tank_heavy  | kv2              | own        | 1.09  |
| kv8_41             | tank_heavy  | kv8_41           | own        | 1.08  |
| kv85               | tank_heavy  | kv85             | own        | 0.99  |
| kv85_guard         | tank_heavy  | kv85             | same model | 0.99  |
| m26_pershing       | tank_heavy  | m26              | own        | 0.85  |
| m26_pershing_vet   | tank_heavy  | m26              | same model | 0.85  |
| pz6bh              | tank_heavy  | pz6bh            | own        | 0.84  |
| pz6bh_ger2         | tank_heavy  | pz6bh            | own        | 0.84  |
| pz6e               | tank_heavy  | pz6e             | own        | 0.95  |
| pz6e_ace           | tank_heavy  | pz6e             | own        | 0.95  |
| pz6e_ger2          | tank_heavy  | pz6e             | own        | 0.95  |
| pz6h               | tank_heavy  | pz6h             | own        | 0.98  |
| veteran_tiger      | tank_heavy  | pz6e             | own        | 0.95  |
| bt5                | tank_light  | bt5              | own        | 0.88  |
| bt7a               | tank_light  | bt7a             | own        | 0.91  |
| chi-ha120          | tank_light  | chi-ha120        | own        | 0.85  |
| chi-ha47           | tank_light  | chi-ha47         | own        | 0.85  |
| chi-ha57           | tank_light  | chi-ha57         | own        | 0.88  |
| ha-go              | tank_light  | ha-go            | own        | 0.96  |
| ho-ni1             | tank_light  | ho-ni1           | own        | 0.96  |
| ho-ni2             | tank_light  | ho-ni2           | own        | 0.91  |
| ke-nu              | tank_light  | ke-nu            | own        | 0.96  |
| lvt4               | tank_light  | lvt4             | own        | 0.97  |
| m18                | tank_light  | m18              | own        | 1.00  |
| m24                | tank_light  | m24              | own        | 1.00  |
| m3stuart_early     | tank_light  | m3stuart_early   | own        | 0.90  |
| m3stuart_eng       | tank_light  | m3stuart_eng     | own        | 0.90  |
| m5a1               | tank_light  | m5a1             | own        | 1.00  |
| m5a1_eng           | tank_light  | m5a1             | own        | 1.00  |
| m8                 | tank_light  | m8               | own        | 0.99  |
| matildamk1         | tank_light  | matildamk1       | own        | 0.99  |
| mk7                | tank_light  | mk7              | own        | 1.00  |
| nimrod             | tank_light  | nimrod           | own        | 1.03  |
| pz2f               | tank_light  | pz2f             | own        | 0.96  |
| pz2l               | tank_light  | pz2l             | own        | 0.91  |
| pzkpfw38t_b        | tank_light  | pzkpfw38t_b      | own        | 0.98  |
| su76               | tank_light  | su76             | own        | 0.96  |
| su76_guard         | tank_light  | su76             | same model | 0.96  |
| t26                | tank_light  | t26              | own        | 0.88  |
| t60                | tank_light  | t60              | own        | 1.00  |
| t70                | tank_light  | t70              | own        | 1.01  |
| t70_guard          | tank_light  | t70              | own        | 1.01  |
| toldi1             | tank_light  | toldi1           | own        | 0.83  |
| toldi2             | tank_light  | toldi2           | own        | 0.84  |
| zis_30             | tank_light  | zis_30           | own        | 0.90  |
| zsu37              | tank_light  | zsu37            | own        | 1.02  |
| achilles           | tank_medium | achilles         | own        | 0.97  |
| achilles_elite_gun | tank_medium | achilles         | own        | 0.97  |
| archer             | tank_medium | archer           | own        | 0.90  |
| bishop             | tank_medium | bishop           | own        | 0.98  |
| challenger_a30     | tank_medium | challenger_a30   | own        | 0.82  |
| challenger_a30_43  | tank_medium | challenger_a30   | own        | 0.82  |
| chi-he             | tank_medium | chi-he           | own        | 0.95  |
| chi-nu             | tank_medium | chi-nu           | own        | 1.01  |
| chi-to             | tank_medium | chi-to           | own        | 0.88  |
| chi-to_2           | tank_medium | chi-to           | own        | 0.88  |
| cromwell_mk_iv     | tank_medium | mk8              | own        | 1.02  |
| cromwell_mk_vii    | tank_medium | mk8              | same model | 1.02  |
| crusaderaa2        | tank_medium | crusaderaa2      | own        | 0.99  |
| crusaderi          | tank_medium | crusaderi        | own        | 0.92  |
| crusaderii         | tank_medium | crusaderii       | own        | 0.99  |
| grant_m3           | tank_medium | grant_m3         | own        | 1.07  |
| ho-i               | tank_medium | ho-i             | own        | 0.95  |
| jagdpanther        | tank_medium | jagdpanther      | own        | 0.75  |
| jagdpanther_vet    | tank_medium | jagdpanther      | own        | 0.75  |
| m1139              | tank_medium | m1139            | own        | 0.99  |
| m149               | tank_medium | m149             | own        | 1.02  |
| m19                | tank_medium | m19              | own        | 0.96  |
| m36                | tank_medium | m36              | own        | 0.74  |
| m36_vet            | tank_medium | m36              | own        | 0.74  |
| m4a1               | tank_medium | m4a1             | own        | 1.05  |
| m4a1_76w           | tank_medium | m4a1_76w         | own        | 0.84  |
| m4a1_76w_eng       | tank_medium | m4a1_76w         | own        | 0.84  |
| m4a1_eng           | tank_medium | m4a1             | own        | 1.05  |
| m4a2               | tank_medium | m4a2             | own        | 1.05  |
| m4a2_76w           | tank_medium | m4a2_76w         | own        | 0.85  |
| m4a3c              | tank_medium | m4a3c            | own        | 1.01  |
| m4a3e2_jumbo       | tank_medium | m4a3e2           | own        | 1.04  |
| m4sherman          | tank_medium | m4sherman        | own        | 1.05  |
| mk2a               | tank_medium | mk2a             | own        | 0.94  |
| mk3                | tank_medium | mk3              | own        | 0.74  |
| mk4                | tank_medium | mk4              | own        | 0.89  |
| mk4_42             | tank_medium | mk4              | same model | 0.89  |
| mk6                | tank_medium | mk6              | own        | 0.99  |
| mk6_42             | tank_medium | mk6              | same model | 0.99  |
| pz3                | tank_medium | pz3              | own        | 1.00  |
| pz3_ger2           | tank_medium | pz3              | same model | 1.00  |
| pz3_m              | tank_medium | pz3_m            | own        | 1.18  |
| pz3_m_flamer       | tank_medium | pz3_m_flamer     | own        | 1.18  |
| pz3e               | tank_medium | pz3e             | own        | 1.02  |
| pz3j               | tank_medium | pz3j             | own        | 0.99  |
| pz3n               | tank_medium | pz3n             | own        | 1.32  |
| pz3n_42            | tank_medium | pz3n             | own        | 1.32  |
| pz3n_ss            | tank_medium | pz3n             | own        | 1.32  |
| pz4d               | tank_medium | pz4d             | own        | 1.02  |
| pz4e               | tank_medium | pz4e             | own        | 1.02  |
| pz4f               | tank_medium | pz4f             | own        | 1.00  |
| pz4g               | tank_medium | pz4g             | own        | 1.26  |
| pz4g_42            | tank_medium | pz4g             | own        | 1.26  |
| pz4g_ger2          | tank_medium | pz4g             | own        | 1.26  |
| pz5a               | tank_medium | pz5a             | own        | 1.02  |
| pz5g               | tank_medium | pz5g             | own        | 1.01  |
| pz5g_ace           | tank_medium | pz5g             | own        | 1.01  |
| pz5g_ger2          | tank_medium | pz5g             | own        | 1.01  |
| pz5g_veteran       | tank_medium | pz5g             | own        | 1.01  |
| su100              | tank_medium | su100            | own        | 0.79  |
| su122              | tank_medium | su122            | own        | 1.16  |
| su85               | tank_medium | su85             | own        | 0.91  |
| su85_guard         | tank_medium | su85             | own        | 0.91  |
| t34_2              | tank_medium | t34_2            | own        | 1.12  |
| t34_2_guard        | tank_medium | t34_2            | same model | 1.12  |
| t34_3              | tank_medium | t34_3            | own        | 0.98  |
| t34_3_guard        | tank_medium | t34_3            | same model | 0.98  |
| t34_41             | tank_medium | t34_41           | own        | 1.12  |
| t34_42             | tank_medium | t34_42           | own        | 1.10  |
| t34_42m            | tank_medium | t34_42m          | own        | 1.10  |
| turan1             | tank_medium | turan1           | own        | 0.83  |
| turan2             | tank_medium | turan2           | own        | 0.85  |
| turan3             | tank_medium | turan3           | own        | 0.83  |

## Variants that share one scheme

Units on a directory whose owner has the same model file (measured: same hull and turret), and borrowers
with no sign at all (judgement: probably a variant of the same vehicle; check the picture before keeping it).

| directory     | owner          | same model              | different model, no sign                                                                                              |
|---------------|----------------|-------------------------|-----------------------------------------------------------------------------------------------------------------------|
| 203b4         | 203b4          |                         | 280br5                                                                                                                |
| 61k           | k61            |                         | bofors                                                                                                                |
| achilles      | achilles       |                         | m10wolverine m10wolverine_42 m10wolverine_eng                                                                         |
| bt7a          | bt7a           |                         | bt7_35 bt7_35k bt7_37_0 bt7_37_1                                                                                      |
| centurion     | centurion      |                         | cometa34 cometa34_elite_gun                                                                                           |
| crusaderaa2   | crusaderaa2    |                         | crusaderaa1                                                                                                           |
| crusaderi     | crusaderi      |                         | crusaderics                                                                                                           |
| d1            | d1             |                         | m30_1938                                                                                                              |
| flak18        | flak18         |                         | flak36a_vet                                                                                                           |
| is2           | is2            |                         | is122_guard                                                                                                           |
| kv1           | kv1            |                         | kv1s_guard pzkpfw756                                                                                                  |
| kv85          | kv85           | kv85_guard              |                                                                                                                       |
| longtom_155mm | longtom_155mm  | longtom_155mm_vet       | m115 m115_vet                                                                                                         |
| m114          | m114           |                         | m2a1l m2a1l_vet                                                                                                       |
| m26           | m26_pershing   | m26_pershing_vet        |                                                                                                                       |
| m2halftrack   | m2halftrack    | m2halftrack_2           | m4halftrack                                                                                                           |
| m3            | m3             | m3_rus m3_rus_single    | m3_eng m3_eng_single m3_usa                                                                                           |
| m37           | m37            |                         | m42 m42_guard                                                                                                         |
| m4a2          | m4a2           |                         | m4a4_firefly m4a4_firefly_elite_gun m4a4_firefly_vet m4a4_firefly_tulip m4a3_105 m4a3_zippo m4a3_75 m4a4 m4a4_tulip   |
| m4a2_76w      | m4a2_76w       |                         | m4a3e2_jumbo_76 m4a3e2_jumbo_76_vet m4a3e8_fury m4a3e8                                                                |
| maxson        | maxson         |                         | maxson_fix                                                                                                            |
| mgun_stan     | browning_stan  | vickers_stan            |                                                                                                                       |
| mk4           | mk4            | mk4_42                  | black_prince churchill_kangaroo churchill_mk_ix churchill_mk_v_cs churchill_avre churchill_crocodile churchill_mk_vii |
| mk6           | mk6            | mk6_42                  |                                                                                                                       |
| mk8           | cromwell_mk_iv | cromwell_mk_vii         | cromwell_mk_vi cromwell_mk_viii                                                                                       |
| morser18      | morser18       | 17cm_kanone             |                                                                                                                       |
| moto          | hd             | m72 r12 r12_34 r12_ger2 |                                                                                                                       |
| nebelwerfer42 | nebelwerfer42  |                         | swg41                                                                                                                 |
| np_52k_43     | np_52k_43      | np_52k_43_guard         |                                                                                                                       |
| np_m5cannon   | np_m5cannon    | np_m5cannon_43          |                                                                                                                       |
| np_ml20       | np_ml20        |                         | bl45                                                                                                                  |
| pak40         | pak40          |                         | pak43 pak43_vet pak38 pak38_ger2                                                                                      |
| platform      | platform       |                         | tradevan tradevan_explosive tradevan_big passengervan                                                                 |
| pz2l          | pz2l           |                         | pzkpfw38t_aufk                                                                                                        |
| pz3           | pz3            | pz3_ger2                | pz3f pz3_m_ss pz3_l                                                                                                   |
| pz4g          | pz4g           |                         | pz3f_ger2 pz4h pz4h_ger2 pz4h_vet pz4j pz4j_vet                                                                       |
| pz5g          | pz5g           |                         | pz5d                                                                                                                  |
| pz6bh         | pz6bh          |                         | pz6bh_ace pz6bh_vet sdkfz182b                                                                                         |
| sdkfz222      | sdkfz222       |                         | sdkfz223                                                                                                              |
| sdkfz234      | sdkfz234       |                         | sdkfz234_1 sdkfz234_3 sdkfz234_4                                                                                      |
| sdkfz251      | sdkfz250_1     | sdkfz250_1_single       | np_sdkfz251_1 np_sdkfz251_1_late np_sdkfz251_16 np_sdkfz251_4 sdkfz251_1 sdkfz251_1_late sdkfz251_1_late_single       |
| searchlight   | searchlight    |                         | searchlight2                                                                                                          |
| sfh18         | sfh18          |                         | type96_150mm lefh18 lefh18_ger2                                                                                       |
| sgrw42        | sgrw42         |                         | sgrw_42_vet                                                                                                           |
| su76          | su76           | su76_guard              |                                                                                                                       |
| su85          | su85           |                         | su100_guard                                                                                                           |
| t34_2         | t34_2          | t34_2_guard             | ot34_2 t34_0 t34_2_ger t34_1                                                                                          |
| t34_3         | t34_3          | t34_3_guard             | t34_3_43 t34_3_elite                                                                                                  |
| t60           | t60            |                         | bm_8_24                                                                                                               |

## Spot checks (scheme picture and directory looked at by hand)

- panhard_rom (own dir): picture is the wheeled armoured car, but its sprites are named trackleft/trackright while the unit has wheelleft1..2/wheelright1..2: wheels never light up. Confirmed.
- 2cm_flak38 (own dir): picture fits (20 mm Flak 38 on its trailer); the wheel areas are named shield_left/shield_right, so the unit's wheelleft/wheelright never show. Shape sign is a pose effect (model aspect 3.3 incl. trailer). Names wrong, picture right.
- solothurn_hun (own dir): picture is the right gun, but the alpha channel is 255 everywhere and there is no .mtl: no part can ever be shown. Confirmed (no-part-mask).
- brixia45 -> nebelwerfer42 (RobZ registry line): picture is a three-tube Nebelwerfer on a trailer, not a 45 mm light mortar. Confirmed borrowed and wrong.
- sdkfz8 -> sdkfz251_17 (vanilla registry line): picture is the Sd.Kfz. 251/17 half-track with a turret; the Sd.Kfz. 8 tractor has no turret. Confirmed borrowed, wrong vehicle of the same type.
- type4_75mm -> flak18: picture is the 88 mm Flak 18 limbered for travel; a different gun. Confirmed borrowed; the shape number (2.26) is partly travel vs firing pose.
- as423 (own dir): picture shows a tracked vehicle with a turret ring, not the AS423 truck; sprites turret/gun the truck lacks, wheel*2 sprites use alpha 32 which the picture does not have. Confirmed wrong.
- pz4h -> pz4g: picture is a Panzer IV seen from above; fits the Pz IV H. Confirmed fair variant sharing (no sign).

## How to re-run

    set TEMP=E:\arsenal-tmp& set TMP=E:\arsenal-tmp& set TMPDIR=E:\arsenal-tmp
    set ARSENAL_CACHE=E:\arsenal-tmp\cache& set ARSENAL_TMP=E:\arsenal-tmp
    node E:\arsenal-tmp\structaudit\structaudit.js --report "E:\RobZ Realism\notes\robz-structure-scheme-audit.md"

Options: --game <AS2 folder> --mod <mod folder> --out <folder for audit.tsv, groups.tsv, audit.json>.
It needs the repo libraries in C:\dev\as64\src\tools (lib/vfs, lib/sdlset, lib/model, armorsim/armordata) and
takes about 15 s. topng.js <dir> ... in the same folder writes PNG copies of scheme pictures (png\).
Full data: audit.tsv (one row per unit, every column) and groups.tsv (one row per directory) next to the script.

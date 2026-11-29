# RobZ Realism 1.31.0: damage schemes filled in (2026-11-29)

Not run in the game [T]. Lint clean or explained per unit (below). Follows robz-structure-scheme-audit.md.
Owner order: "Copy near identical units in robz. Check valour for axis minors missing structs. Generate the rest."
Scripts and data: E:\arsenal-tmp\structgen\robz\ (analyze, pass1b, decide, pass2, apply12, fix3, lists, sheets).
Contact sheets: E:\arsenal-tmp\structgen\robz\sheets\ (gen-01..08.png, copies-01..07.png).

## Counts

pass           units  how
-------------  -----  --------------------------------------------------------------------------------------------
before         168    need list: 136 no scheme, 32 on a broken folder (no alpha / no mask / registry to nothing)
1 RobZ copy    24     registry line to a RobZ folder of the same vehicle; no file copied
2 Valour copy  16     15 axis-minor units + base 76mm_m1909; 9 folders copied byte for byte, 9 registry lines
3 generated    96     structgen default rules, --from list --only none|misfit|borrowed --replace; 99 run, 3 undone
left           32     29 props, spawners and a registry-only name (skip list), 3 the generator could not do

## Pass 1: threshold from the data

Tolerant IoU against a hand-made picture does not tell same from other vehicles (the two sets overlap):

set                              n    min    p10    p25    median  p75    p90    max
-------------------------------  ---  -----  -----  -----  ------  -----  -----  -----
same: own pic, tol               226  0.000  0.423  0.576  0.747   0.850  0.913  0.989
other: pic of a look-alike, tol  203  0.000  0.248  0.463  0.627   0.807  0.884  0.986
gen vs gen, same model, plain    143  0.000  1.000  1.000  1.000   1.000  1.000  1.000
gen vs gen, other, plain         203  0.000  0.133  0.229  0.400   0.634  0.841  1.000

So identity is judged generated against generated (same rules on both sides). Rules, all must hold:
- G  gen(unit) vs gen(donor owner) plain >= 0.90. Pairs above 0.90 in the "other" set are real sub-versions
     (pz4f~pz4g 0.992, kv1_40~41, t34_41~42); below 0.87 are real differences (turan2~3 0.861, m4a2~76w 0.847).
- P  gen(unit) vs the donor picture, tolerant >= 0.40 (about p10 of the "same" set) and not more than 0.05 below
     the owner's own score.
- A  every drawn part of the unit has a live sprite in the donor; no live donor sprite for a part the unit lacks.
- F  the donor folder has no misfit lint code.

### Accepted (registry line unit -> folder)

unit                       folder       G plain  P tol  owner tol  why
-------------------------  -----------  -------  -----  ---------  ----------------------------
botond2                    botond       1.000    0.686  0.686      same model as botond
chi-ri_2                   chi-ri       1.000    0.791  0.791      same model as chi-ri
ho-ha3mgun_single          ho-ha3mgun   1.000    0.695  0.695      same model as ho-ha3mgun
jagdpanther_ss             jagdpanther  1.000    0.814  0.814      same model as jagdpanther
m3_single                  m3           1.000    0.841  0.841      same model as m3
m3_usa_single              m3           1.000    0.841  0.841      same model as m3_usa
np_sdkfz251_1_late_single  sdkfz251     1.000    0.669  -          name family of np_sdkfz251_1
oerlikon_fix               oerlikon     1.000    0.409  0.409      name family of oerlikon
ot_t34_3                   t34_3        1.000    0.552  0.552      same model as t34_3
panther5g_hungarian        pz5g         1.000    0.797  0.797      same model as pz5g_ace
pz6bh_ss                   pz6bh        1.000    0.883  0.883      same model as pz6bh
pz6e_hun                   pz6e         0.983    0.804  0.807      name family of pz6e
pz6e_hun_vet               pz6e         0.983    0.804  0.807      name family of pz6e
pz6e_hungarian             pz6e         1.000    0.807  0.807      same model as pz6e
sdkfz251_1_late_ss         sdkfz251     1.000    0.669  -          same model as sdkfz251_1
sdkfz251_1_single          sdkfz251     1.000    0.669  -          same model as sdkfz251_1
t20_fin                    t20          1.000    0.743  0.743      same model as t20
t34_3_fin                  t34_3        0.986    0.557  0.552      name family of t34_3
t34_3_fin_vet              t34_3        0.986    0.557  0.552      name family of t34_3
t34_3_ger2                 t34_3        1.000    0.552  0.552      name family of t34_3
tramway_driveable          tramway      -        0.842  -          folder named like the model
turan1_44                  turan1       0.947    0.594  0.578      name family of turan1
turan2_vet                 turan2       1.000    0.583  0.583      same model as turan2
turan3_vet                 turan3       1.000    0.597  0.597      name family of turan3

### Rejected (went on to pass 2 or 3)

unit                    candidate: failed rules
----------------------  --------------------------------------------------------------------------------------------------------------------------------------------------------------------------
armor_barge_cs1         armor_barge: P 0.002, A missing cabin, A extra body_front/body_rear
armor_barge_cs2         armor_barge: P 0.002, A missing cabin, A extra body_front/body_rear
armor_barge_eng         armor_barge: P 0.002, A missing cabin, A extra body_front/body_rear
bm_37                   sgrw42: G 0.089, P 0.316, P below owner 0.430, F FOOTPRINT
crane_rail1             platform: G 0.044, P 0.316, P below owner 0.829, A missing turret, F FOOTPRINT
flak36a_fin             flak18a: P 0.263 | flak36a: P 0.263 | flak18: G 0.191, P 0.263, F FOOTPRINT
grant_m3r               grant_m3: F TURRET_GUN_COUNT
hetzer_ss               hetzer: A missing turret
jagdpanzer_iv_l48_ss    jagdpanzer_iv_l48: A missing turret, F SPRITE_DEAD | jagdpanzer_iv: A missing turret, F SPRITE_DEAD
jagdpanzer_iv_ss        jagdpanzer_iv: A missing turret, F SPRITE_DEAD
ju-52_destroyed         ju-52: G 0.069, F FOOTPRINT
m149_vet                m149: P 0.308
m26e4_ace               m26: F FOOTPRINT
marder_3m_ss            marder_3m: A missing turret
maxim_1910_30           maxim: G 0.059, P 0.187, A missing shield, A extra gun/wheelleft/wheelright, F TURRET_GUN_COUNT
nashorn_ss              nashorn: A missing turret
nebelwerfer41_2         nebelwerfer42: G 0.201, F FOOTPRINT
np_t48_en               np_t48: P 0.372, A missing wheelright1/wheelleft1, A extra gun/turret/wheelleft/wheelright, F TURRET_GUN_COUNT
np_t48_us               np_t48: P 0.372, A missing wheelright1/wheelleft1, A extra gun/turret/wheelleft/wheelright, F TURRET_GUN_COUNT
np_willysmb_en          willysmb: G 0.018, P 0.028, P below owner 0.730
pak38_elite             pak40: G 0.367, P below owner 0.861
qf2_40                  qf2: P 0.333, A missing wheelright/wheelleft, F SPRITE_DEAD
ss-ki                   ss-d: P 0.315, A missing trackright, A extra flamer, F SPRITE_DEAD
ss-ki_single            ss-d: P 0.315, A missing trackright, A extra flamer, F SPRITE_DEAD
stug4g_vet              stug4g: A missing turret
t34m_single             t34m: A missing turret
toldi1_rocket           toldi1: G 0.771, P below owner 0.775
type4_200mm_elite       type4_200mm: P 0.239, A missing body/turret/wheelright/wheelleft, F SPRITE_DEAD
universal_carrier_ptrs  universal_carrier: A missing engine/turret | traktor: G 0.058, P 0.113, A missing trackleft/trackright/turret, A extra cabin/wheelleft1/wheelleft2/wheelright1/wheelright2
vickers_mgun            vickers: G 0.016, P 0.042, A missing shield, A extra gun/turret/wheelleft1/wheelleft2/wheelright1/wheelright2, F FOOTPRINT
vickers_stan            vickers: G 0.033, P 0.070, A missing shield, A extra gun/turret/wheelleft1/wheelleft2/wheelright1/wheelright2, F FOOTPRINT
vickers_stan_fix        vickers: G 0.036, P 0.069, A extra gun/turret/wheelleft1/wheelleft2/wheelright1/wheelright2, F FOOTPRINT

## Pass 2: Valour (axis minors)

Valour = AS2 Workshop item 455424236, two copies, all 68 copied files byte-identical in both, no .pat over them:
- F:\SteamLibrary\steamapps\common\Men of War Assault Squad 2\mods\# v a l o u r\resource\interface\scene\structure\<folder>\
- F:\SteamLibrary\steamapps\workshop\content\244450\455424236\resource\interface.pak!interface/scene/structure/<folder>/

Copied folders (9): scotti_20mm, 76mm_m1909, bt42, cannone7527, m1441, p40, fiat35, fiataa35, guzzi-sa500. Valour read only, nothing written there.

unit                            RobZ folder  Valour folder  model check                                      resolves
------------------------------  -----------  -------------  -----------------------------------------------  ---------------------
22                              scotti_20mm  Scotti_20mm    same .mdl bytes                                  by registry
76mm_m1909_bul                  76mm_m1909   76mm_m1909     same meshes; RobZ adds bone traverse             by registry
76mm_m1909_fin                  76mm_m1909   76mm_m1909     same meshes; RobZ adds bone traverse             by registry
76mm_m1909                      76mm_m1909   76mm_m1909     (base unit, now finds the folder by name)        by name
bt42                            bt42         bt42           same .mdl bytes; lint FOOTPRINT info, tol 0.818  by name
cannone7527                     cannone7527  cannone7527    same .mdl bytes                                  by name
m15_contraereo                  m1441        m1441          same .mdl bytes                                  by registry
p40                             p40          p40            same .mdl bytes                                  by name
fiat35                          fiat35       fiat35         same .mdl bytes                                  by name
fiat35_ai/_art/_bomb/_eng/_inf  fiat35       fiat35         same .mdl bytes                                  by registry (5 lines)
fiataa35                        fiataa35     fiataa35       same .mdl bytes                                  by name
guzzi-sa500                     guzzi-sa500  guzzi-sa500    same .mdl bytes                                  by name

rejected          reason
----------------  ------------------------------------------------------------------------------
m9053, m9053_vet  Valour picture is RobZ m149 picture byte for byte; gen m9053 vs gen m149 0.648
toldi1_rocket     Valour picture equals RobZ toldi1 picture, rejected in pass 1 (G 0.771)
20mm_breda_1935   Valour folder breda1935_20mm has no wheel sprites; P 0.351
44m_buzoganyveto  Valour folder has an extra gun sprite; P 0.173

## Pass 3: generated (structgen, default rules)

Undo of the run: robz realism mod 1.31.0.arsenal-undo\structgen-20261129 (counts include the 3 undone units).

unit                      before                             action    parts drawn
------------------------  ---------------------------------  --------  -----------
120mm_l50                 none                               written   2
20mm_breda_1935           none                               written   5
20mm_u_boat               misfit                             written   3
30_browning_m1919a4       misfit                             replaced  2
303_bren_tripod           borrowed from browning_stan        written   2
303_vickers_mki           borrowed from vickers_mgun         written   2
303_vickers_mkiv          borrowed from vickers_mgun         written   2
3ro                       none                               written   9
44m_buzoganyveto          none                               written   4
50_browning_m2hb          misfit                             replaced  2
88mm_u_boat               misfit                             written   2
a6m_m21_86                none                               written   12
adn_destroyer             none                               written   7
armor_barge_cs1           none                               written   10
armor_barge_cs2           none                               written   10
armor_barge_eng           none                               written   10
bk1124_k                  none                               written   4
bm_37                     none                               written   5
bredam31                  none                               written   2
bredasafat77_stan         none                               written   2
browning_30cal            borrowed from 30_browning_m1919a4  written   2
browning_m2hb             borrowed from 50_browning_m2hb     written   2
browning_stan             misfit                             written   2
browning_stan_fix         borrowed from browning_stan        written   2
cg-4a                     none                               written   24
coaster_ship              none                               written   3
crane_rail1               none                               written   2
degtyarev_stan            borrowed from browning_stan        written   2
degtyarev_stan_fix        borrowed from browning_stan        written   2
do-24t                    none                               written   39
do-24t_1                  none                               written   39
ds39_degtyaryov           none                               written   2
elite_resita              none                               written   6
fiat626                   none                               written   9
fiat626_art               none                               written   9
fiat626_inf               none                               written   9
flak36a_fin               none                               written   8
grant_m3r                 none                               written   11
hetzer_ss                 none                               written   17
jagdpanzer_iv_l48_ss      none                               written   13
jagdpanzer_iv_ss          none                               written   11
ju-52_destroyed           none                               written   22
k50_tractor               none                               written   7
kblitz                    none                               written   11
m149_vet                  none                               written   11
m26e4_ace                 none                               written   15
m9053                     none                               written   11
m9053_vet                 none                               written   11
marder_3m_ss              none                               written   11
maxim_1910_30             none                               written   3
mg1_ju52                  misfit                             written   2
mg2_ju52                  misfit                             written   1
mg34_lafette              misfit                             replaced  2
mg34_lafette_ger2         none                               written   2
mg34_lafette_ss           none                               written   2
mg34_stan                 borrowed from browning_stan        written   2
mg34_tower                borrowed from browning_stan        written   2
mg42_lafette              misfit                             replaced  2
mg42_lafette_ger2         none                               written   2
mg42_lafette_ss           none                               written   2
mg42_lafette_vet          none                               written   2
mg42_stan                 borrowed from browning_stan        written   2
mg42_stan_fix             borrowed from browning_stan        written   2
mk10                      misfit                             written   3
nashorn_ss                none                               written   12
nebelwerfer41_2           none                               written   5
np_sdkfz234_4             none                               written   12
np_sdkfz251_hun           none                               written   6
np_t48_en                 none                               written   6
np_t48_us                 none                               written   6
np_willysmb_en            none                               written   8
pak38_elite               none                               written   5
qf2_40                    none                               written   5
resita                    none                               written   6
s100_k                    none                               written   4
sdkfz301wanze             none                               written   11
skoda_75mm_gebirgskanone  none                               written   5
solothurn_hun             misfit                             replaced  4
ss-ki                     none                               written   7
ss-ki_single              none                               written   7
stug4g_vet                none                               written   11
svarka_move               none                               written   4
t34m_single               none                               written   9
tacam_r2                  none                               written   11
toldi1_rocket             none                               written   11
type1_stan                none                               written   2
type1hmg_stan             borrowed from browning_stan        written   2
type1hmg_stan_fix         borrowed from browning_stan        written   2
type4_200mm_elite         none                               written   5
type92_stan_mohpa         none                               written   2
universal_carrier_ptrs    none                               written   11
vickers_mgun              misfit                             written   2
vickers_stan              misfit                             written   2
vickers_stan_fix          borrowed from browning_stan        written   2
ya5_k                     none                               written   4
zgkw303f                  none                               written   11

### Parts that never light (the generated picture does not draw them)

unit                  parts
--------------------  -----------------------------------------------------------
120mm_l50             body
44m_buzoganyveto      shield
88mm_u_boat           body
adn_destroyer         body5, body6, body10
cg-4a                 wheel_back, rudder, wingl3, wingr3, retract_wheelll (not dr
do-24t                wingr2, wingl3
do-24t_1              wingr2, wingl3
fiat626               shield
fiat626_art           shield
fiat626_inf           shield
jagdpanzer_iv_l48_ss  shieldl2, shieldl3, shieldl4, shieldr1, shie
jagdpanzer_iv_ss      shieldl1, shieldl2, shieldl3, shieldl4, shieldr1
k50_tractor           turret, turret_drive, vertical_drive, gun_breech
mg2_ju52              body
np_t48_en             sticky_body
np_t48_us             sticky_body
np_willysmb_en        engine
solothurn_hun         wheelright
ss-ki                 turret, turret_drive, vertical_drive, gun_breech
ss-ki_single          turret, turret_drive, vertical_drive, gun_breech
stug4g_vet            shieldl1, shieldl2, shieldl3, shieldl4, shieldl5 (not
t34m_single           vertical_drive, gun_breech

### Units the generator could not do (undone, left as before)

unit         reason                                                    state now
-----------  --------------------------------------------------------  ---------------------------------------------
besa_stan    0 parts drawn, scheme.tga only (lint NO_MASK)             folder removed; registry back to mg42_lafette
zb53_stan    0 parts drawn, scheme.tga only (lint NO_MASK)             folder removed; registry back to mg42_lafette
type92_stan  new scheme.tga shadowed by tracked scheme.bmp (bmp wins)  new files removed; still NO_ALPHA, owner call

besa_stan and zb53_stan now borrow the regenerated mg42_lafette picture (lint BORROWED, info only).
type92_stan needed the owner: delete scheme.bmp so a generated .tga wins, or redraw it as a 32-bit tga.

Done 2026-11-29 on the owner's order: scheme.bmp deleted, scheme.tga + body.mtl + shield.mtl generated
(structgen, default rules). Lint: 0 findings (info STRUCT_FOOTPRINT only: the picture is 1.46 times as
long for its width as the model from above). Generated total is now 97 units. Not run in the game [T].

### Not generated (no damage parts, by design)

unit                          kind
----------------------------  ------------------------------------
303_bren_tripod_aa            no entity def (a registry line only)
84_smoke_off_map              off_map
airborne_spawner              airdrop
airborne_spawner_m1_57mm      airdrop
airborne_spawner_m8_howitzer  airdrop
ammo_box_axm_art              ammo_box
ammo_box_axm_inf              ammo_box
ammo_box_axm_special          ammo_box
ammo_box_eng_art              ammo_box
ammo_box_eng_inf              ammo_box
ammo_box_eng_special          ammo_box
ammo_box_ger_art              ammo_box
ammo_box_ger_inf              ammo_box
ammo_box_ger_special          ammo_box
ammo_box_jap_art              ammo_box
ammo_box_jap_inf              ammo_box
ammo_box_jap_special          ammo_box
ammo_box_rus_art              ammo_box
ammo_box_rus_inf              ammo_box
ammo_box_rus_special          ammo_box
ammo_box_us_art               ammo_box
ammo_box_us_inf               ammo_box
ammo_box_us_special           ammo_box
crate6_b                      construction
crate7_b                      construction
crate8_art                    construction
crate8_inf                    construction
kitchen                       construction
trailer                       construction

## Checks

- Lint after (structgen lint --all): no NO_SCHEME, REG_MISSING, NO_ALPHA or NO_MASK left on any unit of the 3 passes
  except type92_stan; SPRITE_MISSING warnings on them are the parts listed above or the donor gaps of pass 1/2
  (fuel on botond2/fiat35*/fiataa35, turret+gun on t20_fin, wheel3 on guzzi-sa500).
- unit.reg CRLF on every line; 700 new .mtl files CRLF; copied Valour files byte for byte.
- [T] none of it run in the game: check that parts light when hit, on a few of each pass.

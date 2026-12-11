# RobZ: StopTime back to the 1.30.10 values (2026-12-11)

Owner orders (2026-12-11, verbatim):
- "Batch backup all the entities then restore their 1.30.10 stopping time with the new commented next to it"
- "All higher start times need to be reduced even if they were not in 1.30 approximate based on other changes"
- "Sorry amend that I meant stop times in previous statement"

## Rule as applied [I] (coordinator reading of the orders)

- StartTime was NOT touched anywhere (0 StartTime differences against the backup). Gears, slopes and speeds
  were not touched either. Only StopTime values changed, one line each.
- StopTime with a 1.30.10 value: written back exactly (higher or lower), the value of 2026-12-04 kept in a
  comment on the same line. The 1.30.10 value is the effective one: the same line in the same file, or, where
  1.30.10 had no line in that file, what the def got then: its own line (for a body .inc split out later), the
  include line it used (moto.inc, churchill_mk_vii.inc), or the template it inherited (properties/car.ext,
  armoredcar.ext, tank_unarmed.ext: {Locomotion ("locomotion")}, checked for every such def).
- StopTime with no 1.30.10 value (unit new since 1.30.10): approximated [I] from the variant or same-chassis
  unit in 1.30.10, else the class median ratio 1.30.10 / current of restored units; written only where lower.
- Comment forms (ASCII, no apostrophes; an older trailing comment is kept after it, joined by " ; "):
  restore: `; 2026-12-11 owner: "restore their 1.30.10 stopping time with the new commented next to it".
            Was: X (speedset rolling resistance rule, 2026-12-04)` (+ where the 1.30.10 value came from)
  approx : `; 2026-12-11 owner: "All higher stop times need to be reduced even if they were not in 1.30
            approximate based on other changes". Was: X (...); approximated [I] from <source>`
  The 2026-12-04 rule was "StopTime = game top / rolling resistance" (not power to weight), so the comments
  name it that way.

## Backup

- E:\RobZ Realism\backups\entity-before-stoptime-2026-12-11\ (README.txt there): resource\entity and
  resource\properties, 61203 files, 3307200365 bytes, real copies, verified count and size. HEAD 55b452a41.

## Counts

what                                                        | lines
------------------------------------------------------------|------
StopTime lines in the mod (active, entity + properties)     | 455
restored to the 1.30.10 value                               | 402
  same line in the same file                                | 320
  def had its own line then (now in a shared body .inc)     | 18
  include argument (moto.inc, churchill_mk_vii.inc)         | 7
  inherited from a properties template then                 | 57
approximated (unit not in 1.30.10, lowered)                 | 24
left alone                                                  | 29
  equal to the 1.30.10 value                                | 26
  %stoptime parameter line (value set on the include lines) | 2
  no 1.30.10 value, approximation not lower                 | 1
unresolved                                                  | 0
StopTime now higher than its 1.30.10 value or approximation | 0

Start state (git "Start (part N/28)"): equal to 1.30.10 on all 346 lines that exist in both;
the imported 1.31 tree did not differ from 1.30.10 in StopTime. Every changed value came from the
2026-12-04 speedset / speed23 job.

Direction (restored lines, median 1.30.10 -> median 2026-12-04 value, seconds):

class       | lines | median 1.30.10 | median new (now commented)
------------|-------|----------------|---------------------------
btr         | 68    | 3              | 30
car         | 58    | 4              | 30
tank_heavy  | 56    | 3.5            | 14.8
tank_light  | 60    | 2              | 16.75
tank_medium | 160   | 2              | 15.9
all         | 402   | 2.5            | 18.5

## StopTime restored (402)

file = folder under resource/entity/-vehicle (or resource/properties) : line. how = where the 1.30.10 value
was read. Start = value in the git Start state.

unit                   | file                               | 1.30.10 | new (commented) | Start   | how
-----------------------|------------------------------------|---------|-----------------|---------|---------------------
ba11                   | btr/ba11:205                       | 3       | 30              | 3       | line
ba64                   | btr/ba64:95                        | 3       | 30              | 3       | line
csaba39m               | btr/csaba39m:99                    | 3       | 30              | 3       | line
csaba40m               | btr/csaba40m:87                    | 3       | 30              | 3       | line
ha-to                  | btr/ha-to:167                      | 2       | 24.4            | 2       | line
ho-ha3mgun_body        | btr/ho-ha3mgun:243                 | 2.5     | 27              | no file | own def
humber                 | btr/humber:109                     | 3       | 30              | 3       | line
lancia1ZM              | btr/Lancia1ZM:127                  | 3       | 30              | 3       | line
m16                    | btr/m16:182                        | 4       | 30              | no line | inh armoredcar
m20                    | btr/m20:218                        | 2       | 30              | 2       | line
m2halftrack_2          | btr/m2halftrack:112                | 4       | 30              | no line | inh armoredcar
m2halftrack            | btr/m2halftrack:138                | 4       | 30              | no line | inh armoredcar
m4halftrack            | btr/m2halftrack:118                | 4       | 30              | no line | inh armoredcar
m3_eng_body            | btr/m3_eng:149                     | 4       | 30              | no file | inh armoredcar
m3_usa_body            | btr/m3_usa:154                     | 4       | 30              | no file | inh armoredcar
m3_body                | btr/m3:151                         | 4       | 30              | no file | inh armoredcar
np_m15a1               | btr/m3:123                         | 4       | 30              | no line | inh armoredcar
np_m5                  | btr/m3:112                         | 4       | 30              | no line | inh armoredcar
np_t15                 | btr/m3:148                         | 4       | 30              | no line | inh armoredcar
np_t19                 | btr/m3:240                         | 4       | 30              | no line | inh armoredcar
np_t48_en              | btr/m3:100                         | 4       | 30              | no line | inh armoredcar
np_t48_us              | btr/m3:99                          | 4       | 30              | no line | inh armoredcar
np_t48                 | btr/m3:113                         | 4       | 30              | no line | inh armoredcar
m3a1scout              | btr/m3a1scout:120                  | 3       | 30              | 3       | line
m8grayhound            | btr/m8grayhound:273                | 4       | 30              | no line | inh armoredcar
mk2daimler             | btr/mk2daimler:161                 | 2.5     | 30              | 2.5     | line
np_sdkfz234_1          | btr/np_sdkfz234_1:164              | 3       | 30              | 3       | line
np_sdkfz234_3          | btr/np_sdkfz234_3:191              | 3       | 30              | 3       | line
np_sdkfz234_4          | btr/np_sdkfz234_4:173              | 3       | 30              | 3       | line
np_sdkfz250_1          | btr/np_sdkfz250_11:197             | 2.5     | 30              | 2.5     | line
np_sdkfz250_10         | btr/np_sdkfz250_11:199             | 2.5     | 30              | 2.5     | line
np_sdkfz250_7          | btr/np_sdkfz250_7:160              | 2.5     | 30              | 2.5     | line
np_sdkfz250_9          | btr/np_sdkfz250_9:111              | 2.5     | 30              | 2.5     | line
np_sdkfz251_1_late     | btr/np_sdkfz251_1:132              | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_1          | btr/np_sdkfz251_1:131              | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_10         | btr/np_sdkfz251_1:162              | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_16         | btr/np_sdkfz251_1:155              | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_1w         | btr/np_sdkfz251_1:192              | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_4          | btr/np_sdkfz251_1:130              | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_17         | btr/np_sdkfz251_17:232             | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_9          | btr/np_sdkfz251_9:193              | 2.5     | 28.3            | 2.5     | line
np_sdkfz8_flak         | btr/np_sdkfz8_flak:74              | 2.5     | 30              | 2.5     | line
panhard_rom            | btr/panhard_rom:189                | 3       | 30              | 3       | line
sdkfz222               | btr/sdkfz222:130                   | 3       | 30              | 3       | line
sdkfz223               | btr/sdkfz223:113                   | 3       | 30              | 3       | line
sdkfz234_1             | btr/sdkfz234_1:161                 | 3       | 30              | 3       | line
sdkfz234_3             | btr/sdkfz234_3:168                 | 3       | 30              | 3       | line
sdkfz234_4             | btr/sdkfz234_4:185                 | 3       | 30              | 3       | line
sdkfz234_ger2          | btr/sdkfz234:186                   | 3       | 30              | 3       | line
sdkfz234               | btr/sdkfz234:186                   | 3       | 30              | 3       | line
sdkfz250_1_single      | btr/sdkfz250_1:171                 | 2.5     | 30              | 2.5     | line
sdkfz250_1             | btr/sdkfz250_1:169                 | 2.5     | 30              | 2.5     | line
sdkfz250_11            | btr/sdkfz250_11:176                | 2.5     | 30              | 2.5     | line
sdkfz251_1_stuka       | btr/sdkfz251_1_stuka:214           | 2.5     | 28.3            | 2.5     | line
sdkfz251_1_body        | btr/sdkfz251_1:182                 | 2.5     | 28.3            | no file | own def
sdkfz251_1_late_body   | btr/sdkfz251_1:183                 | 2.5     | 28.3            | no file | own def
sdkfz301wanze          | btr/sdkfz301wanze:104              | 1.5     | 16.8            | no line | own def
sdkfz7_2               | btr/sdkfz7_2:125                   | 2.5     | 27              | 2.5     | line
sdkfz7                 | btr/sdkfz7:84                      | 2.5     | 27              | 2.5     | line
sdkfz8                 | btr/sdkfz8:182                     | 2.5     | 30              | 2.5     | line
staghound_mk3          | btr/staghound_mk3:121              | 3       | 30              | 3       | line
staghound_e1           | btr/staghound:168                  | 3       | 30              | 3       | line
staghound              | btr/staghound:153                  | 3       | 30              | 3       | line
steyr_rso              | btr/steyr_rso:83                   | 1.5     | 6.4             | 1.5     | line
t20_fin                | btr/t20:206                        | 1.5     | 21.5            | 1.5     | line
t20                    | btr/t20:203                        | 1.5     | 21.5            | 1.5     | line
type93scout            | btr/type93scout:178                | 3       | 21.6            | 3       | line
zgkw303f               | btr/zgkw303f:106                   | 4       | 16.7            | no line | inh car
3ro                    | car/3ro:90                         | 4       | 24.3            | no line | inh car
as423                  | car/as423:151                      | 4       | 30              | no line | inh car
bedford_eng            | car/bedford_eng:69                 | 4       | 30              | no line | inh car
bedford_art            | car/bedford:69                     | 4       | 30              | no line | inh car
bedford_inf            | car/bedford:69                     | 4       | 30              | no line | inh car
bedford                | car/bedford:69                     | 4       | 30              | no line | inh car
blitz3_6_ger2          | car/blitz3_6:61                    | 4       | 30              | no line | inh car
blitz3_6               | car/blitz3_6:61                    | 4       | 30              | no line | inh car
blitz3_6art_ger2       | car/blitz3_6:61                    | 4       | 30              | no line | inh car
blitz3_6art            | car/blitz3_6:61                    | 4       | 30              | no line | inh car
blitz3_6inf            | car/blitz3_6:61                    | 4       | 30              | no line | inh car
blitz3_6eng            | car/blitz3_6eng:74                 | 4       | 30              | no line | inh car
blitz3_6f              | car/blitz3_6f:58                   | 4       | 30              | no line | inh car
bm13                   | car/bm13:74                        | 4       | 29.7            | no line | inh car
bm8-48                 | car/bm8-48:38                      | 4       | 30              | no line | inh car
botond                 | car/botond:84                      | 4       | 30              | no line | inh car
botond2                | car/botond:84                      | 4       | 30              | no line | inh car
dodgewc55              | car/dodgewc55:124                  | 4       | 30              | no line | inh car
fiat35_ai              | car/fiat35:76                      | 4.2     | 30              | 4.2     | line
fiat35_art             | car/fiat35:90                      | 4.2     | 30              | 4.2     | line
fiat35_bomb            | car/fiat35:87                      | 4.2     | 30              | 4.2     | line
fiat35_eng             | car/fiat35:101                     | 4.2     | 30              | 4.2     | line
fiat35_inf             | car/fiat35:93                      | 4.2     | 30              | 4.2     | line
fiat35                 | car/fiat35:91                      | 4.2     | 30              | 4.2     | line
fiataa35               | car/fiataa35:94                    | 4.2     | 30              | 4.2     | line
gaz67b                 | car/gaz67b:115                     | 4       | 30              | no line | inh car
gazaaa4m               | car/gazaaa4m:161                   | 4       | 30              | no line | inh car
gmc_eng                | car/gmc_eng:48                     | 4       | 30              | no line | inh car
gmc_art                | car/gmc:70                         | 4       | 30              | no line | inh car
gmc_inf                | car/gmc:80                         | 4       | 30              | no line | inh car
gmc                    | car/gmc:81                         | 4       | 30              | no line | inh car
k50_tractor            | car/k50_tractor:58                 | 1.5     | 2.6             | 1.5     | line
kfz15_gun              | car/kfz15:73                       | 4       | 30              | no line | inh car
kubel_mgun_34          | car/kubel_mgun:75                  | 4       | 30              | no line | inh car
kubel_mgun             | car/kubel_mgun:75                  | 4       | 30              | no line | inh car
hd                     | car/moto:2                         | 4       | 30              | no line | arg moto
m72                    | car/moto:2                         | 4       | 30              | no line | arg moto
r12_34                 | car/moto:2                         | 4       | 30              | no line | arg moto
r12_body               | car/moto:1                         | 4       | 30              | no file | arg moto
np_bm31                | car/np_bm31:71                     | 4       | 30              | no line | inh car
np_sdkfz251_1_body     | car/np_sdkfz251_1:130              | 2.5     | 28.3            | no file | own def
np_sdkfz251_10         | car/np_sdkfz251_1:158              | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_16         | car/np_sdkfz251_1:151              | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_1w         | car/np_sdkfz251_1:195              | 2.5     | 28.3            | 2.5     | line
np_sdkfz251_hun        | car/np_sdkfz251_1:131              | 2.5     | 28.3            | 2.5     | line
np_sdkfz8_body         | car/np_sdkfz8:67                   | 2.5     | 27.5            | no file | own def
np_willys50            | car/np_willysmb:88                 | 4       | 30              | no line | inh car
np_willysat            | car/np_willysmb:117                | 4       | 30              | no line | inh car
np_willysmb_50         | car/np_willysmb:86                 | 4       | 30              | no line | inh car
np_willysmb_en         | car/np_willysmb:85                 | 4       | 30              | no line | inh car
np_willysmb            | car/np_willysmb:86                 | 4       | 30              | no line | inh car
schwimmwagen           | car/schwimmwagen:82                | 4       | 30              | no line | inh car
willysmb_eng           | car/willysmb:86                    | 4       | 30              | no line | inh car
willysmb               | car/willysmb:87                    | 4       | 30              | no line | inh car
zis5                   | car/zis5:70                        | 4       | 30              | no line | inh car
zis5art                | car/zis5:70                        | 4       | 30              | no line | inh car
zis5inf                | car/zis5:70                        | 4       | 30              | no line | inh car
zis5eng                | car/zis5eng:58                     | 4       | 30              | no line | inh car
brummbar               | tank_heavy/brummbar:303            | 2       | 18.4            | 2       | line
chi-ri_2               | tank_heavy/chi-ri:220              | 3       | 17              | 3       | line
chi-ri                 | tank_heavy/chi-ri:221              | 3       | 17              | 3       | line
churchill_avre         | tank_heavy/churchill_avre:228      | 3       | 9.4             | 3       | line
churchill_crocodile    | tank_heavy/churchill_crocodile:232 | 3       | 7.6             | 3       | line
churchill_kangaroo     | tank_heavy/churchill_mk_vii:189    | 3       | 9.4             | 3       | line
churchill_mk_ix        | tank_heavy/churchill_mk_vii:2      | 3       | 8.3             | no line | arg churchill_mk_vii
churchill_mk_v_cs      | tank_heavy/churchill_mk_vii:2      | 3       | 9.4             | no line | arg churchill_mk_vii
churchill_mk_vii       | tank_heavy/churchill_mk_vii:5      | 3       | 7.6             | no line | arg churchill_mk_vii
elefant_ger2           | tank_heavy/elefant:205             | 3.5     | 12              | 3.5     | line
elefant                | tank_heavy/elefant:205             | 3.5     | 12              | 3.5     | line
ho-ri_1                | tank_heavy/ho-ri_1:174             | 3.5     | 15.9            | 3.5     | line
ho-ri                  | tank_heavy/ho-ri:168               | 3.5     | 15.9            | 3.5     | line
is1_guard              | tank_heavy/is1:297                 | 3       | 14.3            | 3       | line
is1                    | tank_heavy/is1:296                 | 3       | 14.3            | 3       | line
is122_guard            | tank_heavy/is1:287                 | 3.0     | 14.9            | 3.0     | line
is122                  | tank_heavy/is1:286                 | 3.0     | 14.9            | 3.0     | line
is2_elite              | tank_heavy/is2:263                 | 3.0     | 14.9            | 3.0     | line
is2_guard              | tank_heavy/is2:263                 | 3.0     | 14.9            | 3.0     | line
is2                    | tank_heavy/is2:263                 | 3.0     | 14.9            | 3.0     | line
isu122_guard           | tank_heavy/isu122:219              | 3       | 14.9            | 3       | line
isu122                 | tank_heavy/isu122:219              | 3       | 14.9            | 3       | line
isu152_guard           | tank_heavy/isu152:228              | 3       | 14.9            | 3       | line
isu152                 | tank_heavy/isu152:228              | 3       | 14.9            | 3       | line
jagdtiger_ger2         | tank_heavy/jagdtiger:186           | 4.0     | 14.6            | 4.0     | line
jagdtiger              | tank_heavy/jagdtiger:186           | 4.0     | 14.6            | 4.0     | line
kv1_40                 | tank_heavy/kv1_41:304              | 3.5     | 13.2            | 3.5     | line
kv1_41                 | tank_heavy/kv1_41:239              | 3.5     | 13.2            | 3.5     | line
kv1s_guard             | tank_heavy/kv1_41:231              | 3.5     | 16.2            | 3.5     | line
kv1s                   | tank_heavy/kv1_41:231              | 3.5     | 16.2            | 3.5     | line
kv8_41                 | tank_heavy/kv1_41:240              | 3.5     | 13.2            | 3.5     | line
su152                  | tank_heavy/kv1_41:107              | 3.5     | 17.3            | 3.5     | line
kv1_guard              | tank_heavy/kv1:258                 | 3.5     | 10.6            | 3.5     | line
kv1                    | tank_heavy/kv1:258                 | 3.5     | 10.6            | 3.5     | line
kv2                    | tank_heavy/kv2:218                 | 4       | 9.4             | 4       | line
kv85_guard             | tank_heavy/kv85:242                | 4       | 15.1            | 4       | line
kv85                   | tank_heavy/kv85:241                | 4       | 15.1            | 4       | line
m26_pershing_vet       | tank_heavy/m26_pershing:249        | 3       | 26.7            | 3       | line
m26_pershing           | tank_heavy/m26_pershing:249        | 3       | 26.7            | 3       | line
m26e4_ace              | tank_heavy/m26e4:315               | 3       | 14.7            | 3       | line
m26e4                  | tank_heavy/m26e4:315               | 3       | 14.7            | 3       | line
pz6bh_ace              | tank_heavy/pz6bh_vet:172           | 4.0     | 21.2            | 4.0     | line
pz6bh_vet              | tank_heavy/pz6bh_vet:172           | 4.0     | 21.2            | 4.0     | line
pz6bh_body             | tank_heavy/pz6bh:216               | 4.0     | 21.2            | no file | own def
pz6bh_ger2             | tank_heavy/pz6bh:220               | 4.0     | 21.2            | 4.0     | line
pz6e_ace               | tank_heavy/pz6e_ace:259            | 3.5     | 14.3            | 3.5     | line
pz6e_ger2              | tank_heavy/pz6e:259                | 3.5     | 14.3            | 3.5     | line
pz6e_hun_vet           | tank_heavy/pz6e:164                | 3       | 14.3            | 3       | line
pz6e_hun               | tank_heavy/pz6e:164                | 3       | 14.3            | 3       | line
pz6e_hungarian         | tank_heavy/pz6e:260                | 3.5     | 14.3            | 3.5     | line
pz6e                   | tank_heavy/pz6e:259                | 3.5     | 14.3            | 3.5     | line
pz6h                   | tank_heavy/pz6h:196                | 3.5     | 21.8            | 3.5     | line
pzkpfw756              | tank_heavy/pzkpfw756:195           | 3.5     | 13.2            | 3.5     | line
sdkfz182b              | tank_heavy/sdkfz182b:179           | 4.0     | 20.6            | 4.0     | line
sturmtiger             | tank_heavy/sturmtiger:200          | 3       | 16.1            | 3       | line
veteran_tiger          | tank_heavy/veteran_tiger:260       | 3.5     | 14.3            | 3.5     | line
bm_8_24                | tank_light/bm_8_24:114             | 2       | 19.8            | 2       | line
bt42                   | tank_light/bt42:129                | 2.5     | 20              | 2.5     | line
bt5                    | tank_light/bt5:138                 | 2.5     | 19.6            | 2.5     | line
bt7_35                 | tank_light/bt7:148                 | 2.5     | 19.6            | 2.5     | line
bt7_35k                | tank_light/bt7:148                 | 2.5     | 19.6            | 2.5     | line
bt7_37_0               | tank_light/bt7:148                 | 2.5     | 19.6            | 2.5     | line
bt7_37_1               | tank_light/bt7:156                 | 2.5     | 19.6            | 2.5     | line
bt7a                   | tank_light/bt7a:166                | 2.5     | 18.9            | 2.5     | line
chi-ha57               | tank_light/chi-ha57:255            | 2.5     | 15.6            | 2.5     | line
grille                 | tank_light/grille:153              | 2       | 13.2            | 2       | line
ha-go                  | tank_light/ha-go:188               | 2.5     | 17              | 2.5     | line
ho-ni_3                | tank_light/ho-ni_3:179             | 2.5     | 17.5            | 2.5     | line
ho-ni1                 | tank_light/ho-ni:92                | 2.5     | 15.9            | 2.5     | line
ho-ni2                 | tank_light/ho-ni:100               | 2.5     | 16.7            | 2.5     | line
ho-ro                  | tank_light/ho-ro:108               | 2       | 17.1            | 2       | line
ke-nu                  | tank_light/ke-nu:190               | 2.5     | 15.1            | 2.5     | line
l335                   | tank_light/l335:142                | 2       | 16.2            | 2       | line
l335c                  | tank_light/l335c:135               | 2       | 16.2            | 2       | line
l35lf                  | tank_light/L35Lf:157               | 2       | 16.2            | 2       | line
lvt4                   | tank_light/lvt4:232                | 2.5     | 12.1            | 2.5     | line
m15_contraereo         | tank_light/m15_contraereo:142      | 2       | 16.8            | 2       | line
m18                    | tank_light/m18:211                 | 2.5     | 30              | 2.5     | line
m24                    | tank_light/m24:182                 | 2.5     | 30              | 2.5     | line
m3stuart_e_body        | tank_light/m3stuart_early:141      | 2       | 21.9            | no file | own def
m5a1_eng               | tank_light/m5a1:232                | 2       | 28.8            | 2       | line
m5a1                   | tank_light/m5a1:233                | 2       | 28.8            | 2       | line
m8                     | tank_light/m8:193                  | 2.5     | 29.6            | 2.5     | line
marder_3h              | tank_light/marder_3h:186           | 2       | 21.1            | 2       | line
marder_3m_body         | tank_light/marder_3m:178           | 2       | 15.9            | no file | own def
matildamk1             | tank_light/matildamk1:131          | 2       | 4.9             | 2       | line
mk7                    | tank_light/mk7:182                 | 3       | 24.2            | 3       | line
nimrod                 | tank_light/nimrod:137              | 2       | 21              | 2       | line
P40                    | tank_light/p40:132                 | 2       | 15.4            | 2       | line
pz1_ger2               | tank_light/pz1:152                 | 2.09    | 15.5            | 2.09    | line
pz1                    | tank_light/pz1:148                 | 2.09    | 15.5            | 2.09    | line
pz1b_ger2              | tank_light/pz1b:173                | 2       | 15.1            | 2       | line
pz1b                   | tank_light/pz1b:173                | 2       | 15.1            | 2       | line
pz2f                   | tank_light/pz2f:163                | 2       | 15.1            | 2       | line
pz2l                   | tank_light/pz2l:208                | 2       | 29              | 2       | line
pzkpfw38t_aufk         | tank_light/pzkpfw38t_aufk:158      | 2       | 15.9            | 2       | line
pzkpfw38t_b            | tank_light/pzkpfw38t_b:135         | 2       | 16.9            | 2       | line
sdkfz303               | tank_light/sdkfz303:83             | 1       | 6.5             | no line | inh tank_unarmed
chi-ha120              | tank_light/shinhoto:107            | 2.5     | 16.3            | 2.5     | line
chi-ha47               | tank_light/shinhoto:127            | 2.5     | 16.3            | 2.5     | line
ss-d                   | tank_light/ss-d:210                | 2.5     | 15.2            | 2.5     | line
ss-ki_body             | tank_light/ss-d:193                | 2.5     | 15.2            | no file | own def
su76_guard             | tank_light/su76:191                | 2.5     | 11.3            | 2.5     | line
su76                   | tank_light/su76:191                | 2.5     | 11.3            | 2.5     | line
t26                    | tank_light/t26:142                 | 2       | 12.5            | 2       | line
t60                    | tank_light/t60:174                 | 2       | 19.8            | 2       | line
t70_guard              | tank_light/t70:165                 | 2       | 17              | 2       | line
t70                    | tank_light/t70:165                 | 2       | 17              | 2       | line
tacam_r2               | tank_light/tacam_r2:168            | 3       | 11.3            | 3       | line
tacam_t60              | tank_light/tacam_t60:89            | 3       | 22.2            | 3       | line
toldi1_rocket          | tank_light/toldi1:119              | 2       | 18.9            | 2       | line
toldi1                 | tank_light/toldi1:120              | 2       | 18.9            | 2       | line
toldi2                 | tank_light/toldi2:122              | 2       | 17.7            | 2       | line
wespe_ger2             | tank_light/wespe:213               | 2       | 15.4            | 2       | line
wespe                  | tank_light/wespe:213               | 2       | 15.4            | 2       | line
zis_30                 | tank_light/zis30:203               | 1.5     | 15.7            | 1.5     | line
achilles_elite_gun     | tank_medium/achilles:244           | 2.5     | 22.1            | 2.5     | line
achilles               | tank_medium/achilles:245           | 2.5     | 22.1            | 2.5     | line
archer                 | tank_medium/archer:197             | 2       | 12.1            | 2       | line
brummbar_early         | tank_medium/brummbar_early:148     | 2       | 18.4            | 2       | line
challenger_a30_43      | tank_medium/challenger_a30:110     | 3       | 19.3            | 3       | line
challenger_a30         | tank_medium/challenger_a30:110     | 3       | 19.3            | 3       | line
chi-he                 | tank_medium/chi-he:126             | 2.5     | 17              | 2.5     | line
chi-nu                 | tank_medium/chi-nu:180             | 2.5     | 14.7            | 2.5     | line
chi-to_2               | tank_medium/chi-to:103             | 3       | 18.5            | 3       | line
chi-to                 | tank_medium/chi-to:105             | 3       | 18.5            | 3       | line
cometa34_elite_gun     | tank_medium/cometa34:251           | 2.5     | 19.3            | 2.5     | line
cometa34               | tank_medium/cometa34:251           | 2.5     | 19.3            | 2.5     | line
cromwell_mk_vi         | tank_medium/cromwell_mk_vi:304     | 3       | 24.2            | 3       | line
cromwell_mk_viii       | tank_medium/cromwell_mk_vi:307     | 3       | 19.3            | 3       | line
cromwell_mk_iv         | tank_medium/cromwell_mk_vii:312    | 3       | 24.2            | 3       | line
cromwell_mk_vii        | tank_medium/cromwell_mk_vii:310    | 3       | 19.3            | 3       | line
crusaderaa1            | tank_medium/crusaderaa1:202        | 2.5     | 16.2            | 2.5     | line
crusaderaa2            | tank_medium/crusaderaa2:184        | 2.5     | 16.2            | 2.5     | line
crusaderi              | tank_medium/crusaderi:221          | 2.5     | 15.9            | 2.5     | line
crusaderics            | tank_medium/crusaderi:221          | 2.5     | 15.9            | 2.5     | line
crusaderii             | tank_medium/crusaderi:199          | 2.5     | 15.9            | 2.5     | line
grant_m3_body          | tank_medium/grant_m3:223           | 2.5     | 14.7            | no file | own def
hetzer_ger2            | tank_medium/hetzer_ger2:191        | 3       | 21.4            | 3       | line
flammpz38              | tank_medium/hetzer:173             | 3       | 21.4            | 3       | line
hetzer_body            | tank_medium/hetzer:164             | 3       | 21.4            | no file | own def
ho-i                   | tank_medium/ho-i:177               | 2       | 16.6            | 2       | line
hummel                 | tank_medium/hummel:177             | 2       | 17.2            | 2       | line
jagdpanther_body       | tank_medium/jagdpanther:183        | 3       | 17.4            | no file | own def
jagdpanther_vet        | tank_medium/jagdpanther:191        | 3       | 17.4            | 3       | line
jagdpanzer_iv_l48_body | tank_medium/jagdpanzer_iv_l48:139  | 2       | 18              | no file | own def
jagdpanzer_iv_ss       | tank_medium/jagdpanzer_iv:221      | 2       | 14.4            | 2       | line
jagdpanzer_iv_vet      | tank_medium/jagdpanzer_iv:221      | 2       | 14.4            | 2       | line
jagdpanzer_iv          | tank_medium/jagdpanzer_iv:221      | 2       | 14.4            | 2       | line
kblitz                 | tank_medium/kblitz:144             | 2       | 15.3            | 2       | line
m10wolverine_42        | tank_medium/m10wolverine:251       | 2.5     | 22.7            | 2.5     | line
m10wolverine_eng       | tank_medium/m10wolverine:240       | 2.5     | 22.7            | 2.5     | line
m10wolverine           | tank_medium/m10wolverine:242       | 2.5     | 22.7            | 2.5     | line
m1139                  | tank_medium/m1139:114              | 2       | 13.4            | 2       | line
m12gmc_vet             | tank_medium/m12gmc:196             | 2.5     | 16.4            | 2.5     | line
m12gmc                 | tank_medium/m12gmc:196             | 2.5     | 16.4            | 2.5     | line
m149_vet               | tank_medium/m149:116               | 2       | 14.7            | 2       | line
m149                   | tank_medium/m149:116               | 2       | 14.7            | 2       | line
m19                    | tank_medium/m19:179                | 2.5     | 29.4            | 2.5     | line
m36_vet                | tank_medium/m36:235                | 3       | 18.1            | 3       | line
m36                    | tank_medium/m36:235                | 3       | 18.1            | 3       | line
m3grant                | tank_medium/m3grant:186            | 2.5     | 14.7            | 2.5     | line
m4sherman              | tank_medium/m4:180                 | 2.5     | 14.7            | 2.5     | line
m4a1_76w_eng           | tank_medium/m4a1_76w_eng:180       | 2.5     | 15              | 2.5     | line
m4a1_76w               | tank_medium/m4a1_76w:183           | 2.5     | 15              | 2.5     | line
m4a1_eng               | tank_medium/m4a1_eng:178           | 2.5     | 14.7            | 2.5     | line
m4a1                   | tank_medium/m4a1:180               | 2.5     | 14.7            | 2.5     | line
m4a2_76w               | tank_medium/m4a2:175               | 2.5     | 21.6            | 2.5     | line
m4a2                   | tank_medium/m4a2:167               | 2.5     | 21.6            | 2.5     | line
m4a3_105               | tank_medium/m4a3_105:220           | 2.5     | 15.9            | 2.5     | line
m36b1                  | tank_medium/m4a3_75:219            | 2.5     | 15.9            | 2.5     | line
m4a3_75                | tank_medium/m4a3_75:220            | 2.5     | 15.9            | 2.5     | line
m4a3_zippo             | tank_medium/m4a3_zippo:225         | 2.5     | 15.9            | 2.5     | line
m4a3c                  | tank_medium/m4a3c:248              | 2.5     | 15.9            | 2.5     | line
m4a3e2_jumbo_76_vet    | tank_medium/m4a3e2_jumbo_76:233    | 2.5     | 13.2            | 2.5     | line
m4a3e2_jumbo_76        | tank_medium/m4a3e2_jumbo_76:217    | 2.5     | 13.2            | 2.5     | line
m4a3e2_jumbo           | tank_medium/m4a3e2_jumbo:216       | 2.5     | 13.2            | 2.5     | line
m4a3e8_fury            | tank_medium/m4a3e8_fury:208        | 2.5     | 15.9            | 2.5     | line
m4a3e8                 | tank_medium/m4a3e8:228             | 2.5     | 15.9            | 2.5     | line
m4a3m_eng_single       | tank_medium/m4a3m:154              | 2.5     | 15.9            | 2.5     | line
m4a3m_eng              | tank_medium/m4a3m:156              | 2.5     | 15.9            | 2.5     | line
m4a3m                  | tank_medium/m4a3m:155              | 2.5     | 15.9            | 2.5     | line
m4a4_firefly_elite_gun | tank_medium/m4a4_firefly:235       | 2.5     | 15.1            | 2.5     | line
m4a4_firefly_tulip     | tank_medium/m4a4_firefly:213       | 2.5     | 15.1            | 2.5     | line
m4a4_firefly_vet       | tank_medium/m4a4_firefly:235       | 2.5     | 15.1            | 2.5     | line
m4a4_firefly           | tank_medium/m4a4_firefly:235       | 2.5     | 15.1            | 2.5     | line
m4a4_tulip             | tank_medium/m4a4_tulip:242         | 2.5     | 15.1            | 2.5     | line
m4a4                   | tank_medium/m4a4:225               | 2.5     | 15.1            | 2.5     | line
m7_eng                 | tank_medium/m7:222                 | 2.5     | 16.4            | 2.5     | line
m7                     | tank_medium/m7:223                 | 2.5     | 16.4            | 2.5     | line
m7518                  | tank_medium/m7518:126              | 2       | 14.3            | 2       | line
m9053_vet              | tank_medium/m9053:113              | 2       | 10.5            | 2       | line
m9053                  | tank_medium/m9053:112              | 2       | 10.5            | 2       | line
mk2a                   | tank_medium/mk2a:278               | 2.5     | 10.1            | 2.5     | line
mk3                    | tank_medium/mk3:231                | 2.5     | 9.2             | 2.5     | line
mk4_42                 | tank_medium/mk4:180                | 2       | 9.4             | 2       | line
mk4                    | tank_medium/mk4:181                | 2       | 9.4             | 2       | line
mk6_42                 | tank_medium/mk6:192                | 2.5     | 16.2            | 2.5     | line
mk6                    | tank_medium/mk6:193                | 2.5     | 16.2            | 2.5     | line
nashorn_body           | tank_medium/nashorn:174            | 2       | 15.7            | no file | own def
nashorn_ger2           | tank_medium/nashorn:175            | 2       | 15.7            | 2       | line
ostwind_ger2           | tank_medium/ostwind:189            | 2       | 14.6            | 2       | line
ostwind                | tank_medium/ostwind:189            | 2       | 14.6            | 2       | line
pz3_ger2               | tank_medium/pz3:210                | 2       | 15.1            | 2       | line
pz3_l                  | tank_medium/pz3:177                | 2       | 15.1            | 2       | line
pz3                    | tank_medium/pz3:210                | 2       | 15.1            | 2       | line
pz3j                   | tank_medium/pz3:164                | 2       | 15.1            | 2       | line
pz3e                   | tank_medium/pz3f:152               | 2       | 15.1            | 2       | line
pz3f_ger2              | tank_medium/pz3f:152               | 2       | 15.1            | 2       | line
pz3f                   | tank_medium/pz3f:154               | 2       | 15.1            | 2       | line
pz3_m_body             | tank_medium/pz3n:197               | 2       | 15.1            | no file | own def
pz3_m_flamer           | tank_medium/pz3n:201               | 2       | 15.1            | 2       | line
pz3n_42                | tank_medium/pz3n:239               | 2       | 15.1            | 2       | line
pz3n_body              | tank_medium/pz3n:235               | 2       | 15.1            | no file | own def
pz4d                   | tank_medium/pz4f:155               | 2       | 15.9            | 2       | line
pz4e                   | tank_medium/pz4f:171               | 2       | 15.9            | 2       | line
pz4f                   | tank_medium/pz4f:155               | 2       | 16.2            | 2       | line
pz4g_42                | tank_medium/pz4g:230               | 2       | 15.4            | 2       | line
pz4g_ger2              | tank_medium/pz4g:229               | 2       | 15.4            | 2       | line
pz4g                   | tank_medium/pz4g:230               | 2       | 15.4            | 2       | line
pz4h_ger2              | tank_medium/pz4h:262               | 2       | 15.3            | 2       | line
pz4h_vet               | tank_medium/pz4h:263               | 2       | 15.3            | 2       | line
pz4h                   | tank_medium/pz4h:263               | 2       | 15.3            | 2       | line
pz4j_vet               | tank_medium/pz4h:194               | 2       | 14.6            | 2       | line
pz4j                   | tank_medium/pz4h:194               | 2       | 14.6            | 2       | line
pz5d                   | tank_medium/pz5d:198               | 3       | 23.6            | 3       | line
panther5g_hungarian    | tank_medium/pz5g_veteran:235       | 3       | 17.4            | 3       | line
pz5g_ace               | tank_medium/pz5g_veteran:233       | 3       | 17.4            | 3       | line
pz5g_veteran           | tank_medium/pz5g_veteran:233       | 3       | 17.4            | 3       | line
pz5a                   | tank_medium/pz5g:188               | 3       | 17.4            | 3       | line
pz5g_ger2              | tank_medium/pz5g:227               | 3       | 17.4            | 3       | line
pz5g                   | tank_medium/pz5g:227               | 3       | 17.4            | 3       | line
sdkfz138_1             | tank_medium/sdkfz138_1:187         | 2       | 13.2            | 2       | line
sig33b                 | tank_medium/sig33b:98              | 2       | 7.6             | 2       | line
stug3e                 | tank_medium/stug3e:108             | 2       | 15.1            | 2       | line
stug3f_8               | tank_medium/stug3f_8:154           | 2       | 15.1            | 2       | line
stug3f                 | tank_medium/stug3f:131             | 2       | 15.1            | 2       | line
stug3g_ace             | tank_medium/stug3g_ace:286         | 2       | 15.7            | 2       | line
stug3g_vet             | tank_medium/stug3g:286             | 2       | 15.7            | 2       | line
stug3g                 | tank_medium/stug3g:286             | 2       | 15.7            | 2       | line
stug4g_vet             | tank_medium/stug4g:207             | 2       | 15.1            | 2       | line
stug4g                 | tank_medium/stug4g:209             | 2       | 15.1            | 2       | line
stuh42_vet             | tank_medium/stuh42:277             | 2       | 15.7            | 2       | line
stuh42                 | tank_medium/stuh42:277             | 2       | 15.7            | 2       | line
su100_guard            | tank_medium/su100:211              | 1.5     | 18.1            | 1.5     | line
su100                  | tank_medium/su100:212              | 1.5     | 18.1            | 1.5     | line
su122                  | tank_medium/su122:185              | 1.5     | 23.1            | 1.5     | line
su85_guard             | tank_medium/su85:200               | 1.5     | 22.1            | 1.5     | line
su85                   | tank_medium/su85:199               | 1.5     | 22.1            | 1.5     | line
t34_0                  | tank_medium/t34_0:232              | 1.5     | 22.2            | 1.5     | line
t34_1                  | tank_medium/t34_1:234              | 1.5     | 20.4            | 1.5     | line
t34_2_ger              | tank_medium/t34_2_ger:263          | 1.5     | 21.2            | 1.5     | line
ot34_2                 | tank_medium/t34_2:169              | 1.5     | 21.2            | 1.5     | line
t34_2_guard            | tank_medium/t34_2:266              | 1.5     | 21.2            | 1.5     | line
t34_2                  | tank_medium/t34_2:266              | 1.5     | 21.2            | 1.5     | line
t34_3_43               | tank_medium/t34_3_43:151           | 1.5     | 22.2            | 1.5     | line
t34_3_fin_vet          | tank_medium/t34_3_fin:148          | 2.5     | 22.2            | 2.5     | line
t34_3_fin              | tank_medium/t34_3_fin:149          | 2.5     | 22.2            | 2.5     | line
t34_3_ger2             | tank_medium/t34_3_ger2:230         | 1.5     | 22.2            | 1.5     | line
ot_t34_3               | tank_medium/t34_3:230              | 1.5     | 22.2            | 1.5     | line
t34_3_elite            | tank_medium/t34_3:161              | 1.5     | 22.2            | 1.5     | line
t34_3_guard            | tank_medium/t34_3:229              | 1.5     | 22.2            | 1.5     | line
t34_3                  | tank_medium/t34_3:230              | 1.5     | 22.2            | 1.5     | line
t34_41                 | tank_medium/t34_41:167             | 1.5     | 20.4            | 1.5     | line
t34_42                 | tank_medium/t34_42:167             | 1.5     | 21.2            | 1.5     | line
t34_42m                | tank_medium/t34_42:167             | 1.5     | 21.2            | 1.5     | line
t34m_body              | tank_medium/t34m:124               | 1.5     | 20.4            | no file | own def
turan1_44              | tank_medium/turan1:157             | 2.5     | 18.9            | 2.5     | line
turan1                 | tank_medium/turan1:139             | 2       | 18.9            | 2       | line
turan2_vet             | tank_medium/turan2:147             | 2.5     | 20.2            | 2.5     | line
turan2                 | tank_medium/turan2:148             | 2       | 20.2            | 2       | line
turan3_vet             | tank_medium/turan3:170             | 2       | 20.3            | 2       | line
turan3                 | tank_medium/turan3:170             | 2       | 20.3            | 2       | line
welberwind             | tank_medium/welberwind:189         | 2       | 14.9            | 2       | line
zrinyi1                | tank_medium/zrinyi1:119            | 2       | 16.4            | 2       | line
zrinyi2                | tank_medium/zrinyi2:120            | 2       | 18.9            | 2       | line

## StopTime approximated (24)

Units not in 1.30.10. Value written only because it is lower than the current one. Source = 1.30.10 unit
used (its effective value), or the class median. Start = git Start state (these files are new since then).

unit             | file                        | approx | new (commented) | Start
-----------------|-----------------------------|--------|-----------------|--------
mk2daimler_43    | btr/mk2daimler:164          | 2.5    | 30              | no file
mk2daimler_lj    | btr/mk2daimler:164          | 2.5    | 30              | no file
blitz3_6eng_ger2 | car/blitz3_6eng:38          | 4      | 30              | no file
blitz3_6m        | car/blitz3_6m:47            | 4      | 20.5            | no file
dodge            | car/dodge:65                | 4      | 30              | no file
gaz67            | car/gaz67:56                | 4      | 30              | no file
gmc_cckw         | car/gmc_cckw:66             | 4      | 30              | no file
gmc_fuel         | car/gmc_fuel:47             | 4      | 30              | no file
kfz15            | car/kfz15:51                | 4      | 30              | no file
kubel            | car/kubel:72                | 4      | 30              | no file
willysat         | car/willysat:69             | 4      | 30              | no file
black_prince     | tank_heavy/black_prince:135 | 3      | 6.7             | no file
centurion        | tank_heavy/centurion:134    | 3      | 13.1            | no file
is2_44           | tank_heavy/is2:266          | 3.0    | 14.9            | no file
is2_elite_44     | tank_heavy/is2:266          | 3.0    | 14.9            | no file
is2_guard_44     | tank_heavy/is2:266          | 3.0    | 14.9            | no file
isu122_44        | tank_heavy/isu122:222       | 3      | 14.9            | no file
isu122_guard_44  | tank_heavy/isu122:222       | 3      | 14.9            | no file
kv1s_42          | tank_heavy/kv1_41:234       | 3.5    | 16.2            | no file
kv1_42           | tank_heavy/kv1:261          | 3.5    | 10.6            | no file
mk7_43           | tank_light/mk7:185          | 3      | 24.2            | no file
zsu37            | tank_light/zsu37:170        | 2.5    | 11.3            | no file
bishop           | tank_medium/bishop:86       | 2.5    | 9.4             | no file
mk3_43           | tank_medium/mk3:234         | 2.5    | 9.2             | no file

Sources:
- mk2daimler_43: mk2daimler.def
- mk2daimler_lj: mk2daimler.def
- blitz3_6eng_ger2: blitz3_6eng.def (inherited from properties/car.ext)
- blitz3_6m: blitz3_6.def (inherited from properties/car.ext)
- dodge: dodgewc55.def (inherited from properties/car.ext)
- gaz67: gaz67b.def (inherited from properties/car.ext)
- gmc_cckw: gmc.def (inherited from properties/car.ext)
- gmc_fuel: gmc.def (inherited from properties/car.ext)
- kfz15: kfz15_gun.def (inherited from properties/car.ext)
- kubel: kubel_mgun.def (inherited from properties/car.ext)
- willysat: np_willysat.def (inherited from properties/car.ext)
- black_prince: churchill_mk_vii.inc (same Churchill hull family)
- centurion: tank_heavy class median ratio 0.22 (43 restored heavies near 13.1 s): 13.1 x 0.22 = 2.9, rounded
- is2_44: is2.def
- is2_elite_44: is2_elite.def
- is2_guard_44: is2_guard.def
- isu122_44: isu122.def
- isu122_guard_44: isu122_guard.def
- kv1s_42: kv1s.def
- kv1_42: kv1.def
- mk7_43: mk7.def
- zsu37: su76.def (SU-76M chassis)
- bishop: mk3.def (Valentine chassis)
- mk3_43: mk3.def

centurion: no variant in 1.30.10; tank_heavy median ratio 1.30.10 / current = 0.22 over the 43 restored
heavies whose current StopTime was within 30 percent of 13.1 s; 13.1 x 0.22 = 2.9, rounded to the 0.5 s
steps of 1.30.10 = 3. black_prince uses the Churchill value (same hull family), zsu37 the SU-76 (SU-76M
chassis), bishop the Valentine Mk III (mk3). Car class units: every 1.30.10 car inherited 4 s from car.ext.

## Left alone (29)

unit                         | file                           | now       | 1.30.10  | reason
-----------------------------|--------------------------------|-----------|----------|--------------------------------
airborne_spawner_m1_57mm     | airdrop/airborne_spawner:211   | 0.01      | 0.01     | equal
airborne_spawner_m8_howitzer | airdrop/airborne_spawner:211   | 0.01      | 0.01     | equal
airborne_spawner             | airdrop/airborne_spawner:211   | 0.01      | 0.01     | equal
ab41                         | btr/ab41:105                   | 3         | 3        | equal
gun_carrier_3_inch           | btr/gun_carrier_3_inch:134     | 1.5       | 1.5      | equal
sdkfz232                     | btr/sdkfz232:117               | 3         | 3 approx | new unit; approx 3 not lower
sdkfz301wanze                | btr/sdkfz301wanze:97           | 1.5       | 1.5      | equal; line 104 overrides
universal_carrier_ptrs       | btr/universal_carrier:181      | 1.5       | 1.5      | equal
universal_carrier            | btr/universal_carrier:181      | 1.5       | 1.5      | equal
wasp                         | btr/universal_carrier:114      | 1.5       | 1.5      | equal
203b4                        | cannon/203b4:115               | 1         | 1        | equal
280br5                       | cannon/203b4:96                | 1         | 1        | equal
karlthor                     | cannon/karlthor:116            | 4         | 4        | equal
fiat626_art                  | car/fiat626:170                | 4.2       | 4.2      | equal
fiat626_inf                  | car/fiat626:174                | 4.2       | 4.2      | equal
fiat626                      | car/fiat626:81                 | 4.2       | 4.2      | equal
guzzi-sa500                  | car/guzzi-sa500:71             | 4         | 4        | equal
moto                         | car/moto:61                    | %stoptime | 4        | parameter; set on include lines
type97                       | car/moto:2                     | 4         | 4        | equal (moto.inc 1.30.10)
guzzi-sa500                  | car/x/guzzi-sa500_x:69         | 4         | 4        | equal
guzzi-sa500                  | car/x/guzzi-sa500_xx:70        | 4         | 4        | equal
84_smoke_off_map             | off_map/84_smoke_off_map:214   | 0.01      | 0.01     | equal
churchill_mk_vii             | tank_heavy/churchill_mk_vii:86 | %stoptime | 3        | parameter; set on include lines
armoredcar                   | properties:160                 | 4         | 4        | equal
cannon_armor                 | properties:94                  | 0.2       | 0.2      | equal
car                          | properties:121                 | 4         | 4        | equal
car1                         | properties:122                 | 4         | 4        | equal
spawner                      | properties:111                 | 1.5       | 1.5      | equal
tank_unarmed                 | properties:571                 | 1         | 1        | equal

## Checks after the edit

- 426 files changed, 426 lines changed, each one the planned StopTime line (diff against the backup over all
  23702 text files of entity + properties); line counts, CRLF counts and brace / bracket balance unchanged;
  0 apostrophes added; 0 StartTime differences; binary files unchanged in size.
- re-parse: all 455 StopTime lines hold the planned value; 0 lines differ from the same-line 1.30.10 value
  except the two %stoptime parameter lines, whose values now come from the include lines (4 and 3).
- tools/check --fast and sdllint on 10 edited defs, before vs after: identical findings, none new.
- robz shrapnel canister (not touched): 35 files carry a StopTime and all 35 now differ from the mod.

## Side effects [I] (read only, nothing changed)

- The engine pull is sa / gear share with sa = MaxSpeed / StartTime + MaxSpeed / StopTime, and StopTime is also
  the coasting and over-speed slow-down (robz-gearboxes-and-slopes.md, section 3 and 5). StartTime of
  2026-12-04 was set together with the long StopTime; with StopTime about 6 to 8 times shorter again, top-gear
  acceleration stays MaxSpeed / StartTime, but low-gear pull, climbing and hold speeds on grades rise well
  above the figures in that note, and vehicles coast to a stop much faster. Needs an in-game test [T].
- resource/set/interaction_entity/robz_crash.inc does not read StopTime (no match); its speed bands use
  closing speed, so only the faster coasting stop changes how often a band is reached.


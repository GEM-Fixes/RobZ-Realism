# RobZ: cannon traverse, every cannon holds a fixed arc (2026-11-28)

What this is: the rule, how the engine decides whether a cannon turns in place, the survey of every cannon def of the mod, and the 20 defs changed for it. Undo tag cannonarc-20261128. Tags: [V] read from the files or the engine code, [I] inferred, [T] needs a test in the game. Nothing was run in the game: every behaviour below is code read, not run in the game.

## The rule

Owner, 2026-11-28: "No 'cannon' should rotate in place on its own, it should hold a fixed arc. Adapt from related weapons."
Read as: in fire mode the carriage (wheels, trail, base) never turns under the aim. The gun lays only inside a fixed arc; past it the crew re-lays the gun (move mode, then fire mode again). A mount that turns 360 deg on a carriage that stays put (AA guns, MG stands) is a fixed carriage and is allowed.

## How the engine decides [V, code read, not run in the game]

- `rotate_bone "x"` names the cannon's rotate bone, default `basis` (game/entity/eCannonExtender.cpp:163, :715). `rotate_ik_Limit N` (degrees) is read at :221.
- Entering fire mode (EnterMode, :582-597): with no `rotate_ik_Limit` the rotate bone's limits are cleared (free, 360 deg); with N it gets -N..+N. The model's and the def's own limits on that bone do not count in fire mode. A rotate bone that is not revolute is left alone.
- Going to move mode (SetMode case 1, :72-95): the rotate bone is put back to rest and the whole unit is turned by the same angle, then the bone is locked at 0..0. So a gun laid inside its arc keeps pointing where it was laid when the crew picks it up.
- Past the arc: the aim state is 7 when the place has `{Rotate}` (game/entity/eWeaponPlace.cpp:222) and the model's first bone, if it is revolute, could not reach its wanted angle (game/entity/eWeapon.h:262, game/entity/eWeaponAimer.cpp:246, :352, :541). The look-at / attack order then switches the cannon to move mode, the crew turns it toward the target, and it goes back to fire mode (game/entity/eOrderLookAt.cpp:128-139, :86-99). The crew must be able to take the move seats (`move {workers}`, default driver1 driver2; CanSwitchMode :414).
- `(mod "mp" ...)` is read only in a multiplayer match (not coop, not single player): game/multiplayer/mp_game.cpp:659-661.

## What the mod does today (before this change)

- Field guns, AT guns, howitzers: `basis` + a `turret` with limits, and `(mod "mp" {rotate_ik_Limit 0})`: carriage locked in multiplayer, free in single player and coop. Same in the stock game (stock sfh18.def has the same line). Howitzers use turret +-10 deg, the heavy BL 7.2 inch and Long Tom +-8 deg.
- Small guns whose model has only `basis`: 7.5 cm leIG 18 and Skoda 75 mm mountain gun `(mod "mp" {rotate_ik_Limit 12})`, Type 41 mountain gun 15 deg: the basis itself is the arc.
- Mortars (folder `-vehicle/mortars`): `basis` is a plain bone (a joint held at 0 deg since 2026-12-25), the `turret` holds +-25 deg in every mode. AA guns: plain `basis`, MG stands: a joint held at 0 deg (some plain before 2026-12-25), turret 360 deg or MG +-60 deg (`{rotate_ik_Limit 0}` in every mode on the MG stands).

## Changed: 20 defs

| gun (def)                                                                             | related gun used                               | arc old -> new                                             | arc taken from                                                                   |
|---------------------------------------------------------------------------------------|------------------------------------------------|------------------------------------------------------------|----------------------------------------------------------------------------------|
| morser18/morser18.def, morser18/17cm_kanone.def                                       | 15 cm sFH 18, 10.5 cm leFH 18                  | basis free -> basis +-10 deg (mp); `{Rotate}` on place gun | related setup (turret +-10)                                                      |
| pdr25/pdr25.def, pdr25/pdr25_vet.def                                                  | sFH 18, leFH 18, M2A1, M114, BL 6 inch         | turret free -> turret +-10 deg (mp)                        | related setup (+-10)                                                             |
| land_mattress/land_mattress.def                                                       | Raketenwerfer 43, Type 4 20 cm, Nebelwerfer 41 | basis free -> basis +-30 deg (mp); `{Rotate}` on place gun | related setup: 2 of 3 at +-30 (Nebelwerfer 41 +-27); real traverse not found [I] |
| nebelwerfer41/nebelwerfer41.def, nebelwerfer41_2.def                                  | German field guns                              | basis free -> locked (mp), turret +-27 deg                 | own turret                                                                       |
| raketenwerfer/raketenwerfer.def                                                       | German field guns                              | basis free -> locked (mp), turret +-30 deg                 | own turret                                                                       |
| nebelwerfer42/nebelwerfer42.def, swg41/swg41.def                                      | Nebelwerfer 41                                 | basis free -> basis +-27 deg (mp)                          | related setup                                                                    |
| type4_200mm/type4_200mm.def, type4_200mm_elite.def                                    | Raketenwerfer 43                               | basis free in fire mode -> +-30 deg (mp)                   | the def's own basis limits -30 30                                                |
| Brixia45/brixia45.def                                                                 | the mod's mortars                              | TAKEN BACK: basis free again (360 deg), see below          | owner: light mortars can rotate 360                                              |
| bofors/bofors.def, 37mm_flak_36/37mm_flak_36.def, 20mm_breda_1935/20mm_breda_1935.def | 2 cm Flak 38, 61-K, 8.8 cm Flak                | basis free -> locked (every mode), mount 360 deg           | related setup (fixed carriage)                                                   |
| flak38_wheeled/flak38_wheeled.def, type2_20mm/type2_20mm.def                          | same                                           | basis free -> locked (every mode), turret +-30 deg         | own model turret                                                                 |
| solothurn_hun/solothurn_hun.def, 37mm_bofors/37mm_bofors.def                          | PaK 36, PaK 38, PaK 40                         | basis free -> locked (mp), turret +-20 / +-25 deg          | own turret                                                                       |

All changes are def lines in the cannon extender (and three `{Rotate}` lines); no model changed. Each line carries the comment `; cannonarc-20261128`.

## How the player turns a gun past its arc

As on every other gun of the mod: order the crew to move the gun (move mode, the crew takes the push seats), turn it with the move / rotate order, and let it deploy again. With `{Rotate}` on the place and a revolute first bone the crew also does it by itself on an attack or look-at order (aim state 7, see above) [V code, T in game]. A gun with a plain first bone does not re-lay by itself; the player re-lays it.

2026-12-25: Long Tom, M115, BL 7.2, Obice 210, ML-20 and 25-pounder had a plain first bone, and ML-20, 25-pounder and BL 4.5 no `{Rotate}`; both are fixed (CHANGES 2026-12-25). Rows below that say `locked(plain)` for them are older.

2026-12-25, second part ("Fix those guns"): the same fix for the mortars, 15 cm Type 97, 2 cm Type 2, wheeled Flak 38, 44M Buzoganyveto, the DShK stand and the 7 machine gun stands of the folder `cannon`. Where a plain first bone became a joint, the def holds it with `{rotate_ik_Limit 0}` in every mode: without it the engine frees that bone in fire mode and the whole piece would swing. Tracked guns: `{Rotate}` on both fire modes. A weapon that does not point ahead (SS-D flamer2 to flamer5) must not get `{Rotate}`: the turn order points the front of the vehicle at the target. The 22 stands of `mg_tripods` got the same fix ("Fix the stands"). A crew turns by itself only on AS64 1.3.0 Enhanced (`crewsTurnGuns`; conditions in CHANGES). In the older versions a gun with both parts may hold an enemy just outside its arc without turning until it gets an order, as the stock guns do [I, from the 1.3.0 code].

## Survey of every crewed cannon def (after the change)

Full table with model joints: E:/arsenal-tmp/cannonarc/survey.tsv (tool: E:/arsenal-tmp/cannonarc/survey.js). 153 defs under `x/` are wrecks (model only, no crew, no weapon) and are left out. Columns: rotate bone; `rotate_ik_Limit` with its mode (mp = multiplayer only, always = every mode); yaw joints with their limits (def or model) and speed; root limits in fire mode in multiplayer; arc in multiplayer (deg); verdict in multiplayer; verdict in single player.

| def                                                   | sold | rotate bone | rotate_ik_Limit | yaw joints                                     | fire mode (mp)     | arc mp (deg) | verdict mp  | verdict sp/coop |
|-------------------------------------------------------|------|-------------|-----------------|------------------------------------------------|--------------------|--------------|-------------|-----------------|
| 155gpf/155gpf.def                                     | no   | basis       | mp:0            | basis[() def]@0.005 turret[-5..5 def]@0.0005   | +-0                | 10           | fixed arc   | turns in place  |
| 155gpf/type_89.def                                    | yes  | basis       | mp:0            | basis[() def]@0.005 turret[-5..5 def]@0.0005   | +-0                | 10           | fixed arc   | turns in place  |
| 155mm_mle1917/155mm_mle1917.def                       | yes  | basis       | mp:0            | basis[free]@0.007 turret[-25..25 def]@0.0003   | +-0                | 50           | fixed arc   | turns in place  |
| 15_cm_sig33/15_cm_sig33.def                           | yes  | basis       | always:0        | basis[free]@0.01 turret[-6..6 def]@0.001       | +-0                | 12           | fixed arc   | fixed arc       |
| 203b4/203b4.def                                       | yes  | basis       | -               | basis[-1..1 def]@?                             | no extender: 2 deg | 2            | fixed arc   | fixed arc       |
| 203b4/280br5.def                                      | no   | basis       | -               | basis[-1..1 def]@?                             | no extender: 2 deg | 2            | fixed arc   | fixed arc       |
| 20mm_breda_1935/20mm_breda_1935.def                   | no   | basis       | always:0        | basis[free]@? turret[free]@?                   | +-0                | 360          | mount 360   | mount 360       |
| 2cm_flak38/2cm_flak38.def                             | yes  | basis       | -               | turret[-180..180]@0.01                         | locked(plain)      | 360          | mount 360   | mount 360       |
| 2cm_flak38/2cm_flak38_fix.def                         | no   | basis       | -               | turret[-180..180]@0.01                         | locked(plain)      | 360          | mount 360   | mount 360       |
| 2cm_flakvierling38/2cm_flakvierling38.def             | yes  | basis       | -               | turret[free]@0.015                             | locked(plain)      | 360          | mount 360   | mount 360       |
| 2cm_flakvierling38/2cm_flakvierling38_fix.def         | no   | basis       | -               | turret[free]@0.015                             | locked(plain)      | 360          | mount 360   | mount 360       |
| 37mm_bofors/37mm_bofors.def                           | no   | basis       | mp:0            | basis[free]@0.01 turret[-25..25]@0.01          | +-0                | 50           | fixed arc   | turns in place  |
| 37mm_flak_36/37mm_flak_36.def                         | yes  | basis       | always:0        | basis[() def]@? turret[free]@?                 | +-0                | 360          | mount 360   | mount 360       |
| 37mm_flak_36/37mm_flak_36_fix.def                     | no   | basis       | -               | turret[free]@?                                 | locked(plain)      | 360          | mount 360   | mount 360       |
| 44m_buzoganyveto/44m_buzoganyveto.def                 | no   | basis       | always:0        | basis[() def]@0.005 turret[-20..20 def]@0.01   | +-0                | 40           | fixed arc   | fixed arc       |
| 61k/k61.def                                           | yes  | basis       | -               | turret[free]@0.01                              | locked(plain)      | 360          | mount 360   | mount 360       |
| 75mm_leig18/75mm_leig18.def                           | yes  | basis       | mp:12           | basis[() def]@0.0007                           | +-12               | 24           | fixed arc   | turns in place  |
| 76mm_m1909/76mm_m1909.def                             | no   | basis       | mp:0            | basis[() def]@0.001                            | +-0                | 0            | no traverse | turns in place  |
| 76mm_m1909/76mm_m1909_bul.def                         | no   | basis       | mp:0            | basis[() def]@0.001                            | +-0                | 0            | no traverse | turns in place  |
| 76mm_m1909/76mm_m1909_fin.def                         | no   | basis       | mp:0            | basis[() def]@0.001                            | +-0                | 0            | no traverse | turns in place  |
| bl45/bl45.def                                         | yes  | basis       | mp:0            | basis[free]@0.002 turret[-21..21]@0.0005       | +-0                | 42           | fixed arc   | turns in place  |
| bl6/bl6.def                                           | yes  | basis       | mp:0            | basis[() def]@0.003 turret[-10..10 def]@0.0005 | +-0                | 20           | fixed arc   | turns in place  |
| bl72/bl72.def                                         | yes  | basis       | mp:0            | turret[-8..8]@0.0005                           | locked(plain)      | 16           | fixed arc   | fixed arc       |
| bofors/bofors.def                                     | yes  | basis       | always:0        | basis[free]@0.01 turret[free]@0.01             | +-0                | 360          | mount 360   | mount 360       |
| bredam31_stan/bredam31.def                            | no   | basis       | always:0        | basis[free]@0.01 turret[-45..45 def]@0.02      | +-0                | 90           | fixed arc   | fixed arc       |
| bredasafat77_stan/bredasafat77_stan.def               | yes  | basis       | always:0        | basis[free]@0.01 turret[-45..45 def]@0.02      | +-0                | 90           | fixed arc   | fixed arc       |
| brixia45/brixia45.def                                 | yes  | basis       | -               | basis[() def]@0.01                             | free               | 360          | light mortar, 360 by owner rule | same |
| browning_stan/browning_stan.def                       | no   | basis       | always:0        | turret[-60..60 def]@0.04                       | locked(plain)      | 120          | fixed arc   | fixed arc       |
| browning_stan/browning_stan_fix.def                   | no   | basis       | -               | turret[() def]@0.04                            | locked(plain)      | 360          | mount 360   | mount 360       |
| browning_stan/vickers_stan.def                        | no   | basis       | always:0        | turret[-60..60 def]@0.04                       | locked(plain)      | 120          | fixed arc   | fixed arc       |
| browning_stan/vickers_stan_fix.def                    | no   | basis       | -               | turret[() def]@0.04                            | locked(plain)      | 360          | mount 360   | mount 360       |
| bs3/bs3.def                                           | yes  | basis       | mp:0            | basis[free]@? turret[-29..29]@0.0005           | +-0                | 58           | fixed arc   | turns in place  |
| bs3/bs3_guard.def                                     | yes  | basis       | mp:0            | basis[free]@? turret[-29..29]@0.0008           | +-0                | 58           | fixed arc   | turns in place  |
| cannone7527/cannone7527.def                           | no   | basis       | mp:0            | basis[() def]@0.004 turret[-7..7 def]@0.003    | +-0                | 14           | fixed arc   | turns in place  |
| cannone9053/cannone9053.def                           | yes  | basis       | -               | turret[free]@0.003                             | locked(plain)      | 360          | mount 360   | mount 360       |
| d1/d1.def                                             | yes  | basis       | mp:0            | basis[() def]@0.003 turret[-10..10 def]@0.0005 | +-0                | 20           | fixed arc   | turns in place  |
| degtyarev_stan/degtyarev_stan.def                     | no   | basis       | always:0        | turret[-60..60 def]@0.04                       | locked(plain)      | 120          | fixed arc   | fixed arc       |
| degtyarev_stan/degtyarev_stan_fix.def                 | no   | basis       | -               | turret[() def]@0.04                            | locked(plain)      | 360          | mount 360   | mount 360       |
| dshk_stank/dshk_stank.def                             | yes  | basis       | -               | turret[-25..25]@0.003                          | locked(plain)      | 50           | fixed arc   | fixed arc       |
| dshk_zenit/dshk_zenit.def                             | yes  | basis       | -               | turret[free]@0.003                             | locked(plain)      | 360          | mount 360   | mount 360       |
| flak18/flak18.def                                     | no   | basis       | -               | turret[free]@0.01                              | locked(plain)      | 360          | mount 360   | mount 360       |
| flak36a/flak18a.def                                   | yes  | basis       | -               | turret[free]@0.002                             | locked(plain)      | 360          | mount 360   | mount 360       |
| flak36a/flak36a.def                                   | yes  | basis       | -               | turret[free]@0.002                             | locked(plain)      | 360          | mount 360   | mount 360       |
| flak36a/flak36a_fin.def                               | yes  | basis       | -               | turret[free]@0.002                             | locked(plain)      | 360          | mount 360   | mount 360       |
| flak36a/flak36a_vet.def                               | yes  | basis       | -               | turret[free]@0.0023                            | locked(plain)      | 360          | mount 360   | mount 360       |
| flak38_wheeled/flak38_wheeled.def                     | no   | basis       | always:0        | basis[() def]@? turret[-30..30]@0.01           | +-0                | 60           | fixed arc   | fixed arc       |
| karlthor/karlthor.def                                 | yes  | basis       | -               | basis[0..0]@0.001 turret[-2..2]@0.01           | no extender: 0 deg | 4            | fixed arc   | fixed arc       |
| land_mattress/land_mattress.def                       | yes  | basis       | mp:30           | basis[free]@0.005                              | +-30               | 60           | fixed arc   | turns in place  |
| lefh18/lefh18.def                                     | yes  | basis       | mp:0            | basis[free]@0.01 turret[-10..10 def]@0.0005    | +-0                | 20           | fixed arc   | turns in place  |
| lefh18/lefh18_ger2.def                                | yes  | basis       | mp:0            | basis[free]@0.01 turret[-10..10 def]@0.0005    | +-0                | 20           | fixed arc   | turns in place  |
| longtom_155mm/longtom_155mm.def                       | yes  | basis       | mp:0            | turret[-8..8]@0.0005                           | locked(plain)      | 16           | fixed arc   | fixed arc       |
| longtom_155mm/longtom_155mm_vet.def                   | yes  | basis       | mp:0            | turret[-8..8]@0.0005                           | locked(plain)      | 16           | fixed arc   | fixed arc       |
| longtom_155mm/m115.def                                | yes  | basis       | mp:0            | turret[-8..8]@0.0005                           | locked(plain)      | 16           | fixed arc   | fixed arc       |
| longtom_155mm/m115_vet.def                            | yes  | basis       | mp:0            | turret[-8..8]@0.0005                           | locked(plain)      | 16           | fixed arc   | fixed arc       |
| m114/m114.def                                         | yes  | basis       | mp:0            | basis[() def]@0.003 turret[-10..10 def]@0.0005 | +-0                | 20           | fixed arc   | turns in place  |
| m114/m114_vet.def                                     | yes  | basis       | mp:0            | basis[() def]@0.003 turret[-10..10 def]@0.0005 | +-0                | 20           | fixed arc   | turns in place  |
| m2a1l/m2a1l.def                                       | yes  | basis       | mp:0            | basis[free]@0.01 turret[-10..10 def]@0.0005    | +-0                | 20           | fixed arc   | turns in place  |
| m2a1l/m2a1l_vet.def                                   | yes  | basis       | mp:0            | basis[free]@0.01 turret[-10..10 def]@0.0005    | +-0                | 20           | fixed arc   | turns in place  |
| m30_1938/m30_1938.def                                 | yes  | basis       | mp:0            | basis[free]@0.01 turret[-10..10 def]@0.0005    | +-0                | 20           | fixed arc   | turns in place  |
| m37/m37.def                                           | no   | basis       | mp:0            | basis[() def]@0.01 turret[-30..30 def]@0.002   | +-0                | 60           | fixed arc   | turns in place  |
| m37/m42.def                                           | no   | basis       | mp:0            | basis[() def]@0.01 turret[-30..30]@0.002       | +-0                | 60           | fixed arc   | turns in place  |
| m37/m42_guard.def                                     | no   | basis       | mp:0            | basis[() def]@0.01 turret[-30..30]@0.0023      | +-0                | 60           | fixed arc   | turns in place  |
| m37/m43.def                                           | yes  | basis       | mp:0            | basis[() def]@0.01 turret[-30..30]@0.002       | +-0                | 60           | fixed arc   | turns in place  |
| m3cannon/m3cannon.def                                 | no   | basis       | mp:0            | basis[() def]@0.01 turret[-28..28 def]@0.002   | +-0                | 56           | fixed arc   | turns in place  |
| m8_howitzer/m8_howitzer.def                           | yes  | basis       | mp:0            | basis[() def]@0.01 turret[-20..20 def]@0.001   | +-0                | 40           | fixed arc   | turns in place  |
| maxim/maxim.def                                       | no   | basis       | always:0        | basis[() def]@0.005 turret[-20..20 def]@0.02   | +-0                | 40           | fixed arc   | fixed arc       |
| maxson/maxson.def                                     | no   | basis       | -               | turret[free]@0.005                             | locked(plain)      | 360          | mount 360   | mount 360       |
| maxson/maxson_fix.def                                 | no   | basis       | -               | turret[free]@0.005                             | locked(plain)      | 360          | mount 360   | mount 360       |
| mg34_stan/mg34_stan.def                               | no   | basis       | -               | turret[() def]@0.04                            | locked(plain)      | 360          | mount 360   | mount 360       |
| mg34_tower/mg34_tower.def                             | no   | basis       | -               | turret[() def]@0.04                            | locked(plain)      | 360          | mount 360   | mount 360       |
| mg42_stan/mg42_stan.def                               | no   | basis       | always:0        | turret[-60..60 def]@0.04                       | locked(plain)      | 120          | fixed arc   | fixed arc       |
| mg42_stan/mg42_stan_fix.def                           | no   | basis       | -               | turret[() def]@0.04                            | locked(plain)      | 360          | mount 360   | mount 360       |
| mg42_stan/type1hmg_stan.def                           | no   | basis       | always:0        | turret[-60..60 def]@0.04                       | locked(plain)      | 120          | fixed arc   | fixed arc       |
| mg42_stan/type1hmg_stan_fix.def                       | no   | basis       | -               | turret[() def]@0.04                            | locked(plain)      | 360          | mount 360   | mount 360       |
| morser18/17cm_kanone.def                              | yes  | basis       | mp:10           | basis[free]@0.002                              | +-10               | 20           | fixed arc   | turns in place  |
| morser18/morser18.def                                 | yes  | basis       | mp:10           | basis[free]@0.001                              | +-10               | 20           | fixed arc   | turns in place  |
| nebelwerfer41/nebelwerfer41.def                       | yes  | basis       | mp:0            | basis[free]@0.001 turret[-27..27]@0.001        | +-0                | 54           | fixed arc   | turns in place  |
| nebelwerfer41/nebelwerfer41_2.def                     | no   | basis       | mp:0            | basis[free]@0.001 turret[-27..27]@0.001        | +-0                | 54           | fixed arc   | turns in place  |
| nebelwerfer42/nebelwerfer42.def                       | yes  | basis       | mp:27           | basis[free]@0.001 (turret[-2..60] = elevation) | +-27               | 54           | fixed arc   | turns in place  |
| np_52k/np_52k.def                                     | no   | basis       | -               | turret[-180..180]@0.0025                       | locked(plain)      | 360          | mount 360   | mount 360       |
| np_52k/np_52k_43.def                                  | yes  | basis       | -               | turret[-180..180]@0.0025                       | locked(plain)      | 360          | mount 360   | mount 360       |
| np_52k/np_52k_43_guard.def                            | yes  | basis       | -               | turret[-180..180]@0.0028                       | locked(plain)      | 360          | mount 360   | mount 360       |
| np_m5cannon/np_m5cannon.def                           | yes  | basis       | mp:0            | basis[() def]@0.001 turret[-20..20 def]@0.0007 | +-0                | 40           | fixed arc   | turns in place  |
| np_m5cannon/np_m5cannon_43.def                        | no   | basis       | mp:0            | basis[() def]@0.001 turret[-20..20 def]@0.0007 | +-0                | 40           | fixed arc   | turns in place  |
| np_ml20/np_ml20.def                                   | yes  | basis       | mp:0            | turret[-29..29]@0.0005                         | locked(plain)      | 58           | fixed arc   | fixed arc       |
| np_pak40/np_pak40.def                                 | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-32..32 def]@0.0007 | +-0                | 64           | fixed arc   | turns in place  |
| obice14940/obice14940.def                             | yes  | basis       | mp:0            | basis[() def]@0.003 turret[-10..10 def]@0.0005 | +-0                | 20           | fixed arc   | turns in place  |
| obice210/obice210.def                                 | yes  | basis       | mp:0            | turret[-38..38]@0.0007                         | locked(plain)      | 76           | fixed arc   | fixed arc       |
| oerlikon/oerlikon.def                                 | no   | basis       | -               | turret[free]@0.01                              | locked(plain)      | 360          | mount 360   | mount 360       |
| pak36/pak36.def                                       | yes  | basis       | mp:0            | basis[() def]@0.01 turret[-30..30 def]@0.002   | +-0                | 60           | fixed arc   | turns in place  |
| pak36/pak36_ger2.def                                  | no   | basis       | mp:0            | basis[() def]@0.01 turret[-30..30 def]@0.002   | +-0                | 60           | fixed arc   | turns in place  |
| pak38/pak38.def                                       | yes  | basis       | mp:0            | basis[free]@0.01 turret[-32..32 def]@0.0015    | +-0                | 64           | fixed arc   | turns in place  |
| pak38/pak38_elite.def                                 | yes  | basis       | mp:0            | basis[free]@0.01 turret[-32..32 def]@0.0021    | +-0                | 64           | fixed arc   | turns in place  |
| pak38/pak38_ger2.def                                  | no   | basis       | mp:0            | basis[free]@0.01 turret[-32..32 def]@0.0018    | +-0                | 64           | fixed arc   | turns in place  |
| pak40/pak40.def                                       | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-32..32 def]@0.0007 | +-0                | 64           | fixed arc   | turns in place  |
| pak40/pak40_ger2.def                                  | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-32..32 def]@0.001  | +-0                | 64           | fixed arc   | turns in place  |
| pak43/pak43.def                                       | yes  | basis       | mp:0            | basis[free]@? turret[-28..28]@0.0005           | +-0                | 56           | fixed arc   | turns in place  |
| pak43/pak43_vet.def                                   | yes  | basis       | mp:0            | basis[free]@? turret[-28..28]@0.0008           | +-0                | 56           | fixed arc   | turns in place  |
| pak44/pak44.def                                       | yes  | basis       | -               | turret[free]@0.002                             | locked(plain)      | 360          | mount 360   | mount 360       |
| pak47/pak47.def                                       | no   | basis       | mp:0            | basis[free]@0.01 turret[-20..20 def]@0.002     | +-0                | 40           | fixed arc   | turns in place  |
| pak57/pak57.def                                       | no   | basis       | mp:0            | basis[() def]@0.007 turret[-20..20 def]@0.0015 | +-0                | 40           | fixed arc   | turns in place  |
| pdr25/pdr25.def                                       | yes  | turret      | mp:10           | turret[() def]@0.0007                          | +-10               | 20           | fixed arc   | turns in place  |
| pdr25/pdr25_vet.def                                   | yes  | turret      | mp:10           | turret[() def]@0.0009                          | +-10               | 20           | fixed arc   | turns in place  |
| qf17/qf17.def                                         | yes  | basis       | mp:0            | basis[free]@0.01 turret[-22..22 def]@0.0007    | +-0                | 44           | fixed arc   | turns in place  |
| qf17/qf17_43.def                                      | no   | basis       | mp:0            | basis[free]@0.01 turret[-22..22 def]@0.0007    | +-0                | 44           | fixed arc   | turns in place  |
| qf2/qf2.def                                           | no   | basis       | mp:0            | turret[free]@0.0025                            | locked(plain)      | 360          | mount 360   | mount 360       |
| qf2/qf2_40.def                                        | no   | basis       | mp:0            | turret[free]@0.0025                            | locked(plain)      | 360          | mount 360   | mount 360       |
| qf6/m1_57mm.def                                       | yes  | basis       | mp:0            | basis[free]@? turret[-20..20 def]@0.0015       | +-0                | 40           | fixed arc   | turns in place  |
| qf6/qf6.def                                           | no   | basis       | mp:0            | basis[free]@? turret[-20..20 def]@0.0015       | +-0                | 40           | fixed arc   | turns in place  |
| qf6/qf6_42.def                                        | no   | basis       | mp:0            | basis[free]@? turret[-20..20 def]@0.0015       | +-0                | 40           | fixed arc   | turns in place  |
| qf6/qf6_43.def                                        | no   | basis       | mp:0            | basis[free]@? turret[-20..20 def]@0.0015       | +-0                | 40           | fixed arc   | turns in place  |
| raketenwerfer/raketenwerfer.def                       | yes  | basis       | mp:0            | basis[free]@0.01 turret[-30..30]@0.001         | +-0                | 60           | fixed arc   | turns in place  |
| resita/elite_resita.def                               | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-27..27 def]@0.0012 | +-0                | 54           | fixed arc   | turns in place  |
| resita/resita.def                                     | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-27..27 def]@0.0006 | +-0                | 54           | fixed arc   | turns in place  |
| scotti_20mm/22.def                                    | no   | basis       | -               | turret[free]@0.001                             | locked(plain)      | 360          | mount 360   | mount 360       |
| sfh18/sfh18.def                                       | yes  | basis       | mp:0            | basis[() def]@0.003 turret[-10..10 def]@0.0005 | +-0                | 20           | fixed arc   | turns in place  |
| sfh18/sfh18_ger2.def                                  | yes  | basis       | mp:0            | basis[() def]@0.003 turret[-10..10 def]@0.0005 | +-0                | 20           | fixed arc   | turns in place  |
| skoda_75mm_gebirgskanone/skoda_75mm_gebirgskanone.def | no   | basis       | mp:12           | basis[() def]@0.0007                           | +-12               | 24           | fixed arc   | turns in place  |
| solothurn_hun/solothurn_hun.def                       | no   | basis       | mp:0            | basis[() def]@0.005 turret[-20..20]@0.01       | +-0                | 40           | fixed arc   | turns in place  |
| swg41/swg41.def                                       | yes  | basis       | mp:27           | basis[free]@0.001 (turret[-2..60] = elevation) | +-27               | 54           | fixed arc   | turns in place  |
| t90_75m/t90_75m.def                                   | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-25..25 def]@0.0007 | +-0                | 50           | fixed arc   | turns in place  |
| t91_105m/t91_105m.def                                 | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-10..10 def]@0.0005 | +-0                | 20           | fixed arc   | turns in place  |
| type2_20mm/type2_20mm.def                             | no   | basis       | always:0        | basis[() def]@? turret[-30..30]@0.01           | +-0                | 60           | fixed arc   | fixed arc       |
| type2_20mm_stand/type2_20mm_stand.def                 | no   | basis       | -               | turret[free]@0.01                              | locked(plain)      | 360          | mount 360   | mount 360       |
| type41_mountaingun/type41_mountaingun.def             | yes  | basis       | mp:15           | basis[free]@0.0007 turret[-20..20]@0.0007      | +-15               | 70           | fixed arc   | turns in place  |
| type4_200mm/type4_200mm.def                           | yes  | basis       | mp:30           | basis[-30..30 def]@0.001                       | +-30               | 60           | fixed arc   | turns in place  |
| type4_200mm/type4_200mm_elite.def                     | yes  | basis       | mp:30           | basis[-30..30 def]@0.007                       | +-30               | 60           | fixed arc   | turns in place  |
| type4_75mm/type4_75mm.def                             | yes  | basis       | -               | turret[free]@0.002                             | locked(plain)      | 360          | mount 360   | mount 360       |
| type4_75mm/type4_75mm_elite.def                       | yes  | basis       | -               | turret[free]@0.0026                            | locked(plain)      | 360          | mount 360   | mount 360       |
| type96_150mm/type96_150mm.def                         | yes  | basis       | mp:0            | basis[free]@0.01 turret[-10..10 def]@0.0005    | +-0                | 20           | fixed arc   | turns in place  |
| type_97_150mm/type_97_150mm.def                       | yes  | basis       | mp:0            | turret[-40..40 def]@0.0005                     | locked(plain)      | 80           | fixed arc   | fixed arc       |
| vickers/vickers.def                                   | yes  | basis       | -               | turret[free]@0.003                             | locked(plain)      | 360          | mount 360   | mount 360       |
| vickers_mgun/vickers_mgun.def                         | no   | basis       | always:0        | basis[free]@? turret[free]@0.04                | +-0                | 360          | mount 360   | mount 360       |
| zis2/zis2.def                                         | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-28..28 def]@0.0015 | +-0                | 56           | fixed arc   | turns in place  |
| zis2/zis2_guard.def                                   | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-28..28 def]@0.0018 | +-0                | 56           | fixed arc   | turns in place  |
| zis3/zis3.def                                         | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-27..27 def]@0.0012 | +-0                | 54           | fixed arc   | turns in place  |
| zis3/zis3_41.def                                      | no   | basis       | mp:0            | basis[() def]@0.007 turret[-27..27 def]@0.0012 | +-0                | 54           | fixed arc   | turns in place  |
| zis3/zis3_42.def                                      | no   | basis       | mp:0            | basis[() def]@0.007 turret[-27..27 def]@0.0012 | +-0                | 54           | fixed arc   | turns in place  |
| zis3/zis3_guard.def                                   | yes  | basis       | mp:0            | basis[() def]@0.007 turret[-27..27 def]@0.0015 | +-0                | 54           | fixed arc   | turns in place  |

Counts after the change, multiplayer: 98 fixed arc, 38 mount 360 deg on a fixed carriage, 3 no traverse (76 mm M1909), 0 turning in place. Single player and coop: 76 turning in place (lock is mp only), 25 fixed arc, 38 mount 360.

## Not sure / open

- Single player and coop [V code]: 76 cannons still turn in place there, because their lock is `(mod "mp" ...)`, as in the stock game. The new locks follow the same form, except the mortar and AA guns, which follow their relatives (every mode). Owner decision 2026-11-28: "Multiplayer only". The lock stays `(mod "mp" ...)`; single player and coop are left as they are. (Every mode would be: drop the `(mod "mp" ...)` wrapper, one line per def; AI crews in missions would then need the re-lay path too [T].)
- 76 mm M1909 (3 defs, not sold): arc 0 in multiplayer (basis only, locked); the crew re-lays for every shot off the line. Left; +-12 deg as the leIG 18 would be the related setup if wanted.
- The guns whose arc sits on `basis` (Moerser, 17 cm, Land Mattress, Nebelwerfer 42, sWG 41, Type 4, Brixia) swing the whole carriage inside the arc: the model has no other yaw joint. A model change (a revolute turret) would be needed to keep the carriage still; not done, by the rule "def before model".
- 2 cm Flak 38 on wheels and Type 98/2: the turret axis leans 10 deg and is limited to +-30 deg by the model; before, the free basis gave them 360 deg. The Type 98/2 def had the lock commented out by the author. Neither is sold [T].
- 25-pdr: the real gun had 8 deg on the carriage and 360 deg on its platform; +-10 deg follows the mod's howitzers. It does not re-lay by itself (plain first bone).
- Land Mattress arc +-30 deg: real traverse not found; taken from the related launchers [I].
- The 203 mm B-4, 280 mm Br-5 and Karl are tracked (tank.ext, no cannon extender) and aim by turning on their tracks; not counted as turning in place.
- Mortars folder (outside this task): the 2 inch Mk II (basis +-15 deg in the model, no lock) and the Type 97 / Type 94 mortars (basis free) turn in place; not changed.
- Everything above is code read, not run in the game [T]: check one Moerser, one 25-pdr and the Bofors in a multiplayer match, attack a target past the arc.

## Owner decisions after the first pass (2026-11-28)

| question                                              | owner said                                           | what was done                                                                          |
|-------------------------------------------------------|------------------------------------------------------|----------------------------------------------------------------------------------------|
| lock in single player and coop too?                   | "Multiplayer only"                                   | nothing: the lock stays `(mod "mp" ...)`                                               |
| guns whose arc sat on `basis` (carriage swings)       | "Make the model changes required."                   | new bone `traverse` in 7 models, carriage locked at 0 in mp (sections below)           |
| mortars                                               | "Light mortars can rotate 360."                      | Brixia 45 mm: the +-25 deg line was taken out again; the mortars folder was not touched |

State after the model pass, multiplayer: the carriage stays still on every cannon except the two that could not be
changed without a mesh or animation rebuild: Skoda 75 mm Gebirgskanone (+-12 deg on basis) and Type 4 20 cm rocket
mortar (+-30 deg on basis). Both still hold a fixed arc; their whole carriage swings inside it.

Models changed (7): morser.mdl (21 cm Moerser 18 + 17 cm Kanone 18), 75mm_leig18.mdl, gun42.mdl (Type 41),
76mm_m1909.mdl, land_mattress.mdl, nebelwerfer42.mdl, swg41.mdl. Animations re-based (6): morser18 recoil.anm and
gun_r.anm; 75mm_leig18 close.anm, recoil.anm and turret_r.anm; 76mm_m1909 close.anm.

The survey table above shows the state after the first pass (defs only); for the guns named here the rotate lock is
now mp:0 and the arc sits on the bone `traverse`.

## Cannon traverse on a joint above the carriage (cannonarc2-20261128)

Owner: no cannon turns its whole carriage on the spot; it holds a fixed arc, adapted from related weapons.
Before: these guns aimed sideways by turning `basis` (the whole model: wheels, trail, spades). In a multiplayer match the
cannon extender limited `basis` to +-N deg. Now: `basis` is locked at 0 in mp (`(mod "mp" {rotate_ik_Limit 0})`, as on
sFH 18 / leFH 18 / Pak 40) and a new revolute bone `traverse` above the carriage carries the gun parts. Outside mp the
extender clears the basis limits, so the carriage still turns in single player, as on the related guns.
Undo copies: E:\RobZ Realism\robz realism mod 1.31.0.arsenal-undo\cannonarc2-20261128\resource\entity\-vehicle\cannon\...

The new bone is named `traverse` on every gun (the Moerser already has a plain bone called `turret`, the firing platform,
and the Type 41 has a `Turret` bone that is not a yaw joint, so the name `turret` would be found first by FindBone).
Its world axes are X forward, Z straight up (the basis frame), so it turns about a vertical axis. Every bone moved under it
got its local matrix re-based (local x inverse(new bone local)); every bone keeps its world pose at rest (checked: largest
difference 2.5e-7 m). Animation tracks of the moved bones were re-based the same way (checked on every frame, largest
difference 4e-7 m / axis units). Meshes, volumes (.vol, Volume blocks) and crew seat bones were not touched.

| gun                         | traverse joint between        | pivot (world, m)        | hangs on it                                            | stays on the carriage                                         | arc       | related gun / source                         |
|-----------------------------|-------------------------------|-------------------------|--------------------------------------------------------|---------------------------------------------------------------|-----------|----------------------------------------------|
| 21 cm Moerser 18, 17 cm K 18 | stand (bottom carriage) -> gun_stand | -1.087 -0.001 1.468 | gun_stand (top carriage), gun_rot (cradle), gun, gun_rot1, volume `body`, foresight, visor, fx | stand, wheels, springs, fenders, spades (support_back), side plates, body2, gunner, commander, seat1/2, rear cart | +-10 deg | sFH 18 / leFH 18 (+-10 deg turret)            |
| 7.5 cm leIG 18              | body (trail + axle) -> turret  | -0.016 -0.013 0.640     | turret (shield, turret.ply + volume turret), gun_rot, gun | body.ply (trail, axle, cradle cheeks, sight), wheels, all crew bones | +-12 deg | its own mp arc before; leFH 18 layout         |
| Type 41 mountain gun        | Body (trail + axle) -> Turret, gun_rot | 0.017 0.177 0.656 | Turret (shield, Turret.ply + volume turret, Visor), gun_rot, gun, gun_1 | Body.ply, wheels, all crew bones, visor1                     | +-15 deg | the arc the gun had on basis before           |
| 76 mm M1909 (3 defs)        | turret (= the carriage: trail) -> shield, gun_rot, pricel | 0.014 0.000 0.689 | shield (+ shield1, shield2 folding plates), gun_rot, gun, pricel (sight) | turret.ply (trail, cheeks), pravilo, stopor (travel lock), wheels, crew | +-12 deg | Skoda 75 mm M.15 mountain gun in this mod (+-12) |
| Skoda 75 mm Gebirgskanone   | left as it is                 | -                       | -                                                      | -                                                             | +-12 deg on basis (mp) | -                                  |

Per gun, why that bone and what is not sure:
- Moerser 18 / 17 cm K 18: `stand` is the bottom carriage (stand.ply, 7.2 m, holds wheels, springs, fenders, spades);
  `gun_stand` is the top carriage (gun_stand.ply, 3.7 m), the real gun's traverse is the top carriage on the bottom
  carriage. gun_stand is tilted 2.2 deg forward, so a revolute gun_stand would turn about a tilted axis; the new bone is
  vertical. recoil.anm and gun_r.anm (repair) key gun_stand (the top carriage recoil): re-based. The pivot is the
  gun_stand origin (0.02 m behind the trunnions). Not sure: the real pivot position on the bottom carriage; at 10 deg the
  ends of the 3.7 m top carriage swing about 0.3 m sideways, the rear can stand a little past the 1.7 m wide bottom carriage.
  The place keeps `{Rotate}` (and `{RestoreIKAfterAim}`, which was already there).
- leIG 18: turret.ply is the shield; the trail, axle and the cradle cheeks / sight are one mesh (body.ply) and stay. The
  turret bone is tilted 6 deg with the trail, so the joint was inserted (vertical) instead of making turret revolute.
  close.anm, recoil.anm and turret_r.anm key turret: re-based. Not sure: at +-12 deg the shield edge (y 0.65 m) swings
  into the wheels' space (about 8 cm, rough box test); the cradle turns about 5 cm against the fixed cheeks. Look at it.
- Type 41: the `Turret` bone (shield) was a revolute bone about a HORIZONTAL axis and was not a parent of the gun, so it
  never traversed anything: the gun's only yaw was basis (+-15 in mp). The new vertical `traverse` holds Turret and
  gun_rot; Turret stays a (still idle) revolute bone. Arc +-15 deg: the arc the gun really had in mp (on basis), so the
  game arc is unchanged (the agent first set +-20, the coordinator put it back to 15 in the def and the mdl). The repair animations
  (body_r.anm, turret_r.anm) that key Turret / gun_rot are switched off in gun42.mdl (sequences commented out): not edited.
- 76 mm M1909: the `turret` bone is the whole carriage (turret.ply, trail -2.76..0.52 m); it had no traverse at all in mp
  (basis locked at 0 already). Shield, cradle, barrel and sight now traverse. close.anm keys gun_rot: re-based (pure
  translation, same file size). Arc source: the Skoda 75 mm M.15 mountain gun in this mod (+-12). A web spec table gives
  50 deg total for the real gun, which looks doubtful, so it was not used. Not sure: at +12 deg the shield corner touches
  the right wheel's space (rough box test).
- Skoda 75 mm Gebirgskanone: LEFT. The shield and the top carriage are in body.ply together with the trail and axle; only
  the cradle (gun_rot.ply) and barrel (gun.ply) are separate. To split: from body.ply take the shield (x 0.1..0.2 m,
  y -0.82..0.82, z 0.56..1.66), the top carriage / cradle cheeks (x 0.3..0.6, |y| <= 0.6, z 0.5..1.47) and the small
  front parts (x 0.7..1.0, y -0.24..0.21, z 0.7..1.0) into a new mesh on a new bone; then the same joint can be added.

Engine facts used (code read, not run in the game):
- rotate bone defaults to `basis`: game/entity/eCannonExtender.cpp:715 (constructor), def key rotate_bone :163,
  `rotate_ik_Limit` read in degrees :221.
- EnterMode: no limit -> the rotate bone's limits cleared (free); N -> limits -N..+N: eCannonExtender.cpp:582-597.
- move mode: the rotate bone is reset to rest and the whole entity turned by the difference: eCannonExtender.cpp:72-95.
- revolute bone turns about its own local Z, applied after the (animated) local and before the parent:
  gem/anim/eBoneIK.cpp:744 AdjustLocal = RotateZ; gem/anim/eBone.cpp:273-281 ComposeWorld. So an animation that keys a
  revolute bone does not fight the aim (the IK angle is added on top); anim tracks are local to the parent bone.
- `{limits}` and `{speed}` are read on revolute bones; a def `{bone "x" ...}` block replaces the mdl's
  (game/entity/eEntitySerialize.cpp:303-314, as cited in tools/gunaxis; not re-read this time).
- `;` starts a comment at any token boundary in SDL (.mdl too): gem/io/eSDLParser.cpp:67.
- FindBone is depth-first, first match, names case-insensitive (gem/anim/eBone.cpp:451, cited in tools/gunaxis).

Checks: CRLF kept, braces balanced, sdllint clean on the four folders (only the folder-alone include note for
/properties/robz/volumes.inc, as before), defcheck 0 findings, gunaxis before/after: every field the same (elevation
limits, available elevation, launch height, muzzle offset, flags); joints now gun_rot -> traverse -> basis, yaw = traverse.
Type 41 gun1_2: solver residual 4.54 -> 4.60 (that row already needs tilt at max range).

## Rocket launchers: traverse on a joint above the carriage (cannonarc2-20261128)

All behaviour below is from reading code and data, not run in the game.

### What changed, per launcher

| launcher       | traverse joint                         | pivot (model units, 20 = 1 m)                          | arc      | related launcher | result |
|----------------|----------------------------------------|--------------------------------------------------------|----------|------------------|--------|
| Land Mattress  | new revolute "traverse", body > turret | turret origin: body frame -12.998 0 0 (world -11.447 -0.202 8.901) | +-30 deg | nebelwerfer41    | done   |
| Nebelwerfer 42 | new revolute "traverse", body > turret | turret origin = elevation trunnion: body -6.979 0.228 2.714 (world -5.428 -0.429 11.615) | +-27 deg | nebelwerfer41    | done   |
| sWG 41         | new revolute "traverse", body > turret | turret origin = elevation trunnion: body -6.979 0.228 2.714 (world 9.428 -1.097 11.615) | +-27 deg | nebelwerfer42 / nebelwerfer41 | done, OWNER CALL |
| Type 4 20 cm   | none                                   | -                                                      | basis +-30 deg (mp) as before | - | left |

- Why that bone: in all three the bone named `turret` is the elevation joint (Land Mattress: `turret` is a prizmatic slide and
  `gun` the elevation joint). The new yaw bone sits between the carriage bone `body` and `turret`, so it carries the launch frame,
  tubes, every `shooterNN`/`rocketNN` bone, `fxsmoke1`, `visor`/`visor2`, the aim bone `foresight` and the `turret`/`gun` volumes.
  Wheels (`pivot_front`), trail legs (`body1`/`body2` volumes, Land Mattress `body1` mesh), push and seat bones (`driver1/2`,
  `seat1/2`, `gunner`, `commander`, `emit*`) stay on `basis`/`body`.
- The new bone has identity orientation under `body` (body is identity under basis), so its Z axis is vertical in the world
  (0 0 1). Turret keeps its own rotation; only its offset moved to the new bone. Every bone and volume keeps its rest world
  matrix: 0 units difference (all bones, all volumes, compared with tools/lib/model/mdl.js).
- Speed: mdl {speed 0.01} and def {bone "traverse" {speed 0.001}}, as `turret` of nebelwerfer41.
- MP lock: (mod "mp" {rotate_ik_Limit 0}) in the cannon extender, as nebelwerfer41 and raketenwerfer. In single player the
  basis is still free in fire mode (owner decision: lock stays multiplayer only).
- Place flags: every place already has {Rotate} (nebelwerfer41 has {StationaryFiring}{Rotate}; nothing to add).
- Animations: close.anm moves `body` (Land Mattress `body`, `body1`), fire.anm moves only `shooterNN`/`rocketNN`. No track on
  `turret` or the new bone, so nothing fights the aim. The new bone follows `body` in the close pose.
- Meshes: carriage (body.ply), cradle (turret.ply) and tubes (gun.ply) are already separate meshes on separate bones; no mesh edit.
- mdl comments: `;` starts a comment to the end of the line anywhere in SDL (gem/io/eSDLParser.cpp:67); the .mdl files already
  open with `;` lines. Comments were put on the new bone line and the changed turret placement line.

### Type 4 20 cm: left, and why
- The skeleton hangs the stand and wheels under the tube: basis > body > gun (gun.ply, the tube) > mount > stand > standl/standr
  (legs) and gun > gun_rot > wheell/wheelr/stam. A yaw joint above `gun` would swing legs and wheels with the tube.
- To keep them still, `mount` and `gun_rot` would have to move under `body`, but close.anm holds tracks on body, gun, mount,
  standr, standl, stam and gun_r.anm (repair) on gun, mount, stand, standr, standl; those tracks are local to the parent, so a
  re-parent needs both .anm files rewritten (stock files, would be new copies in the mod).
- Also: the elevation joint is the mesh-less `foresight` bone; the tube mesh never pitches. So even pitch is not shown today.
- What it would need: re-parent `mount` and `gun_rot` to `body` (recompute their rest matrices), add a yaw bone above `gun`,
  rewrite close.anm and gun_r.anm for the new parents; or a new model. Owner to decide.

### Not sure
- sWG 41: the real schweres Wurfgeraet 41 was a fixed ground frame with no traverse, aimed by shifting the frame. Given the
  Nebelwerfer 42 setup (same skeleton) and kept +-27 deg: a call for the owner.
- Land Mattress: whether the real projector traversed on its carriage (and how far) was not checked; today's +-30 kept.
- Pivot: taken at the turret bone origin (for Nebelwerfer 42 / sWG 41 the elevation trunnion); the real mount pivot may sit a
  little elsewhere. Parts modelled into body.ply that should turn with the frame (if any) would stay still: look in the game.
- Single player: basis still turns freely in fire mode (unchanged), so the arc only holds in multiplayer.

### Engine facts used (code read)
- revolute bone turns about its own local Z: gem/anim/eBoneIK.cpp:744 AdjustLocal = RotateZ; Compute :709.
- mdl/def {limits a b} degrees, swapped when a > b: eBoneIK.cpp:583-596 ReadKeyword, :665 SetLimits; speed :677 SetSpeed.
- def {bone "x" ..} = FindBone then bone->Read, after the skeleton is loaded: game/entity/eEntitySerialize.cpp:303-314.
- bone kinds read from the .mdl: eBoneIK.cpp:90-121 ReadBone.
- aim chain: every parametric bone from the aim bone up to a terminator or the root: eBoneIK.cpp:265-330 IK_ChainApply.
- aim bone = place/weapon foresight; m_revolute = the model's first child (basis): game/entity/eWeaponAimer.cpp:536-560 Attach;
  sector from the chain: :440 SolveSector; re-lay past the arc via place {Rotate}: :211-216, :245-247.
- rotate_bone defaults to basis (eCannonExtender.cpp:715); rotate_ik_Limit read :221-223; EnterMode :582-597: no limit =
  limits cleared, N = -N..+N on the rotate bone; mode 1 resets the rotate bone to rest and locks 0..0 :72-95.
- .mdl matrices: rows = axes, row vectors, world = local x parent (tools/lib/model/mdl.js header, eBone.cpp:273-281).

# RobZ Realism: tow points (link2 on tractors, link1 on guns) (job towbone, 2026-12-04)

Owner, 2026-12-04: "Adjust the tow bones on vehicles so that they never clip with anything they can tow by their
limit". Notes entry: notes/robz-open-items.md N-187. CHANGES and BALANCE 0zzzzb. Nothing run in the game: all [T].
Survey: E:/arsenal-tmp/wave23/towbone/survey.md. Records: E:/arsenal-tmp/wave23/towbone.records.md.
Undo: E:/arsenal-tmp/wave23/towbone/orig/ (each file as it was) or the dated comment line above each bone line,
which holds the old translation.
Follow-up job towbase (2026-12-04, owner: "Fix all the clips"): dodge, gmc_cckw and universal .mdl copied from the base
game into the mod, only link2 moved. Now 0 allowed pairs clip. Notes N-196, BALANCE 0zzzzk, records
E:/arsenal-tmp/wave23/towbase.records.md.

Rule kept for later work: a tow point moves straight back (tractor -X) by the worst clip of any pair it may tow
at the widest swing, plus 0.1 m. Never sideways, never a smaller tow list. Re-run the measure after any new
tractor or gun model: E:/arsenal-tmp/wave23/towbone/scripts tb1 (defs) -> tb2 (pairs) -> tb3 (moves).

## 1. How towing works (proof)

Hooking a gun (game/interface/eIC.cpp:459-538, CanHook and HookTrailer) [V]
- The tractor needs the tag "tractor" and a bone "link2". The gun needs the tag "trailer" and a bone "link1".
- Same owner when the gun is manned, not state-locked, gun not disabled, and the tractor carries no cargo yet.
- No mass, size or class test in the engine. Search radius 12 m.
- LinkCargo (eGameEntityBoarding.cpp:238-264): the gun becomes KIND_CARGO, loose link, link1 to link2.

Where the gun sits while towed (eChassisTrack.cpp:344-393, UpdateTrackSpeeds) [V]
- Gun origin = link2 world point + dir x |link1 - gun origin| (3D length of the eye from the gun origin).
- dir = gun origin - link2, clamped to at most 45 deg (PI/4, a 3D angle) from the x axis of the link2 bone.
- Gun heading = dir in the ground plane. So the gun swings freely up to 45 deg each side, then is dragged.
- On all 125 tractors the link2 x axis points backward (-X), so the cone opens straight back.
- Because the 3D length is used, a hitch higher than the gun eye pulls the gun closer: the ground distance is
  sqrt(len^2 - drop^2). The cone is also 3D, so a steep drop uses part of the 45 deg (yaw max in the tables).
- The link2 point itself is not where the trail eye ends up: the eye lands on link2 only when the gun eye height
  and the hitch height agree. The visible hook mesh is not used.

Gun pose while towed [V]
- In move / trailing mode the gun extender plays its animation list ({switch "close"}) to the end. All mod guns
  use "close"; the pose measured here = last frame of close.anm. Trails come together and lift about 10 deg.

The tow limit in RobZ data [V data, I for most guns]
- "tractor" comes from properties car.ext, car1.ext, armoredcar.ext and some defs; "trailer" from cannon.ext.
- set/interaction_entity/dummy.inc, "tractor" block: on accelerate, a tractor without tag "heavy_tow" spawns
  "tow_checker" at link2, a 2 m sphere that collides only with collider "cannon_heavy".
- Only cannon.inc block {"bs3"} (bs3, bs3_guard) has {on contact effector tow_checker -> unlink_trailer}.
- Limit used in this job: heavy_tow tractors (14 defs) may tow every trailer; the others may tow every trailer
  except collider cannon_heavy (30 guns). The engine only refuses the BS-3; for the other heavy guns the refusal is
  intent, not enforced [I]. Pairs beyond the limit are measured too, for information.

How clearance was measured
- Meshes: LOD0, visible parts, voxelised at 0.05 m; tractor as a filled x span per (y, z) column, gun as points.
- Points within 0.25 m [E] of link2 and of link1 left out (hook and lunette ring touch by design).
- Clip = how far any gun point lies forward of the tractor rear surface in its column (metres).
- Angles from -yaw max to +yaw max in 2.5 deg steps plus the end angles; flat ground; gun origin on the ground [I].
- Move needed = worst clip + 0.1 m margin [E], straight back along the tractor -X. No sideways moves.

## 2. Counts

- Tractor defs: 184 with tag tractor; 125 have link2 (80 models); 59 cannot tow (no link2, 18 of them ammo boxes).
- Trailer defs: 162 with tag trailer; 117 have link1 (73 models); 45 have none (type_97_150mm, a heavy gun, too).
- Pairs (def x def): 14625; allowed by the limit 11406; beyond the limit 3219.
- Before: 5958 allowed pairs clip at some angle, 2986 of them even straight. Beyond the limit: 1044 clip.
- After: 165 allowed pairs clip (89 straight), all on the 3 base-game tractor models below. Beyond the limit: 67.
- After towbase (3 base-game models copied and moved): 0 allowed pairs clip (0 straight). Beyond the limit: 28.

## 3. What can be changed in data, and what lives only in the base game

- link2 sits in the tractor .mdl (text, bone Position or Matrix34). Moving it back is a one-line change per model.
  Done for 77 tractor models that live in the mod (81 files with the 4 guns), and by towbase for 3 more (below).
- link1 sits in the gun .mdl. Moved only where the eye was plainly inside its own carriage (4 guns, see 4).
- The tow limit (heavy_tow, tow_checker, cannon_heavy) is in scripts; not touched (owner: do not shrink it).
- Base game models, copied into the mod by towbase (owner: "Fix all the clips"). Origin: base game files of Men of
  War: Assault Squad 2 (resource/entity/e2.pak), same path, bytes kept except the link2 translation and one
  dated comment line. Meshes, textures and animations still load from the base game (419 mod models do the same).
  - dodge (resource/entity/-vehicle/car/dodge/dodge.mdl): moved 0.50 m; worst pair was m2a1l 0.40 m; 40 -> 0.
  - gmc_cckw (car/gmc_cckw/gmc_cckw.mdl): moved 0.60 m; worst pair was m30_1938 0.50 m; 65 -> 0.
  - universal (car/universal/universal.mdl): moved 0.62 m; worst pair was m30_1938 0.52 m; 60 -> 0.
  Their wrecks (dodge_x, gmc_cckw_x, universal_x and _xx) have no link2 and cannot tow: not copied.

## 4. Gun hitches (link1)

Fixed (gun lives in the mod, eye plainly inside its own trail; now 0.10 m short of the trail or drawbar tip):
- cannon/d1/d1.mdl 0.26 m toward the tractor; 61k/61k.mdl (k61) 0.48 m; maxson/maxson.mdl 0.20 m;
  flak38_wheeled/flak38_wheeled.mdl 0.15 m.
Not fixed, listed for the owner:
- m2a1l, m2a1l_vet (105mm_m2a1) and np_m5cannon, np_m5cannon_43: only one trail (standr) reaches 0.48 / 0.42 m past
  the eye; may be a pose quirk of close.anm, not clear-cut.
- m5 (base game model): trail tip 0.52 m past the eye and lifted to 1.37 m; the worst gun for many tractors.
- type2_20mm: eye height 0.05 m against a trail tip at 0.38 to 0.53 m.
- type41_mountaingun (gun42.mdl): no close.anm, rest pose measured.
- Under 0.2 m (zis3 family, lefh18, qf17, bs3 and others): taken as the lunette ring.
- towbase: after the 3 base-game tractors moved, none of these hitches makes any allowed pair clip; left as is.

## 5. Trade-offs and unsure points

- Gap: after the move many hitches sit more than 0.5 m behind the body at hitch height (column gap, * in the
  table): m4a3m 1.00, 3ro 1.17, m15 1.05, sdkfz251 0.90, churchill_kangaroo 0.84. The visible hook stays where it
  was, so a small gun hangs visibly behind the hook. zis5 3.47 is a measuring quirk (open body at hitch height).
- The move is the worst pair at the widest angle; light guns behind the same tractor get the same gap.
- close.anm last frame lifts trail tips about 10 deg to 1.0 to 1.4 m [I]; if the game shows another pose the clips
  differ.
- Flat ground, gun origin on the ground [I]. Slopes change the drop and the 3D cone.
- Column-fill solid is an approximation; 0.25 m exclusion and 0.1 m margin are [E].
- Some pairs show yaw max 0 (2cm_flak38 and others): the steep hitch-to-origin angle uses the whole 45 deg cone; the
  model ignores the elevation clamp there, so those pairs are approximate.
- churchill_kangaroo hitch is at 1.56 m high: the 3D rule pulls guns about 1 m closer.
- Only the BS-3 is refused by light tractors in the engine; the rest of the limit is intent.

## 6. Tow point per tractor model

```
Tractor models, worst clip first. Metres, model space: +X front, link2 hitch x y z. rear@h = rearmost body point
near hitch height (|y| < 0.4, z +-0.3); limit: H = tag heavy_tow (all trailers), L = all but cannon_heavy.
clip = allowed pairs that clip before (of all allowed); worst = deepest pair before: trailer, metres into the body,
angle; move = straight back; after = hitch x after; gap = hitch behind the body at hitch height after the move;
left = allowed pairs still clipping. * = gap over 0.5 m (small guns hang visibly behind the hook).
copy = base game model copied into the mod by towbase.

model                    in   defs lim hitch before       rear@h     clip  worst before         move  after    gap  left
m4a3m                    mod  3    H   -2.46 0.00 0.88     -2.75  207/351  m5 1.19 @24          1.29  -3.75  1.00*     0
churchill_kangaroo       mod  1    L   -3.54 0.02 1.56     -3.75    60/88  maxson 1.06 @0       1.05  -4.59  0.84*     0
3ro                      mod  1    L   -3.77 -0.04 0.89    -3.60    40/88  m5 0.90 @21          1.00  -4.77  1.17*     0
m15                      mod  1    L   -2.87 0.00 0.74     -2.80    42/88  obice14940 0.88 @6   0.98  -3.85  1.05*     0
m16                      mod  1    L   -2.87 0.00 0.74     -2.80    47/88  m5 0.80 @28          0.90  -3.77  0.97*     0
ba64                     mod  1    L   -1.61 -0.01 0.49    -1.60    58/88  m2a1l 0.77 @7        0.87  -2.48  0.88*     0
sdkfz251_d               mod  5    L   -2.56 0.00 0.58     -2.45  230/440  m5 0.74 @28          0.84  -3.40  0.95*     0
gmc_eng                  mod  1    L   -3.20 -0.01 0.74    -3.40    76/88  m5 0.72 @26          0.82  -4.02  0.62*     0
np_sdkfz251_1/sdkfz251_1 mod  3    L   -2.78 0.02 0.60     -2.70  126/264  m5 0.72 @26          0.82  -3.60  0.90*     0
sdkfz251_10              mod  1    L   -2.78 0.02 0.60     -2.70    42/88  m5 0.72 @26          0.82  -3.60  0.90*     0
sdkfz251_16              mod  1    L   -2.78 0.02 0.60     -2.70    42/88  m5 0.72 @26          0.82  -3.60  0.90*     0
sdkfz251_17              mod  1    L   -2.78 0.02 0.60     -2.70    42/88  m5 0.72 @26          0.82  -3.60  0.90*     0
np_sdkfz251_1/sdkfz251_1 mod  1    L   -2.78 0.02 0.60     -2.70    42/88  m5 0.72 @26          0.82  -3.60  0.90*     0
sdkfz251_1w              mod  1    L   -2.78 0.02 0.60     -2.70    42/88  m5 0.72 @26          0.82  -3.60  0.90*     0
sdkfz251_9               mod  1    L   -2.78 0.02 0.60     -2.70    42/88  m5 0.72 @26          0.82  -3.60  0.90*     0
sdkfz251_hun             mod  1    L   -2.78 0.02 0.60     -2.70    42/88  m5 0.72 @26          0.82  -3.60  0.90*     0
universal                copy 1    L   -1.76 -0.10 0.62    -1.45    60/88  k61 0.70 @43         0.62  -2.38  0.93*     0
gaz67b                   mod  1    L   -1.59 0.01 0.37     -1.75    70/88  m5 0.67 @23          0.77  -2.36  0.61*     0
willys50                 mod  1    L   -1.46 0.00 0.62     -1.65    79/88  m5 0.66 @8           0.76  -2.22  0.57*     0
willysat                 mod  1    L   -1.46 0.00 0.62     -1.65    79/88  m5 0.66 @8           0.76  -2.22  0.57*     0
np_willysmb/willysmb     mod  2    L   -1.46 0.00 0.62     -1.65  158/176  m5 0.66 @8           0.76  -2.22  0.57*     0
willysmb_en              mod  1    L   -1.46 0.00 0.62     -1.65    79/88  m5 0.66 @8           0.76  -2.22  0.57*     0
t48                      mod  3    L   -2.87 0.00 0.74     -2.80  138/264  m5 0.65 @26          0.75  -3.62  0.82*     0
bedford_eng              mod  1    L   -2.97 0.00 0.74     -3.00    49/88  m5 0.64 @21          0.74  -3.71  0.71*     0
blitz3_6eng              mod  2    L   -3.92 0.03 0.83     -3.95   94/176  m5 0.62 @26          0.72  -4.64  0.69*     0
steyr_rso                mod  1    H   -2.08 0.00 0.90     -2.20   93/117  sfh18 0.62 @43       0.72  -2.80  0.60*     0
willysmb/willysmb        mod  2    L   -1.55 -0.03 0.46    -1.70  136/176  m2a1l 0.62 @14       0.72  -2.27  0.57*     0
t20                      mod  2    H   -1.56 0.00 0.57     -1.55  114/234  k61 0.62 @43         0.64  -2.20  0.65*     0
sdkfz4                   mod  1    L   -2.35 0.00 0.56     -2.55    66/88  k61 0.62 @43         0.55  -2.90   0.35     0
bedford                  mod  3    L   -2.97 0.00 0.74     -3.00  147/264  m5 0.61 @29          0.71  -3.68  0.68*     0
isuzutx40                mod  3    H   -2.97 -0.01 0.74    -3.05  178/293  m2a1l 0.60 @6        0.70  -3.67  0.62*     0
isuzutx40_aa             mod  1    L   -2.97 -0.01 0.74    -3.05    57/88  m2a1l 0.60 @6        0.70  -3.67  0.62*     0
isuzutx40_eng            mod  1    L   -2.97 -0.01 0.74    -3.05    57/88  m2a1l 0.60 @6        0.70  -3.67  0.62*     0
sdkfz8_flak              mod  1    L   -3.31 0.02 0.63     -3.25    34/88  m5 0.60 @26          0.70  -4.01  0.76*     0
blitz3_6                 mod  5    L   -3.80 0.04 0.80     -3.60  140/440  m5 0.59 @26          0.69  -4.49  0.89*     0
np_sdkfz8                mod  2    H   -3.57 0.02 0.61     -3.80   82/234  m5 0.58 @26          0.68  -4.25   0.45     0
botond                   mod  2    L   -2.83 -0.01 0.69    -3.05  104/176  obice210 0.57 @44    0.67  -3.50   0.45     0
staghound                mod  1    L   -2.89 -0.01 0.71    -2.95    42/88  m2a1l 0.57 @6        0.67  -3.56  0.61*     0
staghound_e1             mod  1    L   -2.89 -0.01 0.71    -2.95    42/88  m2a1l 0.57 @6        0.67  -3.56  0.61*     0
staghound_mk3            mod  1    L   -2.89 -0.01 0.71    -2.95    42/88  m2a1l 0.57 @6        0.67  -3.56  0.61*     0
ho-ha3mgun               mod  2    L   -3.39 0.00 0.57     -3.40  104/176  m5 0.56 @28          0.66  -4.05  0.65*     0
ss-d                     mod  3    H   -2.46 -0.01 0.67    -2.50  169/322  m5 0.56 @6           0.66  -3.12  0.62*     0
t34m                     mod  2    H   -3.06 -0.02 0.70    -3.10  138/234  sfh18 0.56 @44       0.66  -3.72  0.62*     0
gmc                      mod  3    L   -3.20 -0.01 0.74    -3.40  216/264  m30_1938 0.54 @44    0.64  -3.84   0.44     0
zis5                     mod  3    L   -2.93 0.00 0.33     -0.10  156/264  m5 0.54 @28          0.64  -3.57  3.47*     0
zis5eng                  mod  1    L   -2.93 0.00 0.33     -0.10    52/88  m5 0.54 @28          0.64  -3.57  3.47*     0
fiat35                   mod  6    L   -2.56 0.05 0.81     -2.45  180/528  m5 0.52 @26          0.62  -3.18  0.73*     0
fiataa35                 mod  1    L   -2.56 0.05 0.81     -2.45    30/88  m5 0.52 @26          0.62  -3.18  0.73*     0
as423                    mod  1    L   -3.13 0.07 0.63     -3.00    44/88  m5 0.51 @21          0.61  -3.74  0.74*     0
fiat626                  mod  1    L   -2.99 -0.01 0.62    -2.95    47/88  m5 0.51 @26          0.61  -3.60  0.65*     0
fiat626_art              mod  2    L   -2.99 -0.01 0.62    -2.95   94/176  m5 0.51 @26          0.61  -3.60  0.65*     0
gmc_cckw                 copy 1    L   -3.24 -0.03 0.75    -3.40    66/88  m30_1938 0.50 @44    0.60  -3.84   0.44     0
m3/m3                    mod  4    L   -2.87 0.00 0.74     -2.80  168/352  m5 0.47 @44          0.57  -3.44  0.64*     0
m3_eng                   mod  2    L   -2.87 0.00 0.74     -2.80   84/176  m5 0.47 @44          0.57  -3.44  0.64*     0
m3_usa/m3                mod  2    L   -2.87 0.00 0.74     -2.80   84/176  m5 0.47 @44          0.57  -3.44  0.64*     0
m5                       mod  1    L   -2.87 0.00 0.74     -2.80    42/88  m5 0.47 @44          0.57  -3.44  0.64*     0
t15                      mod  1    L   -2.87 0.00 0.74     -2.80    42/88  m5 0.47 @44          0.57  -3.44  0.64*     0
t19                      mod  1    L   -2.87 0.00 0.74     -2.80    42/88  m5 0.47 @44          0.57  -3.44  0.64*     0
type93scout              mod  1    L   -2.03 0.00 0.62     -2.05    49/88  m2a1l 0.47 @7        0.57  -2.60  0.55*     0
universal_carrier        mod  2    L   -2.00 0.00 1.00     -1.90   80/176  m2a1l 0.43 @20       0.74  -2.74  0.84*     0
wasp                     mod  1    L   -2.00 0.00 1.00     -1.90    40/88  m2a1l 0.43 @20       0.74  -2.74  0.84*     0
kubel_mgun               mod  2    L   -1.86 0.00 0.46     -1.90   90/176  m2a1l 0.41 @7        0.51  -2.37   0.47     0
dodge                    copy 1    L   -2.08 0.00 0.47     -2.05    42/88  k61 0.41 @44         0.50  -2.58  0.53*     0
m4                       mod  1    L   -2.87 0.00 0.74     -2.80    42/88  k61 0.41 @42         0.45  -3.32  0.52*     0
m2                       mod  1    L   -2.87 0.00 0.74     -2.80    42/88  k61 0.41 @42         0.38  -3.25   0.45     0
m2_2                     mod  1    L   -2.87 0.00 0.74     -2.80    42/88  k61 0.41 @42         0.38  -3.25   0.45     0
kfz15                    mod  1    L   -2.45 0.01 0.57     -2.45    43/88  m5 0.40 @28          0.50  -2.95   0.50     0
kfz15_gun                mod  1    L   -2.45 0.01 0.57     -2.45    43/88  m5 0.40 @28          0.50  -2.95   0.50     0
bm8-48                   mod  1    L   -2.69 0.00 0.87     -2.70    57/88  maxson 0.40 @11      0.46  -3.15   0.45     0
zgkw303f                 mod  1    L   -2.79 0.00 0.52     -2.85    52/88  obice210 0.39 @45    0.49  -3.28   0.43     0
gun_carrier              mod  1    L   -2.00 0.00 1.00     -1.85    33/88  m2a1l 0.38 @20       0.69  -2.69  0.84*     0
k50                      mod  1    H   -1.82 0.00 0.36     -1.65   15/117  d1 0.30 @43          0.38  -2.20  0.55*     0
bm31                     mod  1    L   -3.61 -0.02 0.80    -3.55    36/88  k61 0.30 @40         0.34  -3.95   0.40     0
m20                      mod  1    L   -2.59 -0.01 0.69    -2.35    15/88  m5 0.26 @21          0.36  -2.95  0.60*     0
m8grayhound              mod  1    L   -2.59 -0.01 0.69    -2.35    15/88  m5 0.26 @21          0.36  -2.95  0.60*     0
sdkfz250_1               mod  1    L   -2.59 0.02 0.64     -2.45    34/88  m2a1l 0.25 @1        0.35  -2.94   0.49     0
sdkfz250_10              mod  1    L   -2.59 0.02 0.64     -2.45    34/88  m2a1l 0.25 @1        0.35  -2.94   0.49     0
sdkfz250_7               mod  1    L   -2.59 0.02 0.64     -2.45    34/88  m2a1l 0.25 @1        0.35  -2.94   0.49     0
np_sdkfz250_9            mod  1    L   -2.59 0.02 0.64     -2.45    34/88  m2a1l 0.25 @1        0.35  -2.94   0.49     0
gaz-aaa_4m               mod  1    L   -3.31 -0.01 0.56    -2.40     8/88  m5 0.24 @28          0.34  -3.65  1.25*     0

Defs per model:
m4a3m.mdl: m4a3m m4a3m_eng m4a3m_eng_single
churchill_kangaroo.mdl: churchill_kangaroo
3ro.mdl: 3ro
m15.mdl: np_m15a1
m16.mdl: m16
ba64.mdl: ba64
sdkfz251_d.mdl: sdkfz251_1 sdkfz251_1_late sdkfz251_1_late_single sdkfz251_1_late_ss sdkfz251_1_single
gmc_eng.mdl: gmc_eng
sdkfz251_1.mdl: np_sdkfz251_1 np_sdkfz251_1_late np_sdkfz251_4
sdkfz251_10.mdl: np_sdkfz251_10
sdkfz251_16.mdl: np_sdkfz251_16
sdkfz251_17.mdl: np_sdkfz251_17
sdkfz251_1.mdl: np_sdkfz251_1_late_single
sdkfz251_1w.mdl: np_sdkfz251_1w
sdkfz251_9.mdl: np_sdkfz251_9
sdkfz251_hun.mdl: np_sdkfz251_hun
universal.mdl: universal
gaz67b.mdl: gaz67b
willys50.mdl: np_willys50
willysat.mdl: np_willysat
willysmb.mdl: np_willysmb np_willysmb_50
willysmb_en.mdl: np_willysmb_en
t48.mdl: np_t48 np_t48_en np_t48_us
bedford_eng.mdl: bedford_eng
blitz3_6eng.mdl: blitz3_6eng blitz3_6eng_ger2
steyr_rso.mdl: steyr_rso
willysmb.mdl: willysmb willysmb_eng
t20.mdl: t20 t20_fin
sdkfz4.mdl: sdkfz4
bedford.mdl: bedford bedford_art bedford_inf
isuzutx40.mdl: isuzutx40 isuzutx40_inf isuzutx40art
isuzutx40_aa.mdl: isuzutx40_aa
isuzutx40_eng.mdl: isuzutx40_eng
sdkfz8_flak.mdl: np_sdkfz8_flak
blitz3_6.mdl: blitz3_6 blitz3_6_ger2 blitz3_6art blitz3_6art_ger2 blitz3_6inf
np_sdkfz8.mdl: np_sdkfz8 np_sdkfz8_single
botond.mdl: botond botond2
staghound.mdl: staghound
staghound_e1.mdl: staghound_e1
staghound_mk3.mdl: staghound_mk3
ho-ha3mgun.mdl: ho-ha3mgun ho-ha3mgun_single
ss-d.mdl: ss-d ss-ki ss-ki_single
t34m.mdl: t34m t34m_single
gmc.mdl: gmc gmc_art gmc_inf
zis5.mdl: zis5 zis5art zis5inf
zis5eng.mdl: zis5eng
fiat35.mdl: fiat35 fiat35_ai fiat35_art fiat35_bomb fiat35_eng fiat35_inf
fiataa35.mdl: fiataa35
as423.mdl: as423
fiat626.mdl: fiat626
fiat626_art.mdl: fiat626_art fiat626_inf
gmc_cckw.mdl: gmc_cckw
m3.mdl: m3 m3_rus m3_rus_single m3_single
m3_eng.mdl: m3_eng m3_eng_single
m3.mdl: m3_usa m3_usa_single
m5.mdl: np_m5
t15.mdl: np_t15
t19.mdl: np_t19
type93scout.mdl: type93scout
universal_carrier.mdl: universal_carrier universal_carrier_ptrs
wasp.mdl: wasp
kubel_mgun.mdl: kubel_mgun kubel_mgun_34
dodge.mdl: dodge
m4.mdl: m4halftrack
m2.mdl: m2halftrack
m2_2.mdl: m2halftrack_2
kfz15.mdl: kfz15
kfz15_gun.mdl: kfz15_gun
bm8-48.mdl: bm8-48
zgkw303f.mdl: zgkw303f
gun_carrier.mdl: gun_carrier_3_inch
k50.mdl: k50_tractor
bm31.mdl: np_bm31
m20.mdl: m20
m8grayhound.mdl: m8grayhound
sdkfz250_1.mdl: np_sdkfz250_1
sdkfz250_10.mdl: np_sdkfz250_10
sdkfz250_7.mdl: np_sdkfz250_7
np_sdkfz250_9.mdl: np_sdkfz250_9
gaz-aaa_4m.mdl: gazaaa4m
```

## 7. Trailer models

```
Trailer models (guns with tag trailer and bone link1), travel pose = last frame of close.anm. Metres, gun model
space (+X = muzzle side; the trail eye points to the tractor at -X). eye = link1 x y z before; ahead = how far the gun
reaches past the eye toward the tractor; w1 = half width within 1 m behind the eye; wmax = largest half width and
its distance behind the eye; class = collider (cannon_heavy needs a heavy_tow tractor); fix = eye moved (m).

model                 in   class        eye before          ahead    w1  wmax    at   fix   defs
61k                   mod  cannon       -2.18 -0.01 0.11     0.57  0.96  0.96  3.88  0.48  k61
m5                    BASE cannon       -4.34 0.00 0.68      0.51  0.40  1.15  4.34     -  m5
105mm_m2a1            mod  cannon       -3.56 0.00 0.63      0.49  0.45  1.10  3.46     -  m2a1l m2a1l_vet
m5                    mod  cannon       -3.33 0.00 0.63      0.42  0.45  1.10  3.63     -  np_m5cannon +1
d1                    mod  cannon_heavy -2.81 -0.01 0.50     0.34  0.51  0.91  2.86  0.26  d1
maxson                mod  cannon_small -1.48 -0.10 0.67     0.32  0.85  1.15  1.53  0.20  maxson
type2_20mm            mod  cannon_small -2.53 0.00 0.05      0.27  0.35  0.95  2.53     -  type2_20mm
flak38_wheeled        mod  cannon_small -2.54 0.01 0.39      0.26  0.34  0.96  2.64  0.15  flak38_wheeled +1
gun42                 mod  cannon       -1.64 0.15 0.91      0.26  0.65  0.65 -0.21     -  +1 (no close.anm)
qf17                  mod  cannon       -3.94 -0.02 1.25     0.21  0.53  1.02  4.64     -  qf17 qf17_43
m114                  mod  cannon_heavy -4.11 0.00 0.95      0.19  0.45  1.15  4.36     -  m114 m114_vet
resita                mod  cannon       -2.72 0.10 0.39      0.18  0.25  0.85  2.42     -  elite_resita resita
zis2                  mod  cannon       -2.72 0.10 0.39      0.18  0.25  0.95  2.77     -  zis2 zis2_guard
zis3                  mod  cannon       -2.72 0.10 0.39      0.18  0.25  0.95  2.77     -  zis3 zis3_41 zis3_42 +1
37mm_bofors           mod  cannon_small -1.69 0.00 0.34      0.16  0.35  0.70  1.69     -  37mm_bofors
75mm_leig18           mod  cannon_small -1.94 0.00 0.09      0.16  0.30  1.00  1.99     -  75mm_leig18
sfh18                 mod  cannon_heavy -3.39 0.01 0.81      0.16  0.71  1.11  3.54     -  sfh18 sfh18_ger2
bs3                   mod  cannon_heavy -4.16 0.00 0.59      0.14  0.55  1.15  4.71     -  bs3 bs3_guard
flak18                mod  cannon_heavy -3.46 0.03 0.70      0.14  1.28  1.47  3.36     -  flak18 flak37 flak37_ger2
lefh18                mod  cannon       -3.42 0.00 0.72      0.13  0.55  0.95  3.77     -  lefh18 lefh18_ger2
skoda_75mm_gebirgskanone mod  cannon_small -1.57 0.00 0.65      0.13  0.30  0.85  2.87     -  skoda_75mm_gebirgskanone
nebelwerfer41         mod  cannon       -2.38 0.00 0.29      0.12  0.40  0.80  2.68     -  nebelwerfer41 +1
40mm_bofors           mod  cannon       -3.44 0.00 0.84      0.11  0.10  1.00  3.39     -  bofors
type4_75mm            mod  cannon       -3.44 0.00 0.83      0.11  0.10  1.00  3.49     -  type4_75mm +1
m8_howitzer           mod  cannon_small -2.61 0.00 0.49      0.09  0.25  0.65  2.91     -  m8_howitzer
52k                   mod  cannon_heavy -3.56 -0.04 0.60     0.09  0.09  1.04  4.46     -  np_52k np_52k_43 +1
oerlikon              mod  cannon_small -1.51 -0.01 0.70     0.09  0.46  0.96  2.91     -  oerlikon
pak44                 mod  cannon_heavy -4.01 0.01 0.00      0.09  0.14  1.16  4.16     -  pak44
qf2                   mod  cannon_small -1.86 0.02 0.75      0.09  0.12  0.77  1.86     -  qf2 qf2_40
type4_200mm           mod  cannon_small -1.81 -0.02 0.75     0.09  0.47  0.87  1.76     -  type4_200mm +1
2cm_flak38            mod  cannon_small 0.08 0.01 0.89       0.08  0.41  0.96  1.77     -  2cm_flak38
land_mattress         mod  cannon       -2.57 -0.01 0.73     0.08  0.26  0.96  2.57     -  land_mattress
nebelwerfer42         mod  cannon       -2.57 -0.01 0.73     0.08  0.29  0.96  2.22     -  nebelwerfer42
swg41                 mod  cannon       -2.13 -0.05 0.73     0.07  0.35  1.05  3.03     -  swg41
155mm_mle1917_schneider mod  cannon       -6.69 0.01 0.65      0.06  0.06  0.91  7.29     -  155mm_mle1917
76mm_m1909            mod  cannon       -2.69 0.00 0.70      0.06  0.25  0.65  2.94     -  76mm_m1909 76mm_m1909_bul +1
m30_1938              mod  cannon       -3.44 0.00 0.59      0.06  0.60  0.95  3.69     -  m30_1938 m30_1938_41
pm_38                 mod  cannon_small -2.69 0.00 0.64      0.06  0.35  0.70  1.64     -  pm_38 pm_38_vet sgrw_42 +1
bl6                   mod  cannon       -4.80 0.02 1.23      0.05  0.68  1.48  4.85     -  bl6
flak36a               mod  cannon_heavy -4.10 0.00 0.63      0.05  0.05  1.30  4.45     -  flak18a flak36a +2
pak47                 mod  cannon_small -2.20 0.00 0.64      0.05  0.50  0.70  2.25     -  pak47
pak57                 mod  cannon       -2.20 0.00 0.64      0.05  0.50  0.70  2.25     -  pak57
pdr25                 mod  cannon       -2.60 0.01 0.91      0.05  0.71  1.06  3.15     -  pdr25 pdr25_vet
20mmscotti            mod  cannon_small -1.86 0.02 0.75      0.04  0.18  0.87  1.91     -  22
pak40                 mod  cannon       -3.11 0.01 0.59      0.04  0.44  0.99  3.81     -  np_pak40
pak38                 mod  cannon       -2.26 0.00 0.59      0.04  0.40  0.85  2.31     -  pak38 pak38_elite +1
pak40                 mod  cannon       -3.11 0.01 0.59      0.04  0.44  0.99  3.81     -  pak40 pak40_ger2
bl45                  mod  cannon_heavy -3.37 0.02 0.86      0.03  0.72  0.97  3.37     -  bl45
pak43                 mod  cannon_heavy -3.77 0.00 0.41      0.03  0.40  1.25  3.87     -  pak43 pak43_vet
raketenwerfer         mod  cannon       -1.53 0.00 0.36      0.02  0.25  0.65  1.93     -  raketenwerfer
t90_75m               mod  cannon       -2.23 0.00 0.84      0.02  0.25  0.75  2.28     -  t90_75m
qf6                   mod  cannon       -2.85 0.05 0.82      0.00  0.40  0.95  3.10     -  m1_57mm qf6 qf6_42 qf6_43
cannone9053           mod  cannon       -3.27 0.03 0.48     -0.02  1.03  1.37  3.22     -  cannone9053
obice210              mod  cannon       -5.13 0.01 0.51     -0.03  1.11  1.11  0.68     -  obice210
2cm_flakvierling38    mod  cannon       -1.34 0.03 0.75     -0.04  0.27  1.27  4.09     -  2cm_flakvierling38
37_mm_flak_36         mod  cannon_small -2.56 0.03 0.75     -0.06  0.18  1.17  3.81     -  37mm_flak_36
type96_150mm          mod  cannon_heavy -4.38 0.01 0.75     -0.08  0.46  0.96  4.53     -  type96_150mm
obice14940            mod  cannon       -3.44 0.01 0.95     -0.09  0.66  0.86  4.34     -  obice14940
cannone7527           mod  cannon       -2.80 0.01 1.01     -0.10  0.21  0.76  2.35     -  cannone7527
m3cannon              mod  cannon_small -2.02 -0.01 0.61    -0.12  0.19  0.86  1.97     -  m3cannon
pak36                 mod  cannon_small -1.97 0.00 0.84     -0.12  0.25  0.95  2.22     -  pak36 pak36_41 pak36_ger2
t90_105m              mod  cannon       -2.23 0.00 0.84     -0.18  0.20  0.75  2.28     -  t91_105m
m37                   mod  cannon_small -2.46 0.01 0.67     -0.21  0.26  0.79  2.61     -  m37
m42                   mod  cannon       -2.46 0.01 0.67     -0.21  0.26  0.79  2.61     -  m42 m42_guard
m43                   mod  cannon       -2.46 0.01 0.67     -0.21  0.26  0.79  2.61     -  m43
sig33                 mod  cannon       -3.06 0.00 0.49     -0.31  0.40  0.95  3.06     -  15_cm_sig33
np_ml20               mod  cannon_heavy -4.16 0.02 0.56     -0.31  0.72  1.07  4.11     -  np_ml20
vickers               mod  cannon_heavy -3.24 0.01 0.75     -0.94  0.16  1.24  4.29     -  vickers
20_mm_breda_1935      mod  cannon_small -2.08 0.00 1.10     -0.98  0.05  0.60  1.93     -  20mm_breda_1935
155mm_longtom         mod  cannon_heavy -8.12 0.00 0.75     -1.22  0.00  1.30  6.27     -  longtom_155mm +1
m115                  mod  cannon_heavy -8.12 0.00 0.75     -1.22  0.00  1.30  6.27     -  m115 m115_vet
morser                mod  cannon_heavy -7.75 0.00 0.53     -1.25  0.00  1.45  9.35     -  17cm_kanone morser18
bl72                  mod  cannon_heavy -8.12 0.00 0.75     -1.27  0.00  1.30  6.27     -  bl72
```

## 8. Full pair table, before and after

```
Every allowed pair, one block per tractor model (first def named), one token per trailer model (first def named):
trailer before>after, metres the trailer reaches into the tractor body at the worst angle up to the limit; - = clear.
Pairs beyond the tow limit (light tractor, cannon_heavy gun) are not listed.

m4a3m (m4a3m, mod, 73 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 17cm_kanone ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-;
 2cm_flakvierling38 ->-; 37mm_bofors 0.06>-; 37mm_flak_36 ->-; 75mm_leig18 0.11>-; 76mm_m1909 ->-; bl45 0.38>-;
 bl6 0.61>-; bl72 ->-; bofors ->-; bs3 ->-; cannone7527 0.16>-; cannone9053 0.74>-; d1 0.31>-; elite_resita 0.57>-;
 flak18 0.78>-; flak18a ->-; flak38_wheeled ->-; k61 0.68>-; land_mattress 0.15>-; lefh18 0.57>-; longtom_155mm ->-;
 m114 0.68>-; m115 ->-; m1_57mm 0.39>-; m2a1l 0.79>-; m30_1938 0.32>-; m37 0.53>-; m3cannon 0.37>-; m42 0.53>-;
 m43 0.53>-; m5 1.19>-; m8_howitzer ->-; maxson 0.59>-; nebelwerfer41 0.06>-; nebelwerfer42 ->-; np_52k 0.17>-;
 np_m5cannon 0.73>-; np_ml20 0.30>-; np_pak40 0.56>-; obice14940 1.11>-; obice210 1.00>-; oerlikon 0.44>-;
 pak36 0.29>-; pak38 ->-; pak40 0.56>-; pak43 0.30>-; pak44 ->-; pak47 0.03>-; pak57 0.03>-; pdr25 0.38>-; pm_38 ->-;
 qf17 1.01>-; qf2 ->-; raketenwerfer ->-; sfh18 0.42>-; skoda_75mm_gebirgskanone ->-; swg41 0.11>-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; type96_150mm 0.07>-;
 vickers 0.07>-; zis2 0.57>-; zis3 0.57>-;

churchill_kangaroo (churchill_kangaroo, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 0.76>-;
 37mm_bofors 0.38>-; 37mm_flak_36 ->-; 75mm_leig18 0.41>-; 76mm_m1909 ->-; bl6 0.31>-; bofors ->-; cannone7527 0.17>-;
 cannone9053 ->-; elite_resita 0.72>-; flak37 0.10>-; flak38_wheeled ->-; k61 0.04>-; land_mattress ->-;
 lefh18 0.59>-; m1_57mm 0.39>-; m2a1l 0.86>-; m30_1938 0.20>-; m37 0.34>-; m3cannon 0.55>-; m42 0.34>-; m43 0.34>-;
 m5 0.95>-; m8_howitzer ->-; maxson 1.06>-; nebelwerfer41 0.45>-; nebelwerfer42 ->-; np_m5cannon 0.81>-;
 np_pak40 0.59>-; obice14940 0.71>-; obice210 0.40>-; oerlikon 0.55>-; pak36 0.41>-; pak38 0.13>-; pak40 0.59>-;
 pak47 0.05>-; pak57 0.05>-; pdr25 0.43>-; pm_38 ->-; qf17 0.65>-; qf2 ->-; raketenwerfer 0.05>-;
 skoda_75mm_gebirgskanone 0.35>-; swg41 0.40>-; t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-;
 type4_200mm 0.43>-; type4_75mm ->-; zis2 0.72>-; zis3 0.72>-;

3ro (3ro, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 0.29>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.10>-; flak37 0.07>-; flak38_wheeled ->-; k61 0.60>-; land_mattress ->-;
 lefh18 0.16>-; m1_57mm 0.07>-; m2a1l 0.36>-; m30_1938 ->-; m37 0.27>-; m3cannon 0.36>-; m42 0.27>-; m43 0.27>-;
 m5 0.90>-; m8_howitzer ->-; maxson 0.21>-; nebelwerfer41 0.07>-; nebelwerfer42 ->-; np_m5cannon 0.30>-;
 np_pak40 0.15>-; obice14940 0.07>-; obice210 0.39>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.15>-; pak47 ->-;
 pak57 ->-; pdr25 0.01>-; pm_38 ->-; qf17 0.60>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.10>-;
 zis3 0.10>-;

m15 (np_m15a1, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.12>-; 76mm_m1909 ->-; bl6 0.02>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.41>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.39>-; m30_1938 0.23>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.50>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.10>-; nebelwerfer42 ->-; np_m5cannon 0.33>-; np_pak40 0.22>-; obice14940 0.88>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.16>-; pak57 0.16>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.26>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-; zis3 0.16>-;

m16 (m16, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.19>-; 76mm_m1909 ->-; bl6 0.37>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.44>-; land_mattress ->-; lefh18 0.53>-;
 m1_57mm 0.15>-; m2a1l 0.69>-; m30_1938 0.27>-; m37 0.19>-; m3cannon 0.27>-; m42 0.19>-; m43 0.19>-; m5 0.80>-;
 m8_howitzer ->-; maxson 0.17>-; nebelwerfer41 0.06>-; nebelwerfer42 ->-; np_m5cannon 0.67>-; np_pak40 0.52>-;
 obice14940 0.48>-; obice210 0.44>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.52>-; pak47 0.17>-; pak57 0.17>-;
 pdr25 0.04>-; pm_38 ->-; qf17 0.52>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-;
 zis3 0.16>-;

ba64 (ba64, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.15>-; 76mm_m1909 ->-; bl6 0.36>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.51>-; flak37 ->-; flak38_wheeled 0.06>-; k61 0.28>-; land_mattress ->-;
 lefh18 0.53>-; m1_57mm 0.23>-; m2a1l 0.77>-; m30_1938 0.22>-; m37 0.11>-; m3cannon 0.18>-; m42 0.11>-; m43 0.11>-;
 m5 0.68>-; m8_howitzer ->-; maxson 0.29>-; nebelwerfer41 0.20>-; nebelwerfer42 ->-; np_m5cannon 0.70>-;
 np_pak40 0.50>-; obice14940 0.19>-; obice210 0.38>-; oerlikon 0.06>-; pak36 0.13>-; pak38 0.17>-; pak40 0.50>-;
 pak47 0.15>-; pak57 0.15>-; pdr25 0.22>-; pm_38 0.04>-; qf17 0.43>-; qf2 ->-; raketenwerfer ->-;
 skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm 0.09>-; type41_mountaingun ->-;
 type4_200mm ->-; type4_75mm ->-; zis2 0.51>-; zis3 0.51>-;

sdkfz251_d (sdkfz251_1, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.05>-; 76mm_m1909 ->-; bl6 0.17>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.25>-; flak37 ->-; flak38_wheeled ->-; k61 0.22>-; land_mattress ->-; lefh18 0.33>-;
 m1_57mm 0.13>-; m2a1l 0.48>-; m30_1938 0.08>-; m37 0.12>-; m3cannon 0.15>-; m42 0.12>-; m43 0.12>-; m5 0.74>-;
 m8_howitzer ->-; maxson 0.16>-; nebelwerfer41 0.07>-; nebelwerfer42 ->-; np_m5cannon 0.45>-; np_pak40 0.31>-;
 obice14940 0.64>-; obice210 0.29>-; oerlikon ->-; pak36 ->-; pak38 0.04>-; pak40 0.31>-; pak47 0.01>-; pak57 0.01>-;
 pdr25 0.08>-; pm_38 ->-; qf17 0.52>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.25>-;
 zis3 0.25>-;

gmc_eng (gmc_eng, mod, 57 trailer models):
  155mm_mle1917 0.04>-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 0.09>-;
 37mm_bofors 0.24>-; 37mm_flak_36 0.08>-; 75mm_leig18 0.49>-; 76mm_m1909 0.20>-; bl6 0.34>-; bofors 0.04>-;
 cannone7527 0.10>-; cannone9053 ->-; elite_resita 0.44>-; flak37 0.08>-; flak38_wheeled ->-; k61 0.37>-;
 land_mattress 0.04>-; lefh18 0.48>-; m1_57mm 0.42>-; m2a1l 0.67>-; m30_1938 0.54>-; m37 0.17>-; m3cannon 0.24>-;
 m42 0.17>-; m43 0.17>-; m5 0.72>-; m8_howitzer 0.12>-; maxson 0.49>-; nebelwerfer41 0.37>-; nebelwerfer42 0.07>-;
 np_m5cannon 0.61>-; np_pak40 0.49>-; obice14940 0.65>-; obice210 0.45>-; oerlikon 0.28>-; pak36 0.18>-; pak38 0.42>-;
 pak40 0.49>-; pak47 0.49>-; pak57 0.49>-; pdr25 0.29>-; pm_38 0.28>-; qf17 0.58>-; qf2 ->-; raketenwerfer ->-;
 skoda_75mm_gebirgskanone 0.40>-; swg41 0.05>-; t90_75m 0.18>-; t91_105m 0.10>-; type2_20mm ->-;
 type41_mountaingun ->-; type4_200mm 0.24>-; type4_75mm 0.04>-; zis2 0.44>-; zis3 0.44>-;

np_sdkfz251_1/sdkfz251_1 (np_sdkfz251_1, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.04>-; 76mm_m1909 ->-; bl6 0.13>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 ->-; flak38_wheeled ->-; k61 0.08>-; land_mattress ->-; lefh18 0.26>-;
 m1_57mm 0.08>-; m2a1l 0.46>-; m30_1938 0.05>-; m37 0.06>-; m3cannon 0.13>-; m42 0.06>-; m43 0.06>-; m5 0.72>-;
 m8_howitzer ->-; maxson 0.13>-; nebelwerfer41 0.03>-; nebelwerfer42 ->-; np_m5cannon 0.44>-; np_pak40 0.24>-;
 obice14940 0.40>-; obice210 0.27>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 ->-; pak57 ->-;
 pdr25 0.06>-; pm_38 ->-; qf17 0.49>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.01>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.21>-;
 zis3 0.21>-;

sdkfz251_10 (np_sdkfz251_10, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.04>-; 76mm_m1909 ->-; bl6 0.13>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 ->-; flak38_wheeled ->-; k61 0.08>-; land_mattress ->-; lefh18 0.26>-;
 m1_57mm 0.08>-; m2a1l 0.46>-; m30_1938 0.05>-; m37 0.06>-; m3cannon 0.13>-; m42 0.06>-; m43 0.06>-; m5 0.72>-;
 m8_howitzer ->-; maxson 0.13>-; nebelwerfer41 0.03>-; nebelwerfer42 ->-; np_m5cannon 0.44>-; np_pak40 0.24>-;
 obice14940 0.40>-; obice210 0.27>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 ->-; pak57 ->-;
 pdr25 0.06>-; pm_38 ->-; qf17 0.49>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.01>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.21>-;
 zis3 0.21>-;

sdkfz251_16 (np_sdkfz251_16, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.04>-; 76mm_m1909 ->-; bl6 0.13>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 ->-; flak38_wheeled ->-; k61 0.08>-; land_mattress ->-; lefh18 0.26>-;
 m1_57mm 0.08>-; m2a1l 0.46>-; m30_1938 0.05>-; m37 0.06>-; m3cannon 0.13>-; m42 0.06>-; m43 0.06>-; m5 0.72>-;
 m8_howitzer ->-; maxson 0.13>-; nebelwerfer41 0.03>-; nebelwerfer42 ->-; np_m5cannon 0.44>-; np_pak40 0.24>-;
 obice14940 0.40>-; obice210 0.27>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 ->-; pak57 ->-;
 pdr25 0.06>-; pm_38 ->-; qf17 0.49>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.01>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.21>-;
 zis3 0.21>-;

sdkfz251_17 (np_sdkfz251_17, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.04>-; 76mm_m1909 ->-; bl6 0.16>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 ->-; flak38_wheeled ->-; k61 0.08>-; land_mattress ->-; lefh18 0.26>-;
 m1_57mm 0.08>-; m2a1l 0.46>-; m30_1938 0.06>-; m37 0.11>-; m3cannon 0.13>-; m42 0.11>-; m43 0.11>-; m5 0.72>-;
 m8_howitzer ->-; maxson 0.13>-; nebelwerfer41 0.03>-; nebelwerfer42 ->-; np_m5cannon 0.44>-; np_pak40 0.24>-;
 obice14940 0.40>-; obice210 0.27>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 ->-; pak57 ->-;
 pdr25 0.06>-; pm_38 ->-; qf17 0.49>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.01>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.21>-;
 zis3 0.21>-;

np_sdkfz251_1/sdkfz251_1 (np_sdkfz251_1_late_single, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.04>-; 76mm_m1909 ->-; bl6 0.13>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 ->-; flak38_wheeled ->-; k61 0.08>-; land_mattress ->-; lefh18 0.26>-;
 m1_57mm 0.08>-; m2a1l 0.46>-; m30_1938 0.05>-; m37 0.06>-; m3cannon 0.13>-; m42 0.06>-; m43 0.06>-; m5 0.72>-;
 m8_howitzer ->-; maxson 0.13>-; nebelwerfer41 0.03>-; nebelwerfer42 ->-; np_m5cannon 0.44>-; np_pak40 0.24>-;
 obice14940 0.40>-; obice210 0.27>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 ->-; pak57 ->-;
 pdr25 0.06>-; pm_38 ->-; qf17 0.49>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.01>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.21>-;
 zis3 0.21>-;

sdkfz251_1w (np_sdkfz251_1w, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.04>-; 76mm_m1909 ->-; bl6 0.13>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 ->-; flak38_wheeled ->-; k61 0.08>-; land_mattress ->-; lefh18 0.26>-;
 m1_57mm 0.08>-; m2a1l 0.46>-; m30_1938 0.05>-; m37 0.06>-; m3cannon 0.13>-; m42 0.06>-; m43 0.06>-; m5 0.72>-;
 m8_howitzer ->-; maxson 0.13>-; nebelwerfer41 0.03>-; nebelwerfer42 ->-; np_m5cannon 0.44>-; np_pak40 0.24>-;
 obice14940 0.40>-; obice210 0.27>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 ->-; pak57 ->-;
 pdr25 0.06>-; pm_38 ->-; qf17 0.49>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.01>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.21>-;
 zis3 0.21>-;

sdkfz251_9 (np_sdkfz251_9, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.04>-; 76mm_m1909 ->-; bl6 0.13>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 ->-; flak38_wheeled ->-; k61 0.08>-; land_mattress ->-; lefh18 0.26>-;
 m1_57mm 0.08>-; m2a1l 0.46>-; m30_1938 0.05>-; m37 0.06>-; m3cannon 0.13>-; m42 0.06>-; m43 0.06>-; m5 0.72>-;
 m8_howitzer ->-; maxson 0.13>-; nebelwerfer41 0.03>-; nebelwerfer42 ->-; np_m5cannon 0.44>-; np_pak40 0.24>-;
 obice14940 0.40>-; obice210 0.27>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 ->-; pak57 ->-;
 pdr25 0.06>-; pm_38 ->-; qf17 0.49>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.01>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.21>-;
 zis3 0.21>-;

sdkfz251_hun (np_sdkfz251_hun, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.04>-; 76mm_m1909 ->-; bl6 0.13>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 ->-; flak38_wheeled ->-; k61 0.08>-; land_mattress ->-; lefh18 0.26>-;
 m1_57mm 0.08>-; m2a1l 0.46>-; m30_1938 0.05>-; m37 0.06>-; m3cannon 0.13>-; m42 0.06>-; m43 0.06>-; m5 0.72>-;
 m8_howitzer ->-; maxson 0.13>-; nebelwerfer41 0.03>-; nebelwerfer42 ->-; np_m5cannon 0.44>-; np_pak40 0.24>-;
 obice14940 0.40>-; obice210 0.27>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 ->-; pak57 ->-;
 pdr25 0.06>-; pm_38 ->-; qf17 0.49>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.01>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.21>-;
 zis3 0.21>-;

universal (universal, base game model copied into the mod by towbase, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 0.02>-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.01>-; 76mm_m1909 0.07>-; bl6 0.17>-; bofors ->-;
 cannone7527 0.02>-; cannone9053 ->-; elite_resita 0.23>-; flak37 0.16>-; flak38_wheeled ->-; k61 0.70>-;
 land_mattress ->-; lefh18 0.41>-; m1_57mm 0.36>-; m2a1l 0.43>-; m30_1938 0.52>-; m37 ->-; m3cannon ->-;
 m42 ->-; m43 ->-; m5 0.40>-; m8_howitzer 0.05>-; maxson ->-; nebelwerfer41 0.34>-; nebelwerfer42 0.08>-;
 np_m5cannon 0.35>-; np_pak40 0.43>-; obice14940 ->-; obice210 0.48>-; oerlikon 0.20>-; pak36 0.07>-;
 pak38 0.36>-; pak40 0.43>-; pak47 0.35>-; pak57 0.35>-; pdr25 0.28>-; pm_38 0.08>-; qf17 0.41>-;
 qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.21>-; swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-;
 type41_mountaingun 0.06>-; type4_200mm 0.13>-; type4_75mm ->-; zis2 0.23>-; zis3 0.23>-;

gaz67b (gaz67b, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 0.15>-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors 0.27>-; 37mm_flak_36 ->-; 75mm_leig18 0.44>-; 76mm_m1909 ->-; bl6 0.28>-; bofors ->-; cannone7527 0.05>-;
 cannone9053 ->-; elite_resita 0.39>-; flak37 0.01>-; flak38_wheeled 0.09>-; k61 0.62>-; land_mattress ->-;
 lefh18 0.43>-; m1_57mm 0.20>-; m2a1l 0.62>-; m30_1938 0.38>-; m37 0.07>-; m3cannon 0.14>-; m42 0.07>-; m43 0.07>-;
 m5 0.67>-; m8_howitzer 0.03>-; maxson 0.42>-; nebelwerfer41 0.30>-; nebelwerfer42 ->-; np_m5cannon 0.56>-;
 np_pak40 0.41>-; obice14940 ->-; obice210 0.54>-; oerlikon 0.14>-; pak36 0.12>-; pak38 0.30>-; pak40 0.41>-;
 pak47 0.31>-; pak57 0.31>-; pdr25 0.24>-; pm_38 0.20>-; qf17 0.39>-; qf2 0.01>-; raketenwerfer 0.18>-;
 skoda_75mm_gebirgskanone 0.25>-; swg41 0.03>-; t90_75m 0.12>-; t91_105m ->-; type2_20mm 0.29>-;
 type41_mountaingun ->-; type4_200mm 0.09>-; type4_75mm ->-; zis2 0.39>-; zis3 0.39>-;

willys50 (np_willys50, mod, 57 trailer models):
  155mm_mle1917 0.02>-; 15_cm_sig33 0.01>-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 0.05>-;
 37mm_bofors 0.10>-; 37mm_flak_36 0.05>-; 75mm_leig18 0.47>-; 76mm_m1909 0.17>-; bl6 0.23>-; bofors 0.01>-;
 cannone7527 0.10>-; cannone9053 ->-; elite_resita 0.40>-; flak37 0.06>-; flak38_wheeled 0.09>-; k61 0.39>-;
 land_mattress 0.01>-; lefh18 0.44>-; m1_57mm 0.35>-; m2a1l 0.63>-; m30_1938 0.52>-; m37 0.12>-; m3cannon 0.12>-;
 m42 0.12>-; m43 0.12>-; m5 0.66>-; m8_howitzer 0.08>-; maxson 0.42>-; nebelwerfer41 0.34>-; nebelwerfer42 0.07>-;
 np_m5cannon 0.57>-; np_pak40 0.46>-; obice14940 ->-; obice210 0.39>-; oerlikon 0.24>-; pak36 0.14>-; pak38 0.39>-;
 pak40 0.46>-; pak47 0.45>-; pak57 0.45>-; pdr25 0.21>-; pm_38 0.25>-; qf17 0.46>-; qf2 ->-; raketenwerfer ->-;
 skoda_75mm_gebirgskanone 0.36>-; swg41 0.02>-; t90_75m 0.14>-; t91_105m 0.07>-; type2_20mm 0.20>-;
 type41_mountaingun ->-; type4_200mm 0.20>-; type4_75mm 0.02>-; zis2 0.40>-; zis3 0.40>-;

willysat (np_willysat, mod, 57 trailer models):
  155mm_mle1917 0.02>-; 15_cm_sig33 0.01>-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 0.05>-;
 37mm_bofors 0.10>-; 37mm_flak_36 0.05>-; 75mm_leig18 0.47>-; 76mm_m1909 0.17>-; bl6 0.23>-; bofors 0.01>-;
 cannone7527 0.10>-; cannone9053 ->-; elite_resita 0.40>-; flak37 0.06>-; flak38_wheeled 0.09>-; k61 0.39>-;
 land_mattress 0.01>-; lefh18 0.44>-; m1_57mm 0.35>-; m2a1l 0.63>-; m30_1938 0.52>-; m37 0.12>-; m3cannon 0.12>-;
 m42 0.12>-; m43 0.12>-; m5 0.66>-; m8_howitzer 0.08>-; maxson 0.42>-; nebelwerfer41 0.34>-; nebelwerfer42 0.07>-;
 np_m5cannon 0.57>-; np_pak40 0.46>-; obice14940 ->-; obice210 0.39>-; oerlikon 0.24>-; pak36 0.14>-; pak38 0.39>-;
 pak40 0.46>-; pak47 0.45>-; pak57 0.45>-; pdr25 0.21>-; pm_38 0.25>-; qf17 0.46>-; qf2 ->-; raketenwerfer ->-;
 skoda_75mm_gebirgskanone 0.36>-; swg41 0.02>-; t90_75m 0.14>-; t91_105m 0.07>-; type2_20mm 0.20>-;
 type41_mountaingun ->-; type4_200mm 0.20>-; type4_75mm 0.02>-; zis2 0.40>-; zis3 0.40>-;

np_willysmb/willysmb (np_willysmb, mod, 57 trailer models):
  155mm_mle1917 0.02>-; 15_cm_sig33 0.01>-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 0.05>-;
 37mm_bofors 0.10>-; 37mm_flak_36 0.05>-; 75mm_leig18 0.47>-; 76mm_m1909 0.17>-; bl6 0.23>-; bofors 0.01>-;
 cannone7527 0.10>-; cannone9053 ->-; elite_resita 0.40>-; flak37 0.06>-; flak38_wheeled 0.09>-; k61 0.39>-;
 land_mattress 0.01>-; lefh18 0.44>-; m1_57mm 0.35>-; m2a1l 0.63>-; m30_1938 0.52>-; m37 0.12>-; m3cannon 0.12>-;
 m42 0.12>-; m43 0.12>-; m5 0.66>-; m8_howitzer 0.08>-; maxson 0.42>-; nebelwerfer41 0.34>-; nebelwerfer42 0.07>-;
 np_m5cannon 0.57>-; np_pak40 0.46>-; obice14940 ->-; obice210 0.39>-; oerlikon 0.24>-; pak36 0.14>-; pak38 0.39>-;
 pak40 0.46>-; pak47 0.45>-; pak57 0.45>-; pdr25 0.21>-; pm_38 0.25>-; qf17 0.46>-; qf2 ->-; raketenwerfer ->-;
 skoda_75mm_gebirgskanone 0.36>-; swg41 0.02>-; t90_75m 0.14>-; t91_105m 0.07>-; type2_20mm 0.20>-;
 type41_mountaingun ->-; type4_200mm 0.20>-; type4_75mm 0.02>-; zis2 0.40>-; zis3 0.40>-;

willysmb_en (np_willysmb_en, mod, 57 trailer models):
  155mm_mle1917 0.02>-; 15_cm_sig33 0.01>-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 0.05>-;
 37mm_bofors 0.10>-; 37mm_flak_36 0.05>-; 75mm_leig18 0.47>-; 76mm_m1909 0.17>-; bl6 0.23>-; bofors 0.01>-;
 cannone7527 0.10>-; cannone9053 ->-; elite_resita 0.40>-; flak37 0.06>-; flak38_wheeled 0.09>-; k61 0.39>-;
 land_mattress 0.01>-; lefh18 0.44>-; m1_57mm 0.35>-; m2a1l 0.63>-; m30_1938 0.52>-; m37 0.12>-; m3cannon 0.12>-;
 m42 0.12>-; m43 0.12>-; m5 0.66>-; m8_howitzer 0.08>-; maxson 0.42>-; nebelwerfer41 0.34>-; nebelwerfer42 0.07>-;
 np_m5cannon 0.57>-; np_pak40 0.46>-; obice14940 ->-; obice210 0.39>-; oerlikon 0.24>-; pak36 0.14>-; pak38 0.39>-;
 pak40 0.46>-; pak47 0.45>-; pak57 0.45>-; pdr25 0.21>-; pm_38 0.25>-; qf17 0.46>-; qf2 ->-; raketenwerfer ->-;
 skoda_75mm_gebirgskanone 0.36>-; swg41 0.02>-; t90_75m 0.14>-; t91_105m 0.07>-; type2_20mm 0.20>-;
 type41_mountaingun ->-; type4_200mm 0.20>-; type4_75mm 0.02>-; zis2 0.40>-; zis3 0.40>-;

t48 (np_t48, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.12>-; 76mm_m1909 ->-; bl6 0.19>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.41>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.39>-; m30_1938 0.23>-; m37 0.11>-; m3cannon ->-; m42 0.11>-; m43 0.11>-; m5 0.65>-;
 m8_howitzer ->-; maxson 0.17>-; nebelwerfer41 0.10>-; nebelwerfer42 ->-; np_m5cannon 0.33>-; np_pak40 0.22>-;
 obice14940 0.63>-; obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.16>-; pak57 0.16>-;
 pdr25 0.13>-; pm_38 ->-; qf17 0.61>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-;
 zis3 0.16>-;

bedford_eng (bedford_eng, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.08>-; 76mm_m1909 ->-; bl6 0.17>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.30>-; flak37 ->-; flak38_wheeled ->-; k61 0.05>-; land_mattress ->-; lefh18 0.34>-;
 m1_57mm 0.25>-; m2a1l 0.55>-; m30_1938 0.19>-; m37 ->-; m3cannon 0.07>-; m42 ->-; m43 ->-; m5 0.64>-;
 m8_howitzer ->-; maxson 0.24>-; nebelwerfer41 0.17>-; nebelwerfer42 ->-; np_m5cannon 0.49>-; np_pak40 0.33>-;
 obice14940 0.38>-; obice210 0.29>-; oerlikon 0.10>-; pak36 0.05>-; pak38 0.20>-; pak40 0.33>-; pak47 0.10>-;
 pak57 0.10>-; pdr25 0.19>-; pm_38 ->-; qf17 0.37>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.03>-;
 swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm 0.03>-; type4_75mm ->-;
 zis2 0.30>-; zis3 0.30>-;

blitz3_6eng (blitz3_6eng, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.19>-; 76mm_m1909 ->-; bl6 0.15>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.09>-; flak37 ->-; flak38_wheeled ->-; k61 0.18>-; land_mattress ->-; lefh18 0.17>-;
 m1_57mm 0.09>-; m2a1l 0.37>-; m30_1938 0.20>-; m37 0.01>-; m3cannon 0.09>-; m42 0.01>-; m43 0.01>-; m5 0.62>-;
 m8_howitzer ->-; maxson 0.20>-; nebelwerfer41 0.07>-; nebelwerfer42 ->-; np_m5cannon 0.35>-; np_pak40 0.18>-;
 obice14940 0.59>-; obice210 0.33>-; oerlikon ->-; pak36 ->-; pak38 0.12>-; pak40 0.18>-; pak47 0.15>-; pak57 0.15>-;
 pdr25 0.01>-; pm_38 ->-; qf17 0.50>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.11>-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.09>-;
 zis3 0.09>-;

steyr_rso (steyr_rso, mod, 73 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 17cm_kanone ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-;
 2cm_flakvierling38 0.07>-; 37mm_bofors 0.36>-; 37mm_flak_36 0.03>-; 75mm_leig18 0.50>-; 76mm_m1909 0.10>-;
 bl45 0.55>-; bl6 0.19>-; bl72 ->-; bofors ->-; bs3 0.20>-; cannone7527 0.08>-; cannone9053 ->-; d1 0.41>-;
 elite_resita 0.36>-; flak18 0.03>-; flak18a 0.01>-; flak38_wheeled ->-; k61 0.45>-; land_mattress ->-; lefh18 0.41>-;
 longtom_155mm ->-; m114 0.49>-; m115 ->-; m1_57mm 0.36>-; m2a1l 0.57>-; m30_1938 0.45>-; m37 0.06>-; m3cannon 0.05>-;
 m42 0.06>-; m43 0.06>-; m5 0.57>-; m8_howitzer 0.03>-; maxson 0.55>-; nebelwerfer41 0.34>-; nebelwerfer42 0.05>-;
 np_52k 0.04>-; np_m5cannon 0.50>-; np_ml20 0.18>-; np_pak40 0.43>-; obice14940 0.49>-; obice210 0.35>-;
 oerlikon 0.25>-; pak36 0.14>-; pak38 0.38>-; pak40 0.43>-; pak43 0.22>-; pak44 0.32>-; pak47 0.41>-; pak57 0.41>-;
 pdr25 0.25>-; pm_38 0.24>-; qf17 0.39>-; qf2 ->-; raketenwerfer ->-; sfh18 0.62>-; skoda_75mm_gebirgskanone 0.37>-;
 swg41 0.01>-; t90_75m 0.17>-; t91_105m 0.06>-; type2_20mm 0.05>-; type41_mountaingun ->-; type4_200mm 0.20>-;
 type4_75mm ->-; type96_150mm 0.39>-; vickers ->-; zis2 0.36>-; zis3 0.36>-;

willysmb/willysmb (willysmb, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors 0.03>-; 37mm_flak_36 ->-; 75mm_leig18 0.30>-; 76mm_m1909 0.05>-; bl6 0.24>-; bofors ->-;
 cannone7527 0.05>-; cannone9053 ->-; elite_resita 0.39>-; flak37 0.01>-; flak38_wheeled ->-; k61 0.40>-;
 land_mattress ->-; lefh18 0.43>-; m1_57mm 0.29>-; m2a1l 0.62>-; m30_1938 0.43>-; m37 0.07>-; m3cannon 0.14>-;
 m42 0.07>-; m43 0.07>-; m5 0.60>-; m8_howitzer 0.03>-; maxson 0.41>-; nebelwerfer41 0.30>-; nebelwerfer42 0.02>-;
 np_m5cannon 0.55>-; np_pak40 0.37>-; obice14940 ->-; obice210 0.38>-; oerlikon 0.17>-; pak36 0.12>-; pak38 0.33>-;
 pak40 0.37>-; pak47 0.36>-; pak57 0.36>-; pdr25 0.24>-; pm_38 0.20>-; qf17 0.46>-; qf2 ->-; raketenwerfer ->-;
 skoda_75mm_gebirgskanone 0.26>-; swg41 ->-; t90_75m 0.12>-; t91_105m 0.01>-; type2_20mm 0.24>-;
 type41_mountaingun ->-; type4_200mm 0.14>-; type4_75mm ->-; zis2 0.39>-; zis3 0.39>-;

t20 (t20, mod, 73 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 17cm_kanone ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-;
 2cm_flakvierling38 ->-; 37mm_bofors 0.03>-; 37mm_flak_36 ->-; 75mm_leig18 0.14>-; 76mm_m1909 ->-; bl45 0.38>-;
 bl6 0.08>-; bl72 ->-; bofors ->-; bs3 0.19>-; cannone7527 ->-; cannone9053 ->-; d1 0.46>-; elite_resita 0.15>-;
 flak18 ->-; flak18a ->-; flak38_wheeled 0.04>-; k61 0.62>-; land_mattress ->-; lefh18 0.24>-; longtom_155mm ->-;
 m114 0.32>-; m115 ->-; m1_57mm 0.14>-; m2a1l 0.38>-; m30_1938 0.31>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-;
 m5 0.54>-; m8_howitzer ->-; maxson 0.18>-; nebelwerfer41 0.17>-; nebelwerfer42 ->-; np_52k ->-; np_m5cannon 0.32>-;
 np_ml20 0.16>-; np_pak40 0.23>-; obice14940 0.10>-; obice210 0.43>-; oerlikon 0.07>-; pak36 ->-; pak38 0.18>-;
 pak40 0.23>-; pak43 ->-; pak44 ->-; pak47 0.22>-; pak57 0.22>-; pdr25 0.09>-; pm_38 ->-; qf17 0.31>-; qf2 ->-;
 raketenwerfer ->-; sfh18 0.49>-; skoda_75mm_gebirgskanone 0.05>-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm 0.14>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; type96_150mm 0.23>-; vickers ->-;
 zis2 0.15>-; zis3 0.15>-;

sdkfz4 (sdkfz4, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 0.05>-;
 37mm_bofors 0.01>-; 37mm_flak_36 0.05>-; 75mm_leig18 0.20>-; 76mm_m1909 ->-; bl6 0.10>-; bofors 0.02>-;
 cannone7527 0.04>-; cannone9053 ->-; elite_resita 0.24>-; flak37 0.20>-; flak38_wheeled ->-; k61 0.62>-;
 land_mattress 0.01>-; lefh18 0.45>-; m1_57mm 0.36>-; m2a1l 0.39>-; m30_1938 0.34>-; m37 ->-; m3cannon ->-; m42 ->-;
 m43 ->-; m5 0.37>-; m8_howitzer ->-; maxson 0.51>-; nebelwerfer41 0.37>-; nebelwerfer42 0.01>-; np_m5cannon 0.22>-;
 np_pak40 0.43>-; obice14940 ->-; obice210 0.40>-; oerlikon 0.20>-; pak36 0.07>-; pak38 0.25>-; pak40 0.43>-;
 pak47 0.28>-; pak57 0.28>-; pdr25 0.01>-; pm_38 0.16>-; qf17 0.41>-; qf2 ->-; raketenwerfer ->-;
 skoda_75mm_gebirgskanone 0.21>-; swg41 0.03>-; t90_75m 0.08>-; t91_105m 0.04>-; type2_20mm 0.09>-;
 type41_mountaingun ->-; type4_200mm 0.20>-; type4_75mm 0.02>-; zis2 0.24>-; zis3 0.24>-;

bedford (bedford, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.08>-; 76mm_m1909 ->-; bl6 0.17>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.30>-; flak37 ->-; flak38_wheeled ->-; k61 0.05>-; land_mattress ->-; lefh18 0.34>-;
 m1_57mm 0.25>-; m2a1l 0.55>-; m30_1938 0.19>-; m37 ->-; m3cannon 0.07>-; m42 ->-; m43 ->-; m5 0.61>-;
 m8_howitzer ->-; maxson 0.24>-; nebelwerfer41 0.17>-; nebelwerfer42 ->-; np_m5cannon 0.49>-; np_pak40 0.33>-;
 obice14940 0.41>-; obice210 0.29>-; oerlikon 0.10>-; pak36 0.05>-; pak38 0.20>-; pak40 0.33>-; pak47 0.10>-;
 pak57 0.10>-; pdr25 0.19>-; pm_38 ->-; qf17 0.37>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.03>-;
 swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm 0.03>-; type4_75mm ->-;
 zis2 0.30>-; zis3 0.30>-;

isuzutx40 (isuzutx40, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.18>-; 76mm_m1909 ->-; bl6 0.22>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.35>-; flak37 ->-; flak38_wheeled ->-; k61 0.32>-; land_mattress ->-; lefh18 0.39>-;
 m1_57mm 0.16>-; m2a1l 0.60>-; m30_1938 0.29>-; m37 0.04>-; m3cannon 0.11>-; m42 0.04>-; m43 0.04>-; m5 0.60>-;
 m8_howitzer ->-; maxson 0.28>-; nebelwerfer41 0.15>-; nebelwerfer42 ->-; np_m5cannon 0.53>-; np_pak40 0.37>-;
 obice14940 0.43>-; obice210 0.29>-; oerlikon 0.06>-; pak36 0.09>-; pak38 0.20>-; pak40 0.37>-; pak47 0.23>-;
 pak57 0.23>-; pdr25 0.09>-; pm_38 0.06>-; qf17 0.41>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.18>-;
 swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm 0.02>-; type4_75mm ->-;
 zis2 0.35>-; zis3 0.35>-;

isuzutx40_aa (isuzutx40_aa, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.18>-; 76mm_m1909 ->-; bl6 0.22>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.35>-; flak37 ->-; flak38_wheeled ->-; k61 0.32>-; land_mattress ->-; lefh18 0.39>-;
 m1_57mm 0.16>-; m2a1l 0.60>-; m30_1938 0.29>-; m37 0.04>-; m3cannon 0.11>-; m42 0.04>-; m43 0.04>-; m5 0.60>-;
 m8_howitzer ->-; maxson 0.28>-; nebelwerfer41 0.15>-; nebelwerfer42 ->-; np_m5cannon 0.53>-; np_pak40 0.37>-;
 obice14940 0.38>-; obice210 0.29>-; oerlikon 0.06>-; pak36 0.09>-; pak38 0.20>-; pak40 0.37>-; pak47 0.23>-;
 pak57 0.23>-; pdr25 0.09>-; pm_38 0.06>-; qf17 0.41>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.18>-;
 swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm 0.02>-; type4_75mm ->-;
 zis2 0.35>-; zis3 0.35>-;

isuzutx40_eng (isuzutx40_eng, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.18>-; 76mm_m1909 ->-; bl6 0.22>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.35>-; flak37 ->-; flak38_wheeled ->-; k61 0.32>-; land_mattress ->-; lefh18 0.39>-;
 m1_57mm 0.16>-; m2a1l 0.60>-; m30_1938 0.29>-; m37 0.04>-; m3cannon 0.11>-; m42 0.04>-; m43 0.04>-; m5 0.60>-;
 m8_howitzer ->-; maxson 0.28>-; nebelwerfer41 0.15>-; nebelwerfer42 ->-; np_m5cannon 0.53>-; np_pak40 0.37>-;
 obice14940 0.38>-; obice210 0.29>-; oerlikon 0.06>-; pak36 0.09>-; pak38 0.20>-; pak40 0.37>-; pak47 0.23>-;
 pak57 0.23>-; pdr25 0.09>-; pm_38 0.06>-; qf17 0.41>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.18>-;
 swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm 0.02>-; type4_75mm ->-;
 zis2 0.35>-; zis3 0.35>-;

sdkfz8_flak (np_sdkfz8_flak, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.03>-; 76mm_m1909 ->-; bl6 0.09>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 0.03>-; flak38_wheeled ->-; k61 ->-; land_mattress ->-; lefh18 0.24>-;
 m1_57mm 0.15>-; m2a1l 0.44>-; m30_1938 ->-; m37 ->-; m3cannon 0.01>-; m42 ->-; m43 ->-; m5 0.60>-; m8_howitzer ->-;
 maxson 0.04>-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.38>-; np_pak40 0.22>-; obice14940 0.31>-;
 obice210 0.20>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.22>-; pak47 ->-; pak57 ->-; pdr25 0.09>-; pm_38 ->-;
 qf17 0.37>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.21>-; zis3 0.21>-;

blitz3_6 (blitz3_6, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 0.01>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.01>-; flak37 ->-; flak38_wheeled ->-; k61 0.07>-; land_mattress ->-; lefh18 0.08>-;
 m1_57mm 0.03>-; m2a1l 0.23>-; m30_1938 ->-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.59>-; m8_howitzer ->-;
 maxson ->-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.17>-; np_pak40 0.06>-; obice14940 0.36>-;
 obice210 0.02>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.06>-; pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-;
 qf17 0.34>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.01>-; zis3 0.01>-;

np_sdkfz8 (np_sdkfz8, mod, 73 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 17cm_kanone ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-;
 2cm_flakvierling38 ->-; 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.04>-; 76mm_m1909 ->-; bl45 0.31>-;
 bl6 0.07>-; bl72 ->-; bofors ->-; bs3 ->-; cannone7527 ->-; cannone9053 ->-; d1 0.30>-; elite_resita 0.18>-;
 flak18 0.07>-; flak18a ->-; flak38_wheeled ->-; k61 ->-; land_mattress ->-; lefh18 0.22>-; longtom_155mm ->-;
 m114 0.22>-; m115 ->-; m1_57mm ->-; m2a1l 0.47>-; m30_1938 0.05>-; m37 ->-; m3cannon 0.04>-; m42 ->-; m43 ->-;
 m5 0.58>-; m8_howitzer ->-; maxson 0.51>-; nebelwerfer41 0.42>-; nebelwerfer42 ->-; np_52k ->-; np_m5cannon 0.36>-;
 np_ml20 0.14>-; np_pak40 0.20>-; obice14940 0.36>-; obice210 0.17>-; oerlikon ->-; pak36 ->-; pak38 ->-;
 pak40 0.20>-; pak43 ->-; pak44 ->-; pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-; qf17 0.34>-; qf2 ->-;
 raketenwerfer ->-; sfh18 0.31>-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm 0.07>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; type96_150mm ->-; vickers ->-;
 zis2 0.18>-; zis3 0.18>-;

botond (botond, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 0.06>-; 20mm_breda_1935 ->-; 22 0.08>-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.48>-; 76mm_m1909 ->-; bl6 0.06>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.41>-; flak37 ->-; flak38_wheeled 0.49>-; k61 0.38>-; land_mattress ->-;
 lefh18 0.22>-; m1_57mm 0.13>-; m2a1l 0.43>-; m30_1938 0.26>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.49>-;
 m8_howitzer 0.23>-; maxson 0.22>-; nebelwerfer41 0.42>-; nebelwerfer42 ->-; np_m5cannon 0.38>-; np_pak40 0.21>-;
 obice14940 0.27>-; obice210 0.57>-; oerlikon 0.37>-; pak36 ->-; pak38 0.37>-; pak40 0.21>-; pak47 0.20>-;
 pak57 0.20>-; pdr25 0.07>-; pm_38 ->-; qf17 0.25>-; qf2 0.15>-; raketenwerfer 0.05>-;
 skoda_75mm_gebirgskanone 0.36>-; swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm 0.33>-; type41_mountaingun ->-;
 type4_200mm ->-; type4_75mm ->-; zis2 0.41>-; zis3 0.41>-;

staghound (staghound, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.07>-; 76mm_m1909 ->-; bl6 0.21>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.32>-; flak37 ->-; flak38_wheeled ->-; k61 0.10>-; land_mattress ->-; lefh18 0.41>-;
 m1_57mm 0.17>-; m2a1l 0.57>-; m30_1938 0.01>-; m37 0.01>-; m3cannon 0.10>-; m42 0.01>-; m43 0.01>-; m5 0.53>-;
 m8_howitzer ->-; maxson 0.18>-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.55>-; np_pak40 0.34>-;
 obice14940 ->-; obice210 0.32>-; oerlikon 0.02>-; pak36 0.07>-; pak38 ->-; pak40 0.34>-; pak47 ->-; pak57 ->-;
 pdr25 0.11>-; pm_38 ->-; qf17 0.32>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.32>-;
 zis3 0.32>-;

staghound_e1 (staghound_e1, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.07>-; 76mm_m1909 ->-; bl6 0.21>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.32>-; flak37 ->-; flak38_wheeled ->-; k61 0.10>-; land_mattress ->-; lefh18 0.41>-;
 m1_57mm 0.17>-; m2a1l 0.57>-; m30_1938 0.01>-; m37 0.01>-; m3cannon 0.10>-; m42 0.01>-; m43 0.01>-; m5 0.53>-;
 m8_howitzer ->-; maxson 0.18>-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.55>-; np_pak40 0.34>-;
 obice14940 ->-; obice210 0.32>-; oerlikon 0.02>-; pak36 0.07>-; pak38 ->-; pak40 0.34>-; pak47 ->-; pak57 ->-;
 pdr25 0.11>-; pm_38 ->-; qf17 0.32>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.32>-;
 zis3 0.32>-;

staghound_mk3 (staghound_mk3, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.07>-; 76mm_m1909 ->-; bl6 0.25>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.32>-; flak37 ->-; flak38_wheeled ->-; k61 0.10>-; land_mattress ->-; lefh18 0.41>-;
 m1_57mm 0.17>-; m2a1l 0.57>-; m30_1938 0.06>-; m37 0.01>-; m3cannon 0.10>-; m42 0.01>-; m43 0.01>-; m5 0.53>-;
 m8_howitzer ->-; maxson 0.18>-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.55>-; np_pak40 0.40>-;
 obice14940 ->-; obice210 0.32>-; oerlikon 0.02>-; pak36 0.07>-; pak38 ->-; pak40 0.40>-; pak47 ->-; pak57 ->-;
 pdr25 0.16>-; pm_38 ->-; qf17 0.32>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.32>-;
 zis3 0.32>-;

ho-ha3mgun (ho-ha3mgun, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors 0.14>-; 37mm_flak_36 ->-; 75mm_leig18 0.24>-; 76mm_m1909 ->-; bl6 0.13>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.26>-; flak37 ->-; flak38_wheeled ->-; k61 0.47>-; land_mattress ->-; lefh18 0.29>-;
 m1_57mm 0.20>-; m2a1l 0.49>-; m30_1938 0.33>-; m37 ->-; m3cannon 0.01>-; m42 ->-; m43 ->-; m5 0.56>-;
 m8_howitzer ->-; maxson 0.27>-; nebelwerfer41 0.17>-; nebelwerfer42 ->-; np_m5cannon 0.43>-; np_pak40 0.28>-;
 obice14940 0.34>-; obice210 0.34>-; oerlikon 0.12>-; pak36 ->-; pak38 0.20>-; pak40 0.28>-; pak47 0.27>-;
 pak57 0.27>-; pdr25 0.14>-; pm_38 0.07>-; qf17 0.32>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.17>-;
 swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm 0.26>-; type41_mountaingun ->-; type4_200mm 0.01>-; type4_75mm ->-;
 zis2 0.26>-; zis3 0.26>-;

ss-d (ss-d, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.15>-; 76mm_m1909 ->-; bl6 0.16>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.23>-; flak37 ->-; flak38_wheeled ->-; k61 0.48>-; land_mattress ->-; lefh18 0.30>-;
 m1_57mm 0.12>-; m2a1l 0.50>-; m30_1938 0.23>-; m37 ->-; m3cannon 0.02>-; m42 ->-; m43 ->-; m5 0.56>-;
 m8_howitzer ->-; maxson 0.25>-; nebelwerfer41 0.15>-; nebelwerfer42 ->-; np_m5cannon 0.43>-; np_pak40 0.31>-;
 obice14940 0.06>-; obice210 0.28>-; oerlikon 0.05>-; pak36 0.02>-; pak38 0.19>-; pak40 0.31>-; pak47 0.18>-;
 pak57 0.18>-; pdr25 0.13>-; pm_38 0.06>-; qf17 0.33>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.12>-;
 swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-;
 zis2 0.23>-; zis3 0.23>-;

t34m (t34m, mod, 73 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 17cm_kanone ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-;
 2cm_flakvierling38 ->-; 37mm_bofors 0.07>-; 37mm_flak_36 ->-; 75mm_leig18 0.16>-; 76mm_m1909 ->-; bl45 0.45>-;
 bl6 0.18>-; bl72 ->-; bofors ->-; bs3 ->-; cannone7527 ->-; cannone9053 0.26>-; d1 0.38>-; elite_resita 0.32>-;
 flak18 0.49>-; flak18a ->-; flak38_wheeled ->-; k61 0.55>-; land_mattress ->-; lefh18 0.30>-; longtom_155mm ->-;
 m114 0.46>-; m115 ->-; m1_57mm 0.26>-; m2a1l 0.50>-; m30_1938 0.19>-; m37 ->-; m3cannon 0.02>-; m42 ->-; m43 ->-;
 m5 0.26>-; m8_howitzer ->-; maxson 0.26>-; nebelwerfer41 0.12>-; nebelwerfer42 ->-; np_52k 0.01>-;
 np_m5cannon 0.44>-; np_ml20 0.22>-; np_pak40 0.33>-; obice14940 ->-; obice210 0.48>-; oerlikon 0.10>-; pak36 0.05>-;
 pak38 0.16>-; pak40 0.33>-; pak43 ->-; pak44 ->-; pak47 0.14>-; pak57 0.14>-; pdr25 0.20>-; pm_38 0.02>-;
 qf17 0.26>-; qf2 ->-; raketenwerfer ->-; sfh18 0.56>-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm 0.11>-; type41_mountaingun ->-; type4_200mm 0.02>-; type4_75mm ->-; type96_150mm 0.24>-;
 vickers ->-; zis2 0.32>-; zis3 0.32>-;

gmc (gmc, mod, 57 trailer models):
  155mm_mle1917 0.04>-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 0.09>-;
 37mm_bofors 0.24>-; 37mm_flak_36 0.08>-; 75mm_leig18 0.49>-; 76mm_m1909 0.20>-; bl6 0.33>-; bofors 0.04>-;
 cannone7527 0.10>-; cannone9053 ->-; elite_resita 0.40>-; flak37 0.08>-; flak38_wheeled ->-; k61 0.22>-;
 land_mattress 0.04>-; lefh18 0.43>-; m1_57mm 0.42>-; m2a1l 0.52>-; m30_1938 0.54>-; m37 ->-; m3cannon 0.04>-;
 m42 ->-; m43 ->-; m5 0.52>-; m8_howitzer 0.12>-; maxson 0.49>-; nebelwerfer41 0.37>-; nebelwerfer42 0.07>-;
 np_m5cannon 0.47>-; np_pak40 0.49>-; obice14940 0.35>-; obice210 0.41>-; oerlikon 0.28>-; pak36 0.18>-; pak38 0.42>-;
 pak40 0.49>-; pak47 0.49>-; pak57 0.49>-; pdr25 0.29>-; pm_38 0.28>-; qf17 0.35>-; qf2 ->-; raketenwerfer ->-;
 skoda_75mm_gebirgskanone 0.40>-; swg41 0.05>-; t90_75m 0.18>-; t91_105m 0.10>-; type2_20mm ->-;
 type41_mountaingun ->-; type4_200mm 0.24>-; type4_75mm 0.04>-; zis2 0.40>-; zis3 0.40>-;

zis5 (zis5, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.17>-; 76mm_m1909 ->-; bl6 0.18>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.15>-; flak37 ->-; flak38_wheeled ->-; k61 0.37>-; land_mattress ->-; lefh18 0.29>-;
 m1_57mm 0.24>-; m2a1l 0.37>-; m30_1938 0.33>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.54>-; m8_howitzer ->-;
 maxson 0.32>-; nebelwerfer41 0.20>-; nebelwerfer42 ->-; np_m5cannon 0.31>-; np_pak40 0.31>-; obice14940 0.29>-;
 obice210 0.25>-; oerlikon 0.07>-; pak36 0.02>-; pak38 0.23>-; pak40 0.31>-; pak47 0.26>-; pak57 0.26>-; pdr25 0.18>-;
 pm_38 0.10>-; qf17 0.31>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.19>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm 0.04>-; type4_75mm ->-; zis2 0.15>-; zis3 0.15>-;

zis5eng (zis5eng, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.17>-; 76mm_m1909 ->-; bl6 0.18>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.15>-; flak37 ->-; flak38_wheeled ->-; k61 0.37>-; land_mattress ->-; lefh18 0.29>-;
 m1_57mm 0.24>-; m2a1l 0.37>-; m30_1938 0.33>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.54>-; m8_howitzer ->-;
 maxson 0.32>-; nebelwerfer41 0.20>-; nebelwerfer42 ->-; np_m5cannon 0.31>-; np_pak40 0.31>-; obice14940 0.29>-;
 obice210 0.25>-; oerlikon 0.07>-; pak36 0.02>-; pak38 0.23>-; pak40 0.31>-; pak47 0.26>-; pak57 0.26>-; pdr25 0.18>-;
 pm_38 0.10>-; qf17 0.31>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.19>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm 0.04>-; type4_75mm ->-; zis2 0.15>-; zis3 0.15>-;

fiat35 (fiat35, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 0.04>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.14>-; flak37 ->-; flak38_wheeled ->-; k61 0.21>-; land_mattress ->-; lefh18 0.21>-;
 m1_57mm 0.12>-; m2a1l 0.41>-; m30_1938 ->-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.52>-; m8_howitzer ->-;
 maxson ->-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.35>-; np_pak40 0.19>-; obice14940 0.30>-;
 obice210 0.11>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.19>-; pak47 ->-; pak57 ->-; pdr25 0.06>-; pm_38 ->-;
 qf17 0.28>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.14>-; zis3 0.14>-;

fiataa35 (fiataa35, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 0.04>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.14>-; flak37 ->-; flak38_wheeled ->-; k61 0.21>-; land_mattress ->-; lefh18 0.21>-;
 m1_57mm 0.12>-; m2a1l 0.41>-; m30_1938 ->-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.52>-; m8_howitzer ->-;
 maxson ->-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.35>-; np_pak40 0.19>-; obice14940 0.30>-;
 obice210 0.11>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.19>-; pak47 ->-; pak57 ->-; pdr25 0.06>-; pm_38 ->-;
 qf17 0.28>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.14>-; zis3 0.14>-;

as423 (as423, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.13>-; 76mm_m1909 ->-; bl6 0.06>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.14>-; flak37 0.01>-; flak38_wheeled ->-; k61 0.10>-; land_mattress ->-;
 lefh18 0.22>-; m1_57mm 0.08>-; m2a1l 0.37>-; m30_1938 0.15>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.51>-;
 m8_howitzer ->-; maxson 0.12>-; nebelwerfer41 0.01>-; nebelwerfer42 ->-; np_m5cannon 0.35>-; np_pak40 0.20>-;
 obice14940 0.01>-; obice210 0.32>-; oerlikon ->-; pak36 ->-; pak38 0.03>-; pak40 0.20>-; pak47 0.09>-; pak57 0.09>-;
 pdr25 0.02>-; pm_38 ->-; qf17 0.29>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.12>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.14>-;
 zis3 0.14>-;

fiat626 (fiat626, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.20>-; 76mm_m1909 ->-; bl6 0.09>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.22>-; flak37 ->-; flak38_wheeled ->-; k61 0.45>-; land_mattress ->-; lefh18 0.25>-;
 m1_57mm 0.16>-; m2a1l 0.45>-; m30_1938 0.29>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.51>-; m8_howitzer ->-;
 maxson 0.19>-; nebelwerfer41 0.11>-; nebelwerfer42 ->-; np_m5cannon 0.39>-; np_pak40 0.24>-; obice14940 0.30>-;
 obice210 0.25>-; oerlikon 0.01>-; pak36 ->-; pak38 0.16>-; pak40 0.24>-; pak47 0.22>-; pak57 0.22>-; pdr25 0.10>-;
 pm_38 0.02>-; qf17 0.28>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.13>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.22>-; zis3 0.22>-;

fiat626_art (fiat626_art, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.20>-; 76mm_m1909 ->-; bl6 0.09>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.22>-; flak37 ->-; flak38_wheeled ->-; k61 0.45>-; land_mattress ->-; lefh18 0.25>-;
 m1_57mm 0.16>-; m2a1l 0.45>-; m30_1938 0.29>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.51>-; m8_howitzer ->-;
 maxson 0.19>-; nebelwerfer41 0.11>-; nebelwerfer42 ->-; np_m5cannon 0.39>-; np_pak40 0.24>-; obice14940 0.30>-;
 obice210 0.25>-; oerlikon 0.01>-; pak36 ->-; pak38 0.16>-; pak40 0.24>-; pak47 0.22>-; pak57 0.22>-; pdr25 0.10>-;
 pm_38 0.02>-; qf17 0.28>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.13>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.22>-; zis3 0.22>-;

gmc_cckw (gmc_cckw, base game model copied into the mod by towbase, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 0.05>-;
 37mm_bofors 0.24>-; 37mm_flak_36 0.04>-; 75mm_leig18 0.47>-; 76mm_m1909 0.16>-; bl6 0.30>-;
 bofors ->-; cannone7527 0.06>-; cannone9053 ->-; elite_resita 0.36>-; flak37 0.05>-; flak38_wheeled ->-;
 k61 0.18>-; land_mattress ->-; lefh18 0.39>-; m1_57mm 0.34>-; m2a1l 0.48>-; m30_1938 0.50>-; m37 ->-;
 m3cannon ->-; m42 ->-; m43 ->-; m5 0.48>-; m8_howitzer 0.08>-; maxson 0.44>-; nebelwerfer41 0.34>-;
 nebelwerfer42 0.03>-; np_m5cannon 0.43>-; np_pak40 0.45>-; obice14940 0.31>-; obice210 0.37>-;
 oerlikon 0.24>-; pak36 0.14>-; pak38 0.38>-; pak40 0.45>-; pak47 0.45>-; pak57 0.45>-;
 pdr25 0.25>-; pm_38 0.25>-; qf17 0.30>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.36>-;
 swg41 0.02>-; t90_75m 0.14>-; t91_105m 0.06>-; type2_20mm ->-; type41_mountaingun ->-;
 type4_200mm 0.20>-; type4_75mm ->-; zis2 0.36>-; zis3 0.36>-;

m3/m3 (m3, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.19>-; 76mm_m1909 ->-; bl6 0.02>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.44>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.39>-; m30_1938 0.27>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.47>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.06>-; nebelwerfer42 ->-; np_m5cannon 0.33>-; np_pak40 0.22>-; obice14940 0.23>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.17>-; pak57 0.17>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.22>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-; zis3 0.16>-;

m3_eng (m3_eng, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.19>-; 76mm_m1909 ->-; bl6 0.02>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.44>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.39>-; m30_1938 0.27>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.47>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.06>-; nebelwerfer42 ->-; np_m5cannon 0.33>-; np_pak40 0.22>-; obice14940 0.23>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.17>-; pak57 0.17>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.22>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-; zis3 0.16>-;

m3_usa/m3 (m3_usa, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.19>-; 76mm_m1909 ->-; bl6 0.02>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.44>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.39>-; m30_1938 0.27>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.47>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.06>-; nebelwerfer42 ->-; np_m5cannon 0.33>-; np_pak40 0.22>-; obice14940 0.23>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.17>-; pak57 0.17>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.22>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-; zis3 0.16>-;

m5 (np_m5, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.12>-; 76mm_m1909 ->-; bl6 0.02>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.41>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.39>-; m30_1938 0.23>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.47>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.10>-; nebelwerfer42 ->-; np_m5cannon 0.33>-; np_pak40 0.22>-; obice14940 0.23>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.16>-; pak57 0.16>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.23>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-; zis3 0.16>-;

t15 (np_t15, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.12>-; 76mm_m1909 ->-; bl6 0.05>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.41>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.39>-; m30_1938 0.23>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.47>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.10>-; nebelwerfer42 ->-; np_m5cannon 0.33>-; np_pak40 0.22>-; obice14940 0.23>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.16>-; pak57 0.16>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.23>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-; zis3 0.16>-;

t19 (np_t19, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.12>-; 76mm_m1909 ->-; bl6 0.05>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.41>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.39>-; m30_1938 0.23>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.47>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.10>-; nebelwerfer42 ->-; np_m5cannon 0.33>-; np_pak40 0.22>-; obice14940 0.23>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.16>-; pak57 0.16>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.23>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-; zis3 0.16>-;

type93scout (type93scout, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.17>-; 76mm_m1909 ->-; bl6 0.16>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.24>-; flak37 ->-; flak38_wheeled ->-; k61 0.44>-; land_mattress ->-; lefh18 0.27>-;
 m1_57mm 0.22>-; m2a1l 0.47>-; m30_1938 0.27>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.46>-; m8_howitzer ->-;
 maxson 0.26>-; nebelwerfer41 0.18>-; nebelwerfer42 ->-; np_m5cannon 0.41>-; np_pak40 0.30>-; obice14940 0.21>-;
 obice210 0.26>-; oerlikon 0.08>-; pak36 ->-; pak38 0.23>-; pak40 0.30>-; pak47 0.21>-; pak57 0.21>-; pdr25 0.16>-;
 pm_38 0.09>-; qf17 0.27>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.10>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm 0.04>-; type4_75mm ->-; zis2 0.24>-; zis3 0.24>-;

universal_carrier (universal_carrier, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors 0.09>-; 37mm_flak_36 ->-; 75mm_leig18 0.10>-; 76mm_m1909 ->-; bl6 0.04>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.19>-; flak37 0.01>-; flak38_wheeled ->-; k61 0.34>-; land_mattress ->-;
 lefh18 0.19>-; m1_57mm 0.13>-; m2a1l 0.43>-; m30_1938 0.04>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.23>-;
 m8_howitzer ->-; maxson 0.19>-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.37>-; np_pak40 0.24>-;
 obice14940 ->-; obice210 0.17>-; oerlikon 0.04>-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 0.01>-; pak57 0.01>-;
 pdr25 0.12>-; pm_38 ->-; qf17 0.20>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.08>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.19>-;
 zis3 0.19>-;

wasp (wasp, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors 0.09>-; 37mm_flak_36 ->-; 75mm_leig18 0.10>-; 76mm_m1909 ->-; bl6 0.04>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.19>-; flak37 0.01>-; flak38_wheeled ->-; k61 0.34>-; land_mattress ->-;
 lefh18 0.19>-; m1_57mm 0.13>-; m2a1l 0.43>-; m30_1938 0.04>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.23>-;
 m8_howitzer ->-; maxson 0.19>-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.37>-; np_pak40 0.24>-;
 obice14940 ->-; obice210 0.17>-; oerlikon 0.04>-; pak36 ->-; pak38 ->-; pak40 0.24>-; pak47 0.01>-; pak57 0.01>-;
 pdr25 0.12>-; pm_38 ->-; qf17 0.20>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.08>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.19>-;
 zis3 0.19>-;

kubel_mgun (kubel_mgun, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.26>-; 76mm_m1909 ->-; bl6 0.06>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.20>-; flak37 ->-; flak38_wheeled 0.05>-; k61 0.21>-; land_mattress ->-;
 lefh18 0.22>-; m1_57mm 0.12>-; m2a1l 0.41>-; m30_1938 0.35>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.16>-;
 m8_howitzer ->-; maxson 0.13>-; nebelwerfer41 0.12>-; nebelwerfer42 ->-; np_m5cannon 0.35>-; np_pak40 0.30>-;
 obice14940 ->-; obice210 0.37>-; oerlikon 0.02>-; pak36 ->-; pak38 0.18>-; pak40 0.30>-; pak47 0.28>-; pak57 0.28>-;
 pdr25 0.01>-; pm_38 ->-; qf17 0.24>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.18>-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.10>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.20>-;
 zis3 0.20>-;

dodge (dodge, base game model copied into the mod by towbase, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.19>-; 76mm_m1909 ->-; bl6 0.04>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.16>-; flak37 ->-; flak38_wheeled ->-; k61 0.41>-; land_mattress ->-;
 lefh18 0.20>-; m1_57mm 0.12>-; m2a1l 0.40>-; m30_1938 0.28>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-;
 m5 0.24>-; m8_howitzer ->-; maxson 0.21>-; nebelwerfer41 0.11>-; nebelwerfer42 ->-; np_m5cannon 0.33>-;
 np_pak40 0.23>-; obice14940 0.22>-; obice210 0.30>-; oerlikon ->-; pak36 ->-; pak38 0.15>-;
 pak40 0.23>-; pak47 0.20>-; pak57 0.20>-; pdr25 0.05>-; pm_38 ->-; qf17 0.19>-; qf2 ->-;
 raketenwerfer ->-; skoda_75mm_gebirgskanone 0.07>-; swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-;
 type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.16>-; zis3 0.16>-;

m4 (m4halftrack, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.12>-; 76mm_m1909 ->-; bl6 0.02>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.02>-; flak37 ->-; flak38_wheeled ->-; k61 0.41>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.28>-; m30_1938 0.23>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.35>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.10>-; nebelwerfer42 ->-; np_m5cannon 0.19>-; np_pak40 0.22>-; obice14940 0.03>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.16>-; pak57 0.16>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.18>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.02>-; zis3 0.02>-;

m2 (m2halftrack, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.12>-; 76mm_m1909 ->-; bl6 0.02>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.02>-; flak37 ->-; flak38_wheeled ->-; k61 0.41>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.28>-; m30_1938 0.23>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.25>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.10>-; nebelwerfer42 ->-; np_m5cannon 0.19>-; np_pak40 0.22>-; obice14940 0.03>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.16>-; pak57 0.16>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.18>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.02>-; zis3 0.02>-;

m2_2 (m2halftrack_2, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.12>-; 76mm_m1909 ->-; bl6 0.02>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.02>-; flak37 ->-; flak38_wheeled ->-; k61 0.41>-; land_mattress ->-; lefh18 0.19>-;
 m1_57mm 0.15>-; m2a1l 0.28>-; m30_1938 0.23>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.25>-; m8_howitzer ->-;
 maxson 0.17>-; nebelwerfer41 0.10>-; nebelwerfer42 ->-; np_m5cannon 0.19>-; np_pak40 0.22>-; obice14940 0.03>-;
 obice210 0.14>-; oerlikon ->-; pak36 ->-; pak38 0.15>-; pak40 0.22>-; pak47 0.16>-; pak57 0.16>-; pdr25 0.04>-;
 pm_38 ->-; qf17 0.18>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.08>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.02>-; zis3 0.02>-;

kfz15 (kfz15, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors 0.04>-; 37mm_flak_36 ->-; 75mm_leig18 0.15>-; 76mm_m1909 ->-; bl6 ->-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.14>-; flak37 ->-; flak38_wheeled ->-; k61 0.32>-; land_mattress ->-; lefh18 0.20>-;
 m1_57mm 0.15>-; m2a1l 0.34>-; m30_1938 0.32>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.40>-; m8_howitzer ->-;
 maxson 0.19>-; nebelwerfer41 0.06>-; nebelwerfer42 ->-; np_m5cannon 0.27>-; np_pak40 0.23>-; obice14940 0.28>-;
 obice210 0.34>-; oerlikon ->-; pak36 ->-; pak38 0.19>-; pak40 0.23>-; pak47 0.22>-; pak57 0.22>-; pdr25 0.08>-;
 pm_38 ->-; qf17 0.18>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.06>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm 0.14>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.14>-; zis3 0.14>-;

kfz15_gun (kfz15_gun, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors 0.04>-; 37mm_flak_36 ->-; 75mm_leig18 0.15>-; 76mm_m1909 ->-; bl6 ->-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.14>-; flak37 ->-; flak38_wheeled ->-; k61 0.32>-; land_mattress ->-; lefh18 0.20>-;
 m1_57mm 0.15>-; m2a1l 0.34>-; m30_1938 0.32>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.40>-; m8_howitzer ->-;
 maxson 0.19>-; nebelwerfer41 0.06>-; nebelwerfer42 ->-; np_m5cannon 0.27>-; np_pak40 0.23>-; obice14940 0.28>-;
 obice210 0.34>-; oerlikon ->-; pak36 ->-; pak38 0.19>-; pak40 0.23>-; pak47 0.22>-; pak57 0.22>-; pdr25 0.08>-;
 pm_38 ->-; qf17 0.18>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.06>-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm 0.14>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.14>-; zis3 0.14>-;

bm8-48 (bm8-48, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.34>-; 76mm_m1909 0.04>-; bl6 0.13>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.20>-; flak37 ->-; flak38_wheeled ->-; k61 0.30>-; land_mattress ->-; lefh18 0.30>-;
 m1_57mm 0.25>-; m2a1l 0.36>-; m30_1938 0.36>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.21>-; m8_howitzer ->-;
 maxson 0.40>-; nebelwerfer41 0.21>-; nebelwerfer42 ->-; np_m5cannon 0.30>-; np_pak40 0.33>-; obice14940 0.13>-;
 obice210 0.24>-; oerlikon 0.14>-; pak36 0.02>-; pak38 0.27>-; pak40 0.33>-; pak47 0.33>-; pak57 0.33>-; pdr25 0.20>-;
 pm_38 0.12>-; qf17 0.25>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.26>-; swg41 ->-; t90_75m 0.02>-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun 0.09>-; type4_200mm 0.09>-; type4_75mm ->-; zis2 0.20>-;
 zis3 0.20>-;

zgkw303f (zgkw303f, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.13>-; 76mm_m1909 ->-; bl6 0.08>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.21>-; flak37 ->-; flak38_wheeled 0.04>-; k61 0.33>-; land_mattress ->-;
 lefh18 0.26>-; m1_57mm 0.21>-; m2a1l 0.33>-; m30_1938 0.26>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.30>-;
 m8_howitzer 0.04>-; maxson 0.17>-; nebelwerfer41 0.23>-; nebelwerfer42 ->-; np_m5cannon 0.27>-; np_pak40 0.32>-;
 obice14940 ->-; obice210 0.39>-; oerlikon 0.15>-; pak36 ->-; pak38 0.24>-; pak40 0.32>-; pak47 0.18>-; pak57 0.18>-;
 pdr25 0.08>-; pm_38 0.11>-; qf17 0.29>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone 0.11>-; swg41 ->-;
 t90_75m ->-; t91_105m ->-; type2_20mm 0.07>-; type41_mountaingun ->-; type4_200mm 0.05>-; type4_75mm ->-;
 zis2 0.21>-; zis3 0.21>-;

gun_carrier (gun_carrier_3_inch, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors 0.04>-; 37mm_flak_36 ->-; 75mm_leig18 0.05>-; 76mm_m1909 ->-; bl6 0.03>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.18>-; flak37 ->-; flak38_wheeled ->-; k61 0.34>-; land_mattress ->-; lefh18 0.17>-;
 m1_57mm 0.08>-; m2a1l 0.38>-; m30_1938 ->-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.28>-; m8_howitzer ->-;
 maxson 0.14>-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.34>-; np_pak40 0.19>-; obice14940 ->-;
 obice210 0.17>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 0.19>-; pak47 ->-; pak57 ->-; pdr25 0.07>-; pm_38 ->-;
 qf17 0.15>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm 0.03>-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.18>-; zis3 0.18>-;

k50 (k50_tractor, mod, 73 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 17cm_kanone ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-;
 2cm_flakvierling38 ->-; 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.09>-; 76mm_m1909 ->-; bl45 0.01>-; bl6 ->-;
 bl72 ->-; bofors ->-; bs3 ->-; cannone7527 ->-; cannone9053 ->-; d1 0.30>-; elite_resita ->-; flak18 ->-;
 flak18a ->-; flak38_wheeled 0.01>-; k61 0.15>-; land_mattress ->-; lefh18 ->-; longtom_155mm ->-; m114 0.08>-;
 m115 ->-; m1_57mm ->-; m2a1l 0.01>-; m30_1938 ->-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.21>-;
 m8_howitzer ->-; maxson ->-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_52k ->-; np_m5cannon ->-; np_ml20 ->-;
 np_pak40 ->-; obice14940 ->-; obice210 0.16>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 ->-; pak43 ->-; pak44 ->-;
 pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-; qf17 ->-; qf2 ->-; raketenwerfer 0.01>-; sfh18 0.28>-;
 skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-;
 type4_200mm ->-; type4_75mm ->-; type96_150mm ->-; vickers ->-; zis2 ->-; zis3 ->-;

bm31 (np_bm31, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 0.13>-; 76mm_m1909 ->-; bl6 0.05>-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita ->-; flak37 ->-; flak38_wheeled ->-; k61 0.30>-; land_mattress ->-; lefh18 0.21>-;
 m1_57mm 0.16>-; m2a1l 0.08>-; m30_1938 0.11>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.13>-; m8_howitzer ->-;
 maxson 0.26>-; nebelwerfer41 0.13>-; nebelwerfer42 ->-; np_m5cannon 0.05>-; np_pak40 0.24>-; obice14940 0.09>-;
 obice210 0.16>-; oerlikon 0.04>-; pak36 ->-; pak38 0.18>-; pak40 0.24>-; pak47 ->-; pak57 ->-; pdr25 0.07>-;
 pm_38 0.04>-; qf17 0.17>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-;
 t91_105m ->-; type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 ->-; zis3 ->-;

m20 (m20, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 ->-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita ->-; flak37 ->-; flak38_wheeled ->-; k61 0.12>-; land_mattress ->-; lefh18 0.01>-;
 m1_57mm ->-; m2a1l 0.22>-; m30_1938 0.04>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.26>-; m8_howitzer ->-;
 maxson 0.08>-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.16>-; np_pak40 ->-; obice14940 0.11>-;
 obice210 0.11>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 ->-; pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-;
 qf17 0.04>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 ->-; zis3 ->-;

m8grayhound (m8grayhound, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 ->-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita ->-; flak37 ->-; flak38_wheeled ->-; k61 0.12>-; land_mattress ->-; lefh18 0.01>-;
 m1_57mm ->-; m2a1l 0.22>-; m30_1938 0.04>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.26>-; m8_howitzer ->-;
 maxson 0.08>-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.16>-; np_pak40 ->-; obice14940 0.11>-;
 obice210 0.11>-; oerlikon ->-; pak36 ->-; pak38 ->-; pak40 ->-; pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-;
 qf17 0.04>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 ->-; zis3 ->-;

sdkfz250_1 (np_sdkfz250_1, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 ->-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.02>-; flak37 ->-; flak38_wheeled ->-; k61 0.11>-; land_mattress ->-; lefh18 0.07>-;
 m1_57mm 0.03>-; m2a1l 0.25>-; m30_1938 0.01>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.19>-; m8_howitzer ->-;
 maxson 0.12>-; nebelwerfer41 0.01>-; nebelwerfer42 ->-; np_m5cannon 0.19>-; np_pak40 0.13>-; obice14940 ->-;
 obice210 0.06>-; oerlikon ->-; pak36 ->-; pak38 0.06>-; pak40 0.13>-; pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-;
 qf17 0.07>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.02>-; zis3 0.02>-;

sdkfz250_10 (np_sdkfz250_10, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 ->-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.02>-; flak37 ->-; flak38_wheeled ->-; k61 0.11>-; land_mattress ->-; lefh18 0.07>-;
 m1_57mm 0.03>-; m2a1l 0.25>-; m30_1938 0.01>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.19>-; m8_howitzer ->-;
 maxson 0.12>-; nebelwerfer41 0.01>-; nebelwerfer42 ->-; np_m5cannon 0.19>-; np_pak40 0.13>-; obice14940 ->-;
 obice210 0.06>-; oerlikon ->-; pak36 ->-; pak38 0.06>-; pak40 0.13>-; pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-;
 qf17 0.07>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.02>-; zis3 0.02>-;

sdkfz250_7 (np_sdkfz250_7, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 ->-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.02>-; flak37 ->-; flak38_wheeled ->-; k61 0.11>-; land_mattress ->-; lefh18 0.07>-;
 m1_57mm 0.03>-; m2a1l 0.25>-; m30_1938 0.01>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.19>-; m8_howitzer ->-;
 maxson 0.12>-; nebelwerfer41 0.01>-; nebelwerfer42 ->-; np_m5cannon 0.19>-; np_pak40 0.13>-; obice14940 ->-;
 obice210 0.06>-; oerlikon ->-; pak36 ->-; pak38 0.06>-; pak40 0.13>-; pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-;
 qf17 0.07>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.02>-; zis3 0.02>-;

np_sdkfz250_9 (np_sdkfz250_9, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 ->-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita 0.02>-; flak37 ->-; flak38_wheeled ->-; k61 0.11>-; land_mattress ->-; lefh18 0.07>-;
 m1_57mm 0.03>-; m2a1l 0.25>-; m30_1938 0.01>-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.19>-; m8_howitzer ->-;
 maxson 0.12>-; nebelwerfer41 0.01>-; nebelwerfer42 ->-; np_m5cannon 0.19>-; np_pak40 0.13>-; obice14940 ->-;
 obice210 0.06>-; oerlikon ->-; pak36 ->-; pak38 0.06>-; pak40 0.13>-; pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-;
 qf17 0.07>-; qf2 ->-; raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-;
 type2_20mm ->-; type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 0.02>-; zis3 0.02>-;

gaz-aaa_4m (gazaaa4m, mod, 57 trailer models):
  155mm_mle1917 ->-; 15_cm_sig33 ->-; 20mm_breda_1935 ->-; 22 ->-; 2cm_flak38 ->-; 2cm_flakvierling38 ->-;
 37mm_bofors ->-; 37mm_flak_36 ->-; 75mm_leig18 ->-; 76mm_m1909 ->-; bl6 ->-; bofors ->-; cannone7527 ->-;
 cannone9053 ->-; elite_resita ->-; flak37 ->-; flak38_wheeled ->-; k61 ->-; land_mattress ->-; lefh18 ->-;
 m1_57mm ->-; m2a1l 0.18>-; m30_1938 ->-; m37 ->-; m3cannon ->-; m42 ->-; m43 ->-; m5 0.24>-; m8_howitzer ->-;
 maxson ->-; nebelwerfer41 ->-; nebelwerfer42 ->-; np_m5cannon 0.11>-; np_pak40 ->-; obice14940 0.02>-; obice210 ->-;
 oerlikon ->-; pak36 ->-; pak38 ->-; pak40 ->-; pak47 ->-; pak57 ->-; pdr25 ->-; pm_38 ->-; qf17 0.01>-; qf2 ->-;
 raketenwerfer ->-; skoda_75mm_gebirgskanone ->-; swg41 ->-; t90_75m ->-; t91_105m ->-; type2_20mm ->-;
 type41_mountaingun ->-; type4_200mm ->-; type4_75mm ->-; zis2 ->-; zis3 ->-;
```

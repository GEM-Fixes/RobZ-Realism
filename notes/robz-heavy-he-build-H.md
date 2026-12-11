# RobZ heavy HE build, worker H (wave 27, 2026-12-10)

Owner words: "Near misses of super large (203+) should cause extensive damage to vehicles of all types, but not cause
them to explode or get wrecked immeidatly. Be realistic"; "Double the chart numbers for the remote HE kills";
"Every component should have its own wear pool"; AT mines (coordinator order): "at mine should destroy and tear the
wheel if it has one". Plan: notes/robz-heavy-he-mines-shrapnel-plan.md point 2. Nothing here has run in game [T].

## Round 4b (2026-12-11): one roll gives the table the owner was shown

Owner (round 3 order): "Now it seems a bit too weak with the degredation". The round 3 table shown to the owner
came from a simulator that ran every near-miss handler twice (see Round 4, simulator fix); the game rolls once, so
it was weaker than shown. Coordinator order: raise every chance except tyres and tracks so one roll gives that
table. Only robz_nearmiss_cap.inc changed, by r4gen_cap.js (round 4 generator kept as r4gen_cap_r4.js).
Backup: backupsheavyheH4b (cap file). No new or changed alert. Nothing here has run in the game [T].

Figures old -> new [I]:
```
what                       round 4 (one roll)                  round 4b (one roll)
parts except tyres/tracks  p = table x band x class            1-(1-p)^2
crew (each seat)           k = table x band x class            1-(1-k)^2
hull roll                  p                                   1-(1-p)^2 x scale (gun 1.06, others 1), cap 0.95
tyres and tracks           round 4 row and factors             unchanged (same rand lines, checked by diff)
examples, hull c3 k1       truck 0.7, gun 0.6, lt 0.38,        truck 0.91, gun 0.89, lt 0.62,
                           md 0.22, hv 0.09                    md 0.39, hv 0.17
examples, c3 close (cl)    truck hull 0.28, truck engine 0.3   truck hull 0.48, truck engine 0.51
```
Why the gun scale: two rolls could strain and knock out in one burst, one roll cannot; for towed guns that left
burst 2 about .07 low. Residual [I]: light armour at the nearest band stays low at burst 2 (251 / 222 / t70 at
203 1 m .26 vs .42; raising lt pushed its far bands over the table); trucks in the close band run a little high at
burst 3 (.81 vs .69). Every other row within about .07 (N 100, noise about .05).

Whole vehicle, destroyed after burst 1 / 2 / 3 (N 100; table3 = shown to the owner, two rolls):
```
unit        shell  d m   band  table3          round 4 one roll   round 4b one roll
blitz3_6    he203  1     k3    0/0.66/0.94     0/0.25/0.61        0/0.64/0.83
blitz3_6    he203  5     cle   0/0.45/0.69     0/0.21/0.43        0/0.49/0.81
blitz3_6    he203  10    cl    0/0.26/0.54     0/0.06/0.15        0/0.21/0.48
blitz3_6    he150  1     k3    0/0.45/0.69     0/0.21/0.43        0/0.49/0.81
blitz3_6    he150  2.5   cl    0/0.23/0.42     0/0.04/0.09        0/0.16/0.36
blitz3_6    he150  5     cl    0/0.23/0.42     0/0.04/0.09        0/0.16/0.36
pak40       he203  1     k1    0/0.81/0.96     0/0.34/0.68        0/0.79/0.99
pak40       he203  5     cle   0/0.42/0.71     0/0.11/0.23        0/0.38/0.71
pak40       he203  10    cl    0/0.23/0.45     0/0.03/0.11        0/0.19/0.38
pak40       he150  1     k2    0/0.51/0.79     0/0.17/0.45        0/0.51/0.8
pak40       he150  2.5   cl    0/0.17/0.27     0/0.02/0.1         0/0.11/0.33
pak40       he150  5     cl    0/0.17/0.27     0/0.02/0.1         0/0.11/0.33
lefh18      he203  1     k2    0/0.73/0.92     0/0.28/0.55        0/0.7/0.91
lefh18      he203  5     cle   0/0.42/0.71     0/0.11/0.23        0/0.38/0.71
lefh18      he203  10    cl    0/0.23/0.38     0/0.03/0.15        0/0.19/0.42
lefh18      he150  1     k2    0/0.51/0.82     0/0.17/0.35        0/0.51/0.76
lefh18      he150  2.5   cl    0/0.17/0.27     0/0.02/0.1         0/0.11/0.33
lefh18      he150  5     cl    0/0.17/0.27     0/0.02/0.1         0/0.11/0.33
sdkfz251_1  he203  1     k2    0/0.42/0.67     0/0.15/0.36        0/0.26/0.57
sdkfz251_1  he203  5     cle   0/0.21/0.46     0/0.04/0.15        0/0.18/0.43
sdkfz251_1  he203  10    cl    0/0.09/0.17     0/0/0.03           0/0.1/0.22
sdkfz251_1  he150  1     k3    0/0.2/0.41      0/0.04/0.1         0/0.18/0.38
sdkfz251_1  he150  2.5   cl    0/0.07/0.14     0/0/0.01           0/0.05/0.15
sdkfz251_1  he150  5     cl    0/0.07/0.15     0/0/0.01           0/0.05/0.12
sdkfz222    he203  1     k2    0/0.42/0.71     0/0.15/0.29        0/0.26/0.52
sdkfz222    he203  5     cle   0/0.21/0.44     0/0.04/0.15        0/0.18/0.36
sdkfz222    he203  10    cl    0/0.09/0.2      0/0/0.03           0/0.1/0.23
sdkfz222    he150  1     k3    0/0.2/0.39      0/0.04/0.19        0/0.18/0.37
sdkfz222    he150  2.5   cl    0/0.07/0.19     0/0/0.01           0/0.05/0.2
sdkfz222    he150  5     cl    0/0.07/0.12     0/0/0.01           0/0.05/0.11
t70         he203  1     k2    0/0.42/0.67     0/0.15/0.34        0/0.26/0.57
t70         he203  5     cle   0/0.21/0.38     0/0.04/0.14        0/0.18/0.44
t70         he203  10    cl    0/0.09/0.2      0/0/0.03           0/0.1/0.27
t70         he150  1     k2    0/0.21/0.43     0/0.06/0.18        0/0.29/0.47
t70         he150  2.5   cl    0/0.07/0.15     0/0/0.01           0/0.05/0.16
t70         he150  5     cl    0/0.07/0.15     0/0/0.01           0/0.05/0.16
pz4h        he203  1     k2    0/0.15/0.33     0/0.05/0.12        0/0.12/0.26
pz4h        he203  5     cle   0/0.04/0.13     0/0.02/0.04        0/0.05/0.17
pz4h        he203  10    cl    0/0/0.02        0/0/0              0/0.03/0.08
pz4h        he150  1     k3    0/0.08/0.17     0/0.02/0.06        0/0.05/0.15
pz4h        he150  2.5   cl    0/0.03/0.03     0/0.01/0.03        0/0.02/0.04
pz4h        he150  5     cl    0/0.03/0.03     0/0.01/0.03        0/0.02/0.04
pz6e        he203  1     k2    0/0.01/0.03     0/0/0              0/0.03/0.04
pz6e        he203  5     cle   0/0.01/0.02     0/0/0              0/0.01/0.02
pz6e        he203  10    cl    0/0.02/0.03     0/0/0              0/0/0
pz6e        he150  1     k2    0/0.01/0.02     0/0/0              0/0.03/0.05
pz6e        he150  2.5   cl    0/0/0.03        0/0.01/0.01        0/0/0.01
pz6e        he150  5     cl    0/0/0.03        0/0.01/0.01        0/0/0.01
```
Burst 1: 0 destroyed and 0 explosions in every row. Explosions after burst 3 (sdkfz222 only): table3 .24 / .11 /
.09 / .06 at 203 1 / 2.5 / 5 / 10 m, round 4b .14 / .11 / .11 / .05.

Tyres and tracks did not move: share with at least one tyre / track degraded after burst 1, round 4 -> round 4b
(the rand lines are byte-equal; differences are the random stream, pz4h 203 10 m at N 400: .51 and .51):
```
unit        shell  d m   part    round 4   round 4b
blitz3_6    he203  1     tyre    0.79      0.79
blitz3_6    he203  10    tyre    0.56      0.56
blitz3_6    he150  1     tyre    0.69      0.69
blitz3_6    he150  2.5   tyre    0.47      0.47
pak40       he203  1     tyre    0.90      0.90
pak40       he203  10    tyre    0.67      0.67
pak40       he150  1     tyre    0.82      0.82
pak40       he150  2.5   tyre    0.55      0.55
sdkfz222    he203  1     tyre    0.71      0.77
sdkfz222    he203  10    tyre    0.42      0.50
sdkfz222    he150  1     tyre    0.58      0.59
sdkfz222    he150  2.5   tyre    0.38      0.39
t70         he203  1     track   0.76      0.77
t70         he203  10    track   0.69      0.69
t70         he150  1     track   0.42      0.40
t70         he150  2.5   track   0.28      0.31
pz4h        he203  1     track   0.61      0.65
pz4h        he203  10    track   0.57      0.44
pz4h        he150  1     track   0.32      0.27
pz4h        he150  2.5   track   0.20      0.25
pz6e        he203  1     track   0.53      0.55
pz6e        he203  10    track   0.42      0.52
pz6e        he150  1     track   0.26      0.27
pz6e        he150  2.5   track   0.13      0.20
```
[I]: all chances, the scale, the reading that the table shown to the owner is the target. [T]: the whole round in
game. Results: r4	_4b.txt, r4o_4b.json (round 4b), r4o_r4t3.json (round 4 at the table3 distances).

## Round 4 (2026-12-11): tyres and tracks far out

Owner: "Tires and tracks should have a much higher chance in the far damage". Reading [I]: in the far bands (close
0.6 and 0.4, k3 0.8 a little) a near miss should hit running gear far more often than engine, turret, gun; running
gear no longer falls off with the common band factor, and the 150 class rolls tracks again (the later owner words
win over round 3 "tracks need a direct hit unless massive"). Only the cap file changed, by the generator
E:\arsenal-tmp\wave27\H\r4\gen_cap.js (r3 left as it was). Backup: backups\heavyhe\H4\ (cap file). No new or
changed alert; no other script touched. Nothing here has run in the game [T].

Figures old -> new [I] (all other chances, hull, crew, common band row and 150 factor unchanged):
```
what                                  round 3                          round 4
running gear band row k1/k2/k3/cle/cl 1 / 0.9 / 0.8 / 0.6 / 0.4 (common) 1 / 1 / 0.95 / 0.85 / 0.7 (own row)
150 class factor, tyres               0.75 (common)                    0.85
150 class factor, tracks              no roll                          0.4
soft wheel (trucks, cars)             0.7                              0.85
gun wheel (towed guns)                0.8                              0.9
lt tracks each / lt wheel             0.4 / 0.55                       0.55 / 0.7
md tracks each                        0.45                             0.4   (k1 a little lower, k3 and out higher)
hv tracks each                        0.3                              0.3
```
Chance at the outermost band (cl), c3 = table x 0.7, c2 = table x 0.7 x class factor: truck tyres 0.21 -> 0.51 (150),
light tank track 0 -> 0.15 each (150); engine of a truck at the same burst stays 0.23, turret of a light tank 0.14.

Simulator fix [V in the sim]: the round 3 driver (r3\nmsim2.js) added both include lines to an entity.set that has
them since round 1, so every near-miss handler ran twice (two {"car"} / {"tank"} / {"cannon"} levels, two rolls per
burst). r4\nmsim2.js adds a line only when it is missing. The round 3 table above therefore shows about two rolls per
burst; the game rolls once. Same burst, round 3 chances: blitz3_6 203 close band dead 0/.45/.69 (table above) is
0/.21/.43 with one roll. Raising hull and part chances to 1-(1-p)^2 would restore the table above: NOT done (owner
order covers tyres and tracks only) -> open question for the owner.

Tyre / track: share of bursts with at least one tyre (or one track) degraded after burst 1 (N 100, one roll, both
rounds run in the fixed simulator, r4\run4.sh, results r4\t_r3.txt and r4\t_r4.txt). One wheel roll flats every
tyre of the vehicle at once (components "wheel" break) [I]. 150 near = the nearest band the 150 reached (k1 to k3).
```
unit (group)      part    203 k1/k2    203 k3       203 cle      203 cl       150 near     150 cl
blitz3_6 (soft)   tyres   .63 -> .85   .53 -> .79   .39 -> .74   .25 -> .56   .39 -> .69   .22 -> .47
pak40 (gun)       tyres   .83 -> .90   .68 -> .89   .46 -> .82   .34 -> .67   .61 -> .82   .27 -> .55
lefh18 (gun)      tyres   .83 -> .90   .68 -> .89   .46 -> .82   .34 -> .67   .55 -> .82   .27 -> .55
sdkfz222 (lt)     tyres   .57 -> .68   .40 -> .66   .37 -> .59   .22 -> .42   .37 -> .61   .21 -> .38
sdkfz251_1 (lt)   tyres   .57 -> .68   .40 -> .66   .37 -> .59   .22 -> .42   .37 -> .61   .21 -> .38
sdkfz251_1 (lt)   tracks  .68 -> .85   .60 -> .81   .41 -> .77   .28 -> .69   0   -> .42   0   -> .28
t70 (lt)          tracks  .68 -> .85   .60 -> .81   .41 -> .77   .28 -> .69   0   -> .42   0   -> .28
pz4h (md)         tracks  .72 -> .66   .61 -> .63   .46 -> .58   .40 -> .57   0   -> .32   0   -> .20
pz6e (hv)         tracks  .52 -> .52   .57 -> .62   .37 -> .50   .24 -> .42   0   -> .26   0   -> .13
```
Targets [I] at the outermost band, 150: truck tyre about half (.47), light track a quarter (.28), medium a fifth
(.20), heavy a tenth (.13); 203 higher in every row. Track figures include the robz_frag.inc close-band track rows
(worker G), a few points over the cap roll alone. After 3 bursts at 150 cl: truck tyres .81 (black .49), t70 track
.52 (black .09), pz4h .50 (.10), pz6e .38 (.02).

Whole vehicle: destroyed after burst 1 / 2 / 3, round 3 -> round 4 (same fixed simulator; hull rolls unchanged, the
small moves are the random stream shifting by the extra rolls):
```
unit        shell  band  dead round 3      dead round 4      explosions b3   immobile, alive after b1
blitz3_6    he203  k2    0/.40/.66         0/.40/.66         0 -> 0          .94 -> .98
blitz3_6    he203  cle   0/.21/.43         0/.21/.43         0 -> 0          .74 -> .93
blitz3_6    he203  cl    0/.06/.15         0/.06/.15         0 -> 0          .48 -> .74
blitz3_6    he150  cl    0/.04/.09         0/.04/.09         0 -> 0          .40 -> .62
pak40       he203  k1    0/.34/.68         0/.34/.68         0 -> 0          .83 -> .90
pak40       he203  cle   0/.11/.23         0/.11/.23         0 -> 0          .46 -> .82
pak40       he150  cl    0/.02/.10         0/.02/.10         0 -> 0          .27 -> .55
sdkfz251_1  he203  k1    0/.17/.38         0/.17/.39         0 -> 0          .90 -> .94
sdkfz251_1  he150  k2    0/.04/.11         0/.06/.17         0 -> 0          .36 -> .62
sdkfz222    he203  k1    0/.17/.38         0/.17/.41         .13 -> .11      .84 -> .91
t70         he203  k1    0/.17/.40         0/.17/.34         0 -> 0          .93 -> .95
t70         he150  cl    0/.01/.02         0/0/.01           0 -> 0          .26 -> .49
pz4h        he203  k1    0/.05/.12         0/.05/.12         0 -> 0          .92 -> .92
pz6e        he203  k1    0/0/0             0/0/0             0 -> 0          .77 -> .77
```
First burst: 0 destroyed, 0 explosions in every row. Immobilised, not destroyed [V in the sim]: with the running
gear rolls alone at chance 1 (env R4_RG_ONLY), blitz3_6, pak40, sdkfz222, sdkfz251_1, t70, pz6e at 203 / 150 close
and far: cannot move after burst 1, tyres / tracks black after burst 2, 0 destroyed and 0 explosions after 3 bursts.
In the game a truck stops at 2 flat or destroyed tyres (car.inc check_work_mover); a flat tyre on a moving vehicle
is shredded to black after a while (robz_tyre_flat).

105 class: no change. The near-miss rule has no 105 class (robz_nm_layer drops nm_c1), so it has no wheel or track
roll here; 105 near misses keep the robz_frag.inc rows of worker G. A 105 roll would need robz_nearmiss.inc (shared):
not done, open.

[I]: every figure above, the reading of the owner words, the targets. [T]: the whole round in game; that one
{components "wheel" break} flats every tyre; that 2 flats stop a truck under a near miss; the far-band look and feel.
Lint: ialint on the mod, no finding in the near-miss files.

## Round 3 (2026-12-11): between round 1 and round 2

Owner: "Now it seems a bit too weak with the degredation". Same design as round 2, only the chance table changed
(E:\arsenal-tmp\wave27\H\r3\gen_cap.js is now the current generator). File changed: robz_nearmiss_cap.inc only
(robz_nearmiss.inc unchanged). Backups: backups\heavyhe\H3\ (both files). Mine rules untouched.
- Band factors k1 1, k2 0.9, k3 0.8, close over 10: 0.6, close 0.4; every band a hard step (worn step unused).
- 150 class factor 0.75 (was 0.65) and no track roll for the 150 class (tracks need a direct hit unless massive).
- Chances at c3 k1 [I]: soft engine 0.75 wheel 0.7 cab 0.7 cargo bed 0.7 fuel 0.5 gun 0.5, hull 0.7, crew 0.3;
  gun gun 0.85 wheel 0.8 shield 0.9, hull 0.6; lt engine 0.55 transmission 0.45 tracks 0.4 each wheel 0.55 turret
  0.45 gun 0.45 mantlet 0.3, hull 0.38, crew 0.15; md engine 0.5 transmission 0.4 tracks 0.45 each turret 0.4 gun
  0.35 turret drive 0.3 elevation drive 0.25, hull 0.22, crew 0.08; hv engine 0.35 transmission 0.3 tracks 0.3
  each turret 0.25 gun 0.2 turret drive 0.2 elevation drive 0.15, hull 0.09, crew 0.04.
- First burst: 0 destroyed and 0 explosions in all 80 rows. 150 at 10 m: no layer over 1.5, nothing (as before).
- Lint: sdllint and ialint, no finding in my files beyond the fragment infos.

Round 3 table (N 100; parts degraded = red + black after burst 1):
```
unit       shell  d m  | dead b1/b2/b3: round 1 | round 2 | round 3 | degraded b1 r1 r2 r3 | red b1 | expl b3
blitz3_6   he203 1    | 0/0/0.47      | 0/0.34/0.65     | 0/0.66/0.94     |  9.0  4.3  6.4           | 3.97     |    0
blitz3_6   he203 2.5  | 0/0/0         | 0/0.23/0.42     | 0/0.45/0.69     |  9.0  3.0  5.3           | 3.94     |    0
blitz3_6   he203 5    | 0/0/0         | 0/0.23/0.42     | 0/0.45/0.69     |  9.0  3.0  5.3           | 3.94     |    0
blitz3_6   he203 10   | 0/0/0         | 0/0.09/0.13     | 0/0.26/0.54     |  6.7  0.0  3.7           | 3.18     |    0
blitz3_6   he203 20   | 0/0/0         | 0/0/0           | 0/0/0           |  2.0  0.0  0.0           |    0     |    0
blitz3_6   he150 1    | 0/0/0         | 0/0.23/0.42     | 0/0.45/0.69     |  9.0  3.0  5.3           | 3.94     |    0
blitz3_6   he150 2.5  | 0/0/0         | 0/0.02/0.04     | 0/0.23/0.42     |  8.2  0.0  3.0           | 2.68     |    0
blitz3_6   he150 5    | 0/0/0         | 0/0.02/0.04     | 0/0.23/0.42     |  6.9  0.0  3.0           | 2.68     |    0
blitz3_6   he150 10   | 0/0/0         | 0/0/0           | 0/0/0           |  2.0  0.0  0.0           |    0     |    0
blitz3_6   he150 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
sdkfz251_1 he203 1    | 0/1/1         | 0/0.25/0.48     | 0/0.42/0.67     |  6.0  3.6  5.3           | 3.95     |    0
sdkfz251_1 he203 2.5  | 0/0.77/0.95   | 0/0.08/0.18     | 0/0.21/0.42     |  5.0  2.0  3.9           | 3.26     |    0
sdkfz251_1 he203 5    | 0/0.89/1      | 0/0.08/0.17     | 0/0.21/0.46     |  5.0  2.0  3.9           | 3.26     |    0
sdkfz251_1 he203 10   | 0/0.89/1      | 0/0.01/0.04     | 0/0.09/0.17     |  3.0  0.0  2.6           | 2.22     |    0
sdkfz251_1 he203 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
sdkfz251_1 he150 1    | 0/0.48/0.73   | 0/0.08/0.17     | 0/0.2/0.41      |  2.0  2.0  2.9           | 2.34     |    0
sdkfz251_1 he150 2.5  | 0/0/0         | 0/0/0.03        | 0/0.07/0.14     |  1.1  0.0  1.7           | 1.48     |    0
sdkfz251_1 he150 5    | 0/0/0.01      | 0/0/0.03        | 0/0.07/0.15     |  1.1  0.0  1.7           | 1.48     |    0
sdkfz251_1 he150 10   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
sdkfz251_1 he150 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
sdkfz222   he203 1    | 0/1/1         | 0/0.25/0.49     | 0/0.42/0.71     |  8.0  3.8  5.8           | 4.17     | 0.24
sdkfz222   he203 2.5  | 0/0.96/1      | 0/0.08/0.18     | 0/0.21/0.44     |  7.0  2.1  4.3           | 3.58     | 0.11
sdkfz222   he203 5    | 0/0.99/1      | 0/0.08/0.18     | 0/0.21/0.44     |  7.1  2.1  4.3           | 3.58     | 0.09
sdkfz222   he203 10   | 0/0.98/1      | 0/0.01/0.04     | 0/0.09/0.2      |  4.0  0.0  2.9           | 2.52     | 0.06
sdkfz222   he203 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
sdkfz222   he150 1    | 0/1/1         | 0/0.08/0.16     | 0/0.2/0.39      |  5.0  2.1  4.0           |  3.2     | 0.12
sdkfz222   he150 2.5  | 0/0.92/1      | 0/0/0.03        | 0/0.07/0.19     |  4.0  0.0  2.4           | 2.16     | 0.06
sdkfz222   he150 5    | 0/0.95/0.99   | 0/0/0.03        | 0/0.07/0.12     |  2.0  0.0  2.4           | 2.16     | 0.06
sdkfz222   he150 10   | 0/0/0.76      | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
sdkfz222   he150 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
t70        he203 1    | 0/1/1         | 0/0.25/0.54     | 0/0.42/0.67     |  6.0  3.0  4.4           | 3.38     |    0
t70        he203 2.5  | 0/1/1         | 0/0.08/0.19     | 0/0.21/0.41     |  4.1  1.8  3.1           | 2.65     |    0
t70        he203 5    | 0/1/1         | 0/0.08/0.16     | 0/0.21/0.38     |  5.2  1.8  3.1           | 2.65     |    0
t70        he203 10   | 0/0/0         | 0/0.01/0.02     | 0/0.09/0.2      |  1.2  0.0  2.1           | 1.85     |    0
t70        he203 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.1  0.0  0.0           |    0     |    0
t70        he150 1    | 0/0/0         | 0/0.14/0.28     | 0/0.21/0.43     |  1.3  2.3  2.4           | 1.96     |    0
t70        he150 2.5  | 0/0/0         | 0/0/0.03        | 0/0.07/0.15     |  0.1  0.0  1.3           | 1.14     |    0
t70        he150 5    | 0/0/0         | 0/0/0.03        | 0/0.07/0.15     |  0.1  0.0  1.3           | 1.14     |    0
t70        he150 10   | 0/0/0         | 0/0/0           | 0/0/0           |  0.1  0.0  0.0           |    0     |    0
t70        he150 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
pz4h       he203 1    | 0/0.89/1      | 0/0.07/0.13     | 0/0.15/0.33     | 14.0  2.4  4.8           | 3.73     |    0
pz4h       he203 2.5  | 0/0/0         | 0/0.02/0.02     | 0/0.04/0.11     |  7.0  1.2  3.0           | 2.48     |    0
pz4h       he203 5    | 0/0/0.02      | 0/0.02/0.02     | 0/0.04/0.13     |  8.1  1.2  3.0           | 2.48     |    0
pz4h       he203 10   | 0/0/0.04      | 0/0.01/0.01     | 0/0/0.02        |  5.2  0.0  2.2           | 1.98     |    0
pz4h       he203 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
pz4h       he150 1    | 0/0/0         | 0/0.02/0.05     | 0/0.08/0.17     |  5.0  1.2  2.4           | 2.07     |    0
pz4h       he150 2.5  | 0/0/0         | 0/0.01/0.01     | 0/0.03/0.03     |  5.1  0.0  1.2           | 1.06     |    0
pz4h       he150 5    | 0/0/0         | 0/0.01/0.01     | 0/0.03/0.03     |  5.1  0.0  1.2           | 1.06     |    0
pz4h       he150 10   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
pz4h       he150 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
pz6e       he203 1    | 0/0/0         | 0/0.01/0.01     | 0/0.01/0.03     |  8.0  1.4  3.1           | 2.59     |    0
pz6e       he203 2.5  | 0/0/0         | 0/0/0           | 0/0.01/0.02     |  7.1  0.7  2.3           | 2.06     |    0
pz6e       he203 5    | 0/0/0         | 0/0/0           | 0/0.01/0.02     |  7.1  0.7  2.3           | 2.06     |    0
pz6e       he203 10   | 0/0/0         | 0/0/0           | 0/0.02/0.03     |  5.1  0.0  1.5           | 1.46     |    0
pz6e       he203 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
pz6e       he150 1    | 0/0/0         | 0/0.01/0.01     | 0/0.01/0.02     |  6.6  1.0  1.7           | 1.52     |    0
pz6e       he150 2.5  | 0/0/0         | 0/0/0           | 0/0/0.03        |  6.1  0.0  0.8           | 0.75     |    0
pz6e       he150 5    | 0/0/0         | 0/0/0           | 0/0/0.03        |  4.1  0.0  0.8           | 0.75     |    0
pz6e       he150 10   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
pz6e       he150 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
pak40      he203 1    | 0/1/1         | 0/0.65/0.9      | 0/0.81/0.96     |  5.0  2.2  3.0           | 0.83     |    0
pak40      he203 2.5  | 0/1/1         | 0/0.42/0.7      | 0/0.63/0.87     |  5.0  1.8  2.7           | 1.32     |    0
pak40      he203 5    | 0/1/1         | 0/0.23/0.41     | 0/0.42/0.71     |  5.0  1.3  2.3           | 1.64     |    0
pak40      he203 10   | 0/1/1         | 0/0.05/0.1      | 0/0.23/0.45     |  4.1  0.0  1.8           | 1.39     |    0
pak40      he203 20   | 0/0/0         | 0/0/0           | 0/0/0           |  2.0  0.0  0.0           |    0     |    0
pak40      he150 1    | 0/1/1         | 0/0.33/0.54     | 0/0.51/0.79     |  5.0  1.5  2.5           | 1.59     |    0
pak40      he150 2.5  | 0/1/1         | 0/0.03/0.07     | 0/0.17/0.27     |  4.2  0.0  1.5           | 1.28     |    0
pak40      he150 5    | 0/1/1         | 0/0.03/0.07     | 0/0.17/0.27     |  4.2  0.0  1.5           | 1.28     |    0
pak40      he150 10   | 0/0/0         | 0/0/0           | 0/0/0           |  2.0  0.0  0.0           |    0     |    0
pak40      he150 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
lefh18     he203 1    | 0/1/1         | 0/0.53/0.79     | 0/0.73/0.92     |  5.0  2.0  2.9           |  1.1     |    0
lefh18     he203 2.5  | 0/1/1         | 0/0.23/0.41     | 0/0.42/0.71     |  5.0  1.3  2.3           | 1.64     |    0
lefh18     he203 5    | 0/1/1         | 0/0.23/0.41     | 0/0.42/0.71     |  5.0  1.3  2.3           | 1.64     |    0
lefh18     he203 10   | 0/1/1         | 0/0.05/0.11     | 0/0.23/0.38     |  5.0  0.0  1.8           | 1.39     |    0
lefh18     he203 20   | 0/0/0         | 0/0/0           | 0/0/0           |  1.0  0.0  0.0           |    0     |    0
lefh18     he150 1    | 0/1/1         | 0/0.33/0.56     | 0/0.51/0.82     |  5.0  1.5  2.5           | 1.59     |    0
lefh18     he150 2.5  | 0/1/1         | 0/0.03/0.07     | 0/0.17/0.27     |  3.2  0.0  1.5           | 1.28     |    0
lefh18     he150 5    | 0/1/1         | 0/0.03/0.07     | 0/0.17/0.27     |  3.2  0.0  1.5           | 1.28     |    0
lefh18     he150 10   | 0/0/0         | 0/0/0           | 0/0/0           |  1.0  0.0  0.0           |    0     |    0
lefh18     he150 20   | 0/0/0         | 0/0/0           | 0/0/0           |  0.0  0.0  0.0           |    0     |    0
```

## Round 2 (2026-12-11): chance of degradation, AT mine wheel knock-out

Owner: "The near misses do sound harsh. It should be more by chance of degredation" and "At mine under a wheel
should definitely kill a truck and a high chance to kill armored cars." Backups: backups\heavyhe\H2\ (3 files).
Files: robz_nearmiss.inc, robz_nearmiss_cap.inc (regenerated by E:\arsenal-tmp\wave27\H\r2\gen_cap.js, the chance
table lives there and in the file header), robz_mine.inc. Apply script: r2\apply2.js. car.inc, cannon.inc, moto.inc,
general_scripts_defines.inc unchanged in round 2 (their round 1 caps stay, now mostly redundant).

Near miss, new design [I]:
- One roll per component per near miss: chance = table (c3 k1) x band factor (k1 1, k2 0.85, k3 0.7, close with a
  layer over 10: 0.45, close: 0.2) x class factor (203: 1, 150: 0.65). k1 to close-over-10 = hard step (working to
  red, red to black); close = soft step (worn tag nmw_<part>, then red, then black).
- Groups: soft (car block) engine 0.5 wheel 0.5 cab 0.4 cargo bed 0.4 fuel 0.3 (no fire) gun 0.3, hull 0.53, crew
  0.25; gun (cannon) gun 0.45 wheel 0.45 shield 0.5, hull 0.5; lt (armored_car or light) engine 0.4 transmission
  0.3 tracks 0.3 each wheel 0.4 turret 0.3 gun 0.3, hull 0.3, crew 0.12; md (rest) engine 0.3 transmission 0.2
  tracks 0.3 turret 0.2 gun 0.2, hull 0.14, crew 0.06; hv (heavy) engine 0.18 transmission 0.12 tracks 0.2 turret
  0.12 gun 0.12, hull 0.04, crew 0.03.
- Hull: 1st success = strained (nm_hull); a success on a later near miss = knock-out (soft: quiet energy wreck;
  gun: explosion event made quiet by the guard; armour: robz_pool_ko). First near miss never knocks out.
- Wear pools no longer fed by near misses (no sure steps). The worn step is the per-component wear.

Gated (not stacked): while a near-miss window is open (rz_nm) and the blast is no direct hit (nm_dh rz_dh sg_bh
sg_dh bh_hit), no mine, no bullet, the top {"vehicle"} block of robz_nearmiss_cap.inc overloads blast_hit, blast,
break_armor, break_armor_again and does not call {inherited}. That gates, on near misses only:
- CD safety_pool.inc blast_hit (pool blast steps, floor hold), robz_gun_wear.inc gun pool steps (cannon.inc blast);
- G robz_frag_part (every {on blast} caller: car, cannon, tank_*.inc) and its close-band roll for armour;
- E and older rows of tank_*.inc {on blast} and general_scripts_defines.inc break_armor (crew kills, body, tracks,
  side skirts torn), tank.inc blast_hit (op_ open-top rows), robz_asv.inc blast_hit is above my block (still runs);
- car.inc and cannon.inc blast and break rows (blast_body, tear rows, do_armor_break).
The part the engine breaks right after a gated break_armor is mended at once (tag nm_mend 0.1 s, {on break
overload} -> {component repair}), as CD robz_pool_floor_hold does for the hull. The burst mark moved from the low
block into the blast_hit overload (it must run before the gate). Any other blast on the same vehicle inside the
1.2 s window is gated too: a salvo counts as one near miss at the nearest layer [I].

AT mine wheel strike (rzm_wf = the wheel was the first part over the floor; hull-first bursts keep the F rolls):
car or truck (tag car) knock-out 1 (blast_body); armoured car (armored_car, no track part) 0.70, mine_light 0.35;
half-track (armored_car with a track part) 0.40, mine_light 0.20 [I, coordinator gave none]. Wheel torn and black
as before. Alerts: robz_mine_ko (report line), robz_mine_ko_family (new: wheel strike on a vehicle with neither tag).
mine_light rows not simulated (no mine file has the tag).

Round 2 results (N 100; before = round 1, after = round 2; red+black = parts degraded after the first burst):
```
unit       shell d m  | dead b1 b2 b3 before -> after        | expl b3 b->a | red+black b1 before -> after
blitz3_6   he203 1   |    0    0 0.47 ->    0 0.34 0.65   |    0 ->    0 |    9 -> 4.34
blitz3_6   he203 2.5 |    0    0    0 ->    0 0.23 0.42   |    0 ->    0 |    9 ->    3
blitz3_6   he203 5   |    0    0    0 ->    0 0.23 0.42   |    0 ->    0 |    9 ->    3
blitz3_6   he203 10  |    0    0    0 ->    0 0.09 0.13   |    0 ->    0 | 6.67 -> 0.02
blitz3_6   he203 20  |    0    0    0 ->    0    0    0   |    0 ->    0 |    2 ->    0
blitz3_6   he150 1   |    0    0    0 ->    0 0.23 0.42   |    0 ->    0 |    9 ->    3
blitz3_6   he150 2.5 |    0    0    0 ->    0 0.02 0.04   |    0 ->    0 | 8.24 -> 0.01
blitz3_6   he150 5   |    0    0    0 ->    0 0.02 0.04   |    0 ->    0 | 6.88 -> 0.01
blitz3_6   he150 10  |    0    0    0 ->    0    0    0   |    0 ->    0 |    2 ->    0
blitz3_6   he150 20  |    0    0    0 ->    0    0    0   |    0 ->    0 |    0 ->    0
sdkfz251_1 he203 1   |    0    1    1 ->    0 0.25 0.48   |    0 ->    0 |    6 -> 3.58
sdkfz251_1 he203 2.5 |    0 0.77 0.95 ->    0 0.08 0.18   |    0 ->    0 |    5 -> 2.02
sdkfz251_1 he203 5   |    0 0.89    1 ->    0 0.08 0.17   |    0 ->    0 |    5 -> 2.02
sdkfz251_1 he203 10  |    0 0.89    1 ->    0 0.01 0.04   |    0 ->    0 |    3 -> 0.01
sdkfz251_1 he203 20  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.04 ->    0
sdkfz251_1 he150 1   |    0 0.48 0.73 ->    0 0.08 0.17   |    0 ->    0 |    2 -> 2.02
sdkfz251_1 he150 2.5 |    0    0    0 ->    0    0 0.03   |    0 ->    0 | 1.06 ->    0
sdkfz251_1 he150 5   |    0    0 0.01 ->    0    0 0.03   |    0 ->    0 | 1.06 ->    0
sdkfz251_1 he150 10  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.04 ->    0
sdkfz251_1 he150 20  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.03 ->    0
sdkfz222   he203 1   |    0    1    1 ->    0 0.25 0.49   | 0.54 -> 0.13 |    8 -> 3.76
sdkfz222   he203 2.5 |    0 0.96    1 ->    0 0.08 0.18   | 0.61 -> 0.06 | 7.04 -> 2.06
sdkfz222   he203 5   |    0 0.99    1 ->    0 0.08 0.18   | 0.65 -> 0.06 | 7.11 -> 2.06
sdkfz222   he203 10  |    0 0.98    1 ->    0 0.01 0.04   | 0.61 -> 0.01 | 4.04 -> 0.01
sdkfz222   he203 20  |    0    0    0 ->    0    0    0   |    0 ->    0 |    0 ->    0
sdkfz222   he150 1   |    0    1    1 ->    0 0.08 0.16   | 0.61 -> 0.04 |    5 -> 2.06
sdkfz222   he150 2.5 |    0 0.92    1 ->    0    0 0.03   | 0.58 ->    0 |    4 ->    0
sdkfz222   he150 5   |    0 0.95 0.99 ->    0    0 0.03   | 0.58 ->    0 |    2 ->    0
sdkfz222   he150 10  |    0    0 0.76 ->    0    0    0   |  0.5 ->    0 |    0 ->    0
sdkfz222   he150 20  |    0    0    0 ->    0    0    0   |    0 ->    0 |    0 ->    0
t70        he203 1   |    0    1    1 ->    0 0.25 0.54   |    0 ->    0 |    6 -> 2.99
t70        he203 2.5 |    0    1    1 ->    0 0.08 0.19   |    0 ->    0 | 4.14 -> 1.76
t70        he203 5   |    0    1    1 ->    0 0.08 0.16   |    0 ->    0 | 5.16 -> 1.76
t70        he203 10  |    0    0    0 ->    0 0.01 0.02   |    0 ->    0 |  1.2 -> 0.01
t70        he203 20  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.09 ->    0
t70        he150 1   |    0    0    0 ->    0 0.14 0.28   |    0 ->    0 | 1.28 -> 2.27
t70        he150 2.5 |    0    0    0 ->    0    0 0.03   |    0 ->    0 | 0.05 ->    0
t70        he150 5   |    0    0    0 ->    0    0 0.03   |    0 ->    0 | 0.15 ->    0
t70        he150 10  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.08 ->    0
t70        he150 20  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.02 ->    0
pz4h       he203 1   |    0 0.89    1 ->    0 0.07 0.13   |    0 ->    0 |   14 -> 2.36
pz4h       he203 2.5 |    0    0    0 ->    0 0.02 0.02   |    0 ->    0 |    7 -> 1.23
pz4h       he203 5   |    0    0 0.02 ->    0 0.02 0.02   |    0 ->    0 | 8.06 -> 1.23
pz4h       he203 10  |    0    0 0.04 ->    0 0.01 0.01   |    0 ->    0 | 5.16 -> 0.01
pz4h       he203 20  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.04 ->    0
pz4h       he150 1   |    0    0    0 ->    0 0.02 0.05   |    0 ->    0 |    5 -> 1.23
pz4h       he150 2.5 |    0    0    0 ->    0 0.01 0.01   |    0 ->    0 | 5.07 -> 0.01
pz4h       he150 5   |    0    0    0 ->    0 0.01 0.01   |    0 ->    0 | 5.07 -> 0.01
pz4h       he150 10  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.02 ->    0
pz4h       he150 20  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.02 ->    0
pz6e       he203 1   |    0    0    0 ->    0 0.01 0.01   |    0 ->    0 |    8 -> 1.43
pz6e       he203 2.5 |    0    0    0 ->    0    0    0   |    0 ->    0 | 7.07 -> 0.71
pz6e       he203 5   |    0    0    0 ->    0    0    0   |    0 ->    0 | 7.07 -> 0.71
pz6e       he203 10  |    0    0    0 ->    0    0    0   |    0 ->    0 | 5.07 -> 0.01
pz6e       he203 20  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.04 ->    0
pz6e       he150 1   |    0    0    0 ->    0 0.01 0.01   |    0 ->    0 | 6.64 -> 1.03
pz6e       he150 2.5 |    0    0    0 ->    0    0    0   |    0 ->    0 | 6.07 -> 0.01
pz6e       he150 5   |    0    0    0 ->    0    0    0   |    0 ->    0 | 4.07 -> 0.01
pz6e       he150 10  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.02 ->    0
pz6e       he150 20  |    0    0    0 ->    0    0    0   |    0 ->    0 | 0.02 ->    0
pak40      he203 1   |    0    1    1 ->    0 0.65  0.9   |    0 ->    0 |    5 -> 2.24
pak40      he203 2.5 |    0    1    1 ->    0 0.42  0.7   |    0 ->    0 |    5 -> 1.75
pak40      he203 5   |    0    1    1 ->    0 0.23 0.41   |    0 ->    0 |    5 -> 1.33
pak40      he203 10  |    0    1    1 ->    0 0.05  0.1   |    0 ->    0 | 4.07 ->    0
pak40      he203 20  |    0    0    0 ->    0    0    0   |    0 ->    0 |    2 ->    0
pak40      he150 1   |    0    1    1 ->    0 0.33 0.54   |    0 ->    0 |    5 ->  1.5
pak40      he150 2.5 |    0    1    1 ->    0 0.03 0.07   |    0 ->    0 |  4.2 ->    0
pak40      he150 5   |    0    1    1 ->    0 0.03 0.07   |    0 ->    0 | 4.16 ->    0
pak40      he150 10  |    0    0    0 ->    0    0    0   |    0 ->    0 |    2 ->    0
pak40      he150 20  |    0    0    0 ->    0    0    0   |    0 ->    0 |    0 ->    0
lefh18     he203 1   |    0    1    1 ->    0 0.53 0.79   |    0 ->    0 |    5 -> 1.99
lefh18     he203 2.5 |    0    1    1 ->    0 0.23 0.41   |    0 ->    0 |    5 -> 1.33
lefh18     he203 5   |    0    1    1 ->    0 0.23 0.41   |    0 ->    0 |    5 -> 1.33
lefh18     he203 10  |    0    1    1 ->    0 0.05 0.11   |    0 ->    0 |    5 ->    0
lefh18     he203 20  |    0    0    0 ->    0    0    0   |    0 ->    0 | 1.04 ->    0
lefh18     he150 1   |    0    1    1 ->    0 0.33 0.56   |    0 ->    0 |    5 ->  1.5
lefh18     he150 2.5 |    0    1    1 ->    0 0.03 0.07   |    0 ->    0 |  3.2 ->    0
lefh18     he150 5   |    0    1    1 ->    0 0.03 0.07   |    0 ->    0 | 3.23 ->    0
lefh18     he150 10  |    0    0    0 ->    0    0    0   |    0 ->    0 | 1.02 ->    0
lefh18     he150 20  |    0    0    0 ->    0    0    0   |    0 ->    0 |    0 ->    0
```
AT mine rows, round 2 (wheel black, dead; before -> after):
```
blitz3_6    under a wheel        1.00, 0    -> 1.00, 1.00
sdkfz222    under a wheel        1.00, 0    -> 1.00, 0.73
sdkfz251_1  under a front wheel  1.00, 0    -> 1.00, 0.49  (0.40 roll plus other paths, N 100)
blitz3_6    belly_mid            1.00, 0.52 -> 1.00, 0.52  (F belly roll, unchanged)
sdkfz222    belly_mid            0,    0.23 -> 0,    0.23  [T]
sdkfz251_1  belly_mid            0.75, 0.81 -> 0.75, 0.81
```
Round 2 open: 10 m of a 203 and 2.5-5 m of a 150 now give mostly worn marks only (close band x 0.2, soft step):
raise the close factor if the owner wants more there. sdkfz222 cook-off (explosion count) after a quiet knock-out
on burst 3 at 1 m: 0.13. Lint round 2: sdllint and ialint, no finding in my files beyond the fragment infos.
Round 1 sections below are superseded where they speak of sure effects and pool steps.

## Files (mod tree robz realism mod 1.31.0, resource/set/interaction_entity)

| file | change |
|---|---|
| robz_nearmiss.inc (new) | tuning block, defines, LOW block {"vehicle"}: burst mark rz_nm, bands, 1.2 s window |
| robz_nearmiss_cap.inc (new) | wreck guards, class effects per car / cannon / tank, soft wear pools + full handlers |
| car.inc | F mine edits 1-3; G hook {on blast ("robz_frag_part")}; near-miss cap in blast_body; wheeled blocks |
|  | call robz_mine_wheel_blast (was robz_tear_vehicle_wheel_blast) |
| tank/general_scripts_defines.inc | near-miss caps (else tagged "rz_nm") in break_armor / again, outside F marks |
| cannon.inc | G hook first line of {on blast overload}; near-miss cap in do_armor_break; mine wheel tear row |
| moto.inc | I edits (robz_ff_engine_rinc / hinc); {on blast ("robz_mine_wheel_blast_moto")} |
| robz_mine.inc | AT mine wheel tear block appended (robz_mine_wheel_pick / pick2 / check / blast / blast_moto) |

Backups: E:\RobZ Realism\backups\heavyhe\H\resource\set\interaction_entity\ (5 originals). Scratch, driver and
apply script: E:\arsenal-tmp\wave27\H\ (apply.js, nmsim.js, minewheel.js). Each changed block has a dated comment.

## entity.set include lines (NOT applied, coordinator adds them)

    (include "robz_nearmiss.inc")       right after (include "vehicle.inc")
    (include "robz_nearmiss_cap.inc")   right after (include "cannon.inc"), before robz_karl.inc
Each with: ; 2026-12-10 owner: "Near misses of super large (203+) ... Be realistic" (worker H). Was: none
Without them the rule is dead text (sdllint shows only "fragment read alone" infos for both files).

## Numbers [I] (tuning block in robz_nearmiss.inc head; pool steps and chances in robz_nearmiss_cap.inc)

- Distances = chart x 2, 150 class at 0.41 of the 203 charge. Bands k1 / k2 / k3 (core) and close (one layer >1.5).
- Pool steps per near miss: c3 6/5/4/2/1, c2 4/3/2/1. Cap step 9 on the first near miss (no knock-out), 10 later.
- First near miss: explosion, mp_destroy, destroy_energy_overload, robz_nx_burnout, robz_pool_ko held (rz_nm_kb
  steps the pool back one). Later near miss: explosion becomes a quiet burn-out wreck (rz_nm_q keeps it quiet).
- Direct hit is never a near miss: rz_dh (0.2 s, any shell bullet_hit / pierce), sg_bh, sg_dh, and bh_hit of E
  (robz_bighe_direct) all mark the burst nm_dh.
- Mines: mine_heavy and untagged tear; mine_light tears [I]; antipersonnel no tear [I]. Floor E 1.5 at the wheel.
  Wheel first: that wheel. Track first: none. Hull / engine first: the next wheel reached, any energy [T].
  Car driver roll of F kept. One tear path: tear_wheel (cars, guns), robz_tear_wheel_piece (moto).

## Alerts (new)

robz_nm_wreck_blocked, robz_nm_band_gap, robz_nm_family_unknown, robz_nm_pool_stuck, robz_mine_part_not_black.

## Requests

- G: robz_frag leaves rf_c1..rf_c3 set when no rf_on roll is pending; robz_nm_end clears them now. Please clear
  them in robz_frag too.
- E: none. No new pool parts in safety_pool.inc: fuel and shield top steps are defined in robz_nearmiss_cap.inc
  (robz_wp_top_fuel / shield on robz_wp_reach), so E gen_pool.js stays the current generator.

## Not done / open

- Crew shock: no mechanic (crew rows are kill chances only). Passengers are not killed.
- One shared wheel pool per vehicle (as CD). Rockets and specials with wide cores fall in k1 at long range.
- Bomb layers under 10.6 not seen by the sim. Dead-crew mp_destroy held on the first near miss.
- sdkfz222 mine under the belly tears no wheel (no wheel blast part reached in the sim) [T].
- sdkfz222 "explodes" 0.5-0.65 after burst 2-3: the slow cook-off (robz_ck_start after the quiet burn-out) of its
  load, minutes later, not a vehicle explosion [I]. Check in game.
- Light armour (222, 251) and t70 die quietly on the 2nd near miss within 5-10 m of a 203; guns always on the 2nd.
  pz4h / pz6e black 4-6 parts on the first burst at 2.5-10 m (tracks, wheels, fittings: mostly E / CD / G rows).
  Tune in the tuning block if the owner finds this too harsh.
- Gun alerts gw_ko_failed (explosion held) and tear_gun_no_link / tear_no_bone (old tear rows) seen in the sim.

## Lint (findings in my files only)

sdllint: only SDL_FRAGMENT_MACRO infos for the two new files (includer line not yet in entity.set). ialint: none.

## Game checks owed [T]

1. 203 burst 2 m beside a truck, a 251, a Pz IV: no explosion, no wreck; parts and crew hit; a 2nd burst finishes.
2. AT mine under a truck front wheel: that wheel torn off and black, truck alive; under a 251 front wheel the same.
3. 149+ direct hit on a tank: E rows only, no near-miss pool steps (game.log, no ROBZ-ALERT robz_nm_*).
4. game.log: no ROBZ-ALERT robz_nm_* or robz_mine_part_not_black.

## Simulator round 1 (iasim / armorsim, N 100, ground burst d m beside the hull edge, 3 bursts in a row)

```
unit       shell d m   old b1 dead | new dead b1 b2 b3 | explodes b1 b2 b3 | black parts b1 b2 b3
blitz3_6   he203 1       1        |    0    0 0.47   |    0    0    0      |    7    7 8.47
blitz3_6   he203 2.5     1        |    0    0    0   |    0    0    0      | 6.06 6.89 6.98
blitz3_6   he203 5       1        |    0    0    0   |    0    0    0      | 5.65 6.59 6.89
blitz3_6   he203 10      1        |    0    0    0   |    0    0    0      | 2.97 4.18 4.84
blitz3_6   he203 20      0        |    0    0    0   |    0    0    0      |    0    0 1.01
blitz3_6   he150 1       1        |    0    0    0   |    0    0    0      |    7    7    7
blitz3_6   he150 2.5     1        |    0    0    0   |    0    0    0      | 4.02 6.28 6.85
blitz3_6   he150 5       1        |    0    0    0   |    0    0    0      | 2.06 3.93 4.73
blitz3_6   he150 10      0        |    0    0    0   |    0    0    0      |    0    0 1.01
blitz3_6   he150 20      0        |    0    0    0   |    0    0    0      |    0    0    0
sdkfz251_1 he203 1    0.75        |    0    1    1   |    0    0    0      |    5  9.6   10
sdkfz251_1 he203 2.5     0        |    0 0.77 0.95   |    0    0    0      |    2 8.37  9.7
sdkfz251_1 he203 5       0        |    0 0.89    1   |    0    0    0      |    2  8.3 9.67
sdkfz251_1 he203 10      0        |    0 0.89    1   |    0    0    0      |    1 8.03 9.64
sdkfz251_1 he203 20      0        |    0    0    0   |    0    0    0      |    0    0    0
sdkfz251_1 he150 1       0        |    0 0.48 0.73   |    0    0    0      | 0.51 5.52 7.42
sdkfz251_1 he150 2.5     0        |    0    0    0   |    0    0    0      | 0.51 0.93 0.99
sdkfz251_1 he150 5       0        |    0    0 0.01   |    0    0    0      | 0.51 0.89 1.01
sdkfz251_1 he150 10      0        |    0    0    0   |    0    0    0      |    0    0    0
sdkfz251_1 he150 20      0        |    0    0    0   |    0    0    0      |    0    0    0
sdkfz222   he203 1    0.98        |    0    1    1   |    0 0.54 0.54      | 5.27 8.98    9
sdkfz222   he203 2.5  0.94        |    0 0.96    1   |    0 0.58 0.61      | 4.34 8.77 8.97
sdkfz222   he203 5    0.94        |    0 0.99    1   |    0 0.61 0.65      | 4.34 8.87    9
sdkfz222   he203 10   0.79        |    0 0.98    1   |    0 0.57 0.61      |    2 8.55 8.95
sdkfz222   he203 20      0        |    0    0    0   |    0    0    0      |    0    0    0
sdkfz222   he150 1    0.96        |    0    1    1   |    0  0.6 0.61      |    3 8.91    9
sdkfz222   he150 2.5     0        |    0 0.92    1   |    0 0.54 0.58      | 2.12 8.59    9
sdkfz222   he150 5       0        |    0 0.95 0.99   |    0 0.55 0.58      | 1.06 8.66 8.94
sdkfz222   he150 10      0        |    0    0 0.76   |    0    0  0.5      |    0    0 6.84
sdkfz222   he150 20      0        |    0    0    0   |    0    0    0      |    0    0    0
t70        he203 1       1        |    0    1    1   |    0    0    0      | 1.65   12   12
t70        he203 2.5     1        |    0    1    1   |    0    0    0      |    0   12   12
t70        he203 5       1        |    0    1    1   |    0    0    0      |    0   12   12
t70        he203 10      0        |    0    0    0   |    0    0    0      |    0 0.48 1.13
t70        he203 20      0        |    0    0    0   |    0    0    0      |    0    0    0
t70        he150 1       0        |    0    0    0   |    0    0    0      | 0.36 1.08  1.5
t70        he150 2.5     0        |    0    0    0   |    0    0    0      |    0    0    0
t70        he150 5       0        |    0    0    0   |    0    0    0      |    0    0    0
t70        he150 10      0        |    0    0    0   |    0    0    0      |    0    0    0
t70        he150 20      0        |    0    0    0   |    0    0    0      |    0    0    0
pz4h       he203 1       0        |    0 0.89    1   |    0    0    0      |11.2420.31   22
pz4h       he203 2.5     0        |    0    0    0   |    0    0    0      |    511.0612.84
pz4h       he203 5       0        |    0    0 0.02   |    0    0    0      |    511.1812.61
pz4h       he203 10      0        |    0    0 0.04   |    0    0    0      |    5  5.1 6.18
pz4h       he203 20      0        |    0    0    0   |    0    0    0      |    0    0    0
pz4h       he150 1       0        |    0    0    0   |    0    0    0      |    5    5 5.52
pz4h       he150 2.5     0        |    0    0    0   |    0    0    0      |    5    5    5
pz4h       he150 5       0        |    0    0    0   |    0    0    0      |    5    5    5
pz4h       he150 10      0        |    0    0    0   |    0    0    0      |    0    0    0
pz4h       he150 20      0        |    0    0    0   |    0    0    0      |    0    0    0
pz6e       he203 1       0        |    0    0    0   |    0    0    0      | 7.27 7.93 7.98
pz6e       he203 2.5     0        |    0    0    0   |    0    0    0      |    6 6.53 7.31
pz6e       he203 5       0        |    0    0    0   |    0    0    0      |    6 6.53 7.31
pz6e       he203 10      0        |    0    0    0   |    0    0    0      |    5 6.03 6.53
pz6e       he203 20      0        |    0    0    0   |    0    0    0      |    0    0    0
pz6e       he150 1       0        |    0    0    0   |    0    0    0      |    6 6.41 7.01
pz6e       he150 2.5     0        |    0    0    0   |    0    0    0      |    6    6    6
pz6e       he150 5       0        |    0    0    0   |    0    0    0      |    4    4    4
pz6e       he150 10      0        |    0    0    0   |    0    0    0      |    0    0    0
pz6e       he150 20      0        |    0    0    0   |    0    0    0      |    0    0    0
pak40      he203 1       1        |    0    1    1   |    0    0    0      |  3.5    5    5
pak40      he203 2.5     1        |    0    1    1   |    0    0    0      |  3.4    5    5
pak40      he203 5       1        |    0    1    1   |    0    0    0      | 2.79    5    5
pak40      he203 10      1        |    0    1    1   |    0    0    0      | 1.99    5    5
pak40      he203 20      0        |    0    0    0   |    0    0    0      |    0 0.96 1.51
pak40      he150 1       1        |    0    1    1   |    0    0    0      | 3.58    5    5
pak40      he150 2.5     1        |    0    1    1   |    0    0    0      | 1.65    5    5
pak40      he150 5       1        |    0    1    1   |    0    0    0      |    1    5    5
pak40      he150 10      0        |    0    0    0   |    0    0    0      |    0 0.96 1.92
pak40      he150 20      0        |    0    0    0   |    0    0    0      |    0    0    0
lefh18     he203 1       1        |    0    1    1   |    0    0    0      |  3.6    5    5
lefh18     he203 2.5     1        |    0    1    1   |    0    0    0      | 2.83    5    5
lefh18     he203 5       1        |    0    1    1   |    0    0    0      | 2.83    5    5
lefh18     he203 10      1        |    0    1    1   |    0    0    0      | 1.69    5    5
lefh18     he203 20      0        |    0    0    0   |    0    0    0      |    0 0.51 1.43
lefh18     he150 1       1        |    0    1    1   |    0    0    0      |    3    5    5
lefh18     he150 2.5     1        |    0    1    1   |    0    0    0      | 1.54    5    5
lefh18     he150 5       0        |    0    1    1   |    0    0    0      | 1.14    5    5
lefh18     he150 10      0        |    0    0    0   |    0    0    0      |    0 0.48 1.87
lefh18     he150 20      0        |    0    0    0   |    0    0    0      |    0    0    0
```

AT mine (antitank.mine) wheel rows, N 100: wheel black share / dead share
```
blitz3_6    under a wheel  1.00 / 0     (old: dead 1.00)    belly_mid 1.00 / 0.52 (F ko roll)
sdkfz222    under a wheel  1.00 / 0                         belly_mid 0    / 0.23 [T]
sdkfz251_1  front wheel    1.00 / 0                         belly_mid 0.75 / 0.81
```
No robz_mine_part_not_black alert in any run.

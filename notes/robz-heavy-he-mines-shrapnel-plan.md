# RobZ plan: heavy HE, near misses, AT mines, long-range shrapnel, one wear pool per part, truck engines

Version: draft 1, 2026-12-10. Mod tree: E:\RobZ Realism\robz realism mod 1.31.0 (HEAD 21aba3a15).
Status: planning only. No game or tool file was changed. Nothing here was run in the game.
Old version read: 1.30.10 (extracted copy E:\arsenal-tmp\wave26\blastcmp\old_ext).
Simulator rows: E:\arsenal-tmp\wave26\blastcmp\run\grid2 (S4.md, S6.md, complaints.md) and
  E:\arsenal-tmp\wave26\apcmp (X.md, X.json). Simulator = tools/armorsim (C:\dev\as64\src).
Sources for real figures: notes/robz-heavy-he-and-mine-sources.md (finished 2026-12-10), quoted as "src s1".."s5"
  (its sections) and "src bomb table" (the owner's miss-distance table). Each "HIST:" line gives that source.
  Where the note says "nothing found", the HIST line says so and the number stays [I].
Tags: [V] read in code, [I] my estimate or design pick, [T] needs a game check.
Paths below are short: "ie/" = resource/set/interaction_entity/, "sf/" = ie/tank/safeties/.

## Summary

```
point                  now (1.31.0)                     planned                            files
---------------------  -------------------------------  ---------------------------------  ----------------------
1 149+ direct hits     Tiger front 150 out at 1/4/14;   heavy front 4/4/5, medium 1/2/2,   safetygen seed,
                       KO lottery 0.17 a hit; pool      light 1/1/1; sure part damage      sf/rungs, sf/pool,
                       caps at 9                        every hit, no lottery              tank.inc, tank_heavy,
                                                                                           new sf/safety_bighe
2 203+ near miss       28/32 cm 3 m beside Tiger: out   damage only inside bomb-table      gun files (class tag),
                       0 %, broken 100 %; cars and      distances scaled by filler         new robz_nearmiss.inc,
                       guns wreck or explode            (0.4-2.3 m, a chance in the 2.5 m  car.inc, cannon rows
                                                        core); never a wreck from a miss
3 AT mines             belly 100 % out (x35): the old   track black, wheels torn, driver   mine ammo tags,
                       break_armor rule wrecks          roll; belly KO 0.3 light to 0.01   new robz_mine.inc,
                                                        super heavy; rear belly = engine   general_scripts_defs
4 long-range shrapnel  open crew bands end at op_b5,    far rolls on open crew, tracks,    sf/safety_open.inc,
                       no class; tracks need 18.5 E     gun, sight by class and band;      new robz_frag.inc
                                                        break only
5 a wear pool for      3 hull pools pf/pr/ps; track or  one pool per part, fed by the      sf/safety_pool.inc,
  every part           gun met first feeds nothing;     first volume met, against its      safety_fire.inc,
                       20 mm HE fills ps; glacis -> ps  plate and face; small-HE floor     robz_karl.inc, safetygen
6 truck engine from    Blitz x13: engine pierced every  engine count per pierce: red at    car.inc pierce rows,
  MG fire              round, break 12 % a round,       3, black at 6 (rifle MG); all      robz_redblack.inc
                       never black, never out           cars and trucks via car.inc
```

## Shared mechanism (used by every point)

What a script can read [V]:
- Direct hit (bullet_hit, pierce): `stuff` tests the AMMO tags (eInteractionInfo.cpp:34-40, SetBullet).
- Blast (blast_hit, blast, break_armor with sender blast): `stuff` tests the GUN or launcher tags for a fired
  shell, and the ammo only when there is no weapon (mines, placed charges, grenades) (edamageblastwave.cpp:317-319,
  eBullet.cpp:436-457). This is why sf/safety_open.inc says "no shell class tag on a blast".
- `min_energy` (strictly greater) is the blast energy at the volume. There is no distance condition.
- `hit_side` without a bullet gives only front or back by position (INT-07).
- `volume`, `component`, `volume_armored`, `effector`, `explosive_amount` also exist.
- Entity tags are free strings, no fixed limit. The flag table holds 128 names, 118 used now.

New data needed by points 1, 2 and 4 (one data change, no blast value touched):
- Gun class tags on the gun and launcher files that fire 149+ (47 gun files and the launchers 380mm_rw61*,
  t4_20cm*, t4_30cm, the 28/32 cm frames). Two tags: `gc_he150` (149-170 mm) and `gc_he203` (180 mm and up,
  rockets 28/32 cm, 30 cm, sturmtiger, Karl). One line each in the `{from "pattern gun_art" ...}` block.
- Tags on a weapon file do not change blast, range or elevation. [V by reading the format; T for side effects]
- Fallback when the gun tag is missing (mod guns, bombs dropped by planes): an energy guess. E above 17.5 at a
  volume can only come from the 203+ class (fg_maximum core: 203 args 24.1, 210 28, 280 42; fg_heavy core for
  150-170 is 10.7-17) [I]. Alert `robz_he_class_by_energy` when the fallback is used.
- Direct-hit mark: in bullet_hit, ammo with shell_maximum sets tag `rz_dh` for 0.2 s (same pattern as sg_bh).
  A blast that arrives while `rz_dh` is set is the same shell's burst = a direct hit. Without it = a near miss.
- Distance band inside a known class from min_energy. Example 203 (args 24.1): core 24.1 out to 2.5 m;
  anti-apc layer 10.8 out to 7.2 m, falling to 0 at 12 m; then the 1.5 and 0.1 rings. So for gc_he203:
  E at the core value = "core" (0-2.5 m), E 1.5 up to the core value = "close" (anti-apc layer, to about
  12 m), E 0.1-1.5 = "far" (rings, to about 30 m) [I; table per calibre in the build, from .presets].
- What the script cannot tell: the exact calibre inside a class tag; distance when two layers overlap; whether
  a bomb or a mod gun without the tag is 150 or 203 (energy guess only); the side of a blast (only front or
  back by position); which wheel or track link is nearest beyond the volume that took the energy.

---

## Point 1. Hits of 149 mm and up, direct: more damage, more consistent

Owner: "very large hits 149+ with direct hits should be more consistent and cause more damage."

### (a) Now
- Tiger E front, 150 mm HE direct: out at 1 / 4 / 14 hits (fast / middle / slow of the spread), hit 1 KO 0.188
  (S4.md; rows/new/S4_pz6e_he150_front.json). Tiger turret and side 150: never out (S4.md).
- Pz IV H front 150: 4 / 4 / 5 (OLD 1 / 2 / 2). Pz IV H side 150: 2 / 2 / 2.
- Cause 1, a lottery: ie/tank/tank_heavy.inc:1415-1440 (pierce) and :1832-1860 (bullet_hit) for
  staff(shell_maximum): inter_spall 0.75, kill rows 0.3 each, engine_burn 0.66, turret_brake 0.462, crew_shock 11.
  With the internal_damage row of ie/tank.inc (about :1400-1420, :1508, :1594; `rand (* inter_spall 0.3)` ->
  destroyed, mp_destroy) the hull KO is about 0.17 a hit. A geometric spread gives 1 / 4 / 14.
- Cause 2, the pool cannot finish: sf/safety_rungs.inc sg_hit_front :74-120 puts shell_maximum on a 100 mm face
  in band l1, and sg_hit_rear :170-216 on 80-90 mm in l2. Caps are 8 / 9 / 10 by band (sf/safety_pool.inc
  :124-213), so ps climbs 1 a hit and stops at 9 (row JSON above). The pool never ends the tank.
- The spall front branch is inter_spall x 0.7 (tank.inc :1300-1420); side branch x 1.0 (:1531).

### (b) 1.30.10
- blast_safety.inc by volume (body / turret / engine) and hit_side, energy bands 24 / 14 / 8.5 / 7.5 / 5 / 4.
  E > 24 (= 203 direct) knocked out armoured cars, light and medium tanks at once; E > 14 (= 155) knocked out
  light tanks. Heavies gained damage_counter_blast_addN. Tiger front 150: 2 / 2 / 3 (S4.md).

### (c) Mechanism
1. Classes in tools/safetygen seed (robz.seed.inc), regenerated into sf/safety_rungs.inc:
   - `size_maximum` (ammo) tested before shell_maximum: 203-210 mm shells, 17-25 kg filler (table in
     point 2 (d)) [I]. HIST: src has no filler table; figures are common handbook values, check before build.
   - new ammo tag `shell_super` for 280 mm and up, sturmtiger, Karl, 28/32 cm rockets, bombs; 30-280 kg [I]
     (point 2 (d)).
   - shell_maximum stays for 149-170 mm (5.9 kg).
2. Pool rule for these classes on a direct hit (sf/safety_pool.inc robz_pool_direct, :786-823):
   - cap lifted to 10 for shell_maximum and up (new define `robz_up_big`).
   - minimum band: shell_maximum = h plus share 10/20 (2.5 steps); size_maximum = d (sure 10 on a face it beats,
     else 4 steps); shell_super = d.
3. Remove the lottery: for sp_c_maximum the internal_damage KO row of tank.inc is replaced by the pool. Keep
   the KO for a real perforation (pierce event with a penetrating round) unchanged.
4. Sure, non-lethal part damage per hit (new sf/safety_bighe.inc, called from the direct branch):
   - crew shock to all, one crew wound roll per hit by class (not a kill lottery);
   - the part of the first volume met: gun, sight tag, turret drive, track on the hit side, engine on a rear
     hit, transmission on a front hull hit; break sure, destroy by chance (table in (d));
   - fittings sure (robz_mod_fittings, sf/safety_modules.inc).
5. The direct mark `rz_dh` (shared section) keeps the burst of the same shell from adding a second, near-miss
   effect.
- Cannot tell: calibre inside shell_maximum (149 vs 170); which point on the face was hit beyond the volume.

### (d) Numbers [I]
```
target                        hits to out (fast / mid / slow)   was (1.31.0)   1.30.10
----------------------------  --------------------------------  -------------  -----------
heavy front, 150 class        4 / 4 / 5                         1 / 4 / 14     2 / 2 / 3
heavy side or rear, 150       2 / 2 / 3                         never          [not run]
super heavy (Maus) front 150  5 / 6 / 7                         [not run]      [not run]
medium any face, 150          1 / 2 / 2                         4 / 4 / 5      1 / 2 / 2
light any face, 150           1 / 1 / 1                         [not run]      1 / 1 / 1
heavy front, 203+             1 / 2 / 2                         [not run]      1 / 1 / 1
all others, 203+              1 / 1 / 1                         [not run]      1 / 1 / 1
```
- Spread target: slow minus fast at most 1 hit for 150 on heavy; never "never".
- Per hit, 150 class: gun or track break 0.6, destroy 0.2; crew wound 0.25 per seat near the face; engine break
  sure on a rear hit. 203+: break sure, destroy 0.5.
- HIST (src s2): 152 mm HE (ML-20S) on a Panther turret at 1200 m made a 35 x 37 cm breach and breached the
  far side; 122 and 152 mm HE on the Tiger II front did not penetrate but burst the welds, started a fire,
  and the shock "would have certainly destroyed the transmission"; one 100 mm HE hit on Tiger II running gear
  broke three links ("would have been knocked out"); HE of 6 pdr and up below the Panther mantlet blows in the
  driver roof and may jam traverse. So: a 149+ direct hit on a heavy front should not pierce, but should break
  transmission, track or fittings almost every time - this backs "sure part damage" over a KO lottery.
- HIST gap (src s2 "nothing found"): no 149-155 mm or 203 mm+ direct-hit trial against any tank; the hits-to-out
  targets stay [I]. Artillery caused 6-15 % (mean 12.8 %) of AFV losses (src s2): heavy HE kills are rare in
  battle mostly because hits are rare, not because a hit is weak.

### (e) Alerts
- `robz_bighe_class_unknown` (shell_maximum set but no rung row)
- `robz_bighe_part_unknown` (first volume not in the part table)
- `robz_bighe_double` (bullet_hit and blast both applied for one shell: rz_dh not seen)

### (f) Tests
- Simulator: S4 rows for pz6e, pz4h, t70, Maus (new), with 150 / 152 / 203 / 280 front, side, rear, turret.
  Pass: the table in (d) within 1 hit at fast and slow; no row "never"; per-hit part break rate within 0.1
  of (d).
- Game: Tiger and Pz IV H in front of a 150 mm sFH18 and a 203 mm B-4 at 300 m, 10 runs each, count hits to out
  and parts red / black. Read game.log for the alerts.

### (g) Risks
- Heavies may die faster than the owner wants on side hits; the target table is the place to tune.
- Removing the lottery also changes 149+ hits on medium tanks (they become sure kills at 1-2 hits).
- safetygen regenerates sf/safety_rungs.inc: any hand edit there is lost.

---

## Point 2. Near misses of 203 mm and up: heavy damage, no explosion, no instant wreck

Owner: "Near misses of super large (203+) should cause extensive damage to vehicles of all types, but not cause
them to explode or get wrecked immeidatly. Be realistic"

### (a) Now
- x39 (X.md): 28/32 cm at 3 m beside a Tiger: out 0 %, broken 100 %, destroyed 34 %, crew 99 %, pf 2, ps 2.
- S6.md: 150 / 152 bursts beside and behind: out 0 %, except 152 at 0.5 m behind a Pz IV H (72 %, engine
  destroyed) and 152 at 0.5 m beside a T-70 (100 %).
- Cars and trucks: ie/car.inc:191-197 blast_hit, min_energy 2 -> blast_body; :265-290 blast_body =
  robz_nx_check -> explosion, or a quiet wreck by destroy_energy_overload. A 203 near miss inside about 11 m
  puts E > 2 on the body, so it wrecks or explodes at once [I from the layer table].
- Tanks: break_armor old rule (ie/tank/general_scripts_defines.inc :1650-1700): blast on body = crew 0.5 a
  seat plus mp_destroy unless sg_gb; the floor rule (:1624-1640) covers floor hits only.
- Guns (cannon.ext): blast on body follows the same old wreck rows [I, rows to confirm in the build].

### (b) 1.30.10
- Same bands as point 1: E > 24 knocked out light, medium and armoured cars. A 203 near miss inside 2.5 m
  (core) did that; further out it added damage counters only.

### (c) Mechanism (new ie/robz_nearmiss.inc, one entry define per vehicle family)
- Event: blast_hit (first hit of the entity) and blast (each part).
- Near miss = class gc_he203 (or energy fallback) AND no `rz_dh` tag.
- Real distances are short (src bomb table, scaled in (d)): for every 203-290 mm shell and rocket the scaled
  truck, light-armour and tank distances (0.4-2.3 m) lie inside the core of fg_maximum (0-2.5 m), where the
  game gives one flat energy (24.1 for 203). Only the 380 mm Sturmtiger rocket and the 600 mm Karl reach past
  the core. So distance inside the core cannot be read from min_energy at all.
- Rule: inside the core (band "core", E at the core value), roll each effect with the chance that a burst
  spread evenly over the core area falls inside the scaled distance: p = (d_scaled / r_core)^2, capped at 1
  [I]. Outside the core (anti-apc layer, band "close", E 1.5 up to the core value) only light effects;
  the 1.5 and 0.1 rings ("far") go to point 4.
- Effects per band (numbers in (d)):
  - core, tank M-kill roll: track broken (black if torn, robz_torn), 1-2 road wheels torn on the near side
    (robz_tear.inc), suspension tag mod_susp_gone; the vehicle is crippled, not out;
  - core, tank K-kill roll: becomes "extensive damage", not a kill: engine or transmission destroyed, gun
    broken, crew wound roll 0.3 a seat, body pool +4 (point 5);
  - core, light-armour K roll (half-tracks, armoured cars, open SPGs): engine destroyed, wheels / tracks
    broken, crew wound 0.5 a seat, body pool +4;
  - core, truck roll (soft vehicles, towed guns): engine destroyed, cab and bed broken, tyres torn, crew wound
    0.6, gun and shield broken; no explosion, no fire by rule;
  - core, every vehicle: crew shock sure;
  - close: crew shock; soft vehicles tyre and radiator (engine break) roll 0.2; armour: fittings only;
    open crews by point 4 tables.
- Caps (the owner rule): while a near miss is being applied, tag `rz_nm` for 0.2 s:
  - car.inc blast_body skips robz_nx_check (no explosion) and destroy_energy_overload (no wreck) when rz_nm;
  - tank old rule skips mp_destroy when rz_nm (same place as the sg_gb test);
  - cannon rows: no wreck; gun, wheels, shield break.
  - A vehicle can still be lost later by fire, by a second hit, or by a full body pool (point 5).
- Cannot tell: the distance inside the core (hence the area roll); the side of the burst beyond front / back
  by position; the exact calibre inside gc_he203 (a per-gun filler tag would fix it: `gf_17`, `gf_25` ... one
  more tag per gun file) [I]; bombs without the gun tag (energy fallback only) [I, check the plane weapon file].

### (d) Numbers [I]
Scaling (src bomb table, owner-supplied): d = d_Mk82 x (W / 87 kg)^(1/3), anchored on the Mk 82 (87 kg, the
nearest weight). Mk 82 distances: truck (ZIL-157) 2.8 m, APC K-kill 1.1 m, T-54 M-kill 1.3 m, T-54 K-kill
0.7 m. All scaling [I]. Fitting Mk 82 to Mk 84 gives an exponent of 0.55-0.63, not 1/3, so the cube root used
here gives LONGER (more generous) distances for shells lighter than 87 kg; the fit would shorten them by about
a quarter. Filler weights are handbook values [I]; src has no filler table.
```
shell / rocket (mod ammo)       filler   factor  truck   lt armour  tank M   tank K  | core chance (r 2.5 m)
                                 kg TNT  (x2 in)  m       K m        m        m       | truck  lt K  tk M  tk K
------------------------------  -------  ------  ------  ---------  -------  ------  | -----  ----  ----  ----
183 mm BL 7.2 in (bullet183)         10    0.49    2.72    1.07       1.26     0.68    |     1  0.18  0.26  0.07
203 mm US M106 (203.us)            16.6    0.58    3.22    1.27       1.50     0.81    |     1  0.26  0.36  0.10
203 mm B-4 F-625 (203)               25    0.66    3.70    1.45       1.72     0.92    |     1  0.34  0.47  0.14
210 mm Mrs 18 (210, 210_ita)       17.4    0.58    3.27    1.29       1.52     0.82    |     1  0.26  0.37  0.11
280 mm K5 (280.f674, f674k)          30    0.70    3.93    1.54       1.82     0.98    |     1  0.38  0.53  0.15
290 mm Petard (290)                  12    0.52    2.89    1.14       1.34     0.72    |     1  0.21  0.29  0.08
20 cm rocket (20cm_rocket)           10    0.49    2.72    1.07       1.26     0.68    |     1  0.18  0.26  0.07
28 cm Wurfkoerper (nebel.fg)         50    0.83    4.66    1.83       2.16     1.16    |     1  0.54  0.75  0.22
30 cm Wurfkoerper (30cm_rocket)    44.6    0.80    4.48    1.76       2.08     1.12    |     1  0.50  0.69  0.20
380 mm Sturmtiger (sturmtiger)      125    1.13    6.32    2.48       2.93     1.58    |     1  0.99     1  0.40
600 mm Karl (bullet600)             280    1.48    8.27    3.25       3.84     2.07    |     1     1     1  0.68
```
- Owner 2026-12-10: "Double the chart numbers for the remote HE kills". Every distance above is the scaled
  bomb-table distance times 2, so each core chance is 4 times the sourced one (capped at 1).
- Where a distance passes the 2.5 m core, the same roll runs in the close band out to that distance [I]:
  trucks for nearly every shell (2.7-8.3 m), light armour and tank M for the 380 and 600.
- The 290 Petard has its own layers (24.9 at 2-5 m): its "core" for this rule is 0-2 m [I].
- What this means in play: a 203 B-4 near miss inside 2.5 m cripples a tank about 1 time in 2, takes out a
  light armoured vehicle about 1 time in 3 and always damages a truck; trucks are damaged out to 3.7 m.
  Still no explosion and no instant wreck from a miss.
- HIST (src s1, s3): no WW2 distance table for 203 mm, 21 cm, 240 mm or 28/32 cm against any vehicle; the bomb
  table is post-war (T-54, ZIL-157) and the only miss-distance data held. No figures for overturning, optics,
  tyres or crew concussion versus distance. Heavy bomber patterns did "so small" damage to equipment (src s3).

### (e) Alerts
- `robz_nm_class_by_energy` (fallback used), `robz_nm_family_unknown` (no family entry for this vehicle),
  `robz_nm_wreck_blocked` (a wreck or explosion row was skipped: report line for testing, silent later),
  `robz_nm_band_gap` (energy did not fall in any band)

### (f) Tests
- Simulator: x39 grid with 203 / 210 / 280 / 28-32 / 380 at 0.5, 1, 2, 3, 6, 10, 20 m beside, behind and in
  front of Tiger, Pz IV H, T-70, SdKfz 251, Blitz, a 75 mm gun; 1000 runs a row. Pass: out 0 % from the near
  miss alone for every row; inside the core the track, engine and soft-vehicle rates match the core chances
  of (d) within 0.03; outside the core no part destroyed (except 380 and 600 soft vehicles to 3.2 / 4.1 m).
- Game: a 203 B-4 firing at a parked column (truck, halftrack, Pz IV, Tiger, gun) from 2 km; no explosion, no
  instant wreck from a miss; read game.log for robz_nm_wreck_blocked.

### (g) Risks
- Distances are twice the sourced ones by owner order; the table above keeps the sourced base for reference.
- The area roll assumes bursts spread evenly over the core; real shells land along the line of fire [I].
- Fires may still start from fuel rows elsewhere; owner rule says fuel never fires, so check no path is left.
- Gun tags must reach every 203+ gun of every sub-mod (alert covers the gap).

---

## Point 3. AT mines: destroy or cripple tanks, by real tests

Owner: "AT mines should still destroy tanks or at least cripple tanks based on actual historic 1st hand tests"

### (a) Now
- x35 (X.md): AT mine under the hull: NEW 100 % out (OLD 0 %).
- Mine data: ie/explosive.inc mine_antitank detonates on contact after 0.1 s; `antitank.mine` energy 40 over
  0.5-0.51 m plus 1 E at 3-6 m. The blast has no weapon, so `stuff` reads the mine ammo ("mine") [V].
- The floor rule (general_scripts_defines.inc :1624-1640) exempts stuff mine, lunge_mine, grenade, dynamite,
  dynamite_ladung; so the old break_armor rule runs: blast on body = crew 0.5 a seat plus mp_destroy (:1650-1700).
  Any mine under any tank = wreck.
- Wheels: robz_tear.inc tears a wheel at E > 2.5, flats at 1.5-2.5. Tracks: threshold 18.5, a mine gives 40, so
  the track breaks [V by numbers].

### (b) 1.30.10
- Out 0 % (x35): the mine broke the track and wheels only; the hull was never lost to a mine.

### (c) Mechanism (new ie/robz_mine.inc)
- Event: break_armor and blast with stuff mine (ammo seen, no weapon).
- Where: volume of the first hit. Track or wheel volume = "track strike" (most real mine hits: the track runs
  over the fuse). Body (floor) = "belly strike" (tilt-rod or a wheel off the track line).
- Track strike: track destroyed (black, torn), 1-2 road wheels torn (robz_tear), driver and bow gunner wound
  roll, suspension tag mod_susp_gone; tank immobile, not out.
- Belly strike by class: KO roll (mp_destroy) light 0.3, medium 0.1, heavy 0.03, super heavy 0.01 [I]; else
  crew wounds under the floor seats, transmission break, body pool +3 (point 5). A belly strike under the
  engine (rear half, hit_side back by position) destroys the engine (black) and does not knock out.
- Mine class: Teller 35 / 42 / 43 (about 5.5 kg TNT), Riegel 43 (8 kg), TM-41 (4 kg) = `mine_heavy`;
  US M1 (2.7 kg), Hawkins (0.7 kg) = `mine_light`. The script sees only stuff tags on the mine ammo; add one
  tag per mine ammo file [I].
- mine_light on a heavy or super-heavy track: track break 0.5 only (src s1: the US M1 had trouble breaking
  Tiger tracks).
- No fire row is added: real mine casualties burned 21 % against 65 % for gunfire (src s1), but the owner rule
  says fuel never starts a fire; fires stay with the existing engine and ammunition rules.
- Remove "mine" from the floor-rule exempt list only after robz_mine.inc owns all mine rows.
- Cannot tell: which link of the track; whether the fuse was under the track centre or edge (src s1: an edge
  burst may not break the track); whether a second mine was stacked (energy above 40 gives a hint).

### (d) Numbers [I]
```
strike         light tank           medium tank          heavy tank           super heavy
-------------  -------------------  -------------------  -------------------  -------------------
track (heavy)  track black, 1-2     track black, 1-2     track black, 1       track black, 1
               wheels torn, out 0   wheels torn, out 0   wheel torn, out 0    wheel torn, out 0
track (light)  track black          track black          track break 0.5      track break 0.5
belly front    out 0.3              out 0.1              out 0.03             out 0.01
belly rear     engine black, out 0  engine black         engine black         engine black
crew (any)     driver wound 0.4     driver wound 0.3     driver wound 0.2     driver wound 0.2
               (1 in 4 wounds kill) (same)               (same)               (same)
```
- HIST (src s1):
  - British 1945 Panther trial: 4-15 lb charges break the track when set off under its centre; "detonations
    under any part of the track are unlikely to affect the floor plates" -> track strikes never knock out.
  - Kursk 5 July 1943: 131-154 German tanks hit mines, "only one or two" clearly destroyed, most repaired in
    days with no crew loss; Pz Rgt 39: 4 total losses against 54 mechanical and many minor failures, mostly
    mines -> belly KO chances kept low.
  - Teller 35 mostly blows a track off and damages the suspension; the Riegel 43 under the thin rear belly
    could blow into the engine bay -> belly rear = engine black.
  - Crew: 0.4 casualties per mine casualty (British NW Europe survey), about 1 killed to 3 wounded.
  - Mines were 19-22 % of tank losses in NW Europe: as a share of losses, not of mines that hit.
- HIST gap (src s1): no figure for "share of mined tanks written off" by class; no Soviet mine trial; no data
  on armoured cars, half-tracks or trucks on mines (the note's common-sense line: a 5 kg mine destroys a wheel
  station and usually hurts the men above it -> wheeled vehicles: wheel torn, crew above wound 0.6 [I]).

### (e) Alerts
- `robz_mine_volume_unknown`, `robz_mine_class_unknown` (mine ammo without mine_heavy / mine_light),
  `robz_mine_ko` (report line in tests).

### (f) Tests
- Simulator: x35 variants: AT mine under track left, track right, belly front, belly rear; light, medium,
  heavy, Maus. Pass: track strike out within 0.05 of (d); belly within 0.1; track always black after a strike.
- Game: drive each class over a laid Teller mine 10 times; count out, immobile, crew wounds.

### (g) Risks
- Belly geometry: a tank centred on the mine may report the track volume first; then belly strikes are rare.
- Mod mines without the new tag fall back to mine_heavy; alert shows them.

---

## Point 4. Long-range shrapnel: chance on open crews, tracks and gun

Owner: "Rng chance of damage into opens from long range shrapnel and rng chance of shrapnel damaging tracks
and gun from longer ranges" (opens = open-topped vehicles and open crew positions).

### (a) Now
- sf/safety_open.inc (263 lines): E4 open top (op_top), E2 door, E3 evac, E1 commander turned out; bands op_b1 8,
  b2 5, b3 3.4, b4 1.4, b5 0.02; chains robz_open_e4 / e2 / e1 and robz_open_wound; one roll per burst (delay
  0.05). Its header: "Not built: mortar x2, case-mass factor (no shell class tag on a blast), far tail band (W8)".
- Tracks: break only by summed 5E / durability at threshold 18.5 (build-a). A 150 ring at 1.5 or 0.1 E never
  breaks a track. x15, x40: 20 mm HE fills ps in 5-6 hits (fault for point 5).
- Gun: no blast row on the gun volume beyond the engine break of working parts.

### (b) 1.30.10
- No open-crew band; tracks broke at 1 m from 105 and 150 (complaints.md rows "track, 105 mm 1 m beside").

### (c) Mechanism (sf/safety_open.inc extended, new ie/robz_frag.inc for parts)
- Class from the gun tag (shared section): small (no tag, below 105), `gc_he105` [new, 105-128] [I],
  gc_he150, gc_he203. Fragment mass and reach grow with class.
- Far band: op_b6 for E 0.1-0.02 and the far ring layers; one roll per burst per open position:
  wound chance by class and band (table (d)).
- Parts: for blast with min_energy in the ring bands on volume track*, gun, mantlet: a roll per burst;
  hit = break (red), never destroy. Track keeps the "direct hit" rule for full breaks; this is only the
  fragment chance the owner asked for.
- Cannot tell: the line of sight between burst and crew (a hull side may shield); fragment count; whether the
  crew is crouched. The roll is a stand-in.

### (d) Numbers [I]
```
class      band         open crew wound / seat   track break   gun / sight break
---------  -----------  ----------------------   -----------   -----------------
small      ring 0.1+    0.03                     0             0
he105      ring 0.1+    0.06                     0.01          0.01
he150      ring 1.5     0.15                     0.03          0.03
he150      ring 0.1     0.06                     0.01          0.01
he203      ring 1.5     0.25                     0.05          0.05
he203      ring 0.1     0.10                     0.02          0.02
```
- HIST (src s4): 105 mm M1 fragments perforate 8 mm steel at 10 m (at least 6 per square metre); a fragment
  just perforates plate about 0.11 calibre thick at about 5 calibres from the burst (105: 12 mm at 0.5 m;
  150: 16 mm at 0.75 m); Soviet figure: 25 mm steel against close 152 mm fragments. So past 10-20 m a
  fragment can still hurt men and soft fittings but seldom breaks a track link or a barrel: track and gun
  chances stay small and break only.
- HIST gap (src s4): no WW2 radius table for men in the open or in open-topped vehicles; no data on fragment
  damage to barrels, tracks or fittings. All numbers in the table stay [I].

### (e) Alerts
- `robz_frag_class_unknown`, `robz_frag_part_unknown`, `robz_open_far_band_gap`

### (f) Tests
- Simulator: 150 and 203 bursts at 10, 20, 40 m from a Marder, Wespe, 251 and Tiger; 1000 runs each. Pass:
  wound and break rates within 0.02 of (d); no part destroyed by this path.
- Game: a 150 battery firing at a Marder group at 25-40 m spread; read game.log for robz_frag rows.

### (g) Risks
- Many rolls per salvo can cost frame time; one roll per burst per entity, not per part.
- Shielded guns (cannon.ext) may need a shield factor later.

---

## Point 5. A wear pool for every part

Coordinator: "Every component should have its own wear pool". With the owner point "HE should wear by first
volume side hit similar to before but refined".

### (a) Now
- Three hull pools: front pf_, rear pr_, side ps_ (sf/safety_pool.inc, 951 lines). Steps 1..10, shares
  pfq_/prq_/psq_ in twentieths, last step 9 -> 10 rolls 0.5 with a hold (:276). The side pool is measured on
  the REAR rung (robz_pool_direct :786-823).
- robz_pool_part (:702-778): a track, gun, wheel or inner volume feeds no pool. A shell that meets the track or
  the gun first wears nothing.
- blast_hit feed (:827-859): ring guard min_energy 3.6; sg_sv -> side; else front or back by position. A glacis
  burst often lands as "side" (sg_sv rows) [V by row; T in game].
- 20 mm HE fills ps in 5-6 hits (x15, x40): sgr_16 / sgr_20 put size_minimum in band h (2 steps)
  (sf/safety_rungs.inc :170-216).
- Readers of the pools: sf/safety_fire.inc :283-289 (fe8) and :393-398 (fe6); robz_karl.inc :209-227 (pf/pr
  -> rk_s2/4/6); floor rule (:870-926 of safety_pool.inc); robz_pool_ko (:931-951).

### (b) 1.30.10
- One count per face (blasted_body_front and so on), by volume body / turret / engine and hit_side; the first
  volume decided the count. No class floor, no per-part pool.

### (c) Mechanism
Tag scheme (tags, not flags; the flag table is at 118 of 128):
- Pool tag `wp_<part>_<step>` (step 1..10), share tag `wq_<part>_<n>` (n 1..19), hold `wh_<part>`.
  At most 3 live tags per part at a time (one step, one share, maybe the hold).
- Parts by family [V from the .ext files]:
  - tank: body, turret, engine, transmission, trackleft, trackright, gun (incl. gun_breech, mantlet),
    turret_drive -> 8 pools, at most 24 live tags.
  - car / truck: body, engine, cabin, bodyback, fuel, wheel (one pool for all wheels) -> 6 pools, 18 tags.
  - armoured car: body, engine, turret, wheel -> 4 pools, 12 tags.
  - cannon: body, gun, turret (shield and cradle) -> 3 pools, 9 tags.
  - internal_components, vertical_drive: fed from the body pool, no own pool.
- Feed: robz_pool_part picks the part of the FIRST volume met (volume -> component table), the face from
  hit_side for direct hits and from the volume's own plate for bursts, the band from the rung of THAT plate
  (thickness tag per volume or rung per part class in safetygen). So a glacis hit uses the glacis plate and
  feeds body-front, a track hit feeds the track pool, a gun hit feeds the gun pool.
- Face kept inside the body and turret pools as a weight, not a separate pool: a body front hit adds its
  steps at the front rung; side and rear rungs are lower plates, so they climb faster. This keeps the
  pf/pr/ps meaning without three pools [I].
- Class floor: size_minimum and size_small cannot take the body or turret pool past 6 (fittings and crew
  wear only) unless the plate is under 15 mm [I]; this ends the 20 mm HE fault (x15, x40).
- What a full pool does:
```
part           full (10)                         second fill or red-to-black       vehicle out?
-------------  --------------------------------  --------------------------------  ------------------
body           structure gone: body destroyed    -                                 yes (robz_pool_ko)
turret         turret destroyed, crew roll       -                                 yes
engine         engine break (red)                destroy (black), robz_rb engine   no (immobile)
transmission   break (red)                       destroy (black)                   no (immobile)
track L / R    track break (red)                 destroy (black); torn = black     no
gun            gun break (red)                   destroy (black)                   no (unarmed)
turret_drive   break (red)                       destroy (black)                   no
cabin (soft)   cabin destroyed, crew roll        -                                 yes if no driver
bodyback       destroyed, cargo and riders roll  -                                 no
wheel          one wheel torn (black)            next wheel                        no unless all gone
```
- Red-to-black (robz_redblack.inc) stays the second path; torn parts end black (robz_torn).
- Migration:
  - pf_/pr_/ps_ readers move to `wp_body_*` (fire: safety_fire.inc :283-289, :393-398 read wp_body_6..9;
    Karl: robz_karl.inc :209-227 read wp_body_2..10 and wp_turret_*).
  - floor rule wears wp_body by band h (as now) and rolls crew 0.25.
  - robz_pool_ko reads wp_body_10 and wp_turret_10.
  - One release with both: the old pf/pr/ps tags are no longer written; a save from 1.31.0 carries old tags
    on live tanks; a one-time map from the old step to wp_body on the first hit [I].
- Near bursts and fragments: points 2 and 4 add steps to the part pools of the volumes the blast reaches
  (blast event per part), capped by band; far rings feed nothing.
- Cannot tell: the spot on a volume (a hit on the glacis edge is the glacis); the order of volumes in one
  blast (each part is hit once per explosion, so each pool gets one feed); plate thickness of a volume without
  a thickness tag (fallback to the part class rung, alert).

### (d) Numbers [I]
- Steps per hit by band as now (d 10, h 2, l2 / l1 1 + share, f1-f3 shares) against the plate of the part.
- Mixed shell sizes add up in the same pool (owner asked 2026-12-10): every hit of any size adds its steps
  or twentieths to the pool of the part it meets, so two 105 hits then one 150 count together. The cap of a
  small shell only stops that shell from lifting the pool past its cap; wear already there stays, and larger
  shells carry on from it. Near-miss and fragment feeds (points 2 and 4) go into the same pools.
- Track pool: 18.5 E threshold kept for a sure break by blast; pool adds the wear path, full at 3 class he150
  near hits or 1 direct [I]. HIST (src s2): one 100 mm HE hit on Tiger II running gear broke three links and
  cracked two ("would have been knocked out") -> one 105+ HE direct hit on a track fills the track pool.

### (e) Alerts
- `robz_wp_part_unknown` (volume without a part), `robz_wp_plate_unknown` (no thickness tag, class rung used),
  `robz_wp_old_tags` (pf/pr/ps found on a live vehicle), keep robz_pool_volume_unknown and the floor alerts.

### (f) Tests
- Simulator: x15, x40 (20 mm HE: body pool stops at 6); S4 rows (track and gun met first now wear their own
  pools); a glacis row (feeds body front, not side). Pass: as stated; no part pool skips red before black.
- Game: 20 mm HE on a Pz IV H 30 hits: no out; 75 HE on the gun of a T-34 until the gun turns red then black.

### (g) Risks
- Biggest change in the list: every reader of pf/pr/ps must move in the same build.
- Many tags per vehicle: no limit seen [V], but save size grows a little.
- A part table per family must list every volume name used by ported models (Godny hitboxes).

---

## Point 6. Truck engines from close MG fire that pierces (Blitz case x13, all trucks)

Owner: "Blitz should definetly take engine damage from direct close range mg fire that can pen".

### (a) Now, and a correction
- x13 NEW (X.md, X.json): each round goes cabin1 2 mm PEN, engine 1.5 mm PEN (two faces), cabin, bodyback, spent at
  bodyback. The events include "pierce engine". So the engine IS reached on every round.
- The compare note (robz-ap-and-odd-cases-compare.md, fault 3) says the engine is not reached. That is wrong;
  the real causes are:
  - ie/car.inc:40-122 bullet pierce rows only break the engine: sac_pis 0.03, rb 0.1, rap 0.15, rinc 0.1 plus
    fire 0.1, hmg 0.3 plus 0.05, hinc 0.3 plus 0.2; ptr 0.5. About 12 % a round in x13 (0.12, 0.24, 0.34);
  - no destroy row, and robz_redblack does not cover car pierce rows, so the engine never turns black;
  - no fire without an incendiary round (owner rule; fuel never fires).
- x13 OLD: first volume engine 10 mm; out 57 % by fire (old car rule: rand 0.3 engine break plus _burn).
- Layout: entity/-vehicle/car/blitz3_6/blitz3_6.def has the Godny hitbox volumes cabin1 (2 mm) and bodyback
  plus model volumes body, bodyback, cabin, cabin1, inbody, engine, fuel, glass, inventory, wheels.

### (b) 1.30.10
- Rand 0.3 engine break plus burn on a pierce of the engine: out by fire 57 % (x13 OLD).

### (c) Mechanism (ie/car.inc pierce rows, all cars and trucks)
- New engine count `ec_N` (tags) per pierce of the engine volume, weight by robz_sa_class: pistol 0, rifle 1,
  AP rifle 1, HMG 2, incendiary as its base plus the fire row, AT rifle 4, shells sure destroy.
- Break (red) when count reaches 3, destroyed (black) at 6 [I]; random break row kept for early luck.
- robz_rb on a red engine (0.5) added to the car pierce rows.
- No fire row added (owner rule: fuel never fires; incendiary rows unchanged).
- Same layout check: grep the defs for `Volume "cabin1"` (Godny ports) and list every truck with the same
  cabin1 + engine order; all use car.inc, so one change covers them.
- Cannot tell: the spot on the engine block (radiator vs block); rounds that hit the engine after a long
  path keep only "pierce", not the left energy.

### (d) Numbers [I]
- Rifle-calibre MG at 100 m into the Blitz front: engine red after about 3 rounds that reach it, black
  after about 6. HMG: red at 2, black at 3.
- HIST (src s5): rifle ball goes through sheet-metal bodies; the engine block mostly stops small arms, but the
  radiator is easily holed (modern tests); 7.92 mm ball perforates about 5 mm steel at 100 yd, AP about 12 mm.
  So the count is mostly radiator and ancillaries: red (overheating, no full power) comes early, black
  (engine dead) needs more hits. HIST gap: no WW2 trial of rifle-calibre MG fire against trucks; counts [I].

### (e) Alerts
- `robz_car_engine_count` (count tag found above 10: missing reset), `robz_car_class_unknown` (pierce with no
  robz_sa_class row)

### (f) Tests
- Simulator: x13 at 50, 100, 300 m, rifle MG, HMG, AP rifle. Pass: red at 3 / black at 6 (rifle), within 1.
- Game: MG 42 at 100 m into a parked Blitz front; count rounds to red and black engine; no fire.

### (g) Risks
- Trucks become much weaker to MG fire; all trucks share it (owner asked for all).
- A count that never resets after repair: the repair hook must clear ec_ tags (alert covers it).

---

## Build order

```
step  work                                              files (owner of the step)                parallel?
----  ------------------------------------------------  ---------------------------------------  ---------
1     gun class tags gc_he105 / gc_he150 / gc_he203      gun and launcher .def files               A
1     ammo tags shell_super, mine_heavy / mine_light     shell and mine ammo files                 A (other files)
1     truck engine count (point 6)                       ie/car.inc, ie/robz_redblack.inc          B
2     safetygen classes and part rungs, regenerate       tools/safetygen seed, sf/safety_rungs.inc C (after 1)
3     per-part pools (point 5), migrate readers          sf/safety_pool.inc, safety_fire.inc,      D (after 2)
                                                         robz_karl.inc
4     149+ direct (point 1)                              sf/safety_bighe.inc, tank.inc,            E (after 3)
                                                         tank_heavy.inc
4     AT mines (point 3)                                 ie/robz_mine.inc, general_scripts_defines F (after 3, own file)
4     long-range fragments (point 4)                     sf/safety_open.inc, ie/robz_frag.inc      G (after 1)
5     203+ near miss with caps (point 2)                 ie/robz_nearmiss.inc, car.inc caps,       H (after 3, after B
                                                         general_scripts_defines caps                for car.inc)
6     simulator rows for all points                      tools/armorsim (REPORT rows)              any time after each
7     game checks                                        -                                         last
```
- Same letter = one worker. A, B can start now. E, F, G can run together. F and H both touch
  general_scripts_defines.inc: run them one after the other or split the edit into two marked blocks.

## Owner decisions (one question per matter, my recommendation first)

1. Point 1 targets: heavy front 150 out at 4 / 4 / 5, side 2 / 2 / 3, medium 1 / 2 / 2? Recommended: yes.
2. Point 1: drop the per-hit KO lottery for 149+ and keep a KO only for real perforation? Recommended: yes.
3. Point 2: DECIDED by the owner 2026-12-10: double the scaled bomb-table distances ("Double the chart
   numbers for the remote HE kills"). No wreck or explosion from a miss.
4. Point 3: track strikes immobilise and never knock out; belly strikes knock out by class (light 0.3, medium
   0.1, heavy 0.03, super heavy 0.01), rear belly kills the engine only? Recommended: yes (src: Kursk, 1945
   Panther trial).
5. Point 4: fragment hits on tracks and gun break only (red), never destroy? Recommended: yes.
6. Point 5: one pool per part with the face kept as a weight inside the body and turret pools (not three body
   pools)? Recommended: yes.
7. Point 6: truck engine red at 3 rifle rounds that reach it, black at 6, no fire? Recommended: yes.

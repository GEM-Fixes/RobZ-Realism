# RobZ: AP hits and outside-the-box cases, 1.30.10 against 1.31.0 (simulator only)

| Field          | Value                                                                                        |
|----------------|----------------------------------------------------------------------------------------------|
| Date           | 2026-12-10                                                                                   |
| Runs (EST)     | A1/A3/A4/A5 19:22; X + A1 hull rows 19:41; A2 + A3 ring rerun 19:53 (see A2 below)           |
| Owner order    | 2026-12-10 "do ap hits also think outside the box cases for both"                            |
| Status         | CODE ONLY, not run in the game                                                               |
| OLD            | packed 1.30.10 in the game mods folder                                                       |
| NEW            | loose tree E:\RobZ Realism\robz realism mod 1.31.0, AS IT STOOD AT THE RUN TIMES ABOVE        |
| Samples        | one hit: 300 runs (3 seeds x 100); chains: 150 runs (3 seeds x 50); all rows >= 100 runs     |
| Tool           | C:\dev\as64\src\tools\armorsim\casecompare.js (tables, rows: E:\arsenal-tmp\wave26\apcmp\)   |

Later changes to NEW (for example the "red to black" component fix of today) are not in these numbers.
"out" = out of action 120 s after the last hit. Chains read "a/b/c" = hit number of the 10 % / middle / 90 % run,
">" = not within the chain.

## Short answer

Verdict is from the tank's side: tougher = NEW survives more, weaker = NEW dies more.

```
area                          verdict  in one line
----------------------------  -------  -------------------------------------------------------------------------
Penetrating AP hit, any tank  weaker   NEW kills more per penetration: crew loss, fire 30-55 % (OLD 0-5 %),
                                       more parts destroyed; out of action up 10-40 points on most faces
Pz IV H front centre          weaker   NEW meets body2, penetrated by 75/88 AP (74-85 % out); OLD ricochet
Turret front on the gun line  tougher  NEW stacks gun 33 + mantlet 50 + shieldl6 5 + turret1 50 mm: 75 AP never
                                       gets in, 88 AP only at 20 m (OLD 37-55 % out)
T-70 front                    tougher  OLD met a 1 mm crew box first; NEW body1, 37 mm ricochets (r81)
Wheeled / half-track          weaker   222 front, 20 mm: OLD ricochet, NEW PEN 46 % out; 251 front 22 -> 71 %
Range past the table          new      NEW PTRD and MG42 tables end at 0 (165 m / 150 m on): no effect past
                                       that. OLD kept 10 mm (PTRD) and 8 mm (MG42) for ever
Parts hit again               new      NEW tracks, skirts, wheels go from broken to destroyed; OLD rarely
Ground burst under the hull   tougher  150 HE under the hull, 28/32 cm 3 m beside a Tiger: OLD 100 % out,
                                       NEW 0 % (parts broken 100 %); AT mine lethal in NEW (100 %), OLD 0 %
Small HE (20 mm)              weaker   NEW: 5-6 hits fill the side pool, knock out a T-70 (front) or Pz IV H
Suspected faults              5        20 mm HE pool, turret gun line, truck MG, gun never black, 37 mm side
```

## A1: one penetrating try per face (300 runs per row)

Ranges are 20 / 100 / last table range. 500 and 1000 m are past every RobZ AP table (0 there, the engine misses
the volume); see A4. pen = table mm; 1st plate = first armoured face met.

| Unit    | Gun    | Face          | 1st plate OLD   | 1st plate NEW   | out OLD | out NEW | fire OLD | fire NEW |
|---------|--------|---------------|-----------------|-----------------|---------|---------|----------|----------|
| T-70    | 37 AP  | front 20-170  | crew box PEN    | body1 ric r81   | 22 %    | 0 %     | 3 %      | 0 %      |
| T-70    | 37 AP  | side 170      | turret ric r9   | body1 PEN       | 0 %     | 45 %    | 0 %      | 28 %     |
| T-70    | 37 AP  | rear 100      | body1 PEN       | body1 PEN       | 20 %    | 42 %    | 1 %      | 32 %     |
| T-70    | 75 AP  | front 100     | crew box PEN    | body1 PEN       | 44 %    | 76 %    | 5 %      | 33 %     |
| T-70    | 75 AP  | turret 100    | turret PEN      | mantlet PEN     | 46 %    | 64 %    | 0 %      | 35 %     |
| Pz IV H | 75 AP  | front 100     | body1 ric r98   | body2 PEN       | 0 %     | 74 %    | 0 %      | 54 %     |
| Pz IV H | 75 AP  | turret 100    | gun PEN         | gun PEN (stops) | 37 %    | 0 %     | 0 %      | 0 %      |
| Pz IV H | 75 AP  | side 100      | skirt PEN       | skirt PEN       | 55 %    | 71 %    | 1 %      | 44 %     |
| Pz IV H | 75 AP  | rear 100      | body1 PEN       | body1 PEN       | 50 %    | 100 %   | 1 %      | 48 %     |
| Pz IV H | 88 AP  | front 100     | body1 ric r98   | body2 PEN       | 0 %     | 85 %    | 0 %      | 54 %     |
| Pz IV H | 88 AP  | turret 20     | gun PEN         | gun PEN         | 55 %    | 74 %    | 0 %      | 41 %     |
| Pz IV H | 88 AP  | turret 100    | gun PEN         | gun PEN (stops) | 52 %    | 0 %     | 0 %      | 0 %      |
| Tiger E | 88 AP  | front 20-230  | body2 ric r100  | body1 ric r100  | 0 %     | 0 %     | 0 %      | 0 %      |
| Tiger E | 88 AP  | side 100      | body1 PEN       | body1 PEN       | 56 %    | 76 %    | 1 %      | 45 %     |
| Tiger E | 88 AP  | rear 100      | engine PEN      | body1 PEN       | 38 %    | 72 %    | 5 %      | 39 %     |
| Tiger E | 88 APCR| front 20      | body2 ric r100  | body1 ric r100  | 0 %     | 0 %     | 0 %      | 0 %      |
| Tiger E | 88 APCR| turret 100    | gun PEN         | gun PEN         | 14 %    | 0 %     | 0 %      | 0 %      |
| 222 car | 20 AP  | front 100     | body2 ric r25   | body2 PEN       | 0 %     | 46 %    | 0 %      | 1 %      |
| 222 car | 37 AP  | front 100     | body2 PEN       | body2 PEN       | 73 %    | 83 %    | 1 %      | 17 %     |
| 251 HT  | 20 AP  | front 100     | engine1 PEN     | detail3 PEN     | 22 %    | 71 %    | 3 %      | 0 %      |
| 251 HT  | 37 AP  | rear 100      | body4 PEN       | body1 PEN       | 67 %    | 80 %    | 2 %      | 13 %     |
| Truck   | 37 AP  | front 100     | engine PEN      | cabin1 PEN      | 100 %   | 100 %   | 71 %     | 0 %      |

Full table with crew, ammunition, broken and destroyed shares, and the hull-face rows: A1.md in the output folder.
Not modelled: truck rear (aim volume body1 missing on blitz3_6 in both); "ammunition explodes" stayed 0 % (the
explode_inventory blast needs the explosive amount, not given to the simulator).

## A2: chains of up to 30 non-penetrating hits

Run 19:53 to about 20:25, 30 hits at 100 m, 150 runs per row. out = hit of the 10 % / middle / 90 % run.

| Unit    | Gun   | Face   | 1st plate OLD | 1st plate NEW | out OLD | out NEW | OLD cause        |
|---------|-------|--------|---------------|---------------|---------|---------|------------------|
| T-70    | 20 AP | front  | crew box PEN  | body1 ric r81 | 2/5/5   | never   | damage counter   |
| T-70    | PTRD  | front  | crew box PEN  | body1 ric r81 | 1/5/5   | never   | damage counter   |
| T-70    | 20 AP | side   | turret ric r9 | body1 PEN     | never   | 1/3/3   | -                |
| T-70    | 20 AP | rear   | body1 PEN     | body1 PEN     | 1/5/5   | 1/5/5   | damage counter   |
| Pz IV H | 20 AP | rear   | body1 PEN     | body1 PEN     | 5/5/5   | 5/5/5   | damage counter   |
| Pz IV H | 37 AP | side   | skirt PEN     | skirt PEN     | 1/4/4   | never   | damage counter   |
| Pz IV H | 37 AP | rear   | body1 PEN     | body1 PEN     | 1/4/4   | 1/1/2   | damage counter   |
| Pz IV H | 37 AP | turret | gun PEN       | gun PEN       | never   | never   | gun brk at 1-3   |
| Tiger E | 37 AP | all    | ric / stop    | ric / stop    | never   | never   | -                |
| Tiger E | 75 AP | side   | body1 PEN     | body1 PEN     | 1/2/2   | 1/1/2   | engine / hull    |

Truly non-penetrating chains (front faces, Tiger with 37 mm) never take a tank out in either version, and the NEW
wear pools never move under AP (by design: only HE feeds them). Full table: A2.md.

## A3: parts, 10 hits at 100 m (150 runs)

| Unit    | Gun   | Part      | brk at OLD | brk at NEW | dstr at OLD  | dstr at NEW  | out at OLD | out at NEW |
|---------|-------|-----------|------------|------------|--------------|--------------|------------|------------|
| Pz IV H | 37 AP | track     | 1/5/>      | 1/3/9      | never        | never        | 1/4/4      | never      |
| Pz IV H | 37 AP | gun       | 1/2/3      | 1/1/3      | 2/>/> n82 %  | never        | never      | never      |
| Pz IV H | 37 AP | skirt     | 4/4/5      | 8/8/8      | never        | never        | 1/4/4      | never      |
| Pz IV H | 75 AP | track     | 1/2/5      | 1/1/3      | never        | 1/2/4        | 1/1/2      | 1/1/2      |
| Pz IV H | 75 AP | gun       | 1/1/1      | 1/1/1      | 1/>/> n79 %  | never        | never      | never      |
| Pz IV H | 75 AP | engine si.| 1/1/1      | 1/1/1      | 1/2/> n41 %  | 1/1/3        | 1/1/1      | 1/1/1      |
| T-70    | 37 AP | track     | 1/1/3      | 1/1/2      | never        | 1/2/7        | never      | 1/2/4      |
| T-70    | 37 AP | gun       | 1/1/2      | 1/1/1      | 2/>/> n83 %  | never        | never      | never      |
| T-70    | 75 AP | ring      | 1/2/4      | 1/1/2      | 1/3/5        | 1/1/4        | 1/1/1      | 1/1/1      |
| 222 car | 37 AP | wheel     | 1/1/1      | 1/1/1      | 1/1/1        | 1/4/> n11 %  | 1/2/4      | 1/1/4      |
| 222 car | 75 AP | wheel     | 1/1/1      | 1/1/1      | 1/1/1        | 1/4/9 n9 %   | 1/1/2      | 1/1/1      |

"n NN %" = share of runs where it never happened. A broken track or skirt in NEW goes on to destroyed under 75 mm;
under 37 mm it stays broken. The gun goes red at hit 1 in NEW and never black in 10 hits (OLD 17-21 % black).
Pz IV H turret ring: cannot be modelled (re-run 19:53: from the side no height meets the turret first; the turret
skirt is in front). Mantlet: no separate
part on these models. Pz IV H cupola and fittings: NEW only (OLD has no such volume). Full table: A3.md.

## A4: range past the table

| Gun    | Range  | pen OLD/NEW | end OLD              | end NEW              | out OLD | out NEW |
|--------|--------|-------------|----------------------|----------------------|---------|---------|
| 75 AP  | 200 m  | 101 / 101   | stop at skirt r3     | stop at body1        | 49 %    | 72 %    |
| 75 AP  | 205 m+ | 0 / 0       | spent (no hit)       | spent (no hit)       | 0 %     | 0 %     |
| PTRD   | 164 m  | 35.4 / 5.1  | through body1        | ricochet body1       | 38 %    | 0 %     |
| PTRD   | 250 m+ | 10 / 0      | ricochet body1       | spent (no hit)       | 36 %    | 0 %     |
| MG42   | 500 m+ | 8 / 0       | ricochet body1       | spent (no hit)       | 0 %     | 0 %     |

Simulator limit or mod data? Mod data: every RobZ AP table ends with a 0 row about 5 m past its last range, and
the engine treats pen 0 as a miss of the volume. The simulator clamps the table at both ends as the engine does.
So "500 / 1000 m" in the order cannot hit anything with these tables; the tables, not the simulator, end the shot.
OLD PTRD kept 10 mm for ever (its table ended at 250 m with 10 mm): a 222 car took 36 % out at 1000 m in OLD.

## A5: side angle (azimuth 90 / 60 / 30, 300 runs)

| Unit    | Gun   | Angle | 1st plate OLD | 1st plate NEW | eff mm OLD/NEW | out OLD | out NEW |
|---------|-------|-------|---------------|---------------|----------------|---------|---------|
| Pz IV H | 37 AP | 0     | skirt PEN     | skirt PEN     | 10 / 5         | 12 %    | 0 %     |
| Pz IV H | 37 AP | 60    | body1 ric r80 | body1 ric r75 | 60 / 60        | 0 %     | 0 %     |
| Pz IV H | 75 AP | 60    | body1 PEN     | body1 PEN     | 47 / 47        | 50 %    | 100 %   |
| Tiger E | 75 AP | 30    | skirt2 PEN    | body1 PEN     | 10 / 71        | 34 %    | 87 %    |
| Tiger E | 75 AP | 60    | skirt8 PEN    | body1 ric r75 | 8 / 124        | 0 %     | 0 %     |
| Tiger E | 88 AP | 60    | skirt8 PEN    | body1 PEN     | 8 / 124        | 53 %    | 70 %    |
| 222 car | 20 AP | 60    | body1 PEN     | body1 PEN     | 9.4 / 10.7     | 48 %    | 44 %    |

Angle = turn away from square to the side. Ricochet share is "ric rNN" (chance in %). Full table: A5.md.

## Outside-the-box cases (X, 58 cases, 300 one-hit / 150 chain runs)

Each case's one-line "why" is in X.md and cases.md in the output folder. same = no difference of 10 points or more.

```
case what                                      OLD                     NEW                      same?
---- ----------------------------------------  ----------------------  -----------------------  -----
x01  81 mm mortar on Pz IV engine deck, 10     never out               never out                same
x02  81 mm mortar on T-70 roof, 10             never out, brk at 1     never out, brk at 1      same
x03  150 HE on Pz IV engine deck               out at 1                out at 1, fire           same
x04  75 HE into Marder III H (open top)        out at 2                out at 1                 diff
       why it matters: an open top dies one hit sooner
x05  81 mm mortar into a 251 bed, 10           never out               out at 4                 diff
       why it matters: a half-track can now be killed by mortar fire
x06  75 HE on PaK 40 shield                    out at 1                out at 1                 same
x07  37 AP on PaK 40 shield                    out at 1 (bail)         out at 1 (bail)          same
x08  MG42 on PaK 40, 30 rounds                 part brk at 2           nothing breaks           diff
       why it matters: the shield now stops MG fire
x09  rifle on T-70 track, 30 rounds            PEN, nothing breaks     no penetration           diff
       why it matters: as intended, the thicker track plate
x10  MG42 on Pz IV engine deck, 30             ricochet, nothing       ricochet, nothing        same
x11  MG42 at old engine box highlights_mto     deck met first          deck met first           same
x12  MG42 on T-70 engine deck, 30              ricochet                no penetration           same
x13  MG42 into Blitz engine, 30 rounds         out 1/7/>, 57 %         never out                diff
       why it matters: SUSPECT 3, a truck shrugs off an MG burst
x14  20 mm AP, 30 rounds, Pz IV side           never out               never out                same
x15  20 mm HE, 30 rounds, Pz IV side           never out               out 5/5/6 (pool)         diff
       why it matters: SUSPECT 1, smallest HE kills a medium tank
x16  75 AP through a truck side                through, out 100 %      no hit                   -
       cannot be modelled: the centre ray misses the NEW truck model; aim needs a fix
x17  45 AP through T-70 track into hull, 3     never out               out 1/2/>, dstr at 2     diff
       why it matters: a track hit is now lethal behind it
x18  37 AP through 222 wheel, 3                out 1/2/>               out 1/1/>                same
x19  75 AP on an engine already destroyed      out at 1 (counter)      out at 1                 same
x20  75 AP on a burning Pz IV                  out 55 %                out 71 %                 diff
       why it matters: general NEW lethality
x21  75 AP on a crewless Pz IV                 fire 1 %                fire 43 %, dstr 72 %     diff
       why it matters: an empty tank burns
x22  75 AP on a tank tagged destroyed, 2       no alert                end_ko / end_bail alert  diff
       why it matters: guard alerts, documented as expected
x23  105 HE on a tank tagged destroyed         blast counter 4         front pool 4             diff
       why it matters: pools keep moving on a wreck (harmless)
x24  same penetrating spot 30 times            out 1/1/2               out 1/1/2                same
       note: NEW robz_damage_counter_no_row in 100 % once the total passes 30
x25  105 HE alternating front / side, 20       out 3/6/6               out 6/6/6                diff
       why it matters: the pools split by face, so alternating faces lasts longer
x26  37 AP alternating front / side, 20        out 2/8/10 (counter)    never out                diff
       why it matters: SUSPECT 5, 37 mm cannot take out a Pz IV H from the side
x27  75 AP at 5 m (table clamped at 20 m)      ricochet, 0 %           body2 PEN, 74 %          diff
       why it matters: same as A1 front
x28  75 HE at 5 m, 3 hits                      nothing                 front pool 1.5           diff
       why it matters: 0.5 step per 75 HE hit on a Pz IV front
x29  AP aimed at the Pz IV ram box             no hit                  ram not hit (detail7)    same
x30  AP aimed at the T-70 ram box              crew box PEN, 44 %      body1 PEN, 74 %          diff
       why it matters: the ram box takes no hit in either; the plate behind differs
x31  150 HE ground burst 1 m behind            0 %                     0 %, crew 85 %           same
x32  same, inside the 0.2 s window (sg_bh)     0 %                     out 100 %                diff
       why it matters: the floor rule alone decides life or death here
x33  direct 150 HE, ground burst 0.05 s later  out 1/>/>, 81 %         out 2/2/2                diff
       why it matters: knock-out moves to the second burst (script knock-out)
x34  150 HE ground burst under the hull        out 100 %               out 0 %, brk 100 %       diff
       why it matters: much weaker under the hull; check in the game
x35  AT mine under the hull                    out 0 %                 out 100 %                diff
       why it matters: the mine path is now lethal
x36  105 HE 0.5 m short of the front, 3        never out               never out                same
x37  105 HE low from behind under the hull     out at 1                out at 1, fire           same
x38  28/32 cm rocket direct on Tiger front     out 100 %               out 100 %                same
x39  28/32 cm rocket 3 m beside a Tiger        out 100 %               out 0 %, crew 99 %       diff
       why it matters: much weaker beside the tank; check in the game
x40  20 mm HE 30 times on T-70 front           never out               out 5/5/6 (pool)         diff
       why it matters: SUSPECT 1, front hit wears the side pool
x41  105 smoke on T-70 rear, 3                 nothing                 nothing                  same
x42  150 smoke on Pz IV rear, 3                nothing                 nothing                  same
x43  AT grenade on the engine deck             -                       -                        -
       cannot be modelled: grenade_at has no fired shell definition
x44  demolition charge on the deck             -                       -                        -
       cannot be modelled: a placed charge, the shell path gives "miss"
x45  75 HEAT on a skirt, 3                     out 1/2/3               out 1/1/3                same
x46  37 HEAT stick on a skirt, 3               out 1/1/2               out 1/1/2                same
x47  37 AP 30 times on Tiger front             never out               never out                same
x48  MG42 30 times on Tiger front              never out               never out                same
x49  20 mm AP on base-model Kubelwagen, 5      out 1/2/3               out 1/2/3                same
x50  75 HE on base-model Kubelwagen            out 100 %               out 100 %                same
x51  75 AP corner shot 45 deg on Pz IV         out 55 %                out 74 %                 diff
       why it matters: general NEW lethality
x52  20 mm AP down on Pz IV turret roof, 10    out at 5 (counter)      out at 5 (counter)       same
x53  75 HE front, front pool at step 9         0 %                     2 %                      same
       note: l bands stop at step 9, so 75 HE alone cannot finish a front pool
x54  105 HE on a bailed Pz IV, 3               blast counter 6         front pool 6             same
x55  88 HEAT at 230 m on Tiger front           0 %                     0 %                      same
x56  88 APCR at 230 m on Tiger front           0 %, ricochet           0 %, ricochet            same
x57  75 HE 1 m beside a 251, 3                 nothing                 nothing                  same
x58  75 HE on 222 front, 5                     out at 1                out at 1, fire           same
```

## Suspected faults in NEW (code only, each needs a game check)

```
#  what                                  evidence
-  ------------------------------------  ------------------------------------------------------------------------
1  20 mm HE knocks tanks out by the      x15 Pz IV H side and x40 T-70 FRONT: side pool ps 10 after 5-6 hits (2
   pool                                  steps a hit). A front hit on the sloped T-70 glacis wears the SIDE pool,
                                         measured on the rear rung. 75 HE on the Pz IV front adds 0.5 a hit (x28).
2  Turret front stops all 75 mm AP       Pz IV H turret on the gun line: gun 33 + mantlet 50 + shieldl6 5 + turret1
                                         50 mm in one line; 75 AP 0 % out at every range, 88 AP 0 % past 20 m
                                         (OLD 37-55 %). Check whether shieldl6 belongs in that line.
3  Truck shrugs off an MG42 burst        x13: 30 rounds at the Blitz engine: OLD out 57 %, NEW never; the ray meets
                                         cabin1 and stops at bodyback, the engine is not reached.
4  Gun goes red, never black             A3: gun broken at hit 1 on Pz IV H and T-70, never destroyed in 10 hits of
                                         37 or 75 mm AP (OLD 17-21 %). May be the owner rule "gun hits feed
                                         nothing"; confirm.
5  Pz IV H side never out to 37 mm AP    x26 and A5: skirt PEN, then the side plate holds; 20 hits, damage counter
                                         0. Likely as designed; confirm.
```

Alerts that fired in NEW and are NOT faults by their own notes (guards on a vehicle already out):
robz_end_ko_on_dead (5-25 % of penetrating hits), robz_open_dead_vehicle (6-38 %), robz_end_bail_on_dead (x22),
robz_pool_ko_twice (HE chains after the knock-out), robz_damage_counter_no_row (x24, total past 30). Worth one
look: robz_open_dead_vehicle fires on a single AP hit, while its note speaks of bursts and later layers.
Alerts that fire only because the simulator lacks an input (ignore): robz_spallgate_no_volume (volume_bone_level
not modelled), robz_prop_mass_under_empty (min_mass not given).

## Simulator limits

- No game physics: one straight ray per shot, no dispersion, no shell drop; aim points are volume centres.
- Explosive amount of the ammunition is not given: ammunition explosion (explode_inventory) is not modelled.
- Crew are counted, not placed as bodies (half-track bed, open tops).
- Grenades and placed charges have no fired shell: not modelled.
- Time is 120 s after the last hit; fires that need longer are cut there.

## Repeat in the game

1. 20 mm HE (Flak 38 / KwK30 HE) at a T-70 front and a Pz IV H side: count hits to the knock-out (fault 1).
2. Pz IV H turret front with a 75 mm PaK 40 at 100 m: any knock-out? (fault 2)
3. MG42 burst into a Blitz engine from the front (fault 3).
4. Repeat 75 AP hits on a Pz IV gun: does the gun part ever turn black? (fault 4)
5. 150 mm HE and a Nebelwerfer burst under / beside a tank: knock-out or only broken parts? (x34, x39)
6. game.log after any knock-out: count robz_open_dead_vehicle lines.

# Near misses of 150 and 203 mm shells: how often should each part break?

**State: BUILT 2026-12-22 for light, medium and heavy tanks, armoured cars and half-tracks (N-865), not run in the game. The towed gun
figures are NOT built.** The text below is the proposal as the owner saw it. Changed while building: the engine also needs its plate
broken, and vehicles without an inside box use the engine and turret plates instead. Values as built: BALANCE.md 0zzzzzzzzzO.

Owner, 2026-12-22: "Engine, turret, and transmission are probably a too common. Especially without direct line of sight from the blast
to those parts", "Question it realistically".

Date 2026-12-22. Proposal only. No mod file was changed and nothing here has run in the game.
Every new chance is a judgement: no source gives a chance per part and distance.

## Short answer

The doubt is right. Today a 203 mm shell bursting beside a medium tank breaks the engine in 36 to 75 % of cases,
the transmission and the turret in 29 to 64 %, whatever stands between the burst and the part. No source found supports that.
The order found in the sources is: tracks and road wheels first, then outside equipment (sights, machine guns, aerials),
then seldom the engine. No case was found of a shell burst beside a tank breaking the transmission or the turret drive.

The proposal:
- Engine: 30 % at most on a medium tank, and only if the blast really got to it through the armour. Otherwise 6 % or less.
- Transmission: 12 % at most. Turret: 10 % at most, a jammed ring, only within about 2.3 m.
- Tracks: up on the burst side, down on the far side. The chance of losing at least one track is never lower than today.
- A first near miss still never knocks a vehicle out.

## What the sources say

1. US firing tests of 1988, retold by StrategyPage. 155 mm shells bursting on the ground within about 100 ft (30 m) usually
   stopped the tank by damaging tracks and road wheels, and often damaged outside fire control. Engine damage was more
   likely with bursts in the AIR, which hit the tracks less. The article names neither transmission nor turret and gives
   no percentages. It is a retelling, not the report. Page read again for this note.
   https://www.strategypage.com/htmw/htmurph/articles/20030905.aspx
2. British 1945 Panther trials: bursts in the air above the tank damaged the radiators more than bursts on the ground.
   Second hand, already in notes/robz-heavy-he-and-mine-sources.md. https://tankandafvnews.com/tag/panzer-v/
3. About 25 mm of steel is quoted as protection against 152 mm shell fragments (one expert, distance not given).
   https://www1.ru/en/news/2024/11/23/naturnye-ispytaniia-dokazali-ekspert-nazval-tolshhinu-broni-dlia-zashhity-bmp-ot-oskolkov-152-mm-snariadov.html
4. A British 1963 trial set off 76 mm HESH about 0.6 m from vehicles. A 14 mm engine plate came off, with little harm behind
   it. Seen only in search extracts. https://apps.dtic.mil/sti/pdfs/AD0348021.pdf
5. Bombs up to 500 lb (far more explosive than a 203 mm shell) had "little effect" on tanks even within 15 yards (Reynolds,
   quoted on a forum). http://www.dupuyinstitute.org/ubb/Forum5/HTML/000010.html
6. Against that: very heavy bombs beside Tigers in July 1944 tore an engine radiator loose and threw one tank over. This is
   shock from a much bigger charge. https://erenow.org/ww/tigers-in-normandy/7.php
7. Towed guns were rarely badly damaged except by direct hits.
   https://dupuyinstitute.org/2018/10/12/artillery-surivability-in-modern-combat/

In the game these shells burst on the ground. The burst lies below the deck, so it cannot see the grilles on top. It must
come through the side or rear plate, or shake something loose at very close range (my reading of 1 to 4).

## How the script can know the line of sight

The engine already tests cover: it sends the event `blast` to a part only if the wave got there, and an unbroken plate stops
it. Today the near miss rule throws this information away and rolls the same chance for every part.
"Reached" in the tables means that event arrived with enough energy: engine, hull inside and turret inside over 4, turret
over 5, gun over 1.5. Hull sides of 60 mm and more (tag sgs_60 and up) always count as not reached for the inside parts.
- Transmission, turret drive and elevation drive mostly have no volume of their own. "Reached" for them means the wave got
  inside the hull or the turret (volumes inbody, inturret).
- Front, side or rear cannot be read directly. Reached or not reached replaces it, and also works for front engines.
- The burst side is worked out from which track is reached first.

Offline runs of the mod's blast data at the damaging layers: a 150 mm at 1.6 and 4 m never reached the engine of the Pz IV H,
Tiger or T-34. A 203 mm at 2 m reached it over the limit from the side and rear on the Pz IV, from the rear half of the
side on the T-34, and at one side point on the Tiger (the 60 mm rule closes that). At 8 m none of the three was over the limit.

## The table (percent, one roll per shell)

Distances are the middle or edge of the present bands, which stay as they are.

### LIGHT (light tanks, armoured cars, half-tracks)

```
part             case                          203: 0.9 1.4 2.3 7.6 11.5 m   150: 0.7 1.3 1.8 5.7 m
engine           NOW, every direction             80  74  69  55  39              65  60  55  30
                 new, reached                     55  48  40  20  10              40  34  28  12
                 new, not reached                 20  14   8   2   0              13   9   5   1
transmission     NOW, every direction             70  65  59  47  33              56  52  47  25
                 new, reached                     35  28  20   7   3              24  19  14   4
                 new, not reached                 10   6   3   0   0               6   4   2   0
turret           NOW, every direction             70  65  59  47  33              56  52  47  25
                 new, reached                     18  13   8   2   0              12   9   5   1
                 new, not reached                  4   2   1   0   0               2   1   0   0
gun              NOW, every direction             70  65  59  47  33              56  52  47  25
                 new, reached                     45  40  33  20  12              32  28  23  10
                 new, not reached                 15  13  11   6   4              10   9   7   3
mantlet          NOW, every direction             51  47  42  33  23              40  36  33  17
                 new, reached                     20  16  12   6   3              14  11   8   3
track            NOW, every direction             55  55  52  47  39              22  22  21  15
                 new, burst side                  82  80  76  72  63              62  57  52  42
                 new, far side                    25  18  12   6   3              16  11   7   2
                 new, side unknown, bow or stern  56  55  52  48  40              38  35  32  24
hull             NOW, every direction             62  57  52  40  28              49  45  40  22
                 new, every direction             45  38  30  15   7              32  26  20   7
crew             NOW, every direction             28  25  23  17  12              21  19  17   9
                 new, reached                     25  22  18  10   5              17  15  12   5
                 new, not reached                 10   7   4   1   0               6   4   2   0
```

### MEDIUM TANKS

```
part             case                          203: 0.9 1.4 2.3 7.6 11.5 m   150: 0.7 1.3 1.8 5.7 m
engine           NOW, every direction             75  70  64  51  36              61  56  51  28
                 new, reached                     30  25  18   7   3              21  17  12   4
                 new, not reached                  6   4   2   0   0               4   2   1   0
transmission     NOW, every direction             64  59  54  42  29              51  47  42  23
                 new, reached                     12   8   4   1   0               8   5   3   0
                 new, not reached                  4   2   1   0   0               2   1   0   0
turret           NOW, every direction             64  59  54  42  29              51  47  42  23
                 new, reached                     10   6   3   0   0               7   4   2   0
                 new, not reached                  2   1   0   0   0               1   0   0   0
turret_drive     NOW, every direction             51  47  42  33  23              40  36  33  17
                 new, reached                      8   5   3   0   0               5   3   2   0
                 new, not reached                  3   2   1   0   0               2   1   0   0
vertical_drive   NOW, every direction             44  40  36  28  19              34  31  28  14
                 new, reached                      6   4   2   0   0               4   2   1   0
                 new, not reached                  2   1   0   0   0               1   0   0   0
gun              NOW, every direction             58  53  48  38  26              46  42  38  20
                 new, reached                     30  26  22  14   9              20  17  14   7
                 new, not reached                 10   8   6   3   2               6   5   4   2
track            NOW, every direction             40  40  38  34  28              16  16  15  11
                 new, burst side                  75  72  68  62  52              55  50  45  34
                 new, far side                    20  15  10   5   3              12   8   5   2
                 new, side unknown, bow or stern  45  43  41  36  30              31  28  25  18
hull             NOW, every direction             39  36  32  25  17              30  27  25  13
                 new, every direction             20  16  12   5   2              14  11   8   2
crew             NOW, every direction             15  14  12   9   6              12  11   9   5
                 new, reached                     12  10   8   4   2               8   6   5   2
                 new, not reached                  4   3   2   0   0               2   1   1   0
```

### HEAVY TANKS

```
part             case                          203: 0.9 1.4 2.3 7.6 11.5 m   150: 0.7 1.3 1.8 5.7 m
engine           NOW, every direction             58  53  48  38  26              46  42  38  20
                 new, reached                     18  15  10   4   1              12   9   6   2
                 new, not reached                  4   3   1   0   0               2   1   0   0
transmission     NOW, every direction             51  47  42  33  23              40  36  33  17
                 new, reached                      8   5   2   0   0               5   3   1   0
                 new, not reached                  2   1   0   0   0               1   0   0   0
turret           NOW, every direction             44  40  36  28  19              34  31  28  14
                 new, reached                      7   4   2   0   0               4   2   1   0
                 new, not reached                  1   0   0   0   0               0   0   0   0
turret_drive     NOW, every direction             36  33  29  23  15              28  25  23  12
                 new, reached                      5   3   2   0   0               3   2   1   0
                 new, not reached                  2   1   0   0   0               1   0   0   0
vertical_drive   NOW, every direction             28  25  23  17  12              21  19  17   9
                 new, reached                      4   3   1   0   0               2   1   0   0
                 new, not reached                  1   1   0   0   0               0   0   0   0
gun              NOW, every direction             36  33  29  23  15              28  25  23  12
                 new, reached                     24  20  17  10   6              16  13  11   5
                 new, not reached                  8   7   5   3   2               5   4   3   1
track            NOW, every direction             30  30  28  26  21              12  12  11   8
                 new, burst side                  65  62  58  52  42              45  41  37  25
                 new, far side                    15  11   8   4   2               9   6   4   1
                 new, side unknown, bow or stern  38  36  33  28  22              25  23  20  13
hull             NOW, every direction             17  16  14  11   7              13  12  11   5
                 new, every direction             10   8   6   2   1               6   5   3   1
crew             NOW, every direction              8   7   6   5   3               6   5   5   2
                 new, reached                      8   6   4   2   1               5   4   3   1
                 new, not reached                  3   2   1   0   0               1   1   0   0
```

Tyres of light vehicles, trucks and guns: no change (70 / 70 / 66 / 60 / 49 for light vehicles). Light vehicles have no
turret drive or elevation drive row today and get none.
Vertical drive here is the gun elevation drive.
Open-topped vehicles: use the "reached" crew row always.

### Judgement of each part today

- Engine: far too high. Top deck grilles are out of sight of a ground burst.
- Transmission: far too high. No case found, and it sits behind plate.
- Turret: far too high. A jam needs debris in the ring gap; nothing supports 29 % at 11.5 m.
- Turret drive and elevation drive: far too high. They are inside the armour.
- Gun: too high, but it stays the second most common loss. The game has no sight part, so "gun broken" also stands for the
  sight. The tests report loss of fire control as often happening, so the figure should not fall to the level of the barrel alone.
- Tracks: about right as a whole for the 203, wrongly shared between the sides; too low for the 150. The 1988 tests used
  this very class (155 mm), and there the tracks went first.
- Hull strain: too high for plates of 40 mm and more.
- Crew: too high in a closed tank whose armour held; about right where the blast gets in or the top is open.

### Trucks and towed guns

- Trucks: no change. Nothing in a truck stops fragments, so every part on the burst side is in sight.
- Towed guns: tyres and shield stay. The gun part (98 / 94 / 90 / 76 / 56 %) and the hull roll (89 / 84 / 77 / 63 / 45 %) look
  too high against source 7. Suggested 203: gun 75 / 68 / 60 / 40 / 22, hull 60 / 50 / 40 / 20 / 10; 150 mm at 0.75 of that. This goes
  beyond engine, turret and transmission, so decide it separately. The guard "first near miss leaves the gun red at most" stays.

## Check: one shell, now and new (node calculation)

"broken" = expected number of broken parts out of 8 (engine, transmission, 2 tracks, turret, turret drive, elevation drive,
gun). "drives" = engine, transmission and both tracks work. "untouched" = no part, crew or hull result.
Assumptions: undamaged tank, burst equally likely all round, four sample directions, 5 crew. Hull sizes are from
memory (5.9 x 2.9 m and 6.3 x 3.6 m). Loss of the driver is not counted as "cannot drive".

```
Pz IV H 203 2 m now                broken 3.74  drives 6%  gun fires 52%  gun+turret all work 9%  drives and shoots 1%  untouched 0%  crew lost 0.60  hull strained 32%
Pz IV H 203 2 m new                broken 1.19  drives 27%  gun fires 82%  gun+turret all work 79%  drives and shoots 21%  untouched 14%  crew lost 0.32  hull strained 12%
Pz IV H 203 8 m now                broken 2.18  drives 24%  gun fires 74%  gun+turret all work 33%  drives and shoots 8%  untouched 5%  crew lost 0.30  hull strained 17%
Pz IV H 203 8 m new                broken 0.65  drives 48%  gun fires 94%  gun+turret all work 94%  drives and shoots 45%  untouched 44%  crew lost 0.00  hull strained 2%
Pz IV H 150 1.6 m now              broken 2.64  drives 21%  gun fires 62%  gun+turret all work 17%  drives and shoots 4%  untouched 2%  crew lost 0.45  hull strained 25%
Pz IV H 150 1.6 m new              broken 0.60  drives 54%  gun fires 91%  gun+turret all work 91%  drives and shoots 49%  untouched 43%  crew lost 0.05  hull strained 8%
Pz IV H 150 4 m now                broken 1.47  drives 44%  gun fires 80%  gun+turret all work 44%  drives and shoots 19%  untouched 13%  crew lost 0.25  hull strained 13%
Pz IV H 150 4 m new                broken 0.41  drives 66%  gun fires 96%  gun+turret all work 96%  drives and shoots 63%  untouched 62%  crew lost 0.00  hull strained 2%
Tiger I 203 2 m now                broken 2.63  drives 16%  gun fires 71%  gun+turret all work 25%  drives and shoots 4%  untouched 2%  crew lost 0.30  hull strained 14%
Tiger I 203 2 m new                broken 0.75  drives 41%  gun fires 92%  gun+turret all work 92%  drives and shoots 38%  untouched 34%  crew lost 0.05  hull strained 6%
Tiger I 203 8 m now                broken 1.52  drives 36%  gun fires 85%  gun+turret all work 51%  drives and shoots 18%  untouched 15%  crew lost 0.15  hull strained 7%
Tiger I 203 8 m new                broken 0.48  drives 60%  gun fires 96%  gun+turret all work 96%  drives and shoots 57%  untouched 57%  crew lost 0.00  hull strained 1%
Tiger I 150 1.6 m now              broken 1.84  drives 33%  gun fires 77%  gun+turret all work 35%  drives and shoots 12%  untouched 8%  crew lost 0.25  hull strained 11%
Tiger I 150 1.6 m new              broken 0.45  drives 62%  gun fires 95%  gun+turret all work 95%  drives and shoots 59%  untouched 57%  crew lost 0.00  hull strained 3%
Tiger I 150 4 m now                broken 1.00  drives 56%  gun fires 88%  gun+turret all work 61%  drives and shoots 34%  untouched 29%  crew lost 0.10  hull strained 5%
Tiger I 150 4 m new                broken 0.28  drives 75%  gun fires 98%  gun+turret all work 98%  drives and shoots 73%  untouched 73%  crew lost 0.00  hull strained 1%
knock-out by the 3rd near miss (3p^2(1-p)+p^3), 203, by band
lt now 68%/60%/53%/35%/19% new 43%/32%/22%/6%/1%
md now 34%/30%/24%/16%/8% new 10%/7%/4%/1%/0%
hv now 8%/7%/5%/3%/1% new 3%/2%/1%/0%/0%
```

Reading it: at 2 m a 203 mm still stops about three Pz IV in four and more than half of the Tigers, but mostly by a track,
which can be repaired. Most tanks keep a working gun. At 8 m it is a track or nothing in nearly every case.
That is what the tests describe. The last lines give the share knocked out by the third near miss: that falls a lot too,
since it follows the hull roll. If repeated near misses should stay more dangerous, keep the hull row of today.

## Script sketch

Tags, events and actions are ones the mod already uses. Brackets counted, not linted, not run.
The roll tables come from a generator (E:/arsenal-tmp/wave27/H/r4/gen_cap.js); change it too, or a rerun loses the change.

```
; SKETCH, not run in the game. Shown: medium tank, 203 class, band k1. Other bands and groups follow the table.

; ---- 1. robz_nearmiss.inc: what the wave reached. Runs in {on blast}, once per part and layer ----
(define "robz_nm_reach"
	{if component "engine" {if min_energy 4 {tags add "nm_ren"}}
		else component "turret" {if min_energy 5 {tags add "nm_rtu"}}
		else component "gun" {if min_energy 1.5 {tags add "nm_rgu"}}
		else volume "inbody" {if min_energy 4 {tags add "nm_rib"}}
		else volume "inturret" {if min_energy 4 {tags add "nm_rit"}}
		else tagged "nm_t2"	; both tracks already timed: a later layer must not turn the side round
		else component "trackleft"
		{if tagged "nm_tr" {tags add "nm_t2"} {if tagged "nm_tw" {tags add "nm_sr"}}
			else not tagged "nm_tl" {tags add "nm_tl"} {delay 0.08 {tags add "nm_tw"}}
		}
		else component "trackright"
		{if tagged "nm_tl" {tags add "nm_t2"} {if tagged "nm_tw" {tags add "nm_sl"}}
			else not tagged "nm_tr" {tags add "nm_tr"} {delay 0.08 {tags add "nm_tw"}}
		}
	}
)

; ---- 2. robz_nearmiss.inc: before the roll. Side of the burst, and thick plate blocks the engine and the inside ----
(define "robz_nm_face"
	{if not tagged "nm_t2"	; only one track was reached: that side is the near side
		{if tagged "nm_tl" {tags add "nm_sl"} else tagged "nm_tr" {tags add "nm_sr"}}
	}
	{if tagged "sgs_60" {tags add "nm_th"}
		else tagged "sgs_70" {tags add "nm_th"}
		else tagged "sgs_80" {tags add "nm_th"}
		else tagged "sgs_90" {tags add "nm_th"}
		else tagged "sgs_100" {tags add "nm_th"}
		else tagged "sgs_120" {tags add "nm_th"}
		else tagged "sgs_150" {tags add "nm_th"}
		else tagged "sgs_180" {tags add "nm_th"}
		else tagged "sgs_220" {tags add "nm_th"}
		else tagged "sgs_260" {tags add "nm_th"}
	}
	{if tagged "nm_th" {tags remove "nm_ren nm_rib nm_rit nm_th"}}
)

; ---- 3. robz_nearmiss_cap.inc, {on blast overload}, first line ----
;	{if tagged "rz_nm" ("robz_nm_reach")}

; ---- 4. robz_nm_roll_md, 203, k1 ----
(define "robz_nm_roll_md_k1_example"
	{if tagged "nm_ren"
		{if rand 0.30 ("robz_nm_deg_h" p(engine) n(Engine))}
		else
		{if rand 0.06 ("robz_nm_deg_h" p(engine) n(Engine))}
	}
	{if tagged "nm_rib"
		{if rand 0.12 ("robz_nm_deg_h" p(transmission) n(Transmission))}
		("robz_nm_crew" k(0.12))
		else
		{if rand 0.04 ("robz_nm_deg_h" p(transmission) n(Transmission))}
		("robz_nm_crew" k(0.04))
	}
	{if tagged "nm_rtu"
		{if rand 0.10 ("robz_nm_deg_h" p(turret) n(Turret))}
		else
		{if rand 0.02 ("robz_nm_deg_h" p(turret) n(Turret))}
	}
	{if tagged "nm_rit"
		{if rand 0.08 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
		{if rand 0.06 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
		else
		{if rand 0.03 ("robz_nm_deg_h" p(turret_drive) n(Turret Drive))}
		{if rand 0.02 ("robz_nm_deg_h" p(vertical_drive) n(Elevation Drive))}
	}
	{if tagged "nm_rgu"
		{if rand 0.30 ("robz_nm_deg_h" p(gun) n(Gun))}
		else
		{if rand 0.10 ("robz_nm_deg_h" p(gun) n(Gun))}
	}
	{if tagged "nm_sl"
		{if rand 0.75 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
		{if rand 0.20 ("robz_nm_deg_h" p(trackright) n(Right Track))}
		else tagged "nm_sr"
		{if rand 0.20 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
		{if rand 0.75 ("robz_nm_deg_h" p(trackright) n(Right Track))}
		else	; bow, stern, or side not known
		{if rand 0.45 ("robz_nm_deg_h" p(trackleft) n(Left Track))}
		{if rand 0.45 ("robz_nm_deg_h" p(trackright) n(Right Track))}
	}
	{if rand 0.20 ("robz_nm_hull_md")}
)

; ---- 5. robz_nm_end: call ("robz_nm_face") before {call "robz_nm_apply"}, and clear the new tags at the end ----
;	{tags remove "nm_ren nm_rtu nm_rgu nm_rib nm_rit nm_tl nm_tr nm_t2 nm_tw nm_sl nm_sr"}
```

## Open doubts

1. The first draft of the track timing had a fault: a second blast layer could mark the wrong side. The sketch above stops
   after the first pair. The 0.08 s step still needs a game test. If it fails, the row "side unknown" applies, which is safe.
2. "Reached" is only as good as each tank's collision model. The Panther engine reads as reached by a 203 mm from the side
   and rear even at 8 m (energy 7 to 9), probably because its engine volume is not covered. It would then use the
   higher row. A 150 mm stays under the limit of 4 there. Check the model.
3. The offline simulator and the engine source were read, not the running game. Test with dbg_blast 1, which prints each
   volume and its energy: 150 and 203 mm beside pz4h, pz6e, t34_2 and pz5d, front, side and rear, at 1, 4 and 8 m.
4. The side plate tags (sgs_) are part of recent work in the unit files. A unit without them gets no thick plate rule.
5. The thick plate rule looks at the side only. A heavy tank with a thin rear plate would be treated as closed.
6. Damage from earlier near misses stays in the armour, so a later shell may reach parts the first could not. This fits
   the wish for damage that builds up, but makes long bombardments worse than the single-shell figures here.
7. The tests of 1988 used modern tanks with outside sights and speak of about 30 m. The rule stops at 11.5 m for the
   203 mm and 5.7 m for the 150 mm. Track damage further out is left to the small fragment rolls and was not judged here.

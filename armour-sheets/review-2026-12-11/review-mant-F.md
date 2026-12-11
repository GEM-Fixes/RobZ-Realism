# Mantlet build group F - independent alignment review - 2026-12-11

Reviewer: read-only. No mod file changed, nothing committed, nothing run in the game, no armorview.
All results below are from offline ray and mesh checks; in-game behaviour is [T] until tested.
Scratch, tools and logs: E:\arsenal-tmp\wave28\MANTL\review-F\
  dumpF.js  own dump (brace-matched {volume} blocks, follows every (include ...), old scene = backups\mantlet\F
            laid over the mod), checkF.js rays, summ.js strict counts, meshF.js, hygF.js, contain.js
  logs\<unit>.log, logs\jagdpanther*.yaw.log, logs-mesh.txt, logs-hyg.txt, outF\<unit>.json

## Method

- Rays: 2600 full-sphere directions per target point. Targets: surface samples on every new volume plus up to
  200 pit points (inside the old cut volume, inside no new solid, within 4 units of the pieces).
- Poses: turrets at gun 0 / min / max plus 3 between. Casemates (hetzer, jagdpanther, jagdpanzer_iv_l48) at
  traverse min / 0 / max x elevation min / 0 / max (9 poses), with the traverse bone found from the def limits.
- Each ray is traced with the hole logic (TraceHoles as effHits) in the new scene and in the old scene.
- plate-first   (strict) first hit is a new 0.1 plate piece
- thin-only     plate reached past faces of 1 mm or less only
- weak          no mantlet before the target and new sum < old sum
- pit open      pit point reached with no new hit where the old scene had hits
- gun axis      grid of rays along the bore at 0.1 steps, new sum vs old sum
- Odd-crossing rays (numeric edge cases, about 0.02 %) are skipped and counted in the logs.

## Result per def

Columns: rays = ray check, def = def text, val = values, hyg = hygiene, mesh = mesh.

| def                   | rays | def  | val  | hyg  | mesh | verdict |
|-----------------------|------|------|------|------|------|---------|
| m4a3e8_fury           | FAIL | ok   | ok   | ok   | ok   | FAIL    |
| m4a3_105              | FAIL | FAIL | ok   | ok   | ok   | FAIL    |
| m36                   | FAIL | ok   | ok   | ok   | ok   | FAIL    |
| m36_vet               | FAIL | ok   | ok   | ok   | ok   | FAIL    |
| jagdpanzer_iv_l48     | FAIL | ok   | ok   | ok   | ok   | FAIL    |
| jagdpanzer_iv_l48_ss  | FAIL | ok   | ok   | ok   | ok   | FAIL    |
| m4a1                  | FAIL | ok   | ok   | ok   | ok   | FAIL    |
| m4a1_eng              | FAIL | ok   | ok   | ok   | ok   | FAIL    |
| hetzer                | PASS | ok   | ok   | ok   | ok   | PASS    |
| hetzer_ss             | PASS | ok   | ok   | ok   | ok   | PASS    |
| flammpz38             | PASS | ok   | ok   | ok   | ok   | PASS    |
| jagdpanther           | PASS | ok   | ok   | ok   | ok   | PASS    |
| jagdpanther_ss        | PASS | ok   | ok   | ok   | ok   | PASS    |
| jagdpanther_vet       | PASS | ok   | ok   | ok   | ok   | PASS    |
| m4a2_76w              | PASS | ok   | ok   | ok   | ok   | PASS    |
| m4a3e8                | PASS | ok   | ok   | ok   | ok   | PASS    |
| m36b1                 | PASS | W    | ok   | ok   | ok   | PASS    |
| m4sherman (05:28)     | FAIL | ok   | ok   | ok   | ok   | FAIL    |
| m4a2 (05:28)          | FAIL | ok   | ok   | ok   | ok   | FAIL    |

PASS units: 0 plate-first, 0 thin-only, 0 pit open, 0 weak, 0 new 0.1 face hit first, gun axis +0.1 at most
(single plate; jagdpanther axis lower only through the planned 120 -> 94.7 value change).

## Ray counts per pose (strict)

Several-volume units (pieces: fury 8+8, 105 2+2, m36 3+4, jpz 1+1).

| unit / pose          | plate-first | thin-only | first<=1 new | weak         | pit open      | axis >+1 | max up |
|----------------------|-------------|-----------|--------------|--------------|---------------|----------|--------|
| fury el 0            | 0           | 0         | 0            | 0            | 0 / 480973    | 4604     | 83.8   |
| fury el -11          | 0           | 0         | 0            | 3254         | 3236 / 496575 | 4716     | 167.6  |
| fury el 16           | 19          | 19        | 24           | 13172        | 343 / 501784  | 4649     | 167.6  |
| fury el -4.25        | 0           | 0         | 0            | 311          | 309 / 480974  | 4649     | 167.6  |
| fury el 2.5          | 0           | 0         | 0            | 239          | 7 / 475783    | 4627     | 167.6  |
| fury el 9.25         | 6           | 6         | 8            | 4989         | 76 / 496573   | 4671     | 167.6  |
| 105 el 0 / -10 / -2.5| 0           | 0         | 0            | 0            | 0             | 2672-2690| 165.4  |
| 105 el 5 / 12.5      | 0           | 0         | 0            | 0            | 0             | 2672-2690| 165.4  |
| 105 el 20            | 2           | 2         | 2            | 0            | 54 / 434173   | 2690     | 165.4  |
| m36 el 0             | 0           | 0         | 0            | 0            | 0             | 1254     | 31.7   |
| m36 el -10           | 2           | 7         | 3            | 1229         | 0             | 1257     | 63.4   |
| m36 el 15            | 0           | 0         | 0            | 7908         | 856 / 413391  | 1460     | 63.4   |
| m36 el -3.75         | 0           | 7         | 0            | 879          | 0             | 1254     | 31.8   |
| m36 el 2.5           | 0           | 0         | 0            | 0            | 0             | 1254     | 31.8   |
| m36 el 8.75          | 0           | 0         | 0            | 0            | 0 / 88397     | 1464     | 63.4   |
| jpz yaw -20 el -5    | 0           | 0         | 0            | 31824        | 16651 / 488788| 5715     | 75.1   |
| jpz yaw -20 el 0     | 0           | 0         | 0            | 29496        | 12741 / 486185| 5712     | 75     |
| jpz yaw -20 el 15    | 0           | 0         | 0            | 36417        | 8447 / 493977 | 5635     | 75.1   |
| jpz yaw 0 el -5      | 0           | 0         | 0            | 70           | 1 / 499180    | 5984     | 75.1   |
| jpz yaw 0 el 0       | 0           | 0         | 0            | 372          | 5 / 506976    | 5984     | 75     |
| jpz yaw 0 el 15      | 0           | 0         | 0            | 12402        | 654 / 514775  | 5896     | 75.1   |
| jpz yaw 20 el -5     | 0           | 0         | 0            | 28859        | 14595 / 496581| 5716     | 75.1   |
| jpz yaw 20 el 0      | 0           | 0         | 0            | 27514        | 11325 / 499187| 5712     | 75     |
| jpz yaw 20 el 15     | 0           | 0         | 0            | 33247        | 6317 / 499176 | 5634     | 75.1   |

- m36_vet: every pose identical to m36. jagdpanzer_iv_l48_ss: every pose identical to jagdpanzer_iv_l48.
- m36 gun axis also LOWER on 210 rays at el 15 and el 8.75 (-31.6 each): was mantlet 76 > turret2 31.7, now
  mantlet 76 > plate_mantlet 0.1 and no floor behind it (the bore line misses the pit floor at high elevation).
- m36 thin-new at el 15: 30 pit points reached past thin faces only.
- m36 open-top: no piece lies in hole_ot_tur (contain.js, el 0 and 15); every piece is 100 % inside hole_man
  for at least 320 of 512 sample points. The plate-first rays at el -10 come from above the front.

ROTOR units (turret_rotor 44.3, blast on, no plate pieces).

| unit / pose           | weak  | pit open      | axis higher (all >+1) | max up |
|-----------------------|-------|---------------|-----------------------|--------|
| m4a1 el 0             | 0     | 0 / 327592    | 1748                  | 44.3   |
| m4a1 el -10/-3.75/2.5 | 0     | 0             | 1710                  | 44.3   |
| m4a1 el 8.75          | 0     | 0             | 1710                  | 44.3   |
| m4a1 el 15            | 200   | 2 / 436788    | 1710                  | 44.3   |
| m4sherman el 0        | 0     | 0 / 512191    | 4410                  | 44.3   |
| m4sherman el -10      | 920   | 918 / 475790  | 4469                  | 44.3   |
| m4sherman el 15       | 1856  | 61 / 491385   | 4443                  | 44.3   |
| m4sherman el -3.75    | 22    | 21 / 501789   | 4469                  | 44.3   |
| m4sherman el 2.5      | 0     | 0 / 517389    | 4454                  | 44.3   |
| m4sherman el 8.75     | 0     | 0 / 470592    | 4469                  | 44.3   |

- m4a1_eng identical to m4a1. m4a2 identical to m4sherman at all 6 poses (same cut and rotor files).
- Every bore ray reads mantlet > rotor 44.3 > turret1 69.2 (old: mantlet > turret1 69.2): the pit floor still
  reads the full front figure behind the rotor, so the rotor adds 44.3 on top.

Single-plate units: all poses 0 / 0 / 0 / 0 / 0; gun axis +0.1 (pit floor reads the front figure behind the
0.1 plate). hetzer, hetzer_ss, flammpz38, jagdpanther, _ss, _vet at 9 casemate poses; m4a2_76w, m4a3e8, m36b1
at 6 poses. Single plates of m4a3e8, m4a2_76w, m36b1, hetzer and jagdpanther lie 100 % inside the mantlet.

## Def text, values, hygiene, mesh

- Names: every def volume is in its mdl, every Polyhedron file exists, all lower case.
- Plates 0.1 with {able {blast 0}}; turret plates component turret, casemate plates component body with tags
  "mantlet_plate" "body". Fillers read the front figure on all 6 sides, blast on, first tag "fill_plate".
- Holed (own brace-matched scan, includes followed):
  - m36, m36_vet: cut turret2, plates and fillers holed - consistent.
  - m36b1: plate_mantlet holed (def 84) but the cut turret2 (def 75) is not. The plate overlaps no hole volume,
    so the flag has no effect now. W1.
  - m4a3_105: cut turret1 holed, plates and fillers (def 112-115) NOT holed while all 4 pieces lie 100 %
    inside hole_man. The old bore line had turret1 dropped by hole_man; the fillers now add 82.7. FAIL.
  - m4a3e8: turret holed, cut turret2 and plate not; plate fully inside the mantlet, rays 0. OK.
  - jagdpanther: body2 holed in jagdpanther_body.inc, plate not; rays 0. OK.
- Values: rotor 44.3, m4a2_76w 56.4, m4a3e8 and fury 83.8, m4a3_105 82.7, m36 31.7, jpz 75, hetzer 53 - all
  match BUILDPLAN. jagdpanther 94.7 = 100 x min(1, 0.7866 + 0.0016 x 100) = 100 x 0.9466 = 94.66 -> 94.7, in
  jagdpanther_body.inc:79 and jagdpanther_vet.def:85 (also read by x/jagdpanther_xx). OK.
- Hygiene (32 backup files vs mod): CRLF only, high-byte count unchanged, only intended lines changed, every
  new block has a dated owner-quote comment, no apostrophes, no backups in the mod, no old .vol changed.
  git status: modified = exactly the backup list, untracked = only the new <prefix>__*.vol files.
- Mesh (meshF.js, every new and cut volume): 0 zero-area, 0 sliver, 0 non-manifold, 0 flipped; every open
  edge is a T-junction (cut volumes 22-62 each, m4__turret1 26).
- Pre-existing, not this build: gun_breech has no mdl volume in fury, m36, m4a3_105.

## File state seen for m4sherman and m4a2 (reviewed last)

Checked 08:53 EST, unchanged since the build: m4/m4.mdl 05:28:07 (19186 B), m4/m4sherman.def 05:28:08
(14057 B), m4/m4__turret1.vol 956 B, m4/m4__turret_rotor.vol 208 B, m4a2/m4.mdl 05:28:09 (18754 B),
m4a2/m4a2.def 05:28:11 (14657 B), m4a2 vols 956 / 208 B. The open-pit re-fix had NOT landed at that time.

## Fix orders

Mod root: E:\RobZ Realism\robz realism mod 1.31.0\resource\entity\-vehicle\tank_medium\

F1  Filler and rotor stacking (fury, 105, m36, m36_vet, jpz, m4a1, m4a1_eng, m4sherman, m4a2).
    The pit floor behind each filler / rotor still reads the front figure, so the bore line gains +front
    (fury up to +167.6, 105 +165.4, m36 +63.4, jpz +75, rotor +44.3). Cut the floor away behind fillers and
    rotor (the piece takes the place of the wall) or end the cut at the piece, so the bore total is old +0.1
    at most. Files: m4a3e8_fury/m4a3e8.mdl:836 and 880-919, m4a3e8_fury.def:109-116;
    m4a3_105/m4a3_105.mdl:839, 853-861; m36/m36.mdl:738, 757-775; jagdpanzer_iv_l48/jpz4l48.mdl:623, 637-640;
    m4a1/m4a1.mdl:864, 873-876, m4a1_eng/m4a1.mdl:864, 873-876; m4/m4.mdl:896, 905; m4a2/m4.mdl:873, 882.
F2  m4a3e8_fury: pit open (3236 at el -11, 343 at el 16, 309 at -4.25, 76 at 9.25, 7 at 2.5) and plate-first
    19 at el 16 / 6 at el 9.25 (plate_mantlet, plate_mantlet2 front faces hit from the side). Shrink the
    window or turn the side-reached cells into fillers. m4a3e8.mdl:840-879, m4a3e8_fury.def:101-108.
F3  m4a3_105: add {able {holed}} to plate_mantlet, plate_mantlet2, fill_mantlet1, fill_mantlet2 (def 112-115),
    as turret1 is holed and all pieces are inside hole_man. Then fix el 20: plate-first 2, pit open 54
    (m4a3_105.mdl:843-861).
F4  m36, m36_vet: el 15 pit open 856, weak 7908, 30 thin-only pit points; el -10 plate-first 2, thin-only 7,
    weak 1229; el -3.75 thin-only 7, weak 879; bore line 31.6 weaker on 210 rays at el 8.75 and 15. Extend the
    pit floor / pieces to cover the high-elevation bore line and the -10 view from above the front.
    m36/m36.mdl:738-775, m36.def:138-144, m36_vet.def:138-144.
F5  jagdpanzer_iv_l48, _ss: the window fits traverse 0 only. At yaw +-20 pit open 6317-16651 per pose and weak
    27514-36417 (front path body1 60 > plate 0.1 where it was body5 75 > body1 60). Re-fit over traverse
    -20..20 x elevation -5..15 (ADDED (5)). jpz4l48.mdl:623-640, jagdpanzer_iv_l48.def:15-17,
    jagdpanzer_iv_l48_ss.def:15-17.
F6  m4a1, m4a1_eng: el 15 pit open 2, weak 200 (pit reached from below / side). m4a1.mdl:864 (both folders).
F7  m4sherman, m4a2 (state 05:28): el -10 pit open 918 / weak 920, el 15 pit open 61 / weak 1856, el -3.75
    pit open 21 / weak 22. The builder re-fix is pending; re-review when it lands. m4/m4.mdl:896, 905;
    m4a2/m4.mdl:873, 882; m4sherman.def:73; m4a2.def:72.

## Warnings (no fix needed for PASS)

W1  m36b1 (m4a3_75/m36b1.def:84): plate holed while the cut turret2 (def 75) is not. No hole overlap today;
    make them match so a later hole change cannot split them.
W2  Single-plate units read +0.1 on the bore line (pit floor reads the front figure behind the 0.1 plate),
    as review-mant-H W1.
W3  Wreck folders keep the uncut turret (builder list); not part of this review.

Nothing here was run in the game. Every ray and value result is offline; confirm in game before calling done.

## Re-review after F1-F7 / W1 - 2026-12-11 09:20-09:45 EST

Read only, own runs (fixed dumpF.js with includes, full sphere 2600 dirs, 60 targets, 200 pit points).
Nothing run in the game, no mod file changed, no stash / reset / checkout.

| check                                              | result | counts                                         |
|----------------------------------------------------|--------|------------------------------------------------|
| (a) m36b1 plate holed removed (m36b1.def:85)       | PASS   | strict plate-first 0, thin-only 0, weak 0,     |
|                                                    |        | pit open 0 at 6 poses; gun axis +0.1           |
| (b) 10 restored defs + mdl + includes equal HEAD   | PASS   | 18 files equal backups and HEAD, 0 F vols left |
| (b) no reference to the 41 moved vol files         | PASS   | 0 hits in mdl / def / inc / set / ext          |
| (c) spot re-run m4a3e8 (6 poses)                   | PASS   | 0 / 0 / 0 / 0, axis +0.1                       |
| (c) spot re-run jagdpanther_vet (9 casemate poses) | PASS   | 0 / 0 / 0 / 0, axis lower (94.7 value only)    |

(a) m36b1, m4a3_75\m36b1.def (mtime 09:15:25):
- Diff vs backup: only lines 83-85 added (2 dated owner-quote comments, 1 volume line). CRLF 254/254, high
  bytes 0 -> 0, no apostrophes. The plate line keeps {able {blast 0}}, thickness 0.1, component turret.
- Re-dump: only change among 25 volumes is plate_mantlet holed true -> false. Holed now turret1, body1 only.
- The plate lies 100 % inside the mantlet and 0 % inside any hole volume at el -10, 0 and 15, so the hole
  logic never reaches it: crew rays through the hole spans are unchanged [I] (no crew-target ray run).
- 17952 in the builder table = 2992 x 6 poses of the loose first-face-1mm-or-less count of the first run;
  strict plate-first was 0 already in the first review. The loose count is now 0 as well.
- Mesh unchanged: 0 zero-area, T-junction open edges only.

(b) Restores (git in E:\RobZ Realism, read only):
- git status shows no change and no untracked file in tank_medium\m4, m4a1, m4a1_eng, m4a3e8_fury, m4a3_105,
  m36, jagdpanzer_iv_l48. In m4a2 only the m4a2_76w build remains (m4a2_76.mdl, m4a2_76w.def, 2 vols), as
  intended; m4.mdl and m4a2.def there are clean.
- The 18 restored mdl / def files are byte-equal to backups\mantlet\F (cmp). Includes used by the 10 defs
  (/properties/robz/volumes.inc, selection/robz_selbox_vehicle_off.inc, selection/vehicle.inc, tank.ext,
  jagdpanzer_iv_l48_body.inc) are clean against HEAD.
- 41 vol files sit in E:\arsenal-tmp\wave28\MANTL\build-F\restored\<rel>; none of their names (jpz4l48__,
  m36__, m4__turret*, m4a1__turret*, m4a3e8__fill / plate_mantlet2-8 / turret, m4a3_105__, turret_rotor) is
  referenced anywhere in the mod (git grep --untracked). fill_mantlet hits are other groups (su152, pz6bh, p40,
  pz2l, pz38t), not group F.

Group F now: built and PASS = hetzer, hetzer_ss, flammpz38, jagdpanther, _ss, _vet, m4a2_76w, m4a3e8, m36b1.
Restored to HEAD (no plate) = m4sherman, m4a2, m4a1, m4a1_eng, m4a3e8_fury, m4a3_105, m36, m36_vet,
jagdpanzer_iv_l48, _ss. F1-F7 closed by restore; W1 closed. W2 (+0.1 on the bore) and W3 (wrecks) stand.
Logs: review-F\logs\*.re.log, outF\m36b1.json, m4a3e8.json, jagdpanther_vet.json.

# Mantlet first lot - independent alignment review (2026-12-11)

Reviewer: second agent, read-only. Nothing in the mod was changed. Nothing was run in the game.
Own code in `E:\arsenal-tmp\wave28\MANTB\review\` (geo.js own ray/mesh code, dump.js, review.js, analyze.js,
sealan.js, band.js, meshclose.js); raw results in `review\out\*.json`, logs `runA/B/C.log`, `an*.log`.

Method, short:
- Scenes loaded once from the mod as it is now (mdl + vol + def through the repo loader), cached to JSON.
- Engine trace rules copied: one hit per volume, entry face side decides the slot, 1e-4 crossing merge
  (eTraceVolume.cpp:1243-1333), hole spans (eRayTrace.cpp:432-466), `ram` left out (bullets never see it).
- Gun_rot turned about its own Z to 0, min and max elevation (def `{limits}` if set, else mdl limits).
- Exposure: 100 targets spread over the plate surface x 10313 Fibonacci directions (about 2 degree spacing),
  rays from 30 m out. "Plate first" = the first volume the ray enters is plate_mantlet.
- Pit closure: grid points inside the OLD turret (backup .vol) but in no new solid; 2600 directions to each.
- 1 unit = 50 mm.

## 1. Verdict per unit

| unit              | 1 fit  | 2 plate first 0/min/max | 3 marg | 4 seal | 5    | 6    | 7 value | 8,9  | verdict |
| ----------------- | ------ | ----------------------- | ------ | ------ | ---- | ---- | ------- | ---- | ------- |
| staghound_mk3     | PASS   | PASS 0 / 0 / 0          | PASS   | -      | PASS*| PASS | note    | PASS | PASS    |
| mk6               | PASS   | PASS 0 / 0 / 0          | PASS   | -      | PASS*| PASS | PASS    | PASS | PASS    |
| mk6_42            | PASS   | PASS 0 / 0 / 0          | PASS   | -      | PASS*| PASS | PASS    | PASS | PASS    |
| crusaderaa2       | PASS   | PASS 0 / 0 / 0          | PASS   | -      | PASS | PASS | OWNER   | PASS | PASS geo|
| pz3e              | PASS   | PASS 0 / 0 / 0          | PASS   | FAIL   | PASS | PASS | PASS    | PASS | FAIL    |
| churchill_mk_ix   | PASS 0 | FAIL 0 / 10173 / 5850   | FAIL   | -      | FAIL | PASS | PASS    | PASS | FAIL    |
| churchill_mk_v_cs | PASS 0 | FAIL 0 / 10264 / 5889   | FAIL   | -      | FAIL | PASS | PASS    | PASS | FAIL    |
| mk4               | PASS 0 | FAIL 0 / 10258 / 5929   | FAIL   | -      | FAIL | PASS | flag    | PASS | FAIL    |
| mk4_42            | PASS 0 | FAIL 0 / 1741 / 883 (s) | FAIL   | -      | FAIL | PASS | flag    | PASS | FAIL    |
| crusaderi         | PASS 0 | FAIL 0 / 6456 / 12800   | FAIL   | -      | FAIL | PASS | PASS    | PASS | FAIL    |
| crusaderics       | PASS 0 | FAIL 0 / 2194 / 15073   | FAIL   | -      | FAIL | PASS | PASS    | PASS | FAIL    |
| crusaderii        | PASS 0 | FAIL 0 / 6456 / 12800   | FAIL   | -      | FAIL | PASS | PASS    | PASS | FAIL    |

Exposure figures = rays whose first hit is plate_mantlet, out of about 1.03 - 1.16 million rays per pose
((s) = mk4_42 and mk6_42 ran at 2600 directions x 60 targets; their geometry equals mk4 / mk6).
`PASS 0` = passes at gun elevation 0 only. `*` = see 5 (the back wall reads turret bottom).

The split is by bone: where the mantlet sits on the `turret` bone (staghound_mk3, mk6, mk6_42, crusaderaa2) or
the plate is fully behind a seal (pz3e), the plate is never hit first. Where the mantlet sits on `gun_rot` and the
plate on `turret` (Churchill IX / V CS, Mk IV, Crusader I / I CS / II), the plate is covered at 0 degrees only; as
soon as the gun lifts or dips, the mantlet swings away from the cut and the plate front face is hit first. The
builder's own test ran at 0 degrees only, so it did not see this.

Bone chains (check 2): plate on `turret<body<basis` on all 12; mantlet on `turret<body<basis` (staghound_mk3,
mk6, mk6_42, crusaderaa2) or `gun_rot<turret<body<basis` (the rest). Same traverse chain everywhere, so turret
traverse does not matter. Elevation limits used: staghound -6/15 (def), mk6 -10/10, Churchill and Mk IV -10/15,
Crusader I / II -10/10, Crusader I CS -5/16, crusaderaa2 -15/65, pz3e -8/22 (mdl).

## 2. Check details

### 2.1 Fit (check 1)

Grid of 26^3 points around the plate (cell 12.7 mm), old turret = backup or the file the copy came from.

| unit group               | plate in new | plate out of old | new out of old | removed | filled by plate |
| ------------------------ | ------------ | ---------------- | -------------- | ------- | --------------- |
| staghound_mk3, mk6(_42)  | 0            | 0                | 0              | 825     | 550             |
| Churchill IX/V CS, Mk IV | 0            | 0                | 0              | 2880    | 576             |
| Crusader I, I CS, II     | 0            | 0                | 0              | 1131    | 350             |
| crusaderaa2              | 0            | 0                | 0              | 541     | 388             |
| pz3e                     | 0            | 0                | 0 (seal: 860)  | 2120    | 560             |

No overlap, nothing sticks out of the old outline (the pz3e seal lies outside the old turret: it fills the
old gap between the mantled and the turret face; by design, but see 2.4).

Pit closure (points in the old turret that are in no new solid, rays from outside that reach them unhit):

| unit                        | pose 0                            | min elevation         | max elevation           |
| --------------------------- | --------------------------------- | --------------------- | ----------------------- |
| staghound_mk3, mk6(_42)     | 0 points                          | 0                     | 0                       |
| crusaderaa2, pz3e           | 0 open                            | 0 open                | 0 open                  |
| Churchill IX / V CS / Mk IV | 57.9k open rays, 0 worse than old | 66k open, 14.2k worse | 70.8k open, 16.0k worse |
| Crusader I / II             | 2.4k open, 0 worse                | 6.8k open, 2.7k worse | 5.4k open, 2.7k worse   |
| Crusader I CS               | 2.4k open, 0 worse                | 3.5k open, 0.6k worse | (as Crusader I)         |

"Open" = a void between the cut and the mantlet (Churchill box x 18.40..20.13, z 33.38..45.53 units). At 0
degrees every such ray then meets the mantlet or the turret front, same as before. At elevation the void leads
to the plate front face: "worse" = the old geometry met turret front 152.4 / 82.7 / 20 / 31.75, the new meets
plate 0.1 first.

Mesh (check 5): new turret meshes have open edges (staghound 54, Churchill 24, Crusader 60, AA II 42, pz3e 22,
seal 6), all T-junctions from the cut: point-in-solid parity on 9 directions agrees on 3000/3000 random points
for every mesh, so no real hole. Winding is the same on every face and the same as the old files. No flipped
face. Degenerate: one triangle, tri 32 of `btr/staghound_mk3/turret_75.vol` and the byte-identical
`tank_medium/mk6/crusader_mk6__turret.vol` (height 0.0012 u = 0.06 mm, area 0, side 1). Zero area, no ray can
cross it; harmless, remove when the file is next touched. No ray in any unit passes only slivers before the plate
on staghound / mk6 / crusaderaa2 (0); the "sliver" counts on the other units are grazing edge hits only.

### 2.2 Exposure (check 2), failing units

| unit                  | pose | plate first | attack dirs (elev)  | after the 0.1 plate         | old first  |
| --------------------- | ---- | ----------- | ------------------- | --------------------------- | ---------- |
| churchill_mk_ix       | -10  | 10173       | -32..43, az +-77    | top 20 (80 %), front 152.4  | front 152.4|
| churchill_mk_ix       | 15   | 5850        | -9..40, az +-77     | front 152.4 / top 20        | front 152.4|
| churchill_mk_v_cs     | -10  | 10264       | as above            | bottom 26.6 / front 82.7    | front 82.7 |
| mk4, mk4_42           | -10  | 10258       | as above            | bottom 26.6 / front 82.7    | front 82.7 |
| crusaderi, crusaderii | -10  | 6456        | -22..83, az +-86    | top 9 (12) / front 20 (31.75)| front     |
| crusaderi, crusaderii | 10   | 12800       | -31..51             | front / top 9 (12)          | front      |
| crusaderics           | -5   | 2194        | -22..80             | front 20 / top 9            | front 20   |
| crusaderics           | 16   | 15073       | not sampled         | not sampled                 | front 20   |

Exposed points cover the whole plate front face (Churchill: 90 of 400 surface targets at -10, 62 at 15, spread
over the full 629 x 560 mm; Crusader I: 311 of 397 at -10). It is not an edge band that a small trim would fix.
Why it matters: tank.inc:370-371 sends a pierced `plate_mantlet` into the turret damage rows (tag `turret`), so
each such ray is a turret hit through 0.1 mm plus 9 - 26.6 mm, where it used to need 20 - 152.4 mm.

### 2.3 Margins along the gun axis (check 3), mm, left / right / top / bottom

| unit             | pose 0                | min elevation                | max elevation              |
| ---------------- | --------------------- | ---------------------------- | -------------------------- |
| staghound_mk3    | 35 / 35 / 27.5 / 27.5 | -6: 32.5/32.5/35/20          | 15: 27.5/27.5/17.5/40      |
| mk6, mk6_42      | 35 / 35 / 27.5 / 27.5 | -10: 27.5/27.5/40/17.5       | 10: 32.5/30/22.5/35        |
| crusaderaa2      | 37.5/37.5/42.5/32.5   | -15: 40/40/52.5/25           | 65: 32.5/30/62.5/2.5       |
| pz3e             | 37.5/37.5/37.5/35     | -8: 37.5/37.5/45/27.5        | 22: 37.5/37.5/20/65        |
| Churchill, Mk IV | top 0, bottom -2.5    | -10: top -35, bot +40        | 15: top +62.5, bot -50     |
| Crusader I / II  | 0 / 0 / 0 / 0 (flush) | -10: -52.5/-52.5/-192.5/-25  | 10: -312.5/-312.5/-25/-215 |
| Crusader I CS    | 0 / 0 / 0 / 0         | -5: -17.5/-17.5/-192.5/-12.5 | 16: -342.5/-340/-40/-212.5 |

Negative = plate edge outside the mantlet silhouette. Plate cells outside the silhouette: Churchill 224 / 3136
/ 4480 of 56k (0.4 / 5.6 / 8.1 %), Crusader I 0 / 965 / 1626 of 21k. The Churchill side figures (-562.5) come
from rows where the mantlet ends before the plate; the cell share is the better figure. crusaderaa2 bottom at 65
degrees is 2.5 mm but the plate is still never hit first (turret front covers it).

### 2.4 pz3e seal_mantlet (check 4): FAIL

Seal front face (slot 1, 0.1) is the first face hit on 1 / 26345 / 8333 rays at 0 / -8 / 22 degrees (of about
1.0 million rays at the seal). From the own sample (60 targets x 2600 dirs):

| pose | seal 0.1 first | from elev | then (count)                                       | worse |
| ---- | -------------- | --------- | -------------------------------------------------- | ----- |
| -8   | 3372           | -60..88   | turret front 30 (1541), plate 0.1 + bottom 10 (571) | 571   |
| 22   | 1892           | -60..71   | plate 0.1 + bottom 10 (971), turret front 30 (406)  | 971   |

Old first hit on the same rays: turret front 30. So at -8 (mostly from above) and 22 the seal front is a 10.2 mm
path where the old turret had 30. The seal carries tag `turret`, so a pierce is a turret hit. Not a free kill
from every direction (most rays still meet turret front 30 next), but a weak spot of 10.2 mm: fix needed.

### 2.5 What a shell meets after mantlet + plate (check 5)

Along the gun axis, through the plate: staghound turret bottom 0.1, mk6 turret bottom 9, crusaderaa2 bottom 9
(some front 30), pz3e bottom 10, Churchill IX top 20, Churchill V CS / Mk IV bottom 26.6, Crusader I / I CS top 9,
Crusader II top 12. The pit back wall faces carry different side ids on each file, so the "real turret slot" read
behind the plate differs per unit (0.1 to 26.6). Harmless where the plate is never first (the mantlet carries the
front), but it is what the failing units read after the 0.1 plate (2.2). Advisory: pick one slot for all back
walls (front = old behaviour on a stray ray; bottom/top = mantlet-only figure).

### 2.6 Blast (check 6): PASS

- All 12 defs: `{volume "plate_mantlet" {tags "turret" "mantlet_plate"} {component "turret"} {thickness 0.1}
  {able {blast 0}}}`; pz3e seal `{thickness 30 {front 0.1}} {able {blast 0}}`. Read back as blast off on all.
- Engine: eBitsetIO.h `{name bool}` sets or clears that one bit; defaults (eGameEntityVolume.cpp:70-73) keep
  bullet, visible, obstacle on. Blast wave CollectTargets (edamageblastwave.cpp:270-300) and IsReached
  (:213-226) skip non-blast volumes; Start (:134-199) traces only through targets, so the plate neither takes
  nor shields blast. Shells still hit it (all ray results above).
- Mod scripts: only set/interaction_entity/tank.inc names it (:301-302 no shatter roll on `mantlet_plate`,
  :370-371 alert when the turret tag is missing). Nothing in set/script/properties tests `able`/blast; the
  near-miss rule and safety pools are blast-side and never see the plate. tools/armorsim/blast.js:132-157
  models the same.

### 2.7 Values and cast (check 7)

Rule A1 cast: V = N x min(1, 0.7866 + 0.0016 N). 50.8 -> 44.1, 49 -> 42.4, 89 -> 82.7, 88.9 -> 82.6.

| unit              | built        | plan        | verdict                                                     |
| ----------------- | ------------ | ----------- | ----------------------------------------------------------- |
| staghound_mk3     | 50.8         | 44.1 cast   | 50.8 rolled right [I] (a)                                   |
| mk6, mk6_42       | 50.8 (b)     | 44.1 cast   | 50.8 right (a); plan premise "same as crusaderaa2" wrong    |
| crusaderaa2       | 30           | 44.1 kept   | OWNER CALL (c)                                              |
| churchill_mk_v_cs | 82.7         | 82.7 / 82.6 | 82.7 right (d)                                              |
| crusaderii        | 42.4         | 42.4        | right: 49 cast; Crusader mantlets already cast (39 -> 33.1) |
| churchill_mk_ix   | 152.4        | 152.4       | right (factor 1)                                            |
| pz3e              | 30 rolled    | 30          | right, two sources                                          |
| mk4, mk4_42       | 89 kept      | 89          | kept by order; flag (e)                                     |
| crusaderi, ics    | 33.1         | 33.1        | right                                                       |

(a) GoH crusader_mk3.ext turret7 front 31.75 + 19.05 = 50.8 with no CastSteel; the 88.9 cast mantlet has no
    volume in the mod; staghound_mk3 own turret front is 50.8 uncast. The plan 44.1 assumed cast.
(b) mantlet 50.8 on front/top/sides/bottom, rear 19.05; turret front 0.1 -> 50.8, same as staghound_mk3.
(c) 30 is better supported (front 25 - 30 in two sources, equal to its own turret front 30; GoH 50.8 cast has no
    historical source) but it is a value change the plan did not approve: decision list line 89 says 30 [I],
    section 4 (line 705) says no change. Owner: keep 30 or revert to 44.1.
(d) the mod writes nominal 89 x 0.9290 on 19 parts, its turret front included; 82.6 would need 88.9.
(e) Mk IV turret is byte-identical to the V CS cast turret; V CS mantlet reads 82.7 cast, Mk IV 89 uncast.

Same part, same figure: Crusader III front (staghound_mk3, mk6, mk6_42) 50.8 on all three - consistent.
Churchill 89 cast mantlet: 82.7 on V CS, 89 on Mk IV / Mk IV 42 - not consistent (owner flag above).

### 2.8 Sister files (check 8): PASS

Grep of mod entity/ and the vanilla paks: the new files (crusader_mk6__turret.vol, crusaderaa__turret.vol,
pz3e__turret.vol, pz3e__seal_mantlet.vol, the plate .vol files) and the changed turret files are referenced only
by the 12 units' mdls. Vanilla churchill_mk_vii.mdl, mk4.mdl, pz3f.mdl (pz3f/turret.vol unchanged, md5 2608255b),
and pz3f / pz3f_ger2 defs do not use them. crusaderi/turret.vol is shared only by crusaderi / ics / ii (all have
plates).

### 2.9 Wrecks (check 9): PASS

Every wreck uses its own turret file, byte-identical to the OLD (uncut) file, no plate:
staghound_mk3_xx turret_75.vol and mk6_xx turret_live.vol = 8c5c1f30 (old staghound); crusaderi/ics/ii_xx
turret.vol = bc84ba75 (old Crusader); mkiv_xx and churchill_mk_v_cs_xx = 122a8a7c (old Churchill); crusaderaa_xx
turret_live.vol own (ba5ff780); pz3e_xx turret_live.vol = 2608255b; churchill_mk_vii_xx_fit_churchill_mk_ix uses
the vanilla folder turret.vol. The _x mdls (crusaderaa_x, crusaderi/ics/ii_x, crusader_mk6_x,
churchill_mk_vii_x_fit_churchill_mk_ix) hold no turret polyhedron.

### 2.10 After sheets (check 10)

Viewed churchill_mk_ix, crusaderi, pz3e (and listed all 12 in `after\`). The sheets have FRONT / LEFT / TOP /
REAR / RIGHT / BOTTOM only, no top-front view, and are drawn at gun elevation 0. At 0 they agree with the ray
check: plate_mantlet shows as interior part (dashed, 0.1) behind the mantlet, nowhere drawn as an outer face;
pz3e seal shows 30 on its outer faces. They cannot show the elevation failures.

## 3. Required fixes (ranked)

1. Gun_rot units - plate exposed at any elevation other than 0 (churchill_mk_ix, churchill_mk_v_cs, mk4, mk4_42,
   crusaderi, crusaderics, crusaderii). Files: tank_heavy/churchill_mk_vii/churchill_mk_ix.mdl and
   churchill_mk_v_cs.mdl (plate box), tank_medium/mk4/mkiv.mdl (box), tank_medium/crusaderi/crusaderi.mdl,
   crusaderics.mdl, crusaderii.mdl (plate_mantlet.vol), and the cut turrets churchill_mk_ix__turret.vol,
   churchill_mk_v_cs__turret.vol, mkiv__turret.vol, crusaderi/turret.vol. Proposed:
   a. Put volume plate_mantlet under bone gun_rot (same world place at 0 degrees, where it is never hit first),
      so it swings with the mantlet; and
   b. Give every new pit face of those turret .vol files side 1 (front), so a ray through the gap reads the old
      turret front (152.4 / 82.7 / 20 / 31.75) instead of top 9-20 / bottom 26.6.
   Other way: make the cut only as big as the region the mantlet covers at every elevation (plate stays on the
   turret). Either way re-run `node review.js <unit>` at 0 / min / max; pass = 0 plate-first rays and 0 pit
   rays worse than old.
2. pz3e seal_mantlet front 0.1 (tank_medium/pz3f/pz3e__seal_mantlet.vol + pz3e.def:70): reachable at -8 (from
   above) and 22, path 10.2 mm vs old 30 on 571 / 971 sample rays. Re-side the seal so its 0.1 slot only covers
   faces the mantled hides at -8..22 (exposed rim faces to a 30 slot), or reshape it into the mantled sweep.
   Re-run sealan.js; pass = 0 seal-front-first rays.
3. Owner call: crusaderaa2 mantlet 30 (built) vs 44.1 (plan, no change). Mk IV 89 vs V CS 82.7 for the same cast
   turret (kept by order).
4. Advisory: one slot for pit back walls (2.5); remove zero-area tri 32 from staghound turret_75.vol /
   crusader_mk6__turret.vol when next touched.

## 4. Not checked

- Nothing run in the game; all from geometry and code.
- Hole rule for crusaderaa2 modelled from eRayTrace.cpp only.
- Directions sampled at about 2 degrees; a sub-2-degree gap could hide between samples on the passing units
  (margins of 17.5 mm and more on all but crusaderaa2 at 65 degrees, 2.5 mm, make that unlikely).
- Elevations between the three poses not sampled; failures at both ends make the middle irrelevant for the
  failing units; the passing units have the mantlet on the turret bone (does not move).


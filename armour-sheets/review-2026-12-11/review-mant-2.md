# Mantlet first lot - re-review after order 4 (2026-12-11)

Reviewer: independent second agent, read-only. No mod file changed, nothing committed. Nothing run in the game:
every result below is from geometry, def text and diffs. In-game effect stays [T].
Scratch and own code: `E:\arsenal-tmp\wave28\MANTB\review2\` (copied from the first review `MANTB\review\`, NOT
the builder's `rev2\` copy, whose review.js was edited). New here: pitwall.js (cut walls, side gaps, 1-degree
sweep), seal2.js (pz3e seal sweep), info2.js, pwdiag.js. Logs: fixed-run1..6.log, pw-*.log, pj-*.log, seal2.log.

## 0. Checker fault (REVIEW.md ADDED 4): checked, re-run

- dump.js replaced by the fixed copy (`MANTL\build-A\review\dump.js`, brace-matched volume blocks) with the
  first-lot OLD table put back. Old caches kept as `cache-faulty\`, old logs `faulty-run*.log`, `pw-faulty\`.
- Holed sets, old vs fixed dump: identical on all 12 units. Only crusaderaa2 has holed volumes (body1, turret)
  and hole volumes (hole_ot_tur, hole_ot_ring); its `{able {holed}}` sits on the volume line, so the old reader
  caught it. Blast-off sets identical too (plate_mantlet on all 12, seal_mantlet on pz3e).
- Every ray check below was re-run on the fixed dump, gun at 0 / min / max (plus sweeps). Old and new counts:

| unit              | poses      | rays/pose | plate first faulty -> fixed | pit open faulty -> fixed   |
| ----------------- | ---------- | --------- | --------------------------- | -------------------------- |
| churchill_mk_ix   | 0 -10 15   | 1650080   | 0 0 0 -> 0 0 0              | 0 0 0 -> 0 0 0             |
| churchill_mk_v_cs | 0 -10 15   | 1650080   | 0 0 0 -> 0 0 0              | 0 0 0 -> 0 0 0             |
| mk4, mk4_42       | 0 -10 15   | 1650080   | 0 0 0 -> 0 0 0              | 0 0 0 -> 0 0 0             |
| crusaderi, ii     | 0 -10 10   | 1660393   | 0 0 0 -> 0 0 0              | 0 0 0 -> 0 0 0             |
| crusaderics       | 0 -5 16    | 1660393   | 0 0 0 -> 0 0 0              | 0 0 0 -> 0 0 0 (of 31200)  |
| pz3e              | 0 -8 22    | 1650080   | 0 0 0 -> 0 0 0              | 0 0 0 -> 0 0 0             |
| staghound_mk3     | 0 -6 15    | 1753210   | 0 0 0 -> 0 0 0              | 0 0 0 -> 0 0 0             |
| mk6, mk6_42       | 0 -10 10   | 1753210   | 0 0 0 -> 0 0 0              | 0 0 0 -> 0 0 0             |
| crusaderaa2       | 0 -15 65   | 1701645   | 0 0 0 -> 0 0 0              | 0 0 0 -> 0 0 0             |

pz3e seal 0.1 face first: 0 0 0 -> 0 0 0. No count changed: the fault did not touch this lot.

## 1. Verdict per unit

| unit              | 1 rays 0/min/max | 1b sweep, cut walls | 2 def text | 3 values     | 4 hygiene | verdict |
| ----------------- | ---------------- | ------------------- | ---------- | ------------ | --------- | ------- |
| churchill_mk_ix   | PASS 0/0/0       | PASS 26 poses       | PASS       | PASS 152.4   | PASS      | PASS    |
| churchill_mk_v_cs | PASS 0/0/0       | PASS 26 poses       | PASS       | PASS 82.7    | PASS      | PASS    |
| mk4               | PASS 0/0/0       | PASS (= v_cs bytes) | PASS       | PASS 82.7    | PASS      | PASS    |
| mk4_42            | PASS 0/0/0       | PASS (= v_cs bytes) | PASS       | PASS 82.7    | PASS      | PASS    |
| crusaderi         | PASS 0/0/0       | PASS 21 poses       | PASS       | PASS 33.1    | PASS      | PASS    |
| crusaderics       | PASS 0/0/0       | PASS 22 poses       | PASS       | PASS 33.1    | PASS      | PASS    |
| crusaderii        | PASS 0/0/0       | PASS (= crusaderi)  | PASS       | PASS 42.4    | PASS      | PASS    |
| pz3e              | PASS 0/0/0       | PASS 31 poses       | PASS       | PASS 30      | PASS      | PASS    |
| staghound_mk3     | PASS 0/0/0       | PASS 3 poses        | PASS       | PASS 50.8    | PASS      | PASS    |
| mk6               | PASS 0/0/0       | (mantlet on turret) | PASS       | PASS 50.8    | PASS      | PASS    |
| mk6_42            | PASS 0/0/0       | (mantlet on turret) | PASS       | PASS 50.8    | PASS      | PASS    |
| crusaderaa2       | PASS 0/0/0       | PASS 4 poses        | PASS       | OWNER (30)   | PASS      | PASS geo|

All 8 earlier failures are fixed. Nothing FAILs. Two advisories in section 5.

## 2. The 8 earlier failures, re-tested at min and max (and every degree between)

Check 1 (review.js, 10313 directions x 160 plate targets, rays from 30 m): plate first = 0 at every pose above.
Plate cells outside the mantlet silhouette along the gun axis = 0 at every pose (first review: Churchill 224 /
3136 / 4480, Crusader I 0 / 965 / 1626).

Margins along the gun axis, mm (left / right / top / bottom; first review had negatives):

| unit             | 0                     | min                    | max                    |
| ---------------- | --------------------- | ---------------------- | ---------------------- |
| Churchill, Mk IV | 0 / 0 / 112.5 / 112.5 | -10: 0 / 0 / 75 / 150  | 15: 0 / 0 / 170 / 62.5 |
| Crusader I / II  | 25 / 25 / 40 / 30     | -10: 17.5/17.5/55/12.5 | 10: 20 / 20 / 22.5 / 45|
| Crusader I CS    | 25 / 25 / 40 / 30     | -5: 22.5/22.5/47.5/20  | 16: 15 / 15 / 10 / 57.5|
| pz3e             | 37.5/37.5/37.5/35     | -8: 37.5/37.5/45/27.5  | 22: 37.5/37.5/20/65    |

Churchill / Mk IV left and right are 0: the plate is exactly as wide as the mantlet (gun_rot turns about the
lateral axis, so the sides do not move with elevation). The plate sides sit against the cut side walls, which
read front; see 1b.

Check 1b (pitwall.js, own, new): targets on the NEW turret faces (cut walls, found by not lying on any old
turret face) + plate + seal, 2600 directions x 60 targets, first-hit rule. Gun swept in 1-degree steps over the
full limits (Churchill / Mk IV -10..15, Crusader I -10..10, I CS -5..16, pz3e -8..22). Counted: plate first,
seal 0.1 face first, turret entered first through a cut wall, any first face <= 1 mm, and "worse" = first face
thinner than what the old (uncut) geometry met first on the same ray.

| unit              | poses | rays      | plate 1st | 0.1 1st | via cut wall (reads)   | worse |
| ----------------- | ----- | --------- | --------- | ------- | ---------------------- | ----- |
| churchill_mk_ix   | 26    | 3799432   | 0         | 0       | up to 334/pose, front 152.4 | 0 |
| churchill_mk_v_cs | 26    | 3801130   | 0         | 0       | up to 340/pose, front 82.7  | 0 |
| crusaderi         | 21    | 2844200   | 0         | 0       | 3 at -10, front 20     | 0     |
| crusaderics       | 22    | 2990139   | 0         | 0       | 0                      | 0     |
| pz3e              | 31    | 5999560   | 0         | 0       | 0                      | 0     |
| crusaderaa2       | 4     | 442698    | 0         | 0       | 0                      | 0     |
| staghound_mk3     | 3     | 431760    | 0         | 0       | 0                      | 0     |

Side gaps beside the trimmed windows with the gun off level: the only rays that get past the mantlet into the
cut meet a cut side wall first, and it reads the old turret front (152.4 / 82.7 / 20). None reaches the plate
or a back wall first. Grazing rays: a ray that passes exactly through a shared edge or vertex gives an odd
crossing count (3 - 25 per pose); those were re-traced with 4 shifted copies (1e-3 u): 0 met a 0.1 face first.
(An earlier pitwall pass that did not drop them showed 17 / 3 "plate first" on crusaderaa2 / crusaderi: all of
them were this edge artifact, origin read as inside the plate, n = 1 crossing.)

## 3. pz3e seal_mantlet (order 4): PASS

- Def (pz3e.def:71): `{volume "seal_mantlet" {tags "turret"} {component "turret"} {thickness 30 {front 0.1}}
  {able {blast 0}}}`. Blast is off: read back by the fixed dump. With blast off the blast wave neither picks the
  seal as a target nor reads it (first review 2.6, edamageblastwave.cpp:213-300), so it is never read by a blast,
  alone or otherwise. Same for plate_mantlet on all 12.
- mdl (pz3e.mdl:741-745): Polyhedron pz3e__seal_mantlet.vol, Bone gun_rot. 12 tris, side 1 (0.1) on 2 tris
  only, min triangle height 1.476 u, closed (0 open edges), no zero-area face; the other five slots read 30.
- Can the 0.1 face be hit first? No. review.js: 0 of 1629454 seal rays per pose at 0 / -8 / 22.
  seal2.js, every degree -8..22 (31 poses, 60 targets x 2600 dirs): seal first on 24533 (-8) to 3264 (18) rays
  per pose, 0.1 face first 0 at every pose, 0 rays thinner than the old first hit.
- Along the gun axis a shell reads mantled 30 > seal 0.1 > plate 0.1 > turret bottom 10 (or turret front 30):
  the seal 0.1 is only met behind the mantled.

## 4. Text, values, hygiene

- Order-4 text diff vs git HEAD (first lot committed in 809495198) = the intended lines only: comment lines,
  Box height 12.5855 -> 8.0855 in churchill_mk_ix.mdl:869, churchill_mk_v_cs.mdl:840, mkiv.mdl:826 (position kept,
  trimmed 2.25 u = 112.5 mm top and bottom, matches the cut z -7.2261..0.8594), armor_mantlet 89 -> 82.7 in
  mk4.def:84 and mk4_42.def:84, seal Bone turret -> gun_rot in pz3e.mdl:743. Binary: the 3 Churchill / Mk IV
  turret .vol, crusaderi/turret.vol, crusaderi/plate_mantlet.vol, pz3e__seal_mantlet.vol, staghound turret_75.vol,
  crusader_mk6__turret.vol. churchill_mk_v_cs__turret.vol = mkiv__turret.vol (md5 048da3d8);
  turret_75.vol = crusader_mk6__turret.vol (md5 9ba23b68).
- Values: mk4 / mk4_42 82.7 = A1 on nominal 89: 89 x min(1, 0.7866 + 0.0016 x 89) = 89 x 0.9290 = 82.68 ->
  82.7, comment states the cast rule and the owner quotes. Same as churchill_mk_v_cs mantlet 82.7 (first-review
  flag (e) closed). staghound_mk3 / mk6 / mk6_42 50.8, Crusader 33.1 / 42.4, Churchill IX 152.4, pz3e 30
  unchanged by order 4. Unchanged values vs the backups `backups\modelfix\mant\`: only the lines listed above
  plus the first-lot lines the first review passed.
- Volume names: plate_mantlet and seal_mantlet in def and mdl, lower case, both directions. plate thickness 0.1
  with `{able {blast 0}}` and component turret on all 12 defs.
- Meshes (deg 0): no triangle under 0.01 u height in any new / changed vol; staghound and mk6 turret now 89 tris,
  min height 0.0123 u (the zero-area tri 32 is gone). Open edges = T-junctions from the cut, as in the first review.
- Hygiene: every changed def / mdl is CRLF on every line (line counts = CR counts), no apostrophes in added lines,
  each added comment dated 2026-12-11 with the owner quote. No backup or undo file in the 7 unit folders; backups
  are beside the mod in `E:\RobZ Realism\backups\modelfix\mant\`.
- Seen, not this batch: pz3f.def, pz3f.mdl, pz3f_ger2.def and new pz3f__port_*.vol in the same folder are changed
  by another batch (port plate). pz3f/turret.vol is unchanged (md5 2608255b), so the pz3e old-geometry compare is
  valid.

## 5. Advisories (no fix required by the owner rule)

1. pz3e seal over the roof at depression: from -8 to -4 degrees the rear of the seal (on gun_rot) rises through
   the turret roof next to the mantled. 3872 / 3717 / 3086 / 4343 / 1924 sample rays (of about 21k - 25k seal-first
   rays) read seal 30 where the old roof read turret top 10. More armour than before on a thin strip, not less.
   If unwanted: give the seal's top face slot (2) the roof figure 10, or trim the seal rear so it stays under the
   roof at -8.
2. Owner call still open from the first review: crusaderaa2 mantlet 30 (built) vs 44.1 (plan). Not touched by
   order 4.

## 6. Not checked

- Nothing run in the game.
- Mk IV / Mk IV 42 sweeps not run separately: same turret .vol bytes, same plate box and same limits as
  churchill_mk_v_cs (swept). crusaderii not swept: same turret / plate files and limits as crusaderi.
- mk6 / mk6_42 not swept: mantlet and plate both on bone turret, elevation does not move them.
- Directions about 2 degrees apart (10313) at the three main poses, about 4 degrees (2600) in the sweeps.

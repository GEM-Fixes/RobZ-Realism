# Batch 16 model fixes, 2026-12-11 (worker 16)

Units: m7 m7518 m7_eng m9053 m9053_vet mk2a mk3 mk3_43 mk4 mk4_42 mk6 mk6_42 nashorn (+ger2, ss) ostwind
(+ger2) pz3 pz3_ger2 pz3_l pz3_m pz3_m_flamer pz3_m_ss pz3e pz3f pz3f_ger2 pz3j pz3n (+42, ss) pz4d pz4f.
Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Every changed block carries a dated comment with the old value.
Edit script: E:\arsenal-tmp\wave28\FIX\16\tools\apply.js. Backups: E:\RobZ Realism\backups\modelfix\16\.
Nothing was run in the game. Nothing committed. Positions in metres, vehicle frame (x fore, y left, z up).

## Fixes made

| Row         | Unit (file)                         | Cl | Old -> new                                      |
|-------------|-------------------------------------|----|-------------------------------------------------|
| W0757       | m7_eng (m7_eng.def mantlet)         | R  | 13 -> 12.7                                      |
| W0768       | mk2a (mk2a.def body3 rear slot)     | G  | 55 -> 20                                        |
| W0769       | mk2a (shield3.vol tri 0 side byte)  | M  | 6 bottom -> 2 top (read 0.1 -> 20)              |
| W0778       | mk6, mk6_42 (body6, body7 bottom)   | G  | 0.1 -> 10.4                                     |
| W0771       | mk3, mk3_43 (mk3.mdl inbody)        | M  | Box 30 16 26 z 0.53..1.33 -> 30 12 26 0.53..1.13 |
| W0771       | mk3, mk3_43 (mk3.mdl inturret)      | M  | Cyl 12.8 12 z 1.29..1.89 -> 12.8 10 1.39..1.89  |
| W0763       | m9053, m9053_vet (m9053.mdl Crew)   | M  | z 0.54..1.44 -> 0.54..1.07                      |
| W1276 W1277 | pz3, pz3_ger2 (pz3j.mdl gun)        | M  | x 0.68..3.55 -> 1.18..3.55                      |
| W1003       | pz3j (pz3j_kwk38.mdl gun)           | M  | x 1.18..3.55 -> 1.18..2.51                      |
| W1297       | pz3_m_flamer (mdl gun)              | M  | x 0.88..3.08 -> 1.18..3.50                      |
| W0794       | pz3_l, pz3_m, pz3_m_ss, pz3_m_flamer| M  | no interior -> inbody, inbody1, inventory,      |
|             | (pz3_l.mdl, pz3_m.mdl, flamer mdl)  |    | inventory1, inturret                            |
| W0775       | mk4, mk4_42 (def turret_ring)       | Q1 | none -> ring band 69.2 [I]                      |

### Why and source, per fix

- W0757: m7.def gives the same M7 gun shield 12.7; m7_eng had 13. Rule: one plate, one value.
- W0768: mesh face scan: the only body3 faces with the rear byte are the sloped engine deck (tris 17, 18, normal
  -0.27,0,0.96, 2.18 m2). GoH matilda2_mk3.ext engine3 "Rear Top" top 20, rolled, 1:1. The old comment cited the
  engine3 base 55, which is the hull rear plate, not this deck.
- W0769: tri 0 of shield3.vol is the top face (normal 0,0,1, 0.074 m2) but carried byte 6, so it read bottom 0.1.
  One byte changed with tools/lib/model/vol.js (156 bytes, byte 148).
- W0778: body6 / body7 floor faces (z 0.35) lie at y -0.99..-0.82 and beyond body1 (y -0.82..0.75): outer belly,
  not a joint. GoH crusader_mk3.ext body2 bottom 10.35 ("4mm + .25") = RobZ body1 bottom 10.4.
- W0771: body1 slopes in from z 1.13 (sides y +-0.70 -> +-0.50 at 1.37); inbody (y +-0.65) poked through the slope
  left and right. inturret hung below the turret floor (1.36) into the ring zone. No ring band: the turret volume
  (z 1.36) overlaps the hull roof (1.37), no open gap.
- W0763: hull top z 1.09; the Crew box stood 0.35 m above it. Matrix34 z scale 0.814 -> 0.479, row 4 z 0 -> -3.7.
- W1276 W1277: barrel mesh 1.70..3.54, mantlet front 1.18; the tube began 0.5 m inside the turret. Now length 47.25,
  centre 13.3791 (the form pz3j_kwk38.mdl already used).
- W1003: the short KwK 38 barrel mesh ends at 2.51; the tube reached the long-gun muzzle 3.55. Length 47.25 -> 26.65,
  centre 13.3791 -> 3.077.
- W1297: flamer mesh 1.70..3.50 (bone flamer1); the tube sat 0.3 m inside the turret and 0.4 m short. Length
  44 -> 46.25, centre 5.65309 -> 12.877.
- W0794: copied from pz3j.mdl / pz3n.mdl (same body and turret bones, same hull envelope, boxes inside the skin).
  No def lines needed: tank.ext defaults apply. pz3_m.mdl serves pz3_m and pz3_m_ss.
- W0775: turret floor z 1.60, hull roof 1.54: an open 6 cm slot under the turret, seen from front and rear.
  New def-level volume turret_ring: Cylinder r 0.69 m (inside the hull top, y +-0.73), z 1.50..1.60, centred under
  the turret bone (x -0.13), body bone, component and tag body. Value: GoH churchill_mk3.ext turret2 "Turret Ring"
  76.2, cast factor 0.9085 as the RobZ turret side = 69.2; not thicker than the turret side. [I] coordinator Q1.

### x file follow-up (after the owner review)

| Row         | x files                                         | Needed                                      |
|-------------|-------------------------------------------------|---------------------------------------------|
| W0757       | x\m7_xx\m7_eng_xx.def                           | re-value mantlet 13 -> 12.7 if present      |
| W0768       | x\mk2a_xx\mk2a_xx.def                           | re-value body3 rear 55 -> 20                |
| W0769       | x\mk2a_xx\shield3.vol                           | copy the fixed vol (or the same byte fix)   |
| W0778       | x\mk6_x, x\mk6_xx defs (not in batch list)      | re-value body6 / body7 bottom 0.1 -> 10.4   |
| W0771       | x\mk3_x\mk3_x.mdl, x\mk3_xx\mk3_xx.mdl          | same inbody / inturret size and position    |
| W0763       | x\m9053_x\m9053_x.mdl, x\m9053_xx\m9053_xx.mdl  | same Crew Matrix34                          |
| W1276 W1277 | x\pz3_x, x\pz3_xx mdl (not in batch list)       | same gun cylinder if they use pz3j form     |
| W1297       | x\pz3n_x\pz3_m_flamer_x.mdl, _xx\..._xx.mdl     | same gun cylinder                           |
| W0794       | x\pz3n_x\pz3_m_x.mdl, pz3_m_flamer_x.mdl, _xx   | add the same 5 interior boxes               |
| W0775       | x\mk4_x, x\mk4_xx defs (not in batch list)      | add the same turret_ring volume and value   |

## Rows not fixed

| Row(s)                     | Why                                                                                   |
|----------------------------|---------------------------------------------------------------------------------------|
| W0772 mk3 turret right 0.1 | scan wrong: the right-byte faces are the turret back wall against the bustle turret1  |
|                            | (x -0.16..-0.02), an inner joint; 0.1 is right (def comment: inner wall of bustle)    |
| W0756 m7 body3 top 0.1     | already decided: inner top under the upper superstructure (def comment)               |
| W0780 mk6 turret rear 29.7 | already decided: GoH crusader_mk3 turret4 rear 29.7                                   |
| W0791 pz3 hull rear 50     | kept, historical: Pz III Ausf J-M hull rear 50 mm [H]                                 |
| W0797 pz3_m_flamer front   | kept, historical: Flammpanzer III (Ausf M) front 50 + 30 add-on = 80 [H]              |
| W0761 W0804 W0808 tracks   | false alarm: track boxes match the track mesh within 3-7 cm                           |
| W0810 W0813 detail6        | false alarm: box equals the spare-track mesh (x 2.30..2.50, 1.75 m wide)              |
| W0801 W0807 mantled        | false alarm: volume matches the gun_rot mesh (y +-0.64, z 1.67..2.09)                 |
| W0802 pz3e gun_rot         | scan wrong: GUNS.md measures 0.11 m behind the mantlet front, offset 0                |
| W0968 W0969 pz3f gun       | scan wrong: the tube sits in the gun_rot sleeve [I]                                   |
| W0956 pz4d gun             | scan wrong: the cylinder covers the gun_detail tube 0.93..2.11                        |
| W0774 mk3 body3 nose 60    | false alarm: near-vertical nose face seen at a grazing angle                          |
| W0784 nashorn body5 top 30 | false alarm: the front plate normal is 0.46 up, a real slope                          |
| W0787 ostwind body2 80     | false alarm: Pz IV H/J superstructure front 80                                        |
| W0766 m9053 body2 sliver   | false alarm: body2 is a box with right 25; the sliver is the body2 bottom edge-on     |
| W0800 pz3_m_ss skirts      | false alarm: pz3_m.mdl has 8 left (shieldl1-8) and 8 right (shieldr1-7, r9) skirts    |
| Q19 gun_breech, 26 rows    | left by rule: W1208 W1209 W1215-W1217 W1267 W1289 W1342-W1354 W1377-W1379 W1511       |
|                            | W1516 W1517                                                                           |
| W1455-W1461 mantlet bone   | left: mantlet on the traverse bone is the vanilla form; re-boning a vol = mesh tool   |

## Needs a mesh tool

| Row   | Unit / volume        | Why                                                                             |
|-------|----------------------|---------------------------------------------------------------------------------|
| W0786 | ostwind body2, body3 | one bottom face is both inner joint (0.1, rule 105.1) and outer overhang: split |
| W0783 | nashorn body4        | same: bottom face part joint, part overhang                                     |
| W0765 | m9053 turret bottom  | same: the 0.2 m rear overhang shares the floor face with the joint              |
| W0760 | m7518 body2 bottom   | same; the overhang is also covered by the tracks                                |
| W0776 | mk4 turret underside | slit at the hull / track seam shows the turret floor 26.6 from below: the hull  |
|       |                      | side of body.vol must be closed, a text box does not fit                        |

## Questions for the owner (Q rows, not decided)

| Row   | Question                                                                                              |
|-------|-------------------------------------------------------------------------------------------------------|
| W0758 | m7 body1 38.1 rear sliver (Q15): faces read their own slot, no side-byte fault; keep 38.1 or 0.1?     |
| W0759 | m7518 Crew / Inventory with capital names (Q8): rename to lower case, or move inside the hull?        |
| W0762 | m7518: add a mantlet? The gun sits flush in the 50 mm casemate front; no GoH Italian SPG for a value  |
| W0764 | m9053 Engine 32 above the hull side 25 (Q7): keep the engine figure or cap it at the hull side?       |
| W0779 | mk6: box2 / box3 are side bins over the track guards (y 0.75..1.31), not a ring band; add a ring band |
|       | at the GoH Crusader ring value 14 (turret8 / turret9)?                                                |
| W0781 | mk6 body2 9 / 20: top 9 and glacis 20 (right byte) are different faces; keep both?                    |
| W0793 | pz3, pz3_ger2, pz3_l detail16: may an outside stowage box (10) in front of the 50 nose take the shot? |
| W0803 | pz3e engine 10 / 17 / 21 against pz3f 30 / 20 / 30 on the same area: which set is right?             |
| W0805 | pz3e body: a 0.1 face in the legend is seen in no view (Q15); it reads its own slot: keep?           |
| W0806 | pz3f body2, W0815 pz4d body1, W0820 pz4f body1: the 0.1 strips read their own def slot (inner joint |
|       | or edge seen side-on), no side-byte fault: keep 0.1?                                                  |
| W0812 | pz3n: hull and turret skirts share the shieldl / shieldr names and one turret set looks swapped;     |
|       | rename the turret skirts to their own set in def, mdl and x files?                                    |
| W0819 | pz4f carries the long 7.5 cm gun (F2) under the name F: rename to F2, or swap to the short gun?       |

## Requests for shared files

None.

## Seen but not in the review

- mk3 turret: the rear-facing group (tris 18-20, 28) of the same inner wall against the bustle reads the rear slot
  65, not 0.1 like the rest of that wall. Harmless (a shell passes turret1 first); left.
- m9053, m9053_vet: with the Crew box lowered, gun_breech (Q19, at the model origin) is no longer inside it and
  now counts as an outer part on the sheet (interior true -> false). Left by the Q19 rule; a game test decides.
- Checks: one armorview batch run (17 defs, all ok, 0 problems); avdiff shows only the intended rows; new and
  shrunk interior volumes all read interior true; mk4 turret_ring bounds x -0.82..0.56, z 1.50..1.60.
- defcheck (whole mod, as64): 2 findings, both flashlight LAMP_GLASS_BONE_MISSING, none in batch 16 files.

# Changes, model fix batch 15 (Shermans: M4A1, M4A3, M4A3E2, M4A3E8, M4A4, Firefly, Tulip, M36B1)

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh". Every changed block has a dated 2026-12-11 comment with the old value. NOTHING WAS RUN IN THE
GAME: all of it is untested in game [T]. x files not changed (see the x column). Backups:
E:\RobZ Realism\backups\modelfix\15\ . Before JSON: E:\arsenal-tmp\wave28\P\json\data\tank_medium\ ; after JSON:
E:\arsenal-tmp\wave28\FIX\15\json\ ; after sheets: review-2026-12-11\after\tank_medium\ (17 defs, one batch run).
Edit script: E:\arsenal-tmp\wave28\FIX\15\apply.js . Folders below are under resource/entity/-vehicle/tank_medium/.

## Fixes (row, unit, what was wrong, what was done, class, source, x follow-up)

| Row      | Unit         | Wrong -> done (old -> new)                                    | Cls | Source               |
| -------- | ------------ | ------------------------------------------------------------- | --- | -------------------- |
| W0716    | m4a3_105     | inturret hung 0.19 m under the turret floor, 2 mm face seen.  | M   | mesh: turret floor   |
| W0719    | m4a3_75      | Cylinder 13.6 17.0 pos z 3.0 -> Cylinder 12.0 11.0 pos z 5.4  |     | 1.81, cyl 1.62-2.47  |
| W0722    | m4a3_zippo   | (world z 1.89-2.44, radius 0.60 m). avdiff: inturret          |     | -> 1.89-2.44         |
| W0724    | m4a3c        | interior false -> true, 1 difference each                     |     |                      |
| W0721    | m4a3_zippo   | def line {volume "gun"} with no gun in the mdl -> comment     | R   | mdl: gun1, gun2 only |
| W1081    | m4a3_zippo   | gun1 ended 0.58 m short of the muzzle: Cylinder length        | M   | rev.js front -0.58   |
|          |              | 33.80 -> 36.0, centre x 11 -> 21.5 (now x 0.90-2.70 m)        |     | barrel 1.8 m         |
| W0734    | m4a3e8_fury  | engine.vol faces lay on the body1 deck and rear (0.1 shown):  | M   | def: engine faces    |
| W0735    |              | every vertex moved 0.8 u (4 cm) inward; size 36.8 x 30.9 x    |     | are inner; mesh      |
|          |              | 13.2 -> 35.2 x 29.3 x 11.6 u. engine interior false -> true   |     | measure              |
| W0735    | m4a3e8_fury  | inventory box 3 cm past hull sides: Box width 29.81 -> 27.6   | M   | mesh: body2 +-0.75 m |
| W0736    | m4a3e8_fury  | crew box 0.15 m over the roof: Box z 28.28 -> 24.8, pos z     | M   | mesh: body1 top 1.81 |
|          |              | 3.35 -> 1.54 (z 0.54-1.78). crew, inventory now interior      |     |                      |
| W0706    | m4a1_76w+eng | mud guards read 0 (no shield line) -> ("shield" args 5)       | R   | as all Shermans,     |
|          |              |                                                               |     | GoH m4a3_75_early    |
| W0745    | firefly x4   | ("shield" args 10) -> 5 as base M4A4                          | R   | m4a4.def:126         |
| W0742    | m4a3m x3     | gun_breech 25 on a tank with no main gun -> def line          | R   | tank_unarmed.ext     |
|          |              | {tags "no_target"} {able Visible 0 Obstacle 0 Contact 0} [I]  |     | :162-165             |
| W0700    | m4a1+eng     | turret 3-13 cm over the roof, open slot -> new volume "ring", | M   | GoH m4a1_75_early    |
|          |              | Cylinder r 0.875 m on the body bone, z 1.73-1.91, body        | Q1  | armor1 19.5 cast     |
|          |              | component, 15.9 all faces [I]                                 |     | -> 15.9 (Q1)         |
| W0986-89 | m4a4_tulip,  | RP-3 rockets had no volume -> guns1 / guns2 cylinders on      | G   | rocket00.ply; m4a3c  |
|          | fly_tulip    | rocket00 / rocket01 (r 2.1, len 36.3 u), component guns,      |     | T34 tubes 2 mm       |
|          |              | own area guns 2 mm [E] [I]                                    |     | owner 2026-12-05     |
| W0751    | fly_tulip    | no zip1, plate1, plate2, highlights_mto -> copied from        | G   | m4a4_firefly.mdl     |
|          |              | m4a4_firefly (same body.ply / turret.ply, same bones):        |     | + def:110-131        |
|          |              | zip1 44.3 (rear 56.4, top/bot 21, front 0.1), plates 25.4     |     | GoH sherman5c        |

x follow-up (after owner review), per fix:
- inturret: same block change in the x / xx mdl of m4a3_105, m4a3_75, m4a3_zippo, m4a3c (where the block exists).
- zippo: comment the dead gun line in the _x / _xx def; same gun1 Cylinder / centre in the x / xx mdl.
- fury: copy the new engine.vol to x/m4a3e8_fury_xx (if it uses its own copy); same crew / inventory boxes in its mdl.
- m4a1_76w (+_eng): add ("shield" args 5) to the x / xx defs. Firefly x / xx defs (all four): shield 10 -> 5.
- m4a3m x / xx defs: the same gun_breech no_target line.
- m4a1 x / xx: add the ring Cylinder to the mdl (check the turret floor height there) and the ring def block.
- m4a4_tulip_xx and firefly_tulip x / xx: add guns1 / guns2 to mdl + def; firefly_tulip x / xx also zip1, plate1,
  plate2, highlights_mto (copy plate1.vol / plate2.vol into the x folders if they use their own folder).

Notes
- W0734 asked for engine top 19.5 / rear 38.1. The fury def says the engine faces lie on body1 and are inner faces;
  setting the values would read the deck twice. The box was moved 4 cm inside body1 instead, so body1 (19.5 deck,
  38.1 rear) is met first. W0737 (copy the whole m4a3e8 interior set) is left: that is a bigger choice (question).
- W0742 does not move gun_breech (Q19 kept); it only stops a breech box with no gun from being hit. Also applied to
  m4a3m.def (same model, row W1257); the owner may prefer to leave it. armorview does not draw the able line, so the
  sheet still shows gun_breech 25 (0 differences in avdiff for m4a3m*).
- Tulip rockets stay a hit volume after they are fired (the bone stays); a game test decides [T].
- Ring band: a cylinder reads its front slot on every face (15.9); it lies inside the turret footprint, so from
  above it is under the turret floor.

## Checks
- avdiff before -> after, all 17 defs: only the intended rows changed (inturret INT x4, fury crew / engine /
  inventory INT, shield rows, new ring rows, new guns1 / guns2, zip1, plate1, plate2 rows). armorview: 17 ok.
- PNG looked at: m4a1 (ring band in the slot), m4a3e8_fury (engine, crew, inventory now dashed interior),
  m4a4_firefly_tulip (rockets, zip1, plates drawn). Others checked through avdiff only.
- defcheck (whole mod, as64): 2 findings before and after, both LAMP_GLASS_BONE_MISSING in inventory, not in
  this batch. soedit check needs a staged model (none here), not run.

## Rows not fixed

| Row               | Unit             | Why                                                                         |
| ----------------- | ---------------- | --------------------------------------------------------------------------- |
| W0695 W0702 W0707 | m36b1,m4a1,76w   | Q: 0.1 edge strips (side byte of a plane group). Q: set the strip to the    |
| W0718 W0720 W0723 | m4a3 set, e8     | neighbour value with a mesh tool, or accept as edge artefacts?              |
| W0725 W0728 W0731 |                  |                                                                             |
| W0733             |                  |                                                                             |
| W0701             | m4a1+eng         | needs a mesh tool: the 0.1 strip ahead of the turret is part of the one big |
|                   |                  | body2 top plane (tri 6/7, inner face); a side byte change would turn the    |
|                   |                  | whole inner top to the roof value. Split the plane first.                   |
| W0746 W0749       | firefly, tulip   | needs a mesh tool: 3 cm strips that share a plane group with a 0.1 face.    |
| W0694             | m36b1            | m36b1__body3.vol not in the batch; every slot already used (belly 0.1).     |
| W0696 W0750       | m36b1, tulip     | Q: outer engine + crew box: move inside like the fury, or copy a set?       |
| W0737             | m4a3e8_fury      | Q: copy the full m4a3e8 interior set (inbody, inside engine)? Part done.    |
| W0704             | m4a1+eng         | Q: add inbody / inventory / crew boxes? Sizing them changes crew and ammo   |
|                   |                  | hits; needs the owner yes and the m4a3 set as the pattern.                  |
| W0709             | m4a1_76w+eng     | Q: turret2 gun shield box stands off the turret front; GUNS says gun on     |
|                   |                  | axis, no mantlet volume. Move the box back, or keep as the shield?          |
| W0729             | m4a3e2_jumbo     | Q: mantlet 0.32 m behind the mesh front per GUNS (disagrees with review).   |
| W0743             | m4a4, tulip      | Q: 15 cm side slot under the gun: real overhang? GoH check not done.        |
| W0727 W0730 W0732 | jumbo, e8        | Q: roof chamfer band reads the sloped-roof figure (right slot 56.4 / 37.7)  |
|                   |                  | shared with the front roof slope; needs a mesh tool to split, or accept?    |
| W0703 W0740       | m4a1, m4a3m      | already sourced [G] (GoH 101.6 nose blocks; 12.5 belly): not changed.       |
| W0705             | m4a1+eng         | no cupola in the RobZ turret mesh (top only small bumps): nothing to cover. |
| W0738             | m4a3m            | the model has no turret: nothing to add.                                    |
| W0741             | m4a3m_eng+single | false alarm: sloped nose faces keep the nose slot.                          |
| W0747             | firefly set      | false alarm: zip1 is the armoured radio bustle, front 0.1 on the turret.    |
| W0748             | firefly set      | Q: inventory2 right 25 = 1 in applique over the right ammo rack? keep?      |
| W0798             | m4a4_firefly     | Q (as listed by the review).                                                |
| W1005             | m4a3_zippo       | scan wrong: gun2 (flame tube) has no own barrel mesh, matched to the gun.   |
| W1105 W1127       | m4a3_105, jumbo  | scan wrong: front is at the muzzle; extra length lies inside the turret.    |
| W1159 W1166-68    | all gun_breech   | Q19 gun_breech: left by rule.                                               |
| W1188-90 W1195-97 |                  |                                                                             |
| W1205-07          |                  |                                                                             |
| W1212-14 W1229-32 |                  |                                                                             |
| W1257-59          |                  |                                                                             |

## Requests for shared files
- none needed for these fixes. For W0742 an alternative is a no_target gun_breech form in tank_unarmed.ext for
  models with no gun bone (coordinator call).

## Seen, not in the review
- m4a3m, m4a3m_eng, m4a3m_eng_single defs carry ("shield" args 5) twice (lines 11 and 14): harmless, one can go.


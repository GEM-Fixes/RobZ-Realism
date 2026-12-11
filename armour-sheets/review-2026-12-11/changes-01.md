# Wave 28 model fixes, batch 01 (worker 01), 2026-12-11

Owner order 2026-12-10: "Fix all of the model issues by established rules, reference to the mesh shape, and
reference to goh" (+ "misplaced guns"). Nothing was run in the game. Nothing committed. No x file changed.
Every changed block carries a dated owner comment with the old value. Backups: E:\RobZ Realism\backups\modelfix\01\.
After sheets: armour-sheets\review-2026-12-11\after\btr\ (21 defs). JSON: E:\arsenal-tmp\wave28\FIX\01\after-json.
Tags: [M] mesh measure, [E] estimate by an existing mod rule, [H] historical, [I] my pick for owner review.

## Fixes

| row      | unit         | what was wrong     | done (old -> new)            | cls | source          | x follow-up    |
|----------|--------------|--------------------|------------------------------|-----|-----------------|----------------|
| W0005    | ba11         | volumes            | renamed wheelleft3,          | R   | rule 12         | ba11_xx: same  |
|          |              | wheellleft3,       | wheelright1 in mdl; def      |     |                 | rename in its  |
|          |              | wheelr1 (typos)    | workaround lines commented   |     |                 | mdl/def        |
| W0007    | ba11         | crew named in def, | new crew box 48x20x13 on     | M   | mesh, ab41.mdl  | ba11_xx: add   |
|          |              | no volume          | body, pos -16 0 1.9 (1 mm by |     | crew precedent  | the same box   |
|          |              |                    | class)                       |     | [I]             |                |
| W1198    | ba11         | hull MG (bone      | new mgun1 box 7.68x1.53x0.76 | M   | barrel mesh; 6  | ba11_xx: add   |
|          |              | mgun1) no volume   | + def thickness 6            |     | = MG barrel     | box + def line |
|          |              |                    |                              |     | rule [E]        |                |
| W0007    | ba64         | crew named in def, | new crew box 31x12x15 on     | M   | mesh [I]        | ba64 x copies: |
|          |              | no volume          | body, pos -10.5 0 0.3        |     |                 | add box        |
| W0007    | m20,         | crew named in def, | new crew box 38x16x11 on     | M   | mesh [I]        | m20/m8 x       |
|          | m8grayhound  | no volume          | body, pos 14.6 0 0.7 (shared |     |                 | copies: add    |
|          |              |                    | hull)                        |     |                 | box            |
| W0009    | csaba39m,    | engine.vol flush   | engine Position x -3.00035   | M   | mesh            | x copies: same |
|          | 40m          | with the rear      | -> -1.00035 (0.1 m forward)  |     |                 | Position       |
|          |              | plate              |                              |     |                 |                |
| W0010    | csaba39m     | turret roof 10     | turret {top 7} added; front  | H   | Quartermaster   | x copies: top  |
|          |              |                    | 13, sides/rear stay 10       |     | Section 39M (7) | 7              |
|          |              |                    |                              |     | [H]             |                |
| W1090    | csaba39m     | turret MG no       | new mgun1 box                | M   | barrel mesh; 6  | x copies: box  |
|          |              | volume             | 16.89x3.98x5.28 on mgun1 +   |     | [E]             | + def line     |
|          |              |                    | def 6                        |     |                 |                |
| W1091    | csaba40m     | turret MG no       | same mgun1 box + def 6       | M   | barrel mesh; 6  | x copies: box  |
|          |              | volume (also       |                              |     | [E]             | + def line     |
|          |              | covers W0011)      |                              |     |                 |                |
| W0012    | gun_carrier_ | 3 inch mortar tube | new cylinder "mortar" r 1.0  | M   | tube mesh;      | x copies: add  |
|          | 3_inch       | had no volume      | l 27.8 tilted on bone gun +  |     | Isuzu tube 5    | cylinder + def |
|          |              |                    | def 5                        |     | [E][I]          |                |
| W0014    | gun_carrier_ | engine box ran     | Box x 19.5344 -> 15.0,       | M   | engine mesh     | x copies: same |
|          | 3_inch       | past the engine    | translation x -19.5783 ->    |     |                 | box            |
|          |              |                    | -17.3                        |     |                 |                |
| W0022    | ho-ha3mgun   | fuel box 5 cm out  | Box z 13.2767 -> 11.5,       | M   | hull mesh       | ho-ha3mgun_x/_ |
|          | (+single)    | of the lower hull  | translation y -6.98314 ->    |     |                 | xx mdl: same   |
|          |              | side               | -6.5                         |     |                 |                |
| W0023    | ho-ha3mgun   | inbody top flush   | Box 70x24x4 @z0 -> 70x22x3   | M   | hull mesh       | x mdl: same    |
|          | (+single)    | with the floor     | @z-0.6                       |     |                 |                |
| W0024    | ho-ha3mgun   | overhang floor     | new body6/body7 strips       | M   | MACE ho_ha all  | x mdl + xx     |
|          | (+single)    | read inner 0.1     | 109.4x8.4x0.5 under the      |     | hull 8 [I]      | def: add       |
|          |              | from below         | overhang, 8                  |     |                 | strips         |
| W0026    | ho-ha3mgun   | side doors 6       | doorleft/doorright base 6 -> | M   | MACE ho_ha.ext  | xx defs: same  |
|          | (+single)    | (outer face 8)     | 8                            |     | doorl/doorr 8   |                |
| W0029    | lancia1ZM    | open gap under the | new ring cylinder r 17.5 l   | Q1  | thinner of      | x copies: add  |
|          |              | raised turret      | 1.4 on Body, body comp., 9   |     | hull/turret 9   | ring + def     |
|          |              |                    |                              |     | [I]             |                |
| W0031    | lancia1ZM    | fuel box scaled    | matrix block -> Box          | M   | hull mesh       | x copies: same |
|          |              | out of the floor   | 21.56x24x3.8, pos -8.17      |     |                 |                |
|          |              |                    | -0.25 8.70                   |     |                 |                |
| W0032    | lancia1ZM    | spare wheel        | 10 -> 0.5                    | R   | owner 86.1      | x defs: 0.5    |
|          |              | detail1 10         |                              |     | (BALANCE spare  |                |
|          |              |                    |                              |     | wheels)         |                |
| W0034    | lancia1ZM    | front tyres too    | wheelleft1 l 2 -> 3,         | M   | wheel mesh      | x copies: same |
|          |              | thin               | wheelright1 l 2 -> 2.8       |     |                 |                |
| W1086-88 | lancia1ZM    | 3 MGs no volume    | new mgun1/2/3 boxes on their | M   | barrel meshes;  | x copies:      |
|          |              | (covers W0030)     | bones + def 6 each           |     | 6 [E]           | boxes + def    |
| W0047    | m3 family (8 | cab inner rear     | rear "body" box down to the  | M   | hull mesh       | m3 x copies:   |
|          | defs)        | face 0.1 seen      | floor: 59x23x10.2 @z3 ->     |     |                 | same box       |
|          |              | below rear box     | 59x23x12.1 @z2.05            |     |                 |                |
| W0048    | m3 family (8 | stowage 0.1 base   | inventory/inventory1 base    | R   | RULES B16       | x defs: same   |
|          | defs)        |                    | 0.1 -> 0.2, outer wall 5     |     |                 |                |
|          |              |                    | kept                         |     |                 |                |
| W0055    | mk2daimler   | inbody/inturret    | inbody 19x20x19 -> 17x18x16; | M   | hull/turret     | x mdl: same    |
|          | (3 defs)     | showed outside     | inturret r10 l11 z3.5 ->     |     | mesh            |                |
|          |              |                    | r8.5 l8.5 z4.25              |     |                 |                |
| W0057    | mk2daimler   | spare wheel        | 6 -> 0.5                     | R   | owner 86.1      | x defs: 0.5    |
|          | (3 defs)     | detail1 6          |                              |     |                 |                |
| W1191-93 | mk2daimler   | coaxial MG no      | new mgun1 box 3.02x2.38x7.86 | M   | barrel mesh; 6  | x copies: box  |
|          | (3 defs)     | volume             | on coaxial_mgun + def 6      |     | [E]             | + def          |

## Rows not fixed and why

Measured, no change (false alarm or scan error):
- W0017 ha-to turret box: it sits on the bulk of the turret (mount) mesh x -1.87..-0.41 m, round the mortar pivot
  (gun_rot x -1.22). Only a small floor piece of turret.ply lies at the rear. No change [M].
- W0018 / W1138 ha-to mortar: the gun scan axis is wrong (it took the bone X axis of a 6.25 m mesh that holds the
  tube plus a rear base piece). The tube mesh is tilted 31 deg like the cylinder. The cylinder breech end sits on the
  dense rear cluster of gun.ply, which itself lies behind the rear plate (x -5.3..-3.5 m). The muzzle end (last 1.5 m
  of tube) is not covered. Question for the owner: extend the cylinder to the muzzle and/or shorten it to the hull?
- W0033 lancia engine box: it is the armoured bonnet fitted to the engine mesh (def: bonnet plate 9). No change.
- W0046 m3 family roll and W0063 np_* roll: the cylinder sits on the roller / buffer mesh (x 2.82..3.19 m, z
  0.55..0.99 m) within 3-8 cm. The gap on the sheet is the bumper frame, which has no volume. No change [M].
- W0059 / W0060 np_m15a1: the gun cylinder lies on gun_m15.ply (x -4.08..-2.49 m) and the turret polyhedron on
  turret_shield_m15.ply (-2.82..-0.42 m). The model stores the mount turned to the rear (travel position). No change.
- W0062 np_* body1/body2: no plane-group fault (every face group reads its own SIDE byte). The 0.1 faces are joint
  faces set on purpose (cab rear, body1 front). They show because the rear bay has no side plates below the mount
  (body7 is only 1.16 m wide). Question: add rear bay side plates (6.35) per np model, or set body2 rear 6.35?
- W1334 np_t19 gun_rot: the box is the cradle / recoil slide under the tube and lies inside gun_rot_t19.ply. The
  0.26 m offset is the cradle by design. Scan wrong for this part. No change.
- W1221 / W1222 ho-ha, W1244-W1252 m3 family / np_m5: the "barrel" the scan measured is the upright pintle post
  mesh (mgun_rot.ply 0.3 m upright; ho-ha mgun1_mount 7 units upright). The mgun bone has no mesh. Scan wrong.
- W0910 ju-52 engine: the engines exist as engine1_1..engine3_2 on all three nacelles. The def block
  {volume "engine" {tags "-body" "-body"}} names no model volume and does nothing. No change (could be commented out).
- W0054 m8 turret 19.1 all round = GoH m8_greyhound.ext turret1/turret2 19.1, roof 6.4 [G]. Finding false.
- W0056 Daimler body 14 / top and bottom 8 = GoH daimler_mk2.ext (14 front/sides/rear, top 8, bottom 8) [G].
- W0016 gun_carrier hull: the unit is a Universal Carrier with the 3 inch mortar, not the Churchill 3 inch gun
  carrier. Hull 10 [G] universal_carrier_mk1 is already decided. No change.
- W1400 ba11 mantlet on the wrong bone: a re-bone needs a .vol transform; GUNS says re-bone only when the mantlet
  must follow the gun. Left [I].

Historical (H) with no new source:
- W0001 ab41 hull sides / rear: only "15 mm front" (already [H1]) and "18 mm maximum" found. Left.
- W0003 ba11 hull: only the front 13 is sourced; roof 8 matches. BALANCE: BA-11 no source. Left.
- W0006 ba11 mantlet: no source found. Left.
- W0010 note: sources conflict on the Csaba turret sides (War Thunder 10, Quartermaster Section 7). Sides kept 10.

Needs a mesh tool: none in this batch (W0024 and W0047 were solved with text boxes).

Not changed because the model file is vanilla (not in the mod; a fix needs a mod copy of the .mdl):
- W0904 / W0935 bf109g engine: the cylinder (r 0.29 m) is centred on the nose within 5 cm but is wider than the
  narrow nose (half width 0.23 m at x 2.6 m), so it pokes out of the low-poly nose. Fix = r 5.84 -> 4.5 in a mod
  copy of bf109g.mdl. Question: copy the vanilla .mdl into the mod for this?
- W0905 bf109g wing chord: wing volumes are polyhedra (wingl1/l2, wingr1/r2) from the vanilla model. Same question.

## Questions for the owner (Q rows, one line each)

- W0002 ab41 turret, W0004 ba11 turret, W0019 ha-to body1: is the 0.1 strip only an edge seen side-on (test shot)?
- W0008 ba64, W0025 ho-ha (3 MGs), W0039 m20: add MG gun volumes (Q6) as done for csaba / lancia / daimler / ba11?
- W0015 gun_carrier body, W0038 m20 turret1, W0053 m8 turret1, W0061 np_m15a1 turret, W0091 np_t48 shield:
  raised plates over open tops (Q11): keep the plate value or read them as open (0.1)?
- W0020 ha-to ot_floor, W0064 np_m5 / np_t48 inventory: keep or move floor / stowage in open beds (Q11)?
- W0021 ha-to engine: two engine figures (8 visible, 15 hidden): which one (Q7)? Walls stay 12 (decided).
- W0058 m3 / daimler / ho-ha variants: pixel-identical variant sheets (Q13): fine as is?
- W0900-W0903, W0906-W0909, W0911-W0915, W0934 aircraft: plane skin, propeller and engine figures (Q10).
- W0013 gun_carrier, W1293 ha-to gun_breech at the model origin: left for a game test (Q19, coordinator rule).
- W0029 lancia ring band 9 and all [I] boxes above: review the sizes on the after sheets.
- W0012 gun_carrier mortar volume: link it to the gun component so a hit disables the mortar? (now armour only)

## Requests for shared files

- None needed. Note: tank_unarmed.ext gives the gun area 25 to every gun* volume of the gun carrier class, which is
  why the mortar tube is named "mortar" (own 5). If the owner wants mortar tubes in the gun area, the class needs a
  mortar-carrier gun area (shared file) or the {armor {setting "gun" ...}} trick (swg41.def) per def.

## Seen but not in the worklist (reviewers missed)

- gun_carrier_3_inch is a mortar carrier (Universal Carrier), not the Churchill 3 inch gun carrier (W0016 premise).
- The m3 / ho-ha MG scan rows measure the pintle post, not a barrel (no barrel mesh on the mgun bone).
- mk2daimler (3 defs) also names a "crew" volume that the model does not have (same as W0007); not fixed here.
- ha-to gun.ply holds a large base piece behind the rear plate; the mesh, not the volume, puts the breech there.
- ju-52 def "engine" block is a no-op on this model (see W0910).

## x file follow-ups (after the owner review)

Each fix row above names its x follow-up. In short: ba11_xx (wheel rename, crew, mgun1), ba64 / m20 / m8 x copies
(crew box), csaba x copies (engine Position, mgun1, turret top 7), gun_carrier x (engine box, mortar), ho-ha3mgun_x /
_xx (fuel, inbody, body6/body7 strips + def, doors 8), lancia x (ring, fuel, tyres, MGs, detail1 0.5), m3 x copies
(body box, inventory 0.2), mk2daimler x (inbody, inturret, mgun1, detail1 0.5).

## Checks run

- avdiff before -> after, all 21 defs: only the intended rows changed (new crew / mgun / mortar / ring / body6-7
  volumes, the listed mm changes, engine / fuel / inbody / inturret now interior). Wheel rename on ba11 = GONE old
  name + NEW new name. m3 body box size change is geometry only (no mm row).
- defcheck (whole mod, as64): 2 findings, both the flashlight lamp bone (not in this batch). None on these defs.
- After sheets looked at: mortar sits on the tube, lancia ring and MGs show, ho-ha body6 / body7 strips show at 8,
  fuel / inbody / engine boxes now read interior.

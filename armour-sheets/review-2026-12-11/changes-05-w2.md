# Batch 05 model fixes, second wave (towed guns, MG stands, mortars), 2026-12-11

Owner answers A1..A11 (FIX\ANSWERS.md), gun brief FIX\WAVE2-GUNS.md, speed order FASTER.md section 1.
The cannon worker (notes\robz-cannon-fix.md, CFIX\shape-changes.tsv) had already done most of this batch today:
MG barrel cylinders (A6) on mg34_stan, mg34_tower, mg42_stan(_fix), type1hmg_stan(_fix); MG shields commented out
(A7) on mg34_stan, mg34_tower, mg42_stan.mdl; k18 Gun / Gun_rot renamed (A9). None of that was touched or re-decided.
Edit script: E:\arsenal-tmp\wave28\FIX\05-w2\apply.js. Backup: E:\RobZ Realism\backups\modelfix\05-w2\.
Sheets not drawn (owner 2026-12-11); owed list: E:\arsenal-tmp\wave28\FIX\05-w2\sheets-owed.txt.
Nothing was run in the game. Nothing committed.

## Fixes made

| Answer | Unit (file)                 | Old -> new                     | Source / measure                                    |
|--------|-----------------------------|--------------------------------|-----------------------------------------------------|
| A6     | sgrw42 (mortars/sgrw42.def) | area gun 7 -> 5 (mortar tube)  | barrel rule, approximated [I]: GrW 34 tube 19 kg,   |
|        |                             |                                | 1.14 m, bore 81.4 mm -> mean wall about 7.6 mm x 0.7|

Why: 7 was the donor sgrw_42 area figure with no source (a placeholder). The sister mortars on the same model
(bm37, m1mortar, ml3) read 5 from armor_mortar; their tubes work out the same by the barrel rule (BM-37 82 mm
19 kg 1.22 m: wall about 7.1 mm; M1 81 mm 20.2 kg 1.26 m: about 7.4; ML 3 inch 20 kg 1.30 m: about 6.6; x 0.7 =
4.6 to 5.3). Their 5 now has a source in this file; their defs were not edited. Tube weights and lengths are
handbook figures from memory [I]; confirm if the owner wants a cited source.

## Checked, nothing left to do

- A3 gun volume reading 0: none in the batch. Every gun / gun2 / gun_rot / gunback / gun1-4 reads its own or area
  figure (wave 1 and cannon worker JSON); area gun 0 lines are covered by own volume lines (m5, m8_howitzer,
  mk10, mk10_single, maxson, morser18, 17cm_kanone, np_m5cannon, k18, karlthor).
- A6 barrel volumes: every towed gun, mk10, maxim, maxson (gun1-4, wave 1) and the MG stands (cannon worker) have
  a gun volume with a sourced barrel figure. Rocket launchers (nebelwerfer41 / 41_2 3, nebelwerfer42 5,
  land_mattress 2) were ordered 2026-12-05 (job gunrocket, "easy to break"): kept.
- A7 shields: maxim 6 [G maxim.def], maxson 5 [G 50cal_quad_m45], m2a1l 5, m30_1938 10, m37 4.5, m42 7, m43 4.5,
  m3cannon 4.5, m1_57mm / qf6 family 8, np_m5cannon / m5 8: all GoH-sourced already. mg42_stan_fix.mdl has no
  shield volume (first-wave W0262 settled by A7: no shield, as mg42_stan). land_mattress has a shield area 4
  but no shield volume: inert.
- A9 capital volume names: none left in the batch living defs and mdls (k18 done by the cannon worker).
- A1 / BREECH: towed guns have none. karlthor gun_breech: leave (brief).
- A5 carriages (17cm_kanone, morser18 body 25; land_mattress, m8_howitzer, nebelwerfer42 trails 10): note only.

## Checks

- Sheets not drawn (owner 2026-12-11, FASTER.md 1). Owed: sgrw42, mk10, mk10_single, maxim, m2a1l, m2a1l_vet,
  m30_1938, m30_1938_41 (sheets-owed.txt).
- Name check (FIX\05-w2\names.js): every volume named in the 40 living defs exists in its mdl or as a def text
  volume, except karlthor gun_breech (tank_unarmed.ext new_components macro box, by design) and m5.def (m5.mdl
  from the game pak, wave 1 JSON shows no notInModel). Reverse: mdl volumes not named in a def are covered by
  area settings.
- defcheck on the mod (--exe as64): 2 findings, both flashlight.def LAMP_GLASS_BONE_MISSING (not this batch);
  0 findings on the batch 05 defs.

## x file follow-up (after owner review)

| Unit   | x files                | Needed                                                         |
|--------|------------------------|----------------------------------------------------------------|
| sgrw42 | none in batch          | - (bm37 / m1mortar / ml3 / sgrw42 have no x folder in batch)   |

## Owner gun questions (GUNQ.md), owner 2026-12-11: "Fix all of these as suggested."

Scripts: E:\arsenal-tmp\wave28\FIX\05-w2\apply2.js, apply3.js. Backups as above. Sheets not drawn (owed list updated).

| Row         | Unit (file)                                  | Old -> new                                          |
|-------------|----------------------------------------------|-----------------------------------------------------|
| W0939 W0265 | mk10, mk10_single (mk10.mdl, both defs)      | volume turret -> shield (shape kept); part shield   |
|             |                                              | added; shield area 4 -> 12.7 [I]                    |
| W0255       | maxim (maxim.mdl, maxim.def)                 | volume turret -> mount, part turret, 7 -> 3 [I];    |
|             |                                              | old def block turret commented out                  |
| W0245       | m2a1l, m2a1l_vet                             | gun2 (cradle box) 34 -> 7 [I]; gun stays 34         |
| W0245       | m30_1938, m30_1938_41                        | gun2 (cradle box) 39 -> 7 [I]; gun stays 39         |
| W0276       | sgrw42, bm37, m1mortar, ml3                  | bipods 5 and base plate (body 5) kept, tagged [I]   |

- mk10 shield: navweaps.com 2 cm/70 Oerlikon page gives a 0.5 inch shield for single mountings (British singles);
  no US Mk 4 / Mk 10 plate figure found, GoH 20mm_oerlikon is the wheeled army mount with no shield. 12.7 [I].
  Body 10 is now below the shield, which settles W0265. Renamed shield: blast on it no longer runs the cannon.inc
  turret explosion row (do_armor_break); the shield tear row stays quiet (no bone named shield; shield on bone turret).
  mk10_single.def is made by build/singleonly/vehicles.js: a rebuild would drop the edit; tell the build owner.
- maxim mount: the traverse mount under the gun (turret bone). 3 = the mount tube / sheet steel figure the body uses
  (owner 59.6 a), not above the 6 mm shield. Part turret kept so a hit still stops the traverse.
- W0245: gun2 on 105mm_m2a1.mdl (Box 2.8 m under the barrel) and m30_1938.mdl (Box 1.5 m beside the barrel) sits on
  gun_rot and is the cradle with the recoil cylinders, which do not recoil with the barrel: cradle 7 (rule 119.2).
  Area gun set to 0 and gun / gun2 own lines added (as m8_howitzer). np_m5cannon(_43) gun2 is on bone gun (it
  recoils) and covers the barrel rear (wave 1 W1050): part of the barrel, keeps 34.
- Script grep: no cannon.inc / robz_*.inc / properties ext row tests a volume named mount; the turret rows are the
  generic gun rows (the change is intended: shield and mount no longer count as turret).

x follow-ups (not edited):
| Unit         | x files                                       | Needed                                              |
|--------------|-----------------------------------------------|-----------------------------------------------------|
| maxim        | x/maxim_xx/maxim_xx.mdl:145, maxim_xx.def,    | rename volume turret -> mount; _xx def mount 3      |
|              | x/maxim_x/maxim_x.mdl (if it has the volume)  |                                                     |
| m30_1938(_41)| x/m30_1938_xx/m30_1938_xx.def:9, _41_xx.def:6 | gun2 7 (gun stays 39)                               |
| m2a1l(_vet)  | not in batch                                  | gun2 7 if an x def carries gun2                     |
| mk10         | none                                          | -                                                   |

Not done (listed):
- Trail names W0233 land_mattress, W0254 m8_howitzer, W0269 nebelwerfer42 (body* -> stand*): owner A5 said "5 just
  note for now" for exactly these, and a rename moves the value 10 -> 7; stand* names also drive the cannon.inc leg
  tear rows (cannon.inc:47-86) and m8 trail "body" is tested by cannon.inc:364 do_armor_break. For the cannon worker
  / owner.

## Rows not done and why / questions for the owner

- All earlier questions answered by the owner ("Fix all of these as suggested."), see the section above.
- Trail renames: A5 ("note only") against GUNQ (fix naming rows): which holds?

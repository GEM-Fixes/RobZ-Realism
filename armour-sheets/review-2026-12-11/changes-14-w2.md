# Wave 28 model fixes, batch 14, second wave (owner answers of 2026-12-11)

Owner answers A1..A11 of 2026-12-11 (FIX\ANSWERS.md), applied to batch 14 after the first worker (changes-14.md).
Mod: robz realism mod 1.31.0, folder resource/entity/-vehicle/tank_medium (TM below).
Backups: E:\RobZ Realism\backups\modelfix\14-w2\<path>. Edit scripts: E:\arsenal-tmp\wave28\FIX\14-w2\edit.js,
edit2.js, edit3.js (byte-safe, latin1, CRLF kept, each anchor matched once). Before json: FIX\14-w2\before\,
after json: FIX\14-w2\after\, after sheets: review-2026-12-11\after\tank_medium\<name>.png (29 defs, all ok).
Nothing was run in the game. Nothing committed. Units: 20 model units = 1 m.
Tags: [M] measured from the mesh, [I] inferred pick, [V] seen on the armorview sheet / json.

## A1 gun_breech to the real breech ("1 move"), 28 defs done

Size define `(define "robz_breech_box" {Box L W H})` before the class macro, place line
`{volume "gun_breech" {Bone ..} {Position ..}}` after it; measured with FIX\coord\breech.js, recipe BREECH.md.
Was: bone additional_components/gun_breech at the model origin, {Box 10 10 10}.

Def(s)                          Gun            Box        Bone       Position (bone units)   Sheet
------------------------------  -------------  ---------  ---------  ----------------------  -----------------
hetzer, hetzer_ss               75 Pak 39      10 10 10*  gun_rot    -5 -0.17 0              interior [V]
ho-i                            75             10 7 7     gun_rot    5 -1.37 -0.12           interior [V]
jagdpanther, jagdpanther_ss     88 Pak 43      10 10 10*  gun_rot    0.06 -0.64 -8           interior [V]
jagdpanther_vet                 88 Pak 43      7 7 10     gun_rot    0.06 -0.64 -5           interior [V]
jagdpanzer_iv, _ss, _vet        75 L48         10 7 7     gun_rot    -5 0.5 0.01             interior [V]
jagdpanzer_iv_l48_body.inc      75 L70         10 7 7     gun_rot    -5 0.72 -0.08           interior [V]
  (jagdpanzer_iv_l48, _ss)
kblitz                          twin 30        6 5 5      gun_rot    3 -0.23 -0.3            interior [V]
m10wolverine, _42, _eng         76 M7          10 7 7     gun_rot    -20.78 -0.08 0          interior [V]
m1139                           37             6 5 5      Gun_rot2   -7 -0.61 1.29           interior [V]
m12gmc, m12gmc_vet              155 M1918      18 12 12   gun_rot    -26.69 -0.04 -0.12      open mount [I]
m149, m149_vet                  149/40         18 12 12   Gun_rot    -25.29 6.43 0           open mount [I]
m19                             twin 40        6 5 5      gun_rot    -3 -0.02 0              open turret [I]
m36, m36_vet                    90 M3          10 7 7     gun_rot    -19.72 -0.12 0.11       interior [V]
m4a2, m4sherman                 75 M3          10 7 7     gun_rot    -8 -0.3 0.03            interior [V]
m4a2_76w                        76 M1          10 7 7     gun_rot    -5 -0.35 -0.14          interior [V]
hummel                          150 sFH 18     18 12 12   gun_rot    -9 0.58 -0.16           open top [I]
flammpz38                       flame only     ("robz_breech_none")                          no hit [V]

* hetzer(_ss) and jagdpanther(_ss) include hetzer_body.inc / jagdpanther_body.inc, which read tank.ext again and
  reset robz_breech_box, so a size define in the def has no effect. The dead define was removed (edit2.js); the
  box keeps the macro 0.5 m cube, placed so it stays interior (jagdpanther moved back from -5 to -8). Giving them
  the norm size needs the define inside the body.inc (not in this batch list): owner question 1.
- Moved back after the first draw (box at the trunnion showed through the front plate / roof): m1139 -3 -> -7,
  m4sherman and m4a2 -5 -> -8, jagdpanther(_ss) -5 -> -8. All four interior after.
- m12gmc, m149 (Semovente da 149/40), m19, hummel: the breech shows on the sheet. They are open gun mounts or open
  fighting compartments, so the real breech is exposed too [I]; kept on the bore axis, not hidden.
- pz4h, stug3g, m3grant: trials, left as they were.
- avdiff per def: only GONE additional_components/gun_breech + NEW <elev bone>/gun_breech (plus the A6/A8/A9
  rows below). Values: area gun or the own gun_breech line, unchanged.

## A2 ring bands: 0 open in this batch (m4sherman, m4a2, m4a2_76w done in wave 1).

## A3 gun_breech reading 0: none in this batch (m3grant done as the trial).

## A4 car values: no batch-14 rows in CARVALUES.md.

## A6 MG barrel volumes, 6 mm ("6 add them"), 9 mdl volumes, value line in each def

Model / def(s)                   Volume  Shape (bone units)                            Bone
-------------------------------  ------  --------------------------------------------  ----------------------
ho-i.mdl / ho-i                  mgun1   Cylinder r 0.53 l 5.99, z 3.595               mgun1
jagdpanther.mdl / 3 defs         mgun    Cylinder r 0.68 l 7.77, 0 0.07 2.265          mgun
kblitz.mdl / kblitz              mgun    Cylinder r 0.59 l 5.19, z 2.145               mgun
m4/m4.mdl / m4sherman            mgun1   Cylinder r 0.45 l 6.02 along x, x 4.8         mgun1
m4a2/m4.mdl / m4a2               mgun1   as m4.mdl                                     mgun1
m4a2_76.mdl / m4a2_76w           mgun2   as m4.mdl                                     mgun2_turret (note)
m3grant.mdl / m3grant            mgun    Box 7.24 1.69 4.09 (twin), 3.1 -0.045 -0.035  mgun
m1139.mdl / m1139                mgun    Box 2.75 2.25 4.21, 5.935 0.035 -0.065        mgun_rot
Source: the gun meshes profiled in their bone frame (FIX\14-w2\mgprof.js) [M].
- note: m4a2_76.mdl has two bones named mgun2 (turret AA and hull); {Bone} takes the first, so the hull volume
  first landed on the AA gun. It now sits on the hull traverse bone mgun2_turret (same origin, x forward); the
  volume traverses but does not elevate with the gun [I].
- Skipped: pintle mounts with no gun mesh (m4, m4a2, m10, m36 turret mgun mounts, jagdpanther turret_mgun);
  hetzer remote MG (the detail5 box already covers it).
- The new volumes have no component (same as the wave-1 MG volumes): a hit reads 6 mm, nothing breaks.

## A8 interior engine boxes ("8 realistic"), 16 defs: engine 10 on every slot

Def(s)                              Was                      Line
----------------------------------  -----------------------  -------------------------------------------------
hetzer, hetzer_ss, flammpz38        20 (class)               ("armor_engine" t(10 10 10 10)) after class line
ho-i, m19                           25 (class)               same
jagdpanther, _ss, _vet              30 (class)               same
jagdpanzer_iv, _ss, _vet            t(30 40 40 22)           replaced by t(10 10 10 10)
m10wolverine, _42, _eng             t(40 25 25 19)           replaced by t(10 10 10 10)
m36, m36_vet                        t(40 25 25 19)           replaced by t(10 10 10 10)
hummel                              own 20 sides/10/15 bot   {volume "engine" {thickness 10}}
Kept (engine faces are outer plates on the sheet): kblitz, m1139, m149, jagdpanzer_iv_l48 engine1/2, m3grant,
m4a2, m4a2_76w, m4sherman. m12gmc kept: it reads 5, not a hull figure.

## A9 capitalised volume names ("9 rename")

m1139.mdl: Inventory -> inventory, Crew -> crew. m149.mdl: Engine -> engine, Inventory -> inventory,
Crew -> crew. Values the same before and after (json checked); the defs had no capitalised lines for them.

## A11 Matilda I, leftovers (m2halftrack_2, m4a3m, L3, sdkfz303): not in this batch.

## Checks

- armorview before (29 ok) and after (29 ok, one --batch run), no problems, no notInModel.
- avdiff: only gun_breech, engine, new mgun and renamed rows changed.
- defcheck (whole mod, as64): 2 findings, both LAMP_GLASS_BONE_MISSING outside this batch.
- Sheets looked at: every distinct model (hetzer, ho-i, hummel, jagdpanther, jagdpanzer_iv_l48, kblitz, m10,
  m1139, m12gmc, m149, m19, m3grant, m4sherman, m4a2_76w); the sister defs on the same model checked in the json.

## x file follow-ups (not changed now)

- _x / _xx wreck defs: copy the A8 engine lines where they read the class engine; the A1 place lines only where a
  wreck def or mdl names gun_breech (BREECH.md section 4).
- x models: the A6 mgun volumes into the wreck mdls of ho-i, jagdpanther, kblitz, m4, m4a2, m4a2_76, m3grant,
  m1139 if they keep the MG bone; the A9 renames into m1139_xx and m149_xx (mdl and their def blocks Crew /
  Inventory / Engine).

## Reported, not changed

- m3grant.def:14 reads ("armor_engine"  t(40 38 38 25)) while :16 holds the wave-1 t(25 38 38 25) as a comment:
  the wave-1 W0698 fix looks reverted (sheet shows engine 38 / 40). Not touched (first-wave row).
- safetygen tags may need a new run after the engine figure changes.

## Questions for the owner

1. hetzer(_ss), jagdpanther(_ss): put the breech size define into hetzer_body.inc / jagdpanther_body.inc (outside
   this batch) so they get the norm box, or keep the 0.5 m cube?
2. m12gmc, m149, m19, hummel: keep the breech exposed on these open mounts, or hide it inside the hull?
3. m3grant engine: restore the wave-1 t(25 38 38 25)?

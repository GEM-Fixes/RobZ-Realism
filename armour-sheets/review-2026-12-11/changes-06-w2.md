# Wave 28 model fixes, batch 06, second wave (gun batch, 2026-12-11)

Owner answers of 2026-12-11 (ANSWERS.md A1..A11), gun batch rules of WAVE2-GUNS.md, speed order FASTER.md section 1.
Scope: only what the cannon worker (notes/robz-cannon-fix.md, CFIX/shape-changes.tsv) left in batch 06.
Nothing was run in the game: the change below is [T] until a game test.
Sheets not drawn (owner 2026-12-11: "pass on the armor sheet drawings for now"). Defs owed a sheet:
E:\arsenal-tmp\wave28\FIX\06-w2\sheets-owed.txt (1 def). No armorview run, no avdiff.
Backup: E:\RobZ Realism\backups\modelfix\06-w2\resource\entity\-vehicle\cannon\vickers\vickers.def.
Script: E:\arsenal-tmp\wave28\FIX\06-w2\edit.js (latin1, one anchor, CRLF kept). Scan: summ.js, names.js (same folder).
State read: CFIX\avjson\cannon\*.json (after the cannon worker, 08:04 UTC, newer than every def edit of the
batch) and P\json\data for the defs the cannon worker did not touch.

## Change

| Ans | Unit    | What                                   | Old->new| Source / measure                                  |
|-----|---------|----------------------------------------|---------|---------------------------------------------------|
| A6  | vickers | barrel (area gun, only volume gun) was | 30 -> 42| [E] 93mm_vickers = 3.7 inch, 94 mm, hv class:     |
|     |         | the GoH armor_heavy_cannon class       |         | hv mean wall / calibre 0.631 (52-K 53.6/85, Pak 44|
|     |         | figure (placeholder, missed by the     |         | 80.8/128, 25 pdr 55.5/88) x 94 = 59.3 mean wall,  |
|     |         | 12-03 barrel pass)                     |         | x 0.7 (owner 119.1) = 41.5 -> 42. vickers.def:34  |

x follow-up (not changed): vickers_xx.def (and vickers_x if it has a gun line): gun 42, as above.

## Per answer

- A1 breech: towed guns have none; nothing (pz_turret has no gun_breech).
- A3 gun volume reading 0: none in batch 06 (every gun / gun_rot / gun2 reads 5..67).
- A4 car values: CARVALUES.md lists no batch 06 def; 3ro, as423, bedford x3, bedford_eng read the guide. Nothing.
- A5 carriages: note only. Open as before: trails and carriage parts named body / turret* (pdr25 turret1..3,
  qf2 body, raketenwerfer body / body2, skoda body, swg41 body1 / body2, type41 body1 / body2, type4_75mm body2 /
  body3), rows W0291, W0294, W0296, W0298, W0303, W0307, W0318, W0320.
- A6 barrels: every gun of the batch has a barrel volume. vickers changed (above). Checked and left:
  - raketenwerfer gun 20 [M] MACE 88mm-raketenwerfer43.def:17: sourced, not a placeholder; a measured wall for the
    light 143 kg launcher tube would be far thinner [I] (question below).
  - type4_200mm gun 5 [G]: kept by the gunrocket job (robz-rocket-launchers.md:85). swg41 gun 5: gunrocket crates.
  - as423 mgun1 (Breda 38): bone mgun1 has no mesh; mgun_rot2.ply is only the pintle (x 4..8 u, no tube along any
    axis within 1.5 u, measured with 01-w2\near.js). The MG is not drawn by the model: no barrel to cover (as ba64).
  - pz_turret: pz_turret.mdl is only in the game paks; a mod copy would be a new base game copy. Not done.
- A7 shields: sourced or already ordered on every gun shield of the batch (BALANCE 0zz gun table: 52-K "4 kept",
  Oerlikon "4 kept", Pak 38 4+4, Pak 43 10, Type 1 47 4.5, 25 pdr 8, 2 pdr 5, Type 96 4, ZiS-2 / ZiS-3 8, Type 41 3,
  3ro 8 [H1]). vickers_mgun shield: commented out by the cannon worker (mount had none). vickers: model has no shield
  volume (the def shield line reads nothing). pak57 shield 4 (class figure): no reference for the model (BALANCE
  "unchanged for want of a reference"); left, question below.
- A9 capitals: no capitalised volume name in any batch 06 mdl or def (names.js). type41 gun42.mdl and as423.mdl
  have capitalised BONE names (Basis, Body, WheelL1): not volumes, not changed.
- A2, A8, A10, A11: not in this batch.

## Text check (replaces sheets)

names.js over the 52 defs: every def volume line names a volume of its mdl, except as423 "crew" (first-wave
question W0338, still open). pz_turret.def: mdl only in the game paks (not checked by text).
defcheck (whole mod, E:\arsenal-tmp\wave28\FIX\06-w2\defcheck.txt): 2 findings, both flashlight
LAMP_GLASS_BONE_MISSING; none in a batch 06 def.

## First-wave owner questions: still open (not settled by A1..A11)

W0287 / W0295 / W0301 / W0317 shield renames; W0291 / W0294 / W0296 / W0298 / W0303 / W0307 / W0318 / W0320 trail
names (A5 note); W0302 / W0308 / W0319 / W0321 / W0328 / W0333 wheel type; W0290 pak57 shape; W0304 solothurn box
split; W0306 swg41 frame; W0332 shield slot guide; W0334 / W0335 3ro; W0338 as423 crew. W0299 (obice shields)
and W0329 (Vickers tripod shield) are settled: no shield mesh / historically none, and A7 done by the cannon worker.

## Owner answer to the gun batch questions (GUNQ.md): "Fix all of these as suggested."

Script E:\arsenal-tmp\wave28\FIX\06-w2\edit2.js (files re-read right before writing, latin1, CRLF kept). Backups in
the same 06-w2 backup tree. Sheets not drawn; sheets-owed.txt now lists 4 defs.

| Unit          | What                                      | Old -> new  | Source / measure                         |
|---------------|-------------------------------------------|-------------|------------------------------------------|
| raketenwerfer | launcher tube (area gun)                  | 20 -> 5     | [I] 88 mm bore, tube ~1.6 m, ~30 kg of   |
|               |                                           |             | 143 kg: wall 7.7 mm x 0.7 = 5; was MACE  |
| pak57         | shield: own line added, value unchanged   | 4 -> 4 [I]  | class figure, model not identified       |
| as423 (W0338) | new crew box in as423.mdl (bone Body,     | none -> 1   | crew 1 (G4:28-30); box x -6..30,         |
|               | Box 36 x 24 x 18, Position 12 0 -1) +     |             | y +-12, z -10..8 in body frame, inside   |
|               | {thickness 1} on the def crew block       |             | body2 / body3, driver and commander [I]  |

x follow-up: raketenwerfer_x / _xx gun 5; as423_x / _xx: copy the crew Volume block into the wreck mdl if the wreck
keeps bone Body and the crew line; pak57_xx: shield line 4.

Not renamed, listed for the cannon worker (the old names or their parts are tested or were set on purpose by the
cannonvol job, owner "Also check that all cannons have proper volume placement so that they die consistently"):
- trail parts named body*: qf2 body (W0294; volume "body" is tested in cannon.inc:364, :1389, robz_crash.inc:208),
  raketenwerfer body / body2 (W0296), skoda body (W0303), swg41 body1 / body2 (W0307; cannonvol made body1 a body
  part 2026-12-05), type41 body1 / body2 (W0318; vol_body_part_lower), type4_75mm body2 / body3 (W0320;
  vol_body_part). Renaming them to standl / standr moves them out of component body, which cannon.inc:1906 / :1956
  read for the carriage hit and the blast wreck rule: a cannon rule decision. Sides if renamed: swg41 body1 y +7.5
  = standl, body2 = standr; type41 body1 y +10.7 = standl, body2 = standr.
- pdr25 turret1..3 (W0291): tags and component body by the GodnyMod port, a cannon worker row: not re-decided.
- shield renames: raketenwerfer turret (W0295) and type41 turret (W0317): volume "turret" is tested
  (cannon.ext:93) and component turret by robz_redblack.inc:73; pak44 turret1 (W0287): component turret, same.
  skoda body1 (W0301): cannonvol calls it the upper carriage, first wave the sloped shield: needs a look.
- Still owner / later: wheel types (W0302 W0308 W0319 W0321 W0328 W0333), pak57 shape (W0290), solothurn box
  split and swg41 frame (W0304 W0306, new model shape), W0332 slot guide, 3ro W0334 / W0335.

defcheck after edit2 (defcheck2.txt): the same 2 flashlight findings, none in a batch 06 def. names.js: as423
"crew" now has its model box.

# Model fix batch 04 - cannons, second wave (owner answers 2026-12-11)

Mod: E:\RobZ Realism\robz realism mod 1.31.0, paths under resource/entity/-vehicle/cannon/.
Backups: E:\RobZ Realism\backups\modelfix\04-w2\ (one copy of each file before its change). Scratch: E:\arsenal-tmp\wave28\FIX\04-w2\.
Every changed line carries "2026-12-11 second wave", the owner words and "Was:".
Sheets not drawn (owner 2026-12-11, FASTER.md 1); defs owed a sheet: E:\arsenal-tmp\wave28\FIX\04-w2\sheets-owed.txt (15).
State read = after the cannon worker (its armorview json E:\arsenal-tmp\wave28\CFIX\avjson\cannon\, not stale for these 9 defs).
NOT RUN IN GAME. Nothing committed. x files untouched. Nothing of shape-changes.tsv undone or re-decided.

## 1. Changes

| Answer | Def(s)                                         | What was wrong                                    | Old -> new                | Source / tag                       |
|--------|------------------------------------------------|---------------------------------------------------|---------------------------|------------------------------------|
| A6     | browning_stan, browning_stan_fix,              | MG barrel volume gun (cannon worker) has own 6,   | barrel reads 7 -> 6       | owner "6 add them" (MG barrel 6);  |
|        | vickers_stan, vickers_stan_fix,                | but the armor_cannon area gun 7 (the class turret |                           | area beats own when not 0          |
|        | degtyarev_stan, degtyarev_stan_fix             | figure, a placeholder) replaced it                |                           | (eGameEntityArmor.cpp:135-137)     |
| A6     | dshk_stan, dshk_zenit                          | same, own 11 (DShK barrel, owner 119.1 figure)    | barrel reads 7 -> 11      | as above                           |
|        |                                                | hidden by area gun 7                              |                           |                                    |
| A6     | dshk_stank                                     | regression: the barrel volume read 11 own while   | barrel reads 7 -> 11      | dshk_stank.def:91 (12-03 figure)   |
|        |                                                | named "barrel"; renamed "gun" today it fell under |                           |                                    |
|        |                                                | area gun* 7                                       |                           |                                    |

Form of the fix (all 9 defs, one inserted line, same form as 155mm_mle1917.def:11): `{armor {setting "gun" {thickness 0}}}`
right after the own gun line (dshk_stank: right before its `{Volume "gun" {tags "gun"}` block). Thresholds / durability of
the area stay (only thickness is merged). x follow-up: the _x / _xx defs of these MG stands (where they carry a gun volume)
should read the same barrel figure (6, DShK 11) - list only, not done.

## 2. Answers with nothing to do in batch 04

| Answer | Finding                                                                                                     |
|--------|-------------------------------------------------------------------------------------------------------------|
| A1     | no towed gun has gun_breech; 203b4 / 280br5 left as ordered (they read gun_breech 30, not 0).                |
| A3     | no gun* volume reads 0 in the 51 defs (json scan of every gun* row); nothing to do.                          |
| A5     | note only: trails / outriggers named body or turret (W0160 W0161 W0180 W0182 W0187 W0198), flak38_wheeled    |
|        | carriage 62.8 (W0223) stay on the open list.                                                                |
| A6     | every gun in the batch has a barrel volume (gun / gun1-4 / rockets); figures are the 12-03 barrel wall rule  |
|        | (owner "sourced or approximated"); MG barrels added by the cannon worker; only the 9 read-faults above.      |
| A7     | MG stands: browning / vickers shield commented by the cannon worker (no shield on the real mount); DS-39      |
|        | shield 6 [G] ds39_stand.def kept; DShK Sokolov shield 8 kept (dshk_stan, dshk_stank); dshk_zenit has none.   |
|        | W0192 / W0203 (_fix copies keep a shield?): browning_stan_fix.mdl and degtyarev_stan_fix.mdl have no shield  |
|        | volume or bone, so nothing to keep or remove. Gun shields: all sourced ([G] / [M] / [H]) except below.       |
| A9     | no capitalised volume name in any batch .mdl or def (scan of all 33 mod mdl/def files).                      |

## 3. Questions for the owner (one line each)

- 203b4 / 280br5 (W0164 W0195, A8): towed howitzers on a tracked carriage with no engine carry an interior engine box at
  25 (tank class area); drop the box to 0 / strip its part, or keep? (not changed: under the H near-miss rules, cannon
  worker left it, no sheet to prove the box is enclosed).
- cannone7527 and 44m_buzoganyveto shields read the class figure 4 with no source (no GoH model, no web figure found):
  keep 4 [I]?
- Q5 cradle cylinders with the barrel figure (bs3_guard, lefh18 +ger2: W0196 W0234 W0241) and Q16 mixed poses
  (W0165 W0168 W0194 W0226 W0235 W0238 W0240) are not settled by A1..A11: still open.

## 3b. Owner answer to section 3: "Fix all of these as suggested." (GUNQ.md), applied 2026-12-11

| Item            | Def(s)                         | Old -> new                                    | Why / source                                       |
|-----------------|--------------------------------|-----------------------------------------------|----------------------------------------------------|
| engine box      | 203b4, 280br5                  | engine 25 (tank class area) -> 1.5 [I]        | box kept: read by tank.inc burn_by_engine 0.3      |
|                 |                                | (`{setting "engine" {thickness 1.5}}` in the  | ("203b4 tank" / "280br5 tank" blocks), tank.inc    |
|                 |                                | def armor block)                              | engine fire / spall rows, robz_nearmiss.inc engine |
|                 |                                |                                               | degrade; 1.5 = A8 soft engine figure               |
| shield [I]      | 44m_buzoganyveto               | shield 4 written out, tag [I]                 | no GoH model, no published figure                  |
| shield          | cannone7527                    | no change                                     | already sourced: def:10 [H1] difesa.it fact sheet  |
|                 |                                |                                               | 4 mm (my section 3 question was wrong)             |
| cradle (W0234)  | lefh18, lefh18_ger2            | area gun 34 -> 0; own: gun 34, gun3 34        | gun3 on bone gun = breech ring (recoils with the   |
|                 |                                | (breech ring), gun1 7, gun2 7 (cradle) [I]    | barrel); gun1 / gun2 on gun_rot = cradle           |
| cradle (W0196)  | bs3_guard                      | area gun 44 -> 0; own: gun 44, gun2 7 [I]     | gun2 box under the barrel on gun_rot (bs3.mdl:354) |
| W0241           | rule row                       | applied as above                              | GUNQ recoil / cradle rule                          |

Not changed, listed (GUNQ: do not rename a name the scripts test):
- Naming rows W0160 W0180 (trail named turret), W0161 W0182 W0198 W0187 (trail / outriggers named body), W0173 W0177
  (shield named turret), W0214 (shield_front): cannon.inc tests "turret" (8 rows), "body" and "shield_front" (8 rows),
  robz_redblack.inc tests turret -> for the cannon worker. W0193 (one naming rule) waits on the same.
- Mixed poses W0165 W0168 W0194 W0226 W0235 W0238 W0240: need new model shapes / poses (mesh work), not a text fix.
- For the cannon worker: burn_by_engine 0.3 on 203b4 / 280br5 lets a hit on the dummy engine box start a fire on a gun
  with no engine or fuel; the 1.5 figure makes such hits easier. Suggest dropping burn_by_engine from those two blocks.
- bs3.def (not in batch 04) shares bs3.mdl: its gun2 cradle still reads the area gun figure; same fix owed there.
- x follow-ups: bs3_guard_x / _xx, lefh18 x defs (gun1 / gun2 at 7), 203b4_xx / 280br5_x / _xx engine (1.5), 44m _x / _xx
  shield 4 - list only.

## 4. Checks

- defcheck (whole mod, as64, after the edit): 2 findings, both flashlight lamp bones (LAMP_GLASS_BONE_MISSING), none in batch 04.
- Name check def against mdl for the 9 changed defs (E:\arsenal-tmp\wave28\FIX\04-w2\namecheck.js): no def name missing
  from its mdl; reverse: degtyarev_stan.mdl shield has no def block (area shield 6 covers it, fine); dshk_stan.mdl is a
  game file (its gun is a def-level text volume, cannon worker json notInModel empty). The change adds no volume name.
- No sheets, no avdiff (owner 2026-12-11). Not run in game.

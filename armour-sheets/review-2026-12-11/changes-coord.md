# Wave 28 second wave: coordinator changes (shared files + 3 trial units), 2026-12-11

Nothing was run in the game. Nothing committed. No x file changed. Cannon scripts (cannon.inc, robz_redblack.inc,
robz_frag.inc, robz_rocket_launchers.inc) and the pz_turret copies not touched. Backups of every changed file:
E:\RobZ Realism\backups\modelfix\coord\<path in the mod>. Scratch, scripts and json: E:\arsenal-tmp\wave28\FIX\coord\.
Recipes for the unit workers: E:\arsenal-tmp\wave28\FIX\BREECH.md (READY) and ...\FIX\CARVALUES.md.

## 1. Changes

- A1 properties\tank_unarmed.ext: new defines robz_breech_box (gun_breech shape; a def can resize it before its
  class macro) and robz_breech_none (skip: no_target, able clear); new_components gun_breech reads the define.
  {Box 10 10 10} -> ("robz_breech_box") with default {Box 10 10 10}: same for untouched defs (kv1 avdiff 0 real
  rows); file +20 lines.
- A1 trials (size define 10 7 7 + place line on the elevating bone) [I]:
  pz4h.def gun_rot -10 0.14 -1.28; stug3g.def gun_rot -12.37 -0.34 0.08; m3grant.def gun_rot2 -10 -0.29 0.53
  (main 75 mm in the sponson). Was: bone additional_components/gun_breech at the model origin.
- A3 m3grant.def gun_breech "3 give value": 0 -> 26 (own gun figure).
- A4 properties\car.ext armor_car "4 guide": body 4 -> 2, cabin 1.5 -> 2, engine 6 -> 1.5, wheel 2 -> 0.5,
  bed 2 and fuel 2 kept; old lines kept as comments; thresholds, calibre gates, koefs kept.
- R07 properties\car.ext: dead "shiel2" in the shield volumes line (willysat.mdl mod copy names it shield2,
  "shield2*" catches it): line without "shiel2", old line commented.
- R02 engine_2.vol in btr\np_sdkfz251_1, car\np_sdkfz251_1, btr\np_sdkfz251_9 (identical copies): side bytes of
  faces 10, 11 bottom (6) -> rear (5); the exposed nose belly plane group reads rear 8, was bottom 0.1. 2 bytes each.
- R14 tank_medium\m3grant\engine.vol: all 12 faces re-tagged by outward normal (deck top, belly bottom, front
  end front, rear end rear, sides left / right); it was authored turned. Deck read front 25 -> top 25; front end
  read right 38 -> front 40; left side read bottom 25 -> left 38.
- R14 m3grant.def armor_engine: t(25 38 38 25) -> t(40 38 38 25) (real front back; old line commented).
- A10: no change needed. pz4f texts already read "PzKpfw IV Ausf. F2": desc/mod/entity/ger/v4.inc:31,
  desc/mod/squad/unlisted.inc:254, info/mod/carddesc/squad.inc:845; card body entity.inc:306 names only the gun.

Vol edits: script voltag.js on tools/lib/model/vol.js (round-trip checked, length same, only side bytes).

## 2. Checks

- armorview (json in coord\after, coord\after2, carafter): trials gun_breech ids pz4h .../gun_rot/gun_breech,
  stug3g .../gun_rot/gun_breech, m3grant .../gun_rot2/gun_breech, all interior true; reads 25 / 33 / 26.
- avdiff: trials only gun_breech rows + highlights_mto line shift; m3grant engine front 25 -> 40 only; the three
  np_sdkfz251 copies 0 rows from the tag change (btr np_sdkfz251_1 body rear 8 -> 5.5 is batch 02, older json).
  volinfo after: engine_2 plane groups rear>rear 1.63 m2 (was rear>bottom); m3grant engine every face own = read.
- car.ext: 68 defs redrawn, every car-area row reads the guide (CARVALUES.md).
- sdllint, ialint (--game), check.js --target as64 --fast: same findings as before the first edit (3 / 8 / 33),
  verdict LOADS_STATIC (static only).

## 3. Not done, for the unit workers or the owner

- np_sdkfz8_body.inc glass line (R07): works now from both defs; moving it needs def edits (unit worker, cosmetic).
- m2halftrack_2 open-top block (R02): needs the otfinal ot_floor box in m2_2.mdl + def block like m2halftrack.def:
  161-167; per-unit files outside my 3-unit limit: unit worker.
- Area gun 25 on racks / mortar tubes (R01, R03 Wanze W0115): %gun is a class macro argument for every gun*;
  no simple shared opt-out. Per def: name the volume outside gun* (gun_carrier "mortar") or the {armor {setting
  "gun" ...}} trick (swg41.def). Same for 120mm_l50 (W0156 W0933 W0155).
- gun_breech on unarmed vehicles (R03 W0154, R15 W0742, R12 W0596): opt-out now exists, `("robz_breech_none")` after
  the class macro (BREECH.md step 6); per def by the unit workers; m4a3m should switch its hand form to it.
- internal_components etc. on L3 / sdkfz303 (R10, R12): place form in BREECH.md step 7, per def.

## 4. Questions for the owner

- Motorcycles: moto.ext + moto.inc (body 1.5, wheel 2) not changed by A4. Bring them to the guide too?
- Car thresholds: body pierce threshold 3 now sits above thickness 2; calibre gates and koefs kept. Review?
- Two-gun tanks: one gun_breech (main gun) only; a second breech for the small gun?
- bm8-48 / np_bm31 2.5 on body and cabin: same source as bm13, or bring to 2?
- engine_2 belly faces 10 / 11 read rear 8 now (the request); if they are meant to be inside the hull, say so.

## 5. x files follow-up

- gun_breech: wreck defs do not call the class macros; copy the place line only where a wreck names gun_breech.
- m3grant engine.vol: no other mdl names m3grant/engine.vol and there is no x copy; nothing to follow up.

# Wave 28 model fix, picks job: owner "do as you think for these" (2026-12-11)

The owner saw the second-wave questions with the coordinator picks and answered "do as you think for these".
Every edit carries `; 2026-12-11 owner: "do as you think for these": <what, why, source>. Was: <old>`.
Nothing was run in the game. Nothing committed. No x files, shared files, set files, mantlets or off-limits units.
Backups: E:\RobZ Realism\backups\modelfix\picks\<path rel MOD> (7 defs). Edit scripts: E:\arsenal-tmp\wave28\FIX\
picks\edit.js, edit2.js (latin1, CRLF kept, anchors checked by line + prefix, once). Before json: FIX\picks\before\.
After sheets: review-2026-12-11\after\<kind>\ (7 defs); json FIX\picks\after\. All under resource/entity/-vehicle/.

## Changes

| pick| unit (def)           | old -> new                                         | tag | source / reason              |
|-----|----------------------|----------------------------------------------------|-----|------------------------------|
| 1   | m4a3e8_fury          | engine block: base 0.1 -> 10; rear, left, right,   | [I] | changes-15-w2.md A8 form:    |
|     |                      | top, bottom 0.1 lines commented out; front 10 kept |     | interior engine 10 on all 6  |
|     |                      | => engine reads 10 on all six slots                |     | slots like the other Shermans|
| 2   | gun_carrier_3_inch   | define robz_breech_box {Box 7 7 10} and place line | [I] | mortar: muzzle-loaded, no    |
|     |                      | {Bone "gun"} {Position 3.70 -0.52 4.89} commented  |     | breech block; BREECH.md      |
|     |                      | out; ("robz_breech_none") added after the class    |     | step 6. gun_breech 25 -> not |
|     |                      | macro                                              |     | hit                          |
| 2   | ha-to                | define {Box 10 7 7} and place line {Bone "gun_rot"}| [I] | as above (Type 4 300 mm).    |
|     |                      | {Position -51.58 -16.81 0.03} commented out;       |     | gun_breech 30 -> not hit     |
|     |                      | ("robz_breech_none") added after the class macro   |     |                              |
| 3   | l335                 | gun 15 -> 6, gun1 15 -> 6 (old lines commented,    | [E] | MG barrel rule 6 (8 mm Fiat  |
|     |                      | new lines below; component "gun" of gun1 kept)     |     | MGs); changes-10-w2.md q5    |
| 3   | l335c                | no change: its "gun" is the 20 mm Solothurn cannon |     | barrel rule, not an MG; no   |
|     |                      | (10, barrel wall rule 2026-12-03), no gun1         |     | gun1 volume                  |
| 4   | sdkfz8               | engine own {thickness 2} -> 1.5                    | [E] | car guide engine 1.5         |
|     |                      |                                                    |     | (CARVALUES.md; 03-w2 q)      |
| 5   | t20, t20_fin (W0422) | internal_components: model origin, 1 m up (showed  | [I] | BREECH.md step 7 place form  |
|     |                      | through the open top) -> {Position 18 0 11}: centre|     | as on L3; box now interior   |
|     |                      | x 0.9, y 0, z 0.55 m in the front lower hull       |     | (avdiff INT false -> true)   |
|     |                      | (body2, driver / transmission bay). turret_drive,  |     |                              |
|     |                      | vertical_drive, transmission moved to the same     |     |                              |
|     |                      | place (they stood at the same spot and showed once |     |                              |
|     |                      | internal_components moved). Value stays 0 (no      |     |                              |
|     |                      | armour value), like every new_components box       |     |                              |

## Pick 5: carrier plates (Universal Carrier and T-20 families)

Checked every def against base Gates of Hell (-vehicle.pak, read only): universal_carrier_mk1.ext and wasp_mk2c.ext
(body1-5 10, glacis top 7, engine 10), finland/btr/t20_fin/t20.ext (body1-2 and engine 10, bottom 7). GoH figures
for these hulls are rolled plate, so real mm = GoH mm 1:1 (RULES.md A2). Historical check: Universal Carrier 7-10 mm,
T-20 Komsomolets 7-10 mm (common references); both hulls are riveted / welded rolled plate, no cast part, so the
cast rule A1 (RULES.md:54) does not apply to any value here.

| def                       | reads now (before json, no change made)                                | tag      |
|---------------------------|------------------------------------------------------------------------|----------|
| universal_carrier, _ptrs  | hull 10 front / sides / rear / floor, glacis-deck top 7, open bays 0.1 | [G][V]   |
|                           | top, inner faces 0.1; engine 5 (interior, A8); tracks 20               |          |
| wasp, gun_carrier_3_inch  | plate volumes body1-12 10, tub 10 with front 7; engine 5; tracks 20    | [G][V]   |
| t20, t20_fin              | body1-5 10 (top 7), floors 7, seat box / deck 7, open seats 0.1;       | [G][V]   |
|                           | engine 5; tracks 20                                                    |          |

These already carry real armour plates from wave 1 ("Assume goh is right", 2026-11-30); nothing read soft car
figures. The two defs that do read car figures are not armoured vehicles and were left alone:
- universal (car/universal): the Soviet "Universal" farm tractor (U-1 / U-2; model file U1_new.max in a "tractor"
  folder, unit.reg structure "traktor", 4 wheels, 2 t). body 2, engine 1.5, wheels 0.5 are right for it.
- k50_tractor (car/k50_tractor): Hanomag K 50 crawler tractor (model file hanomag_k50.max, 4.75 t, 7 km/h); not a
  T-20. Owner chose "opel" figures for it on 2026-12-03 (body 2, engine 1.5); not re-decided.
- k50: no def of that name in the mod.
No per-def override form or shared-file change was needed.

## Breech check (defs of changes-01/02/03/07/09/10/11/15-w2.md, after json + measurelib)

Method: for every def with a placed gun_breech, the place line from the def / body inc, the bore axis of the main
barrel on its elevating bone (coord\measurelib.js), along-bore position of the box centre, signed to the vehicle
front (picks\bsign.js, bone1.js; result picks\bsign.txt); plus interior flag and turret volume boxes (bcheck.js).
- Ahead of the trunnion: none. Every forward gun has its box centre 0.15-1.41 m behind the trunnion. lvt4 (hand
  fix) confirmed right: there measurelib takes the bore direction reversed (short barrel), which is what made
  breech.js print +5. m3stuart_early / _eng (place line in m3stuart_e_body.inc, Position +3 on gun_rot) is NOT a
  slip: bone x points back on that model, the box centre is 0.15 m behind the trunnion.
- gun_carrier_3_inch: vertical mortar, no fore / aft sense; replaced by robz_breech_none (pick 2), as ha-to.
- Not interior: grille, ho-ni2, marder_3h (open-top fighting compartments; kept, pick 6).
- Doubtful rows, no change: m3stuart_early, m3stuart_eng: box front face at the trunnion lies 0.13 m past the
  turret plate box, inside the mantlet volume; interior true. m18, m26_pershing(_vet), m26e4(_ace): box outside
  the single "turret" volume box but inside turret1 / the turret union; interior true. Fine as they are [I].
- Sign slips fixed: none needed. No breech file changed by this check.

## x file follow-up (after owner review, not changed now)

- sdkfz8_xx.def: engine {thickness 2} -> 1.5 (wreck takes the living value).
- m4a3e8_fury_xx: no own engine block in the wreck def; nothing unless the x step finds one.
- l335_xx: no gun / gun1 volumes in the wreck; nothing. gun_carrier / ha-to / t20 wrecks: no gun_breech or
  internal_components lines; nothing.

## Checks

- avdiff before -> after (FIX\picks\avdiff.txt): fury engine 5 slots 0.1 -> 10; gun_carrier / ha-to gun_breech GONE
  on the gun bone, NEW at additional_components "not hit by shells"; ha-to hole_bod rows only a def line shift;
  l335 gun / gun1 15 -> 6 (12 rows); sdkfz8 engine 2 -> 1.5 (6 rows); t20 / t20_fin internal_components INT
  false -> true (only row). Nothing else.
- armorview 7 ok, 0 problems. defcheck (as64) on the mod: 0 findings on these defs (2 elsewhere: flashlight.def).
- After PNGs looked at: t20, t20_fin (the four boxes dashed i6-i9 in the front lower hull, nothing at the open top).
  Others checked through json and avdiff.
- Nothing was run in the game.

## Seen, not in the picks

- universal (farm tractor) carries the Universal Carrier gear ratios and 48 km/h source in its speedset comments
  (2026-12-04 speed23); the U-1 / U-2 tractor was far slower. Speed job follow-up, not changed.

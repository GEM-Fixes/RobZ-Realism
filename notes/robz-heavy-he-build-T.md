# Build T: components and tags audit (wave 27, 2026-12-10)

Owner (2026-12-10): "Make sure all components are part of their right group and with the right tags as well, you
had mentioned tracks before". Serves plan point 5 (one wear pool per part, fed by the part of the FIRST volume met).

## Scan
- Script: E:/arsenal-tmp/wave27/T/scan.js (read only; tools/armorsim/armordata vehicleArmor, mod loose tree over the
  AS2 install, mode mp). Result scan.json, list faults.txt; before-fix copies scan_before.json, faults_before.txt.
- Engine rules used [V, code]: a volume's part = its {component}, else the part named like its first tag
  (eGameEntityVolume.cpp:167); a second {component "x"} block merges tags into the same part (eActorSerialize.cpp
  :266-286, eVehiclePart::Read); `if volume` tests volume tags, `if component` tests the part's tags (eIA_If.cpp).
- Scanned: 1721 .def files under -vehicle/btr, cannon, car, tank_heavy, tank_light, tank_medium, mortars,
  mg_tripods, single_only; 669 entities with a model and parts (planes, boats skipped): 306 tanks and SPGs,
  93 armoured cars and half-tracks, 68 cars and trucks, 195 guns (cannons, mortars, MG mounts), 7 motorcycles.
  10961 model volumes, 9709 of them with a plate above 0.

## Fault kinds (before the fix; counts by script)
```
kind                                                          count  fixed  left
------------------------------------------------------------  -----  -----  ----
plated volume in no part (body/turret/gun/wheel by name/tag)    225    137    88
volume in the right part, part tag missing (body/turret/
  engine/track that scripts test)                                27     27     0
mantlet in no part (component "mantlet" or none, no such part)  244      0   244
gun volume, entity has no gun part                               24      0    24
deliberate cross-group pairs (pak38, pdr25, pak44, kblitz,
  m4a3m roller)                                                  19      0    19
track left/right mix-up                                           0      -     -
track part without tag "track" or "mover"                         0      -     -
tank class flag props: none (sdkfz301wanze)                       1      0     1
tank class flag props: two                                       0 (the 4 hits are "heavy tow", one tag)
```

## Fixed (116 .def files, 164 volume lines; tools: E:/arsenal-tmp/wave27/T/fix.js, dry run default, --write)
- Volume joins its part (137): turret 48 (cupolas of Pz III/IV/V/VI, IS-2, Pz 38(t) B, Pz II F, Mk II; turret1-2 of
  37 mm Flak 36, k18, ML-20; M4A2 76 W turret2), gun 43 (gun_rot / gun_rotN of 35 guns and tanks, flak38 gun1-4,
  sdkfz234_3 gun1), body 42 (body1-6 of l335, l335c, bt5, hetzer x3, bishop, m4a3m x3, flak38, m8, 52-K x3, cars,
  tripods; StuG / StuH cupola tagged body), cabin 2 (3ro cabine, blitz3_6eng_ger2 cabin1), bodyback 2.
- Tag only (27): "body" on KV-1 / KV-8 body2-3 (12), "turret" on M19 turret1-8 (8), "engine" on engine2/3 (3),
  "track" on 203b4 and 280br5 trackl / trackr (4).
- Each change is one line `{volume "<name>" {component "<part>"} {tags "<tag>"}}` before the closing brace of the
  entity block, with a dated comment and a Was line. Thickness unchanged: the armour area is found by the FIRST tag,
  which stays the volume name. Backups: E:/RobZ Realism/backups/heavyhe/T/<same path>. Log: fixlog.txt.
- Effect to expect: hits on these volumes now run the rows of their part (gun / turret / body breaks, body rows,
  spall rows) where they ran none or the hull fallback before (robz_pool_part counted a gun_rot hit as hull).

## Left for the owner (recommendation in brackets)
1. Mantlets: 244 mantlet volumes are in no part (macro armor_mantlet gives {component "mantlet"}; no such part).
   The tag mantlet_gun already sends them to the gun rows. [Set {component "gun"} in armor_mantlet /
   armor_spa_mantlet (tank_unarmed.ext) so the gun pool gets mantlet hits; a mantlet {component break} then breaks
   the gun. Or keep it and let the new pool table map mantlet_gun to the gun pool. I recommend the macro change.]
2. Armoured cars: armoredcar.ext gives only body, engine, wheels. 10 armoured cars have a turret volume but no turret
   part, 14 a gun volume but no gun part (humber, sdkfz222, staghound x3, ab41, type93scout, np_t48 x2, np_m15a1,
   np_sdkfz250_9, np_sdkfz8_flak ...). Plan point 5 counts a turret pool for armoured cars: it has no part to feed.
   [Add {component "turret"} and {component "gun"} to armoredcar.ext; turret and gun could then break.]
3. Cars with a gun mount (3ro, as423, isuzutx40_mort) and MG tripods / mounts (maxim, vickers, bredaM31, browning x2,
   maxim_1910_30, type92 x3, 303_vickers x2): gun or turret volume, no such part. [Same as 2, per file.]
4. Towed-gun wheels: 24 wheel volumes in no part (61-K, maxson x2, dshk_stank, bofors, pm_38 / sgrw_42 x4, maxim
   1910, sg43). Plan point 5 gives guns no wheel pool. [Leave.]
5. Second guns: Grant (grant_m3, grant_m3r) gun2, ho-ri gun_rot, Sturmtiger gun2 ({component "mantlet"}): in no
   part; staghound_e1 gun2. [A part "gun2" with tags "gun2 gun" per vehicle, as m3grant.def has.]
6. Deliberate pairs, kept: pak38 turret in part gun (tags turret gun), pdr25 turret, turret1-3 in part body (tags turret
   body), pak44 / kblitz gun_rot in part turret, m4a3m wheels in part roller, plate_mantlet / kv1s mantlet2 in turret
   (the plate behind the mantlet, owner 2026-12-06). [Keep.]
7. sdkfz301wanze has the props tank but none of light / medium / heavy: no class flag, so class rows and the floor
   rule skip it. [Add "light".]
8. N-653 Maus: no Maus entity in the main mod or in the AS2 game files; the "maus" block of new/tank_sounds.inc only
   acts for a sub-mod unit. [Add super_heavy_tank to robz_pool_floor_test anyway (set file, not mine).]
9. N-643 (a) cannon.ext turret_repair box (0 mm, part turret) unchanged (blast-fix item, not this order).

## Track finding (N-638)
N-638 is not a fault. components_tank (tank_unarmed.ext) adds trackleft / trackright without tags, but the
("tracks") macro of vehicle.ext, read by the same entity, gives both the part and the volume the tags "mover" and
"track", and a second {component} block adds to the existing part instead of replacing it (eActorSerialize.cpp
:266-286). The scan finds all 306 tanks and every half-track with both track parts tagged track and mover, every
track volume in the part of its own side, and no left / right mix-up. The only track volumes without the volume
tag "track" were trackl / trackr of the B-4 and Br-5 tracked guns (fixed). So `{if component "track"}` in
robz_crash.inc is true on a direct track touch [I: code and data, not run in the game].

## Not determined
- Whether 60+ gun volumes that share one gun part are barrel pieces of one weapon or separate guns: only names and
  {place "gun2"} were read, not the weapon chain.
- Game behaviour of the new part lines: not run ([T]: one shot on a Pz IV cupola and on a 6-pdr gun_rot; game.log).
- Sub-mod units were not scanned.

## Checks
- Rescan after the write: all 164 edits read inside the entity block (the 137 + 27 faults are gone, nothing new
  apart from scanner labels: StuG / StuH cupola in part body is by its own tag "body").
- Each file: CRLF kept, only the inserted lines differ from the backup, braces balance (checked by fix.js).
- tools/ialint: 8 findings, none in my files (all in set files). tools/check (target mowas2): 5 crash-class
  findings, all in set files of other workers (safety_open.inc:143 open define, vehicle.inc:1282 joint define);
  none of the 116 changed .def files appears in any finding.

## Second job (2026-12-10, coordinator items 1, 2+3, 5, 7)
Script: E:/arsenal-tmp/wave27/T2/edit.js (dry run default, --write; edits1-3.json). Backups:
E:/RobZ Realism/backups/heavyhe/T2 (20 files). Owner rules applied: "mantlet should be its own component";
"alternative fire modes do not need their own components".

Applied
- Part mantlet: tank_unarmed.ext components_tank (RepairTime repair x 35, as gun) and armoredcar.ext.
  229 of 247 mantlet volumes now feed it (the macros already said {component "mantlet"}); 8 mantlet1 volumes
  joined it per def (l335, l335c, l35lf, stug3g x3, stuh42 x2). Not moved: 14 mantlets set to part gun and 4 to
  turret by earlier per-def decisions (grant x2, su76 x2, hetzer x2, jagdpanzer_iv x2, flammpz38, ho-ri_1 x2,
  su122, np_sdkfz251_9, sdkfz250_11; kv1s x3 mantlet2, sdkfz7_2) - owner call.
- armoredcar.ext: parts turret 90 s, gun 42 s, mantlet 42 s (light tank x 0.8). Tank rows start working on
  armoured cars: gun and turret break / destroy, turret jam (ik_enable turret), robz_rb_again turret 0.3 / gun 0.2.
- Gun cars with place gun and props with_gun: 3ro, as423 (gun, turret), isuzutx40_mort (gun); rocket trucks
  bm8-48 (gun, turret; alert robz_rl_no_component) and bm13 (turret). gun_rot to gun: np_t48 x2, ho-ri;
  turret1 to turret: np_sdkfz250_9. sdkfz301wanze: props light.
Not applied (report)
- MG mounts (maxim, vickers_mgun, bredaM31, browning x2, maxim_1910_30, type92 x2, type1, 303_vickers x2): weapon
  place is mgun; no script turns place mgun off on a gun part, so the part would break with no effect.
- Second guns: Grant gun2 = turret 37 mm (own bone gun2_rot, own place gun2): separate gun, but no script ties
  a gun2 part to place gun2 (vehicle.inc update_gun: gun only), no robz_rb_again row. Needs set rows first.
  ho-ri: the 37 mm has no volume; nothing to add. Sturmtiger: 380mm_rw61 and _2 are fire modes of one barrel,
  no gun2 part (owner rule); its volume gun2 (bone gun) stays in part mantlet by its def. staghound_e1 gun2 =
  Tulip rails (own bone): separate, same script gap as Grant.
Engine (code read, [I])
- A pierce never breaks the mantlet (koef 99999). Blast: armorsim shows no mantlet break on pz4h / m4a1.
- A broken / destroyed part loads <unit>_x / _xx and shows that model's view of the bone of the part's first
  volume (eActorComponent.cpp:200-300). 61 units have the mantlet on bone turret or body and a wreck def: a
  script that breaks the mantlet part may show a wreck turret or hull [T]. Damage picture: optional
  <scheme dir>/mantlet.mtl, none needed (eActorComponent.cpp:62). No engine code reads noDestroyedView.
- Elevation: no data-only jam. Part vertical_drive exists but nothing reads its state. Script lever:
  {ik_enable "gun_rot" 0} (eIA_Skeleton.cpp:291), as tank.inc:557 jams the turret [T].
- work / broken / destroyed "x" without a count are true when no part x exists (eIA_If.cpp:835).
Set lines for other workers (not edited)
- robz_redblack.inc:74 after the gun row: else component "mantlet" ("robz_rb_cur" k(0.1) p(mantlet) r(empty))
- general_scripts_defines.inc {on break} (~1800): no mantlet branch (elevation / gun effects: pool worker CD).
- vehicle.inc:1776 with_gun: gun2 rows if Grant / staghound_e1 get part gun2.
armorsim (100 runs x 5 hits, before -> after; never-within-5 shares)
- pz4h 75 AP mantlet: gun broken hit 1, destroyed never 20% -> same. HE: destroyed never 82% -> 75%
  (seeds 2-4: 76/81/78, noise). m4a1 HE 60% -> 64%, AP same. No mantlet part event.
- humber 20 mm AP turret: gun broken - -> never 30%, turret broken - -> never 34%. sdkfz222 similar.
- grant gun2 75 AP: no change (gun2 still no part).
Checks: 20 files, CRLF kept (an early write left CR CR LF in 5 car defs; fixed against the backups), braces
balance. ialint: same 8 findings as before, none mine. check (mowas2): 3 crash-class (vehicle.inc:1282 stale
define), none in the 20 changed files.

## Third job: mantlet plate-behind rule (2026-12-10, backups/heavyhe/T3)
Owner: "mantlets are their own thing as long as a turret plate is behind them, this was established before".
Record: robz-armour-split-outlines.md 6.8 (2026-11-29): plate behind -> own plates, gun, no spall; no plate ->
"it stays turret and stays in the spalling". N-535/N-536 list the 24 rows without the 0.1 mm plate.
Survey: mantletplate.js dry run, 7x7 rays, 262 live mantlet volumes (wrecks left out).
- Plate behind: 252. 236 were already part mantlet. Moved 12 from gun to mantlet: ho-ri_1 x2, su76,
  su76_guard, flammpz38, hetzer, hetzer_ss, jagdpanzer_iv_l48(_ss), su122 mantlet2, grant_m3(r).
  Kept: kv1s, kv1s_42, kv1s_guard mantlet2 stay turret (cheek, N-538); is3 is game-only (not edited).
- No plate behind: 10. Moved 9 to body (no turret bone): sdkfz250_11, marder_3h, hummel,
  m12gmc and m12gmc_vet (mantlet, mantlet1, mantlet3). sdkfz7_2 stays turret, unchanged.
Doubtful [I]: hummel (19 of 43 rays hit body, made body), wespe x2 (25 of 39, kept mantlet),
grant (31 of 49, made mantlet).
Open: the 9 no-plate volumes still carry mantlet_gun; the record keeps them in spalling (tag not edited).
Check: armordata shows all 21 volumes in the new part; 16 defs, CRLF, braces OK.

## Fourth job: fuel tags (2026-12-10, backups/heavyhe/T4)
Owner: "Vehicles should be tagged petrol or diesel". Tags fuel_petrol / fuel_diesel, one {tag} line at the
end of each def (472: btr, car, tank_*, mk10_single); read by robz_fuelfire.inc. Existing tag ff_diesel
(safety_fire.inc) was on 91 defs (B22): kept, and completed on 14 diesel defs that lacked it; 9 defs my
table had as petrol carry it and are diesel (sdkfz234 family x8, mk3_43): fixed.
Counts: petrol 367, diesel 105, doubtful [I] 32 (20 petrol, 12 diesel).
Doubtful: ba11, steyr_rso, type93scout, fiat35, fiataa35, isuzutx40 x6, chi-ri(_2), ho-ri(_1),
m3stuart_early/_eng, m149(_vet), m36b1 (petrol); ha-to, ho-ha3mgun(_single), fiat626 x3, k50_tractor,
pzkpfw756, ss-d, ss-ki(_single), t34m (diesel).
Checker E:/arsenal-tmp/wave27/T4/fuelcheck2.js: none 0, both 0, ff_diesel mismatch 0.
Not tagged: boats, planes, towed guns, wrecks, sub-mods.

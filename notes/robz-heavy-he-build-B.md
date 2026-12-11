# RobZ heavy HE build, worker B: truck engine hit count (plan point 6), 2026-12-10

Files (ie = resource/set/interaction_entity), backups in E:\RobZ Realism\backups\heavyhe\B\:
- ie/car.inc +20 lines, block {"car"} only. New-file line ranges: 82-86 (bullet rows: call robz_car_ec_engine
  after the class rows), 100-102 (AT rifle row), 121-128 (shell -> robz_car_ec_kill, 20 mm zenite ->
  robz_car_ec_engine), 376-379 (on repair: engine -> robz_car_ec_clear). blast_hit, blast_body, break_armor and
  break_armor_again untouched.
- ie/robz_redblack.inc +124 lines appended (block "car engine hit count"): tunable table at its top, defines
  robz_car_ec_step / _by_class / _clear / _black / _red / _engine / _kill.
- No new include (robz_redblack.inc is already included before car.inc).

Built: tags ec_1..ec_6 (cap 6). Steps per engine pierce: pistol 0, rifle ball / AP / incendiary 1, HMG and HMG
incendiary 2, AT rifle 4, 20 mm (zenite, no ptr) 4, shell = engine destroyed at once. Red at 3-5, black at 6.
No fire from the count; old break rolls and fire rows kept (plan: early luck). Repair of the engine clears the count.

Alerts (all in robz_redblack.inc):
- robz_car_engine_count: engine works but count is 3+ (repair reset missed); count cleared.
- robz_car_engine_red_failed: count reached red, engine still works after break.
- robz_car_engine_black_failed: count 6 or shell hit, engine not destroyed after destroy.
- Bullet without a class: the existing robz_sa_car_row_missed in car.inc (adds nothing to the count).

Differences from the plan:
- robz_rb 0.5 on a red engine NOT added to the pierce rows: with it black came at about 4 rifle rounds, against
  the plan test "black at 6 within 1". The count does the black step.
- Plan alert "count above 10" replaced by robz_car_engine_count (count capped at 6, so above 10 cannot happen).
- 20 mm (zenite) weight 4 is my pick; the plan names only AT rifles and shells.

Simulator x13 (MG42 7.92 AP belt, 30 rounds, 100 m), out E:\arsenal-tmp\wave27\B\before and \after:
- before NEW: brk 1/5/13, dstr 25/26/28, out never 100 %
- after  NEW: brk 1/3/3, dstr 6/6/6, out never 100 % (immobile, not out), no alerts.
Not run: HMG, rifle ball, AP rifle at 50 / 300 m (casecompare has only the x13 ammo). ialint: no finding in
these files. Game check [T]: MG 42 at 100 m into a parked Blitz front, count rounds to red and black; check
that pierce fires once per round on the engine (two faces) in game, else the count runs twice as fast.

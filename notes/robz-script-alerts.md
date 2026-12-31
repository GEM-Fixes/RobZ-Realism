# RobZ Realism: error alerts in scripts (rule, mechanism, naming, list)

Written 2026-11-29 (wave 3, part `alerts`); extended the same night (wave 4, part `alerts2`: alerts that cost a
little, the owner's ERROR 1 / 2 / 3 renamed and logged, static check S4). Loose tree `robz realism mod 1.31.0` only.
Nothing here has run in the game: every "a tester sees" line below is [T] until a run shows a `ROBZ-ALERT` line in
game.log.
Tags: [V] read in a file or the engine source, [I] inferred, [T] needs a game run.

## 1. The rule

The owner, 2026-11-29, word for word:

    "Also add to rules and for this to add error alerts to any scripts where something unexpected could
    happened. All named and described, be thorough."

and, asked whether alerts may cost a small test or one timer per shot: "1 yes".

As a standing rule for every script written or changed for RobZ Realism:

- Every place where something unexpected could happen gets an alert: a branch that should never be reached, a value
  outside its expected band, a missing tag or entity, two handlers that disagree on a state.
- Each alert has one name and a description, and is listed in section 6 of this note.
- An alert never adds a flag name. The flag table is at 120 of 128 since W5 (2026-11-29, BALANCE 0zzd; it was 127
  before): check with `ialint <mod> --game <AS2 install>` (FLAG_TABLE n of 128; it warns at 126-127 and fails at 128);
  mod-only ialint STATS reads 95 flag names, 6 able names. A 129th name stops the
  game from loading (`Number of tagged flags overflow (128 is maximum)`, limits INT-10).
- Cost rule (from 2026-11-29, owner "1 yes"): an alert may cost a little: at most ONE small test (one condition) or
  ONE timer per shot or per hit. Never per-frame work, never a loop, never a tag or a flag, and never a change to
  what the script does: the alert branch holds only the `con` line. Free alerts (in a branch that is already the
  unexpected one, such as the final `else` of a chain) are still the first choice.
- Each alert row in section 6.1 states its cost: none / one test / one timer.
- Where even that cost would be needed on every frame, or no script runs at the place, the check becomes a static
  check (section 6.2, run before a release) or is listed in section 7 with the reason.
- If this note did not exist when a script was written, the place is marked `; ALERT-TODO <name>: <description>` and
  turned into a real alert here later.

## 2. How a script can raise an alert (what the engine offers)

### 2.1 Interaction scripts (`resource/set/interaction_entity/**`)

| action / means          | what it does, where it shows                                          | engine (AS64 src)                                   | original game (mowas_2.exe)                               | MP safe | cost | flag name |
|-------------------------|-----------------------------------------------------------------------|-----------------------------------------------------|-----------------------------------------------------------|---------|------|-----------|
| `{con "<text>"}`        | one line of text. Always to game.log (con_file default 1); on the console only with `con_debugs 1` (default 0). No entity, no values in the line | eIA_Generic.cpp:223-234 (eCon); gem/core/eConsoleWriter.cpp:19-23, :84-113 | known: vanilla gamelogic.pak set/interaction_entity/car.inc:391 `{con "big explosive"}` loads [V]; same console vars in the exe strings (con_file con_debugs ...) [V]; their defaults there [I] | yes: writes text only, no game state [V code] | one string + one flushed log write per call | none |
| `{damage_report "<part>" "<text>"}` | floating text over a vehicle or soldier, only for the actor's own local player, only with the option "show damage messages" on; never in game.log. A later report on the same entity and part within 1 s replaces the text. The text goes through the localization lookup; a text that is no key is shown as written | eIA_Actor.cpp:970-992; gui/ui_damage_report.cpp:144-172; gem/core/TextLocalization.cpp:81-95 | known: the owner's damage-check reports use it (section 6.1, was ERROR 1 / 2 / 3) [V] | yes: UI only, reads the local side [V code] | one UI message | none |
| `{log "<text>"}`        | NOTHING: reads the text and does nothing (ialint INT_LOG_NOOP)        | eIA_Generic.cpp:58-67                               | same keyword                                              | -       | -    | none |
| `{tags add "alert_x"}`  | a tag on the entity; other scripts can test it with `tagged`          | eIA_GameEntity.cpp:755-781                          | known                                                     | yes (all clients run it) | changes entity state | none, but it IS state: not used for alerts |
| `{spawn "<fx>"}`, `{play_sound}` | a visible effect or a sound at the entity                    | eIA_Generic.cpp:236-535                             | known                                                     | yes     | an entity / sound | none: not used (noise for players) |
| `{rtfunc ...}`          | only a warning "Interaction rt_func does not work"                    | eIA_Generic.cpp:86-101                              | same                                                      | -       | -    | do not use |
| an action name the exe does not know | FATAL at load: `unknown action '<x>'`, the game ends     | eIA_Generic.cpp:538-549 (CreateAction, ERROR_MSG)   | the same string "Unknown action" in the exe [V]           | -       | -    | never: a new action would stop the original game loading the mod |

Result: the data CAN write to the log on both games. `con` is the alert action; `damage_report` is the owner's
existing on-screen form and is kept where it already is, with a `con` line next to each one.

### 2.2 Mission scripts (`.mi`) and bot Lua

| kind          | form                                              | where it shows                                    | source |
|---------------|---------------------------------------------------|---------------------------------------------------|--------|
| mission `.mi` | `{actions {"con" {text "ROBZ-ALERT <name>: <desc>"}}}` | game.log (as64 run, modweb mission/mi-forms) [V]; the original exe has "con" in its mission action set (es_actionstd strings) [V] | modweb/mission/mi-forms.md:10 |
| bot Lua       | `print("ROBZ-ALERT <name>: <desc>")`               | game.log as `[LUA] ...` on as64 (dev_luaPrintTarget = debugger + log file, gem/script/eLua.cpp:22) [V]; host only; the original exe has print / log / dev_luaPrintTarget [V], its prefix [I] | modweb/mission/bot-lua.md:3 |

Bot Lua runs on the host only, so a print never desyncs. Nothing in this work changed a mission or the bot Lua.

### 2.3 What `con` cannot do (limits on both games)

- The line carries only the fixed text: no entity name, no energy, no ammo, no player. The alert name and the file /
  handler in the text are what a tester has.
- No rate limit: an alert in a per-ring or per-pellet branch can write many lines in one second.
- On screen only with `con_debugs 1` (console: `con_debugs 1`); players never see it by default.

### 2.4 The engine action that would do it properly (AS64 only, described, NOT to be built for now)

The owner dropped the AS64 engine changes for RobZ ("Also drop the as64 engine changes"); this stays a description.
No new action word would be needed (a new word is fatal on the original game). Instead the existing `con` would be
extended:
- where: `game/interaction/eIA_Generic.cpp` eCon::Execute (:224-232).
- what: when the text starts with `ROBZ-ALERT ` or any text containing `$` tokens, expand `$entity` (desc name + id),
  `$energy` (command energy), `$stuff` (the command's ammo tags), `$player`, `$handler`; write the line once per
  text per 5 s (a small map text -> last time), and count the repeats into the next line.
- original game: reads the same `{con "<text>"}` and prints the tokens as plain text: it keeps loading, the line is
  only less detailed. No flag name, no new keyword, no change to sim state (log only), so no desync.

## 3. The pattern to copy

Free form, at the end of a chain that should never fall through:

    {if min_energy 0.0001925 {...}
        else min_energy 0.0001025 {...}
        else	; ALERT robz_<system>_<what> (2026-11-29, notes/robz-script-alerts.md): <why this branch is unexpected>
        {con "ROBZ-ALERT robz_<system>_<what>: <what happened>, in <file> <handler>"}
    }

One-test form (one condition on a path that runs once per shot or hit; the branch holds only the `con`):

    {if stuff "canister" {if not min_energy 0.0002 {con "ROBZ-ALERT robz_<system>_<what>: ..."}}}	; ALERT ...

One-timer form (one timer per spawned entity; it dies with the entity, so it fires only if the entity outlived its
own end):

    {delay 1.5 {con "ROBZ-ALERT robz_<system>_<what>: ... still alive 1.5 s after its spawn ..."}}	; ALERT ...

- One dated comment per alert, on the `else` line or the `con` line, naming this note.
- The text: `ROBZ-ALERT ` + the name + `: ` + one short plain sentence + `, in <file> <handler>`. ASCII only.
- Where the owner shows an on-screen damage-check report, the `con` line goes right after it (same branch).
- Mission: `{"con" {text "ROBZ-ALERT robz_<system>_<what>: ..."}}`. Lua: `print("ROBZ-ALERT robz_<system>_<what>: ...")`.

## 4. Naming scheme

`robz_<system>_<what_went_wrong>`, lower case ASCII, words joined by `_`, stable (never renamed once shipped; a
retired alert keeps its row with status "retired").
- `<system>`: canister, pierce, spall, spallgate, blast, ring, damage, crew, fire, injury, bleed, bot, mission ...
- `<what_went_wrong>`: what was found, not what to do: `no_band`, `class_missing`, `class_both_big`, `not_deleted`.
- Static checks (run by a tool, not in the game) start `robz_static_`.

## 5. How a tester sees alerts, and release

- After a run: search game.log for `ROBZ-ALERT` (`mow_game_log`, or any text search). Each line names the alert;
  look the name up in section 6.
- During a run: open the console and type `con_debugs 1`; alert lines then show on the console as they happen.
- The owner's on-screen damage-check reports (red text: "Damage Check: No Total Damage Tag", "Hit Check: Round Has
  No Damage Class", "Damage Counter: No Row For This Total"; were ERROR 1 / 2 / 3) show over one's own vehicles when
  "show damage messages" is on. Each now has a game.log line too (section 6.1).
- Release: alerts stay in. They cost at most one test or one timer per shot or hit, players do not see them
  (con_debugs 0), and a line in a player's game.log makes a bug report useful. `con_file 0` would silence them but
  also the whole game.log: do not ship that. To strip them anyway, every alert is one line holding `{con "ROBZ-ALERT`.
- Static checks: `node E:\arsenal-tmp\wave3\alerts\static.js [<mod resource dir>] [<vanilla pattern dir>]` (to be
  moved into the tools repo; see section 8).

## 6. THE LIST

### 6.1 Alerts in the scripts (run in the game)

Paths are under `set/interaction_entity/`. Cost: what the alert adds to the normal path.

| name                                   | file and handler | what unexpected thing it catches | what it means and what to check | cost | severity |
|----------------------------------------|------------------|----------------------------------|---------------------------------|------|----------|
| robz_canister_ring_no_band             | human.inc {on "canister_ring"}, final `else` | a sourceless blast of energy 0.0001-0.0001025 on a man in the main mod: inside the dispatcher's ring band but below the lowest ring code 0.000105 (blast test range copy since the fine codes of 2026-11-30, canister fifth build: 0.0001-0.0001005, lowest code 0.000101). Corrected 2026-12-04 (review leftovers 8; owner "Fix the proven faults"): the row gave the test range band for the main mod | a carrier code was changed below 0.000105, or a man stood in the 1 cm falloff edge (r0..r1) of a 0.000105 layer, or a scripted sourceless blast falls off through the band. Check the carrier codes (robz_static_canister_code_off_band); a few lines per match are the falloff edge, many lines mean a wrong code | none | low |
| robz_canister_ring_code_above_band     | human.inc {on "canister_ring"}, top band (`min_energy 0.0001925`), inner test `min_energy 0.0001975` | a sourceless blast of 0.0001975-0.0002 on a man: above the top ring code 0.000195 | the top band takes it as p 0.95 (code 0.000195), so a code set above 0.000195 is silently capped. A ring's falloff only lowers its energy, so a real ring never reaches this. Check the carrier codes (robz_static_canister_code_off_band). The kill roll is unchanged | one test per top-band ring hit | medium |
| robz_canister_ring_with_source         | human.inc {on blast_hit} dispatcher, `stuff ""` branch (sourced blasts) | a blast of 0.0002 or less on a man that carries the canister round (tag "canister") as its source | rings are sourceless on both games (eInflictor.cpp:38-70) [V code]: a ring with a source goes to blast_hit_main and kills nobody. The canister rounds have no blast of their own (no `blast` / `damage` in bullet37.canister (renamed bullet37.us.canister by 0zv), bullet45.rus.canister, bullet76.rus.canister) [V], so this is quiet on the normal path [I]. Check the carrier (an engine or data change gave it a source) | one test per sourced blast on a man | high |
| robz_ring_guard_sourced                | the 8 ring-energy guards `{if min_energy 0.0002 ...}`: cannon.inc longtom_script blast_hit; dummy.inc flesh part blast, small part blast_hit, medium part blast_hit; flora.inc tree blast, cabbage blast_hit; fortify.inc trench blast_hit; tank/safeties/blast_safety.inc blast_hit. New `else stuff "canister"` before the guard's end | a canister-tagged blast of 0.0002 or less at a guard | the same finding as robz_canister_ring_with_source, seen on an object instead of a man: rings should carry no source. The guard's skip is unchanged. Since W12 (BALANCE 0zze) blast_safety.inc is retired (not included), so its guard no longer runs | one test per weak blast (0.0002 or less) on these objects | high |
| robz_canister_carrier_not_deleted      | dummy.inc canister_carrier_37 / _45 / _76, on spawn: `{delay 1.5 {con ...}}` | the carrier still lives 1.5 s after its spawn, past its own end (0.833 / 0.917 / 1.000 s, the `{delay {delete}}` and the tail lifetime) | the carrier's end delete did not run: it would keep spawning nothing more but stays as an entity (a leak per shot). The timer dies with the carrier, so it fires only in the fault case. Check the end delay of the block and robz_static_canister_chain | one timer per shot | medium |
| robz_pierce_class_missing              | tank/safeties/penetration_safety.inc {on pierce}, final `else` (with the on-screen "Hit Check: Round Has No Damage Class", was ERROR 2) | a round pierced a vehicle with none of the 23 class tags of the chain (bullet ... cumulative_big) | the round gets no damage counter step and, in the tank class files, no pierce odds at all: the hit does nothing beyond the engine's own damage. KNOWN CASE (part classtags, [T]): a pierce by any classless HE, mortar or incendiary round (the `fg`, `hefg`, `sm` / smoke, `wp`, `incendiary`, `incendiary_med`, `ic` types that robz_static_pierce_class_none leaves out) reaches this else and fires it, as the old ERROR 2 did. No quiet branch is added for them: whether the big HE rounds get a class is with the owner. Any other round in this line: give it its class tag (robz_static_pierce_class_none) | none | high |
| robz_pierce_class_both_big             | tank/safeties/penetration_safety.inc {on pierce}, inside the `else stuff "shell_big_no_filler"` branch: `{if stuff "shell_big" ...}` | a round with both shell_big and shell_big_no_filler pierced a vehicle | the class files run one independent block per class (tank.inc damage_process_pierce), so this round rolls both odds blocks (two crew-kill rolls per seat) while the counter takes the no-filler step. Remove one tag (robz_static_pierce_class_both) | one test per no-filler big pierce | high |
| robz_damage_check_no_total             | tank/safeties/combat_capable_check.inc, tank/safeties/combat_capable_check_blast.inc (included in tank.inc blast_hit), fortify/combat_capable_check_fortify.inc: final `else` (with the on-screen "Damage Check: No Total Damage Tag", was ERROR 1) | the combat check found no total-damage tag (0_dam to 30_dam; blast: 1_dam_b to 22_dam_b) on the vehicle or structure | the counter did not leave a total before the check ran, or the total is past the table: the vehicle gets no combat-capable decision from this hit. Check the counter chain order in tank.inc and the damage_counter rows [I]. Since W12 (BALANCE 0zze) combat_capable_check_blast.inc is retired (not included) | none | high |
| robz_damage_counter_no_row             | tank/safeties/damage_counter.inc (10 sections 1_dam_add .. 10_dam_add), fortify/damage_counter_fortify.inc (10), tank/safeties/damage_counter_blast_add1..10.inc (1 each, included in tank.inc blast_hit): final `else` (with the on-screen "Damage Counter: No Row For This Total", was ERROR 3) | the counter step found no row for the current total | TWO cases. (a) EXPECTED, read in the files [V]: on the first counted hit of a step only the new `N_dam` (blast: `N_dam_b`) tag is present, no row matches, and the final else runs; on screen the later "penetration" report replaces the text within 1 s, but the game.log line stays. So one line per vehicle per first hit of each step is normal. (b) a total past 30 (blast: past the table): the total is lost. Many lines for one vehicle = case (b). Changed later the same day: Wave 7b part 3 (BALANCE 0zt section 19) splits the final else, so case (b) sets the entity tag dam_no_row and logs this alert and case (a) is quiet; since W12 (BALANCE 0zze) the damage_counter_blast_add1..10.inc files are retired (not included) | none | low for (a), high for (b) |
| robz_spallgate_no_volume               | tank.inc damage_process_bullet_hit, spall gate, `else not volume_bone_level 0` (added by the coordinator with the spall gate) | a shell hit on a vehicle arrived at the spall gate without a hit volume | the engine passes a volume with every bullet_hit (eBullet.cpp:815-834), so this means the handler was called from somewhere else (a `call` from a blast or a mission script) or the engine changed. The hit gets no spall and no crew kill from the gated rows. Find the caller | none | medium |
| robz_mantlet_gun_turret_tag            | tank.inc damage_process_bullet_hit :1188 (as of 2026-12-04, review leftovers 8), `{if volume "turret" ...}` (added by the mantlet job, 2026-11-29) | a volume tagged mantlet_gun still carries the turret tag | turret pierce, tear and damage-counter rows still run on it (tank.inc, cannon.inc, penetration_safety.inc). Add -turret to the def tag block as its own string `{tags "-turret" "mantlet_gun"}` (a one-string block loses the "-" word, eTags.cpp:117-120; fixed in 169 defs 2026-12-06, mantletfix) | one test per mantlet_gun hit | not given (mantlet job record) |
| robz_mantlet_gun_no_mantlet_tag        | tank.inc damage_process_bullet_hit :1191 (as of 2026-12-04, review leftovers 8), `{if not volume "mantlet" ...}` (added by the mantlet job, 2026-11-29) | a volume tagged mantlet_gun lacks the mantlet tag | a pierce misses the gun branch of damage_process_pierce and the gun-only row (does nothing to the gun). Add mantlet to the def tag block | one test per mantlet_gun hit | not given (mantlet job record) |
| robz_spall_pend_stuck                  | tank.inc {on "robz_spall_watch"} (called by the spall capture of damage_process_bullet_hit), `{delay 1 {if tagged "sp_due"` | 1 s after the last spall capture, the {delay 0} roll of that capture has not run (sp_due still set) | timers of the vehicle are not running, or a later edit broke the roll's delay; the hit got no spall. Check the delay 0 in damage_process_bullet_hit | one tag test per second of hits (file comment); the handler also clears all sp_* tags | medium |
| robz_spall_no_class                    | tank.inc damage_process_bullet_hit, sp_pend roll, `{if not tagged "sp_c_ok"` / `else not tagged "sp_f_ok"` | a spall roll has no class tag (a tank class file got a damage_process_bullet_hit line for a class the capture chain does not list) or no face tag (the hit gave no side) | the roll still runs as before; HE seat kills and the 150 / 122 mm ammo rows may miss their class. Add the class to the capture chain | two tag tests per roll (file comment) | low |
| robz_spall_wrong_volume                | tank.inc damage_process_bullet_hit, sp_pend roll, `{if not tagged "sp_v_ok"` | a spall roll runs although the capture found no body, turret, mantlet or engine volume or part | the spall_zone gate chain and the sp_v capture chain disagree after an edit; the roll still runs. Make the two chains list the same volumes | one tag test per roll (file comment) | low |
| robz_spall_after_pierce                | tank.inc damage_process_bullet_hit, sp_pend roll, `{if tagged "pc_once"` | a spall roll runs although a pierce removed sp_pend in the same tick | two shells on one vehicle in one tick, one through and one not (expected, rare), or the pierce removal at the top of damage_process_pierce failed. Often: look for a second shot | one tag test per roll (file comment) | low |
| robz_pool_rung_tag_missing             | tank/safeties/safety_pool.inc robz_pool_rung_front / robz_pool_rung_rear, final `else` of the rung lookup | a tank with no sgf_ / sgr_ tag and no class reached the pool | that half takes no wear; once per unit (sg_okf / sg_okr set with the alert). Check the unit's class tag / flag, or its rung tags after W13 | one tag test per hit after the first (file comment) | not given (record) |
| robz_pool_half_unknown                 | tank/safeties/safety_pool.inc robz_pool_direct and {on blast_hit}, final `else` of the side test | a direct HE hit or a blast without a side | no wear for that hit; a bullet always carries its side and a blast its position, so it should never run | nothing on the normal path (file comment) | not given (record) |
| robz_pool_ko_twice                     | tank/safeties/safety_pool.inc {on "robz_pool_ko"} | a pool reached step 10 on a unit already destroyed | another knock-out came first; no second knock-out | one tag test per knock-out (file comment) | not given (record) |
| robz_blast_counter_retired_call        | tank.inc {on "delay_tag"} (stub) | delay_tag called; only the retired counter did that | a retired file is back in use or a new caller came in | nothing unless called (file comment) | not given (record) |
| robz_pierce_ko_twice                   | tank/safeties/combat_capable_check.inc cumulative_damage_knockout | pierce KO on a unit already destroyed | the wear pool or another knock-out came first; the body is skipped and only mp_destroy runs (2026-12-04 review fixes A4; was: ran again, alert only) | not given (record) | not given (record) |
| robz_module_volume_unknown             | tank/safeties/safety_modules.inc robz_modules_front / _rear (W3, BALANCE 0zzf); robz_modules_side (side pool, 2026-12-10 blast fix) | a wear event without a part tag | not given (record) | not given (record) | not given (record) |
| robz_module_destroyed_repaired         | tank.inc {on repair}, permanence test :1758-1762, define robz_module_repaired_alert :1750 (lines as of 2026-12-04, review leftovers 8; W3, BALANCE 0zzf) | a part destroyed by the wear rules is being repaired | not given (record); game test 1 expects no such line | not given (record) | not given (record) |
| robz_hew_lodged_no_half                | tank.inc damage_process_bullet_hit, spall roll, lodged branch from :1282, alert at :1287 (lines as of 2026-12-04, review leftovers 8; W4, BALANCE 0zzf) | a lodged burst with no face tag | not given (record) | not given (record) | not given (record) |
| robz_shrapnel_carrier_not_deleted      | dummy.inc shrapnel_carrier_76 / _76l11 / _76reg / _76reg43 / _76mtn / _75ita / _75jap / _105jap, on spawn: `{delay 1.95 {con ...}}` (lines 749, 854, 959, 1064, 1169, 1274, 1379, 1484 as of 2026-12-04, review leftovers 8) | a carrier still lives 1.95 s after spawn, past its 1.45 s end | the {delay 1.450 {delete}} did not run; check that delay, the tail lifetime 1.45, game.log script errors | not given (record) | not given (record) |
| robz_shrapnel_carrier_stopped_before_burst | dummy.inc the same 8 carriers, contact and ground_hit (836/840, 941/945, 1046/1050, 1151/1155, 1256/1260, 1361/1365, 1466/1470, 1571/1575 as of 2026-12-04, review leftovers 8) | the carrier met a wall, vehicle, gun, tree or the ground before the 0.892 s burst (tag shr_burst not set): no ring this shot | normal for aims under 89 m (noisy); else a wall or slope on the line, or the arc gravity is off [T] | not given (record) | not given (record) |
| robz_shrapnel_ring_with_source         | human.inc:738 (as of 2026-12-04, review leftovers 8) {on blast_hit} dispatcher, `{if stuff "shrapnel" {if not min_energy 0.0002 ...}}` | a low blast (0.0002 or less) with the shrapnel round as its source reached a man | a ring came with a source: it kills nobody; check the carrier spawn (the source must be the carrier) | not given (record) | not given (record) |
| robz_blast_f_band_gap                  | human.inc {on "blast_f_rungs"}, final `else` (F-long build 2026-11-30, blast test range only) | a ladder-band blast (0 < E <= 0.00599, with a source) that no rung holds | cannot happen while the last rung tests min_energy 0; a hit means the rung chain was edited by hand. Rebuild with fbuild.js and run fcheck.js | none | high |
| robz_blast_f_two_ladder                | human.inc {on "blast_f_locked"} (F-long build 2026-11-30, blast test range only) | a second core or ladder event on the same man inside the 0.05 s per-burst lock; the event is dropped, no roll | a few: a strong layer ramp edge that reads as ladder band (fringe 0.002 m median, 0.09 m widest, fcheck.js) or two shells bursting at the same instant at the same distance (merged, the second gets no roll [T]). Many: the lock is too long or a round lists two ladder layers (fcheck.js) | one tag test per ladder event | medium |
| robz_blast_f_core_alive                | human.inc {on "blast_f_kill"}, 0.1 s timer (F-long build 2026-11-30, blast test range only) | a man alive and not knocked out 0.1 s after an F core kill or a rung roll that came up | the outright kill (health_damage 100000) did not kill: friendly fire off (CanHarm), a breed or difficulty factor, or an engine path not read [T]. Check who fired and the difficulty | one timer per F kill | high |
| robz_blast_f_player                    | human.inc {on "blast_f_lock_on"} (F-long build 2026-11-30, blast test range only) | a player-controlled man (user_control) took the F core or ladder path | the F kill and the spare damage use health_damage_count, not the player blast table (eIA_Actor.cpp eHealthDamageBlast); see whether direct-control men die as the owner wants | one test per F roll | low |
| robz_ap_steel_blast_smoke_round        | generic.inc "generic" {on pierce} (new 2026-11-30, owner "54.4 b"), steel chain, `else stuff "shell"` catch-all: `{if stuff "sm" {con ...}}` | a smoke round (tag sm) went through a steel plate and got the catch-all spall blast (c4 1, 6-9 m) | the 4 smoke rounds that reach the catch-all (105 ger / us sm, 75 gers sm, 76 us sm) carry no class tag, so a smoke shell that pierces thin steel throws the biggest AP spall blast. Expected rarely (a smoke round seldom pierces); many lines mean smoke rounds pierce often: give them a no-blast class or an empty `else stuff "sm"` branch above the catch-all (owner call). The blast itself is unchanged | one test per catch-all pierce | low |
| robz_open_state_stuck_door | safety_open.inc robz_open_door | ex_door 5 s after crew event | cleared | 1 timer | low |
| robz_open_com_unknown | safety_open.inc robz_open_state | both hatch_mode tags | taken as down | 2 tests | low |
| robz_open_double_roll | safety_open.inc robz_open_roll | 2nd roll for one burst | no outcome | 0 | medium |
| robz_open_dead_vehicle | safety_open.inc robz_open_roll | KO between burst and roll | no roll | 1 test | low |
| robz_open_evac_with_crew | safety_open.inc robz_open_roll | ex_evac while operatable | cleared | 1 test | medium |
| robz_fire_load_class_missing | safety_fire.inc robz_fire_class_zones | no class | light zones; fill band by propellant against the no-class reference 60 kg (robz_cookoff.inc, since 2026-12-04); the alert text still says 250, the old explosive count reference, now used only by the small-round line (corrected 2026-12-04, review leftovers 8) | 1/unit | low |
| robz_fire_fill_out_of_band | safety_fire.inc robz_fire_fill | load over 3 x reference | as over 1.5. Cannot print since 2026-12-04: robz_fire_fill is kept as a reference and no longer called (cookoff build 1, fill band from propellant via robz_fire_fill_class); a load over the base is now robz_prop_load_over_base (over 1.5 x the base propellant, counted as the top band). Corrected 2026-12-04, review leftovers 8 | 1/unit | low |
| robz_fire_zone_none | safety_fire.inc robz_fire_face_body / _turret | pierce with no face | no ammo roll | 0 | high |
| robz_fire_double_start | safety_fire.inc robz_fire_ammo / _engine / _elec | kind burns | no 2nd | 1 test | medium |
| robz_fire_explode_zero_load | safety_fire.inc robz_fire_ammo | ammo fire, no rounds | burns out | 0 | medium |
| robz_fire_out_but_burning | safety_fire.inc robz_fire_engine | old fuel fire burns | view kept | 1 test | low |
| robz_fire_spread_loop | safety_fire.inc robz_fire_spread | 2nd spread, not KO | no 2nd spread | 1 test | high |
| robz_fire_small_row_mismatch | safety_fire.inc robz_fire_small_check | wrong row | old line | 3 tests | medium |
| robz_fire_engine_chance_high | safety_fire.inc robz_fire_engine_pierce | over 0.5 | as given | 1 rand | medium |
| robz_tank_break_bullet_shell | general_scripts_defines.inc break_armor | both tags | no crew loss | 1 test | low |
| robz_smallarms_shell_tag | car.inc pierce, fuel; moto.inc | bullet + shell | took bullet branch | 1 test | high |

Rows added 2026-11-30 (W7 fire + W9 open tops, owner "A"; wave14 safety79 records). Both files are in tank/safeties/.
Cells are short; the file comment above each alert says more. Not run in the game [T].
A unit with no fire tags at all takes the class fallback (expected until W13 safetygen runs). Two rows of this
build were removed 2026-11-30, see the Set 60 paragraph below.
Not written, with the reason: robz_open_state_both (states resolve by a fixed priority; the one real clash is
robz_open_evac_with_crew), robz_open_no_class (bands come from min_energy, no shell class tag is read),
robz_open_inside_no_bay (inside burst held: no vol_open_top), robz_fire_engine_on_no_engine (both triggers need the
engine volume), robz_fire_prop_tag_missing and robz_fire_total_over_cap (prop_load and load-sized blasts held, W12),
robz_fire_ref_shift (a static check), robz_fire_chain_depth (no count across vehicles in script),
robz_fire_kill_before_bail (the kill_crew order in pre_explosion is held).

Row added 2026-11-30 (wave 15 smallarms-scripts, owner "59.1 b", "59.3 b"): robz_smallarms_shell_tag, one name in
three places (car.inc "car" {on pierce} and {on break_armor} fuel tank, moto.inc "moto" {on pierce}); the log line
names the place. A round with both tags takes the small-arms branch instead of the shell lines: check its tags.
Planned static checks, not built (notes/robz-small-arms-vs-armour.md 6.2): robz_smallarms_threshold_above_plate,
robz_smallarms_zenite_bullet, robz_smallarms_inc_untagged. Not run in the game [T].

Rows added 2026-11-30 (F-long blast build, blast test range only): robz_blast_f_band_gap, _two_ladder, _core_alive,
_player. robz_blast_f_no_group is not built: the build has no group tags (stuff reads the launcher of a shell), so
there is no group to miss. The planned separate lock alert is robz_blast_f_two_ladder: the lock lasts one burst (0.05 s).

Row added 2026-11-30 (owner "54.4 b", main mod): robz_ap_steel_blast_smoke_round. The AP-type spall blast on steel
moved from {on bullet_hit} to a new {on pierce} in generic.inc; not run in the game [T].

Rows added 2026-11-29 (third records merge): W5 spall roll (BALANCE 0zzd), W12 wear pool (0zze), W3 / W4 modules and
lodged burst (0zzf), shrapnel carriers (0zv). W5 and W12 moved the tank.inc lines; the line numbers in older rows are as
at their writing.

The owner's three on-screen reports, renamed 2026-11-29 (owner: "3 yes but give them more appropriate names"). The
old number stays findable: each changed line carries the comment `was "ERROR n: Report" (ERROR n)`.

| was     | on-screen text now (red)                    | game.log alert                | files |
|---------|---------------------------------------------|-------------------------------|-------|
| ERROR 1 | Damage Check: No Total Damage Tag           | robz_damage_check_no_total    | combat_capable_check.inc, combat_capable_check_blast.inc, combat_capable_check_fortify.inc |
| ERROR 2 | Hit Check: Round Has No Damage Class        | robz_pierce_class_missing (from wave 3; its text still ends ", ERROR 2") | penetration_safety.inc |
| ERROR 3 | Damage Counter: No Row For This Total       | robz_damage_counter_no_row    | damage_counter.inc, damage_counter_fortify.inc, damage_counter_blast_add1..10.inc |

The texts were inline strings, not localization keys: no `.lng` file holds "ERROR 1/2/3: Report", and an unknown
key is shown as written (TextLocalization.cpp:81-95) [V], so the rename needs no text file.
Since W12 (BALANCE 0zze, 2026-11-29) combat_capable_check_blast.inc and damage_counter_blast_add1..10.inc are retired
(header line, not included); their names in the table above are history.

Blast test range sub-mod (not RobZ, test only; BALANCE 0zv, test set 30.3): its fuze test alerts.

| name                               | file and handler                                                                         | what unexpected thing it catches                                      | what it means and what to check                                                    | cost               | severity           |
|------------------------------------|------------------------------------------------------------------------------------------|-----------------------------------------------------------------------|------------------------------------------------------------------------------------|--------------------|--------------------|
| robz_test_air_spawn                | blast test range sub-mod, robz_test_fuze.inc robz_test_carrier_air, on spawn (test only) | T1 carrier spawned by the shell tail; burst due at 0.30 s = 30 m      | test trace line; meaning: test sheet notes/robz-shrapnel-fuze-test.md sections 4-6 | not given (record) | not given (record) |
| robz_test_air_detonate             | robz_test_fuze.inc robz_test_carrier_air (test only)                                     | T1 at its burst point (30 m, red smoke), calling stuff_detonate       | test trace line; test sheet sections 4-6                                           | not given (record) | not given (record) |
| robz_test_air_detonate_done        | robz_test_fuze.inc robz_test_carrier_air (test only)                                     | T1 stuff_detonate returned                                            | the jet flies on along the flight line; test sheet sections 4-6                    | not given (record) | not given (record) |
| robz_test_air_not_deleted          | robz_test_fuze.inc robz_test_carrier_air (test only)                                     | T1 carrier still alive 1.5 s after spawn, past its 1.0 s end          | end delete did not run; test sheet sections 4-6                                    | not given (record) | not given (record) |
| robz_test_air_contact_before_burst | robz_test_fuze.inc robz_test_carrier_air, contact (test only)                            | T1 carrier met a wall, vehicle, gun or tree before 30 m               | no burst this shot; test sheet sections 4-6                                        | not given (record) | not given (record) |
| robz_test_air_ground_before_burst  | robz_test_fuze.inc robz_test_carrier_air, ground_hit (test only)                         | T1 carrier met the ground before 30 m                                 | no burst; aim further; test sheet sections 4-6                                     | not given (record) | not given (record) |
| robz_test_trace_spawn              | robz_test_fuze.inc robz_test_carrier_trace, on spawn (test only)                         | T2 trace carrier spawned by the shell tail                            | test trace line, it waits for the ground; test sheet sections 4-6                  | not given (record) | not given (record) |
| robz_test_trace_not_deleted        | robz_test_fuze.inc robz_test_carrier_trace (test only)                                   | T2 trace carrier still alive 3 s after spawn, past its 2.5 s end      | end delete did not run; test sheet sections 4-6                                    | not given (record) | not given (record) |
| robz_test_trace_contact            | robz_test_fuze.inc robz_test_carrier_trace, contact (test only)                          | T2 trace carrier met a wall, vehicle, gun or tree before the ground   | no burst; test sheet sections 4-6                                                  | not given (record) | not given (record) |
| robz_test_trace_ground_hit         | robz_test_fuze.inc robz_test_carrier_trace, ground_hit (test only)                       | T2 trace carrier hit the ground at L                                  | test trace line: spawning the pointer along its flight velocity                    | not given (record) | not given (record) |
| robz_test_trace_pointer            | robz_test_fuze.inc robz_test_carrier_trace (test only)                                   | T2 trace pointer spawned at L along the flight line                   | test trace line: next the burst point 3 m back                                     | not given (record) | not given (record) |
| robz_test_trace_burst_point        | robz_test_fuze.inc robz_test_carrier_trace (test only)                                   | T2 trace red smoke spawned at B, 3 m back up the flight line from L   | test trace line; test sheet sections 4-6                                           | not given (record) | not given (record) |
| robz_test_trace_pierce_spawn       | robz_test_fuze.inc robz_test_carrier_trace (test only)                                   | T2 trace pierce entity spawned at L along the line                    | test trace line: it flies back to B                                                | not given (record) | not given (record) |
| robz_test_trace_detonate           | robz_test_fuze.inc robz_test_carrier_trace (test only)                                   | T2 trace pierce entity at about B (dust puff), calling stuff_detonate | test trace line; test sheet sections 4-6                                           | not given (record) | not given (record) |
| robz_test_trace_detonate_done      | robz_test_fuze.inc robz_test_carrier_trace (test only)                                   | T2 trace stuff_detonate returned                                      | the jet flies down the line to L; test sheet sections 4-6                          | not given (record) | not given (record) |
| robz_test_steep_spawn              | robz_test_fuze.inc robz_test_carrier_steep, on spawn (test only)                         | T2 steep carrier spawned by the shell tail                            | test trace line, it waits for the ground; test sheet sections 4-6                  | not given (record) | not given (record) |
| robz_test_steep_not_deleted        | robz_test_fuze.inc robz_test_carrier_steep (test only)                                   | T2 steep carrier still alive 3 s after spawn, past its 2.5 s end      | end delete did not run; test sheet sections 4-6                                    | not given (record) | not given (record) |
| robz_test_steep_contact            | robz_test_fuze.inc robz_test_carrier_steep, contact (test only)                          | T2 steep carrier met a wall, vehicle, gun or tree before the ground   | no burst; test sheet sections 4-6                                                  | not given (record) | not given (record) |
| robz_test_steep_ground_hit         | robz_test_fuze.inc robz_test_carrier_steep, ground_hit (test only)                       | T2 steep carrier hit the ground at L                                  | test trace line: spawning the pointer along its flight velocity                    | not given (record) | not given (record) |
| robz_test_steep_pointer            | robz_test_fuze.inc robz_test_carrier_steep (test only)                                   | T2 steep pointer spawned at L along the flight line                   | test trace line: next the burst point 3 m back                                     | not given (record) | not given (record) |
| robz_test_steep_burst_point        | robz_test_fuze.inc robz_test_carrier_steep (test only)                                   | T2 steep red smoke spawned at B, 3 m back up the flight line from L   | test trace line; test sheet sections 4-6                                           | not given (record) | not given (record) |
| robz_test_steep_pierce_spawn       | robz_test_fuze.inc robz_test_carrier_steep (test only)                                   | T2 steep pierce entity spawned at L along the line                    | test trace line: it flies back to B                                                | not given (record) | not given (record) |
| robz_test_steep_detonate           | robz_test_fuze.inc robz_test_carrier_steep (test only)                                   | T2 steep pierce entity at about B (dust puff), calling stuff_detonate | test trace line; test sheet sections 4-6                                           | not given (record) | not given (record) |
| robz_test_steep_detonate_done      | robz_test_fuze.inc robz_test_carrier_steep (test only)                                   | T2 steep stuff_detonate returned                                      | the jet flies down the line to L; test sheet sections 4-6                          | not given (record) | not given (record) |
| robz_roller_hit_while_off          | tank.inc "mine_exploder" {on "robz_roller_wear"} (Set 57, 2026-11-30)                    | a blast reached a roller volume while tag robz_roller_off is set      | the break handler turns the roller volumes off, so this should never run: a move on/off or repair path turned a drum volume back on. Check the mine_exploder block | one tag test per blast on a roller | medium |
| robz_roller_double_break           | tank.inc "mine_exploder" {on break}, component roller (Set 57, 2026-11-30)               | the roller part broke while robz_roller_off was still set             | a repair did not clear the tag (repair handler skipped), or the engine broke a broken part again. The break actions run as before | one tag test per roller break | low |
| robz_roller_repair_untracked       | tank.inc "mine_exploder" {on repair}, component roller (Set 57, 2026-11-30)              | the roller part was repaired but robz_roller_off was not set          | the part broke by a path that skipped the break handler, so the drums were never hidden. Check {on break} of the block | one tag test per roller repair | low |

Rows added 2026-11-30 (Set 60, owner "60.2 c for now, note it", "60.3 a", "59.1 b"; wave15 set60 records).
robz_fire_small_row_mismatch: a class-file row with fire_old_ammo 1 (old ammunition line) ran for a round without
the stuff tag ptr, 20mm or shell_small_apcr. robz_fire_engine_chance_high: a row gives fire_engine over 0.5.
robz_tank_break_bullet_shell: the AI-only crew loss on a worn-through body plate is now for non-bullets only; a
round with both tags is taken as a bullet. Not run in the game [T].
Rows removed 2026-11-30 (owner: "Also drop the whole dry vs wet stowage notion from all notes. Its about where
the ammunition is for the most part"): the fire rule has no storage factor and no storage tags any more, so
robz_fire_stowage_missing (zone tags but no storage tag) has nothing to check, and robz_fire_no_zone_tags (a
storage tag but no zone tag) had no other trigger. Both are gone from safety_fire.inc.

### 6.2 Static checks (a tool reads the data; run before every release)

| name                              | what it reads                                   | what it catches | result 2026-11-29 (wave 4) | severity |
|-----------------------------------|-------------------------------------------------|-----------------|-------------------|----------|
| robz_static_canister_code_off_band | dummy.inc, every `blastwave c4` in a `canister_carrier_*` block | a ring code that is not one of the 19 codes 0.0001 x (1 + p), p = 0.05..0.95 (test range since 2026-11-30: also the 4 codes p = 0.01..0.04 past the range end): a code above 0.000195 is capped at p 0.95 (and raises robz_canister_ring_code_above_band above 0.0001975), one below 0.000105 raises robz_canister_ring_no_band | 104 blastwaves, 0 off band [V] | high |
| robz_static_pierce_class_both     | every set/stuff/**/*.ammo with its pattern's tags | a round with a filled class and its no-filler class (shell_small / _medium / _big + _no_filler): it rolls BOTH odds blocks in the class files (tank.inc damage_process_pierce), while penetration_safety.inc takes only the no-filler step | 487 ammo files, 0 found [V] | high |
| robz_static_pierce_class_none     | the same files                                   | a round tagged "shell" with none of the 23 classes that is not a non-piercing type. Non-piercing types left out: fg, hefg, sm, smoke, medium_smoke, wp, incendiary, incendiary_med, ic (`incendiary_med` and `ic` added in wave 4 for mortar120.rus.inc, an incendiary bomb). Such a round reaches robz_pierce_class_missing on every vehicle pierce | 487 ammo files, 323 tagged shell, 0 found [V] (wave 3: 8; part classtags gave 7 of them their tags, the 8th is the incendiary bomb above) | high |
| robz_static_canister_chain        | every set/stuff/gun/** with a `{tail "canister_*"}`, its entity/fx/weapon/<tail>.def, the `{entity}` it names, entity/service/slicer/<entity>.def, the dummy.inc block of that name | a missing fx def, carrier def or dummy.inc block; a carrier block with no ring blastwave or no timed `{delete}`; a tail lifetime that differs from the carrier's delete time (covers "carrier spawned with no ring" and "tail with no carrier", where no script runs) | 287 gun files, 8 canister tails, 0 faults [V]: 37mm_m3, 37mm_m5 (canister_tail_37 -> carrier_37, 0.833 s); 45mm_20k, 45mm_m42 (0.917 s); 76mm_f32, 76mm_f34, 76mm_l11, 76mm_zis3 (1 s) | high |

Changed later (0zv, 2026-11-29): the 76mm_zis3 canister block is removed and a 76mm_kt26 canister tail added; the wave 4
result of robz_static_canister_chain above is history.

How the tags are read [I]: the file-name tokens, the file's own `{tag}` lines and the tags of its
`{from "pattern X"}` (eStuffs.cpp:85-109, :195). The pattern is looked up in the mod's set/stuff first, then in the
vanilla patterns extracted from gamelogic.pak (default folder `E:\arsenal-tmp\wave4\classtags\vpat`, 23 patterns,
second argument). Wave 4 run: 22 rounds took their tags from a vanilla pattern; 4 files have a `{from}` that is not a
pattern (set/stuff/bombing explosions) and are read with their own tags only.
Known gaps: the vanilla patterns are a copy: if the game's gamelogic.pak changes, extract them again; a pattern that
itself has a `{from}` is read one level deep only.

### 6.3 Spall gate alerts

The spall gate in tank.inc (gate: mantlet, mantlet2, mantled, hole_man count as turret; entity tag `spall_turret`)
was built by the coordinator. Its alert is robz_spallgate_no_volume (section 6.1). The gate lines and the
`spall_turret` blocks were left as they are by part alerts2 (owner's order: no alert inside them). Its `else` (a
volume that is not body / turret / engine) is the expected no-spall path and gets no alert. Still to do: the census
"every def keeps at least one gated volume" as the static check robz_static_spall_no_gated_volume.
Changed later the same day (W5, BALANCE 0zzd): the spall_turret blocks are gone; the spall roll runs from tags captured
at the hit, at {delay 0}, with its own alerts robz_spall_pend_stuck, robz_spall_no_class, robz_spall_wrong_volume and
robz_spall_after_pierce (section 6.1).

## 7. Checked and not alerted, with the reason

| case (where)                                   | why there is no alert |
|------------------------------------------------|-----------------------|
| a carrier spawned with no ring; a tail fx with no carrier | no script runs at that place (an fx or an empty block raises nothing). Covered by robz_static_canister_chain |
| a sourceless blast below 0.0001 (dispatcher's last `else`) | normal: the falloff of any scripted sourceless blastwave. The dispatcher has no unexpected branch |
| a sourced blast of any energy on a man that is not the canister round | normal: a shell's own blast reaches men at every energy down to 0 at its edge |
| a ring call on an entity that is not a living soldier | canister_ring exists only in human.inc, so only soldiers run it; a corpse in the pattern is normal, and 500 damage on a dead man does nothing [I] |
| the short 76 mm and 3.7-inch round paths | no script branches on them (no tag or name of theirs in set/interaction_entity) [V grep]; their class tags are covered by the static checks |
| the spall gate lines and the `spall_turret` blocks of tank.inc | left as built by the coordinator (owner's order); robz_spallgate_no_volume is the gate's alert |
| a round with both small or both medium classes at run time | covered by robz_static_pierce_class_both; only the big pair has a run-time alert (the branch that a no-filler big round already takes) |
| the old ball dummy "canister" (dummy.inc, AP mine fx) | not dead code: the AP mine fx spawns it (entity/fx/detonation/ex_mine_ap.def:1054, :1072). The study's "no ammo uses it" holds for ammo only |

## 8. Places that should get alerts later (systems not built yet)

| system (plan)                                   | alert to add when it is built |
|-------------------------------------------------|-------------------------------|
| crew injury abstraction (finding 1)             | robz_injury_state_unknown: an injury tag outside the known set; robz_injury_on_dead: an injury roll on a dead seat |
| far fragment ring as chance dummies (finding 4) | the same set as the canister: robz_ring_no_band, robz_static_ring_code_off_band, robz_ring_carrier_not_deleted (one timer per shot) |
| fire by rack zone (finding 2)                  | none: robz_fire_stowage_missing was removed 2026-11-30 |
| thick-armour HE wear (r 0.2-0.35)               | robz_blast_wear_class_missing: a blast class with no wear row (final `else` of the class chain) |
| the damage counter's first counted hit          | if the owner wants it: an explicit first-hit branch so robz_damage_counter_no_row logs only case (b) (open question). Built 2026-11-29: Wave 7b part 3 (BALANCE 0zt section 19), case (b) only |
| static checks in the tools repo                 | move static.js into `C:\dev\as64\src\tools` (a `robz` check group) so the mod checker runs it |

2026-11-30, blast test range only: robz_canister_carrier_not_deleted is also in the two blocks of the test copy
of dummy.inc written by build/canister_v2.js: canister_near_37 (prints after 1.3 s, its end is 0.580 s) and
canister_carrier_37 (prints after 2.0 s, its end is 1.256 s). Same meaning: the carrier outlived its own delete.

2026-11-30, blast test range only, a test print and not an alert: ROBZ-TEST robz_ring_kill_row, in the test copy
of human.inc, on "canister_kill" (written by build/canister_v2.js, part 7). Prints "ring kill on the 76 mm lane,
row NN, D m from the muzzle" when a ring of a canister or shrapnel carrier kills a living man tagged rb_l76_men
(tags rb_l76_r01 to r23 from build/lane76.js). Cost: one or two tag tests per ring kill, up to 23 on the lane.
It changes nothing. Owner: "Cannister is also still killing way passed its max range". Take it out with the lane.

2026-11-30, blast test range only, shrapnel plan 2 (owner: "build the shrapnel plan"; written by
build/shrapnel_v2.js). Three alerts:

| alert                              | where                              | it means                               |
|------------------------------------|------------------------------------|----------------------------------------|
| robz_shrapnel2_probe_not_deleted   | robz_shrapnel2.inc, on spawn of    | a probe is alive 0.3 s past the life   |
|                                    | shrapnel2_probe_76 and _lob        | of its tail def; the script deletes it |
| robz_shrapnel_ring_no_band         | test copy of human.inc,            | a sourceless blast of 0.00005 to       |
|                                    | "shrapnel_ring", last else         | 0.00005125 on a man: no sphere code    |
| robz_shrapnel_ring_code_above_band | test copy of human.inc,            | a sourceless blast of 0.00009625 to    |
|                                    | "shrapnel_ring", first band        | 0.0001 on a man: taken as chance 0.90  |

The existing robz_shrapnel_ring_with_source also covers plan 2: it prints if a sphere reaches a man carrying the
shrapnel round as its source (then nobody rolls).

Test prints (ROBZ-TEST, not alerts; they change nothing; to be cut for the main mod):
robz_shrapnel2_probe_spawn (every probe, one per 50 ms of shell flight), robz_shrapnel2_probe_landed and
robz_shrapnel2_probe_contact (an armed probe met the ground or a solid thing: a burst follows),
robz_shrapnel2_probe_unarmed (a probe younger than 0.1 s met something: no burst), robz_shrapnel2_pointer_spawn
(the pointer's own script ran), robz_shrapnel2_ball_kill (a man lost his roll, with the chance).

2026-11-30, blast test range only, shrapnel plan 2, third build (owner: "Deploy the sharpnel test with the 122
and 76 indirect and direct"; probe script text in build/shrapnel_lib.js, used by build/shrapnel_v2.js and
build/shrapnel_v3.js). The probe scripts of robz_shrapnel2.inc (probes 76, lob) and robz_shrapnel3.inc (probes
76i, 122i, 122d, 105) changed: the burst handler is now {on grounded on} (was {on ground_hit}, raised only over
2.5 m/s into the ground), and each probe has {on "delete"}, the effect the tail life timer calls. One new alert:

| alert                              | where                              | it means                               |
|------------------------------------|------------------------------------|----------------------------------------|
| robz_shrapnel2_probe_second_burst  | robz_shrapnel2.inc and             | a probe that already burst met the     |
|                                    | robz_shrapnel3.inc, on grounded on | ground or a solid thing again (its     |
|                                    | and on contact of every probe      | delete did not take); no second burst, |
|                                    |                                    | the script deletes it                  |
| robz_shrapnel2_probe_not_deleted   | as before, now also in             | as before; with {on "delete"} in place |
|                                    | robz_shrapnel3.inc                 | it should no longer print              |

New test print (ROBZ-TEST, not an alert): robz_shrapnel2_probe_expired, in {on "delete"} of every probe: a
probe reached its life without landing (one per 50 ms of shell flight, as the spawn print). The print
robz_ring_kill_row now also covers the lanes of shrapnel_v3 (men tagged rb_s3_men, rows rb_s3_<case>_rNN):
"ball kill on the <case> shrapnel lane, row NN, D m from the gun". Changes nothing. Take it out with the lanes.

## Blast knock down v1, test range only (2026-12-03, build/knockdown_v1.js, human.inc)

| alert                              | where                              | means                                  |
|------------------------------------|------------------------------------|----------------------------------------|
| robz_kd_no_band                    | human.inc, on robz_kd_band         | a spared man in the knock down band    |
|                                    |                                    | matched no energy band                 |
| robz_kd_not_down                   | human.inc, on robz_kd_do           | 0.1 s after the knock down call the    |
|                                    |                                    | man is alive, not down, not in water   |
| robz_kd_heavy_down                 | human.inc, on robz_kd_heavy        | the heavy roll found the man dead or   |
|                                    |                                    | already down                           |
| robz_kd_low_stale                  | human.inc, define robz_kd_health   | the low health tag was left over when  |
|                                    |                                    | a new health probe began               |

Test prints (ROBZ-TEST, not alerts): robz_knockdown (each knock down: universal band and x, or heavy band,
chance, first or second roll); robz_kd_lowhp (the health probe found 40 HP or less).

## Blast knock down v2: small rounds (test range, build/knockdown_v2.js, 2026-12-03)

| alert                              | where                              | means                                  |
|------------------------------------|------------------------------------|----------------------------------------|
| robz_kd_mark_late                  | human.inc, on robz_kd_mark         | the small round marker reached a man   |
|                                    |                                    | after his ladder event of the same     |
|                                    |                                    | burst, so his roll ran without it      |

Test print (ROBZ-TEST, not an alert): robz_kd_small (a man spared by a 20 to 57 mm round got no knock down roll).

## Blast knock down v3: pressure rule with posture (test range, build/knockdown_v3.js, 2026-12-03)

| alert                              | where                              | means                                  |
|------------------------------------|------------------------------------|----------------------------------------|
| robz_kd_heavy_stale                | human.inc, on robz_kd_heavy        | the dropped heavy far band was called  |
|                                    |                                    | (tag robz_kd_far was set)              |

v3 drops the second low health roll; robz_kd_no_band and robz_kd_heavy_down may no longer be reachable.
Test print robz_knockdown now names the class: running, injured, standing, lying or other.

Removed 2026-12-03 with the v2 markers (owner: "remove them"): alert robz_kd_mark_late, print robz_kd_small.

## Damage script audit (main mod, set/interaction_entity, 2026-12-03)

| alert                                   | where                                   | means                          |
|-----------------------------------------|-----------------------------------------|--------------------------------|
| robz_vertical_drive_no_part             | tank.inc, damage_process_pierce turret  | the roll found no              |
|                                         | roll                                    | vertical_drive part to destroy |
| robz_gun_breech_vertical_drive_missing  | tank/general_scripts_defines.inc,       | the breech fire roll found no  |
|                                         | gun_breech_fire                         | vertical_drive part to break   |

Known: in multiplayer the vertical_drive part may not exist; then the first alert prints on every such roll.

## Damage script fixes, wave 22 (main mod, set/interaction_entity, 2026-12-03)

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_human_two_bullet_classes  | human.inc, process bullet hit, body       | a hmgun round carries a second     |
|                                |                                           | class tag                          |
| robz_dead_tag_returned         | human.inc link_weapon; generic.inc        | a weapon or round carries a tag    |
|                                | bullet_hit and pierce; dummy.inc big part | removed as dead (bolt_r280 etc.)   |
| robz_shield_part_unlisted      | tank/general_scripts_defines.inc, break   | shieldl11 or shieldr11 broke, not  |
|                                |                                           | in the cut_shield_part list        |
| robz_mantlet1_tagged_body      | tank.inc, bullet hit spall gate           | a mantlet1 volume is also tagged   |
|                                |                                           | body                               |
| robz_stand_link_twice          | cannon.inc, bullet_hit and do_armor_break | link1 torn a second time after a   |
|                                |                                           | leg (run-time tag stand_link_torn) |

## Tyre script, wave 23 (main mod, set/interaction_entity/car.inc, 2026-12-03)

| alert                    | where                                   | means                                    |
|--------------------------|-----------------------------------------|------------------------------------------|
| robz_tyre_unknown_wheel  | vehicle block, hole / flat / fixed      | a wheel part, or a wheel volume with no  |
|                          | dispatchers, else branch                | part, is not in the 15-name list         |
| robz_tyre_two_classes    | vehicle block, robz_tyre_hole           | a vehicle carries the combat and the     |
|                          |                                         | solid tyre tag; combat is used           |
| robz_tyre_tags_left      | vehicle block, robz_tyre_run_<wheel>    | a wheel works again but its run-flat     |
|                          |                                         | tags are still set (repair event missed) |

## Fortification pieces, wave 23 (main mod, set/interaction_entity/fortify.inc, 2026-12-03)

| alert                        | where                               | means                                    |
|------------------------------|-------------------------------------|------------------------------------------|
| robz_trench_hit_after_break  | trench blast_hit                    | a blast reached a piece already broken:  |
|                              |                                     | a living volume survived the _x swap     |
| robz_trench_kind_clash       | spawn of trench_fragile, _bunker,   | one piece carries two kind tags          |
|                              | _ditch                              |                                          |

## Ammo box wreck, wave 23 (main mod, set/interaction_entity/cannon.inc, 2026-12-03)

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_ammo_box_end_twice        | cannon.inc, ammo_box, event end           | the death of an ammo box ran on a  |
|                                |                                           | box already tagged destroyed       |

## Motorcycle contact, wave 23 (main mod, set/interaction_entity/moto.inc, 2026-12-04)

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_moto_contact_class        | moto.inc, moto, on contact                | the thing touching a bike carries  |
|                                |                                           | both moto and tank; bike branch    |
|                                |                                           | was taken (no crush)               |

## Vehicle crash rule, wave 23 (main mod, set/interaction_entity, 2026-12-04)

The alert robz_moto_contact_class (section above) was removed with the old bike code the same day.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_crash_armored_with_class  | robz_crash.inc, robz_crash_chain          | striker has armored_car and a tank |
|                                |                                           | class; treated as armoured car     |
| robz_crash_tank_unclassed      | robz_crash.inc, robz_crash_chain          | striker has tank but no light,     |
|                                |                                           | medium or heavy; treated as light  |
| robz_crash_vehicle_unclassed   | robz_crash.inc, robz_crash_chain          | striker is a vehicle of no class   |
| robz_crash_car_heavy_self      | robz_crash.inc, robz_crash_car            | a car block vehicle weighs over    |
|                                |                                           | 20 t; truck table used             |
| robz_crash_old_heavy_contact   | moto.inc, test_heavy_contact (stub)       | the retired wall crash event was   |
|                                |                                           | called                             |
| robz_tree_big_tank_unclassed   | flora.inc, tree big                       | a tank with none of the props      |
|                                |                                           | light, medium, heavy touched a     |
|                                |                                           | thick tree; it falls as before     |
| robz_gun_two_classes           | robz_crash.inc, robz_gun_spawn            | a gun def carries two robz_gun     |
|                                |                                           | class words; both rules run. Quiet |
|                                |                                           | after loading a save (2026-12-24)  |
| robz_gun_unclassed             | robz_crash.inc, robz_gun_unclassed_check  | a gun with the cannon prop has no  |
|                                |                                           | class word; no gun crash rule runs |
| robz_crash_gun_striker_unclassed | robz_crash.inc, robz_crash_chain        | striker is a gun with no class     |
|                                |                                           | word; treated as g0                |
| robz_crash_wreck_failed        | robz_crash.inc, robz_crash_wreck          | the quiet wreck ran but the entity |
|                                |                                           | is not tagged destroyed            |
|                                |                                           | (on a gun: its destroy_energy_     |
|                                |                                           | overload was held by the small HE  |
|                                |                                           | window of cannon.inc; since cannon |
|                                |                                           | review 3 a black gun passes, tag   |
|                                |                                           | cf_out; the crew is thrown, the    |
|                                |                                           | gun stays a live empty shell)      |
| robz_open_inside_no_host      | grenade.inc, robz_open_inside_nohost      | armed grenade in the hole of a     |
|                                |                                           | vehicle without the prop opened    |
| robz_open_inside_tag_stuck    | safety_open_inside.inc,                   | grenade mark still set after 15 s  |
|                                | robz_open_inside_mark                     | (a dud in the bay); cleared        |
| robz_open_inside_no_seat      | safety_open_inside.inc,                   | inside roll on a crewed vehicle,   |
|                                | robz_open_inside_ks                       | none of the 5 seats taken          |
| robz_open_inside_dead         | safety_open_inside.inc,                   | inside mark on a knocked-out       |
|                                | robz_open_inside_burst                    | vehicle at a burst; no roll        |
| robz_open_mesh_no_op_top       | safety_open_inside.inc,                   | burst on the mesh top of a vehicle |
|                                | robz_open_mesh_burst                      | that lost its open-top tag         |
| robz_open_mesh_weak            | safety_open_inside.inc,                   | burst on the mesh too weak for the |
|                                | robz_open_mesh_burst                      | inside roll                        |
| robz_open_mesh_cap_bullet      | safety_open_inside.inc,                   | a round struck mesh_cap: its def   |
|                                | bullet_hit                                | line (no bullets) is missing       |
| robz_sa_tag_stale              | tank.inc, robz_sa_class                   | a calibre class tag was still on   |
|                                |                                           | the vehicle at the next pierce     |
| robz_sa_bullet_shell           | tank.inc, robz_sa_class                   | an ammo tagged bullet and shell    |
|                                |                                           | pierced; both row sets run         |
| robz_sa_class_unknown          | tank.inc, robz_sa_class                   | bullet with no calibre tag; taken  |
|                                |                                           | as rifle ball                      |
| robz_sa_row_missed             | tank_light / medium / heavy /             | a bullet pierce got no class tag;  |
|                                | armoredcar.inc, on pierce                 | no bullet row ran                  |
| robz_open_floor_hull_tag       | safety_open_inside.inc, on pierce         | a pierced op_in volume also has a  |
|                                |                                           | hull tag; its hull rows skipped    |
| robz_open_floor_bullet_burst   | safety_open_inside.inc                    | a bursting round tagged bullet hit |
|                                |                                           | an op_in volume; no inside mark    |
| robz_sa_car_row_missed         | car.inc, car pierce                       | a bullet pierce got no class tag;  |
|                                |                                           | no bullet row ran                  |
| robz_sa_moto_row_missed        | moto.inc, moto pierce                     | a bullet pierce got no class tag;  |
|                                |                                           | no bullet row ran                  |
| robz_pierce_fuel_called        | car.inc, car on pierce_fuel               | something still calls the fuel     |
|                                |                                           | tank fire handler (rows are off)   |
| robz_nx_burnout_on_ok          | vehicle.inc, explosion gate               | burn-out ran on a vehicle already  |
|                                |                                           | cleared to explode (nx_ok)         |
| robz_nx_burnout_failed         | vehicle.inc, explosion gate               | burn-out did not end the vehicle   |
| robz_nx_big_load_untagged      | vehicle.inc, explosion gate               | big explosive load on a vehicle    |
|                                |                                           | with no shell carrier tag          |
| robz_nx_fuel_truck_exploded    | car.inc, fuel_tank                        | a fuel truck reached an explosion  |
|                                |                                           | path; it should only burn          |
| robz_nx_gun_wreck_on_ok        | cannon.inc, explosion gate                | quiet wreck asked for a gun that   |
|                                |                                           | passed the explosion gate          |
| robz_nx_gun_burn_called        | cannon.inc, _burn                         | something tried to set a gun       |
|                                |                                           | burning; refused                   |
| robz_tear_no_bone              | robz_tear.inc, robz_tear_bone             | a tear row found no bone of that   |
|                                |                                           | name on the model (model gap)      |
| robz_tear_wheel_no_part        | robz_tear.inc, robz_tear_flat             | wheel volume has no wheel part,    |
|                                |                                           | no flat set (def gap)              |
| robz_tear_wheel_class_low      | robz_tear.inc, robz_tear_vehicle_wheel    | more wheels destroyed than the     |
|                                |                                           | wheel class block allows           |
| robz_tear_death_no_wheel       | robz_tear.inc, robz_tear_death_wheels     | explosion death, wreck has none of |
|                                |                                           | the ten wheel bones wheell wheelr  |
|                                |                                           | wheell1-4 wheelr1-4 (rear wheels   |
|                                |                                           | too: owner 2026-12-06 "Add rear    |
|                                |                                           | wheels to the wheel check")        |
| robz_tear_gun_no_link          | cannon.inc, tear_wheel                    | gun lost a wheel, model has no     |
|                                |                                           | link1 bone                         |
| robz_tear_qblast_live          | cannon.inc, blast_hit                     | blast mark for the quiet wreck on  |
|                                |                                           | a gun that is not wrecked          |
| robz_tear_gun_death_ungated    | cannon.inc, cannon and mortar cut_parts   | explosion death of a gun without   |
|                                |                                           | the explosion gate mark nx_ok      |
| robz_tear_car_death_ungated    | car.inc, cut_parts                        | parts thrown on a death with no    |
|                                |                                           | nx_ok, energy_overload or crush    |
| robz_tear_moto_death_ungated   | moto.inc, cut_parts                       | same for motorcycles               |
| robz_tear_turret_live          | tank.inc, tear_turret handlers            | turret toss asked of a live tank   |
| robz_tear_tank_parts_no_load   | tank/general_scripts_defines.inc,         | parts on a tank death with no      |
|                                | cut_parts                                 | nx_ok and no energy_overload       |

## Vehicle load gate, loadgate C (main mod, set/interaction_entity, 2026-12-04)

Owner 2026-12-04: "set blast loads thresholds and sizes based on individual vehicles and their base loads".
Rows and tags come from build/loadgate/loadgate_gen.js; robz_loadgate.inc is generated, do not edit.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_nx_base_tag_missing       | vehicle.inc, robz_nx_check                | a def without generated load tags  |
|                                |                                           | passed an old class line and       |
|                                |                                           | explodes by the class rule; rerun  |
|                                |                                           | the generator                      |
| robz_nx_step_missing           | robz_loadgate.inc, robz_nx_drift_check    | a def with a robz_nxr_ tag matched |
|                                |                                           | no generated threshold row         |
|                                |                                           | (drift); class lines used          |
| robz_nx_ratio_tag_missing      | robz_loadgate.inc, robz_nx_step_pick      | a def with a robz_nxt_ tag has no  |
|                                |                                           | robz_nxr_ row; no load blast       |
| robz_nx_blast_step_none        | robz_loadgate.inc, robz_nx_blast_gen      | a gated vehicle reached its load   |
|                                |                                           | blast with no nx_step tag; no      |
|                                |                                           | load blast                         |
| robz_nx_load_over_base         | robz_loadgate.inc, robz_nx_gate_gen       | load aboard is over 1.5 x the base |
|                                |                                           | load of its bucket; step capped    |

## Slow cook-off and propellant, cookoff build 1 and 2 (main mod, set/interaction_entity, 2026-12-04)

Owner 2026-12-04: "they should have a slow cook off mode based on actual historical sources. Old robz system had
something like this but in general."; then "Handle propellants as well"; then (Build 2) "Yes, tanks too".
Rows and def tags come from build/loadgate/loadgate_gen.js (robz_cookoff_gen.inc, generated); robz_cookoff.inc is
hand-written. Nothing has run in the game [T]; none of these should print in a normal match.
2026-12-11 owner: "The throw sparks up fx during a cook off still continues to happen long after (many
minutes) the model died"; then "Do the proposed fixes to the fx.": cap 90 s [I], new alert robz_ck_overrun.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_ck_double_start           | robz_cookoff.inc, robz_ck_start /         | the slow cook-off asked twice (a   |
|                                | robz_ck_tail                              | second burn-out or cook-off path); |
|                                |                                           | no second start                    |
| robz_ck_box_tags_missing       | robz_cookoff.inc, robz_ck_start /         | a burning vehicle has no cook-off  |
|                                | robz_ck_tail                              | tags (def outside the main mod or  |
|                                |                                           | generator not rerun); no slow      |
|                                |                                           | cook-off                           |
| robz_ck_item_row_missing       | robz_cookoff_gen.inc,                     | an event found no item blast row;  |
|                                | robz_ck_blast_<kind>                      | no blast; rerun the generator      |
| robz_ck_on_gate_ok             | robz_cookoff.inc, robz_ck_start           | Build 1 start on a vehicle that    |
|                                |                                           | passed the explosion gate (a       |
|                                |                                           | caller skipped it); runs anyway    |
| robz_ck_gun_called             | cannon.inc, robz_ck_start / robz_ck_tail  | the slow cook-off asked on a gun   |
|                                | overloads                                 | or mortar; refused (owner rule)    |
| robz_ck_box_looted             | robz_cookoff.inc, robz_ck_live            | items taken from a cooking-off     |
|                                |                                           | box; later box events run with the |
|                                |                                           | chance share now / share at start  |
| robz_ck_mass_step_none         | robz_cookoff_gen.inc,                     | the mass event found no box kg     |
|                                | robz_ck_mass_step_gen                     | row; smallest step used            |
| robz_ck_event_after_end        | robz_cookoff.inc, robz_ck_late            | an event ran after the end or      |
|                                |                                           | after the mass event (a kill_delay |
|                                |                                           | missed); nothing done              |
| robz_ck_overrun                | robz_cookoff.inc, robz_ck_ev_<kind> /     | added 2026-12-11: an event or the  |
|                                | robz_ck_mass (define robz_ck_overrun)     | mass event came due after the 90 s |
|                                |                                           | cap (tag ck_cap, a timer the cut   |
|                                |                                           | missed); dropped, mode ended       |
| robz_ck_share_band_none        | robz_cookoff_gen.inc, robz_ck_share_gen / | a tagged def found no share row    |
|                                | robz_ck_live_gen                          | (drift); full share used           |
| robz_ck_tail_no_snap           | robz_cookoff.inc, robz_ck_tail            | Build 2 tail found no snapshot of  |
|                                |                                           | the box; full box and base         |
|                                |                                           | propellant band assumed            |
| robz_ck_tail_refused           | robz_cookoff.inc, robz_ck_tail            | tail asked for a def without       |
|                                |                                           | robz_cktail (its gate can not      |
|                                |                                           | open); no tail                     |
| robz_prop_tag_missing          | robz_cookoff.inc, robz_prop_band_read     | a vehicle with explosives aboard   |
|                                |                                           | has no propellant tags; old        |
|                                |                                           | explosive count bands used; once   |
|                                |                                           | per vehicle                        |
| robz_prop_mass_row_missing     | robz_cookoff.inc, robz_prop_band_read     | a tagged def found no min_mass row |
|                                |                                           | (drift); base band used            |
| robz_prop_mass_under_empty     | robz_cookoff.inc, robz_prop_band_read     | vehicle mass reads under its def   |
|                                |                                           | mass (engine mass differs); base   |
|                                |                                           | band used as full; once per        |
|                                |                                           | vehicle                            |
| robz_prop_load_over_base       | robz_cookoff.inc, robz_prop_band_read     | over 1.5 x the base propellant     |
|                                |                                           | aboard (rounds picked up); top     |
|                                |                                           | band; once per vehicle             |
| robz_fire_explode_zero_load    | tank/safeties/safety_fire.inc,            | changed text: ammunition fire with |
|                                | robz_fire_ammo                            | no propellant aboard (was: no      |
|                                |                                           | rounds); no explosion, burns out   |

## Review fixes, wave 23 (main mod, set/interaction_entity, 2026-12-04)

Owner 2026-12-04: "Launch a couple of negatively biased fable agents to see if there are any errors in our systems
from a high level." Three hostile reviews; the faults that held were fixed (BALANCE.md 0zzzv, open items N-179).
Nothing has run in the game [T]; none of these should print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_car_blast_ko_failed       | car.inc, {on "blast_body"}, the quiet     | the gate was shut, the quiet blast |
|                                | wreck branch (review fixes A2)            | wreck ran, but the car is still    |
|                                |                                           | not tagged destroyed               |
| robz_moto_blast_ko_failed      | moto.inc, break_armor blast row           | the same for a motorcycle          |
|                                | (min_energy 3, review fixes A2)           |                                    |
| robz_goliath_twice             | tank.inc, sdkfz303 {on "explosion"        | the Goliath explosion was asked    |
|                                | overload} (review fixes A6)               | again before the delete; nothing   |
|                                |                                           | more happens (was: up to 3 blasts) |
| robz_sturmtiger_no_gate        | tank.inc, sturmtiger _explosion           | the def has no generated load tags |
|                                | (review fixes A7)                         | (nx_gen); the old c4 5 blast runs; |
|                                |                                           | rerun build/loadgate/loadgate_gen  |
| robz_pierce_ko_twice (changed) | tank/safeties/combat_capable_check.inc,   | pierce knock-out on a vehicle      |
|                                | cumulative_damage_knockout (review fixes  | already knocked out: body skipped, |
|                                | A4)                                       | mp_destroy only (was: ran again)   |

## Minor bleeding class, wave 23 (main mod, set/interaction_entity, 2026-12-04)

Owner 2026-12-04: "All damage over 10 should cause a new minor bleeding class at 1/4 damage rate." (BALANCE.md
0zzzza, open items N-186). Nothing has run in the game [T]; none of these should print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_bleed_both_classes        | human.inc {on "bleed_tick"}, major        | a man carries the major and the    |
|                                | branch                                    | minor tag at once; the tick takes  |
|                                |                                           | the major amount                   |
| robz_bleed_count_over_limit    | human.inc {on "bleed_tick"}, major        | the minor count tag                |
|                                | branch                                    | human_bleed_minor_2 outlived the   |
|                                |                                           | switch to major                    |
| robz_bleed_tick_no_class       | human.inc {on "bleed_tick"}, last else    | bleeding runs with no class tag    |
|                                |                                           | (old save or lost tag); it is      |
|                                |                                           | ended at once                      |
| robz_bleed_end_tag_left        | human.inc {on "bleed_end"}, after the     | one of the 5 bleeding tags is      |
|                                | removal (names the tag)                   | still set after bleed_end          |
| robz_frag_roll_no_zone         | human.inc {on "frag_roll"}                | the fragment roll found no zone    |
|                                |                                           | mark; no fragment wound rolled     |

## Review leftovers, wave 23 (main mod, set/interaction_entity, 2026-12-04)

Owner 2026-12-04: "Fix the proven faults". Leftovers of the review fixes (BALANCE.md 0zzzv, open items N-180).
Nothing has run in the game [T]; none of these should print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_turret_ko_crew_left       | tank/general_scripts_defines.inc,         | the crew is still aboard           |
|                                | {on "turret_destroyed"}, 7 s after the    | (operatable) when the turret       |
|                                | knock-out, before mp_destroy              | knock-out wreck is made; the wreck |
|                                | (review leftovers 1)                      | is made anyway                     |
| robz_fuel_fire_ko_crew_left    | tank/general_scripts_defines.inc,         | the same for the fire knock-out    |
|                                | {on "fuel_fire_2"}, 13 s after the        | (crew_bail emits up to 12 s)       |
|                                | knock-out (review leftovers 1)            |                                    |

Rows corrected the same day (review leftovers 8): robz_canister_ring_no_band (main mod band 0.0001-0.0001025,
the row gave the test range band), robz_fire_fill_out_of_band (define no longer called), robz_fire_load_class_missing
(reference now propellant, 60 kg), and the line numbers of robz_mantlet_gun_turret_tag,
robz_mantlet_gun_no_mantlet_tag, robz_module_destroyed_repaired, robz_hew_lodged_no_half,
robz_shrapnel_carrier_not_deleted, robz_shrapnel_carrier_stopped_before_burst and robz_shrapnel_ring_with_source.
Every other table row that states a number was compared with its script: no other value differs.

## Auto smoke, wave 23 (main mod, set/interaction_entity/human.inc, 2026-12-05)

Owner 2026-12-05: "Auto smoke is meant to auto deploy when hit or shot at." (BALANCE.md 0zzzzp, open items N-206).
Nothing has run in the game [T]; none of these should print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_auto_smoke_arm_dead       | human.inc {on "robz_auto_smoke_arm"},     | the auto smoke order readied a     |
|                                | first line                                | grenade on a dead man              |
| robz_auto_smoke_ladder_gap     | human.inc {on "robz_auto_smoke_arm"},     | a readied count tag (_2 or _3) is  |
|                                | last line; {on "robz_auto_smoke_hit"},    | set without the one below it; at a |
|                                | else branch (one test per hit)            | hit the man does not deploy        |
| robz_auto_smoke_deploy_no_     | human.inc {on "robz_auto_smoke_deploy"},  | the deploy ran without the 20 s    |
| cooldown                       | first line                                | cooldown tag: called from          |
|                                |                                           | somewhere else                     |

## Tree line, treematch (main mod, set/interaction_entity/dummy.inc, 2026-12-05)

Owner 2026-12-05: "Trees / Add a copy / Have a fall back in case it didnt spawn" (BALANCE.md 0zzzzt, open items N-213).
Nothing has run in the game [T]; it should not print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_tree_line_in_water        | dummy.inc {"tree_attach_line"} {on spawn},| a tree line was put down on a cell |
|                                | the terrain_fx "water" and "deep_water"   | whose ground is water or deep      |
|                                | branches (free: only after the 7 ground   | water; the plain tree_attach trees |
|                                | tests failed, once per line)              | spawn there as before              |

Checked and not alerted: a spawn that makes no entity runs nothing and has no else, so a failed tree can not
raise an alert from data; the names are checked at build time instead (verify.js, records).

## Vehicle auto smoke, autosmoke2 (main mod, set/interaction_entity/vehicle.inc, 2026-12-05)

Owner 2026-12-05: "Build the auto smoke out based on plan." (BALANCE.md 0zzzzu, open items N-214).
Nothing has run in the game [T]; none of these should print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_asv_class_unknown         | vehicle.inc define robz_asv,              | a launcher vehicle with no class   |
|                                | {on "robz_asv_size"}, final else (free)   | (var light/medium/heavy_tank, tag  |
|                                |                                           | armored_car) took a shell hit;     |
|                                |                                           | treated as light                   |
| robz_asv_fire_no_cooldown      | vehicle.inc define robz_asv,              | the auto launch ran without the    |
|                                | {on "robz_asv_fire"}, first line (one     | 20 s cooldown tag: called from     |
|                                | test per launch)                          | somewhere else                     |

Checked and not alerted: a gate that fails at the launch (vehicle dead, crew gone, charges spent in the 0.5 s) is
normal play, not unexpected; a vehicle without launchers that gets the button shows a message, not an alert.

## Vehicle smoke launchers, job launchers (main mod, set/interaction_entity/robz_smoke_launchers.inc, 2026-12-05)

Owner 2026-12-05: "do deep research into what vehicles had smoke launchers and their pattern. Use the current games
scripts for scale and setup. Then add them. Japan for instance had long range smokes"; then "Adapt a scale for the
smoke launchers. Add bones as needed" (BALANCE.md 0zzzzv, open items N-217, notes/robz-smoke-launchers.md).
Nothing has run in the game [T]; none of these should print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_ger_rack_foreign_counter  | define robz_smoke_ger_rack,               | tag smoke6_launched is set on      |
|                                | {on "smoke_launcher"}, first line (one    | this 5-shot launcher: a second     |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_hun_rack_foreign_counter  | define robz_smoke_hun_rack,               | tag smoke6_launched is set on      |
|                                | {on "smoke_launcher"}, first line (one    | this 5-shot launcher: a second     |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_ita_box_foreign_counter   | define robz_smoke_ita_box,                | tag smoke5_launched is set on      |
|                                | {on "smoke_launcher"}, first line (one    | this 4-shot launcher: a second     |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_sov_mdsh_foreign_counter  | define robz_smoke_sov_mdsh,               | tag smoke3_launched is set on      |
|                                | {on "smoke_launcher"}, first line (one    | this 2-shot launcher: a second     |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_ger_cups_foreign_counter  | define robz_smoke_ger_cups,               | tag smoke7_launched is set on      |
|                                | {on "smoke_launcher"}, first line (one    | this 6-shot launcher: a second     |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_ger_cups_sides_foreign_counter | define robz_smoke_ger_cups_sides,         | tag smoke7_launched is set on      |
|                                | {on "smoke_launcher"}, first line (one    | this 6-shot launcher: a second     |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_ger_cups_hull_foreign_counter | define robz_smoke_ger_cups_hull,          | tag smoke7_launched is set on      |
|                                | {on "smoke_launcher"}, first line (one    | this 6-shot launcher: a second     |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_ger_nvw_foreign_counter   | define robz_smoke_ger_nvw,                | tag smoke11_launched is set on     |
|                                | {on "smoke_launcher"}, first line (one    | this 10-shot launcher: a second    |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_ger_nvw_hull_foreign_counter | define robz_smoke_ger_nvw_hull,           | tag smoke11_launched is set on     |
|                                | {on "smoke_launcher"}, first line (one    | this 10-shot launcher: a second    |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_gb_4inch_foreign_counter  | define robz_smoke_gb_4inch,               | tag smoke3_launched is set on      |
|                                | {on "smoke_launcher"}, first line (one    | this 2-shot launcher: a second     |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_gb_2inch_foreign_counter  | define robz_smoke_gb_2inch,               | tag smoke31_launched is set on     |
|                                | {on "smoke_launcher"}, first line (one    | this 30-shot launcher: a second    |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_us_m3_foreign_counter     | define robz_smoke_us_m3,                  | tag smoke19_launched is set on     |
|                                | {on "smoke_launcher"}, first line (one    | this 18-shot launcher: a second    |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_us_m3_105_foreign_counter | define robz_smoke_us_m3_105,              | tag smoke13_launched is set on     |
|                                | {on "smoke_launcher"}, first line (one    | this 12-shot launcher: a second    |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_us_m3_m24_foreign_counter | define robz_smoke_us_m3_m24,              | tag smoke13_launched is set on     |
|                                | {on "smoke_launcher"}, first line (one    | this 12-shot launcher: a second    |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |
| robz_jp_candle_foreign_counter | define robz_smoke_jp_candle,              | tag smoke3_launched is set on      |
|                                | {on "smoke_launcher"}, first line (one    | this 2-shot launcher: a second     |
|                                | test per press)                           | launcher define (an old call that  |
|                                |                                           | phase 2 missed) counts here too    |

Checked and not alerted: a missing bone (turret, body, smoke_launcher_left / _right) can NOT be detected in
script: the spawn does nothing or starts at the model origin [I]; the fit list was checked against the models
instead (E:/arsenal-tmp/wave23/launchers/check_fit1.js). An empty launcher and a press while reloading are normal
play (messages, not alerts). The MDSh trail stops quietly when the tank is destroyed (normal).

## Bleeding for rounds with no damage roll, wave 23 (main mod, set/interaction_entity/human.inc, 2026-12-05)

Owner 2026-12-05: "these are generally already lethal but they can get bleeding" (BALANCE.md 0zzzzz, open items N-224).
Nothing has run in the game [T]; this should not print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_bleed_noroll_has_class    | human.inc {on "robz_bleed_noroll_check"}, | a no-roll round (tag ptr20, ptr,   |
|                                | called from the no-roll step at the end   | shotgun, stab or beam) also        |
|                                | of process_bullet_hit (names the tag)     | carries a class tag: bleeding      |
|                                |                                           | rolls twice on one hit             |

Cost: up to 23 tag tests, only on hits by the five no-roll rounds; no test on any other hit. This is over the
one-test rule of section 1 for those rare hits; the owner may have it cut to a static check instead.

## Ammunition fire outcome, ammorework (main mod, set/interaction_entity, 2026-12-05)

Owner 2026-12-05: "do the ammunition reload rework if it still needs done" (BALANCE.md 0zzzzw, open items N-219).
Nothing has run in the game [T]; none of these should print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_af_roll_twice             | tank/safeties/safety_fire.inc             | a second ammunition fire start on  |
|                                | {on "robz_af_start"}, first line          | a vehicle already rolled (tag      |
|                                |                                           | af_roll); a caller skipped the     |
|                                |                                           | af_roll test; nothing happens      |
| robz_af_step_none              | safety_fire.inc define robz_af_roll,      | gate open but no blast step tag    |
|                                | final else of the step chain              | nx_step1..7 after the repick;      |
|                                |                                           | chance 0.25 used                   |
| robz_af_det_gate_shut          | safety_fire.inc {on "robz_af_detonate"}   | detonation timer ran but nx_ok is  |
|                                |                                           | missing; burns out instead         |
|                                |                                           | (robz_nx_burnout)                  |
| robz_af_det_on_burnt           | vehicle.inc {on "explosion"}, first test  | explosion asked of a vehicle that  |
|                                |                                           | burnt out (tag af_burn): an outside|
|                                |                                           | blast or old cook-off timer;       |
|                                |                                           | nothing happens                    |
| robz_af_rack_round_unknown     | safety_fire.inc define robz_af_rack_mark, | a round pierced into an ammunition |
|                                | final else (job ammorework2, owner "Yes   | zone with no known burster, HEAT   |
|                                | double it"; one chain per zone pierce)    | or solid tag (new ammo file or     |
|                                |                                           | pattern); plain chance used        |

Checked and not alerted: a fire below the gate (no nx_ok) burns out as before, normal play; a detonation timer on a
vehicle that already exploded (able exploded) does nothing, normal.

## Gun blast wear pool, gunwear (main mod, set/interaction_entity/robz_gun_wear.inc, 2026-12-05)

Owner 2026-12-05: "Add the wear pool" (BALANCE.md 0zzzzzh, open items N-235, plan Part 5).
Nothing has run in the game [T]; none of these should print in a normal match.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_gw_ko_dead                | robz_gun_wear.inc define robz_gw_ko,      | a gun pool reached its knock-out   |
|                                | first two tests                           | step on a gun already destroyed or |
|                                |                                           | exploded; no second death          |
| robz_gw_ko_failed              | robz_gun_wear.inc define robz_gw_ko,      | the knock-out called explosion but |
|                                | delay 1 after {call "explosion"}          | 1 s later the gun is neither       |
|                                |                                           | exploded nor destroyed (nx gate or |
|                                |                                           | an overload swallowed the call)    |
| robz_gw_unspawned              | robz_gun_wear.inc define robz_gw_gate,    | a blast reached a class feed but   |
|                                | first test (once per gun)                 | the gun has no robz_gun_classed    |
|                                |                                           | tag: its class block spawn did not |
|                                |                                           | run; the pool still runs           |

Checked and not alerted: a gun with no class word gets no feed at all; robz_gun_unclassed (robz_crash.inc) already
says so on contact. A gun with two class words wears twice; robz_gun_two_classes already says so on spawn. A blast
with no source (script muzzle blasts, crate and vehicle explosions) wears nothing, by design [I].

Added 2026-12-05 (job answers193), owner: "186 add wear classes" (BALANCE.md 0zzzzzo, N-243):

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_gw_fixed_unsized          | robz_gun_wear.inc define                  | a blast reached a robz_gun_fixed   |
|                                | robz_gw_feed_fixed, final else (once per  | gun with no wear-only prop         |
|                                | gun)                                      | robz_gun_wear_g0..g4: old g1 table |
| robz_gw_two_sizes              | robz_gun_wear.inc define                  | a def carries two wear-only props; |
|                                | robz_gw_size_check (spawn)                | the smallest class wins. Quiet     |
|                                |                                           | after loading a save (2026-12-24)  |

## Blast test spawners, blastspawn (main mod, set/interaction_entity/robz_test_blast.inc, 2026-12-05)

Owner 2026-12-05: "Add a bunch of blasts and fragmentation test spawners to the mod so I can test in the editor.
Describe what each representent. Make sure it covers all cases." (open items N-236).
Editor test objects only; nothing has run in the game [T]. None of these should print when a spawner works.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_test_charge_not_detonated | robz_test_blast.inc, every charge         | the charge still exists 2 s after  |
|                                | spawner, delay 2 in the spawned charge    | its spawn: stuff_detonate did not  |
|                                |                                           | run (bad item?); charge deleted    |
| robz_test_drop_not_landed      | robz_test_blast.inc, drop spawners (bomb_ | the dropped shell or bomb still    |
|                                | air, drop_), delay 10 in the spawned drop | exists 10 s after the drop: no     |
|                                |                                           | ground hit; explosion called now   |
| robz_test_callin_still_alive   | robz_test_blast.inc, call_ spawners,      | the call-in entity still exists    |
|                                | delay 20 to 90 in the spawned call-in     | after its last shell should have   |
|                                |                                           | landed (its own delete never ran)  |
| robz_test_thrown_left          | robz_test_blast.inc, gr_molotov, chg_     | the thrown item still exists after |
|                                | kamikaze (3 s), smk_grenade (120 s)       | its handler or smoke should be over|

Checked and not alerted: a spawner placed but never started does nothing, normal. The defines it calls keep
their own alerts (robz_nx_blast_step_none, robz_ck_item_row_missing, the dummy.inc carrier alerts).

## Karl hard to kill, easy to disable, karlrule (main mod, set/interaction_entity/robz_karl.inc, 2026-12-05)

Owner 2026-12-05: "Karl is a massive vehicle that should be hard to kill, but easy to disable. Suggest how to
change that." then "Batch" (open items N-238, notes/robz-karl.md). Block {"karlthor tank"} only. Nothing has run
in the game [T]. Each alert branch holds only the con line.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_karl_explosion_held       | robz_karl.inc, {on "explosion" overload}, | an explosion was asked with no     |
|                                | final else (two lines: dead, live Karl)   | wreck cause: held. Expected after  |
|                                |                                           | stock pierce explosive rows, a     |
|                                |                                           | burn end, an airborne contact      |
| robz_karl_track_blast_untagged | robz_karl.inc, blast_hit on a track       | a blast over 3.0 on a track had no |
|                                | volume, robz_karl_untagged                | size tag: size tags may not reach  |
|                                |                                           | blast_hit, or a sourceless script  |
|                                |                                           | blast; no track break from it      |
| robz_karl_fuel_held            | robz_karl.inc, overloads fuel_leak,       | a fuel or engine fire was asked of |
|                                | fuel_fire, fuel_fire_2, robz_fire_engine  | the Karl: none starts (rule 4)     |
| robz_karl_op_top_preset        | robz_karl.inc, spawn                      | the Karl already had op_top at     |
|                                |                                           | spawn: another rule marks it open. |
|                                |                                           | Quiet after a load (2026-12-24)    |

Checked and not alerted: a second mp_destroy on a dead Karl does nothing (burn and pool paths call it more than
once, normal). A big hit on a wreck does nothing (tag robz_karl_wreck). The rung results fire once each by their
tags. 2026-12-05: robz_karl_hulk_crew_left removed with the hulk, owner:
"it should still run the death script like everything so kills are attributed":
the Karl now dies by the stock mp_destroy.

## Gun big hit and rocket launchers, gunrocket (main mod, robz_gun_bighit.inc, robz_rocket_launchers.inc, 2026-12-05)

Owner 2026-12-05: "Guns hit directly by comparably very large blasts or AP shells should create a tag that can
cause a chance for the gun to be destroyed permanetly"
and "Rocket tube thicknesses should be adjusted and be easy to break. If hit by high energy very
close its ammo should cook off if loaded"
(open items N-240, N-241; notes/robz-gun-permanent-loss.md,
notes/robz-rocket-launchers.md). Nothing has run in the game [T]. Each alert branch holds only the con line.

| alert                    | where                                     | means                                       |
|--------------------------|-------------------------------------------|---------------------------------------------|
| robz_rgb_no_class        | robz_gun_bighit.inc robz_rgb_size, final  | a gun was hit, the unit has no rgs_ class   |
|                          | else                                      | tag: no big-hit test, it only breaks        |
| robz_rgb_pend_stuck      | robz_gun_bighit.inc robz_rgb_mark (one    | an old one-tick mark was still set; dropped |
|                          | test per big direct hit)                  |                                             |
| robz_rl_no_component     | robz_rocket_launchers.inc robz_rl_break_  | a tube was hit, the def has no launcher     |
|                          | gun / _guns, final else                   | component: it cannot break                  |
| robz_rl_clock_missing    | robz_rl_fired, final else                 | fired without a robz_rlt_ row: stays empty  |
| robz_rl_count_missing    | robz_rl_count, final else                 | cook-off without a robz_rln_ row: no events |
| robz_rl_cook_unarmed     | robz_rl_cook_try, final else              | loaded launcher, cook-off hit, neither      |
|                          |                                           | robz_rlck nor robz_rl_nock: only breaks     |

Checked and not alerted: a hit on a broken or destroyed launcher does nothing more (normal); Land Mattress and
Type 4 (robz_rl_nock) only break, silent. The cook-off events reach robz_ck_item_row_missing if an item tag lacks
its row.

## Single-only vehicles and breed kits, spvehicles (build scripts build/singleonly, 2026-12-05)

Owner 2026-12-05: "For fixing the single player missions I mean updating the vehicles to robz standards from what
they were if a direct swap was not possible. Same with the old breeds and just updating their weapons", then "And
inventory". No game script was written or changed by this job (data only: defs, breeds, missions). These alerts
are console lines of the build scripts (vehicles.js, gen.js), printed as ROBZ-ALERT robz_<name>: ...; each one
stops the write of that file and makes the run exit 1. Notes: robz-singleplayer-missions.md part 13.

| alert                     | where                                | means                                       |
|---------------------------|--------------------------------------|---------------------------------------------|
| robz_so_braces            | vehicles.js, before each write       | a planned def or mission would not balance  |
|                           |                                      | its braces (or change the mission depth)    |
| robz_so_apostrophe        | vehicles.js, new comment lines       | an apostrophe in a dated comment            |
| robz_so_place             | vehicles.js, crew links of a twin    | the twin has no such place and the PLACE    |
|                           |                                      | map of the VEH row has none either          |
| robz_so_ammo              | vehicles.js, mission inventories     | the chosen replacement item does not fit a  |
|                           |                                      | gun of the new unit                         |
| robz_so_crash             | vehicles.js, whole run               | the script threw; nothing after it written  |
| robz_so_kit_anchor        | gen.js, KIT table                    | a clone kit line to replace or follow is    |
|                           |                                      | not found exactly once                      |
| robz_so_kit_apostrophe    | gen.js, KIT comment lines            | an apostrophe in a dated comment            |

Not an alert but a stop: "FAIL unclassified base-only unit" (vehicles.js) when a mission uses a base -vehicle def
that the VEH table does not name. The 2026-12-05 run printed none of these.

## In place breeds, units and single-only weapons, spinplace (build scripts build/singleonly, 2026-12-05)

Owner 2026-12-05: "Put all the breeds you swapped back in and update told breeds weapons and inventory in place.
Same with tanks but update their relevant info", then "Single only weapon performance you can look up". No game
script was written or changed by this job (data only: breeds, defs, weapon and shell files, missions). These alerts
are console lines of the build scripts (inplace.js, weapon.js, and the legacy guard of apply.js / vehicles.js),
printed as ROBZ-ALERT robz_<name>: ...; each one stops the write of that file (or the run) and makes the run exit 1.
Notes: robz-singleplayer-missions.md part 14, robz-single-only-guidelines.md parts 10 and 11.

| alert                     | where                      | means                                          |
|---------------------------|----------------------------|------------------------------------------------|
| robz_ip_breed_is_robz     | inplace.js, breeds         | the base breed path already holds a RobZ file  |
|                           |                            | without the spinplace mark: left alone         |
| robz_ip_breed_no_base     | inplace.js, breeds         | no base breed at the roles.json path           |
| robz_ip_breed_near        | inplace.js, breeds         | the nearest RobZ breed has no {inventory}      |
| robz_ip_breed_block       | inplace.js, breeds         | the base breed has no {inventory} block        |
| robz_ip_breed_weapon      | inplace.js, breeds         | a base weapon has no WMAP row (no RobZ kit     |
|                           |                            | line) and is not in KEEP_W                     |
| robz_ip_macro             | inplace.js, kit lines      | a kit macro is not in breed_kit.inc /          |
|                           |                            | breed_macros.inc (or nests too deep)           |
| robz_ip_unit_no_base      | inplace.js, units          | no base def for a UNITS row                    |
| robz_ip_unit_is_robz      | inplace.js, units          | the base def path already holds a RobZ file    |
|                           |                            | without the spinplace mark: left alone         |
| robz_ip_unit_donor        | inplace.js, units          | the donor RobZ unit is not found               |
| robz_ip_unit_weapons      | inplace.js, units          | base and donor weapon counts differ and the    |
|                           |                            | row has no weapon map: weapons left            |
| robz_ip_unit_load         | inplace.js, units          | the base def has no ammunition line to replace |
| robz_ip_unit_braces       | inplace.js, units          | no closing brace to put the RobZ block before  |
| robz_ip_braces            | inplace.js, every write    | a planned file would not balance its braces    |
|                           |                            | (or change a mission depth)                    |
| robz_ip_apostrophe        | inplace.js, new comments   | an apostrophe in a dated comment               |
| robz_ip_crash             | inplace.js, whole run      | the script threw; nothing after it written     |
| robz_wp_is_robz           | weapon.js, every file      | the path holds a RobZ file without the         |
|                           |                            | weapon.js mark: left alone                     |
| robz_wp_braces            | weapon.js, every file      | the planned file does not balance braces       |
| robz_wp_apostrophe        | weapon.js, every file      | an apostrophe in the file                      |
| robz_wp_ascii             | weapon.js, every file      | a byte outside printable ASCII and tab         |
| robz_legacy_script        | apply.js, vehicles.js      | superseded script started without --legacy     |
|                           |                            | (it would redo the swaps); nothing written     |

The 2026-12-05 runs printed none of these (a first --check rerun printed robz_ip_unit_no_base for all 20 units: the
lookup did not yet take the in-place mod def at a base path; fixed in inplace.js before the final runs).

## Vanilla skirmish missions mod merged in, spintegrate (build script build/singleonly/integrate.js, 2026-12-05)

Owner 2026-12-05: "Integrate this mod that fixes them ... Then update any weapons and vehicles to robz standards.
Fix any other edge errors  Fix flak 41 weight". No game script was written or changed (data only: missions, breeds,
weapon / ammunition files, defs). These alerts are console lines of integrate.js, printed as
ROBZ-ALERT robz_<name>: ...; each one stops the write of that file (or the run) and makes the run exit 1.
Notes: robz-singleplayer-missions.md part 15, robz-single-only-guidelines.md part 12.

| alert                     | where                      | means                                          |
|---------------------------|----------------------------|------------------------------------------------|
| robz_int_no_source        | integrate.js, start        | the mod folder (Workshop 2299577549) is gone   |
| robz_int_breed_changed    | integrate.js, breeds       | a copied breed differs from the mod file and   |
|                           |                            | was not written by this script: left alone     |
| robz_int_breed_braces     | integrate.js, breeds       | a mod breed does not balance its braces        |
| robz_int_mission_missing  | integrate.js, missions     | a mod mission has no RobZ copy to merge into   |
| robz_int_git              | integrate.js, missions     | git show / merge-file failed (base 71c7d1db6)  |
| robz_int_merge            | integrate.js, missions     | the merge result is empty or unreadable        |
| robz_int_merge_markers    | integrate.js, missions     | conflict markers left in a merged file         |
| robz_int_include_lost     | integrate.js, missions     | the merged file lost the shared include line   |
| robz_int_dangling         | integrate.js, missions     | an id is linked but its entity block is gone   |
|                           |                            | and could not be put back from the RobZ copy   |
| robz_int_braces           | integrate.js, every write  | a planned file would not balance its braces    |
| robz_int_apostrophe       | integrate.js, new comments | an apostrophe in a dated comment               |
| robz_int_ascii            | integrate.js, new files    | a byte outside printable ASCII and tab         |
| robz_int_is_robz          | integrate.js, new files    | the path holds a RobZ file without the         |
|                           |                            | integrate.js mark: left alone                  |
| robz_int_launch_base      | integrate.js, launchers    | the base arl_il2 / arl_mustang is not found    |
| robz_int_launch_anchor    | integrate.js, launchers    | the base filling line is not found once        |
| robz_int_def_missing      | integrate.js, defs         | a def to change (flak41, bf109g, il-2, p-51)   |
|                           |                            | is not found                                   |
| robz_int_def_anchor       | integrate.js, defs         | an anchor line is not found exactly once       |
| robz_int_texmod_line      | integrate.js, TexMod       | a TexMod line could not be read                |
| robz_int_item_unresolved  | integrate.js, missions     | a renamed / mapped item resolves to no file    |
| robz_int_crash            | integrate.js, whole run    | the script threw; nothing after it written     |

The 2026-12-05 runs printed robz_int_dangling for ids never defined in the RobZ copy either (map-file ids, e.g.
caroline 0x3e5); the check now skips those. The final runs printed none.

## Remaining mission issues, spremain (build script build/singleonly/remain.js, 2026-12-05)

Owner 2026-12-05: "Fix the remaining mission issues". No game script was written or changed (data only: missions,
.lng, defs, bomb and gun files, tank_unarmed.ext). These alerts are console lines of remain.js, printed as
ROBZ-ALERT robz_<name>: ...; each one leaves that line or file unwritten and makes the run exit 1.
Notes: robz-singleplayer-missions.md part 16.

| alert                     | where                      | means                                          |
|---------------------------|----------------------------|------------------------------------------------|
| robz_rem_wrong_kind       | remain.js, ammunition      | a mission item no gun of its unit fires (not a |
|                           |                            | rifle clip carried as supply)                  |
| robz_rem_texmod_shape     | remain.js, TexMod          | a TexMod line or block is not in the shape the |
|                           |                            | rules read (left as it is)                     |
| robz_rem_lng_anchor       | remain.js, text keys       | the neighbour key to insert before is gone     |
| robz_rem_anchor           | remain.js, defs / props    | a line to change is not found exactly once     |
| robz_rem_no_file          | remain.js, text / defs     | a file to change is not in the mod             |
| robz_rem_apostrophe       | remain.js, comments, texts | an apostrophe in a dated comment or new text   |
| robz_rem_ascii            | remain.js, new files       | a byte outside printable ASCII and tab         |
| robz_rem_is_robz          | remain.js, new files       | the path holds a RobZ file without the         |
|                           |                            | remain.js / integrate.js mark: left alone      |
| robz_rem_braces           | remain.js, every write     | a planned file would not balance its braces    |
| robz_rem_crash            | remain.js, whole run       | the script threw; nothing after it written     |

The 2026-12-05 runs printed none.

## Rifle family classes, job rifleclass (build scripts build/rifleclass, 2026-12-05 / 06)

Owner 2026-12-05: "okay implement the rifle pricings. grenadier is a grenader launcher"; later orders of the same
job: BALANCE.md 0zzzzzzzD. No game script was written or changed (price model, soldiers.set, unit cards, four
breeds). These alerts are console lines, printed as ROBZ-ALERT robz_<name>: ...; each one leaves that file unwritten
and makes the run exit 1.

| alert                     | where                          | means                                          |
|---------------------------|--------------------------------|------------------------------------------------|
| robz_rc_model_anchor      | rifleclass_model.js            | a model line to change is not found once       |
| robz_rc_apostrophe        | rifleclass_model.js, .js       | an apostrophe in a dated comment or quote      |
| robz_rc_braces            | rifleclass_model.js            | the model brace balance would change           |
| robz_rc_crash             | rifleclass_model.js, .js       | the script threw; nothing after it written     |
| robz_rc_card_anchor       | rifleclass.js                  | a card or its ;{price} line is not where the   |
|                           |                                | calculator says                                |
| robz_rc_card_cost         | rifleclass.js                  | no single cost() on the card line, or the live |
|                           |                                | cost differs from what the calculator read     |
| robz_rc_card_score        | rifleclass.js                  | an infantry card carries a score               |
| robz_rc2_anchor           | rifleclass_cpcw.js             | a model / soldiers.set line or define is not   |
|                           |                                | found exactly once                             |
| robz_rc2_apostrophe       | rifleclass_cpcw.js             | an apostrophe in the dated comment             |
| robz_rc2_braces           | rifleclass_cpcw.js             | the brace balance would change                 |
| robz_rc2_crash            | rifleclass_cpcw.js             | the script threw; nothing after it written     |
| robz_rc3_anchor           | rifleclass_part3.js            | a model or breed line is not found once        |
| robz_rc3_apostrophe       | rifleclass_part3.js            | an apostrophe in a dated comment               |
| robz_rc3_braces           | rifleclass_part3.js            | the brace balance would change                 |
| robz_rc3_crash            | rifleclass_part3.js            | the script threw; nothing after it written     |
| robz_rc4_anchor           | rifleclass_rows.js             | a soldiers.set row or its ;{price} line is not |
|                           |                                | where the calculator says                      |
| robz_rc4_crash            | rifleclass_rows.js             | the script threw; nothing written              |

The 2026-12-05 / 06 runs printed none (one robz_rc2_braces on a first dry run, from a line end bug in the check
itself; fixed before the real run).

## Price rows for two base game breeds, job pricefill (build script build/pricefill, 2026-12-06)

Owner 2026-12-06: "make sure the bazooka man and squad leaders have the relavant prices. Johnson is an auto rifle
as already said. We are not doing the elite squad rules".
No game script was written or changed (price_model.inc, soldiers.set). build/pricefill/pricefill.js prints these
console lines as ROBZ-ALERT robz_<name>: ...; each one stops the run before the next write and makes it exit 1.

| alert                     | where                          | means                                          |
|---------------------------|--------------------------------|------------------------------------------------|
| robz_pricefill_anchor     | pricefill.js, model / rows     | a model line, a row or the job block markers   |
|                           |                                | are not found exactly once                     |
| robz_pricefill_calc       | pricefill.js, rows             | the calculator did not price a new row         |
| robz_pricefill_cards      | pricefill.js, cards            | a card member sum or price changed (the script |
|                           |                                | does not rewrite card costs)                   |
| robz_pricefill_crash      | pricefill.js, whole run        | the script threw; nothing after it written     |

The 2026-12-06 runs printed none.

## Auto smoke countdown, stun wait and cancel, autosmoke (main mod, vehicle.inc and human.inc, 2026-12-06)

Owner 2026-12-06:
"the auto smoke needs to delay in its response of at least 5 seconds. It needs to be delayed by the stun effect
and needs to be stopped if the tank bails or the hull becomes destroyed or damaged. For infantry they must not be
dead or knocked out." Correction the same day: "The smoke countdown does not start until the stun or
knockdown ends".
(BALANCE.md 0zzzzzzzH, open items N-490). Nothing has run in the game [T]; none of these should print in a normal
match. The earlier rows robz_asv_fire_no_cooldown and robz_auto_smoke_deploy_no_cooldown still hold: the cooldown
tag is now held through the whole wait and its 20 s run starts at the launch / throw.

| alert                          | where                                     | means                              |
|--------------------------------|-------------------------------------------|------------------------------------|
| robz_asv_wait_cap              | vehicle.inc define robz_asv,              | a launch still pending 40 s after  |
|                                | {on "robz_asv_go"}, delay                 | the hit: stuns one after another,  |
|                                | robz_asv_wait_cap (one timer per launch)  | or tag robz_stun / smoke_reloading |
|                                |                                           | never cleared; launch dropped      |
| robz_auto_smoke_none_at_throw  | human.inc {on "robz_auto_smoke_deploy"},  | the throw found no readied grenade |
|                                | final else (free)                         | (tag robz_auto_smoke gone in the   |
|                                |                                           | wait); no smoke                    |

Checked and not alerted: a launch or throw dropped by a bail, a knock-out, a broken hull, death, a vehicle or a man
down 40 s is normal play.

## Hit popups once per hit, effdiag (main mod, tank.inc and tank/tank_*.inc, 2026-12-06)

Owner 2026-12-06: "you are mostly looking for the new script effects added in 1.31". The shared blocks of define
damage_process_bullet_hit (Hit: popups, hit sounds, dust) ran once per class row, 7 times per hit (pbtest run1 b1_01
hitreport.log 26203-26929). They now run once per hit under entity tag rhl_once (BALANCE.md 0zzzzzzzI, open items
N-500). Nothing has run in the game [T]; it should never print.

| alert                 | where                                         | means                                   |
|-----------------------|-----------------------------------------------|-----------------------------------------|
| robz_hl_once_stale    | tank/tank_light.inc, tank_medium.inc,         | tag rhl_once was still set when a new   |
|                       | tank_heavy.inc, tank_armoredcar.inc, {on      | hit started: the clear after the last   |
|                       | bullet_hit} before the first class row (one   | class row did not run; cleared and the  |
|                       | test per hit)                                 | popup shown anyway                      |

## Launcher cook-off needs a pierce, launcherfix (main mod, robz_rocket_launchers.inc, 2026-12-06)

Owner 2026-12-06 (N-511): "yes but it should require penetration of the ammo if it's loaded as the cutoff
for the no explosion cook off". The direct-hit cook-off test moved from {on bullet_hit} to a new {on pierce} of the tube
volume (blocks robz_rl and m4calliope); BALANCE.md 0zzzzzzzJ, open items N-512. Nothing has run in the game [T];
it should never print.

| alert                 | where                                         | means                                   |
|-----------------------|-----------------------------------------------|-----------------------------------------|
| robz_rl_pierce_fg     | robz_rocket_launchers.inc define              | an fg (HE) round gave a pierce event on |
|                       | robz_rl_hit_round, first test (one stuff test | a tube: the engine was read as stopping |
|                       | per pierce of a tube)                         | fg rounds on any plate of 2 mm and up;  |
|                       |                                               | the cook-off test runs for it anyway    |

Round 2, 2026-12-06 (N-513, owner "yes"): any piercing round cooks a loaded launcher off, the blast cook-off line
is off. No new alert: only the engine bullet code raises pierce (eBullet.cpp:890, always with a bullet), so no
non-round pierce can arrive; robz_rl_pierce_fg kept.

## Auto smoke OFF by default for player vehicles, launcherfix round 3 (main mod, vehicle.inc, 2026-12-06)

Owner 2026-12-06: "Auto deploy smoke should be off by default". A player vehicle (user_control) is OFF until its
button sets tag robz_asv_on; AI and bot vehicles keep ON by default (BALANCE.md 0zzzzzzzM, open items N-515).
Not run in the game [T].

| alert                 | where                                         | means                                   |
|-----------------------|-----------------------------------------------|-----------------------------------------|
| robz_asv_on_off_both  | vehicle.inc define robz_asv, {on              | a vehicle carries robz_asv_on and       |
|                       | "robz_asv_go"} first line (one tag test per   | robz_asv_off at once (the button sets   |
|                       | auto smoke trigger)                           | only one); robz_asv_on wins for a       |
|                       |                                               | player vehicle                          |

## Mantlet plate turret tag, mantletplate (main mod, set/interaction_entity/tank.inc, 2026-12-06)

Owner 2026-12-06: "Add a thin plate behind the mantlet if there is not anything there. That is the turret hit box".
16 defs got a 0.1 mm box plate_mantlet behind the mantlet, tagged turret and mantlet_plate (BALANCE.md 0zzzzzzzP,
open items N-535 to N-539). Not run in the game [T]; it should never print.

| alert                        | where                                     | means                                    |
|------------------------------|-------------------------------------------|------------------------------------------|
| robz_mantlet_plate_no_turret | tank.inc damage_process_pierce, before    | a pierced plate_mantlet volume has no    |
|                              | the gun_hit row (one tag test per pierce) | turret tag: its def block is missing (a  |
|                              |                                           | stale whole-file copy in a sub-mod,      |
|                              |                                           | N-537), so no turret rows run            |

Run 5 robz_mantlet_gun_turret_tag on t34_2 and kv1 (2026-12-06): not the main mod. The sub-mod robz shrapnel
canister holds stale whole-file copies of 21 defs with the old one-string {tags "-turret mantlet_gun"} block;
rerun its build/gen_copies.js (N-537).

## Script fixes: cook-off, wear results, rifle count, scrfix1 (main mod, set/interaction_entity, 2026-12-06)

Owner 2026-12-06: "The amunition cook off keeps happening." / "same tank cook off fx multiple times" (cook1);
"The wear effects like periscope and torsion bar dont actually do anything beyond text." (wear1); "Halftracks
still show the % degraded from rifle fire" (degr1). Diagnosis records in E:/arsenal-tmp/wave23. Nothing has run in
the game [T]; none of these should print in a normal match.

| alert                       | where                                      | means                                    |
|-----------------------------|--------------------------------------------|------------------------------------------|
| robz_ck_tail_after_vent     | robz_cookoff.inc {on "robz_ck_tail"},      | the slow tail was asked for a tank that  |
|                             | first test (one tag test per tail call)    | already cooked off at the hatches (tag   |
|                             |                                            | af_burn); refused, no second cook-off    |
| robz_fuel_fire_on_wreck     | vehicle.inc {on "burn_volume"}, engine and | an outside fire reached the engine of a  |
|                             | engine1 branches (one tag test per engine  | wreck (tag destroyed): no fuel fire, no  |
|                             | volume set burning)                        | fuel fireballs; may print once per       |
|                             |                                            | engine volume when a wreck stands in fire|
| robz_susp_no_running_gear   | tank/safeties/safety_modules.inc           | a suspension break reached a vehicle     |
|                             | robz_mod_suspension, final else of the     | with neither a wheel nor a track part:   |
|                             | running gear test (rare roll)              | no speed cap, the rule is spent          |
| robz_pierce_count_tag_stale | tank/safeties/penetration_safety.inc {on   | tag pc_hm (HMG round marker for the      |
|                             | pierce}, bullet branch, first line (one    | damage count) was still set at the next  |
|                             | tag test per bullet pierce)                | bullet pierce; removed, count goes on    |

## End-state popups, popfix1 (main mod, set/interaction_entity/robz_endstate.inc, 2026-12-06)

Owner 2026-12-06: "Sometimes the scripts text popups dont make it clear when a tank is dead or crew bails and its
about to die." and "knocked out can pop up after hull destroyed". Diagnosis E:/arsenal-tmp/wave23/popup1.records.md,
build E:/arsenal-tmp/wave23/popfix1.records.md. Nothing has run in the game [T]. Both alerts are EXPECTED in play
(later hits and fires on wrecks, a spall row one tick after a wreck): they log the old wrong popup, not an error.

| alert                       | where                                      | means                                    |
|-----------------------------|--------------------------------------------|------------------------------------------|
| robz_end_ko_on_dead         | robz_endstate.inc define robz_end_ko,      | a knock-out line was asked on a vehicle  |
|                             | first test (one tag test per knock-out     | that already has its end line (tag       |
|                             | line asked)                                | robz_end): no popup; the old bug path    |
|                             |                                            | "knocked out after hull destroyed"       |
| robz_end_bail_on_dead       | robz_endstate.inc define robz_end_bail,    | an intact-bail line (Crew Bailing:       |
|                             | first and second test (two tag tests per   | Vehicle Intact) was asked on a vehicle   |
|                             | bail line asked)                           | with an end line or tagged destroyed: no |
|                             |                                            | popup (the delayed bail after a same-hit |
|                             |                                            | knock-out, path h)                       |

## Ram contacts in the crash rule, crashram (main mod, set/interaction_entity/robz_crash.inc, 2026-12-10)

Owner 2026-12-10: "Make sure the collision script is equipped to handle this." (this = ram volumes). Review:
notes/robz-crash-ram-review.md. Nothing has run in the game [T]; neither should print in a normal match.

| alert                       | where                                      | means                                    |
|-----------------------------|--------------------------------------------|------------------------------------------|
| robz_crash_ram_crush        | robz_crash.inc define robz_crash_hit,      | the crush step (other drove into this    |
|                             | crush step, line 211 (cost none: inside    | vehicle above the crush speed) met this  |
|                             | the rare crush branch)                     | vehicle on its own ram box; a ram is     |
|                             |                                            | live only on the pushing side, so this   |
|                             |                                            | is unexpected; wrecked as a body touch   |
| robz_crash_gun_ram          | robz_crash.inc define robz_crash_gun_hit,  | a gun touched with its own ram box; gun  |
|                             | first test, line 595 (one test per gun     | colliders have no canPush, so a gun ram  |
|                             | contact past the grace and wreck guards)   | is never live; the gun tables have no    |
|                             |                                            | ram rule, nothing more is done           |

Checked and not alerted: a ram step on a vehicle with no body part (robz_crash_ram_part) or no trackleft /
trackright part (robz_crash_ram_track) does nothing; telling "no part" from "part already broken" needs two or
three part tests per contact, over the cost rule. Wheeled vehicles have no track part by design.

## Blast fix, steps 1-6, blastfix (main mod, tank/safeties/safety_pool.inc and safety_modules.inc, 2026-12-10)

Owner 2026-12-10: "Do all steps and test at end" (plan notes/robz-blast-fix-plan.md). Build notes:
notes/robz-blast-fix-build-a.md, notes/robz-blast-fix-build-b.md. Simulator only, nothing has run in the game [T].
None of these should print in a normal match. The side text of robz_module_volume_unknown is in the row of
section 6.1 too.

| alert                       | where                                      | means                                    |
|-----------------------------|--------------------------------------------|------------------------------------------|
| robz_pool_volume_unknown    | safety_pool.inc define robz_pool_part,     | the first volume a hit or blast reached  |
|                             | final else (cost none)                     | is in no list of the pool. It wears the  |
|                             |                                            | body (since 2026-12-30; was: no wear).   |
|                             |                                            | Add the volume name to the right list    |
| robz_floor_no_side          | safety_pool.inc define robz_pool_floor,    | the floor rule (ground burst through a   |
|                             | final else (cost none)                     | body plate) found no side fitting and no |
|                             |                                            | front or back position: no wear          |
| robz_floor_break_missing    | safety_pool.inc define                     | the floor rule held body_break for 0.2 s |
|                             | robz_pool_floor_hold, inside the 0.2 s     | but no hull break came (no sg_gbk): the  |
|                             | timer (one timer per floor event)          | hold is undone                           |
| robz_module_volume_unknown  | safety_modules.inc define                  | a wear event on the side pool has no     |
| (side text)                 | robz_modules_side, final else (cost none)  | part tag sg_p_*: no module roll          |

## Red to black and torn parts, redblack (main mod, set/interaction_entity/robz_redblack.inc, 2026-12-10)

Owner 2026-12-10: "batch make sure all components can transition from red damaged to black destroyed by all
means" and "torn off components should always be black". Audit note: notes/robz-red-to-black-audit.md. Nothing
has run in the game [T]; none of these should print in a normal match.

| alert                       | where                                      | means                                    |
|-----------------------------|--------------------------------------------|------------------------------------------|
| robz_rb_destroy_failed      | robz_redblack.inc define robz_rb (one part | a broken (red) part rolled destroy but   |
|                             | test, only when the destroy roll came up)  | a part with its tag is still not         |
|                             |                                            | destroyed after it: tag mismatch or the  |
|                             |                                            | engine refused                           |
| robz_rb_cur_failed          | robz_redblack.inc define robz_rb_cur (one  | same, for the part of the hit itself     |
|                             | test, only when the destroy roll came up)  | (break_armor_again, robz_rb_again)       |
| robz_rb_flag_on_broken      | tank/general_scripts_defines.inc           | the flag transmission_destroyed was set  |
|                             | transmission_break, broken branch (one     | on a transmission already broken (the    |
|                             | flag test per call on a broken             | flag came after the first break): the    |
|                             | transmission)                              | transmission is destroyed now            |
| robz_torn_not_black         | robz_redblack.inc defines robz_torn_cur    | a tear site called destroy but the torn  |
|                             | and robz_torn (one part test per tear)     | part is still working or broken after    |
|                             |                                            | it: engine refused or tag mismatch       |

## Breech box is part gun, breechgun (main mod, interaction_entity/tank.inc, general_scripts_defines.inc, 2026-12-11)

Owner 2026-12-11: "breach box should be a gun component". The gun_breech box is a volume of part gun
(properties/tank_unarmed.ext new_components, new_components_vol.ext); the part gun_breech is gone, and the script
rolls that named it now act on the gun. Nothing has run in the game [T]; none of these should print in a match.

| alert                       | where                                      | means                                    |
|-----------------------------|--------------------------------------------|------------------------------------------|
| robz_breech_part_left       | tank.inc damage_process_pierce, the three  | a part gun_breech still exists (a def or |
|                             | breech rolls (one part count test, only    | file keeps its own component), so the    |
|                             | when the breech roll came up)              | box may not feed the gun                 |
| robz_breech_no_gun_part     | tank.inc damage_process_pierce, the three  | the breech roll broke nothing: the       |
|                             | breech rolls (one part test after the      | vehicle has no part gun (or its tag      |
|                             | break, only on a working gun)              | differs); report shown, no damage        |
| robz_breech_fire_broken_gun | general_scripts_defines.inc on fire gun /  | the main gun (or its second fire mode)   |
|                             | gun1_2 (free: inside the branch for a gun  | fired while part gun is broken or        |
|                             | that is not working)                       | destroyed; vehicle.inc should stop it    |

Cost: the two pierce alerts run only after a breech roll passed (rare), never per hit; the fire alert is free.
No flag name added (the flag gun_breech_destroyed is no longer set).

## Cannon gun kill and small HE hold, cannonfix (main mod, set/interaction_entity/cannon.inc, 2026-12-11)

Owner 2026-12-11: "small caliber he do need a direct hit to be destroyed" and "an ap kill is probably fair it the
main gun is h it hard. Come up with a realistic answer". Notes: notes/robz-cannon-fix.md. Nothing has run in the
game [T]; since review 4 no alert of this table is expected in a match.

| alert                       | where                                      | means                                    |
|-----------------------------|--------------------------------------------|------------------------------------------|
| robz_cf_near_burst_held     | REMOVED 2026-12-11 (review 4, low)         | it fired on every designed hold (633 sim |
|                             | (cannon.inc define robz_cf_held keeps the  | rows, all expected), so it hid nothing   |
|                             | tag cf_held for 1.5 s as the trace)        | and buried real alerts. The hold itself  |
|                             |                                            | is unchanged (gun red at most)           |
| robz_cf_held_dh_late        | cannon.inc define robz_cf_held (one 0.1 s  | a gun death was held as a small HE near  |
|                             | timer per window with a hold; review 5 L1) | burst, but the direct-hit mark cf_dh was |
|                             |                                            | set within 0.1 s after: a direct hit may |
|                             |                                            | have been held (event order). Should not |
|                             |                                            | fire                                     |
| robz_cf_held_no_gun         | cannon.inc define robz_cf_held (last else, | the held near burst found no part gun    |
|                             | free)                                      | to step red. Rare since 2026-12-11: MG   |
|                             |                                            | stands now have part gun (review F2,     |
|                             |                                            | review 2 H2 for cannon_mgun_1.ext)       |
| robz_cf_blast_unknown       | cannon.inc define robz_cf_sn_mark (last    | a blast over 0.02 (since 2026-12-22, was |
|                             |                                            | 0.0002) on a gun carried no              |
|                             | else, free)                                | known round tag; gated as small. Since   |
|                             |                                            | review 2: waits 0.1 s, quiet after a     |
|                             |                                            | pierce (the burst of an AP shell)        |
| robz_cf_no_class            | cannon.inc define robz_cf_gun_hit (free)   | a shell pierced a gun with no rgs_ class |
|                             |                                            | tag; tier 3 / break 0.3 used             |
| robz_cf_gun_no_part         | REMOVED 2026-12-11 (review W2)             | it could not fire: component gun is true |
|                             |                                            | only when the part exists, and work /    |
|                             |                                            | broken / destroyed cover every state     |
| robz_cf_gun_kill_failed     | cannon.inc define robz_cf_gun_kill (one    | the gun was set black but does not read  |
|                             | part test per kill)                        | black after it                           |
| robz_cf_out_failed          | cannon.inc define robz_cf_out (one 1 s     | a black gun sent to its quiet wreck is   |
|                             | timer per kill)                            | neither destroyed nor exploded 1 s later |
|                             |                                            | (an H near-miss hold also shows here).   |
|                             |                                            | Since review 3: a held quiet wreck (tag  |
|                             |                                            | nx_out, not destroyed) counts as failed; |
|                             |                                            | before, its able exploded passed         |
| robz_cf_black_live          | cannon.inc define robz_cf_black_watch      | the gun part is black but the unit is    |
|                             | (one 3 s timer per pierce / blast, at most | not destroyed 3 s after the hit (after   |
|                             | one running; tag cf_bl_w)                  | the out window). Review 3, F2. Should    |
|                             |                                            | not fire: every black gun is sent to     |
|                             |                                            | robz_cf_out by robz_cf_black. Quiet      |
|                             |                                            | while a launcher cook-off runs (review 4 |
|                             |                                            | G4: tag rl_ckw, 8 s from the cook-off    |
|                             |                                            | start; was rl_cooked, never removed) and |
|                             |                                            | when the unit was already sent (cf_out:  |
|                             |                                            | robz_cf_out_failed owns that case)       |

robz_cf_black callers since review 4 (no new alert; a failed end shows as robz_cf_out_failed): robz_cf_nm_gun
(cannon.inc, the gun roll of a 150 / 203 class near miss, called from robz_nm_roll_gun of robz_nearmiss_cap.inc;
black only on a later near miss) and robz_crash_hit (robz_crash.inc, a struck gun part set black by a crush; tanks
and cars have no handler, a silent no-op there).

Cost: all rare paths (a kill, a hold or a last else), except robz_cf_black_watch (review 3): one 0.1 s and at most
one 3 s timer per pierce or blast on a gun. Flag names added in review 3: cf_out (all branches), cf_bl_w, event
robz_cf_black (gun units only). Review 4: rl_ckw (8 s, robz_rocket_launchers.inc robz_rl_cook_try).

## Degraded pop-up text off (main mod, set/interaction_entity, 2026-12-11)

Owner 2026-12-11: "remove only the text pop up for degraded". 153 `damage_report` lines with "N% Degraded From
Total Damage" commented out in tank/safeties/combat_capable_check.inc (9), fortify/combat_capable_check_fortify.inc
(9) and the retired tank/safeties/combat_capable_check_blast.inc (135). No logic added, no new alert. The alert
robz_damage_check_no_total and its report line are unchanged; the now empty else branches still keep a vehicle
with tag 1_dam to 9_dam out of it.
Owner answer "Remove both" (same day): "No Sustained Damage" (0_dam; tank 1, fortification 1, retired blast file
1) and the fortification "Near Ineffective From Total Damage" (10_dam, 1) commented out too. No logic added, no
new alert; the 0_dam and 10_dam branches stay, now empty.

## Launcher hits add up, launcherbreak (main mod, robz_rocket_launchers.inc, 2026-12-17)

Owner 2026-12-17 (N-838): "Rocket launchers rails should be more resistant to bullets and shrapnel in terms of
total damage needed to shift. It should also say launcher damaged. It also needs to give the right damaged
components. Things that do not have rials or tubes like the stuka should never suffer this since each ammo is
cased." Hits on a tube add to a tally (24 points) in place of breaking at once; BALANCE.md 0zzzzzzzzX. Nothing has
run in the game [T]; none should print.

| alert                   | where                                       | means                                   |
|-------------------------|---------------------------------------------|-----------------------------------------|
| robz_rl_round_unknown   | robz_rl_round, last else (direct hit on a   | a round with none of the tally's words  |
|                         | tube, {on bullet_hit})                      | (not bullet, shell, ptr, 20mm, flame,   |
|                         |                                             | grenade, throwable); counted 2 points   |
| robz_rl_mend_failed     | robz_rl_mend ({on break} of the launcher    | the engine broke the launcher part, it  |
|                         | part not made by this file)                 | was repaired at once but still reads    |
|                         |                                             | broken: shows broken, can still fire    |
| robz_rl_no_component    | robz_rl_up (new) and robz_rl_break_gun /    | a hit was counted on a def with no      |
|                         | _guns (existing)                            | launcher part (gun; Calliope guns)      |

robz_rl_no_component could not print before: the break tested {if work "gun"}, which holds when no part has the
tag [V eIA_If.cpp:836-860]; it now tests {if work "gun" 1}. Cost: one class ladder and a short stuff chain per
direct hit on a tube, one or two min_energy tests per blast layer, up to 24 tag tests per point added (at most 12
points per hit); {on break} costs one tag test. Runtime tags: rl_d1..rl_d23, rl_brk, rl_own, rl_mend, rl_shot (3 s
after each shot, one delay restarted per shot), rl_go; rl_hi used again.

Review fix (same day): no new alert. robz_rl_mend_failed now follows only a mend of the engine's own armour break
(tag rl_eng, set in {on break_armor}, taken off in {on break} and by a 0.1 s delay), not other rules' breaks.
robz_rl_round_unknown no longer prints for the ptr_fg rounds ("fg ptr20"): row ptr20, 8 points. Cost: {on
break_armor} two tag tests and a part test per armour break on a launcher def; {on break} one tag test as before.

## The owner's issue list, fix plan (main mod and deploy scripts, 2026-12-22)

Notes: notes/robz-fix-plan-2026-12-22.md; tests: open items N-916 to N-918 and N-849 to N-852. Nothing has run in the game [T].

| alert                    | where                                       | means                                    | cost            |
|--------------------------|---------------------------------------------|------------------------------------------|-----------------|
| robz_mount_only_fired    | human.inc, {on fire "hand_right"}           | a man fired a .50 class gun from his     | 1 test per shot |
|                          |                                             | hands: jam_recheck did not switch the    |                 |
|                          |                                             | hand off; check link_weapon. Should not  |                 |
|                          |                                             | print                                    |                 |
| robz_rl_salvo_short      | robz_rocket_launchers.inc                   | a rocket salvo stopped before its last   | shot count tags |
|                          | robz_rl_salvo_check, 3 s after the last     | rocket. Normal with a part load, a       | and the 3 s     |
|                          | shot                                        | broken launcher or a lost crew. Else     | timer that was  |
|                          |                                             | the salvo froze in the engine: the       | there before    |
|                          |                                             | launcher takes no more orders (N-862)    |                 |
| robz_rl_salvo_unknown    | robz_rocket_launchers.inc                   | a launcher fired, but no salvo size is   | last else, free |
|                          | robz_rl_salvo_start, last else              | known for its tags: add it to the list   |                 |
|                          |                                             | there. Should not print                  |                 |
| robz_goliath_charge_dud  | tank.inc, sdkfz303 explosion                | the Goliath charge still exists 2 s      | 1 timer per     |
|                          |                                             | after its spawn: it did not go off, did  | Goliath         |
|                          |                                             | no damage and is deleted. Should not     |                 |
|                          |                                             | print                                    |                 |
| AS64TWIN                 | build/deploy/lib.js, before the pack (a     | a root file was changed without its      | one check per   |
|                          | deploy alert, not in the game; exit 1,      | as64/ copy, or an AS64+ key is in a root | deploy run      |
|                          | target untouched)                           | file. Run from E:/RobZ Realism:          |                 |
|                          |                                             | node build/as64twin/as64twin.js --sync   |                 |
|                          |                                             | --write; move a key left in a root file  |                 |
|                          |                                             | to the as64 copy by hand                 |                 |

Changed the same day: robz_cf_blast_unknown counts only a blast over 0.02 without a known round tag, so the weak muzzle
blast of the heaviest guns (layers of 0.01) does not print it. Known rounds keep 0.0002.

## HE wear by plate thickness, midhe (main mod, tank/safeties/safety_pool.inc, 2026-12-22)

Notes: notes/robz-fix-plan-2026-12-22/9-mid-calibre-he-wear.md; test: open item N-864. Nothing has run in the game [T].
None of these should print with the mod's own vehicles: all 393 carry the tags. A sub-mod with its own .def copies can print the
first two.

| alert                        | where                              | means                                          | cost              |
|------------------------------|------------------------------------|------------------------------------------------|-------------------|
| robz_pool_turret_tag_missing | safety_pool.inc robz_wp_plate_pick | a turret was hit and the unit has no turret    | tag tests when no |
|                              |                                    | plate tags (sgtf_ sgts_ sgtr_): the hull       | turret plate is   |
|                              |                                    | plate is used. Once per unit (sg_okt).         | found; else none  |
|                              |                                    | Run tools/safetygen on the unit                |                   |
| robz_pool_side_tag_missing   | safety_pool.inc robz_wp_plate_pick | a unit has a rear tag of its own but no side   | tag tests when no |
|                              |                                    | tag (sgs_): the rear plate is used. Once per   | hull plate is     |
|                              |                                    | unit (sg_oks). Run tools/safetygen on it       | found; else none  |
| robz_wp_level_missing        | safety_pool.inc robz_wp_feed       | a direct hit of a 75 to 128 mm gun shell found | 1 tag test per    |
| robz_wp_burst_no_side | safety_pool.inc {on blast} | a burst reached a component but has no front or back position: no wear on that component. Should never run | 3 tests per component and burst above energy 3.6 |
| robz_wp_roller_no_rung | tank.inc mine_exploder robz_roller_wear | a blast on the mine rollers found no plate tag: no wear. A new roller volume name | 3 tests per blast on a roller |
|                              |                                    | no wear tag: no wear for that hit. No plate    | such hit          |
|                              |                                    | tag, or an old safety_rungs.inc                |                   |
| robz_turr_stick_no_drive     | safety_modules.inc                 | a turret was to stick (30 s) on a unit with no | none on the       |
|                              | robz_mod_turret_stick              | turret drive part: nothing is done             | normal path       |
| robz_nm_two_sides            | robz_nearmiss.inc robz_nm_face     | a near miss marked both sides of the vehicle   | 2 tag tests per   |
|                              |                                    | as the burst side: taken as side unknown.      | near miss         |
|                              |                                    | Never seen in the simulation                   |                   |
| robz_nm_class_unknown        | robz_nearmiss_cap.inc              | a near miss on a tank without a class flag     | up to 5 tests per |
|                              | robz_nm_apply                      | (light, medium, heavy): medium rolls used      | near miss         |

## Spall effects (2026-12-22, tank/safeties/safety_spall.inc)

- robz_spall_no_seat_row: the shell has no known shell size tag. The medium shell row is used.
- robz_spall_no_tank_class: the unit has no light, medium or heavy tank flag. The medium tank seats are used.
- robz_spall_plate_missing: the unit has no plate tag for the place hit. Plate step 1 is used. Once per unit.
- robz_spall_no_shock_time: a class row has a shock time without a line in safety_spall.inc. 8 s is used.
- Moved here with the same meaning: robz_spall_after_pierce, robz_spall_no_class, robz_spall_wrong_volume, robz_hew_lodged_no_half.
  robz_spall_pend_stuck stays in the watch in tank.inc.

## Bots (2026-12-22, bot.lua)

New lines in game.log, all start with [AISPAWN]
- CARD_NOT_SOLD: no card of this unit in the chosen year; normal in early years.
- ALERT ARMY_NOT_SOLD: 20 units tried, none sold, nothing bought; the army has no cards in this preset.
- ALERT CARD_OUT_OF_STEP: cards that were bought before did not arrive; tried again after a minute.
- ALERT CARD_LATE: a squad arrived after the bot had given it up; it is taken in as usual.
- ALERT SEAT_UNKNOWN: game.log could not be read in time; the assault gun is drawn one in two, lanes follow the player number.
- SEAT_MARK, SEAT: information about the place of the bot in its team.
- ALERT MAP_UNSURE dropped=<map>: the bot did not find its own mark in game.log within 340 s, so the map name is not proven. It
  plays without flag data. Usual cause: a second copy of the game with its own log folder.
- MAP_FIXED from=<map> to=<map>: information; the map name of the start was wrong or missing and was corrected.
- Trenches, smoke and burning men: no new alerts.
- robz_dam_step_missing (tank/safeties/damage_counter.inc, robz_dam_add): the damage counter was called without a step tag and
  counts nothing. Usual cause: a new caller does not use the define robz_dam_step.
- robz_turr_stick_no_drive (safety_modules.inc) now means: a turret was to stick (30 s or 90 s) on a unit with neither a turret
  drive part nor a turret part.
- Moved, same meaning: robz_damage_counter_no_row to the defines robz_dam_row_1 to _10; robz_blast_counter_retired_call to the
  define delay_tag of tank.inc; robz_moto_blast_ko_failed to the define robz_moto_blast_wreck of moto.inc.

## Mines, load and high floors (2026-12-22, set/interaction_entity/robz_mine.inc)

- robz_mine_load: the load roll of a mine set off the rockets or the flame fuel. Report line, not a fault.
- robz_mine_beside: a mine within 0.8 m of the hull broke no plate and the vehicle is not in the list of high floors; nothing
  is done. Normal for a mine beside the vehicle. If the mine was under it, the vehicle needs a row in robz_mine_high_floor.
- robz_mine_no_hull_death: a belly mine knocked out a vehicle that has no hull death of its own; it becomes a quiet wreck.
  Expected on np_sdkfz8 only.

## Near bursts, fragments, floor rule (2026-12-22)

Files: robz_nearmiss.inc, robz_nearmiss_cap.inc, robz_frag.inc, tank/safeties/safety_pool.inc. Nothing has run in the game [T].

- robz_floor_hull_left (new, safety_pool.inc robz_pool_floor_hold): the floor rule held the hull, but when the hold ended the hull
  was broken all the same and no real hit came in that time. The next burst can set off the ammunition. Should never come.
- robz_nm_wreck_blocked (robz_nearmiss.inc): a near miss would have knocked the vehicle out and was held; the text names what was
  held. The vehicle lives with its damage. Normal line, not a fault. Since 2026-12-22 for shells from 75 mm up, on trucks and
  cars from 37 mm; before only 150 and 203 mm.
- robz_nm_band_gap (robz_nearmiss.inc robz_nm_band): a burst with a layer over 1.5 found no distance band; nothing applied.
  Should never come.
- robz_nm_pool_stuck (robz_nearmiss.inc robz_nm_step_back): the body pool is still full after the step back.
- robz_nm_family_unknown (robz_nearmiss.inc robz_nm_end): a near miss reached a vehicle without a car, tank or cannon handler;
  nothing applied. The vehicle needs one of the three blocks of robz_nearmiss_cap.inc.
- robz_frag_class_unknown (robz_frag.inc robz_frag_class): the gun carries two class tags (the larger is taken), or a gc_he105 gun
  gave over 12 energy. Check the tag of the gun.
- robz_he_class_by_energy (robz_frag.inc robz_frag_class): a burst without a class tag gave over 17.5 energy (taken as gc_he203) or
  over 10.6 (taken as gc_he150). Usual cause: a gun of a sub-mod, a bomb or a scripted blast without the tag.
- robz_frag_part_unknown (robz_frag.inc robz_frag_part, robz_frag_break): a track volume whose part is neither trackleft nor
  trackright, or the marked part does not exist on the vehicle. No break.
- robz_frag_double_roll (robz_frag.inc robz_frag_roll_body): a second fragment roll for one burst; the unit is in two blocks that
  both call robz_frag_part. No outcome.

## Part wear, older alerts (2026-12-10, tank/safeties/safety_pool.inc)

- robz_wp_part_unknown (robz_wp_rung_part, robz_wp_feed): a wear event has no known part tag. No wear.
- robz_wp_plate_unknown (robz_wp_rung_track, robz_wp_rung_gun): the unit has no class tag; the medium step is used. Once per unit.
- robz_wp_full_no_part (robz_wp_full_*): the pool of a part came full, but the unit does not have that part. Check the part tag of
  the volume.
- robz_wp_old_tags (robz_wp_migrate): old pool tags pf_ pr_ ps_ on a live unit, moved to the body pool.
- robz_elev_jam_no_gun (robz_wp_elev_jam): the gun elevation was to jam on a unit without a gun part. No jam.

## Mines, older alerts (set/interaction_entity/robz_mine.inc)

- robz_mine_class_unknown (robz_mine_class, robz_mine_crew_class): the mine has no class tag (taken as mine_heavy), or the vehicle
  has no class flag or tag (crew class medium).
- robz_mine_volume_unknown (robz_mine_break): the first armour a mine broke is no track, wheel, engine or body, or a body plate
  without front or back. The hull is held.
- robz_mine_part_not_black (robz_mine_track, _rear, _car, _wheel_check): the part a mine destroyed is not destroyed afterwards.
- robz_mine_ko (robz_mine_belly, robz_mine_car, robz_mine_wheel_ko): a mine knocked the vehicle out. Report line, not a fault.
- robz_mine_ko_family (robz_mine_wreck): a mine under a wheel called the knock-out, but the vehicle still lives. Its class has no
  knock-out of its own.

## Broken hull, the crew gets out, hullbail (main mod, tank/general_scripts_defines.inc, 2026-12-22)

Owner 2026-12-22 (N-840): "Do both, but we need better handling for no valid door". BALANCE.md 0zzzzzzzzY. Nothing has run in the game [T].

| alert                    | where                                      | means                                   |
|--------------------------|--------------------------------------------|-----------------------------------------|
| robz_hull_bail_crew_left | tank/general_scripts_defines.inc,          | somebody is aboard 22 s after the hull  |
|                          | {on "robz_hull_bail"}, 22 s after the      | broke, most likely behind blocked       |
|                          | hull broke                                 | doors (or he just got in). The guns     |
|                          |                                            | stay off and they keep trying           |

Cost: one timer per broken hull, one tag test and one operatable test. The 0.5 s timer that sends the crew out runs
only while somebody is aboard a broken hull.

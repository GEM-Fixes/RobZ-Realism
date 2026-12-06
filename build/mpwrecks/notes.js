#!/usr/bin/env node
// =====================================================================================================================
// notes.js : notes for job mpwrecks (2026-12-05): CHANGES.md, BALANCE.md 0zzzzzzy, notes/robz-open-items.md
// Rerun safe: each insert is skipped when its marker is already in the file. Anchors must match exactly once.
// Usage: node notes.js <HH:MM>
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '../..');
const HM = process.argv[2];
if (!/^\d\d:\d\d$/.test(HM)) { console.error('usage: node notes.js <HH:MM>'); process.exit(2); }
const die = (m) => { console.error('notes: FAIL ' + m); process.exit(1); };
const OWNER = '"Make all planes and tanks on multiplayer maps destroyed"';

function insert(rel, marker, anchorRe, text, after) {
  const file = path.join(ROOT, rel);
  const t = fs.readFileSync(file, 'latin1');
  if (t.includes(marker)) { console.log('ok      ' + rel + ' (' + marker + ' already there)'); return; }
  // anchors marked first() take the first match (first "## " heading); others must match exactly once
  const all = [...t.matchAll(new RegExp(anchorRe.source, anchorRe.flags + 'g'))];
  const m = anchorRe.first ? all.slice(0, 1) : all;
  if (m.length !== 1) die(rel + ': anchor ' + anchorRe + ' found ' + all.length + ' times');
  for (const l of text.split('\n')) if (l.length > 120 || /[^\x20-\x7e]/.test(l)) die(rel + ': bad line: ' + l);
  const at = after ? m[0].index + m[0][0].length : m[0].index;
  fs.writeFileSync(file, t.slice(0, at) + text + t.slice(at), 'latin1');
  console.log('written ' + rel);
}

// ---- CHANGES.md ------------------------------------------------------------------------------------------------------
const first = (re) => Object.assign(re, { first: true });
insert('CHANGES.md', '## Multiplayer maps: every placed tank and plane is a wreck', first(/^## /m),
`## Multiplayer maps: every placed tank and plane is a wreck (2026-12-05, not run)

Script build/mpwrecks/mpwrecks.js (job mpwrecks, rerun safe, report only without --write). No pack, nothing run.
- Owner 2026-12-05: ${OWNER}.
- 108 placed units in the map files of 17 multiplayer maps (no mode .mi file the game loads places one): 85 tanks
  (tank_light / tank_medium / tank_heavy folders, tank destroyers and assault guns included) and 23 planes.
  51 were live units (abandoned, Player 0), 57 were the editor-saved destroyed form (live def with a _xx skin).
- Each is now the wreck entity <name>_xx, as base maps place burnt-out tanks (3v3_river_bank, 2v2_ramelle): same
  uid, Position, rotation and tilt (xform), Constrain, TexMod, UseDecal; one dated comment line per block. Player,
  MID, Able, crew seats, components, fuel, ammunition, armour wounds dropped: a wreck is a plain game_entity with no
  crew, repair, capture, score or RobZ script (no cook-off, fire or explosion at start). Collision from the model.
- Not changed: cars, trucks, armoured cars, half-tracks, guns; existing _x / _xx wrecks; units in .mi files the game
  skips (0.mi 01.mi mission.mi test.mi: no game card). No unit was named by a mode script (MID or Link); the .mi
  {Tags ... <uid>} lines still find the wreck by its uid.
- milint before / after the same (23 findings, none new); dupcheck OK; brace balance and CRLF kept.
- All [T]. Open items N-300 (settles N-249 point 2). BALANCE 0zzzzzzy. Records
  E:/arsenal-tmp/wave23/mpwrecks.records.md.

`, false);

// ---- BALANCE.md ------------------------------------------------------------------------------------------------------
insert('BALANCE.md', '0zzzzzzy. Multiplayer maps', /^## Topics \(newest first\)\n/m,
`0zzzzzzy. Multiplayer maps: every placed tank and plane is a wreck (2026-12-05)
`, true);
insert('BALANCE.md', '## 0zzzzzzy.', first(/^## 0zzzz/m),
`## 0zzzzzzy. Multiplayer maps: every placed tank and plane is a wreck

Job mpwrecks. Script build/mpwrecks/mpwrecks.js. Records: E:\\arsenal-tmp\\wave23\\mpwrecks.records.md. Undo: git.

| object                        | value              | was                            | now                           |
| ----------------------------- | ------------------ | ------------------------------ | ----------------------------- |
| 51 placed tanks and planes    | entity             | live def, Player 0, abandoned, | <name>_xx wreck (plain        |
| (17 maps, map files)          |                    | crewable after repair [I]      | game_entity)                  |
| 57 editor-saved wrecks        | entity             | live def with a _xx skin, all  | <name>_xx wreck, same model   |
|                               |                    | parts destroyed                |                               |
| all 108                       | crew, repair,      | live actor: seats, MID, Able,  | none: no seats, no actor, no  |
|                               | capture, score     | RobZ vehicle scripts run       | script                        |
| all 108                       | place              | position, xform, Constrain     | the same lines, byte for byte |

Owner 2026-12-05: ${OWNER}. Counts: 85 tanks, 23 planes.
Play on these maps: the wrecks are cover and obstacles only; nobody can take a vehicle from them.
Game checks [T]: load 3v3_burnt, 5v5_stalingrad_tractor_factory and 4v4_desert_airport (combat or
battle_zones); wrecks stand where the units stood, no fire, smoke or explosion at start, no crew or repair cursor,
tanks and infantry path around them, shells hit them; game.log has no "Unknown entity" or "SetSkeleton() failed"
line for a _xx name.

`, false);

// ---- notes/robz-open-items.md ----------------------------------------------------------------------------------------
const OI = 'notes/robz-open-items.md';
insert(OI, 'N-300 RESULT', /^ {18}Results: to be added here\. Not started: armorview gap L-22/m,
`            N-300 RESULT ${HM} 2026-12-05 multiplayer maps: every placed tank and plane is a wreck (job mpwrecks).
                  Owner: ${OWNER}. DONE [T]: build/mpwrecks/mpwrecks.js
                  (rerun safe, second run 0 left). Scope: the map file and the mode .mi files the game loads
                  (battle_zones battle_zones_8x8 captureflag combat cooperative frontline); class from the def folder
                  (tank_light / tank_medium / tank_heavy / airborne). 108 blocks in 17 map files: 85 tanks, 23
                  planes; 51 live (Player 0, abandoned) and 57 editor-saved destroyed (live def + SkeletonSrc _xx).
                  Method: the wreck entity <name>_xx with the same uid, Position, xform, Constrain, TexMod, UseDecal
                  (base maps 3v3_river_bank, 2v2_ramelle do the same); actor lines dropped (a game_entity has no MID
                  or Player: eActorSerialize.cpp:42-46). No unit named by MID or Link in a script; .mi Tags lines
                  keep their uid. Skipped .mi files the game does not load (0.mi, 01.mi, mission.mi, test.mi: no
                  game card): 2v2_sidi_el-barrani, 3v3_cirenaica, 3v3_malmedy, 4v4_stanlingrad_2, 5v5_narva,
                  8v8_mogilev place tanks there, untouched. milint same before / after, dupcheck OK.
                  N-249 point 2 settled: of the 10 in-place units on mod MP maps, p-51mustang and bf109g (planes)
                  are now wrecks on every map that loads them; dshk_stan, m5, flak38, flak37, sgrw42, bm37, ml3,
                  flak41 are guns and mortars, not tanks or planes: they stay live with the in-place defs.
                  OPEN: (1) the 57 editor-saved wrecks were made plain wreck entities too (they were live actors
                  that run RobZ scripts); my pick keep, else rerun from git with --keep-editor-wrecks. (2) parked
                  planes keep their tail-down tilt (xform y about 15 deg) on the _xx model: may float or sink [T].
                  (3) pre-existing: 4v4_gold_rush places pz6b_xx, which has no def (not in scope, untouched).
                  Game checks: load 3v3_burnt, 5v5_stalingrad_tractor_factory, 4v4_desert_airport, 6v6_Lublin;
                  wrecks in place, no fire or explosion at start, no crew or repair, units path around them, shells
                  stop on them; game.log has no Unknown entity / SetSkeleton failed for a _xx name.
                  Records: E:/arsenal-tmp/wave23/mpwrecks.records.md.
`, false);
insert(OI, '(job mpwrecks): OPEN (2) settled', /^ {18}read game\.log\. Not in any deploy\. Records: E:\/arsenal-tmp\/wave23\/spinplace\.records\.md\.\n/m,
`                  ${HM} 2026-12-05 (job mpwrecks): OPEN (2) settled, see N-300: p-51mustang and bf109g placed on
                  MP maps are wrecks now; the 8 guns and mortars stay live.
`, true);

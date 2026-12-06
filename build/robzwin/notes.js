#!/usr/bin/env node
// notes.js : notes for job robzwin (2026-12-05). Inserts by exact anchors (each once), skips what is already there.
// Owner 2026-12-05: "make robz files win, adjust as needed". Writes CHANGES.md, BALANCE.md, notes/robz-open-items.md.
'use strict';
const fs = require('fs');
const R = 'E:/RobZ Realism/';
const STAMP = process.argv[2] || '20:10';

function insert(file, anchorRe, text, where, mark, first) {
  const f = R + file, t = fs.readFileSync(f, 'latin1');
  if (t.includes(mark)) { console.log(file + ': already has ' + mark + ', skipped'); return; }
  const m = [...t.matchAll(new RegExp(anchorRe.source, anchorRe.flags + 'g'))];
  if (m.length < 1 || (!first && m.length !== 1)) { console.error(file + ': anchor found ' + m.length + ' times ' + anchorRe); process.exit(2); }
  const i = where === 'after' ? m[0].index + m[0][0].length : m[0].index;
  fs.writeFileSync(f, t.slice(0, i) + text + t.slice(i), 'latin1');
  console.log(file + ': inserted ' + text.split('\n').length + ' lines (' + mark + ')');
}
function check(text) {
  for (const l of text.split('\n')) {
    if (l.length > 120) { console.error('line > 120: ' + l); process.exit(3); }
    if (/[^\x00-\x7f]/.test(l)) { console.error('non ASCII: ' + l); process.exit(3); }
  }
}

// ---- CHANGES.md: before the first "## " heading -----------------------------------------------------------------------
const CH = [
  '## RobZ copies of duplicate entity defs win: Type 94 90 mm mortar loads; duplicate guard (2026-12-05, not run)',
  '',
  'Script build/robzwin/robzwin.js (job robzwin, rerun safe, --check); guard build/dupcheck/dupcheck.js + allow.txt.',
  'No pack, nothing run in game.',
  '- Owner 2026-12-05: "make robz files win, adjust as needed". The base e2 pak defs -vehicle/cannon/mortars/type94.def',
  '  and x/mortars_x/type94_x.def, type94_xx.def (vanilla 81 mm sGrW 42 stand-in) sorted before the RobZ copies in',
  '  -vehicle/mortars/type97mortar/ and won. 1.pat (and the loose .patch copy) now delete the three base files, the',
  '  way the mod already deletes captureflag.set. The RobZ Type 94 90 mm (brandt.mdl, 90mm_type97) now loads in the',
  '  five single-player maps that place it (04_usa-philippines, khalkhingol, singapore, iwojima, okinawa).',
  '- type94.def box ammo "ammo mortar fg" 120 -> "ammo mortar90 fg" 120: the old item is the base round the 90 mm',
  '  gun (filling mortar90) cannot load. Count kept.',
  '- Other duplicate names: the copy that loads is already the meant RobZ one (Sd.Kfz. 251 btr copies, T-34 wrecks,',
  '  bur, haversacks, flak 36 shells, browning wreck, beret_eng) or the clash is listed for the owner (bush_nor_06/07',
  '  earth bank, tree and vickers_mgun item defs, three Japanese headgear copies). Nothing deleted or renamed.',
  '- New guard build/dupcheck/dupcheck.js: every entity name with more than one def, which wins, whether they differ;',
  '  exit 1 when a mod def loses to a base def or two RobZ defs differ in text and the name is not in allow.txt.',
  '  Now: 79 names, 27 allowed, 0 FAIL -> OK.',
  '- All [T]. Open items N-290 (N-252, N-256 updated). BALANCE 0zzzzzzw. Records',
  '  E:/arsenal-tmp/wave23/robzwin.records.md.',
  '', ''].join('\n');
check(CH);
insert('CHANGES.md', /^## /m, CH, 'before', 'build/robzwin/robzwin.js', true);

// ---- BALANCE.md: index line + section ---------------------------------------------------------------------------------
const BI = '0zzzzzzw. Type 94 90 mm mortar (RobZ def) loads instead of the base 81 mm stand-in (2026-12-05)\n';
check(BI);
insert('BALANCE.md', /^## Topics \(newest first\)\n/m, BI, 'after', '0zzzzzzw. Type 94');
const BS = [
  '## 0zzzzzzw. Type 94 90 mm mortar (RobZ def) loads instead of the base 81 mm stand-in',
  '',
  'Job robzwin. Script build/robzwin/robzwin.js. Records: E:\\arsenal-tmp\\wave23\\robzwin.records.md. Undo: git.',
  '',
  '| unit / item            | value                      | was (base def loaded)      | now (RobZ def loads)     |',
  '| ---------------------- | -------------------------- | -------------------------- | ------------------------ |',
  '| type94 (SP maps only)  | model                      | sgrw42.mdl (German 81 mm)  | brandt.mdl (90 mm)       |',
  '| type94                 | gun / filling              | werfer42 / ammo mortar     | 90mm_type97 / mortar90   |',
  '| type94                 | mass                       | 150                        | 56                       |',
  '| type94                 | box ammo                   | base mortar.inc box        | ammo mortar90 fg 120     |',
  '| type94                 | armour, crash class, load  | 15 mm body and gun, none   | robz volumes, g1, never  |',
  '| type94_x, type94_xx    | wreck model                | sgrw42_x.mdl               | brandt_x / brandt_xx.mdl |',
  '',
  'Owner 2026-12-05: "make robz files win, adjust as needed". Not in any multiplayer buy set (the base',
  'vehicles_jap.set is not included by RobZ). Placed in SP maps 04_usa-philippines (3), 04_jap-okinawa (1) and as',
  'reinforcement image in khalkhingol, singapore, iwojima. Game checks [T]: the Type 94 shows the Brandt-type 90 mm',
  'model, fires 90 mm rounds, the crew reloads from its box; wreck model; game.log free of "Entity redefinition:',
  'type94".',
  '', ''].join('\n');
check(BS);
insert('BALANCE.md', /^## 0zzzz/m, BS, 'before', '## 0zzzzzzw.', true);

// ---- notes/robz-open-items.md ---------------------------------------------------------------------------------------
const I = ' '.repeat(18);
const U252 = [
  I + STAMP + ' 2026-12-05 (job robzwin), owner: "make robz files win, adjust as needed": DONE [T] by the',
  I + 'mod own delete way (no file moved): 1.pat {delete} for the 3 base defs. See N-290.',
  ''].join('\n');
check(U252);
insert('notes/robz-open-items.md', /^ {18}E:\/arsenal-tmp\/wave23\/issuecheck\.records\.md fix 7\.\n/m, U252, 'after',
       'mod own delete way (no file moved)');
const U256 = [
  I + STAMP + ' 2026-12-05 (job robzwin), owner: "make robz files win, adjust as needed": all 35 compared names',
  I + 'answered in N-290 (3 done, 28 already right, 4 listed for the owner); guard build/dupcheck.',
  ''].join('\n');
check(U256);
insert('notes/robz-open-items.md', /^ {18}and gunsight of the Sd\.Kfz\. 251\/10\.\n/m, U256, 'after',
       'all 35 compared names');
const N = [
  ' '.repeat(12) + 'N-290 RESULT ' + STAMP + ' 2026-12-05 duplicate entity defs, RobZ copies win (job robzwin). Owner:',
  I + '"make robz files win, adjust as needed". DONE [T]: build/robzwin/robzwin.js (rerun safe, --check). (1)',
  I + 'type94, type94_x, type94_xx: 1.pat + loose .patch {delete} lines for the 3 base e2 defs (same way as',
  I + 'captureflag.set; path checked in the e2 listing; 1.pat delete [V] KEY-23, mod.info Delete [T] on',
  I + '3.262). RobZ 90 mm Type 94 now the only def; box ammo "ammo mortar fg" -> "ammo mortar90 fg" 120 (the',
  I + 'old round never fits filling mortar90). BALANCE 0zzzzzzw. (2) 28 names already right: the loaded copy',
  I + 'holds all newer RobZ work (car/ Sd.Kfz. 251 1, 16, 1w, 1_xx; T-34 wrecks; others same in effect);',
  I + 'np_sdkfz251_10 merged by kitsound; beret_eng RobZ wins. (3) New guard build/dupcheck/dupcheck.js +',
  I + 'allow.txt: 79 names, 27 allowed, 0 FAIL -> OK. OPEN (owner, one per matter): (a) bush_nor_06/07: soft',
  I + 'bush (flora/new) loads, the earth-bank hedgerow with the 12-03 armour (new_entity) never; two objects;',
  I + 'my pick rename the new_entity defs to bush_nor_06_bank / 07_bank. (b) tree and vickers_mgun item defs:',
  I + 'unused, must never win; my pick leave (or rename to robz_*). (c) cap1_jap, helmet1_jap, helmet1_jap_w:',
  I + 'RobZ japan/ copies hold older 2012 exports, base 2016 models load; my pick keep base. (d) the loose',
  I + '.patch lacked 4 glubinka lines that 1.pat has (older drift, 1.pat is what loads); my pick leave. Game',
  I + 'checks: SP 04_usa-philippines and 04_jap-okinawa: Type 94 is the 90 mm model, fires, reloads from its',
  I + 'box, wreck model; game.log has no "Entity redefinition: type94". Records:',
  I + 'E:/arsenal-tmp/wave23/robzwin.records.md.',
  ''].join('\n');
check(N);
insert('notes/robz-open-items.md', /^ {18}Results: to be added here\. Not started: armorview gap L-22/m, N, 'before',
       'N-290 RESULT');

// =====================================================================================================
// kitsound.js - job kitsound, 2026-12-05
// -----------------------------------------------------------------------------------------------------
// 1. resource/set/interaction_entity/tank.inc: the three airborne spawner blocks play only the paradrop
//    loop. The five movement links (move, engine, engine_end, exhaust, idle) go to the new silent folder
//    vehicle/silent instead of the plain tank sounds set by job snowpath this morning.
//    Owner 2026-12-05: "We moved the airborne sound remember?".
//    New files: resource/sound/vehicle/silent/folder.set and silent.wav (0.5 s of silence).
// 2. resource/set/stuff/...: 12 stuff files name an entity that does not exist; point each at the
//    closest existing entity. Owner 2026-12-05: "Replace the kit items with no entity".
// 3. resource/entity/-vehicle/btr/np_sdkfz251_1/np_sdkfz251_10.def (the copy the engine keeps): add the
//    two macro lines only the losing car copy had. Owner 2026-12-05: "fix issues and build tools as needed".
//
// Byte safe: read and write latin1, keep each file's line ends, every anchor must match exactly once,
// brace counts must stay balanced as before, the line-end style must not change. Re-runnable: a change
// already in place is reported and left alone; new files are written only when missing.
// Usage:  node kitsound.js [--check]      (--check = report only, write nothing)
// =====================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');

const MOD = 'E:/RobZ Realism/robz realism mod 1.31.0';
const CHECK = process.argv.includes('--check');

function die(msg) { console.error('FAIL: ' + msg); process.exit(1); }
function count(s, sub) { let n = 0, i = 0; while ((i = s.indexOf(sub, i)) !== -1) { n++; i += sub.length; } return n; }
function stats(s) {
  return { crlf: count(s, '\r\n'), lf: count(s, '\n'), open: count(s, '{'), close: count(s, '}') };
}

// Apply a list of {anchor, repl, done} edits to one file. Anchors and replacements are written with "\n";
// each edit is tried with the file's own line end ("\r\n" first, then "\n") and must match exactly once.
// "done" is a unique piece of the replacement: found once and the anchor absent = already done.
function editFile(rel, edits) {
  const file = path.join(MOD, rel);
  if (!fs.existsSync(file)) die(rel + ': file missing');
  const src = fs.readFileSync(file, 'latin1');
  let out = src, changed = 0;
  for (const e of edits) {
    let applied = false;
    for (const eol of ['\r\n', '\n']) {
      const a = e.anchor.split('\n').join(eol);
      const r = e.repl.split('\n').join(eol);
      const n = count(out, a);
      if (n === 1) { out = out.replace(a, () => r); applied = true; changed++; break; }
      if (n > 1) die(rel + ': anchor matched ' + n + ' times: ' + JSON.stringify(e.anchor.slice(0, 80)));
    }
    if (!applied) {
      if (['\r\n', '\n'].some((eol) => count(out, e.done.split('\n').join(eol)) === 1)) {
        console.log(rel + ': already done: ' + e.label); continue;
      }
      die(rel + ': anchor not found and not done: ' + e.label);
    }
  }
  if (!changed) return;
  const a = stats(src), b = stats(out);
  if (a.open - a.close !== b.open - b.close) die(rel + ': brace balance changed');
  const crlfFile = a.crlf === a.lf, lfFile = a.crlf === 0;
  if (crlfFile && b.crlf !== b.lf) die(rel + ': CRLF file would get LF-only lines');
  if (lfFile && b.crlf !== 0) die(rel + ': LF file would get CRLF lines');
  if (!crlfFile && !lfFile && (b.crlf - a.crlf) !== 0 && (b.lf - a.lf) !== (b.crlf - a.crlf)) {
    die(rel + ': mixed line-end file, new lines do not follow the anchor line end');
  }
  console.log(rel + ': ' + changed + ' edit(s)' + (CHECK ? ' (check only, not written)' : ' written'));
  if (!CHECK) fs.writeFileSync(file, out, 'latin1');
}

function newFile(rel, data) {
  const file = path.join(MOD, rel);
  if (fs.existsSync(file)) { console.log(rel + ': exists, left alone'); return; }
  console.log(rel + ': new' + (CHECK ? ' (check only, not written)' : ' written'));
  if (CHECK) return;
  fs.mkdirSync(path.dirname(file), { recursive: true });
  fs.writeFileSync(file, data);
}

// ---------------------------------------------------------------- 1. airborne spawner sounds
const SNOW_NOTE = '\t\t; 2026-12-05 owner: "Clear up log errors". Was "vehicle/tracks/1" and "vehicle/engine/1" ' +
  '(no such sound, 24 log lines); now the plain tank defaults of tank/general_scripts_defines.inc.';
const OLD_LINKS = [
  '\t\t{link_sound "move"\t\t\t\t"vehicle/tracks/trackclank"}',
  '\t\t{link_sound "engine"\t\t\t"vehicle/engine/tank"\t\t}',
  '\t\t{link_sound "engine_end"\t\t"vehicle/engine/tank_end"\t}',
  '\t\t{link_sound "exhaust"\t\t\t"vehicle/engine/tank_up"\t}',
  '\t\t{link_sound "idle"\t\t\t"vehicle/engine/tank"\t}',
];
const KIT_NOTE = '\t\t; 2026-12-05 owner: "We moved the airborne sound remember?". The paradrop loop (flying_sound) ' +
  'is the only sound of this drop: these five links go to the silent folder vehicle/silent (0.5 s of silence, ' +
  'volume 0, no movement signal). Was the plain tank sounds of the line above (trackclank, tank, tank_end, ' +
  'tank_up, tank), set this morning. Not removed: the tank block links move and idle again at spawn ' +
  '(general_scripts_defines.inc), play_sound takes the first link of a name, so these keep the tank sounds out.';
const NEW_LINKS = [
  '\t\t{link_sound "move"\t\t\t\t"vehicle/silent"}',
  '\t\t{link_sound "engine"\t\t\t"vehicle/silent"}',
  '\t\t{link_sound "engine_end"\t\t"vehicle/silent"}',
  '\t\t{link_sound "exhaust"\t\t\t"vehicle/silent"}',
  '\t\t{link_sound "idle"\t\t\t"vehicle/silent"}',
];
const SPAWNERS = ['airborne_spawner', 'airborne_spawner_m1_57mm', 'airborne_spawner_m8_howitzer'];
const tankEdits = SPAWNERS.map((name) => {
  const head = '{"' + name + '"\n\t{on "add_movement_sound" overload\n';
  return {
    label: name,
    anchor: head + SNOW_NOTE + '\n' + OLD_LINKS.join('\n') + '\n',
    repl: head + SNOW_NOTE + '\n' + KIT_NOTE + '\n' + NEW_LINKS.join('\n') + '\n',
    done: head + SNOW_NOTE + '\n' + KIT_NOTE + '\n' + NEW_LINKS.join('\n') + '\n',
  };
});

const SILENT_SET = [
  '; =====================================================================================================',
  '; sound/vehicle/silent - RobZ Realism: a deliberate silent sound',
  '; -----------------------------------------------------------------------------------------------------',
  '; 2026-12-05 owner: "We moved the airborne sound remember?". Was: none (new folder, job kitsound).',
  '; Used by the airborne spawner blocks in set/interaction_entity/tank.inc for the link names move,',
  '; engine, engine_end, exhaust and idle, so the paradrop loop is the only sound of a drop. A link to a',
  '; missing folder would log "unknown sound file" on every play; no link at all would let the tank',
  '; block links (tank engine, track clank) play. silent.wav is 0.5 s of zero samples (PCM 16 bit mono',
  '; 22050 Hz, as the other mod sounds).',
  ';',
  '; tag      effects = same volume group as the other vehicle sounds',
  '; volume   0.0     = silent even if the file were replaced',
  '; no signal line   = it alerts nobody (the engine and track folders send a movement signal)',
  '; =====================================================================================================',
  '{sound',
  '\t{tag effects}',
  '\t{loudness "default"}',
  '\t{volume 0.0}',
  '}',
  '',
].join('\r\n');

function silentWav() {
  const rate = 22050, secs = 0.5, n = Math.round(rate * secs), data = n * 2;
  const b = Buffer.alloc(44 + data);
  b.write('RIFF', 0, 'ascii'); b.writeUInt32LE(36 + data, 4); b.write('WAVE', 8, 'ascii');
  b.write('fmt ', 12, 'ascii'); b.writeUInt32LE(16, 16); b.writeUInt16LE(1, 20); b.writeUInt16LE(1, 22);
  b.writeUInt32LE(rate, 24); b.writeUInt32LE(rate * 2, 28); b.writeUInt16LE(2, 32); b.writeUInt16LE(16, 34);
  b.write('data', 36, 'ascii'); b.writeUInt32LE(data, 40);
  return b;
}

// ---------------------------------------------------------------- 2. kit items with no entity
const KIT = '"Replace the kit items with no entity"';
const STUFF = [
  // [file, old entity, new entity, why]
  ['resource/set/stuff/body/bandoliers', 'armor_folgore_mg', 'bandoliers',
    'the model file name, not an entity; entity bandoliers (entity/inventory/-equipment/body/bandoliers) ' +
    'shows that very model armor_folgore_mg.mdl'],
  ['resource/set/stuff/reactive/mortar81/mortar81.d832.ammo', 'ammo_mortar81_d832', 'ammo_mortar81_sm',
    'no such model; ammo_mortar81_sm is the 81/82 mm smoke round the other smoke and WP rounds of this ' +
    'folder use (mortar82.rus.wp too)'],
];
for (const n of [1, 3, 4, 5, 6, 7, 8, 9, 10, 11]) {
  STUFF.push(['resource/set/stuff/head/jap_army_helmet' + n + '_hatimaki', 'jap_army_helmet' + n + '_hatimaki',
    'jap_army_helmet' + n, 'no helmet with headband model exists; the plain helmet of the same number keeps ' +
    'the helmet look the protection belongs to']);
}
const stuffEdits = STUFF.map(([rel, oldE, newE, why]) => [rel, [{
  label: oldE + ' -> ' + newE,
  anchor: '\t{entity "' + oldE + '"}\n',
  repl: '\t{entity "' + newE + '"}\t; 2026-12-05 owner: ' + KIT + '. Was "' + oldE + '" (no such entity): ' +
    why + '.\n',
  done: '\t{entity "' + newE + '"}\t; 2026-12-05 owner: ' + KIT,
}]]);

// ---------------------------------------------------------------- 3. Sd.Kfz. 251/10 macro merge
const DEF251 = 'resource/entity/-vehicle/btr/np_sdkfz251_1/np_sdkfz251_10.def';
const NOTE251 = '; 2026-12-05 owner: "fix issues and build tools as needed". Was missing here: the engine keeps ' +
  'this copy (btr before car), the line was only in the car copy (macro remap 2026-11-18)';
const def251Edits = [{
  label: '251/10 turret speed and 1x11 sight',
  anchor: '\t{mass 8500}\n\t{tag "sgf_10 sgr_8"}',
  repl: '\t{mass 8500}\n' +
    '\t("turret_speed_medium35")\t' + NOTE251 + ': turret speed 0.0035 (properties/vehicle.ext).\n' +
    '\t("ger_1x11_sight_visor1")\t' + NOTE251 + ': main visor vision tank_main_ger_1x11 on bone visor1 ' +
    '(properties/vehicle.ext).\n' +
    '\t{tag "sgf_10 sgr_8"}',
  done: '\t("ger_1x11_sight_visor1")\t' + NOTE251,
}];

// ---------------------------------------------------------------- run
editFile('resource/set/interaction_entity/tank.inc', tankEdits);
newFile('resource/sound/vehicle/silent/folder.set', Buffer.from(SILENT_SET, 'latin1'));
newFile('resource/sound/vehicle/silent/silent.wav', silentWav());
for (const [rel, edits] of stuffEdits) editFile(rel, edits);
editFile(DEF251, def251Edits);
console.log('done');

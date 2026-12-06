// =====================================================================================================
// snowpath.js - job snowpath, 2026-12-05
// -----------------------------------------------------------------------------------------------------
// 1. resource/set/pather.set: comment out the 13 active "snow" Terrain lines, as the base game file has
//    them. Owner 2026-12-05: "Remove the snow path".
// 2. resource/set/interaction_entity/tank.inc: the three airborne_spawner blocks name the sound files
//    vehicle/tracks/1 and vehicle/engine/1 (none exist); point them at the plain tank defaults of
//    tank/general_scripts_defines.inc. Owner 2026-12-05: "Clear up log errors".
//
// Byte safe: read and write latin1, keep line ends, every anchor must match exactly once, brace counts
// and line-end counts must stay the same. Re-runnable: a file already done is reported and left alone.
// Usage:  node snowpath.js [--check]      (--check = report only, write nothing)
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
function sameStats(a, b) { return a.crlf === b.crlf && a.lf === b.lf && a.open === b.open && a.close === b.close; }

// ---------------------------------------------------------------- 1. pather.set
const PATHER = path.join(MOD, 'resource/set/pather.set');
const PROFILES = ['human', 'animal', 'tank', 'tank.light', 'amphibia', 'armored', 'vehicle.large',
  'vehicle.small', 'moto', 'cannon.large', 'cannon.small', 'cannon.carried', 'cannon.micro'];
const SNOW_NOTE = '\t; 2026-12-05 owner: "Remove the snow path". Was active; no ground type snow exists, ' +
  'so the line set the undef cost. Commented as in base';

function doPather() {
  const src = fs.readFileSync(PATHER, 'latin1');
  if (count(src, SNOW_NOTE) === PROFILES.length && !/\n\t\t\t"snow"/.test(src)) {
    console.log('pather.set: already done (' + PROFILES.length + ' lines)'); return null;
  }
  let out = src;
  for (const p of PROFILES) {
    const head = '{Profile "' + p + '"';
    const re = new RegExp('\\{Profile "' + p.replace(/\./g, '\\.') + '"[\\r\\n]', 'g');
    const hits = out.match(re) || [];
    if (hits.length !== 1) die('pather.set: profile ' + p + ' found ' + hits.length + ' times');
    const start = out.search(re);
    let end = out.indexOf('{Profile "', start + head.length);
    if (end === -1) end = out.length;
    const block = out.slice(start, end);
    const m = block.match(/\n(\t\t\t)"snow"(\t+)(0\.\d+)(\r?\n)/g) || [];
    if (m.length !== 1) die('pather.set: profile ' + p + ' has ' + m.length + ' active snow lines');
    const line = m[0];
    const fixed = line.replace(/\n(\t\t\t)"snow"(\t+)(0\.\d+)(\r?\n)/, (s, ind, tabs, v, eol) =>
      '\n' + ind + ';"snow"' + tabs + v + SNOW_NOTE + ' (' + v + ')' + eol);
    out = out.slice(0, start) + block.replace(line, fixed) + out.slice(end);
    console.log('pather.set: ' + p + ' snow ' + line.match(/0\.\d+/)[0] + ' commented');
  }
  const a = stats(src), b = stats(out);
  if (!sameStats(a, b)) die('pather.set: stats changed ' + JSON.stringify(a) + ' -> ' + JSON.stringify(b));
  if (/\n\t\t\t"snow"/.test(out)) die('pather.set: active snow line left');
  return out;
}

// ---------------------------------------------------------------- 2. tank.inc
const TANK = path.join(MOD, 'resource/set/interaction_entity/tank.inc');
const BLOCKS = ['airborne_spawner', 'airborne_spawner_m1_57mm', 'airborne_spawner_m8_howitzer'];
const OLD = [
  '\t\t{link_sound "move"\t\t\t\t"vehicle/tracks/1"}',
  '\t\t{link_sound "engine"\t\t\t"vehicle/engine/1"\t\t}',
  '\t\t{link_sound "engine_end"\t\t"vehicle/engine/1"\t}',
  '\t\t{link_sound "exhaust"\t\t\t"vehicle/engine/1"\t}',
  '\t\t{link_sound "idle"\t\t\t"vehicle/engine/1"\t}',
];
const NEW = [
  '\t\t; 2026-12-05 owner: "Clear up log errors". Was "vehicle/tracks/1" and "vehicle/engine/1" (no such sound,' +
    ' 24 log lines); now the plain tank defaults of tank/general_scripts_defines.inc.',
  '\t\t{link_sound "move"\t\t\t\t"vehicle/tracks/trackclank"}',
  '\t\t{link_sound "engine"\t\t\t"vehicle/engine/tank"\t\t}',
  '\t\t{link_sound "engine_end"\t\t"vehicle/engine/tank_end"\t}',
  '\t\t{link_sound "exhaust"\t\t\t"vehicle/engine/tank_up"\t}',
  '\t\t{link_sound "idle"\t\t\t"vehicle/engine/tank"\t}',
];

const OLDLINK = /link_sound[^\n]*"vehicle\/(engine|tracks)\/1"/;

function doTank() {
  const src = fs.readFileSync(TANK, 'latin1');
  if (!OLDLINK.test(src) &&
      count(src, NEW[0]) === BLOCKS.length) {
    console.log('tank.inc: already done (' + BLOCKS.length + ' blocks)'); return null;
  }
  let out = src;
  for (const name of BLOCKS) {
    for (const eol of ['\r\n']) {
      const anchor = '{"' + name + '"' + eol + '\t{on "add_movement_sound" overload' + eol + OLD.join(eol) + eol;
      const n = count(out, anchor);
      if (n !== 1) die('tank.inc: block ' + name + ' anchor found ' + n + ' times');
      const repl = '{"' + name + '"' + eol + '\t{on "add_movement_sound" overload' + eol + NEW.join(eol) + eol;
      out = out.replace(anchor, () => repl);
      console.log('tank.inc: ' + name + ' sound paths set');
    }
  }
  const a = stats(src), b = stats(out);
  // one comment line added per block: 3 more line ends, braces the same
  if (a.open !== b.open || a.close !== b.close || b.crlf - a.crlf !== BLOCKS.length || b.lf - a.lf !== BLOCKS.length)
    die('tank.inc: stats changed ' + JSON.stringify(a) + ' -> ' + JSON.stringify(b));
  if (OLDLINK.test(out)) die('tank.inc: old path left');
  return out;
}

// ---------------------------------------------------------------- run
const p = doPather();
const t = doTank();
if (CHECK) { console.log('--check: nothing written'); process.exit(0); }
if (p !== null) { fs.writeFileSync(PATHER, p, 'latin1'); console.log('written ' + PATHER); }
if (t !== null) { fs.writeFileSync(TANK, t, 'latin1'); console.log('written ' + TANK); }
console.log('OK');

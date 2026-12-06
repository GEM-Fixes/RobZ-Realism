#!/usr/bin/env node
// =====================================================================================================================
// logclean.js : data fixes for game log errors caused by RobZ files (job logclean, 2026-12-05)
// Owner 2026-12-05: "fix issues and build tools as needed" and "Clear up log errors"
// Owner on the smoke zones: "add some transparent material"
// Source of the fixes: E:/arsenal-tmp/wave23/logclean.records.md (log table, section Fixes).
//
// Usage:   node logclean.js            apply (writes the mod loose tree)
//          node logclean.js --check    report only, writes nothing
//
// Rules:   byte safe (latin1 in and out), each line keeps its own line end, every anchor must match exactly once.
//          An edit already applied is skipped and reported (never applied twice). Any anchor not found exactly once
//          stops the run before any file is written (exit 2). Brace balance (comments stripped and raw) and line end
//          counts are compared before and after each file; a difference stops the run (exit 3).
//          Copied files are written only when missing; an existing copy with other content stops the run (exit 2).
//          Nothing is deleted. The original crater_small_land files under resource/texture stay where they are.
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');

const MOD   = 'E:/RobZ Realism/robz realism mod 1.31.0/resource';
const DATE  = '2026-12-05';
const LOGS  = DATE + ' owner: "Clear up log errors"';
const SMOKE = DATE + ' owner: "add some transparent material"';
const CHECK = process.argv.includes('--check');

// ---- line helpers ---------------------------------------------------------------------------------------------------
function splitLines(text) {
  const out = [];
  const re = /([^\r\n]*)(\r\n|\n|\r|$)/g;
  let m;
  while ((m = re.exec(text)) !== null) {
    if (m[0] === '') break;
    out.push({ t: m[1], e: m[2] });
  }
  return out;
}
const join = (lines) => lines.map((l) => l.t + l.e).join('');
function eolCounts(text) {
  const crlf = (text.match(/\r\n/g) || []).length;
  const lf = (text.match(/\n/g) || []).length - crlf;
  return crlf + '/' + lf;
}
function braceDelta(text, stripComments) {
  let d = 0;
  for (const line of text.split(/\r?\n/)) {
    const s = stripComments ? line.replace(/;.*$/, '') : line;
    for (const c of s) { if (c === '{') d++; else if (c === '}') d--; }
  }
  return d;
}

// ---- line replacement edits -----------------------------------------------------------------------------------------
// Each edit: id, file, old = exact old line texts (consecutive block), new = replacement line texts.
// Applied when the old block is found exactly once and the new block is absent; skipped when the new block is found
// exactly once and the old block is absent; anything else stops the run.
const spawnNote = (was) => '\t; ' + LOGS + ': was ' + was + ', no entity of that name (log: can not spawn entity)';
const EDITS = [
  // -- smoke zones: the volume had no material, the log warned "Undefined material for entity" ----------------------
  ...['smoke_zone_body.inc', 'smoke_zone_body_2.inc'].map((f) => ({
    id: 'smoke material ' + f, file: 'entity/service/zones/smoke/' + f,
    old: [';{material "dummy"}'],
    new: ['{material "dummy"}\t; ' + SMOKE + ': was commented out. dummy is an empty material, the same values as ' +
          'the engine default, so shots and sight pass as before (collider smokezone and able unchanged)'],
  })),
  ...['smoke_zone_big.def', 'smoke_zone_wp.def', 'smoke_zone_wp_small.def'].map((f) => ({
    id: 'smoke material ' + f, file: 'entity/service/zones/smoke/' + f,
    old: ['\t;{material "dummy"}'],
    new: ['\t{material "dummy"}\t; ' + SMOKE + ': was commented out. dummy is an empty material, the same values ' +
          'as the engine default, so shots and sight pass as before (collider smokezone and able unchanged)'],
  })),
  // -- spawn names with no entity: corrected to the existing effect of the same kind ---------------------------------
  { id: 'spawn ice mortar w', file: 'set/interaction_terrain/effects/ice.inc',
    old: ['\t\t\t{spawn "ex_fg_mortar_medium_w"}'],
    new: ['\t\t\t{spawn "ex_fg_medium_mortar_w"}' + spawnNote('ex_fg_mortar_medium_w')] },
  { id: 'spawn rock at shellhole', file: 'set/interaction_terrain/effects/rock.inc',
    old: ['\t\t\t{spawn "grenade_at_shellhole#ground"}'],
    new: ['\t\t\t{spawn "grenade_at_shellhole"}' + spawnNote('grenade_at_shellhole#ground (spawn does not split #)')] },
  { id: 'spawn rock shellhole', file: 'set/interaction_terrain/effects/rock.inc',
    old: ['\t\t\t{spawn "grenade_shellhole#ground"}'],
    new: ['\t\t\t{spawn "grenade_shellhole"}' + spawnNote('grenade_shellhole#ground (spawn does not split #)')] },
  { id: 'spawn human blood head', file: 'set/interaction_entity/human.inc',
    old: ['\t\t\t\t{spawn "bloodsparks_small02" "head"}'],
    new: ['\t\t\t\t{spawn "bloodsparks_small2" "head"}' + spawnNote('bloodsparks_small02')] },
  // explosive.inc has the same line twice (two mortar shell blocks); handled by the occurrence edit below.
  // -- flak 36 shells: stuff tag written with an underscore, the ammo tag has a space --------------------------------
  { id: 'flak36 ap stuff tag', file: 'entity/inventory/-ammo/-ger/shell_ap_37_flak36/shell_ap_37_flak36.def',
    old: ['\t\t{item "bullet37_ger zenite"}'],
    new: ['\t\t{item "bullet37 ger zenite"}\t; ' + LOGS + ': was bullet37_ger zenite, no ammo has that tag ' +
          '(log: No Stuff found); the same def under -ammo already reads bullet37 ger zenite'] },
  { id: 'flak36 fg stuff tag', file: 'entity/inventory/-ammo/-ger/shell_fg_37_flak36/shell_fg_37_flak36.def',
    old: ['\t\t{item "bullet37_ger zenite fg"}'],
    new: ['\t\t{item "bullet37 ger zenite fg"}\t; ' + LOGS + ': was bullet37_ger zenite fg, no ammo has that tag ' +
          '(log: No Stuff found); the same def under -ammo already reads bullet37 ger zenite fg'] },
  // -- test map: breed that no longer exists ---------------------------------------------------------------------------
  { id: 'test map breed', file: 'map/multi/test/map',
    old: ['\t{Human "mp/ger/fallschirm_pzfst" 0x4006'],
    new: ['\t{Human "mp/ger/ger_fallschirm_pzfst_stg" 0x4006\t; ' + LOGS + ': was mp/ger/fallschirm_pzfst, no such ' +
          'breed (log: Unknown breed); nearest existing paratrooper Panzerfaust breed'] },
  // -- np_sdkfz234_4: enumerator extender on a model with no number bones ---------------------------------------------
  { id: 'sdkfz234_4 enumerator', file: 'entity/-vehicle/btr/np_sdkfz234_4/np_sdkfz234_4.def',
    old: ['\t{extender "enumerator"', '\t\t{digit_folder "ger"}', '\t}'],
    new: ['\t;{extender "enumerator"\t; ' + LOGS + ': enumerator extender commented out, the model sdkfz234_4.mdl ' +
          'has no number bones and no number plate, so it drew nothing (log: enumerator bones); was active',
          '\t;\t{digit_folder "ger"}', '\t;}'] },
];

// Same line twice in one file: each occurrence is replaced; refuses unless the total of old plus new is exactly 2.
const MULTI = [
  { id: 'spawn stone hit small x2', file: 'set/interaction_entity/explosive.inc', want: 2,
    old: '\t\t{spawn "ex_stone_hit_small"}',
    new: '\t\t{spawn "ex_stone_hit_br_small"}' + spawnNote('ex_stone_hit_small') },
];

// ---- copies ---------------------------------------------------------------------------------------------------------
// crater_small_land: the only def sat under resource/texture, where the engine does not read entity names, so 23
// {spawn "crater_small_land"} lines in the terrain effects spawned nothing. A copy at an entity path fixes that.
const CRATER_SRC = 'texture/landscape/cut_entity/crater_small_land';
const CRATER_DST = 'entity/landscape/cut_entity/crater_small_land';
const CRATER_FILES = ['crater.ply', 'crater_alpha.ply', 'crater_small_land.def', 'crater_small_land.mdl',
                      'material.mtl', 'material2.mtl'];
const CRATER_HEAD = '; ' + LOGS + ' and "fix issues and build tools as needed": copy of ' + CRATER_SRC +
                    ' (kept there), placed here so the entity name loads (log: can not spawn entity ' +
                    'crater_small_land); was: no entity of this name\r\n';

// ---- run ------------------------------------------------------------------------------------------------------------
const report = [];
let fail = 0;
const files = new Map();   // rel -> { before, lines }
const getFile = (rel) => {
  if (!files.has(rel)) {
    const p = path.join(MOD, rel);
    if (!fs.existsSync(p)) { report.push('FAIL  missing file ' + rel); fail = 2; return null; }
    const before = fs.readFileSync(p, 'latin1');
    files.set(rel, { before, lines: splitLines(before) });
  }
  return files.get(rel);
};
const findBlock = (lines, block) => {
  const hits = [];
  for (let i = 0; i + block.length <= lines.length; i++) {
    if (block.every((b, k) => lines[i + k].t === b)) hits.push(i);
  }
  return hits;
};

for (const e of EDITS) {
  const f = getFile(e.file); if (!f) continue;
  const o = findBlock(f.lines, e.old), n = findBlock(f.lines, e.new);
  if (o.length === 0 && n.length === 1) { report.push('skip  ' + e.id + ' (already applied)'); continue; }
  if (o.length !== 1 || n.length !== 0) {
    report.push('FAIL  ' + e.id + ': old block found ' + o.length + 'x, new block ' + n.length + 'x in ' + e.file);
    fail = 2; continue;
  }
  const i = o[0], eol = f.lines[i].e;
  const repl = e.new.map((t, k) => ({ t, e: k < e.new.length - 1 ? eol : f.lines[i + e.old.length - 1].e }));
  f.lines.splice(i, e.old.length, ...repl);
  report.push('edit  ' + e.id + ' at ' + e.file + ':' + (i + 1));
}
for (const e of MULTI) {
  const f = getFile(e.file); if (!f) continue;
  const o = f.lines.map((l, i) => (l.t === e.old ? i : -1)).filter((i) => i >= 0);
  const n = f.lines.filter((l) => l.t === e.new).length;
  if (o.length + n !== e.want) {
    report.push('FAIL  ' + e.id + ': old ' + o.length + 'x + new ' + n + 'x, want ' + e.want + ' in ' + e.file);
    fail = 2; continue;
  }
  if (o.length === 0) { report.push('skip  ' + e.id + ' (already applied)'); continue; }
  for (const i of o) { f.lines[i].t = e.new; report.push('edit  ' + e.id + ' at ' + e.file + ':' + (i + 1)); }
}

const copies = [];
for (const name of CRATER_FILES) {
  const src = path.join(MOD, CRATER_SRC, name), dst = path.join(MOD, CRATER_DST, name);
  if (!fs.existsSync(src)) { report.push('FAIL  missing source ' + CRATER_SRC + '/' + name); fail = 2; continue; }
  let data = fs.readFileSync(src);
  if (name.endsWith('.def')) data = Buffer.concat([Buffer.from(CRATER_HEAD, 'latin1'), data]);
  if (fs.existsSync(dst)) {
    if (Buffer.compare(fs.readFileSync(dst), data) === 0) report.push('skip  copy ' + name + ' (already there)');
    else { report.push('FAIL  ' + CRATER_DST + '/' + name + ' exists with other content'); fail = 2; }
    continue;
  }
  copies.push({ dst, data, name });
}

// checks: brace balance and line ends must not change
for (const [rel, f] of files) {
  const after = join(f.lines);
  if (after === f.before) continue;
  const b0 = [braceDelta(f.before, true), braceDelta(f.before, false), eolCounts(f.before)].join(' ');
  const b1 = [braceDelta(after, true), braceDelta(after, false), eolCounts(after)].join(' ');
  if (b0 !== b1) { report.push('FAIL  check ' + rel + ': braces/eol before ' + b0 + ' after ' + b1); fail = fail || 3; }
  else report.push('ok    check ' + rel + ': braces/eol ' + b1);
  f.after = after;
}

console.log(report.join('\n'));
if (fail) { console.log('STOPPED, nothing written (exit ' + fail + ')'); process.exit(fail); }
if (CHECK) { console.log('--check: nothing written'); process.exit(0); }
for (const [rel, f] of files) if (f.after !== undefined) fs.writeFileSync(path.join(MOD, rel), f.after, 'latin1');
for (const c of copies) {
  fs.mkdirSync(path.dirname(c.dst), { recursive: true });
  fs.writeFileSync(c.dst, c.data, { flag: 'wx' });
  console.log('copy  ' + CRATER_DST + '/' + c.name);
}
console.log('done');

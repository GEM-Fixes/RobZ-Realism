#!/usr/bin/env node
// =====================================================================================================================
// mpwrecks.js : every placed tank and plane on the multiplayer maps becomes its wreck (job mpwrecks, 2026-12-05)
// Owner 2026-12-05: "Make all planes and tanks on multiplayer maps destroyed"
//
// What it does (rerun safe: a second run finds nothing left to change; without --write it only reports):
//   1. Reads every file the game loads for a multiplayer map under resource/map/multi/**: the "map" file and the mode
//      files <mode>.mi whose mode has a game card (battle_zones battle_zones_8x8 captureflag combat cooperative
//      frontline; base gamelogic.pak set/multiplayer/games/). Other .mi files (0.mi 01.mi mission.mi test.mi
//      battle_zones_2.mi frontline_2.mi conquest.mi) are skipped by the game ("game type undefined") and here.
//   2. Finds each top-level {Entity "<name>" 0x<uid> ...} whose winning def (mod loose over base paks, first def in key
//      order wins, same rule as build/dupcheck) sits in entity/-vehicle/tank_light|tank_medium|tank_heavy|airborne/
//      and is not a wreck itself (name _x/_xx, folder x/, ju-52_destroyed).
//   3. Replaces that block with the wreck entity the base maps use for a burnt-out tank (3v3_river_bank kv1_xx,
//      is2_xx, elefant_xx; 2v2_ramelle hamilcar_xx): {Entity "<wreck>" 0x<uid> ...} with the same uid, Position,
//      xform (rotation, tilt, scale), Constrain, TexMod and UseDecal lines, byte for byte. Wreck = the block's own
//      {SkeletonSrc "..._xx"} when it has one (editor-saved destroyed form, same model as now), else <name>_xx.
//      The wreck def must exist and its model (relative Extension) must be in the index, else the unit is skipped
//      and listed. Dropped: Player, MID, Able, Armor wounds, Chassis, Component, Placer, Weaponry, Volume able,
//      Extender, SpawnedInFog and the other actor lines (a wreck is a plain game_entity: no crew, no script, no score).
//   4. A block whose uid is named by a {Link ..} line, or whose MID number appears in a .mi file of its map folder, is
//      skipped and listed (a script may need the live unit). {Tags "..." <uid>} lines in the .mi files stay: they
//      still find the entity by its uid; on a wreck they are tags without a handler.
//   5. One dated comment line in each new block (the map format reads ";" comments: gem/io/eSDLParser.cpp:67 and the
//      shipped a_frontlines/3v3_railway_crossings/map already carries ";" lines).
// Byte safety: latin1 in and out; only the entity blocks change; each new line takes the line end of the old block's
// first line; brace balance and the line-end kind of the file are checked before every write; the file is read
// again right before writing and the write is refused if it changed since the scan (another job).
//
// Mode --soft-burnt (job softwrecks, 2026-12-05, owner asked "shall I convert the 38 burnt soft units to wrecks", answer
// "fix them"): the same steps for units that are NOT tanks or planes (cars, trucks, half-tracks and armoured cars,
// guns, every other -vehicle class), and ONLY blocks the editor saved as destroyed ({SkeletonSrc "<name>_x"} or
// "_xx"). Live, usable cars, trucks and guns stay live. Wreck = the SkeletonSrc name; if that has no def, <name>_xx,
// then <name>_x. The comment line quotes "fix them" and carries (job softwrecks).
//
// Usage:   node mpwrecks.js [--write] [--keep-editor-wrecks] [--soft-burnt] [--mod <mod folder>] [--game <AS2 install>]
//            --write                write the files (default: report only)
//            --keep-editor-wrecks   leave blocks that already carry {SkeletonSrc "..._xx"} (editor-saved destroyed form)
//            --soft-burnt           soft mode above (editor-saved destroyed non-tank, non-plane units only)
// Output:  table: map | file | line | old entity | uid | new form ; then skipped units with the reason; then totals.
// Exit:    0 OK, 1 a check failed, 2 setup error.
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');
const zlib = require('zlib');

const argv = process.argv.slice(2);
const opt = (k, d) => { const i = argv.indexOf(k); return i >= 0 && argv[i + 1] ? argv[i + 1] : d; };
const MOD   = opt('--mod', path.resolve(__dirname, '../../robz realism mod 1.31.0'));
const GAME  = opt('--game', 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2');
const WRITE = argv.includes('--write');
const KEEP_EDITOR = argv.includes('--keep-editor-wrecks');
const SOFT = argv.includes('--soft-burnt');
const die = (m, c = 2) => { console.error('mpwrecks: ' + m); process.exit(c); };

const OWNER = SOFT ? 'fix them' : 'Make all planes and tanks on multiplayer maps destroyed';
const MARK  = SOFT ? '(job softwrecks)' : '(job mpwrecks)';
const MODES = /^(battle_zones|battle_zones_8x8|captureflag|combat|cooperative|frontline)\.mi$/i;
const CLASS = SOFT ? /^-vehicle\/((?!tank_light\/|tank_medium\/|tank_heavy\/|airborne\/)[^/]+)\//
                   : /^-vehicle\/(tank_light|tank_medium|tank_heavy|airborne)\//;
const KEEP  = new Set(['position', 'xform', 'constrain', 'texmod', 'usedecal']);

// ---- zip reading (central directory, deflate or store; same as build/dupcheck) ---------------------------------------
function zipList(file) {
  const fd = fs.openSync(file, 'r');
  const size = fs.fstatSync(fd).size, tl = Math.min(size, 22 + 65535), tail = Buffer.alloc(tl);
  fs.readSync(fd, tail, 0, tl, size - tl);
  let e = tl - 22;
  while (e >= 0 && tail.readUInt32LE(e) !== 0x06054b50) e--;
  if (e < 0) { fs.closeSync(fd); die(file + ': not a zip'); }
  const n = tail.readUInt16LE(e + 10), cdSize = tail.readUInt32LE(e + 12), cdOff = tail.readUInt32LE(e + 16);
  const cd = Buffer.alloc(cdSize);
  fs.readSync(fd, cd, 0, cdSize, cdOff);
  const out = [];
  for (let p = 0, i = 0; i < n; i++) {
    const nl = cd.readUInt16LE(p + 28), xl = cd.readUInt16LE(p + 30), cl = cd.readUInt16LE(p + 32);
    out.push({ name: cd.toString('latin1', p + 46, p + 46 + nl).replace(/\\/g, '/'), method: cd.readUInt16LE(p + 10),
               csize: cd.readUInt32LE(p + 20), off: cd.readUInt32LE(p + 42), file, fd });
    p += 46 + nl + xl + cl;
  }
  return out;
}
function zipRead(ent) {
  const h = Buffer.alloc(30);
  fs.readSync(ent.fd, h, 0, 30, ent.off);
  const data = Buffer.alloc(ent.csize);
  fs.readSync(ent.fd, data, 0, ent.csize, ent.off + 30 + h.readUInt16LE(26) + h.readUInt16LE(28));
  return ent.method === 8 ? zlib.inflateRawSync(data) : data;
}

// ---- entity index: key = lower-cased path under resource/entity/ -----------------------------------------------------
const index = new Map();
const ENT_BASE = path.join(GAME, 'resource/entity');
if (!fs.existsSync(ENT_BASE)) die('base entity folder not found: ' + ENT_BASE);
for (const p of fs.readdirSync(ENT_BASE).filter((f) => /\.pak$/i.test(f)).sort()) {
  for (const ent of zipList(path.join(ENT_BASE, p))) {
    if (ent.name.endsWith('/')) continue;
    index.set(ent.name.toLowerCase(), { src: 'base ' + p, read: () => zipRead(ent) });
  }
}
const MOD_ENT = path.join(MOD, 'resource/entity');
if (!fs.existsSync(MOD_ENT)) die('mod entity folder not found: ' + MOD_ENT);
(function walk(dir, rel) {
  for (const d of fs.readdirSync(dir, { withFileTypes: true })) {
    const full = path.join(dir, d.name), r = rel ? rel + '/' + d.name : d.name;
    if (d.isDirectory()) walk(full, r);
    else index.set(r.toLowerCase(), { src: 'mod', read: () => fs.readFileSync(full) });
  }
})(MOD_ENT, '');
const cmpKey = (a, b) => Buffer.compare(Buffer.from(a, 'latin1'), Buffer.from(b, 'latin1'));
const defOf = new Map();                       // stem -> winning key (first in key order)
for (const key of [...index.keys()].filter((k) => k.endsWith('.def')).sort(cmpKey)) {
  const stem = key.slice(key.lastIndexOf('/') + 1, -4);
  if (!defOf.has(stem)) defOf.set(stem, key);
}
// wreck check: def exists; its relative {Extension "x.mdl"} (if any) is in the index next to the def
function wreckProblem(w) {
  const key = defOf.get(w);
  if (!key) return 'no def ' + w;
  const t = index.get(key).read().toString('latin1').replace(/;[^\r\n]*/g, '');
  const m = /\{\s*Extension\s+"([^"]+)"/i.exec(t);
  if (m && !m[1].startsWith('/')) {
    const mk = (key.slice(0, key.lastIndexOf('/') + 1) + m[1]).toLowerCase();
    if (!index.has(mk)) return 'model ' + mk + ' missing';
  }
  return null;
}

// ---- SDL scan: top-level children of the root block, with their own children ----------------------------------------
function parse(t) {
  const root = { kids: [], depth: -1 }, stack = [root];
  let i = 0, line = 1;
  const n = t.length;
  while (i < n) {
    const c = t.charCodeAt(i);
    if (c === 10) { line++; i++; continue; }
    if (c === 34) { const j = t.indexOf('"', i + 1); if (j < 0) throw new Error('open string at line ' + line);
      for (let k = i; k < j; k++) if (t.charCodeAt(k) === 10) line++; i = j + 1; continue; }
    if (c === 59) { const j = t.indexOf('\n', i); i = j < 0 ? n : j; continue; }
    if (c === 123) {
      const m = /^\{\s*([^\s{}"]+)\s*(?:"([^"]*)")?\s*(0x[0-9a-fA-F]+)?/.exec(t.slice(i, i + 200));
      const node = { kw: m ? m[1] : '', str: m ? m[2] : undefined, uid: m ? m[3] : undefined, start: i, line,
                     kids: [], depth: stack.length - 1 };
      stack[stack.length - 1].kids.push(node); stack.push(node); i++; continue;
    }
    if (c === 125) { if (stack.length < 2) throw new Error('extra } at line ' + line); stack.pop().end = i; i++; continue; }
    i++;
  }
  if (stack.length !== 1) throw new Error('unclosed block');
  return root;
}
const braceBalance = (t) => { let b = 0, i = 0; const n = t.length;
  while (i < n) { const c = t[i];
    if (c === '"') { i = t.indexOf('"', i + 1) + 1; if (!i) return NaN; continue; }
    if (c === ';') { const j = t.indexOf('\n', i); i = j < 0 ? n : j; continue; }
    if (c === '{') b++; else if (c === '}') b--; i++; }
  return b; };
const eolKind = (t) => { const a = (t.match(/\r\n/g) || []).length, b = (t.match(/\n/g) || []).length;
  return a === b ? 'CRLF' : a === 0 ? 'LF' : 'MIXED'; };
const lineStart = (t, i) => t.lastIndexOf('\n', i - 1) + 1;
const lineEndIncl = (t, i) => { const j = t.indexOf('\n', i); return j < 0 ? t.length : j + 1; };

// ---- walk the multiplayer maps ---------------------------------------------------------------------------------------
const MULTI = path.join(MOD, 'resource/map/multi');
if (!fs.existsSync(MULTI)) die('multi map folder not found: ' + MULTI);
const files = [];
(function walk(d) {
  for (const x of fs.readdirSync(d, { withFileTypes: true }).sort((a, b) => cmpKey(a.name, b.name))) {
    const p = path.join(d, x.name);
    if (x.isDirectory()) walk(p);
    else if (x.name === 'map' || MODES.test(x.name)) files.push(p);
  }
})(MULTI);

const rows = [], skips = [], writes = [];
let failed = false;
for (const file of files) {
  const rel = path.relative(MULTI, file).split(path.sep).join('/');
  const mapName = path.dirname(rel);
  const t = fs.readFileSync(file, 'latin1');
  let tree;
  try { tree = parse(t); } catch (e) { console.error('mpwrecks: FAIL ' + rel + ': ' + e.message); failed = true; continue; }
  const top = tree.kids.length === 1 ? tree.kids[0] : null;      // {map ...} or {mission ...}
  if (!top) continue;
  // script references in this map folder: MID numbers in .mi files, uids in Link lines of this file
  const dir = path.dirname(file);
  const miText = fs.readdirSync(dir).filter((f) => /\.mi$/i.test(f)).map((f) => [f, fs.readFileSync(path.join(dir, f), 'latin1')]);
  const edits = [];
  for (const nd of top.kids) {
    if (nd.kw !== 'Entity' || !nd.str || !nd.uid) continue;
    const name = nd.str.toLowerCase();
    const key = defOf.get(name);
    if (!key || !CLASS.test(key) || /\/x\//.test(key) || /_xx?$|_destroyed$/.test(name)) continue;
    const kids = nd.kids;
    const skel = kids.find((k) => k.kw === 'SkeletonSrc');
    const editorForm = !!(skel && /_xx?$/i.test(skel.str || ''));
    if (SOFT && !editorForm) continue;                           // soft mode: live, usable units stay live
    const midNode = kids.find((k) => k.kw === 'MID');
    const mid = midNode ? (/\{MID\s+(\d+)/.exec(t.slice(midNode.start, midNode.end)) || [])[1] : null;
    const player = (() => { const k = kids.find((x) => x.kw === 'Player'); return k ? (/\{Player\s+(-?\d+)/.exec(t.slice(k.start, k.end)) || [])[1] : null; })();
    const cls = CLASS.exec(key)[1];
    const base = { map: mapName, file: rel, line: nd.line, name, uid: nd.uid, cls, mid, player, editorForm };
    if (editorForm && KEEP_EDITOR) { skips.push({ ...base, why: 'editor-saved destroyed form kept (--keep-editor-wrecks)' }); continue; }
    // references
    const why = [];
    const uidRe = new RegExp('\\{\\s*(Link|LinkTrailer)\\b[^\\n]*\\b' + nd.uid + '\\b', 'i');
    if (uidRe.test(t)) why.push('uid in a Link line');
    if (mid) for (const [f, s] of miText) if (new RegExp('\\b' + mid + '\\b').test(s)) why.push('MID ' + mid + ' in ' + f);
    // wreck
    let wreck = editorForm ? skel.str.toLowerCase() : name + '_xx';
    if (SOFT && !defOf.has(wreck)) wreck = [name + '_xx', name + '_x'].find((w) => defOf.has(w)) || wreck;
    const prob = wreckProblem(wreck);
    if (prob) why.push('wreck: ' + prob);
    if (why.length) { skips.push({ ...base, why: why.join('; ') }); continue; }
    // build the new block
    const bs = lineStart(t, nd.start), be = lineEndIncl(t, nd.end);
    const old = t.slice(bs, be);
    if (t.slice(bs, nd.start).trim() !== '' || t.slice(nd.end + 1, be).trim() !== '') {
      skips.push({ ...base, why: 'block shares a line with other text' }); continue; }
    const head = t.slice(nd.start, lineEndIncl(t, nd.start));
    const eol = head.endsWith('\r\n') ? '\r\n' : '\n';
    const ind = t.slice(bs, nd.start), ind2 = ind + '\t';
    const kept = [], dropped = [];
    for (const k of kids) {
      const kw = k.kw.toLowerCase();
      if (!KEEP.has(kw)) { if (!dropped.includes(k.kw)) dropped.push(k.kw); continue; }
      const ks = lineStart(t, k.start), ke = lineEndIncl(t, k.end);
      if (t.slice(ks, k.start).trim() !== '' || t.slice(k.end + 1, ke).trim() !== '') {
        kept.length = 0; kept.push(null); break; }
      kept.push(t.slice(ks, ke));
    }
    if (kept[0] === null || !kids.some((k) => k.kw === 'Position')) {
      skips.push({ ...base, why: 'kept lines not on lines of their own, or no Position' }); continue; }
    const was = 'was the ' + (editorForm ? 'editor-saved destroyed ' : 'live ') + name +
      (player !== null ? ' (Player ' + player + (mid ? ', MID ' + mid : '') + ')' : '') +
      (editorForm ? ' with SkeletonSrc ' + skel.str : '');
    const comment = ind2 + '; 2026-12-05 owner: "' + OWNER + '" ' + MARK + ': ' + was + ', now the wreck entity ' +
      wreck + ' (plain game_entity: no crew, script or score); dropped: ' + dropped.join(' ') + eol;
    const headNew = ind + '{Entity "' + wreck + '" ' + nd.uid + eol;
    const closing = t.slice(lineStart(t, nd.end), be);
    const neu = headNew + comment + kept.join('') + closing;
    edits.push({ bs, be, old, neu });
    rows.push({ ...base, wreck, form: '{Entity "' + wreck + '" ' + nd.uid + '} + ' +
      kids.filter((k) => KEEP.has(k.kw.toLowerCase())).map((k) => k.kw).join(' ') });
  }
  if (!edits.length) continue;
  // apply from the end, check, write
  let out = t;
  for (const e of edits.sort((a, b) => b.bs - a.bs)) out = out.slice(0, e.bs) + e.neu + out.slice(e.be);
  const checks = [];
  if (braceBalance(out) !== 0 || braceBalance(t) !== 0) checks.push('brace balance ' + braceBalance(t) + ' -> ' + braceBalance(out));
  if (eolKind(out) !== eolKind(t)) checks.push('line ends ' + eolKind(t) + ' -> ' + eolKind(out));
  // bytes outside the edited blocks unchanged
  let pos = 0, posN = 0;
  for (const e of edits.sort((a, b) => a.bs - b.bs)) {
    if (t.slice(pos, e.bs) !== out.slice(posN, posN + (e.bs - pos))) { checks.push('bytes outside the blocks changed'); break; }
    posN += (e.bs - pos) + e.neu.length; pos = e.be;
  }
  if (t.slice(pos) !== out.slice(posN)) checks.push('tail bytes changed');
  try { parse(out); } catch (e) { checks.push('reparse: ' + e.message); }
  if (checks.length) { console.error('mpwrecks: FAIL ' + rel + ': ' + checks.join('; ')); failed = true; continue; }
  writes.push({ file, rel, before: t, out, n: edits.length });
}

// ---- report ----------------------------------------------------------------------------------------------------------
const pad = (s, n) => String(s).padEnd(n);
console.log('mpwrecks: owner "' + OWNER + '"' + (WRITE ? '' : '   (report only, --write to apply)'));
console.log(pad('map', 34) + pad('file', 16) + pad('line', 7) + pad('old entity', 18) + pad('class', 12) + pad('uid', 8) + 'new form');
for (const r of rows) console.log(pad(r.map, 34) + pad(path.basename(r.file), 16) + pad(r.line, 7) + pad(r.name + (r.editorForm ? '*' : ''), 18) +
  pad(r.cls, 12) + pad(r.uid, 8) + r.form);
console.log('* = editor-saved destroyed form (live def with SkeletonSrc _xx) made a plain wreck entity');
if (skips.length) {
  console.log('\nskipped:');
  for (const s of skips) console.log('  ' + pad(s.map, 34) + pad(path.basename(s.file), 16) + pad(s.line, 7) + pad(s.name, 18) + pad(s.uid, 8) + s.why);
}
const cnt = (f) => rows.filter(f).length;
if (SOFT) {
  const byCls = {}; for (const r of rows) byCls[r.cls] = (byCls[r.cls] || 0) + 1;
  console.log('\ntotal (soft mode): ' + rows.length + ' editor-saved destroyed blocks in ' + writes.length + ' files (' +
    new Set(rows.map((r) => r.map)).size + ' maps); by class ' + JSON.stringify(byCls) + '; skipped ' + skips.length);
} else
console.log('\ntotal: ' + rows.length + ' blocks in ' + writes.length + ' files (' + new Set(rows.map((r) => r.map)).size + ' maps); planes ' +
  cnt((r) => r.cls === 'airborne') + ', tanks ' + cnt((r) => r.cls !== 'airborne') + ' (live ' + cnt((r) => !r.editorForm) +
  ', editor-saved destroyed ' + cnt((r) => r.editorForm) + '); skipped ' + skips.length);
if (failed) process.exit(1);
if (!WRITE) process.exit(0);
for (const w of writes) {
  const now = fs.readFileSync(w.file, 'latin1');
  if (now !== w.before) { console.error('mpwrecks: FAIL ' + w.rel + ' changed since the scan (another job?): not written, run again'); failed = true; continue; }
  fs.writeFileSync(w.file, w.out, 'latin1');
  console.log('written ' + w.rel + ' (' + w.n + ' blocks)');
}
process.exit(failed ? 1 : 0);

#!/usr/bin/env node
// =====================================================================================================================
// dupcheck.js : entity names with more than one def, which def the game loads, and whether the copies differ
// Job robzwin, 2026-12-05. Owner: "make robz files win, adjust as needed" (duplicate entity defs of RobZ Realism).
// Read only: reads the mod loose tree and the base entity paks, writes nothing.
//
// Engine rule (E:/arsenal-tmp/wave23/dupdefs.records.md part 0, [V] code read): the entity loader walks the one
// resource index in key order (lower-cased full path, byte order) and keeps the FIRST def of each file base name; later
// ones only log "Entity redefinition". A mod file at the same path as a base file replaces it (not a duplicate). Mod
// and base files sit in the same index, so a base def at a lower path beats a mod def. Removed from the index: base
// files named by {delete "..."} in the mod N.pat patches (path under resource/) and by {Delete "resource/..."} in
// mod.info. Byte order: '-' < '/' < digits < '_' < letters.
//
// Usage:   node dupcheck.js [--mod <mod folder>] [--game <AS2 install>] [--allow <file>] [--all] [--quiet]
//            --all     also print the names whose copies read the same (default: only differing or failing ones)
//            --quiet   only the summary line
// Exit:    0 OK; 1 a mod def loses to a base def (any status), or two RobZ defs of one name differ in def text (DIFF),
//          and the name is not on the allow list; 2 setup error (folder or pak missing, allow row without a reason).
//          RobZ copies that differ only in the model next to them (MODEL) are printed, never failed.
// Allow:   allow.txt next to this script: one row per name, "name | reason" (reason required). ';' starts a comment.
//
// Compare: def text with comments and white space removed, lower-cased, local includes (paths without a leading /)
//          expanded through the same index. Same text but another model file next to the def (relative Extension) =
//          MODEL (the copies load other meshes). Status per name: SAME, MODEL, DIFF.
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');
const zlib = require('zlib');

// ---- options --------------------------------------------------------------------------------------------------------
const argv = process.argv.slice(2);
const opt = (k, d) => { const i = argv.indexOf(k); return i >= 0 && argv[i + 1] ? argv[i + 1] : d; };
const MOD   = opt('--mod', path.resolve(__dirname, '../../robz realism mod 1.31.0'));
const GAME  = opt('--game', 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2');
const ALLOW = opt('--allow', path.join(__dirname, 'allow.txt'));
const ALL   = argv.includes('--all');
const QUIET = argv.includes('--quiet');
const die = (m) => { console.error('dupcheck: ' + m); process.exit(2); };

// ---- zip reading (central directory, deflate or store) ----------------------------------------------------------------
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

// ---- the index: key = lower-cased path under resource/entity/ ---------------------------------------------------------
const index = new Map();          // key -> {src: 'M' | 'B:<pak>', show, read()}
const ENT_BASE = path.join(GAME, 'resource/entity');
if (!fs.existsSync(ENT_BASE)) die('base entity folder not found: ' + ENT_BASE);
const paks = fs.readdirSync(ENT_BASE).filter((f) => /\.pak$/i.test(f)).sort();
if (!paks.length) die('no base entity paks in ' + ENT_BASE);
for (const p of paks) {
  for (const ent of zipList(path.join(ENT_BASE, p))) {
    if (ent.name.endsWith('/')) continue;
    index.set(ent.name.toLowerCase(), { src: 'B:' + p.replace(/\.pak$/i, ''), show: ent.name, read: () => zipRead(ent) });
  }
}
// mod deletes: N.pat {delete} (under resource/) and mod.info {Delete "resource/..."}; trailing / = prefix
const deletes = [];
for (let n = 1; fs.existsSync(path.join(MOD, n + '.pat')); n++) {
  for (const ent of zipList(path.join(MOD, n + '.pat'))) {
    if (ent.name.toLowerCase() !== '.patch') continue;
    const t = zipRead(ent).toString('latin1').replace(/;[^\r\n]*/g, '');
    for (const m of t.matchAll(/\{\s*delete\s+"([^"]+)"\s*\}/gi)) deletes.push({ p: m[1], from: n + '.pat' });
  }
}
if (fs.existsSync(path.join(MOD, 'mod.info'))) {
  const t = fs.readFileSync(path.join(MOD, 'mod.info'), 'latin1').replace(/;[^\r\n]*/g, '');
  for (const m of t.matchAll(/\{\s*delete\s+"([^"]+)"\s*\}/gi)) {
    const p = m[1].replace(/\\/g, '/');
    if (/^\/?resource\//i.test(p)) deletes.push({ p: p.replace(/^\/?resource\//i, ''), from: 'mod.info' });
  }
}
let deleted = 0;
for (const d of deletes) {
  const p = d.p.replace(/\\/g, '/').replace(/^\/+/, '').toLowerCase();
  if (!p.startsWith('entity/')) continue;
  const k = p.slice('entity/'.length);
  if (k.endsWith('/')) { for (const key of [...index.keys()]) if (key.startsWith(k)) { index.delete(key); deleted++; } }
  else if (index.delete(k)) deleted++;
}
// mod loose files replace base files at the same path
const MOD_ENT = path.join(MOD, 'resource/entity');
if (!fs.existsSync(MOD_ENT)) die('mod entity folder not found: ' + MOD_ENT);
(function walk(dir, rel) {
  for (const d of fs.readdirSync(dir, { withFileTypes: true })) {
    const full = path.join(dir, d.name), r = rel ? rel + '/' + d.name : d.name;
    if (d.isDirectory()) walk(full, r);
    else index.set(r.toLowerCase(), { src: 'M', show: r, read: () => fs.readFileSync(full) });
  }
})(MOD_ENT, '');

// ---- defs by name -----------------------------------------------------------------------------------------------------
const byName = new Map();
for (const key of index.keys()) {
  if (!key.endsWith('.def')) continue;
  const name = key.slice(key.lastIndexOf('/') + 1, -4);
  if (!byName.has(name)) byName.set(name, []);
  byName.get(name).push(key);
}
const cmpKey = (a, b) => { const x = Buffer.from(a, 'latin1'), y = Buffer.from(b, 'latin1'); return Buffer.compare(x, y); };

function text(key, depth = 0) {
  const f = index.get(key);
  if (!f) return '<missing ' + key + '>';
  const dir = key.slice(0, key.lastIndexOf('/') + 1);
  return f.read().toString('latin1').split(/\r?\n/).map((l) => l.replace(/;.*$/, '').replace(/\s+/g, '').toLowerCase())
    .filter(Boolean).map((l) => {
      const m = l.match(/^\(include"([^"/][^"]*)"/);
      return m && depth < 3 && index.has((dir + m[1]).toLowerCase()) ? text((dir + m[1]).toLowerCase(), depth + 1) : l;
    }).join('\n');
}
function models(key, body) {
  const dir = key.slice(0, key.lastIndexOf('/') + 1), out = [];
  for (const m of body.matchAll(/\{extension"([^"/][^"]*\.mdl)"\}/g)) {
    const f = index.get((dir + m[1]).toLowerCase());
    // .mdl is SDL text: compared with comments and white space removed (a comment-only change is not a model change)
    const norm = f ? f.read().toString('latin1').replace(/;[^\r\n]*/g, '').replace(/\s+/g, '').toLowerCase() : 'none';
    out.push(zlib.crc32(Buffer.from(norm, 'latin1')).toString(16));
  }
  return out.join(',');
}

// ---- allow list -------------------------------------------------------------------------------------------------------
const allow = new Map();
if (fs.existsSync(ALLOW)) {
  fs.readFileSync(ALLOW, 'latin1').split(/\r?\n/).forEach((raw, i) => {
    const l = raw.replace(/^\s*;.*$/, '').trim();
    if (!l) return;
    const m = l.match(/^([^\s|]+)\s*\|\s*(.+)$/);
    if (!m || m[2].trim().length < 5) die(ALLOW + ':' + (i + 1) + ': row needs "name | reason"');
    allow.set(m[1].toLowerCase(), m[2].trim());
  });
}

// ---- report -----------------------------------------------------------------------------------------------------------
const rows = [];
for (const [name, keys] of byName) {
  if (keys.length < 2) continue;
  keys.sort(cmpKey);
  const t = keys.map((k) => text(k));
  const mdl = keys.map((k, i) => models(k, t[i]));
  const sameText = t.every((x) => x === t[0]);
  const status = !sameText ? 'DIFF' : mdl.every((x) => x === mdl[0]) ? 'SAME' : 'MODEL';
  const src = keys.map((k) => index.get(k).src);
  const modLoses = src[0] !== 'M' && src.slice(1).includes('M');
  const modKeys = keys.filter((k) => index.get(k).src === 'M');
  // RobZ against RobZ fails on def text only; a model-only difference (MODEL) is reported, not failed
  const modDiff = modKeys.length > 1 && new Set(modKeys.map((k) => text(k))).size > 1;
  const why = [];
  if (modLoses) why.push('mod def loses to base');
  if (modDiff) why.push('differing RobZ defs');
  const verdict = !why.length ? 'ok' : allow.has(name) ? 'allowed' : 'FAIL';
  rows.push({ name, keys, src, status, why, verdict });
}
rows.sort((a, b) => cmpKey(a.name, b.name));
const fails = rows.filter((r) => r.verdict === 'FAIL'), allowed = rows.filter((r) => r.verdict === 'allowed');
const differ = rows.filter((r) => r.status !== 'SAME');
if (!QUIET) {
  console.log('dupcheck  mod  ' + MOD);
  console.log('          base ' + ENT_BASE + ' (' + paks.join(' ') + ')');
  console.log('          deletes from the mod: ' + deletes.length + ' lines, ' + deleted + ' base entity files removed');
  console.log('');
  console.log('verdict  status  name                          wins (W) / loses (L)');
  for (const r of rows) {
    if (!ALL && r.status === 'SAME' && r.verdict === 'ok') continue;
    console.log(r.verdict.padEnd(8) + ' ' + r.status.padEnd(7) + ' ' + r.name.padEnd(29) + ' W ' +
                (r.src[0] === 'M' ? 'M:' : r.src[0] + ':') + r.keys[0] + (r.why.length ? '   [' + r.why.join(', ') + ']' : ''));
    for (let i = 1; i < r.keys.length; i++) console.log(' '.repeat(47) + 'L ' + (r.src[i] === 'M' ? 'M:' : r.src[i] + ':') + r.keys[i]);
  }
  for (const k of allow.keys()) if (!rows.some((r) => r.name === k && r.verdict === 'allowed')) {
    console.log('note: allow row "' + k + '" matches no failing name (can go)');
  }
  console.log('');
}
console.log('dupcheck: ' + rows.length + ' names with more than one def, ' + differ.length + ' differ (' +
            rows.filter((r) => r.status === 'DIFF').length + ' text, ' + rows.filter((r) => r.status === 'MODEL').length +
            ' model only), ' + allowed.length + ' allowed, ' + fails.length + ' FAIL -> ' + (fails.length ? 'FAIL' : 'OK'));
process.exit(fails.length ? 1 : 0);

#!/usr/bin/env node
// =====================================================================================================================
// softwrecks.js : burnt soft units on multiplayer maps become wrecks; K18 barrel; gold rush King Tiger wreck
// Job softwrecks, 2026-12-05. Owner, asked "shall I convert the 38 burnt soft units to wrecks and correct the K18 live
// barrel?", answered: "fix them".
//
// Report only by default; --write applies. Rerun safe: a second run finds nothing left to change.
//
// Steps
//   1. Burnt soft units: runs ../mpwrecks/mpwrecks.js --soft-burnt (the mpwrecks method, soft mode: editor-saved
//      destroyed units that are not tanks or planes become their wreck entity; live usable units stay live).
//   2. Orphan scene blocks: a top-level {Inventory 0x..}, {Brain 0x..} or {Sensor 0x..} block in a multiplayer map
//      folder (the map file and the loaded mode .mi files) that names the uid of an entity made a wreck today (its
//      block carries the comment "(job mpwrecks)" or "(job softwrecks)") is commented out, line by line, with one dated
//      line on top. Why: a wreck is a plain game_entity. Brain and Sensor need an actor: the engine logs "Unsupported
//      entity type for link" and skips (eSceneSerialize.cpp:593, :850). Inventory on an entity without an inventory
//      extender is read into the shared empty manager (eInventoryTypes.cpp:58, eInventoryManager.cpp:167), which then
//      holds a box for every entity without inventory. A wreck def with its own inventory extender keeps the block.
//      {Slicer 0x..} blocks stay: a slicer works on any game entity and keeps cut parts off the wreck model.
//   3. K18 (17 cm Kanone 18, weapon 170mm_Kanone_18): live gun barrel 3 mm (model own figure under the area "gun" 0)
//      -> 59 [E] (the barrel rule: measured mean barrel wall x 0.7, the figure the mod already gives the same gun on
//      cannon/morser18/17cm_kanone.def), Gun_rot cradle 0 -> 7 (cradles at 7). k18_xx gun 50 -> 59, gun_rot 50 -> 7.
//   4. pz_turret (Pz III turret emplacement, 50mm_kwk38; base game def, no mod copy): live gun barrel 3 -> 26 [E]
//      (the figure the mod gives the 50mm_kwk38 on pz3j / pz3f). The base def text is copied to the same mod path
//      first, with a header; only the dated line differs.
//   5. 4v4_gold_rush/map places "pz6b_xx", which has no def: renamed to "sdkfz182b_xx", the King Tiger wreck whose
//      model is pz6b_xx.mdl (the old pz6b name; live sdkfz182b uses pz6b.mdl). Same uid and lines otherwise.
//
// Byte safety: latin1 in and out; each anchor must match exactly once or the run stops; each new line takes the line
// end of the line it sits next to; files are read again right before writing and refused if changed since the scan.
//
// Usage:   node softwrecks.js [--write] [--mod <mod folder>] [--game <AS2 install>]
// Exit:    0 OK, 1 a check failed, 2 setup error.
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');
const zlib = require('zlib');
const cp = require('child_process');

const argv = process.argv.slice(2);
const opt = (k, d) => { const i = argv.indexOf(k); return i >= 0 && argv[i + 1] ? argv[i + 1] : d; };
const MOD   = opt('--mod', path.resolve(__dirname, '../../robz realism mod 1.31.0'));
const GAME  = opt('--game', 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2');
const WRITE = argv.includes('--write');
const die = (m, c = 2) => { console.error('softwrecks: ' + m); process.exit(c); };
const STAMP = '2026-12-05 owner: "fix them" (job softwrecks)';
const MODES = /^(battle_zones|battle_zones_8x8|captureflag|combat|cooperative|frontline)\.mi$/i;
let failed = false;
const fail = (m) => { console.error('softwrecks: FAIL ' + m); failed = true; };

// ---- step 1: the mpwrecks soft mode ----------------------------------------------------------------------------------
console.log('== step 1: burnt soft units (mpwrecks --soft-burnt)');
const r1 = cp.spawnSync(process.execPath, [path.join(__dirname, '../mpwrecks/mpwrecks.js'), '--soft-burnt',
  '--mod', MOD, '--game', GAME].concat(WRITE ? ['--write'] : []), { encoding: 'latin1' });
process.stdout.write(r1.stdout || '');
if (r1.stderr) process.stderr.write(r1.stderr);
if (r1.status !== 0) fail('mpwrecks --soft-burnt exit ' + r1.status);

// ---- base entity index (zip central directory; same reader as build/mpwrecks) ----------------------------------------
function zipList(file) {
  const fd = fs.openSync(file, 'r');
  const size = fs.fstatSync(fd).size, tl = Math.min(size, 22 + 65535), tail = Buffer.alloc(tl);
  fs.readSync(fd, tail, 0, tl, size - tl);
  let e = tl - 22;
  while (e >= 0 && tail.readUInt32LE(e) !== 0x06054b50) e--;
  if (e < 0) die(file + ': not a zip');
  const n = tail.readUInt16LE(e + 10), cdSize = tail.readUInt32LE(e + 12), cdOff = tail.readUInt32LE(e + 16);
  const cd = Buffer.alloc(cdSize);
  fs.readSync(fd, cd, 0, cdSize, cdOff);
  const out = [];
  for (let p = 0, i = 0; i < n; i++) {
    const nl = cd.readUInt16LE(p + 28), xl = cd.readUInt16LE(p + 30), cl = cd.readUInt16LE(p + 32);
    out.push({ name: cd.toString('latin1', p + 46, p + 46 + nl).replace(/\\/g, '/'), method: cd.readUInt16LE(p + 10),
               csize: cd.readUInt32LE(p + 20), off: cd.readUInt32LE(p + 42), fd });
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
const index = new Map();
const ENT_BASE = path.join(GAME, 'resource/entity');
if (!fs.existsSync(ENT_BASE)) die('base entity folder not found: ' + ENT_BASE);
for (const p of fs.readdirSync(ENT_BASE).filter((f) => /\.pak$/i.test(f)).sort())
  for (const ent of zipList(path.join(ENT_BASE, p))) if (!ent.name.endsWith('/'))
    index.set(ent.name.toLowerCase(), { read: () => zipRead(ent) });
const MOD_ENT = path.join(MOD, 'resource/entity');
(function walk(dir, rel) {
  for (const d of fs.readdirSync(dir, { withFileTypes: true })) {
    const full = path.join(dir, d.name), r = rel ? rel + '/' + d.name : d.name;
    if (d.isDirectory()) walk(full, r);
    else if (/\.def$/i.test(d.name)) index.set(r.toLowerCase(), { read: () => fs.readFileSync(full) });
  }
})(MOD_ENT, '');
const cmpKey = (a, b) => Buffer.compare(Buffer.from(a, 'latin1'), Buffer.from(b, 'latin1'));
const defOf = new Map();
for (const key of [...index.keys()].filter((k) => k.endsWith('.def')).sort(cmpKey)) {
  const stem = key.slice(key.lastIndexOf('/') + 1, -4);
  if (!defOf.has(stem)) defOf.set(stem, key);
}
const defText = (stem) => { const k = defOf.get(stem); return k ? index.get(k).read().toString('latin1') : null; };

// ---- helpers ---------------------------------------------------------------------------------------------------------
const braceBalance = (t) => { let b = 0, i = 0; const n = t.length;
  while (i < n) { const c = t[i];
    if (c === '"') { i = t.indexOf('"', i + 1) + 1; if (!i) return NaN; continue; }
    if (c === ';') { const j = t.indexOf('\n', i); i = j < 0 ? n : j; continue; }
    if (c === '{') b++; else if (c === '}') b--; i++; }
  return b; };
const eolKind = (t) => { const a = (t.match(/\r\n/g) || []).length, b = (t.match(/\n/g) || []).length;
  return a === b ? 'CRLF' : a === 0 ? 'LF' : 'MIXED'; };
const eolAt = (t, i) => { const j = t.indexOf('\n', i); return j > 0 && t[j - 1] === '\r' ? '\r\n' : '\n'; };
const writes = [];   // { file, before, out, what }
function stage(file, before, out, what, copied) {
  if (out === before) return;
  const b0 = braceBalance(copied ? copied : before), b1 = braceBalance(out);
  if (b0 !== b1) return fail(file + ': brace balance ' + b0 + ' -> ' + b1);
  if (eolKind(copied ? copied : before) !== eolKind(out)) return fail(file + ': line ends changed');
  writes.push({ file, before, out, what });
}
// replace exactly one match of an anchor string
function once(t, anchor, repl, where) {
  const i = t.indexOf(anchor);
  if (i < 0 || t.indexOf(anchor, i + 1) >= 0) { fail(where + ': anchor found ' + (i < 0 ? 0 : '2+') + ' times: ' +
    JSON.stringify(anchor.slice(0, 60))); return t; }
  return t.slice(0, i) + repl + t.slice(i + anchor.length);
}

// ---- step 2: orphan scene blocks of today's wrecks -------------------------------------------------------------------
console.log('\n== step 2: Inventory / Brain / Sensor blocks naming a wreck made today');
const MULTI = path.join(MOD, 'resource/map/multi');
const dirs = [];
(function walk(d) { for (const x of fs.readdirSync(d, { withFileTypes: true }).sort((a, b) => cmpKey(a.name, b.name))) {
  const p = path.join(d, x.name); if (x.isDirectory()) walk(p); else if (x.name === 'map') dirs.push(d); } })(MULTI);
const rows2 = [];
for (const d of dirs) {
  const mapText = fs.readFileSync(path.join(d, 'map'), 'latin1');
  const wrecks = new Map();   // uid -> wreck name
  const re = /\{Entity "([^"]+)" (0x[0-9a-fA-F]+)\r?\n[ \t]*; 2026-12-05 owner: "[^"]*" \(job (mpwrecks|softwrecks)\)/g;
  let m;
  while ((m = re.exec(mapText))) wrecks.set(m[2].toLowerCase(), m[1].toLowerCase());
  // in --write mode step 1 has written; in a dry run, add the units step 1 would convert (mpwrecks report rows)
  if (!WRITE) for (const line of (r1.stdout || '').split('\n')) {
    const k = /^(\S+)\s+map\s+\d+\s+\S+\s+\S+\s+(0x[0-9a-f]+)\s+\{Entity "([^"]+)"/i.exec(line);
    if (k && path.join(MULTI, k[1]) === d) wrecks.set(k[2].toLowerCase(), k[3].toLowerCase());
  }
  if (!wrecks.size) continue;
  for (const f of fs.readdirSync(d).filter((x) => x === 'map' || MODES.test(x)).sort()) {
    const file = path.join(d, f), t = f === 'map' ? mapText : fs.readFileSync(file, 'latin1');
    const lines = t.split(/(?<=\n)/);
    const out = [];
    for (let i = 0; i < lines.length; i++) {
      const h = /^([ \t]*)\{(Inventory|Brain|Sensor)\s+(0x[0-9a-fA-F]+)[ \t]*(\r?\n)$/.exec(lines[i]);
      const w = h && wrecks.get(h[3].toLowerCase());
      if (!w) { out.push(lines[i]); continue; }
      const wt = defText(w) || '';
      if (h[2] === 'Inventory' && /\{\s*extender\s+"inventory"/i.test(wt.replace(/;[^\r\n]*/g, ''))) { out.push(lines[i]); continue; }
      // block = header line to its closing line (brace depth back to 0), every line on its own
      let depth = 0, j = i;
      for (; j < lines.length; j++) { depth += braceBalance(lines[j]); if (depth === 0) break; }
      if (j >= lines.length) { fail(file + ': open block at line ' + (i + 1)); out.push(lines[i]); continue; }
      const why = h[2] === 'Inventory' ? 'a wreck has no inventory, the block would fill the shared empty manager'
                                       : 'a wreck is no actor, the engine skips it with an Unsupported entity type warning';
      out.push(h[1] + '; ' + STAMP + ': ' + h[2] + ' block of ' + h[3] + ' commented out, the unit is now the wreck ' +
        w + ' (' + why + '); was live' + h[4]);
      for (let k = i; k <= j; k++) out.push(';' + lines[k]);
      rows2.push({ file: path.relative(MULTI, file).split(path.sep).join('/'), line: i + 1, kw: h[2], uid: h[3], w });
      i = j;
    }
    const neu = out.join('');
    if (neu !== t) stage(file, t, neu, 'scene blocks');
  }
}
for (const r of rows2) console.log('  ' + r.file.padEnd(48) + String(r.line).padEnd(7) + r.kw.padEnd(10) + r.uid.padEnd(8) + r.w);
const c2 = {}; for (const r of rows2) c2[r.kw] = (c2[r.kw] || 0) + 1;
console.log('  blocks: ' + rows2.length + ' ' + JSON.stringify(c2));

// ---- step 3: K18 barrel ----------------------------------------------------------------------------------------------
console.log('\n== step 3: K18 live barrel and wreck');
const RULE = 'barrel rule (owner: Gun barrel thicknesses should be sourced or approximated; 119.1 measured mean wall x 0.7)';
{
  const file = path.join(MOD_ENT, '-vehicle/cannon/k18/k18.def');
  const t = fs.readFileSync(file, 'latin1');
  if (/\(job softwrecks\)/.test(t)) console.log('  k18.def: already done');
  else {
    const e = eolAt(t, t.indexOf('{Volume "Gun"'));
    let o = once(t, '\t{Volume "Gun_rot"' + e + '\t\t{able {obstacle 0}}' + e,
      '\t{Volume "Gun_rot"' + e + '\t\t{thickness 7}\t; ' + STAMP + ': cradle 7 as on every gun (119.2), was 0 (model own 0 under the area gun 0)' + e +
      '\t\t{able {obstacle 0}}' + e, 'k18.def Gun_rot');
    o = once(o, '\t{Volume "Gun"' + e + '\t\t{able {obstacle 0}}' + e,
      '\t{Volume "Gun"' + e + '\t\t{thickness 59}\t; ' + STAMP + ': barrel 59 [E] = 170mm_kanone_18 mean wall 83.6 (mv scale, measured) x 0.7, ' +
      'as on 17cm_kanone.def, ' + RULE + '; was 3 (model own figure under the area gun 0)' + e +
      '\t\t{able {obstacle 0}}' + e, 'k18.def Gun');
    stage(file, t, o, 'k18 live gun 59, Gun_rot 7');
    console.log('  k18.def: Gun 3 -> 59 [E], Gun_rot 0 -> 7');
  }
}
{
  const file = path.join(MOD_ENT, '-vehicle/cannon/x/k18_xx/k18_xx.def');
  const t = fs.readFileSync(file, 'latin1');
  if (/\(job softwrecks\)/.test(t)) console.log('  k18_xx.def: already done');
  else {
    const e = eolAt(t, t.indexOf('{Volume "gun"'));
    let o = once(t, '\t{Volume "gun_rot"' + e + '\t\t{Thickness 50}' + e,
      '\t{Volume "gun_rot"' + e + '\t\t;{Thickness 50}' + e + '\t\t{thickness 7}\t; ' + STAMP +
      ': wreck cradle follows the live K18 Gun_rot 7, was {Thickness 50}' + e, 'k18_xx.def gun_rot');
    o = once(o, '\t{Volume "gun"' + e + '\t\t{Thickness 50}' + e,
      '\t{Volume "gun"' + e + '\t\t;{Thickness 50}' + e + '\t\t{thickness 59}\t; ' + STAMP +
      ': wreck barrel follows the live K18 Gun 59 [E], was {Thickness 50}' + e, 'k18_xx.def gun');
    stage(file, t, o, 'k18_xx gun 59, gun_rot 7');
    console.log('  k18_xx.def: gun 50 -> 59, gun_rot 50 -> 7');
  }
}

// ---- step 4: pz_turret barrel (base def copied to the mod path) -------------------------------------------------------
console.log('\n== step 4: pz_turret live barrel');
{
  const rel = '-vehicle/cannon/pz_turret/pz_turret.def';
  const file = path.join(MOD_ENT, rel);
  if (fs.existsSync(file)) {
    const t = fs.readFileSync(file, 'latin1');
    console.log('  pz_turret.def: mod copy exists' + (/\(job softwrecks\)/.test(t) ? ', already done' : ', NOT done by this job: look by hand'));
  } else {
    const bk = [...index.keys()].find((k) => k === rel.toLowerCase());
    if (!bk) fail('pz_turret: no base def');
    else {
      const base = index.get(bk).read().toString('latin1');
      const e = /\r\n/.test(base) ? '\r\n' : '\n';
      const head = '; ' + STAMP + ': copy of the base game def (Men of War Assault Squad 2 resource/entity paks, same path),' +
        ' it had no mod copy;' + e + '; only the dated line differs from the base game text' + e;
      const o = once(base, '\t{simulation {able 0}}' + e, '\t{simulation {able 0}}' + e +
        '\t{volume "gun" {thickness 26}}\t; ' + STAMP + ': barrel 26 [E] = 50mm_kwk38 mean wall 37.0 (small scale, measured) x 0.7,' +
        ' as on pz3j.def and pz3f.def, ' + RULE + '; was 3 (model own figure)' + e, 'pz_turret.def');
      writes.push({ file, before: null, out: head + o, what: 'pz_turret base copy, gun 26', baseBraces: braceBalance(base) });
      if (braceBalance(head + o) !== braceBalance(base) || eolKind(head + o) !== eolKind(base)) fail('pz_turret: balance or line ends');
      console.log('  pz_turret.def: base copy, gun 3 -> 26 [E]');
    }
  }
}

// ---- step 5: gold rush King Tiger wreck name -------------------------------------------------------------------------
console.log('\n== step 5: 4v4_gold_rush pz6b_xx');
{
  const file = path.join(MULTI, '4v4_gold_rush/map');
  const t = fs.readFileSync(file, 'latin1');
  if (!defOf.has('sdkfz182b_xx')) fail('sdkfz182b_xx def missing');
  if (t.indexOf('{Entity "pz6b_xx" 0x206f') < 0) console.log('  already done (no pz6b_xx block)');
  else {
    const e = eolAt(t, t.indexOf('{Entity "pz6b_xx" 0x206f'));
    const o = once(t, '\t{Entity "pz6b_xx" 0x206f' + e, '\t{Entity "sdkfz182b_xx" 0x206f' + e + '\t\t; ' + STAMP +
      ': was pz6b_xx, a name with no def anywhere; sdkfz182b_xx is the King Tiger wreck whose model is pz6b_xx.mdl' + e,
      'gold_rush pz6b_xx');
    stage(file, t, o, 'pz6b_xx -> sdkfz182b_xx');
    console.log('  4v4_gold_rush/map: pz6b_xx -> sdkfz182b_xx (uid 0x206f)');
  }
}

// ---- write -----------------------------------------------------------------------------------------------------------
console.log('\nfiles to change (steps 2-5): ' + writes.length + (WRITE ? '' : '   (report only, --write to apply)'));
for (const w of writes) console.log('  ' + path.relative(path.join(MOD, '..'), w.file).split(path.sep).join('/') + '   ' + w.what);
if (failed) process.exit(1);
if (!WRITE) process.exit(0);
for (const w of writes) {
  const now = fs.existsSync(w.file) ? fs.readFileSync(w.file, 'latin1') : null;
  if (now !== w.before) { fail(w.file + ' changed since the scan: not written, run again'); continue; }
  fs.mkdirSync(path.dirname(w.file), { recursive: true });
  fs.writeFileSync(w.file, w.out, 'latin1');
  console.log('written ' + path.relative(MOD, w.file));
}
process.exit(failed ? 1 : 0);

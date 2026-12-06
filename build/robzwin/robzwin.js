#!/usr/bin/env node
// =====================================================================================================================
// robzwin.js : make the RobZ Type 94 defs load instead of the base ones (job robzwin, 2026-12-05)
// Owner 2026-12-05 on the duplicate entity defs: "make robz files win, adjust as needed"
// Source: E:/arsenal-tmp/wave23/dupdefs.records.md (pairs 1-3) and E:/arsenal-tmp/wave23/robzwin.records.md.
//
// What it does
//   The base pak e2 holds -vehicle/cannon/mortars/type94.def (+ x/mortars_x/type94_x.def, type94_xx.def), the
//   vanilla 81 mm sGrW 42 stand-in. The engine loads the first def of a name in lower-cased full path order, and
//   "-vehicle/cannon/" sorts before the RobZ copies in "-vehicle/mortars/", so the RobZ 90 mm Type 94 / 97 never
//   loaded (open item N-252). The mod already removes base files with {delete} lines in 1.pat (fonts, map .mi,
//   captureflag.set): three more {delete} lines for the three base defs make the RobZ copies the only ones.
//   1.pat is a zip holding one file ".patch"; the loose ".patch" at the mod root is the readable copy (not read by
//   the game). Both get the same lines.
//
// Usage:   node robzwin.js            apply (writes 1.pat and .patch in the mod root)
//          node robzwin.js --check    report only, writes nothing
//
// Rules:   byte safe (latin1 in and out, line ends kept), the anchor must match exactly once, an edit already
//          applied is skipped (never applied twice), brace balance and line end counts compared before and after.
//          1.pat is rebuilt as a zip with the one entry ".patch" (deflate), entry time kept. Nothing is deleted.
// =====================================================================================================================
'use strict';
const fs = require('fs');
const zlib = require('zlib');

const ROOT  = 'E:/RobZ Realism/robz realism mod 1.31.0/';
const CHECK = process.argv.includes('--check');
const OWNER = '2026-12-05 owner: "make robz files win, adjust as needed"';

const ANCHOR = '\t{delete "set\\multiplayer\\games\\captureflag.set"}';
const MARK   = 'entity\\-vehicle\\cannon\\mortars\\type94.def';
const ADD = [
  '',
  ';---- ' + OWNER + ' (job robzwin)',
  '; The base Type 94 defs (vanilla sGrW 42 81 mm stand-in) sort before the RobZ 90 mm Type 94 / 97 defs in',
  '; entity/-vehicle/mortars/type97mortar/ (+ x/type97mortar_x/, x/type97mortar_xx/), so the RobZ ones never loaded.',
  '; Deleting the three base files makes the RobZ copies the only type94, type94_x and type94_xx. Was: no line.',
  '\t{delete "entity\\-vehicle\\cannon\\mortars\\type94.def"}',
  '\t{delete "entity\\-vehicle\\cannon\\x\\mortars_x\\type94_x.def"}',
  '\t{delete "entity\\-vehicle\\cannon\\x\\mortars_x\\type94_xx.def"}',
];

// ---- text helpers ---------------------------------------------------------------------------------------------------
function braces(t) {
  const s = t.replace(/;[^\r\n]*/g, '');
  let o = 0, c = 0;
  for (const ch of s) { if (ch === '{') o++; else if (ch === '}') c++; }
  return o + '/' + c;
}
function eols(t) {
  const crlf = (t.match(/\r\n/g) || []).length;
  const lf = (t.match(/\n/g) || []).length - crlf;
  return crlf + ' crlf, ' + lf + ' lf';
}
function edit(text, label) {
  if (text.includes(MARK)) { console.log('  ' + label + ': already applied, skipped'); return null; }
  const n = text.split(ANCHOR).length - 1;
  if (n !== 1) { console.error('  ' + label + ': anchor found ' + n + ' times, stop'); process.exit(2); }
  const i = text.indexOf(ANCHOR) + ANCHOR.length;
  const eol = text.startsWith('\r\n', i) ? '\r\n' : '\n';
  const out = text.slice(0, i) + ADD.map((l) => eol + l).join('') + text.slice(i);
  if (braces(out).split('/')[0] - braces(text).split('/')[0] !== 3 ||
      braces(out).split('/')[1] - braces(text).split('/')[1] !== 3) {
    console.error('  ' + label + ': brace count off: ' + braces(text) + ' -> ' + braces(out)); process.exit(3);
  }
  const before = eols(text), after = eols(out);
  if (eol === '\r\n' && !/ 0 lf$/.test(after) && before.endsWith(' 0 lf')) {
    console.error('  ' + label + ': line ends mixed after the edit'); process.exit(3);
  }
  console.log('  ' + label + ': +' + ADD.length + ' lines, braces ' + braces(text) + ' -> ' + braces(out) +
              ', line ends ' + before + ' -> ' + after);
  return out;
}

// ---- zip (one entry) ------------------------------------------------------------------------------------------------
function readZipOne(file) {
  const b = fs.readFileSync(file);
  let e = b.length - 22;
  while (e >= 0 && b.readUInt32LE(e) !== 0x06054b50) e--;
  if (e < 0) throw new Error(file + ': not a zip');
  if (b.readUInt16LE(e + 10) !== 1) throw new Error(file + ': expected one entry');
  const cd = b.readUInt32LE(e + 16);
  const method = b.readUInt16LE(cd + 10), time = b.readUInt16LE(cd + 12), date = b.readUInt16LE(cd + 14);
  const csize = b.readUInt32LE(cd + 20), nlen = b.readUInt16LE(cd + 28), off = b.readUInt32LE(cd + 42);
  const name = b.toString('latin1', cd + 46, cd + 46 + nlen);
  const lh = off + 30 + b.readUInt16LE(off + 26) + b.readUInt16LE(off + 28);
  const raw = b.subarray(lh, lh + csize);
  const data = method === 8 ? zlib.inflateRawSync(raw) : Buffer.from(raw);
  return { name, data, time, date };
}
function writeZipOne(name, data, time, date) {
  const body = zlib.deflateRawSync(data, { level: 9 }), nm = Buffer.from(name, 'latin1'), crc = zlib.crc32(data);
  const h = Buffer.alloc(30);
  h.writeUInt32LE(0x04034b50, 0); h.writeUInt16LE(20, 4); h.writeUInt16LE(8, 8);
  h.writeUInt16LE(time, 10); h.writeUInt16LE(date, 12); h.writeUInt32LE(crc, 14);
  h.writeUInt32LE(body.length, 18); h.writeUInt32LE(data.length, 22); h.writeUInt16LE(nm.length, 26);
  const c = Buffer.alloc(46);
  c.writeUInt32LE(0x02014b50, 0); c.writeUInt16LE(20, 4); c.writeUInt16LE(20, 6); c.writeUInt16LE(8, 10);
  c.writeUInt16LE(time, 12); c.writeUInt16LE(date, 14); c.writeUInt32LE(crc, 16);
  c.writeUInt32LE(body.length, 20); c.writeUInt32LE(data.length, 24); c.writeUInt16LE(nm.length, 28);
  c.writeUInt32LE(0, 42);
  const cen = Buffer.concat([c, nm]), localLen = 30 + nm.length + body.length;
  const t = Buffer.alloc(22);
  t.writeUInt32LE(0x06054b50, 0); t.writeUInt16LE(1, 8); t.writeUInt16LE(1, 10);
  t.writeUInt32LE(cen.length, 12); t.writeUInt32LE(localLen, 16);
  return Buffer.concat([h, nm, body, cen, t]);
}

// ---- run ------------------------------------------------------------------------------------------------------------
console.log('robzwin: ' + (CHECK ? 'check only' : 'apply'));
const pat = readZipOne(ROOT + '1.pat');
if (pat.name !== '.patch') { console.error('1.pat: entry is "' + pat.name + '", expected ".patch"'); process.exit(2); }
const patOut = edit(pat.data.toString('latin1'), '1.pat/.patch');
const loose = fs.readFileSync(ROOT + '.patch', 'latin1');
const looseOut = edit(loose, '.patch (loose copy)');

if (patOut !== null) {
  const zip = writeZipOne('.patch', Buffer.from(patOut, 'latin1'), pat.time, pat.date);
  // round trip in memory before writing: one entry ".patch", inflates to the edited text
  if (zip.readUInt32LE(zip.length - 22) !== 0x06054b50) { console.error('zip build failed'); process.exit(4); }
  const inner = zlib.inflateRawSync(zip.subarray(30 + 6, 30 + 6 + zip.readUInt32LE(18)));
  if (inner.toString('latin1') !== patOut) { console.error('zip round trip differs'); process.exit(4); }
  const was = fs.statSync(ROOT + '1.pat').size;
  if (!CHECK) fs.writeFileSync(ROOT + '1.pat', zip);
  console.log('  1.pat: ' + (CHECK ? 'would write ' : 'written ') + zip.length + ' bytes (was ' + was + ')');
}
if (looseOut !== null && !CHECK) fs.writeFileSync(ROOT + '.patch', looseOut, 'latin1');

// ---- 2. the RobZ type94 box ammo: once the RobZ def loads, its box must hold rounds the 90 mm gun takes ---------------
// Weapon 90mm_type97 has filling "mortar90"; stuff tags = file name split on '.', so "ammo mortar fg" finds only the
// base set/stuff/reactive/mortar.fg.ammo (no mortar90 tag): 120 rounds the crew could never load. Count kept.
{
  const F = ROOT + 'resource/entity/-vehicle/mortars/type97mortar/type94.def';
  const OLD = '\t\t\t{item "ammo mortar fg" 120}';
  const NEW = '\t\t\t{item "ammo mortar90 fg" 120}\t; ' + OWNER + ' (robzwin): box rounds the 90 mm gun takes ' +
              '(weapon 90mm_type97 filling mortar90; mortar fg is the base round no RobZ 90 mm gun loads), count kept; ' +
              'was {item "ammo mortar fg" 120}';
  const t = fs.readFileSync(F, 'latin1');
  if (t.includes('{item "ammo mortar90 fg" 120}')) console.log('  type94.def: already applied, skipped');
  else {
    const n = t.split(OLD + '\n').length - 1 + t.split(OLD + '\r\n').length - 1;
    if (n !== 1) { console.error('  type94.def: anchor found ' + n + ' times, stop'); process.exit(2); }
    const out = t.replace(OLD, NEW);
    if (braces(out) !== braces(t) || eols(out) !== eols(t)) { console.error('  type94.def: braces or line ends changed'); process.exit(3); }
    if (!CHECK) fs.writeFileSync(F, out, 'latin1');
    console.log('  type94.def: box ammo -> "ammo mortar90 fg" 120, braces ' + braces(t) + ', line ends ' + eols(t) +
                (CHECK ? ' (would write)' : ''));
  }
}
if (!CHECK && patOut !== null) {
  const v = readZipOne(ROOT + '1.pat');
  if (!v.data.toString('latin1').includes(MARK)) { console.error('1.pat: read back lacks the lines'); process.exit(4); }
  console.log('  1.pat: read back OK');
}
console.log('robzwin: done');

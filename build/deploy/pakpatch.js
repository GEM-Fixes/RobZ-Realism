// pakpatch.js - replace a few text entries of one deployed pak with their stripped loose files, without a repack.
//
// Owner 2026-12-06: "just do the stripped deploy on only the files needed and then merge it in".
// A pak is a zip. The new entries are appended after the last file data and the central directory is written
// again without the old records of those names (the old data stays in the file as dead bytes; the next full
// deploy removes it). The pak is copied to the backup folder first; nothing is written inside the mod folder.
//
// usage: node build/deploy/pakpatch.js --pak <file.pak> --list <file with one resource-relative path per line>
//          [--src <loose mod folder>] [--tools <ARSENAL tools dir>] [--backup <dir>] [--no-trailing] [--add] [--write]
//   --add: names that are not in the pak yet are added as new entries (without it they stop the run).
//   paths in the list: relative to <mod>/resource, the pak role folder first (entity/..., set/...), forward slashes.
//   without --write: says what it would do.
// Limits: pak under 4 GB and under 65535 entries (no zip64); every name must already be in the pak.
'use strict';
const fs = require('fs'), path = require('path'), zlib = require('zlib');
const strip = require('./strip.js');

const arg = (n, d) => { const i = process.argv.indexOf(n); return i > 0 ? process.argv[i + 1] : d; };
const has = n => process.argv.includes(n);
const pakFile = arg('--pak'), listFile = arg('--list');
const src = arg('--src', path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0'));
const tools = arg('--tools', 'C:/dev/as64/src/tools');
const backupDir = arg('--backup', path.join(__dirname, 'backup', 'pakpatch-' + new Date().toISOString().replace(/[:T]/g, '-').slice(0, 19)));
if (!pakFile || !listFile) { console.error('usage: see the header of this file'); process.exit(2); }
strip.setTools(tools);
const pak = require(path.join(tools, 'lib', 'pak.js'));

const names = fs.readFileSync(listFile, 'utf8').split(/\r?\n/).map(s => s.trim().replace(/\\/g, '/')).filter(Boolean);
const size = fs.statSync(pakFile).size;
if (size >= 0xFFFFFFFF - 64 * 1024 * 1024) throw new Error('pak too large for this tool (zip64 needed)');

// ---- read the end record and the central directory
const fd = fs.openSync(pakFile, has('--write') ? 'r+' : 'r');
const tail = Buffer.alloc(Math.min(size, 66000));
fs.readSync(fd, tail, 0, tail.length, size - tail.length);
let e = tail.lastIndexOf(Buffer.from([0x50, 0x4b, 0x05, 0x06]));
if (e < 0) throw new Error('no zip end record');
const total = tail.readUInt16LE(e + 10), cdSize = tail.readUInt32LE(e + 12), cdOff = tail.readUInt32LE(e + 16);
if (total === 0xFFFF || cdOff === 0xFFFFFFFF) throw new Error('zip64 pak: not supported');
const cd = Buffer.alloc(cdSize);
fs.readSync(fd, cd, 0, cdSize, cdOff);
const want = new Map(names.map(n => [n.toLowerCase(), n]));
const kept = [], dropped = new Map();
for (let p = 0, i = 0; i < total; i++) {
  if (cd.readUInt32LE(p) !== 0x02014b50) throw new Error('bad central record ' + i);
  const n = cd.readUInt16LE(p + 28), m = cd.readUInt16LE(p + 30), k = cd.readUInt16LE(p + 32), len = 46 + n + m + k;
  const name = cd.toString('latin1', p + 46, p + 46 + n);
  const rec = cd.subarray(p, p + len);
  if (want.has(name.toLowerCase())) dropped.set(name.toLowerCase(), { name, rec }); else kept.push(rec);
  p += len;
}
const missing = [...want.keys()].filter(n => !dropped.has(n));
if (missing.length && !has('--add')) throw new Error('not in the pak (use --add for new files): ' + missing.join(', '));
// --add: a name that is not in the pak yet becomes a new entry (a file added to the loose tree after the deploy)
for (const n of missing) dropped.set(n, { name: want.get(n), rec: null, added: true });
const totalNew = total + missing.length;
if (totalNew >= 0xFFFF) throw new Error('too many entries for this tool (zip64 needed)');

// ---- build the new entries (stripped text, deflated, same entry name as before)
const dosTime = d => ((d.getFullYear() - 1980) << 25 | (d.getMonth() + 1) << 21 | d.getDate() << 16 | d.getHours() << 11 | d.getMinutes() << 5 | d.getSeconds() >> 1) >>> 0;
const now = dosTime(new Date());
const parts = [], recs = [];
let off = cdOff, report = [];
for (const [low, d] of dropped) {
  const file = path.join(src, 'resource', want.get(low));
  const raw = fs.readFileSync(file);
  const kind = strip.kindOf(want.get(low));
  const r = kind ? strip.stripBuffer(raw, kind, { trailing: !has('--no-trailing') }) : { changed: false, reason: 'not a stripped type' };
  const data = r.changed ? r.out : raw;
  report.push(`  ${d.name}: ${raw.length} -> ${data.length} bytes${r.changed ? '' : ' (kept as it is: ' + r.reason + ')'}`);
  const comp = zlib.deflateRawSync(data, { level: 9 }), crc = zlib.crc32(data) >>> 0, nameBuf = Buffer.from(d.name, 'latin1');
  const lh = Buffer.alloc(30);
  lh.writeUInt32LE(0x04034b50, 0); lh.writeUInt16LE(20, 4); lh.writeUInt16LE(0, 6); lh.writeUInt16LE(8, 8);
  lh.writeUInt32LE(now, 10); lh.writeUInt32LE(crc, 14); lh.writeUInt32LE(comp.length, 18); lh.writeUInt32LE(data.length, 22);
  lh.writeUInt16LE(nameBuf.length, 26); lh.writeUInt16LE(0, 28);
  const ch = Buffer.alloc(46);
  ch.writeUInt32LE(0x02014b50, 0); ch.writeUInt16LE(20, 4); ch.writeUInt16LE(20, 6); ch.writeUInt16LE(0, 8); ch.writeUInt16LE(8, 10);
  ch.writeUInt32LE(now, 12); ch.writeUInt32LE(crc, 16); ch.writeUInt32LE(comp.length, 20); ch.writeUInt32LE(data.length, 24);
  ch.writeUInt16LE(nameBuf.length, 28); ch.writeUInt32LE(off, 42);
  parts.push(lh, nameBuf, comp); recs.push(ch, nameBuf);
  off += 30 + nameBuf.length + comp.length;
}
const newCd = Buffer.concat([...kept, ...recs]);
const end = Buffer.alloc(22);
end.writeUInt32LE(0x06054b50, 0); end.writeUInt16LE(totalNew, 8); end.writeUInt16LE(totalNew, 10);
end.writeUInt32LE(newCd.length, 12); end.writeUInt32LE(off, 16);
const out = Buffer.concat([...parts, newCd, end]);

console.log(`pakpatch: ${pakFile}`);
console.log(`  ${total} entries, ${dropped.size} replaced; pak ${size} -> ${cdOff + out.length} bytes`);
console.log(report.join('\n'));
if (!has('--write')) { console.log('  dry run: nothing written (add --write)'); fs.closeSync(fd); process.exit(0); }

// ---- backup, write, check
fs.mkdirSync(backupDir, { recursive: true });
const bak = path.join(backupDir, path.basename(pakFile));
fs.copyFileSync(pakFile, bak);
console.log(`  backup of the old pak -> ${bak}`);
fs.writeSync(fd, out, 0, out.length, cdOff);
fs.ftruncateSync(fd, cdOff + out.length);
fs.closeSync(fd);
const list = pak.list(pakFile);
if (list.filter(x => !x.name.endsWith('/')).length !== totalNew && list.length !== totalNew) throw new Error('entry count changed: ' + list.length);
let bad = 0;
for (const [low] of dropped) {
  const ent = list.find(x => x.name.toLowerCase() === low);
  const got = pak.read(list, ent);
  const raw = fs.readFileSync(path.join(src, 'resource', want.get(low)));
  const kind = strip.kindOf(want.get(low));
  const r = kind ? strip.stripBuffer(raw, kind, { trailing: !has('--no-trailing') }) : { changed: false };
  if (Buffer.compare(got, r.changed ? r.out : raw) !== 0) { bad++; console.log('  MISMATCH ' + ent.name); }
}
// a few untouched entries still read
for (const i of [0, Math.floor(total / 2), kept.length - 1]) pak.read(list, list[i]);
console.log(bad ? `  FAILED: ${bad} entries differ; restore the backup` : `  OK: ${dropped.size} entries read back equal, ${list.length} entries listed`);
process.exit(bad ? 1 : 0);

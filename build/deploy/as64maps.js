// as64maps.js - puts the maps of AS64's mode High Command into one pak of the package: as64/resource/map.pak.
//
// The packer makes paks of resource/ only and leaves as64/ loose. The High Command maps are copies of maps with new ground
// (tests/conquest/high_command_maps.md): about 2 GB loose, about a quarter of that in a pak. AS64 reads as64/resource/*.pak
// as it reads resource/*.pak, and the original game never opens as64/. A pak is a zip.
//
//   packMaps(pkgDir)          moves as64/resource/map/** of the package into the pak; { files, raw, size }
//   node build/deploy/as64maps.js --check <file.pak> <as64/resource folder>    every entry equals its loose file
'use strict';
const fs = require('fs'), path = require('path'), zlib = require('zlib');
const FOLDER = 'as64/resource/', PAK = FOLDER + 'map.pak';
const isMap = r => r.toLowerCase().startsWith(FOLDER + 'map/');

function walk(dir, rel = '') {
  const out = [];
  for (const e of fs.readdirSync(dir, { withFileTypes: true }).sort((a, b) => (a.name < b.name ? -1 : 1))) {
    const r = rel ? rel + '/' + e.name : e.name;
    if (e.isDirectory()) out.push(...walk(path.join(dir, e.name), r)); else out.push(r);
  }
  return out;
}

function packMaps(pkgDir) {
  const root = path.join(pkgDir, FOLDER), maps = path.join(root, 'map'), pak = path.join(pkgDir, PAK);
  if (!fs.existsSync(maps)) return { files: 0, raw: 0, size: 0 };
  const names = walk(maps, 'map'), central = [], fd = fs.openSync(pak, 'wx');
  let at = 0, raw = 0;
  const write = b => { fs.writeSync(fd, b); at += b.length; };
  for (const name of names) {
    const data = fs.readFileSync(path.join(root, name)), packed = zlib.deflateRawSync(data, { level: 9 });
    const stored = packed.length >= data.length, body = stored ? data : packed, title = Buffer.from(name, 'latin1');
    const head = Buffer.alloc(30);
    head.writeUInt32LE(0x04034b50, 0); head.writeUInt16LE(20, 4); head.writeUInt16LE(stored ? 0 : 8, 8);
    head.writeUInt16LE(0x21, 12);                                            // 1980-01-01: the same maps make the same pak
    head.writeUInt32LE(zlib.crc32(data), 14); head.writeUInt32LE(body.length, 18); head.writeUInt32LE(data.length, 22);
    head.writeUInt16LE(title.length, 26);
    const entry = Buffer.alloc(46);
    entry.writeUInt32LE(0x02014b50, 0); entry.writeUInt16LE(20, 4); head.copy(entry, 6, 4, 30); entry.writeUInt32LE(at, 42);
    central.push(entry, title);
    write(head); write(title); write(body);
    raw += data.length;
  }
  const start = at, list = Buffer.concat(central), end = Buffer.alloc(22);
  if (start + list.length >= 0xFFFFFFFF || names.length >= 0xFFFF) throw new Error('as64/resource/map.pak would need zip64');
  write(list);
  end.writeUInt32LE(0x06054b50, 0); end.writeUInt16LE(names.length, 8); end.writeUInt16LE(names.length, 10);
  end.writeUInt32LE(list.length, 12); end.writeUInt32LE(start, 16);
  write(end);
  fs.closeSync(fd);
  const faults = check(pak, root);
  if (faults.length) throw new Error(PAK + ': ' + faults.slice(0, 5).join('; '));
  for (const name of names) fs.unlinkSync(path.join(root, name));            // the package's copies, never the source's
  (function empty(dir) { for (const e of fs.readdirSync(dir)) empty(path.join(dir, e)); fs.rmdirSync(dir); })(maps);
  return { files: names.length, raw, size: at };
}

// The faults: an entry that is missing, too many, or not the same as the loose file, byte for byte.
function check(pak, root) {
  const fd = fs.openSync(pak, 'r'), size = fs.fstatSync(fd).size, faults = [], left = new Set(walk(path.join(root, 'map'), 'map'));
  const read = (n, from) => { const b = Buffer.alloc(n); fs.readSync(fd, b, 0, n, from); return b; };
  const end = read(22, size - 22), count = end.readUInt16LE(10), list = read(end.readUInt32LE(12), end.readUInt32LE(16));
  for (let p = 0, i = 0; i < count; i++) {
    const n = list.readUInt16LE(p + 28), name = list.toString('latin1', p + 46, p + 46 + n), at = list.readUInt32LE(p + 42);
    const body = read(list.readUInt32LE(p + 20), at + 30 + n), data = list.readUInt16LE(p + 10) ? zlib.inflateRawSync(body) : body;
    if (!left.delete(name)) faults.push('not in the source: ' + name);
    else if (data.compare(fs.readFileSync(path.join(root, name))) !== 0) faults.push('differs: ' + name);
    p += 46 + n;
  }
  for (const name of left) faults.push('missing: ' + name);
  fs.closeSync(fd);
  return faults;
}

module.exports = { packMaps, check, isMap, PAK };
if (require.main === module) {
  const [flag, pak, root] = process.argv.slice(2);
  if (flag !== '--check' || !root) { console.error('usage: see the header of this file'); process.exit(2); }
  const faults = check(pak, root);
  console.log(faults.length ? faults.join('\n') : 'every map file is in the pak, byte for byte');
  process.exit(faults.length ? 1 : 0);
}

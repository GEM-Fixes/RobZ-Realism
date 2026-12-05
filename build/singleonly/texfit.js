// texfit.js - TexMod fit check of the single-player missions (from the spmissions job texcheck.js, 2026-12-05)
//
// Engine rule [V code read: gem/render/eViewTexMod.cpp:114-168, gem/anim/eSkeletonTexMod.cpp:149]: a mission TexMod
// variant must be one of the "<texture>#<variant>" pictures of the unit model textures, else the default skin shows.
// Use: require("./texfit").run() -> { rows (st OK / VARIANT_UNDEFINED / ...), look(unit), skinOfBreed(breed) }
'use strict';
const T = 'C:/dev/as64/src/tools/';
const vfs = require(T + 'lib/vfs');
const GAME = 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2';
const MOD = 'E:/RobZ Realism/robz realism mod 1.31.0';
function run() {
const v = vfs.build({ gameDir: GAME, modDirs: [MOD], exe: 'as64' });
const F = v.files;
const read = k => { const r = F.get(k); return r ? vfs.readRec(r).toString('latin1') : ''; };
const lc = s => s.toLowerCase(), dirOf = k => k.slice(0, k.lastIndexOf('/')), stemOf = k => k.slice(k.lastIndexOf('/') + 1).replace(/\.[^.]+$/, '');
const IMG = ['.dds', '.tga', '.bmp', '.png', '.jpg'];
// pictures by base stem (part before #)
const imgByBase = new Map(), defByName = new Map(), mtlByDir = new Map();
for (const k of F.keys()) if (k.endsWith('.mtl')) { const d = k.slice(0, k.lastIndexOf('/')); if (!mtlByDir.has(d)) mtlByDir.set(d, []); mtlByDir.get(d).push(k); }
for (const k of F.keys()) {
  const e = k.slice(k.lastIndexOf('.'));
  if (IMG.includes(e)) { const b = stemOf(k).split('#')[0]; if (!imgByBase.has(b)) imgByBase.set(b, []); imgByBase.get(b).push(k); }
  else if (e === '.def' && k.startsWith('resource/entity/')) { const n = stemOf(k); if (!defByName.has(n)) defByName.set(n, []); defByName.get(n).push(k); }
}
const cand = (ref, base) => { const r = lc(ref.replace(/\\/g, '/')).replace(/^\/+/, '').replace(/^\$\//, ''); return [base + '/' + r, 'resource/entity/' + r, 'resource/' + r]; };
const resolve = (ref, base) => cand(ref, base).find(k => F.has(k)) || null;
const strs = (t, re) => { const s = t.replace(/[^\x20-\x7e\t\r\n]/g, '\n'); const o = new Set(); let m; while ((m = re.exec(s))) o.add(m[1]); return [...o]; };
const cache = new Map();
// unit -> { def, textures: Map(stem -> Set(variants)), all: Set(variants) } or null
function look(name) {
  if (cache.has(name)) return cache.get(name);
  const defs = defByName.get(lc(name)) || []; let out = null;
  if (defs.length) {
    const def = defs[0], dir = dirOf(def), dt = read(def);
    const mdls = new Set(); for (const r of strs(dt, /"([^"\\]+\.mdl)"/gi)) { const k = resolve(r, dir); if (k) mdls.add(k); }
    if (!mdls.size) for (const k of F.keys()) if (k.startsWith(dir + '/') && k.endsWith('.mdl') && !k.slice(dir.length + 1).includes('/')) mdls.add(k);
    // inherited defs ({from} / include) may carry the extension
    const mtls = new Set(), plys = new Set();
    for (const mk of mdls) for (const r of strs(read(mk), /"([^"\n]+\.(?:ply|mtl))"/gi)) { const k = resolve(r, dirOf(mk)); if (!k) continue; (k.endsWith('.ply') ? plys : mtls).add(k); }
    // every material in the def folder and the model folders too (models that come by include / from, or name meshes
    // without the .mtl ending, were missed otherwise)
    const dirs = new Set([dir, ...[...mdls].map(dirOf)]);
    for (const k of mtlByDir.get(dir) || []) mtls.add(k);
    for (const d of dirs) for (const k of mtlByDir.get(d) || []) mtls.add(k);
    for (const pk of plys) { const b = F.get(pk) ? vfs.readRec(F.get(pk)).toString('latin1') : ''; for (const r of strs(b, /([\w$#()./\\ -]+\.mtl)/gi)) { const k = resolve(r.trim(), dirOf(pk)); if (k) mtls.add(k); } }
    const textures = new Map(), all = new Set();
    // a mesh may name its texture inline (no .mtl): any string in the .ply that is a picture stem in the mesh folder or on its path
    for (const pk of plys) {
      const b = F.get(pk) ? vfs.readRec(F.get(pk)).toString('latin1') : '';
      for (const tok of strs(b, /([\w$#()./\\ -]{3,})/g)) {
        const ref = lc(tok.trim()).replace(/^\$\//, '').replace(/^\/+/, '').replace(/\.(dds|tga)$/, ''), tail = ref.split('/').pop();
        const list = (imgByBase.get(tail) || []).filter(k => dirOf(k) === dirOf(pk) || k.indexOf('/' + ref + '.') >= 0 || k.indexOf('/' + ref + '#') >= 0);
        if (!list.length) continue;
        const vs = textures.get(tail) || new Set();
        for (const k of list) { const s = stemOf(k); if (s.includes('#')) { const vn = s.split('#')[1].replace(/\$$/, ''); vs.add(vn); all.add(vn); } }
        textures.set(tail, vs);
      }
    }
    for (const mk of mtls) {
      const t = read(mk); let m; const rx = /\{\s*(?:diffuse\d?|bump|specular|mask|envmap|lightmap|glow|height)\s+"([^"]+)"/gi;
      while ((m = rx.exec(t))) {
        const ref = lc(m[1]).replace(/^\$\//, '').replace(/^\/+/, ''), tail = ref.split('/').pop().replace(/#.*$/, '');
        const list = (imgByBase.get(tail) || []).filter(k => k.indexOf('/' + ref.replace(/#.*$/, '') + '.') >= 0 || k.indexOf('/' + ref.replace(/#.*$/, '') + '#') >= 0 || dirOf(k) === dirOf(mk));
        const vs = textures.get(tail) || new Set();
        for (const k of list) { const s = stemOf(k); if (s.includes('#')) { const vn = s.split('#')[1].replace(/\$$/, ''); vs.add(vn); all.add(vn); } }
        textures.set(tail, vs);
      }
    }
    out = { def, mdls: [...mdls], textures, all };
  }
  cache.set(name, out); return out;
}
function skinOfBreed(breed, seen = new Set()) {
  const k = 'resource/set/breed/' + breed + '.set'; if (seen.has(k)) return null; seen.add(k);
  const t = read(k); if (!t) return null;
  let m = /skin\(([^)\s]+)\)/.exec(t) || /\{skin\s+"([^"]+)"/i.exec(t);
  if (m) return m[1];
  for (const im of t.matchAll(/\(include\s+"\/?set\/breed\/([^"]+)\.(set|inc)"/g)) {
    if (/breed_macros/.test(im[1])) continue;
    if (im[2] === 'set') { const s = skinOfBreed(im[1], seen); if (s) return s; continue; }
    const it = read('resource/set/breed/' + im[1] + '.inc'); const mm = /skin\(([^)\s]+)\)/.exec(it) || /\{skin\s+"([^"]+)"/i.exec(it); if (mm) return mm[1];
  }
  return null;
}
const rows = [];
for (const [k, r] of F) {
  if (!/^resource\/map\/single\/.*\.mi$/.test(k)) continue;
  const mis = k.split('/').slice(-2, -1)[0];
  const L = vfs.readRec(r).toString('latin1').split('\n');
  let depth = 0, blk = null;
  for (let i = 0; i < L.length; i++) {
    const s = L[i]; let m;
    if (depth === 1 && (m = /^\t\{(Entity|Human)\s+"([^"]*)"/.exec(s))) blk = { kind: m[1], name: m[2], ln: i + 1, skin: null, id: (/(0x[0-9a-f]+)/.exec(s) || [])[1] || null };
    else if (depth === 1 && /^\t\{/.test(s)) blk = null;
    if (blk && depth === 2 && (m = /\{Skin\s+"([^"]*)"/.exec(s))) blk.skin = m[1];
    if (blk && depth === 2 && /^\s*\{TexMod\b/.test(s)) {
      // gather the TexMod block text (may span lines)
      let txt = '', d = 0, j = i;
      // \r first (job spremain): . stops at \r, so a comment on a CRLF line was not stripped
      for (; j < L.length; j++) { const x = L[j].replace(/\r$/, '').replace(/;.*$/, ''); txt += x + '\n'; for (const c of x) { if (c === '{') d++; else if (c === '}') d--; } if (d <= 0) break; }
      const vm = /\{TexMod\s+"([^"]*)"/.exec(txt);
      const entries = [...txt.matchAll(/\{\s*"([^"]+)"\s+"([^"]+)"\s*\}/g)].map(x => ({ tex: x[1], var: x[2] }));
      const dm = /\{\s*default\s+"([^"]+)"/.exec(txt);
      rows.push({ id: blk.id, file: k, mis, ln: i + 1, endLn: j + 1, blockLn: blk.ln, kind: blk.kind, name: blk.name, skin: blk.skin, variant: vm ? vm[1] : null, def: dm ? dm[1] : null, entries });
    }
    for (const c of s.replace(/\r$/, '').replace(/;.*$/, '')) { if (c === '{') depth++; else if (c === '}') depth--; }
  }
}
for (const x of rows) {
  const unit = x.kind === 'Entity' ? x.name : (x.skin || skinOfBreed(x.name));
  x.unit = unit;
  const u = unit ? look(unit) : null;
  if (!u) { x.st = 'UNIT_UNRESOLVED'; continue; }
  const bad = [];
  if (x.variant && !u.all.has(lc(x.variant)) && !u.all.has(x.variant)) bad.push('VARIANT_UNDEFINED');
  for (const e of x.entries) {
    const stem = lc(e.tex).split('/').pop().replace(/_xx?$/, '');
    const vs = u.textures.get(stem);
    // 2026-12-05 (job spremain, owner: "Fix the remaining mission issues"): an entry for a worn equipment texture
    // (helmet, cap: entity/inventory/-equipment) is not on the skin model but on the item the soldier wears; it fits
    // when that picture with the variant exists (reader gap before: such lines read as TEXTURE_UNUSED)
    const equip = /\/inventory\/-equipment\//i.test(e.tex) && (imgByBase.get(stem) || []).some(k => lc(stemOf(k)) === stem + '#' + lc(e.var));
    if (!vs && equip) e.st = 'OK_EQUIP';
    else if (!vs) { e.st = 'TEXTURE_UNUSED'; bad.push('ENTRY_TEXTURE_UNUSED'); }
    else if (!vs.has(lc(e.var))) { e.st = 'VARIANT_FILE_MISSING'; bad.push('ENTRY_VARIANT_MISSING'); }
    else e.st = 'OK';
  }
  x.st = bad.length ? [...new Set(bad)].join('+') : 'OK';
  x.have = [...u.all].sort().join(',');
}
return { rows, look, skinOfBreed };
}
module.exports = { run };

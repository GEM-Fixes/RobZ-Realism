#!/usr/bin/env node
// =====================================================================================================================
// audit.js : job wreckplates (2026-12-05), read only. What a shot meets on every bullet volume of every entity def.
// Owner 2026-12-05: "Some wreck or look like wreck entities like the truck on medvedovka would bounce shots. Is that
// fixed now?" then "check other issues like this".
//
// Based on the wave 23 sweep reader (E:/arsenal-tmp/wave23/sweepfix/scripts/sweepx.js). Reads the mod loose tree
// first, then extracted base game files (construction, flora, landscape, properties, set: wave23/sweep/van;
// -vehicle: wave23/wreckplates/van, made by E:/arsenal-tmp/wave23/wreckplates/ex.js from the base entity paks).
// Expands includes and defines, merges volumes and armour areas the way the engine does:
//   eGameEntityArmor.cpp GetThickness :89   ray cast area -> path x steelEquivalent x 1000; else the area side
//                                           figure if not 0; else the volume own side figure
//   eGameEntityArmor.cpp GetArea      :477  first area in definition order whose patterns match the volume NAME;
//                                           an area with no {volumes} pattern covers every volume
//   eGameEntityArmor.cpp eAreas::Read :310  a {setting} of a name already read adds to that area
//   eGameEntityVolumes.cpp :61              entity material = first props word of flesh steel wood concrete sand
//                                           ice straw, else the engine default (steelEquivalent 1, no ricochet)
// Ray readings are estimates from the model shape (sweep method: median path of horizontal and vertical rays).
//
// Usage:  node audit.js [out dir]      (default E:/arsenal-tmp/wave23/wreckplates/out)
// Writes: <out>/vols.tsv   one row per bullet volume: def, volume, shape, material, mode, own figures by side
//                          (front rear left right top bottom), main reading, highest side reading
//         <out>/defs.json  one row per def (props, material, areas, model, volumes)
// =====================================================================================================================
const fs = require('fs'), p = require('path');
const MOD = 'E:/RobZ Realism/robz realism mod 1.31.0/resource';
const VANS = ['E:/arsenal-tmp/wave23/sweep/van', 'E:/arsenal-tmp/wave23/wreckplates/van'];
const VAN = VANS[0];
const OUT = process.argv[2] || 'E:/arsenal-tmp/wave23/wreckplates/out';
fs.mkdirSync(OUT, { recursive: true });
// steelEquivalent per material, mod set/material.set as of 2026-12-05 (flesh 0.001 since 2026-12-03)
const SE = { steel: 0.3, concrete: 0.07, wood: 0.015, straw: 0.003, sand: 0.03, ice: 0.02, rock: 0.06, ground: 0.02,
  fabric: 0.001, glass: 0.001, misc: 0.01, flesh: 0.001, water: 1, underwater: 1, steelball: 1, dummy: 1 };
const SIDES = ['front', 'rear', 'left', 'right', 'top', 'bottom'];
const PROPMAT = ['flesh', 'steel', 'wood', 'concrete', 'sand', 'ice', 'straw'];

// ---------- virtual file system: mod first ----------
const exists = f => { try { return fs.statSync(f).isFile(); } catch { return false; } };
function resolve(vpath) { // vpath: resource relative, forward slashes
  const v = vpath.replace(/\\/g, '/').replace(/^\/+/, '');
  if (exists(MOD + '/' + v)) return { file: MOD + '/' + v, v, mod: true };
  for (const VR of VANS) if (exists(VR + '/' + v)) return { file: VR + '/' + v, v, mod: false };
  // case-insensitive fallback (dir listing)
  for (const root of [MOD, ...VANS]) {
    let cur = root, ok = true;
    for (const part of v.split('/')) {
      let names; try { names = fs.readdirSync(cur); } catch { ok = false; break; }
      const hit = names.find(n => n.toLowerCase() === part.toLowerCase()); if (!hit) { ok = false; break; }
      cur += '/' + hit;
    }
    if (ok && exists(cur)) return { file: cur, v, mod: root === MOD };
  }
  return null;
}
const join = (dirV, rel) => rel.startsWith('/') ? rel.slice(1) : p.posix.normalize(dirV + '/' + rel.replace(/\\/g, '/'));

// ---------- tokenizer ----------
const tokCache = new Map();
function tokenize(text) {
  const t = []; let i = 0; const n = text.length;
  while (i < n) {
    const c = text[i];
    if (c === ';') { while (i < n && text[i] !== '\n') i++; continue; }
    if (c <= ' ') { i++; continue; }
    if ('{}()'.includes(c)) { t.push({ k: c }); i++; continue; }
    if (c === '"') { let j = i + 1; while (j < n && text[j] !== '"') j++; t.push({ k: 's', v: text.slice(i + 1, j) }); i = j + 1; continue; }
    let j = i; while (j < n && !(text[j] <= ' ' || '{}()";'.includes(text[j]))) j++;
    t.push({ k: 'w', v: text.slice(i, j) }); i = j;
  }
  return t;
}
function fileTokens(r) {
  if (!tokCache.has(r.file)) tokCache.set(r.file, tokenize(fs.readFileSync(r.file, 'latin1')));
  return tokCache.get(r.file);
}
// ---------- macro expansion ----------
function matchParen(t, i) { let d = 0; for (let j = i; j < t.length; j++) { if (t[j].k === '(') d++; else if (t[j].k === ')') { d--; if (!d) return j; } } return t.length - 1; }
function parseArgs(t) { // tokens between name and ')'
  const pos = [], named = {}; let i = 0;
  while (i < t.length) {
    const x = t[i];
    if (x.k === 'w' && /^args$/i.test(x.v)) {
      i++;
      if (t[i] && t[i].k === '(') { const e = matchParen(t, i); for (let j = i + 1; j < e; j++) pos.push(t[j]); i = e + 1; }
      else while (i < t.length && (t[i].k === 's' || t[i].k === 'w') && !(t[i + 1] && t[i + 1].k === '(')) pos.push(t[i++]);
      continue;
    }
    if (x.k === 'w' && t[i + 1] && t[i + 1].k === '(') { const e = matchParen(t, i + 1); named[x.v.toLowerCase()] = t.slice(i + 2, e); i = e + 1; continue; }
    if (x.k === 's' || x.k === 'w') pos.push(x);
    i++;
  }
  return { pos, named };
}
function subst(body, a) {
  const out = [];
  for (const x of body) {
    if ((x.k === 's' || x.k === 'w') && x.v.includes('%')) {
      // whole token = %name and arg is multi-token -> splice
      const m = /^%([a-z_0-9]+)$/i.exec(x.v);
      if (m && x.k === 'w') {
        const key = m[1].toLowerCase(); const val = /^\d+$/.test(key) ? (a.pos[+key] ? [a.pos[+key]] : null) : a.named[key];
        if (val) { out.push(...val); continue; }
      }
      const v = x.v.replace(/%([a-z_0-9]+)/gi, (all, k) => {
        k = k.toLowerCase(); const val = /^\d+$/.test(k) ? (a.pos[+k] ? [a.pos[+k]] : null) : a.named[k];
        return val ? val.map(y => y.v ?? '').join(' ') : all;
      });
      out.push({ k: x.k, v });
    } else out.push(x);
  }
  return out;
}
function expand(t, ctx, dirV, depth = 0) {
  const out = [];
  if (depth > 40) { ctx.notes.add('deep'); return out; }
  for (let i = 0; i < t.length; i++) {
    const x = t[i];
    if (x.k === '(') {
      const e = matchParen(t, i), h = t[i + 1];
      if (h && h.k === 'w' && /^define$/i.test(h.v) && t[i + 2] && t[i + 2].k === 's') { ctx.defs.set(t[i + 2].v.toLowerCase(), t.slice(i + 3, e)); i = e; continue; }
      if (h && h.k === 'w' && /^include$/i.test(h.v) && t[i + 2] && t[i + 2].k === 's') {
        const v = join(dirV, t[i + 2].v), r = resolve(v);
        if (!r) { ctx.notes.add('missing include ' + t[i + 2].v); i = e; continue; }
        ctx.files.add((r.mod ? 'MOD:' : 'van:') + r.v);
        const a = parseArgs(t.slice(i + 3, e));
        const body = subst(fileTokens(r), a);
        out.push(...expand(body, ctx, p.posix.dirname(r.v), depth + 1)); i = e; continue;
      }
      if (h && h.k === 's') {
        const name = h.v.toLowerCase(), body = ctx.defs.get(name);
        if (!body) { ctx.notes.add('undefined macro ' + h.v); i = e; continue; }
        ctx.macros.push(name);
        const a = parseArgs(t.slice(i + 2, e));
        out.push(...expand(subst(body, a), ctx, dirV, depth + 1)); i = e; continue;
      }
      // expression or unknown: keep as literal tokens
      out.push(x); continue;
    }
    out.push(x);
  }
  return out;
}
// ---------- tree ----------
function tree(t) { // -> root node {key:'', items:[]}; item = token or node {key, items}
  const root = { key: '', items: [] }, st = [root];
  for (let i = 0; i < t.length; i++) {
    const x = t[i];
    if (x.k === '{') { const nx = t[i + 1]; const node = { key: nx && (nx.k === 'w' || nx.k === 's') ? nx.v.toLowerCase() : '', items: [] }; if (nx && (nx.k === 'w' || nx.k === 's')) i++; st[st.length - 1].items.push(node); st.push(node); }
    else if (x.k === '}') { if (st.length > 1) st.pop(); }
    else st[st.length - 1].items.push(x);
  }
  return root;
}
const kids = (n, key) => n.items.filter(y => y.key === key);
const vals = n => n.items.filter(y => y.k === 's' || y.k === 'w').map(y => y.v);
function walk(n, f, path = []) { for (const y of n.items) if (y.items) { f(y, path); walk(y, f, path.concat(y)); } }

// ---------- volume settings from an entity tree ----------
function readAble(n, able) {
  for (const y of n.items) {
    if (y.k === 'w' && /^clear$/i.test(y.v)) { able.clear(); continue; }
    if (y.items) { const v = vals(y); const on = v.length ? +v[0] !== 0 : true; if (on) able.add(y.key); else able.delete(y.key); }
  }
}
function readVolumeBlock(y, o) { // y = node key 'volume'; o = merged record
  for (const z of y.items) {
    if (!z.items) continue;
    if (z.key === 'thickness') { // engine: one figure sets all six sides, then a sub-block per side (VolumeGeneric :128)
      const nums = vals(z).filter(s => /^[-\d.]+$/.test(s));
      if (!o.sides) o.sides = [0, 0, 0, 0, 0, 0];
      if (nums.length) o.sides = o.sides.map(() => +nums[0]);
      for (const s of z.items.filter(q => q.items)) { const k = SIDES.indexOf(s.key); if (k >= 0) o.sides[k] = +vals(s)[0]; }
      o.th = o.sides[0];
    }
    else if (z.key === 'material') o.mat = (vals(z)[0] || '').toLowerCase();
    else if (z.key === 'able') { if (!o.able) o.able = new Set(['visible', 'bullet', 'throwing', 'obstacle', 'contact', 'contact_ground', 'blast', 'select']); readAble(z, o.able); }
    else if (z.key === 'disabled') o.disabled = true;
    else if (z.key === 'tags') o.tags = vals(z);
    else if (['box', 'cylinder', 'sphere', 'polyhedron'].includes(z.key)) o.shape = { k: z.key, v: vals(z) };
    else if (z.key === 'matrix34') o.mx = vals(z).map(Number);
    else if (z.key === 'bone') o.bone = vals(z)[0];
  }
  if (y.items.some(z => z.k === 'w' && /^disabled$/i.test(z.v))) o.disabled = true;
}
function entityInfo(root) {
  const info = { props: new Set(), defmat: null, vols: new Map(), areas: [], ext: [] };
  walk(root, (y, path) => {
    const parentKey = path.length ? path[path.length - 1].key : '';
    if (y.key === 'props' ) vals(y).forEach(s => info.props.add(s.toLowerCase()));
    else if (y.key === 'extension' && !['extender'].includes(parentKey)) info.ext.push(vals(y)[0]);
    else if (y.key === 'volume' && !['volume'].includes(parentKey)) {
      const v = vals(y);
      if (v[0] && /^defaultmaterial$/i.test(v[0])) { info.defmat = (v[1] || '').toLowerCase(); return; }
      const name = y.items.find(z => z.k === 's' || z.k === 'w'); if (!name) return;
      const key = name.v.toLowerCase(); if (!info.vols.has(key)) info.vols.set(key, { name: name.v });
      readVolumeBlock(y, info.vols.get(key));
    } else if (y.key === 'armor') {
      for (const s of kids(y, 'setting')) {
        const nm = (vals(s)[0] || '').toLowerCase(); let a = info.areas.find(q => q.name === nm);
        if (!a) { a = { name: nm, pats: [], ray: false, th: 0, sides: [0, 0, 0, 0] }; info.areas.push(a); }
        for (const z of s.items.filter(q => q.items)) {
          if (z.key === 'ray_cast_thickness') { const v = vals(z); a.ray = v.length ? +v[0] !== 0 : true; }
          else if (z.key === 'volumes') a.pats.push(...vals(z));
          else if (z.key === 'thickness') { // front side rear top: 1 = all, 2 = front + rest, 4 = each (Armor :432)
            const n = vals(z).filter(s => /^[-\d.]+$/.test(s)).map(Number);
            if (n.length === 1) a.sides = [n[0], n[0], n[0], n[0]];
            else if (n.length === 2 || n.length === 3) a.sides = [n[0], n[1], n[1], n[1]];
            else if (n.length >= 4) a.sides = n.slice(0, 4);
            a.th = Math.max(...a.sides);
          }
        }
      }
    }
  });
  return info;
}
// ---------- model ----------
const I3 = [1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0];
function mul(a, b) { // row-vector: p*A then *B  -> C = A*B (3x3) , t = tA*B + tB
  const r = new Array(12);
  for (let i = 0; i < 3; i++) for (let j = 0; j < 3; j++) r[i * 3 + j] = a[i * 3] * b[j] + a[i * 3 + 1] * b[3 + j] + a[i * 3 + 2] * b[6 + j];
  for (let j = 0; j < 3; j++) r[9 + j] = a[9] * b[j] + a[10] * b[3 + j] + a[11] * b[6 + j] + b[9 + j];
  return r;
}
const app = (m, q) => [0, 1, 2].map(j => q[0] * m[j] + q[1] * m[3 + j] + q[2] * m[6 + j] + m[9 + j]);
function readMesh(file) {
  const b = fs.readFileSync(file); if (b.toString('latin1', 0, 4) !== 'EVLM') return null;
  let o = 4, v = [], ix = [];
  while (o + 8 <= b.length) { const id = b.toString('latin1', o, o + 4), n = b.readInt32LE(o + 4); o += 8;
    if (id === 'VERT') { for (let i = 0; i < n; i++) v.push([b.readFloatLE(o + i * 12), b.readFloatLE(o + i * 12 + 4), b.readFloatLE(o + i * 12 + 8)]); o += n * 12; }
    else if (id === 'INDX') { for (let i = 0; i < n; i++) ix.push(b.readUInt16LE(o + i * 2)); o += n * 2; }
    else if (id === 'SIDE') o += n; else break; }
  return { v, ix };
}
function rayPath(tris, O, D) { // sum of inside segments (engine pairs crossings)
  const ts = [];
  for (const [a, b, c] of tris) {
    const e1 = [b[0]-a[0], b[1]-a[1], b[2]-a[2]], e2 = [c[0]-a[0], c[1]-a[1], c[2]-a[2]];
    const pv = [D[1]*e2[2]-D[2]*e2[1], D[2]*e2[0]-D[0]*e2[2], D[0]*e2[1]-D[1]*e2[0]];
    const det = e1[0]*pv[0]+e1[1]*pv[1]+e1[2]*pv[2]; if (Math.abs(det) < 1e-12) continue;
    const tv = [O[0]-a[0], O[1]-a[1], O[2]-a[2]]; const u = (tv[0]*pv[0]+tv[1]*pv[1]+tv[2]*pv[2]) / det; if (u < 0 || u > 1) continue;
    const qv = [tv[1]*e1[2]-tv[2]*e1[1], tv[2]*e1[0]-tv[0]*e1[2], tv[0]*e1[1]-tv[1]*e1[0]];
    const w = (D[0]*qv[0]+D[1]*qv[1]+D[2]*qv[2]) / det; if (w < 0 || u + w > 1) continue;
    ts.push((e2[0]*qv[0]+e2[1]*qv[1]+e2[2]*qv[2]) / det);
  }
  ts.sort((x, y) => x - y); const u = []; for (const t of ts) if (!u.length || t - u[u.length - 1] > 1e-3) u.push(t);
  let L = 0; for (let i = 0; i + 1 < u.length; i += 2) L += u[i + 1] - u[i]; return u.length ? L : null;
}
const med = a => { const s = a.slice().sort((x, y) => x - y); return s[Math.floor(s.length / 2)]; };
function traced(tris) { // -> [hThin, hThick, vertical] in m (medians over hitting rays)
  const P = tris.flat(); let lo = [1e9,1e9,1e9], hi = [-1e9,-1e9,-1e9]; for (const q of P) for (let j = 0; j < 3; j++) { lo[j] = Math.min(lo[j], q[j]); hi[j] = Math.max(hi[j], q[j]); }
  const C = [0,1,2].map(j => (lo[j]+hi[j])/2), R = Math.hypot(hi[0]-lo[0], hi[1]-lo[1], hi[2]-lo[2]) + 1;
  let thin = 1e9, thick = 0;
  for (let a = 0; a < 180; a += 6) { const c = Math.cos(a*Math.PI/180) , s = Math.sin(a*Math.PI/180), D = [c, s, 0], Lat = [-s, c, 0];
    let l1 = 1e9, h1 = -1e9; for (const q of P) { const d = (q[0]-C[0])*Lat[0]+(q[1]-C[1])*Lat[1]; l1 = Math.min(l1, d); h1 = Math.max(h1, d); }
    const got = [];
    for (let i = 0; i < 9; i++) for (let k = 0; k < 5; k++) { const off = l1 + (h1-l1)*(0.05+0.9*i/8) + 0.0137, z = lo[2] + (hi[2]-lo[2])*(0.1+0.8*k/4) + 0.0091;
      const O = [C[0]+Lat[0]*off-D[0]*R, C[1]+Lat[1]*off-D[1]*R, z]; const L = rayPath(tris, O, D); if (L !== null && L > 0) got.push(L); }
    if (got.length) { const m = med(got); thin = Math.min(thin, m); thick = Math.max(thick, m); } }
  const gv = []; for (let i = 0; i < 7; i++) for (let k = 0; k < 7; k++) { const O = [lo[0]+(hi[0]-lo[0])*(0.07+0.86*i/6)+0.011, lo[1]+(hi[1]-lo[1])*(0.07+0.86*k/6)+0.007, hi[2]+R]; const L = rayPath(tris, O, [0,0,-1]); if (L) gv.push(L); }
  return [thin === 1e9 ? null : thin/20, thick/20, gv.length ? med(gv)/20 : null];
}
function readVol(file) {
  const b = fs.readFileSync(file); if (b.toString('latin1', 0, 8) !== 'EVLMVERT') return null;
  const n = b.readUInt32LE(8), v = [];
  for (let i = 0; i < n && 20 + i * 12 <= b.length; i++) v.push([b.readFloatLE(12 + i * 12), b.readFloatLE(16 + i * 12), b.readFloatLE(20 + i * 12)]);
  return v;
}
const mdlCache = new Map();
function model(r) {
  if (mdlCache.has(r.file)) return mdlCache.get(r.file);
  const root = tree(tokenize(fs.readFileSync(r.file, 'latin1')));
  const bones = new Map(), vols = [];
  const visit = (n, M) => {
    for (const y of n.items) {
      if (!y.items) continue;
      if (y.key === 'bone') {
        const nm = (vals(y)[0] || '').toLowerCase(); const mx = kids(y, 'matrix34')[0];
        const W = mx ? mul(vals(mx).map(Number), M) : M; bones.set(nm, W); visit(y, W);
      } else if (y.key === 'skeleton' || y.key === 'lod') visit(y, M);
      else if (y.key === 'volume') { const o = { name: vals(y)[0] }; readVolumeBlock(y, o); o.parentM = M; vols.push(o); }
    }
  };
  visit(root, I3);
  const res = { bones, vols, dirV: p.posix.dirname(r.v) };
  mdlCache.set(r.file, res); return res;
}
function shapePts(o, dirV) {
  const s = o.shape; if (!s) return { err: 'no shape' };
  const n = s.v.map(Number);
  if (s.k === 'box') { const h = [n[0] / 2, n[1] / 2, n[2] / 2], pts = []; for (const a of [-1, 1]) for (const b of [-1, 1]) for (const c of [-1, 1]) pts.push([a * h[0], b * h[1], c * h[2]]); return { pts, thin3: Math.min(n[0], n[1], n[2]) / 20, desc: 'box ' + n.slice(0, 3).map(x => (x / 20).toFixed(2)).join('x') }; }
  if (s.k === 'cylinder') { const pts = []; for (let a = 0; a < 360; a += 15) for (const z of [-n[1] / 2, n[1] / 2]) pts.push([n[0] * Math.cos(a * Math.PI / 180), n[0] * Math.sin(a * Math.PI / 180), z]); return { pts, desc: 'cyl r' + (n[0] / 20).toFixed(2) + ' h' + (n[1] / 20).toFixed(2) }; }
  if (s.k === 'sphere') { const pts = []; for (let a = 0; a < 360; a += 15) for (let b = -90; b <= 90; b += 15) pts.push([n[0] * Math.cos(a * Math.PI / 180) * Math.cos(b * Math.PI / 180), n[0] * Math.sin(a * Math.PI / 180) * Math.cos(b * Math.PI / 180), n[0] * Math.sin(b * Math.PI / 180)]); return { pts, desc: 'sph r' + (n[0] / 20).toFixed(2) }; }
  if (s.k === 'polyhedron') { const r = resolve(join(dirV, s.v[0])); if (!r) return { err: 'vol missing ' + s.v[0] }; const pts = readVol(r.file); const mesh = readMesh(r.file); return pts && pts.length ? { pts, mesh, desc: 'vol ' + s.v[0] } : { err: 'vol unreadable ' + s.v[0] }; }
  return { err: 'shape ' + s.k };
}
function widths(pts) {
  let hmin = 1e9, hmax = 0;
  for (let a = 0; a < 180; a += 2) {
    const c = Math.cos(a * Math.PI / 180), s = Math.sin(a * Math.PI / 180);
    let lo = 1e9, hi = -1e9; for (const q of pts) { const d = q[0] * c + q[1] * s; if (d < lo) lo = d; if (d > hi) hi = d; }
    hmin = Math.min(hmin, hi - lo); hmax = Math.max(hmax, hi - lo);
  }
  let lo = 1e9, hi = -1e9; for (const q of pts) { if (q[2] < lo) lo = q[2]; if (q[2] > hi) hi = q[2]; }
  return [hmin / 20, hmax / 20, (hi - lo) / 20];
}
const wild = pat => new RegExp('^' + pat.replace(/[.+^${}()|[\]\\]/g, '\\$&').replace(/\*/g, '.*').replace(/\?/g, '.') + '$', 'i');

// ---------- def list ----------
function listDefs(root, sub) {
  const out = [];
  const rec = d => { let ents; try { ents = fs.readdirSync(root + '/' + d, { withFileTypes: true }); } catch { return; }
    for (const e of ents) { const r = d + '/' + e.name; if (e.isDirectory()) rec(r); else if (/\.def$/i.test(e.name)) out.push(r); } };
  for (const s of sub) rec(s);
  return out;
}
const vanDefs = listDefs(VANS[0] + '/entity', ['construction', 'flora', 'landscape']).concat(listDefs(VANS[1] + '/entity', ['-vehicle']));
const modDefs = listDefs(MOD + '/entity', fs.readdirSync(MOD + '/entity').filter(n => fs.statSync(MOD + '/entity/' + n).isDirectory()));
const modSet = new Set(modDefs.map(s => s.toLowerCase()));

const rows = [], defs = [];
const ALL = [...new Map(vanDefs.concat(modDefs).map(r => [r.toLowerCase(), r])).values()];
for (const rel of ALL) {
  const v = 'entity/' + rel, r = resolve(v);
  const ctx = { defs: new Map(), notes: new Set(), files: new Set(), macros: [] };
  let info, rootKey = '';
  try {
    const tk = expand(fileTokens(r), ctx, p.posix.dirname(v));
    let root = tree(tk); info = entityInfo(root);
    rootKey = (root.items.find(y => y.items) || {}).key || '';
    let guard = 0;
    while (guard++ < 5) { // extension .ext chains: expand and put in front (the def reads after its class file)
      const extExt = info.ext.find(e => /\.ext$/i.test(e) && !info._seen?.has(e)); if (!extExt) break;
      info._seen = info._seen || new Set(); info._seen.add(extExt);
      const rr = resolve(join(p.posix.dirname(v), extExt)); if (!rr) { ctx.notes.add('missing ext ' + extExt); break; }
      ctx.files.add((rr.mod ? 'MOD:' : 'van:') + rr.v);
      const tk2 = expand(fileTokens(rr), ctx, p.posix.dirname(rr.v));
      const seen = info._seen; root = tree(tk2.concat(tk)); info = entityInfo(root); info._seen = seen;
    }
  } catch (e) { defs.push({ rel, err: String(e.message) }); continue; }
  let emat = info.defmat && SE[info.defmat] !== undefined ? info.defmat : null;
  if (!emat) emat = PROPMAT.find(m => info.props.has(m)) || 'default';
  const mdlName = info.ext.filter(e => /\.mdl$/i.test(e)).pop();
  let mdl = null;
  if (mdlName) { const mr = resolve(join(p.posix.dirname(v), mdlName)); if (mr) mdl = model(mr); else ctx.notes.add('missing mdl ' + mdlName); }
  const vlist = [], seenV = new Set();
  if (mdl) for (const mv of mdl.vols) {
    const key = (mv.name || '').toLowerCase(); seenV.add(key);
    const dv = info.vols.get(key) || {};
    vlist.push({ name: mv.name, shape: dv.shape || mv.shape, mx: dv.mx || mv.mx, bone: dv.bone || mv.bone,
      sides: dv.sides || mv.sides, th: dv.th ?? mv.th, mat: dv.mat || mv.mat, able: dv.able || mv.able,
      disabled: dv.disabled || mv.disabled, src: 'mdl', parentM: mv.parentM, dirV: mdl.dirV });
  }
  for (const [key, dv] of info.vols) if (!seenV.has(key) && dv.shape) vlist.push({ ...dv, src: 'def', dirV: p.posix.dirname(v) });
  const ownOnly = [...info.vols.keys()].filter(k => !seenV.has(k) && !info.vols.get(k).shape);
  const out = [];
  for (const o of vlist) {
    const able = o.able || new Set(['bullet', 'blast']);
    if (o.disabled || !able.has('bullet')) continue;
    const area = info.areas.find(a => !a.pats.length || a.pats.some(pt => wild(pt).test(o.name)));
    const mat = o.mat && SE[o.mat] !== undefined ? o.mat : emat; const unk = o.mat && SE[o.mat] === undefined ? o.mat : '';
    const se = mat === 'default' ? 1 : SE[mat];
    const sp = shapePts(o, o.dirV);
    let hmin = null, hmax = null, vv = null;
    if (sp.pts) {
      let M = o.mx && o.mx.length >= 12 ? o.mx : I3;
      const B = o.bone && mdl && mdl.bones.get(o.bone.toLowerCase());
      M = mul(M, B || o.parentM || I3);
      [hmin, hmax, vv] = widths(sp.pts.map(q => app(M, q)));
      if (sp.mesh && sp.mesh.ix.length >= 3) { const W = sp.mesh.v.map(q => app(M, q)), tris = []; for (let i = 0; i + 2 < sp.mesh.ix.length; i += 3) tris.push([W[sp.mesh.ix[i]], W[sp.mesh.ix[i+1]], W[sp.mesh.ix[i+2]]]);
        const tr = traced(tris); if (tr[0] !== null) { o.extent = hmin; hmin = tr[0]; hmax = tr[1]; if (tr[2] !== null) vv = tr[2]; o.traced = 1; } }
    }
    const own = o.sides || [0, 0, 0, 0, 0, 0];
    let mode, main, top;
    if (area && area.ray) {
      mode = 'ray:' + area.name;
      if (hmin === null) { mode += '?'; main = top = null; }
      else {
        const isRoof = /roof|floor/i.test(area.name); if (isRoof && sp.thin3 !== undefined) vv = Math.min(vv, sp.thin3);
        main = (isRoof ? vv : Math.min(hmin, vv)) * se * 1000; top = Math.max(hmin, vv) * se * 1000;
      }
    } else {
      // area side figure when not 0, else own side; area order front side rear top, own order front rear left right top bottom
      const as = area ? area.sides : [0, 0, 0, 0];
      const eff = own.map((x, i) => { const a = [as[0], as[2], as[1], as[1], as[3], as[3]][i]; return a !== 0 ? a : x; });
      mode = area ? (as.some(x => x) ? 'area:' : 'own(') + area.name + (as.some(x => x) ? '' : ')') : 'own';
      main = eff[0]; top = Math.max(...eff); o.eff = eff;
    }
    const row = { def: rel, vol: o.name, src: o.src, shape: (sp.desc || sp.err) + (o.traced ? ' traced(extent ' + o.extent.toFixed(2) + ')' : ''),
      hmin, hmax, v: vv, mat, unk, se, mode, own: own.join('/'), eff: (o.eff || []).join('/'), main, top };
    out.push(row); rows.push(row);
  }
  defs.push({ rel, src: modSet.has(rel.toLowerCase()) ? 'mod' : 'van', root: rootKey, props: [...info.props], emat, defmat: info.defmat,
    macros: [...new Set(ctx.macros)].filter(m => /armor|protection|volume/.test(m)),
    files: [...ctx.files].filter(f => /properties|set/.test(f)), areas: info.areas.map(a => a.name + (a.ray ? '[ray]' : '') + (a.th ? '[' + a.sides.join('/') + ']' : '') + (a.pats.length ? '' : '[all]')),
    mdl: mdlName || '', notes: [...ctx.notes], ownOnly,
    vols: out.map(r => ({ vol: r.vol, mat: r.mat, mode: r.mode, main: r.main, top: r.top, hmin: r.hmin, v: r.v, shape: r.shape, own: r.own, eff: r.eff, unk: r.unk })) });
}
const f2 = x => x === null || x === undefined || x === '' ? '' : (+x).toFixed(2);
fs.writeFileSync(OUT + '/vols.tsv', ['def\tvolume\tsrc\tshape\th_min_m\th_max_m\tv_m\tmaterial\tunknown_mat\tsteelEq\tmode\town_frlrtb\teff_frlrtb\treading_mm\ttop_mm']
  .concat(rows.map(r => [r.def, r.vol, r.src, r.shape, f2(r.hmin), f2(r.hmax), f2(r.v), r.mat, r.unk, r.se, r.mode, r.own, r.eff, f2(r.main), f2(r.top)].join('\t'))).join('\n') + '\n');
fs.writeFileSync(OUT + '/defs.json', JSON.stringify(defs));
console.log('audit: base defs', vanDefs.length, 'mod defs', modDefs.length, 'read', defs.length, 'volume rows', rows.length, '->', OUT);

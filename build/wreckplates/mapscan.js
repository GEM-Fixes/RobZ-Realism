#!/usr/bin/env node
// =====================================================================================================================
// mapscan.js : job wreckplates (2026-12-05), read only. Audit step 2c.
// Owner 2026-12-05: "Some wreck or look like wreck entities like the truck on medvedovka would bounce shots. Is that
// fixed now?" then "check other issues like this".
//
// Lists map-placed, editor-saved destroyed units that are NOT tanks or planes: a top-level {Entity "<live>" 0x<uid>}
// block in a multiplayer `map` file whose children hold {SkeletonSrc "<name>_x"} or {SkeletonSrc "<name>_xx"}.
// Scenery in its broken state (construction, landscape) is left out: it is the scenery def and audited in step 2b.
// Such a block is still the live unit (live def volumes, armour areas, props, scripts) wearing the wreck model.
// Nothing is changed. Class = folder of the winning live def (first def in key order, same rule as build/dupcheck).
//
// Usage:  node mapscan.js [--mod <loose tree>]      prints a per-map table and a per-unit count
// =====================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const argv = process.argv.slice(2);
const opt = (k, d) => { const i = argv.indexOf(k); return i >= 0 && argv[i + 1] ? argv[i + 1] : d; };
const MOD = opt('--mod', path.resolve(__dirname, '../../robz realism mod 1.31.0'));
const DEFS = opt('--defs', 'E:/arsenal-tmp/wave23/wreckplates/out/defs.json');   // made by audit.js (winning defs)

// ---- live def class by stem ------------------------------------------------------------------------------------------
const cls = new Map();
for (const d of JSON.parse(fs.readFileSync(DEFS, 'utf8'))) {
  if (!d.rel) continue;
  const stem = d.rel.slice(d.rel.lastIndexOf('/') + 1, -4).toLowerCase();
  if (!cls.has(stem)) cls.set(stem, d.rel.split('/').slice(0, 2).join('/'));
}

// ---- top-level entity blocks of a map file ---------------------------------------------------------------------------
function blocks(t) {
  const out = []; let depth = 0, cur = null, i = 0, line = 1; const n = t.length;
  while (i < n) {
    const c = t[i];
    if (c === '\n') { line++; i++; continue; }
    if (c === '"') { const j = t.indexOf('"', i + 1); if (j < 0) break; i = j + 1; continue; }
    if (c === ';') { const j = t.indexOf('\n', i); i = j < 0 ? n : j; continue; }
    if (c === '{') {
      depth++;
      if (depth === 2) { const m = /^\{\s*Entity\s+"([^"]+)"\s*(0x[0-9a-fA-F]+)?/.exec(t.slice(i, i + 200));
        cur = m ? { name: m[1], uid: m[2], start: i, line } : null; }
      i++; continue;
    }
    if (c === '}') { if (depth === 2 && cur) { cur.text = t.slice(cur.start, i + 1); out.push(cur); cur = null; } depth--; i++; continue; }
    i++;
  }
  return out;
}

const MULTI = path.join(MOD, 'resource/map/multi');
const files = [];
(function walk(d) { for (const x of fs.readdirSync(d, { withFileTypes: true })) {
  const p = path.join(d, x.name); if (x.isDirectory()) walk(p); else if (x.name === 'map') files.push(p); } })(MULTI);

const rows = [];
for (const f of files.sort()) {
  const t = fs.readFileSync(f, 'latin1');
  for (const b of blocks(t)) {
    const sk = /\{\s*SkeletonSrc\s+"([^"]+)"/i.exec(b.text);
    if (!sk || !/_xx?$/i.test(sk[1])) continue;
    const c = cls.get(b.name.toLowerCase()) || 'no def';
    if (!/^-vehicle\//.test(c) || /tank_light|tank_medium|tank_heavy|airborne/.test(c)) continue;   // scenery broken states are out
    rows.push({ map: path.relative(MULTI, path.dirname(f)).split(path.sep).join('/'), line: b.line, name: b.name,
      skel: sk[1], cls: c.replace('-vehicle/', ''), player: (/\{\s*Player\s+(-?\d+)/.exec(b.text) || [])[1] || '' });
  }
}
const per = {};
for (const r of rows) (per[r.map] = per[r.map] || []).push(r);
console.log('map'.padEnd(40) + 'count  units (class, Player)');
for (const [m, rs] of Object.entries(per)) {
  const c = {}; for (const r of rs) { const k = r.name + ' (' + r.cls + ', P' + r.player + ')'; c[k] = (c[k] || 0) + 1; }
  console.log(m.padEnd(40) + String(rs.length).padStart(5) + '  ' + Object.entries(c).map(([k, v]) => v + 'x ' + k).join('; '));
}
const byCls = {}; for (const r of rows) byCls[r.cls] = (byCls[r.cls] || 0) + 1;
console.log('total ' + rows.length + ' blocks on ' + Object.keys(per).length + ' maps; by class ' + JSON.stringify(byCls));

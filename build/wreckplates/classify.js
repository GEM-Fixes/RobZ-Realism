#!/usr/bin/env node
// =====================================================================================================================
// classify.js : job wreckplates (2026-12-05), read only. Sorts the audit.js readings into the audit groups.
// Owner 2026-12-05: "Some wreck or look like wreck entities like the truck on medvedovka would bounce shots. Is that
// fixed now?" then "check other issues like this".
//
// Usage:  node classify.js [out dir]          (default E:/arsenal-tmp/wave23/wreckplates/out, made by audit.js)
// Writes: <out>/groupA.tsv  vehicle wrecks (_x, _xx under entity/-vehicle) against the live unit of the same name:
//                           per wreck volume the highest side reading and the live reference (same volume name,
//                           else the highest reading of the live unit); flag when the wreck is thicker
//         <out>/groupB.tsv  scenery (entity/construction): debris and broken states (x folders) against the
//                           intact object, and rule hits on soft or wreck-like objects (see RULES below)
//         <out>/summary.txt counts per group
// =====================================================================================================================
'use strict';
const fs = require('fs'), P = require('path').posix;
const OUT = process.argv[2] || 'E:/arsenal-tmp/wave23/wreckplates/out';
const defs = JSON.parse(fs.readFileSync(OUT + '/defs.json', 'utf8')).filter(d => d.rel);
const base = rel => P.basename(rel, '.def').toLowerCase();
const top = d => Math.max(0, ...d.vols.map(v => v.top || 0));
const f1 = x => (x === null || x === undefined) ? '' : (+x).toFixed(1);

// ---- group A: vehicle wrecks against the live unit ------------------------------------------------------------------
const SOFT = new Set(['car', 'btr', 'cannon', 'mg_tripods', 'mortars', 'airborne', 'marine', 'train', 'ammo_box']);
const live = new Map();
for (const d of defs) {
  if (!/^-vehicle\//i.test(d.rel) || /_xx?\.def$/i.test(d.rel)) continue;
  const b = base(d.rel); if (!live.has(b)) live.set(b, d);
}
const A = [['class', 'kind', 'wreck_def', 'volume', 'material', 'mode', 'wreck_mm', 'live_def', 'ref', 'ref_mm', 'flag'].join('\t')];
const cntA = {};
for (const w of defs) {
  if (!/^-vehicle\//i.test(w.rel) || !/_xx?\.def$/i.test(w.rel)) continue;
  const cls = w.rel.split('/')[1];
  const kind = SOFT.has(cls) ? 'soft' : 'tank';
  let b = base(w.rel).replace(/_xx?$/, ''), l = live.get(b);
  if (!l) { const folder = w.rel.split('/').slice(-2, -1)[0].toLowerCase().replace(/_xx?$/, ''); l = live.get(folder); }
  const c = cntA[cls] = cntA[cls] || { defs: 0, nolive: 0, vols: 0, flagged: 0, flaggedDefs: 0 };
  c.defs++;
  if (!l) { c.nolive++; A.push([cls, kind, w.rel, '', '', '', f1(top(w)), '', 'no live def', '', 'NOLIVE'].join('\t')); continue; }
  const lv = new Map(l.vols.map(v => [v.vol.toLowerCase(), v]));
  const lmax = top(l);
  let any = false;
  for (const v of w.vols) {
    c.vols++;
    const same = lv.get(v.vol.toLowerCase());
    const ref = same ? same.top : lmax, refName = same ? 'same volume' : 'live max';
    const bad = (v.top || 0) > (ref || 0) * 1.05 + 0.5;
    if (bad) { c.flagged++; any = true; }
    A.push([cls, kind, w.rel, v.vol, v.mat, v.mode, f1(v.top), l.rel, refName, f1(ref), bad ? 'THICKER' : ''].join('\t'));
  }
  if (any) c.flaggedDefs++;
}
fs.writeFileSync(OUT + '/groupA.tsv', A.join('\n') + '\n');

// ---- group B: scenery ------------------------------------------------------------------------------------------------
// RULES (a row can carry more than one):
//   X  broken state or debris (x folder) thicker than the intact object of the same name
//   S  steel volume ray cast and the main reading over 5 mm (a hollow steel body read as a solid block)
//   W  wood volume ray cast and the main reading over 8 mm (a hollow wooden body read as a solid block)
//   C  cloth, tent, linen, straw or fabric object reading over 1 mm
//   O  steel own figure over 5 mm on a soft-named object (barrel, box, cart, carriage, poster, shelf, sign)
//   D  dead or wreck vehicle object (props dead_vehicle, model_trash) reading over 3 mm, not a tank wreck
const intact = new Map();
for (const d of defs) if (/^construction\//i.test(d.rel) && !/\/x\//i.test(d.rel)) { const b = base(d.rel); if (!intact.has(b)) intact.set(b, d); }
const MASONRY = /bunker|\/dot|trench|stronghold|ruin|house|build|church|castle|monast|factory|barrack|hangar|rstag|kaserne|station|tower|bridge|wall|rock|stone/i;
const B = [['rule', 'def', 'volume', 'material', 'mode', 'own', 'main_mm', 'top_mm', 'ref', 'ref_mm'].join('\t')];
const cntB = { defs: 0, xdefs: 0, rows: {}, defsHit: {} };
const hitDefs = {};
for (const d of defs) {
  if (!/^construction\//i.test(d.rel)) continue;
  cntB.defs++;
  const name = d.rel.toLowerCase();
  const isX = /\/x\//.test(name);
  let ref = null, refMax = null;
  if (isX) { cntB.xdefs++; ref = intact.get(base(d.rel).replace(/_x$/, '')); refMax = ref ? top(ref) : null; }
  for (const v of d.vols) {
    const rules = [];
    if (isX && ref && (v.top || 0) > refMax + 0.5 && (v.top || 0) > 3) rules.push('X');
    if (!isX && /^ray/.test(v.mode) && v.mat === 'steel' && (v.main || 0) > 5 && !MASONRY.test(name)) rules.push('S');
    if (!isX && /^ray/.test(v.mode) && v.mat === 'wood' && (v.main || 0) > 8 && !MASONRY.test(name)) rules.push('W');
    if (/cloth|tent|linen|straw|fabric|awning|camo/.test(name) && (v.main || 0) > 1) rules.push('C');
    if (!/^ray/.test(v.mode) && v.mat === 'steel' && (v.top || 0) > 5 && /barrel|box|cart|carriage|poster|shelf|sign|telega/.test(name)) rules.push('O');
    if ((d.props.includes('dead_vehicle') || /model_trash/.test(name)) && !/pz4|pz_4|t34|isu|m4a3|ship/.test(name) && (v.top || 0) > 3) rules.push('D');
    for (const r of rules) {
      cntB.rows[r] = (cntB.rows[r] || 0) + 1; (hitDefs[r] = hitDefs[r] || new Set()).add(d.rel);
      B.push([r, d.rel, v.vol, v.mat, v.mode, v.own, f1(v.main), f1(v.top), ref ? ref.rel : '', f1(refMax)].join('\t'));
    }
  }
}
for (const r in hitDefs) cntB.defsHit[r] = hitDefs[r].size;
fs.writeFileSync(OUT + '/groupB.tsv', B.join('\n') + '\n');

// ---- summary -----------------------------------------------------------------------------------------------------------
const lines = ['group A: vehicle wrecks (class: wreck defs / without live def / volumes / thicker rows / defs with one)'];
for (const [k, c] of Object.entries(cntA)) lines.push('  ' + k.padEnd(12) + String(c.defs).padStart(5) + String(c.nolive).padStart(5) + String(c.vols).padStart(7) + String(c.flagged).padStart(6) + String(c.flaggedDefs).padStart(6));
lines.push('group B: scenery defs ' + cntB.defs + ' (x folder ' + cntB.xdefs + ')');
for (const r of Object.keys(cntB.rows).sort()) lines.push('  rule ' + r + ': rows ' + cntB.rows[r] + ', defs ' + cntB.defsHit[r]);
fs.writeFileSync(OUT + '/summary.txt', lines.join('\n') + '\n');
console.log(lines.join('\n'));

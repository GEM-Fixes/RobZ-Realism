// ============================================================================================================
// fcheck.js: static check of the F-long build (blast build 2026-11-30)
//   node fcheck.js [resource root of the build]   default: the blast test range sub-mod
//   Reads the built files and RobZ 1.31.0 (read only). Prints PASS / FAIL lines and lists; exit 1 on a FAIL.
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const P = require('./fparse.js'), F = require('./flib.js'), S = require('./fscope.js');

const OUT = (process.argv[2] || 'E:/RobZ Realism/robz blast test range/resource').replace(/\\/g, '/');
const ROBZ = S.ROBZ;
let fails = 0;
const res = (ok, what) => { if (!ok) fails++; console.log((ok ? 'PASS ' : 'FAIL ') + what); };
const rdRaw = p => fs.readFileSync(p, 'latin1');

// ---- 1. the rung table ----------------------------------------------------------------------------------------
const R = F.RUNGS;
res(R.every(g => g.hp <= 150), `rungs: no rung above 150 HP (max ${Math.max(...R.map(g => g.hp))})`);
res(R.every((g, i) => i === 0 || g.eHi < R[i - 1].eHi && g.eLo < R[i - 1].eLo), `rungs: energies strictly ordered (${R.length} rungs, E ${R[R.length - 1].eLo}-${R[0].eHi})`);
res(R.every((g, i) => i === 0 || g.p <= R[i - 1].p), 'rungs: chance falls outward');
res(F.CORE_GT < F.E0 && F.E0 < F.STRONG_GT && R[1].eHi < F.CORE_GT, `bands: ladder <= ${F.CORE_GT} < core (E0 ${F.E0}) <= ${F.STRONG_GT} < strong`);

// ---- 2. every converted round ----------------------------------------------------------------------------------
const wi = path.join(OUT, 'properties/robz/weapon.inc');
const fdefs = P.definesOf(wi, OUT);
const scope = S.scope(), defCache = new Map();
let nConv = 0, ladderFirst = 0, noFlat = 0, strongSame = 0, textSame = 0, eolOK = 0, asciiOK = 0;
const fringe = [], bad = [];
for (const it of scope.conv) {
  const rel = it.rel;
  const fOut = path.join(OUT, rel);
  if (!fs.existsSync(fOut)) { bad.push(rel + ': not written'); continue; }
  nConv++;
  const raw = rdRaw(fOut), t = raw.replace(/\r\n/g, '\n');
  if (!/[^\r]\n/.test(raw) && !/\r(?!\n)/.test(raw)) eolOK++; else bad.push(rel + ': bare LF or CR');
  const hi = s => (s.match(/[\x80-\xff]/g) || []).join('');
  if (hi(raw) === hi(rdRaw(it.file))) asciiOK++; else bad.push(rel + ': high bytes differ from RobZ');
  // layers of the built file: own blocks and calls in order (the built files never inherit: first block resets)
  const robzDefs = it.e.defs;
  const items = [...P.blocks(t).map(b => ({ at: b.start, b })), ...P.calls(t).map(c => ({ at: c.start, c }))].sort((a, b) => a.at - b.at);
  let lay = [];
  for (const x of items) {
    if (x.b) { if (!x.b.add) lay = []; lay.push({ l: P.layerOf(x.b, []), b: x.b }); continue; }
    const d = fdefs.get(x.c.name) || robzDefs.get(x.c.name); if (!d || !P.blocks(d.text).length) continue;
    for (const b of P.blocks(d.text)) { if (!b.add) lay = []; lay.push({ l: P.layerOf(b, x.c.args), b }); }
  }
  const first = lay[0];
  if (first && first.l[0] <= F.E0 + 1e-12 && first.l[0] > F.CORE_GT - 0.0001 && lay.filter(x => x.l[0] <= F.E0 + 1e-12).length === 1) ladderFirst++;
  else bad.push(rel + ': ladder not first or not single');
  if (!lay.some(x => P.isFlat01(x.l))) noFlat++; else bad.push(rel + ': flat 0.1 ring left');
  const was = it.e.layers.filter(x => !P.isFlat01(x.l)), now = lay.slice(1);
  if (was.length === now.length && was.every((x, i) => x.l.every((v, j) => Math.abs(v - now[i].l[j]) < 1e-9))) strongSame++;
  else bad.push(rel + ': strong layers differ ' + JSON.stringify(was.map(x => x.l)) + ' vs ' + JSON.stringify(now.map(x => x.l)));
  // byte identity of the layer texts: energy and area source text, RobZ against the build
  const wt = was.map(x => [x.blk.eS, x.blk.aS, x.blk.bS].join('|')), nt = now.map(x => [x.b.eS, x.b.aS, x.b.bS].join('|'));
  if (wt.join('#') === nt.join('#')) textSame++; else bad.push(rel + ': layer text differs');
  for (const x of now) if (x.l[2] > x.l[1]) fringe.push({ rel, w: F.STRONG_GT / x.l[0] * (x.l[2] - x.l[1]), at: x.l[2] });
  if (now.some(x => x.l[0] <= F.STRONG_GT)) bad.push(rel + ': a strong layer flat energy inside the ladder or core band');
}
res(nConv === scope.conv.length, `rounds written: ${nConv} of ${scope.conv.length}`);
res(ladderFirst === nConv, `ladder layer single and first in the list: ${ladderFirst} of ${nConv}`);
res(noFlat === nConv, `no flat 0.1 ring left in converted rounds: ${noFlat} of ${nConv}`);
res(strongSame === nConv, `strong layers equal to RobZ in value and order: ${strongSame} of ${nConv}`);
res(textSame === nConv, `strong layers byte-identical to RobZ (energy and area text): ${textSame} of ${nConv}`);
res(eolOK === nConv, `CRLF only: ${eolOK} of ${nConv}`);
res(asciiOK === nConv, `non-ASCII bytes unchanged against RobZ: ${asciiOK} of ${nConv}`);
res(!bad.some(b => /inside the ladder/.test(b)), 'no strong layer flat energy inside the ladder or core band');
for (const b of bad) console.log('  ' + b);

// ---- 2b. 20-30 mm core (owner 2026-11-30: "Give 20mm itd own sure kill zone based on those around it") ----------
const c20 = [], c20bad = [];
for (const it of scope.conv.filter(x => x.noCore)) {
  const fOut = path.join(OUT, it.rel); if (!fs.existsSync(fOut)) { c20bad.push(it.rel + ': not written'); continue; }
  const t = rdRaw(fOut).replace(/\r\n/g, '\n'), b = P.blocks(t)[0];
  const [E, c, rz] = b ? P.layerOf(b, []) : [NaN, NaN, NaN];
  if (Math.abs(E - F.E0) < 1e-12 && c > 0 && rz > c) c20.push({ rel: it.rel, c, rz }); else c20bad.push(`${it.rel}: E ${E} c ${c} rz ${rz}`);
}
res(c20bad.length === 0 && c20.length > 0, `20-30 mm rounds with a core > 0 and energy ${F.E0} flat to c: ${c20.length} of ${c20.length + c20bad.length}`);
for (const x of c20bad) console.log('  ' + x);
const noCoreLeft = scope.conv.filter(it => fs.existsSync(path.join(OUT, it.rel)) && /\{energy 0\.00598\}/.test(rdRaw(path.join(OUT, it.rel))));
res(noCoreLeft.length === 0, `no round left on the 0.00598 no-core form: ${noCoreLeft.length}`);
if (c20.length) console.log(`  20-30 mm cores (c to rz): ${[...new Set(c20.map(x => x.c.toFixed(2) + ' to ' + x.rz.toFixed(2) + ' m'))].join('; ')}`);

// ---- 2c. sub-mod ammo copies must have a RobZ source of the same path (RobZ renames, 2026-11-30) ----------------
const orphan = [];
const MAN = path.join(OUT, '..', 'build', 'blast_f', 'fbuild-manifest.txt');
const man = fs.existsSync(MAN) ? fs.readFileSync(MAN, 'utf8').split(/\r?\n/).filter(l => l && !l.startsWith('#')) : [];
(function walk(d) {
  if (!fs.existsSync(d)) return;
  for (const n of fs.readdirSync(d)) {
    const p = path.join(d, n); if (fs.statSync(p).isDirectory()) { walk(p); continue; }
    const rel = path.relative(OUT, p).split(path.sep).join('/');
    const ours = man.includes(rel) || /F ladder, blast rework/.test(rdRaw(p));
    if (ours && !fs.existsSync(path.join(ROBZ, rel))) orphan.push(rel);
  }
})(path.join(OUT, 'set/stuff'));
res(orphan.length === 0, `sub-mod ammo copies (manifest or F ladder) without a RobZ source of the same path: ${orphan.length}`);
for (const o of orphan) console.log('  no RobZ source: ' + o);
res(!fs.existsSync(MAN) || man.length === nConv, `manifest: ${fs.existsSync(MAN) ? man.length + ' files, converted ' + nConv : 'none (patch-mod copy run)'}`);

// ---- 3. define copies against their originals --------------------------------------------------------------------
let dOK = 0, dN = 0;
for (const [name, d] of fdefs) {
  const m = /^(.*?)(_f(?:_[a-z0-9]+)?)$/.exec(name); if (!m || !/_f/.test(m[2])) continue;
  dN++;
  const src = scope.conv.map(c => c.e.defs.get(m[1])).find(Boolean);
  if (!src) { console.log('  define ' + name + ': original not found'); continue; }
  const a = P.blocks(src.text).filter(b => !(b.eS === '0.1' && b.aS.replace(/\s+/g, ' ') === b.bS.replace(/\s+/g, ' ')));
  const b = P.blocks(d.text);
  const same = a.length === b.length && a.every((x, i) => x.eS === b[i].eS && x.aS === b[i].aS && x.bS === b[i].bS) && b.every(x => x.add);
  if (same) dOK++; else console.log('  define ' + name + ': differs');
}
res(dOK === dN && dN > 0, `define copies: strong blocks byte-identical, all "add", ring cut: ${dOK} of ${dN}`);
const wiRaw = rdRaw(wi), wiRobz = rdRaw(path.join(ROBZ, 'properties/robz/weapon.inc'));
res(wiRaw.includes(wiRobz), 'weapon.inc: the RobZ text is inside the copy unchanged');

// ---- 4. RobZ-wide: nothing left on the flat 0.1 ring by accident ---------------------------------------------------
const flatLeft = scope.left.filter(x => x.hasFlat);
const okLeft = flatLeft.every(x => /anti-tank grenade|demolition charge/.test(x.reason));
res(okLeft, `rounds still on the flat 0.1 ring: ${flatLeft.length}, all on the deliberate list`);
for (const x of flatLeft) console.log('  left with flat ring: ' + x.rel + ' (' + x.reason + ')');

// ---- 5. human.inc ---------------------------------------------------------------------------------------------
const hRaw = rdRaw(path.join(OUT, 'set/interaction_entity/human.inc')), h = hRaw.replace(/\r\n/g, '\n');
const hRobz = rdRaw(path.join(ROBZ, 'set/interaction_entity/human.inc')).replace(/\r\n/g, '\n');
res(!/[^\r]\n/.test(hRaw), 'human.inc: CRLF only');
res(/\(define "robz_blast_f_w2"/.test(h) && /"51\.1 a"/.test(h), 'human.inc: W2 define with the owner words "51.1 a"');
for (const a of ['band_gap', 'two_ladder', 'core_alive', 'player']) res(h.includes('ROBZ-ALERT robz_blast_f_' + a + ':'), 'human.inc: alert robz_blast_f_' + a);
res(h.includes(`min_energy ${F.STRONG_GT}`) && h.includes(`min_energy ${F.CORE_GT}`), 'human.inc: band thresholds match flib.js');
const rungTests = (h.match(/; rung \d+: E/g) || []).length;
res(rungTests === F.NRUNG, `human.inc: ${rungTests} rung lines`);
const added = h.split('\n').filter(l => !hRobz.includes(l));
res(!added.some(l => /;.*'/.test(l)), 'human.inc: no apostrophe in added comments');
res(!added.some(l => /[^\x00-\x7f]/.test(l)), 'human.inc: added lines ASCII only');
const opens = (h.match(/\{/g) || []).length, closes = (h.match(/\}/g) || []).length;
res(opens - closes === (hRobz.match(/\{/g) || []).length - (hRobz.match(/\}/g) || []).length, `human.inc: braces balance as in RobZ (${opens}/${closes})`);

// ---- 6. reports ---------------------------------------------------------------------------------------------------
fringe.sort((a, b) => b.w - a.w);
console.log(`ramp fringe (ring where a strong ramp reads as ladder band, width m): widest ${fringe.slice(0, 3).map(f => f.w.toFixed(3) + ' at ' + f.at.toFixed(1) + ' m ' + path.basename(f.rel)).join('; ')}; median ${fringe[Math.floor(fringe.length / 2)].w.toFixed(4)}`);
console.log(`left on today: ${scope.left.length} files`);
console.log(fails ? `FAILS: ${fails}` : 'ALL PASS');
process.exit(fails ? 1 : 0);

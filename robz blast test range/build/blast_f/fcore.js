// ============================================================================================================
// fcore.js: the sure-kill core of the 20-30 mm class, fitted on the rounds around it (blast build 2026-11-30)
//   Owner 2026-11-30: "Give 20mm itd own sure kill zone based on those around it". Before this the 20-30 mm class
//   had no core (skirt only, energy 0.00598); today 0.13 m sure-kill radius of the 20 mm is NOT used.
//   Inputs, all read, none typed here:
//     - each converted round: its core c (= today sure-kill radius / 2, flib.js lawF) and its family R;
//     - filler kg per round from tools/blastscale/rules/robz.seed.inc (kg(...) of the (file ...) rows, read only);
//     - calibre from the file name.
//   Neighbours: converted rounds with a real core (not the 20-30 mm class) and a filler figure that are gun shells of
//   37-57 mm or grenades (hand, rifle, the 5 cm grenade); the 37 / 40 mm AA rounds with an inline blast are left out
//   of the main fit (their core 0.15 m comes from the same weak inline form the owner is replacing) [I].
//   Fit 1: c = a kg^b, least squares in logs over the neighbours; used when b > 0.
//   Fit 2 (second view; used when the round has no filler figure or fit 1 has b <= 0): c = a cal^b over the
//   neighbour gun shells. Built 2026-11-30: fit 1 came out b -0.12 (r2 0.12; the game cores follow calibre tiers,
//   not filler), fit 2 b 0.25 (r2 0.78); both read above the cap for every 20-30 mm round, so the cap sets c.
//   Cap: c <= CAP x R, CAP = median c / R of the neighbours that are a family row of their own.
//   rz stays as it was (no core) unless the core reaches it. Not run in the game [T].
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const F = require('./flib.js');

const D = '2026-11-30';
const OWN20 = 'owner: "Give 20mm itd own sure kill zone based on those around it"';
const SEED = (process.env.BLASTF_SEED || 'C:/dev/as64/src/tools/blastscale/rules/robz.seed.inc').replace(/\\/g, '/');

// filler kg by path under set/stuff, from the blastscale seed (read only)
function fillers() {
  const m = new Map();
  if (!fs.existsSync(SEED)) return m;
  for (const l of fs.readFileSync(SEED, 'latin1').split(/\r?\n/)) {
    const x = /^\(file\s+"([^"]+)".*?\bkg\(([\d.]+)\)(?:\s+tag\((\w+)\))?/.exec(l);
    if (x) m.set(x[1], { kg: +x[2], tag: x[3] || '' });
  }
  return m;
}
const under = rel => rel.replace(/^(resource\/)?set\/stuff\//, '');
const calOf = rel => { const b = path.basename(rel), m = /bullet(\d+)/.exec(b); return m ? +m[1] : null; };
const isAAinline = it => /zenite\.fg\.ammo$/.test(it.rel);
const isNeighbour = it => !it.noCore && (
  /stuff\/shell\//.test(it.rel) && calOf(it.rel) >= 37 && calOf(it.rel) <= 57 ||
  /01 grenade_ap\/|_grenade\.(fg|ap)|5cm_grenade\.fg/.test(it.rel));

// least squares of ln y = ln a + b ln x
function powFit(pts) {
  const n = pts.length, X = pts.map(p => Math.log(p.x)), Y = pts.map(p => Math.log(p.y));
  const mx = X.reduce((s, v) => s + v, 0) / n, my = Y.reduce((s, v) => s + v, 0) / n;
  let sxy = 0, sxx = 0; for (let i = 0; i < n; i++) { sxy += (X[i] - mx) * (Y[i] - my); sxx += (X[i] - mx) ** 2; }
  const b = sxx ? sxy / sxx : 0, a = Math.exp(my - b * mx);
  let ss = 0, st = 0; for (let i = 0; i < n; i++) { ss += (Y[i] - Math.log(a) - b * X[i]) ** 2; st += (Y[i] - my) ** 2; }
  return { a, b, n, r2: st ? 1 - ss / st : 0, at: x => a * Math.pow(x, b) };
}
const median = v => { const s = [...v].sort((p, q) => p - q), k = s.length; return k % 2 ? s[(k - 1) / 2] : (s[k / 2 - 1] + s[k / 2]) / 2; };

// conv: fscope conv items (rel, e, fam, R, noCore). Sets it.core20 on every 20-30 mm item; returns the fit report.
function fitCores(conv) {
  const fill = fillers();
  const cOf = it => F.lawF(F.today(it.e.layers.map(x => x.l)).rk, 1, 1, F.W).c;
  const nb = [], nbAA = [];
  for (const it of conv) {
    if (!isNeighbour(it)) continue;
    const f = fill.get(under(it.rel)); if (!f) continue;
    const row = { rel: it.rel, kg: f.kg, tag: f.tag, cal: calOf(it.rel), c: cOf(it), R: it.R, own: it.note === 'row', fam: it.fam.row.id };
    (isAAinline(it) ? nbAA : nb).push(row);
  }
  const fitKg = powFit(nb.map(p => ({ x: p.kg, y: p.c })));
  const shells = nb.filter(p => p.cal);
  const fitCal = powFit(shells.map(p => ({ x: p.cal, y: p.c })));
  const fitKgAA = powFit(nb.concat(nbAA).map(p => ({ x: p.kg, y: p.c })));
  const fit3 = (() => { const a = Math.exp(nb.reduce((s, p) => s + Math.log(p.c / Math.cbrt(p.kg)), 0) / nb.length); return { a, at: x => a * Math.cbrt(x) }; })();
  const crOwn = nb.filter(p => p.own).map(p => p.c / p.R);
  const CAP = median(crOwn);
  const out = [];
  for (const it of conv) {
    if (!it.noCore) continue;
    const f = fill.get(under(it.rel)), cal = calOf(it.rel) || 20;
    const useKg = f && fitKg.b > 0;	// a filler fit that falls with more filler is not used to read off a core [I]
    const raw = useKg ? fitKg.at(f.kg) : fitCal.at(cal), cap = CAP * it.R;
    const c = Math.min(raw, cap);
    it.core20 = { c, raw, cap, kg: f ? f.kg : null, kgTag: f ? f.tag : '', cal, by: useKg ? 'filler fit' : f ? 'calibre fit (filler fit falls with filler) [I]' : 'calibre fit (no filler figure) [I]', capped: raw > cap };
    out.push({ rel: it.rel, ...it.core20 });
  }
  return { nb, nbAA, fitKg, fitCal, fitKgAA, fit3, CAP, crOwn, out };
}
module.exports = { D, OWN20, SEED, fitCores, powFit };

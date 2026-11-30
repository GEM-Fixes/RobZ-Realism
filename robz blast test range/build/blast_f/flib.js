// ============================================================================================================
// flib.js: F-long blast rework, the law and the shared ladder table (blast build 2026-11-30)
//   Pure functions, no file access. Used by fbuild.js (sub-mod writer), fcheck.js (static check) and
//   patch-mod.js (main-mod patcher). Formulas copied from the study scripts curve/f-base.js and f-main.js.
//   Not run in the game [T].
// ============================================================================================================
'use strict';

// ---- constants ---------------------------------------------------------------------------------------------
const HP = 150;            // health a 100 % rung takes from a spared man (150 x chance)
const EK = 0.59;           // today: a layer above this energy is a sure kill (blast_hit_main steps)
const W = 0.5;             // F-long weight between today (w 0) and the real total (w 1)
const E0 = 0.006;          // ladder energy: flat to the core edge c, linear to 0 at the ladder end rz
const CORE_GT = 0.00599;   // min_energy above this and at or below STRONG_GT = core band (outright kill)
const STRONG_GT = 0.006001;// min_energy above this = a strong (vehicle-facing) layer
const NRUNG = 32;          // ladder rungs below the core band
const LOCK_S = 0.05;       // per-man lock after a ladder or core roll, seconds: one burst only (coordinator 2026-11-30)
const BURST_S = 0.05;      // same-burst window for the two_ladder alert, seconds

// ---- today's damage from a layer list [[E, r0, r1], ...] ---------------------------------------------------
const Eat = ([E, r0, r1], r) => r <= r0 ? E : (r >= r1 ? 0 : E * (r1 - r) / (r1 - r0));
function today(layers) {
  const sum = r => layers.reduce((s, l) => s + 200 * Eat(l, r), 0);
  const dead = r => layers.some(l => Eat(l, r) > EK) || sum(r) >= HP;
  let rk = 0; for (let r = 0; r < 120; r += 0.01) if (dead(r)) rk = r;
  let s = 0; const d = 0.005; for (let r = d / 2; r < 120; r += d) if (dead(r)) s += 2 * r * d;
  return { rk, disc: Math.sqrt(s), rend: Math.max(0, ...layers.map(l => l[2])) };
}

// ---- F and F-long (f-main.js lawF / lawL) ------------------------------------------------------------------
function lawF(T, Tk, R, w) {
  const c = T / 2, K2 = Math.pow(Tk, 2 * (1 - w)) * Math.pow(R, 2 * w), s = (K2 - c * c) / 0.99;
  const ring = p => Math.sqrt(c * c - s * Math.log(p));
  const r1 = ring(0.01);
  const P = r => r <= c ? 1 : (r >= r1 ? 0 : Math.exp(-(r * r - c * c) / s));
  return { T, Tk, R, c, K: Math.sqrt(K2), K2, s, ok: s > 0, r1, P };
}
const Ik = k => { let s = 0; const N = 4000; for (let i = 0; i < N; i++) { const v = (i + 0.5) / N; s += Math.pow(100, -Math.pow(v, k)); } return s / N; };
function lawL(T, Tk, R, w) {
  const f = lawF(T, Tk, R, w), c = f.c, r1 = 2.146 * R, u1 = r1 * r1 - c * c, want = f.K2 - c * c;
  if (T < 0.5 || r1 <= f.r1 || u1 * Ik(1) <= want) return { ...f, k: 1, kept: true };
  let lo = 0.02, hi = 1; for (let i = 0; i < 60; i++) { const m = (lo + hi) / 2; if (u1 * Ik(m) > want) hi = m; else lo = m; }
  const k = (lo + hi) / 2;
  const P = r => r <= c ? 1 : (r >= r1 ? 0 : Math.pow(100, -Math.pow((r * r - c * c) / u1, k)));
  return { ...f, k, kept: false, r1, P };
}
// kill total (area / pi) of a chance function out to lim
const killTotal = (P, lim) => { let s = 0; const d = lim / 6000; for (let r = d / 2; r < lim; r += d) s += P(r) * 2 * r * d; return s; };

// ---- the section 8 rounds (f-base.js ROUNDS): name, R (m), today layers ------------------------------------
const Lt = {
  fg_minimum_low: v => [[v * 0.8, 0.1, 0.2], [1, 0.4 * (v + 4), 0.8 * (v + 4)], [0.1, v + 4, v + 4]],
  fg_minimum: v => [[v * 1.15, 0.1, 0.2], [1.2, 0.5 * (v + 5), 0.9 * (v + 5)], [0.1, 1.1 * (v + 5), 1.1 * (v + 5)]],
  fg: v => [[v * 1.15, 0.4, 0.5], [3.6, 1.5, 2], [1.2, 0.5 * (v + 5), 0.9 * (v + 5)], [0.1, 1.2 * (v + 5), 1.2 * (v + 5)]],
  fg_medium: v => [[v * 1.15, 0.8, 1], [3.6, 2.5, 3], [1.5, 0.7 * (v + 5), 1.1 * (v + 5)], [0.1, 1.3 * (v + 5), 1.3 * (v + 5)]],
  fg_medium_v3: v => [[v * 1.15, 0.4, 0.5], [1.5, 0.7 * (v + 5), 1.1 * (v + 5)], [0.1, 1.3 * (v + 5), 1.3 * (v + 5)]],
  fg_heavy: v => [[v, 0, 2], [v * 0.2, 5.5, 6], [1.5, 0.7 * (v + 5), 1.1 * (v + 5)], [0.1, 1.3 * (v + 5), 1.3 * (v + 5)]],
  fg_maximum: v => [[v, 0, 2.5], [v * 0.45, v * 0.3, v * 0.5], [1.5, 0.65 * (v + 5), 0.95 * (v + 5)], [0.1, 1.2 * (v + 5), 1.2 * (v + 5)]],
};
const ROWS = [
  { id: 'f1', name: 'F-1 / Mk 2 class', R: 6.0, lt: [[1.1, 4.5, 8]] },
  { id: 'm24', name: 'M24 stick', R: 4.0, lt: [[1.3, 2, 4.5], [0.5, 3.5, 8.5]] },
  { id: 'm39', name: 'M39 egg', R: 3.5, lt: [[1.2, 2, 4], [0.5, 3, 7.5]] },
  { id: 'oto', name: 'OTO / Breda 35', R: 2.5, lt: [[1.0, 3, 6]] },
  { id: 'mo50', name: 'mortar 50 mm', R: 6.0, lt: [[1.2, 2.5, 4.6], [0.1, 5.6, 5.6]] },
  { id: 'mo60', name: 'mortar 60 mm', R: 6.9, lt: [[1.2, 2.8, 5.1], [0.1, 6.2, 6.2]] },
  { id: 'mo81', name: 'mortar 81/82 mm', R: 8.9, lt: Lt.fg_minimum(2.9) },
  { id: 'mo120', name: 'mortar 120 mm', R: 14.4, lt: Lt.fg_medium_v3(6.8) },
  { id: 'g20', name: '20 mm', R: 1.6, lt: [[0.8, 0.1, 0.2], [0.2, 1.5, 2.5]], noCore: true },
  { id: 'g37', name: '37 mm', R: 3.3, lt: Lt.fg_minimum_low(1.8) },
  { id: 'g45', name: '45 mm', R: 4.2, lt: Lt.fg_minimum_low(2) },
  { id: 'g50', name: '50 mm', R: 4.8, lt: Lt.fg_minimum_low(2.5) },
  { id: 'g57', name: '57 mm', R: 5.9, lt: Lt.fg_minimum_low(2.4) },
  { id: 'g75', name: '75 mm M48', R: 8.7, lt: Lt.fg_minimum(3.5) },
  { id: 'g76', name: '76 mm OF-350', R: 8.5, lt: Lt.fg_minimum(3.8) },
  { id: 'g88', name: '88 mm Sprgr', R: 9.6, lt: Lt.fg(5.5) },
  { id: 'g105', name: '105 mm M1', R: 12.6, lt: Lt.fg_medium(6.5) },
  { id: 'g122', name: '122 mm OF-462', R: 13.0, lt: Lt.fg_medium(7) },
  { id: 'g152', name: '152/155 mm', R: 15.0, lt: Lt.fg_heavy(14) },
  { id: 'g203', name: '203 mm M106', R: 18.3, lt: Lt.fg_maximum(26) },
];
for (const row of ROWS) { row.t = today(row.lt); row.law = lawL(row.t.rk, row.t.disc, row.R, W); }

// ---- the shared ladder table: mean F-long chance over the rounds, on x = (r - c) / (r1 - c) ------------------
const XN = 2000;
const SHARED = (() => {
  const use = ROWS.filter(q => !q.noCore), T = new Array(XN + 1).fill(0);
  for (const q of use) { const f = q.law; for (let i = 0; i <= XN; i++) T[i] += f.P(f.c + (f.r1 - f.c) * i / XN) / use.length; }
  return T;
})();
const Px = x => x <= 0 ? 1 : x >= 1 ? 0 : SHARED[Math.min(XN, Math.round(x * XN))];

// rungs: NRUNG bands of equal chance step from the core edge (x 0) to the 1 % ring (x 1); chance = band mean
const RUNGS = (() => {
  const top = 1, bot = Px(0.9999), xs = [0];
  for (let i = 1; i < NRUNG; i++) {
    const want = top - (top - bot) * i / NRUNG;
    let lo = 0, hi = 1; for (let j = 0; j < 60; j++) { const m = (lo + hi) / 2; if (Px(m) > want) lo = m; else hi = m; }
    xs.push((lo + hi) / 2);
  }
  xs.push(1);
  const out = [];
  for (let i = 0; i < NRUNG; i++) {
    const a = xs[i], b = xs[i + 1]; let s = 0; const N = 400;
    for (let j = 0; j < N; j++) s += Px(a + (b - a) * (j + 0.5) / N);
    const p = Math.round(s / N * 1000) / 1000;
    out.push({ i: i + 1, xa: a, xb: b, eHi: E0 * (1 - a), eLo: E0 * (1 - b), p, hp: Math.round(HP * p) });
  }
  return out;
})();
// the chance a man at x reads from the rungs
const rungAt = x => x <= 0 ? 1 : x >= 1 ? 0 : RUNGS.find(g => x < g.xb).p;

// ---- ladder geometry for one round ---------------------------------------------------------------------------
// layers: today's layers of the round; R: lethal-area radius; noCore: 20-30 mm class;
// cFix: the 20-30 mm core from fcore.js (owner 2026-11-30: "Give 20mm itd own sure kill zone based on those around
//   it"): rz is first solved as before (no core, energy just under the core band), then kept, and the core c = cFix
//   with energy E0 flat to c is put inside it (rz moves only when the core reaches it).
function ladderFor(layers, R, noCore, cFix) {
  const t = today(layers), law = lawL(t.rk, t.disc, R, W);
  const want = killTotal(law.P, law.r1 * 1.01);
  let c = noCore ? 0 : law.c, eTop = noCore ? CORE_GT - 0.00001 : E0, xa = 1 - eTop / E0;
  const xOf = (r, rz) => xa + (1 - xa) * (r - c) / (rz - c);
  const killOf = rz => killTotal(r => r <= c ? 1 : rungAt(xOf(r, rz)), rz);
  let lo = Math.max(c * 1.01, 0.05), hi = law.r1 * 4;
  for (let i = 0; i < 50; i++) { const m = (lo + hi) / 2; if (killOf(m) > want) hi = m; else lo = m; }
  let rz = (lo + hi) / 2;
  const rzNoCore = rz, gotNoCore = killOf(rz);
  if (noCore && cFix > 0) { c = cFix; eTop = E0; xa = 0; rz = Math.max(rz, c * 1.05); }
  let dP = 0; for (let r = c; r < Math.max(rz, law.r1); r += Math.max(0.01, rz / 800)) {
    dP = Math.max(dP, Math.abs((r <= c ? 1 : rungAt(xOf(r, rz))) - law.P(r))); }
  // ring of the shared table where the chance first falls to p (for reports)
  const ringP = p => { const g = RUNGS.find(q => q.p <= p); return g ? c + (rz - c) * (g.xa - xa) / (1 - xa) : rz; };
  return { T: t.rk, Tk: t.disc, rend: t.rend, R, law, c, rz, eTop, want, got: killOf(rz), dP, ringP, noCore: !!noCore,
    core20: noCore && cFix > 0, rzNoCore, gotNoCore, today: t.disc * t.disc, real: R * R };
}

module.exports = { HP, EK, W, E0, CORE_GT, STRONG_GT, NRUNG, LOCK_S, BURST_S, Eat, today, lawF, lawL, killTotal,
  ROWS, Lt, Px, RUNGS, rungAt, ladderFor };

// charges: Goliath and satchel charge at real distances on the real armour shapes. Also the energy steps of the Goliath rule.
// "none" counts the blast itself. A vehicle that lives, but burns out from an engine fire later, is only noted as a value.
// Expected: BALANCE.md 0zzzzzzzzzR part 2, open item N-849. Reads the charge files of the mod, so a change of a layer shows up.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const sim = require(L.TOOLS + '/armorsim/sim.js'), fx = require(L.TOOLS + '/armorsim/effects.js');
const FILES = { satchel: 'resource/set/stuff/grenade/01 grenade_ap/satchel.grenade', goliath: 'resource/set/stuff/reactive/goliath.ammo' };
const TAGS = { satchel: 'satchel dynamite grenade throwable missile', goliath: 'goliath big shell fg bomb shell_maximum' };
const N = 20;                       // samples per cell; four times as many when a cell misses its limit
// [charge, vehicle, place, result, limit]. all = at least 95 % knocked out, none = none, few = at most half; + track = the track breaks in at least 80 %
const CELLS = [
  ['goliath', 't70', 'rear 1 m', 'all'], ['goliath', 'pz4h', 'rear 1 m', 'all'], ['goliath', 'tiger', 'rear 1 m', 'all'],
  ['goliath', 't70', 'beside 6 m', 'all'], ['goliath', 'pz4h', 'beside 6 m', 'few'], ['goliath', '222', 'beside 6 m', 'all'], ['goliath', '251', 'beside 6 m', 'all'], ['goliath', 'truck', 'beside 10 m', 'all'], ['goliath', 'pak', 'beside 6 m', 'all'],
  ['goliath', 'pz4h', 'beside 2 m', 'all'], ['goliath', 'tiger', 'beside 5 m', 'none'], ['goliath', 'tiger', 'beside 2 m', 'all'], ['goliath', 'kv1_41', 'beside 2 m', 'all'],
  ['satchel', 't70', 'engine deck', 'all'], ['satchel', 'pz4h', 'engine deck', 'all'], ['satchel', 'tiger', 'engine deck', 'all'], ['satchel', 'truck', 'beside 1 m', 'all'], ['satchel', 'tiger', 'beside 1 m', 'none + track'],
  ['satchel', 'pz4h', 'track', 'none + track'], ['satchel', 'tiger', 'track', 'none + track'], ['satchel', 'kv1_41', 'engine deck', 'none'], ['satchel', 'kv1_41', 'beside 1 m', 'none + track'],
  ['satchel', 't34', 'beside 1 m', 'none + track'], ['satchel', 't34', 'engine deck', 'all'],
];
// one satchel 1 m beside: the track on that side breaks at the first, the other one stays, no knock-out (owner 2026-12-22 "One satchel", N-902)
const ONE = ['panther', 'tiger', 'tiger2', 'kv1', 'kv1_41', 'kv2', 'is2', 'jagdtiger', 'churchill', 'brummbar', 'jumbo', 'turan2', 'zrinyi1', 'matilda2', 'karl', 't34', 'm4a1', 'pz4h'];
function charge(S, name) {
  const t = S.src.get(FILES[name]).toString('latin1').replace(/;.*$/gm, ''), damage = [...t.matchAll(/\{energy ([\d.]+)\}\s*\{area ([\d.]+) ([\d.]+)\}/g)].map(m => ({ type: 'blastwave', energy: +m[1], area: [+m[2], +m[3]] }));
  if (!damage.length) throw new Error('no blast layer read from ' + FILES[name]);
  return { weapon: '(json)', name, tags: TAGS[name].split(' '), damage };
}
function where(ctx, place) {
  const c = sim.centre(ctx), hits = (x, y) => sim.hitsOf(ctx, { origin: [x, y, 400], dir: [0, 0, -1] }), at = (x, y, z) => ({ origin: [x, y, z], dir: [0, 0, -1], ground: z - .1 });
  const m = /(beside|rear) ([\d.]+)/.exec(place);
  if (m) { for (let k = 500; k > 0; k--) { const x = m[1] === 'rear' ? c[0] - k * .5 : c[0], y = m[1] === 'rear' ? c[1] : c[1] - k * .5; if (hits(x, y).length) return m[1] === 'rear' ? at(x - m[2] * 20, y, 8) : at(x, y - m[2] * 20, 8); } throw new Error('no edge found'); }
  if (place === 'engine deck') { const e = sim.aimVolume(ctx, 'engine'), h = hits(e[0], c[1]); return at(e[0], c[1], 400 - Math.min(...h.map(q => q.distanceM * 20)) + 2); }
  const t = sim.aimVolume(ctx, 'trackleft'), s = t[1] < c[1] ? -1 : 1; let y = t[1];
  for (let k = 0; k < 60; k++) { y = t[1] + s * k * .5; if (!sim.hitsOf(ctx, { origin: [t[0], y, 0], dir: [0, 0, 1] }).length) break; }
  return at(t[0], y + s * 2, 3);
}
function run(S, K) {
  const ctxs = new Map();
  for (const [ch, n, place, want] of CELLS) {
    const U = C.unit(S, n), W_ = 'robz_nearmiss.inc robz_nm_goliath, safety_pool.inc, ' + FILES[ch].split('/').pop();
    if (!ctxs.has(n)) ctxs.set(n, sim.open(U.key, { src: S.src, shared: true, entityGeometry: true })); const ctx = ctxs.get(n); if (ctx.error) { K.put(n + ' geometry', false, 'loads', ctx.error); continue; }
    const ray = where(ctx, place), al = new Set();
    const go = (k, seed) => { const R = fx.effects(ctx, charge(S, ch), 100, ray, { samples: k, seed, rng: fx.mulberry(seed), states: Array.from({ length: k }, () => fx.cloneState(U.start)), spawn: false, keepRuns: true, lib: S.lib, until: 60 });
      let d = 0, t = 0, f = 0; for (const r of R.runs) { if (r.state.tags.has('destroyed')) { if (want.startsWith('none') && (r.state.reports || []).some(q => /robz_end_fire/.test(q.text))) f++; else d++; } if (['trackleft', 'trackright'].some(p => r.state.parts.has(p) && r.state.parts.get(p).damage)) t++; for (const a of L.alertsOf(r)) al.add(a); } return { d: d / k, t: t / k, f: f / k }; };
    const fits = r => (want.startsWith('all') ? r.d >= .95 : want.startsWith('few') ? r.d <= .5 : r.d <= .02) && (!want.includes('track') || r.t >= .8);
    let r = go(N, 11), k = N; if (!fits(r)) { k = N * 4; r = go(k, 977); }
    const id = ch + ' ' + n + ' ' + place; K.value(id + ' knocked out', r.d); K.value(id + ' track broken', r.t); if (r.f) K.value(id + ' burns out later (engine fire)', r.f);
    K.put(id, fits(r), { all: 'knocked out, at least 0.95', few: 'knocked out, at most 0.5', none: 'never knocked out' }[want.split(' ')[0]] + (want.includes('track') ? ', track broken at least 0.8' : ''), 'knocked out ' + L.r4(r.d) + ', track broken ' + L.r4(r.t) + ' (' + k + ' samples)', W_);
    K.is(id + ': alerts', [...al].filter(a => /goliath|he_class_by_energy|canister_ring/.test(a)).join(' '), '', W_);
  }
  // one satchel at the track, both sides; at 2.5 m, and with dynamite at 1 m, the first one leaves a heavy track whole, as before
  const first = (n, ch, m, side) => {
    const U = C.unit(S, n); if (!ctxs.has(n)) ctxs.set(n, sim.open(U.key, { src: S.src, shared: true, entityGeometry: true }));
    const ctx = ctxs.get(n), c = sim.centre(ctx), ray = where(ctx, 'beside ' + m + ' m'); if (side === 'right') ray.origin[1] = 2 * c[1] - ray.origin[1];
    const c2 = Object.assign(charge(S, 'satchel'), ch === 'satchel' ? {} : { name: ch, tags: [ch, 'grenade', 'throwable', 'missile'] });   // dynamite has the layers of the satchel
    const runs = fx.effects(ctx, c2, 100, ray, { samples: N, seed: 21, rng: fx.mulberry(21), states: Array.from({ length: N }, () => fx.cloneState(U.start)), spawn: false, keepRuns: true, lib: S.lib, until: 60 }).runs;
    const share = f => L.r4(runs.filter(r => f(r.state)).length / N), off = p => share(s => s.parts.has(p) && s.parts.get(p).damage);
    return 'track there ' + off('track' + side) + ', other track ' + off(side === 'left' ? 'trackright' : 'trackleft') + ', knocked out ' + share(s => s.tags.has('destroyed'));
  };
  const W1 = 'robz_nearmiss.inc robz_sc_track';
  for (const n of ONE) for (const side of ['left', 'right']) K.is('one satchel 1 m beside ' + n + ', ' + side, first(n, 'satchel', 1, side), 'track there 1, other track 0, knocked out 0', W1);
  for (const n of ['panther', 'tiger', 'kv1']) {
    K.is('one satchel 2.5 m beside ' + n, first(n, 'satchel', 2.5, 'left'), 'track there 0, other track 0, knocked out 0', W1);
    K.is('one dynamite 1 m beside ' + n, first(n, 'dynamite', 1, 'left'), 'track there 0, other track 0, knocked out 0', W1);
  }
  // a 20 mm HE hit just before (0.05 s) must not save the vehicle from the charge (safety_pool.inc sm_bh, robz_nearmiss.inc robz_nm_charge)
  for (const [ch, n, place] of [['satchel', 'm4a1', 'engine deck'], ['goliath', 'm4a1', 'beside 1 m'], ['goliath', 'tiger', 'beside 1 m']]) {
    const U = C.unit(S, n); if (!ctxs.has(n)) ctxs.set(n, sim.open(U.key, { src: S.src, shared: true, entityGeometry: true })); const ctx = ctxs.get(n), c = sim.centre(ctx), rng = fx.mulberry(5), o = { seed: 1, rng, spawn: false, keepRuns: true, lib: S.lib };
    const hit = sim.shellFrom({ weapon: '20mm_flak38', ammo: 'fg' }, { src: S.src }), ray = sim.rayFrom(ctx, 180, 3, c);
    const a = fx.effects(ctx, hit, 60, ray, Object.assign({ samples: N, states: Array.from({ length: N }, () => fx.cloneState(U.start)), until: .05 }, o)).runs.map(r => r.state), marked = a.filter(s => s.tags.has('sm_bh')).length;
    const b = fx.effects(ctx, charge(S, ch), 100, where(ctx, place), Object.assign({ samples: N, states: a, until: 60 }, o)).runs, id = '20 mm hit on ' + n + ', then ' + ch + ' ' + place;
    K.put(id + ': the small HE mark was on', marked >= N * .9, 'at least 0.9', L.r4(marked / N), 'safety_pool.inc robz_sm_mark'); K.is(id + ': knocked out', L.r4(b.filter(r => r.state.tags.has('destroyed')).length / N), 1, 'robz_nearmiss.inc robz_nm_charge');
  }
  // the energy steps of the Goliath: 25 kills all, 12 light armour, guns and trucks, 3 trucks only
  const LIGHT = ['t70', '222', 'truck', 'pak'], HEAVY = ['t34', 'tiger'];
  for (const [e, kills] of [[25, LIGHT.concat(HEAVY)], [12, LIGHT], [3, ['truck']]]) for (const n of LIGHT.concat(HEAVY)) {
    const U = C.unit(S, n), W = L.luck(S, U, null, () => false), v = C.place(L, U, 'hull') || U.volumes[0].name, before = W.state.tags.has('nm_dh');
    L.blast(W, 'blast_hit', v, e, TAGS.goliath.split(' ')); const kill = W.state.tags.has('nm_dh') && !before;
    K.is('goliath energy ' + e + ' at ' + n + ': kill rule', kill, kills.includes(n), 'robz_nearmiss.inc robz_nm_goliath');
  }
}
module.exports = { about: 'Goliath and satchel charge on real armour shapes, and the energy steps', run,
  breaks: [{ what: 'one satchel no longer breaks a heavy track (robz_nearmiss.inc robz_sc_track, the state before N-902)', edits: [{ file: 'robz_nearmiss.inc', from: 'stuff "satchel"', to: 'stuff "zz_none"' }] }, { what: 'Goliath energy step 9.5 for light armour set to 13 (robz_nearmiss.inc)', edits: [{ file: 'robz_nearmiss.inc', from: 'else min_energy 9.5', to: 'else min_energy 13' }] }] };

// burst: fired shells on the real armour shapes: near bursts of 75 to 203 mm, and small HE on the engine deck and from the rear.
// A burst of a fired shell carries the words of the GUN, not of the shell (engine: eBullet::Detonate). This group does the same.
// Expected: owner rules of 2026-12-22: a first near burst never knocks out (2026-12-26: trucks and guns from 75 mm up yes, light open vehicles from 88 mm up seldom, robz_nearwear.inc), a larger shell is not weaker than a smaller one,
// a 105 mm shell is never worse than a 150 mm one at the same distance (knock-out, engine, crew), HE of 20 to 57 mm only damages. Text: BALANCE.md. Samples: 24 per cell, 48 in the comparisons, always the same seed.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const sim = require(L.TOOLS + '/armorsim/sim.js'), fx = require(L.TOOLS + '/armorsim/effects.js'), ia = require(L.TOOLS + '/iasim/iasim.js');
const N = 24, W_ = 'robz_nearmiss.inc robz_nm_shell, robz_nm_small, robz_nm_light_class, robz_nearmiss_cap.inc';
// guns by name: [weapon and ammo of the blast layers, gun file whose words the burst carries]. The words are read from the gun file of the mod
// (common.js gunWords), so a class word (gc_he075 to gc_he203) that is lost there shows up here. 2026-12-31, was: words written by hand, without gc_he075.
// gun2 = a gun of the second kind (gun2.pattern, gun2_art.pattern: no word gun). HVAR = the rockets of the P-51
const GUNS = {
  '105 mm gun2':    ['105mm_l31', 'fg', 'gun/105mm_l31_2'],
  '76 mm gun2':     ['76mm_zis3', 'fg', 'gun/76mm_zis3_2'],
  '88 mm gun2':     ['88mm_flak36', 'fg', 'gun/88mm_flak36_2'],
  'HVAR':           ['105mm_l31', 'fg', 'reactive/arl_mustang'],
  '75 mm':          ['75mm_pak40', 'fg', 'gun/75mm_pak40'],
  '105 mm':         ['105mm_l31', 'fg', 'gun/105mm_l31'],
  '122 mm':         ['122mm_m30', 'fg', 'gun/122mm_m30'],
  '150 mm':         ['150mm_sfh18', 'fg', 'gun/150mm_sfh18'],
  '150 mm StuH 43': ['150mm_stuh43', 'fg', 'gun/150mm_stuh43'],
  '203 mm':         ['203mm_gun', null, 'gun/203mm_gun'],
  '20 mm':          ['20mm_flak38', 'fg', 'gun/20mm_flak38'],
  '37 mm':          ['37mm_pak36', 'fg', 'gun/37mm_pak36'],
  '57 mm':          ['57mm_zis2', 'fg', 'gun/57mm_zis2'],
};
// highest chance that a first near burst knocks out a half-track, armoured car or light open top, by class word (BALANCE.md 0zzzzzzzzz_A, owner 2026-12-26
// "Do R3, R4, R9": 105 mm 4 to 15 %, 150 mm 8 to 30 %, 203 mm 8 to 35 %; 88 mm at 1 m 8 % in its table; 75 and 76 mm none). Every other tank: none, the Nimrod too (word medium)
const LIGHT = { gc_he105: .15, gc_he150: .30, gc_he203: .35 }, LIGHT_88 = .08;
const room = (p, n) => p ? p + 2.5 * Math.sqrt(p * (1 - p) / n) : 0;   // what n samples may show by luck
function run(S, K) {
  const ctxs = new Map(), shells = new Map(), fire = ia.fire; let words = null;
  const ctxOf = n => { if (!ctxs.has(n)) { const U = C.unit(S, n), x = sim.open(U.key, { src: S.src, shared: true, entityGeometry: true }); if (x.error) throw new Error(n + ': ' + x.error); x.armor.tags = U.all; ctxs.set(n, { U, x }); } return ctxs.get(n); };
  const shell = g => { if (!shells.has(g)) { const s = sim.shellFrom({ weapon: GUNS[g][0], ammo: GUNS[g][1] }, { src: S.src }); if (s.error) throw new Error(g + ': ' + s.error); shells.set(g, s); } return shells.get(g); };
  const hits = (x, p, q) => sim.hitsOf(x, { origin: [p, q, 400], dir: [0, 0, -1] });
  // three points along the side of the vehicle, m metres from its edge
  const beside = (x, m) => { const c = sim.centre(x), o = []; for (const dx of [0, -25, 25]) for (let k = 500; k > 0; k--) { const y = c[1] - k * .5; if (hits(x, c[0] + dx, y).length) { o.push({ origin: [c[0] + dx, y - m * 20, 8], dir: [0, 0, -1], ground: 7.9 }); break; } } return o; };
  const deck = x => { const e = sim.aimVolume(x, 'engine'), o = []; for (const [dx, dy] of [[0, 0], [8, 0], [-8, 0], [0, 8], [0, -8], [14, 4], [14, -4], [-14, 0]]) { const h = hits(x, e[0] + dx, e[1] + dy); if (h.length) o.push({ origin: [e[0] + dx, e[1] + dy, 400 - Math.min(...h.map(q => q.distanceM * 20)) + 200], dir: [0, 0, -1] }); } return o; };
  // share knocked out after each of n hits
  const part = (s, re) => [...s.parts].some(([k, a]) => re.test(k) && a.damage >= 1);
  // engine and driver: out, or the vehicle knocked out. Its crew leaves alive and later rolls end, so counting the dead alone made the shell that
  // knocks out more often look weaker (251: 105 mm 0.75, 150 mm 0.42). 2026-12-31, was: the dead alone
  const gone = s => s.tags.has('destroyed');
  const go = (name, g, rays, n, N = 24) => {
    const { U, x } = ctxOf(name), rng = fx.mulberry(77), out = [], held = new Set(); let st = Array.from({ length: N }, () => fx.cloneState(U.start)); words = { tags: new Set(C.gunWords(S, GUNS[g][2])) };
    for (let h = 0; h < n; h++) {
      const next = []; rays.forEach((ray, r) => { const idx = st.map((_, i) => i).filter(i => (i + h * 3) % rays.length === r); if (!idx.length) return;
        const R = fx.effects(x, shell(g), 100, ray, { samples: idx.length, seed: 1, rng, states: idx.map(i => st[i]), spawn: false, keepRuns: true, lib: S.lib, until: 60 }); idx.forEach((i, j) => { next[i] = R.runs[j].state; for (const a of L.alertsOf(R.runs[j])) held.add(a); }); });
      st = next; out.push(st.filter(s => s.tags.has('destroyed')).length / N);
    }
    return { out, al: held, engine: st.filter(s => gone(s) || part(s, /^engine$/)).length / N, crew: st.filter(s => gone(s) || s.crew.allDead || [...s.crew.dead].some(q => /driver/.test(q))).length / N, gear: st.filter(s => part(s, /^(track|wheel)/)).length / N };
  };
  ia.fire = (W, ev, c) => fire(W, ev, c && c.blast && words && c.source ? Object.assign({}, c, { source: words }) : c);
  try {
    // first near burst: none, but for light open vehicles (LIGHT). Third burst: a 105 mm one is no worse than a 150 mm one (0.17 beside a T-70) with room for 24 samples
    for (const [n, m, gs] of [['t70', 1, ['75 mm', '105 mm', '122 mm', '150 mm StuH 43', '203 mm']], ['t70', 2, ['105 mm']], ['hago', 2, ['105 mm']], ['lvt4', 1, ['105 mm', '105 mm gun2', '76 mm gun2', '150 mm']], ['nimrod', 1, ['105 mm', '88 mm gun2']], ['tacam_t60', 1, ['105 mm gun2', '76 mm gun2', 'HVAR']], ['222', 1, ['105 mm', '105 mm gun2', '76 mm gun2']], ['truck', 1, ['57 mm']]]) {
      const rays = beside(ctxOf(n).x, m);
      for (const g of gs) { const r = go(n, g, rays, n === 't70' && g === '105 mm' ? 3 : 1), id = n + ' ' + g + ' beside, ' + m + ' m';
        const w = C.gunWords(S, GUNS[g][2]), U = ctxOf(n).U, light = U.all.includes('armored_car') || (U.all.includes('light') && U.start.tags.has('op_top'));
        const most = !light ? 0 : g === '88 mm gun2' ? LIGHT_88 : LIGHT[w.find(x => LIGHT[x])] || 0;
        K.below(id + ': knocked out by the first burst', L.r4(r.out[0]), room(most, N), W_ + ', robz_nearwear.inc robz_nw_table_light');
        if (light && g === '150 mm') K.put(id + ': can knock out', r.out[0] > 0, 'over 0', L.r4(r.out[0]), 'robz_nearwear.inc robz_nw_table_light');
        if (r.out.length > 1) K.below(id + ': knocked out after the third burst', r.out[2], .25, W_);
        K.is(id + ': alerts', [...r.al].filter(a => /floor_hull_left|floor_break_missing|nm_band_gap|nm_family|pool_stuck/.test(a)).join(' '), '', W_); }
    }
    for (const [g, least] of [['75 mm', .1], ['105 mm', .5], ['150 mm', .6]]) { const r = go('truck', g, beside(ctxOf('truck').x, 1), 1); K.put('truck ' + g + ' beside, 1 m: destroyed by the first burst', r.out[0] >= least, 'at least ' + least, L.r4(r.out[0]), 'robz_nearwear.inc: truck'); }
    // three bursts: 105 mm against 150 mm at the same distance; 0.1 room for 48 samples. A 75 mm shell reaches the running gear
    for (const [n, m] of [['t70', 1], ['t70', 2], ['222', 1], ['251', 1], ['truck', 1], ['truck', 3]]) {
      const rays = beside(ctxOf(n).x, m), a = go(n, '105 mm', rays, 3, 48), b = go(n, '150 mm', rays, 3, 48), id = n + ' beside, ' + m + ' m, three bursts, 105 mm not above 150 mm: ';
      K.below(id + 'knocked out', a.out[2], b.out[2] + .1, W_); K.below(id + 'engine', a.engine, b.engine + .1, W_); K.below(id + 'driver', a.crew, b.crew + .1, W_);
      K.put(n + ' beside, ' + m + ' m: 105 mm hurts tracks or tyres', a.gear >= .2, 'at least 0.2', L.r4(a.gear), W_);
    }
    { const r = go('t70', '75 mm', beside(ctxOf('t70').x, 1), 3, 48); K.put('t70 75 mm beside, 1 m: a small chance on the tracks', r.gear > 0 && r.gear < .5, '0 to 0.5', L.r4(r.gear), W_); K.is('t70 75 mm beside: engine untouched', L.r4(r.engine), 0, W_); }
    { const r = go('t70', '150 mm', beside(ctxOf('t70').x, 8), 3, 48); K.put('t70 150 mm beside, 8 m: tracks still hurt', r.gear > .02, 'over 0.02', L.r4(r.gear), 'robz_nearmiss_cap.inc robz_nm_far'); }
    // small HE on the deck and from the rear: three hits never knock out through 15 mm and more; 75 mm still can
    const P_ = 'safety_pool.inc robz_sm_mark, robz_pool_floor_test';
    for (const n of ['m4a1', 't34']) for (const g of ['20 mm', '57 mm']) K.is(n + ' ' + g + ' HE on the engine deck: knocked out after three hits', L.r4(go(n, g, deck(ctxOf(n).x), 3).out[2]), 0, P_);
    K.put('m4a1 75 mm HE on the engine deck: can still knock out in three hits', go('m4a1', '75 mm', deck(ctxOf('m4a1').x), 3).out[2] >= .4, 'at least 0.4', 'less', P_);
  } finally { ia.fire = fire; }
}
module.exports = { about: 'near bursts of 75 to 203 mm and small HE on the deck, on real armour shapes', run,
  breaks: [{ what: 'small HE mark of a side without a plate taken off (safety_pool.inc robz_sm_mark)', edits: [{ file: 'tank/safeties/safety_pool.inc', from: '{if stuff "size_minimum"\r\n\t\t{if tagged "%t_5"', to: '{if stuff "size_none"\r\n\t\t{if tagged "%t_5"' }] }] };

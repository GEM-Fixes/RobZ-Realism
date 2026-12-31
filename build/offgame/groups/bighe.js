// bighe: a direct hit by 149 mm and bigger HE: knock-out, parts, one crew roll, shock.
// Expected: BALANCE.md part 4 (heavy HE) and notes/robz-heavy-he-build-E.md. "150" = 149 to 175 mm, "203" = bigger.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const W_ = 'safety_bighe.inc';
// first hit: chance of a knock-out, 150 mm and 203 mm
const FIRST = {
  '222': { 'hull front': [1, 1], 'hull left': [1, 1] }, t70: { 'hull front': [1, 1], 'turret front': [1, 1] },
  t34: { 'hull front': [.65, 1], 'hull left': [.65, 1], 'turret front': [.65, 1] },
  pz4h: { 'hull front': [.65, 1], 'hull left': [1, 1], 'hull back': [1, 1] }, stug: { 'hull front': [.65, 1], 'hull left': [1, 1] },
  tiger: { 'hull front': [.4, 1], 'hull left': [.4, 1], 'hull back': [.4, 1], 'turret left': [.4, 1] },
  is2: { 'hull front': [.4, 1], 'hull left': [.4, 1] },
};
// hits of 150 mm until out by steps alone. The last step is 1 in 2 per hit and sure one hit later (BALANCE.md 0zzzzzzzzzM),
// so the unlucky count may be one higher, never more
const COUNT = { t34: { 'hull front': 2, 'hull left': 2 }, pz4h: { 'hull front': 2 }, tiger: { 'hull front': 4, 'hull left': 2, 'hull back': 2 } };
const CREW = ['driver', 'gunner', 'charger', 'commander', 'gunner2'];

function run(S, K) {
  for (const n in FIRST) for (const p in FIRST[n]) for (const [i, s] of [[0, 'he150'], [1, 'he203']]) {
    const U = C.unit(S, n), [w, side] = p.split(' '), v = C.place(L, U, w), t = C.shell(S, s);
    const c = L.chances(S, U, null, W => { L.hit(W, v, side, t); L.run(W, 5); }, ['knocked out', 'alert robz_bighe_double', 'alert robz_bighe_part_unknown', 'alert robz_bighe_class_unknown'], { load: 'none', explosiveAmount: 0 });
    K.near([n, p, s, 'knocked out by the first hit'].join(' '), c.get('knocked out').p, FIRST[n][p][i], .002, W_ + ' robz_bighe_class, rolls ' + c.get('knocked out').rolls.join(' '));
    for (const a of ['robz_bighe_double', 'robz_bighe_part_unknown', 'robz_bighe_class_unknown']) K.near([n, p, s, 'no alert', a].join(' '), c.get('alert ' + a).p, 0, 0, W_);
  }
  for (const n in COUNT) for (const p in COUNT[n]) {
    const U = C.unit(S, n), [w, side] = p.split(' '), count = lucky => { const W = L.luck(S, U, null, r => lucky && /^safety_(pool|rungs)/.test(r.file)); let k = 0; while (++k < 9) { L.hit(W, C.place(L, U, w), side, C.shell(S, 'he150')); L.run(W, 20); if (W.state.tags.has('destroyed')) break; } return k; };
    const fast = count(true), slow = count(false);
    K.is(n + ' ' + p + ' he150 hits until out, last step lucky', fast, COUNT[n][p], W_ + ' robz_bighe_heavy, robz_bighe_medium');
    K.below(n + ' ' + p + ' he150 hits until out, last step unlucky', slow, COUNT[n][p] + 1, W_ + ' robz_bighe_heavy, robz_bighe_medium');
  }
  // parts and the crew roll, on a tank that lives: Tiger I
  const U = C.unit(S, 'tiger'), cell = (p, s) => { const [w, side] = p.split(' '); return L.chances(S, U, null, W => { L.hit(W, C.place(L, U, w), side, C.shell(S, s)); L.run(W, 5); }, ['transmission destroyed', 'transmission hurt', 'trackleft destroyed', 'trackleft hurt', 'gun hurt', 'engine destroyed', 'engine hurt', 'knocked out']); };
  const hf = cell('hull front', 'he150'), hl = cell('hull left', 'he150'), hb = cell('hull back', 'he150');
  K.near('tiger hull front he150 gearbox destroyed', hf.get('transmission destroyed').p, .2, .002, W_ + ' robz_bighe_trans');
  K.near('tiger hull front he150 gearbox hurt', hf.get('transmission hurt').p, .2 + .8 * .6, .002, W_ + ' robz_bighe_trans');
  K.near('tiger hull left he150 left track destroyed', hl.get('trackleft destroyed').p, .2, .002, W_ + ' robz_bighe_track');
  K.near('tiger hull left he150 left track hurt', hl.get('trackleft hurt').p, .2 + .8 * .6, .002, W_ + ' robz_bighe_track');
  K.near('tiger hull back he150 engine hurt', hb.get('engine hurt').p, 1, .002, W_ + ' robz_bighe_engine');
  K.near('tiger hull back he150 engine destroyed', hb.get('engine destroyed').p, .1, .002, W_ + ' robz_bighe_engine');
  // shock: the vehicle stands still for the whole time
  for (const [s, sec] of [['he150', 12], ['he203', 15]]) {
    const W = L.luck(S, U, null, () => false); L.hit(W, C.place(L, U, 'hull'), 'left', C.shell(S, s)); L.run(W, .3);
    if (s === 'he203') { K.value('tiger hull left he203 shock', W.state.stunned); continue; }
    K.is('tiger hull left ' + s + ' crew stunned at 0.3 s', !!(W.state.stunned || W.state.tags.has('robz_stun')), true, W_ + ' crew_shock');
    L.run(W, sec + 6); K.is('tiger hull left ' + s + ' stun over at ' + (sec + 6) + ' s', !!(W.state.stunned || W.state.tags.has('robz_stun')), false, W_ + ' crew_shock');
  }
}
// The review of the bug list of 2026-12-22 (B-4, B-7): which hits count as the front, and the men of a casemate
function review(S, K) {
  const no = { load: 'none', explosiveAmount: 0 }, U = n => S.unit(n, 'tank_heavy');
  const first = (V, v, side, s, want = 'knocked out') => L.one(S, V, null, W => { L.hit(W, v, side, C.shell(S, s)); L.run(W, 5); }, want, no);
  const steps = (V, v, side, s) => { const W = L.luck(S, V, null, () => false, no); L.hit(W, v, side, C.shell(S, s)); L.run(W, 5); return [...W.state.tags].filter(t => /^w[pq]_(body|turret|mantlet)_/.test(t)).sort().join(' '); };
  // M26, M26E4: the label right is the nose for hull plates only. The right track counts as the left track does
  for (const n of ['m26_pershing', 'm26e4']) { const V = U(n), R = W_ + ' robz_bighe_direct, face';
    for (const s of ['he150', 'he203']) { K.is(n + ' ' + s + ' on the right track from the right: hull wear as on the left track', steps(V, 'trackright', 'right', s), steps(V, 'trackleft', 'left', s), R);
      K.near(n + ' ' + s + ' on the right track: knocked out by the first hit', first(V, 'trackright', 'right', s), s === 'he203' ? .35 : 0, .002, R); }   // owner 2026-12-26 "Do R3, R4, R9": 0.35 on the track of a heavy tank. Was: 1
    K.near(n + ' he150 on the right track: driver dead', first(V, 'trackright', 'right', 'he150', 'dead driver'), 0, .002, R);
  }
  // M26E4: the plates added on the nose and before the mantlet are met first, whatever their label says. As the bare M26
  const E = U('m26e4'), P = U('m26_pershing'), R = 'safety_pool.inc robz_pool_nose_plate';
  for (const s of ['he75', 'he105', 'he150', 'he203']) { for (const [v, side] of [['shield1', 'left'], ['shield2', 'back'], ['shield3', 'front'], ['shield4', 'front']]) K.is('m26e4 ' + s + ' on ' + v + ' (label ' + side + '): wear as on the nose of the M26', steps(E, v, side, s), steps(P, 'body1', 'front', s), R);
    K.is('m26e4 ' + s + ' on the plate before the mantlet: wear as on the mantlet of the M26', steps(E, 'shield5', 'top', s), steps(P, 'mantlet', 'front', s), R); }
  K.near('m26e4 nose plate he203: knocked out by the first hit', first(E, 'shield2', 'back', 'he203'), 1, .002, R);
  // casemate: a mantlet hit that knocks it out rolls the three men behind the gun, 0.5 each. One that does not: the gunner alone
  for (const [n, folder] of [['stug3g', 'tank_medium'], ['su85', 'tank_medium']]) { const V = S.unit(n, folder), v = C.place(L, V, 'mantlet'), T = W_ + ' bq_cm';
    for (const m of ['gunner', 'charger', 'commander']) K.near(n + ' mantlet he203: ' + m + ' dead', first(V, v, 'front', 'he203', 'dead ' + m), .5, .002, T);
    K.near(n + ' mantlet he150: loader dead', first(V, v, 'front', 'he150', 'dead charger'), .65 * .5, .002, T); K.near(n + ' mantlet he150: gunner dead', first(V, v, 'front', 'he150', 'dead gunner'), .65 * .5 + .35 * .25, .002, T);
  }
}
module.exports = { about: 'direct hits of 150 and 203 mm HE: knock-out, parts, shock', run: (S, K) => { run(S, K); review(S, K); },
  breaks: [{ what: 'knock-out chance of 150 mm on medium armour 0.65 set to 0.5 (safety_bighe.inc)', edits: [{ file: 'tank/safeties/safety_bighe.inc', from: 'k(0.65)', to: 'k(0.5)' }] }] };

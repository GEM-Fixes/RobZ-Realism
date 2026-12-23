// wear: hits of 75, 105 and 122 mm HE on one place until the vehicle is out. The wear follows the plate at that place.
// Expected numbers: BALANCE.md, entry 0zzzzzzzzzM (2026-12-22), table "hits to knock out" and the vehicle table.
'use strict';
const L = require('../lib.js'), C = require('../common.js');

// place: side of the hit, then hits to knock-out as first-last for 75, 105 and 122 mm
const OUT = {
  t34:       { 'hull front': ['6-7', '3-4', '1-2'], 'hull left': ['5-6', '2-3', '1-2'], 'hull back': ['5-6', '2-3', '1-2'], 'turret front': ['6-7', '3-4', '1-2'] },
  tiger:     { 'hull front': ['17-19', '7-8', '4-5'], 'hull left': ['13-14', '6-7', '3-4'], 'hull back': ['13-14', '6-7', '3-4'], 'turret front': ['20-22', '9-10', '5-6'], 'turret left': ['13-14', '6-7', '3-4'] },
  is2:       { 'hull front': ['15-16', '7-8', '4-5'], 'hull left': ['13-14', '6-7', '3-4'], 'hull back': ['9-10', '4-5', '2-3'], 'turret front': ['15-16', '7-8', '4-5'] },
  tiger2:    { 'hull front': ['29-32', '12-13', '7-8'], 'hull left': ['13-14', '6-7', '3-4'], 'turret front': ['34-37', '16-17', '8-9'] },
  churchill: { 'hull front': ['29-32', '12-13', '7-8'], 'hull left': ['17-19', '7-8', '4-5'], 'hull back': ['7-8', '3-4', '1-2'], 'turret front': ['29-32', '12-13', '7-8'], 'turret left': ['15-16', '7-8', '4-5'] },
  pz4h:      { 'hull front': ['13-14', '6-7', '3-4'], 'hull left': ['2-3', '1-2', '1-1'], 'hull back': ['2-3', '1-1', '1-1'], 'turret front': ['7-8', '3-4', '1-2'], 'turret left': ['2-3', '1-2', '1-1'] },
  stug:      { 'hull front': ['13-14', '6-7', '3-4'], 'hull left': ['2-3', '1-2', '1-1'], 'hull back': ['7-8', '3-4', '1-2'] },
  kv1:       { 'hull front': ['15-16', '7-8', '4-5'], 'hull left': ['15-16', '7-8', '4-5'], 'hull back': ['11-12', '5-6', '3-4'] },
};
// vehicle out after hits on the engine; gun out after hits on the mantlet
const ENGINE = { kv1: ['11-12', '5-6', '3-4'], is2: ['9-10', '4-5', '2-3'], t34: ['5-6', '2-3', '1-2'], tiger: ['13-14', '6-7', '3-4'], pz4h: ['2-3', '1-1', '1-1'], stug: ['7-8', '3-4', '1-2'] };
const MANTLET = { kv1: [17, 7, 4], is2: [15, 7, 4], tiger2: [34, 16, 8], t34: [6, 3, 1], tiger: [20, 9, 5], pz4h: [7, 3, 1], stug: [7, 3, 1] };
// engine and gearbox by HE of 20 to 57 mm: [vehicle, part, side of the hit, 'hits until red, hits until destroyed'], figures of 2026-12-22
const SMALL = [['222', 'engine', 'back', '4 7'], ['m8', 'engine', 'back', '4 7'], ['222', 'transmission', 'front', '5 10'], ['m8', 'transmission', 'front', '5 10'], ['251', 'transmission', 'front', '5 10']];
const SHELLS = ['he75', 'he105', 'he122'];
const WEAR = /^safety_(pool|rungs)\.inc$/;

// number of hits until done(state); only the rolls of the wear files may succeed (lucky) or none (unlucky)
function hits(S, U, vol, side, tags, lucky, done, max) {
  const W = L.luck(S, U, null, r => lucky && WEAR.test(r.file));
  for (let n = 1; n <= max; n++) { L.hit(W, vol, side, tags); if (done(W)) return n; L.run(W, 20); if (done(W)) return n; }
  return 'never in ' + max;
}
const range = (S, U, v, side, t, done) => hits(S, U, v, side, t, true, done, 45) + '-' + hits(S, U, v, side, t, false, done, 45);
const out = W => W.state.tags.has('destroyed');

function run(S, K) {
  for (const n of Object.keys(OUT)) {
    const U = C.unit(S, n);
    for (const p of Object.keys(OUT[n])) { const [w, side] = p.split(' '); SHELLS.forEach((s, i) => K.is(n + ' ' + p + ' ' + s + ' hits until out', range(S, U, C.place(L, U, w), side, C.shell(S, s), out), OUT[n][p][i], 'safety_rungs.inc and safety_pool.inc, plate ' + [...U.tags].filter(t => /^sg[frst]/.test(t)).join(' '))); }
    if (ENGINE[n]) SHELLS.forEach((s, i) => K.is(n + ' engine hit ' + s + ' hits until the vehicle is out', range(S, U, 'engine', 'back', C.shell(S, s), out), ENGINE[n][i], 'safety_pool.inc, engine pool'));
    if (MANTLET[n]) SHELLS.forEach((s, i) => K.is(n + ' mantlet ' + s + ' hits until the gun is out', hits(S, U, C.place(L, U, 'mantlet'), 'front', C.shell(S, s), false, W => L.partIs(W, 'gun') !== 'work', 45), MANTLET[n][i], 'safety_pool.inc, mantlet pool'));
    for (const a of ['robz_pool_turret_tag_missing', 'robz_pool_side_tag_missing', 'robz_wp_level_missing']) {
      const W = L.luck(S, U, null, () => false); for (const [v, d] of [['hull', 'front'], ['hull', 'left'], ['hull', 'back'], ['turret', 'left']]) { const x = C.place(L, U, v); if (x) { L.hit(W, x, d, C.shell(S, 'he75')); L.run(W, 5); } }
      K.is(n + ' no alert ' + a, L.alertsOf(W).includes(a), false, S.alerts.get(a) ? S.alerts.get(a).file + ':' + S.alerts.get(a).line : 'safety_pool.inc');
    }
  }
  // 20 to 57 mm HE never takes a vehicle out by wear through 15 mm or more
  for (const [n, side] of [['t70', 'left'], ['t34', 'left'], ['pz4h', 'back'], ['stug', 'left'], ['tiger', 'left']]) for (const s of ['he20', 'bullet37.fg']) {
    const U = C.unit(S, n), W = L.luck(S, U, null, r => WEAR.test(r.file)); let k = 0;
    while (k++ < 60 && !out(W)) { L.hit(W, C.place(L, U, 'hull'), side, C.shell(S, s)); L.run(W, 5); }
    K.is(n + ' side ' + s + ' 60 hits, out by wear', out(W), false, 'safety_pool.inc, cap of the small class');
  }
  // 20 to 57 mm HE on the engine or gearbox itself, wear alone (no roll succeeds): hits until red, hits until destroyed. A red part can be destroyed,
  // a working one never in one hit (owner 2026-12-22: "Destroying already damaged should be the case no?")
  for (const [n, p, side, want] of SMALL) for (const s of ['he20', 'bullet37.ger.fg', 'bullet57.fg']) {
    const U = C.unit(S, n), W = L.luck(S, U, null, () => false); let red = 0, black = 0;
    for (let i = 1; i <= 40 && !black && !out(W); i++) { L.hit(W, p, side, C.shell(S, s)); L.run(W, 5); const d = L.partIs(W, p); if (d !== 'work') red = red || i; if (d === 'destroyed') black = i; }
    K.is(n + ' ' + p + ' ' + s + ', wear alone: red at hit, destroyed at hit', red + ' ' + black, want, 'safety_pool.inc robz_wp_full_' + p);
  }
}
module.exports = { about: 'hits of 75 to 122 mm HE until the vehicle, the engine or the gun is out, by plate', run,
  breaks: [{ what: 'plate tag of 100 mm read as 60 mm (safety_pool.inc)', edits: [{ file: 'tank/safeties/safety_pool.inc', from: 'sgf_100', to: 'sgf_1000' }] },
    { what: 'small HE leaves a red engine red again (safety_pool.inc)', edits: [{ file: 'tank/safeties/safety_pool.inc', from: '{if tagged "sg_nw_engine" {tags remove "wp_engine_10"}', to: '{if tagged "sg_c_small" {tags remove "wp_engine_10"}' }] }] };

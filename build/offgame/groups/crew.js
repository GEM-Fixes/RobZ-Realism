// crew: roof machine gun, engine switch, dead engine, broken AA gun. Expected: CHANGES.md 2026-12-22 and open items N-913 to N-918.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const on = (W, w) => W.state.weapons.get(w) !== false, drives = W => W.state.chassis !== false;
function run(S, K) {
  const R = 'tank.inc blast_hit and bullet_hit, commander_down';
  for (const n of ['tiger', 'pz4h', 't34']) {
    const U = C.unit(S, n), all = () => L.luck(S, U, null, r => r.p === .8), shot = W => L.hit(W, C.place(L, U, 'hull'), 'front', ['bullet', 'mgun']);
    let W = all(); shot(W); L.run(W, 2); K.is(n + ' hit by a bullet: roof MG at 2 s', on(W, 'mgun'), false, R); L.run(W, 12); K.is(n + ' hit by a bullet: roof MG at 14 s', on(W, 'mgun'), true, R);
    W = all(); shot(W); L.run(W, 8); L.call(W, 'zz_shock15'); L.run(W, 6); K.is(n + ' gunner down, crew stun of 15 s from 8 s on: roof MG at 14 s', on(W, 'mgun'), false, R + ', robz_stun'); L.run(W, 20); K.is(n + ' the same: roof MG at 34 s', on(W, 'mgun'), true, R + ', end of the stun');
    K.near(n + ' hit by a bullet: chance that the gunner ducks', L.one(S, U, null, X => { shot(X); }, 'tag commander_down'), .8, .002, R);
  }
  const E = 'vehicle.inc enginetoggle, car.inc and vehicle.inc check_work_mover, tag robz_engine_off';
  for (const [n, p] of [['truck', 'wheelleft1'], ['251', 'wheelleft1'], ['222', 'wheelleft1'], ['t34', 'trackleft']]) {
    const U = C.unit(S, n), W = L.luck(S, U, null, () => false); K.is(n + ' at the start: drives', drives(W), true, E);
    L.call(W, 'enginetoggle'); L.run(W, 3); K.is(n + ' engine switched off: drives', drives(W), false, E);
    L.part(W, p, 1); L.run(W, 3); L.part(W, p, 0); L.run(W, 3); K.is(n + ' engine off, ' + p + ' broken and repaired: drives', drives(W), false, E);
    L.call(W, 'enginetoggle'); L.run(W, 5); K.is(n + ' engine switched on again: drives', drives(W), true, E);
    const X = L.luck(S, U, null, () => false); L.part(X, 'engine', 1); L.run(X, 2); L.part(X, p, 1); L.run(X, 2); L.part(X, p, 0); L.run(X, 5); K.is(n + ' engine broken, ' + p + ' broken and repaired: drives', drives(X), false, E);
    L.part(X, 'engine', 0); L.run(X, 8); K.is(n + ' engine repaired: drives', drives(X), true, E);
  }
  // 2026-12-22 (B-16): the button pressed again before the engine idles; (B-6): a hull break that is mended at once (tag sg_gbt)
  const runs = W => W.state.tags.has('zzidle'), I = 'vehicle.inc enginetoggle, engine_idle';
  require('./wheels.js').effects(S, () => {
  for (const n of ['truck', '222', 't34', 'moto']) {
    const U = C.unit(S, n), press = (...gaps) => { const W = L.luck(S, U, null, () => false); L.call(W, 'enginetoggle'); L.run(W, 6); for (const g of gaps) { L.call(W, 'enginetoggle'); L.run(W, g); } return W; };
    K.is(n + ' engine off, on: idles after 8 s', runs(press(8)), true, I);
    for (const g of [1, 2, 3.2, 4.5]) { const W = press(g, 10); K.is(n + ' engine off, on, off ' + g + ' s later: idles, drives', [runs(W), drives(W)].join(' '), 'false false', I); }
    const W = press(2, 6, 10); K.is(n + ' engine off, on, off, on: idles, drives', [runs(W), drives(W)].join(' '), 'true true', I);
  }
  const F = 'vehicle.inc on break body, tag sg_gbt', T = C.unit(S, 't34');
  for (const [held, want] of [[true, true], [false, false]]) {
    const W = L.luck(S, T, null, () => false); L.call(W, 'enginetoggle'); L.run(W, 6); L.call(W, 'enginetoggle'); L.run(W, 8); if (held) W.state.tags.add('sg_gbt').add('body_break');
    L.part(W, 'body', 1); L.run(W, 1); K.is('t34 hull break ' + (held ? 'held by the floor rule' : 'for good') + ': engine still heard', runs(W), want, F); if (held) K.is('t34 hull break held by the floor rule: hull', L.partIs(W, 'body'), 'work', F);
  }
  });
  for (const n of ['aa', 'pak']) {
    const U = C.unit(S, n), W = L.luck(S, U, null, () => false); L.part(W, 'gun', 1); L.run(W, 3); K.is(n + ' gun broken: fires', on(W, 'gun'), false, 'cannon.inc gun on break');
    L.call(W, 'update_turret'); L.run(W, 20); K.is(n + ' gun broken, 20 s later: fires', on(W, 'gun'), false, 'cannon.inc'); L.part(W, 'gun', 0); L.run(W, 5); K.is(n + ' gun repaired: fires', on(W, 'gun'), true, 'cannon.inc gun on repair');
  }
  // machine gun stands fire from the place mgun (2026-12-22, N-879)
  for (const n of ['browning', 'maxim', 'mg42']) {
    const Q = 'cannon.inc mg_stan', U = C.unit(S, n), W = L.luck(S, U, null, () => false); K.is(n + ' stand at the start: fires', on(W, 'mgun'), true, Q);
    L.part(W, 'gun', 1); L.run(W, 3); K.is(n + ' stand, gun broken: fires', on(W, 'mgun'), false, Q); L.run(W, 20); K.is(n + ' stand, gun broken, 20 s later: fires', on(W, 'mgun'), false, Q);
    L.part(W, 'gun', 0); L.run(W, 5); K.is(n + ' stand, gun repaired: fires', on(W, 'mgun'), true, Q);
  }
}
module.exports = { about: 'roof machine gun, engine switch, dead engine, broken gun of AA and AT guns and of machine gun stands', run,
  breaks: [{ what: 'roof MG comes back also during a crew stun (tank.inc, vehicle.inc)', edits: [{ file: 'tank.inc', from: '{if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "mgun" 1}}', to: '{weapon_work "mgun" 1}' },
    { file: 'vehicle.inc', from: '{if tagged "robz_stun" else tagged "robz_wpn_off" else {weapon_work "%mgun" 1}}', to: '{weapon_work "%mgun" 1}' }] }] };

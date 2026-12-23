// fire: ammunition fire after a shell goes through, by the propellant load and the place of the racks.
// Expected: 0.425 x the share of the load (0.2 up to 0.15 of full, 0.5 up to half, 0.8 up to full, 1 from full on), only where racks are.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const BAND = { none: 0, a: .085, b: .2125, c: .34, d: .425, e: .425 };
const WHERE = 'safety_fire.inc and robz_cookoff_gen.inc, load bands';
function run(S, K) {
  for (const n of ['t70', 't34', 'pz4h', 'tiger', 'is2']) {
    const U = C.unit(S, n), p = {};
    for (const b in BAND) p[b] = L.one(S, U, null, W => { L.pierce(W, C.place(L, U, 'hull'), 'front', C.shell(S, 'ap75')); L.run(W, 5); }, 'knocked out', { load: b });
    for (const b in BAND) if (b !== 'none') K.near(n + ' hull front, load band ' + b + ': ammunition fire', 1 - (1 - p[b]) / (1 - p.none), BAND[b], .002, WHERE);
  }
  const U = C.unit(S, 't34'), q = b => L.one(S, U, null, W => { L.pierce(W, C.place(L, U, 'turret'), 'back', C.shell(S, 'ap75')); L.run(W, 5); }, 'knocked out', { load: b }), none = q('none');
  for (const [b, want] of [['a', 0], ['b', 0], ['c', .34]]) K.near('t34 turret rear, load band ' + b + ': ammunition fire', 1 - (1 - q(b)) / (1 - none), want, .002, WHERE);
}
// B-3 and B-11 of notes/robz-script-bugs-2026-12-22.md
function faults(S, K) {
  // B-3: the breech fire asks for the ammunition fire by load, class number 300. 0.20 x the factor of the band; it never falls when more is aboard
  const U = C.unit(S, 't34'), G = 'general_scripts_defines.inc ammunition_loads', F = [[.1, 0], [.2, .15], [.3, .2], [.55, .232], [.65, .264], [.75, .296], [.85, .328], [.95, .36], [1.05, .4], [1.15, .466], [1.25, .532]];
  for (const [f, want] of F) K.near('B-3 t34 breech fire, ' + Math.round(f * 100) + ' percent of the class load: ammunition fire', L.one(S, U, null, W => { L.call(W, 'gun_breech_fire'); L.run(W, 5); }, 'knocked out', { explosiveAmount: 300 * f }), want, .002, G);
  // B-11: big crater (robz_big_crater) of Ha-To and Sturmtiger: its tags stand at the end only after an explosion with 40 kg or more aboard
  const crater = W => { const t = W.state.tags; return t.has('nx_ok') && !W.state.flags.has('crush') && !t.has('energy_overload') && ['nx_step7', 'nx_step6', 'nx_step5'].some(x => t.has(x)); };
  const text = S.src.get('resource/set/interaction_entity/tank.inc').toString('latin1').replace(/;[^\n]*/g, '');
  K.is('B-11 tank.inc: crater by blast step (12 m across for step 7 only)', [...text.matchAll(/tagged "nx_step([567])"\s*\("robz_big_crater" c\((\w+)\)\)/g)].map(m => m[1] + ' ' + m[2]).join(', '), Array(2).fill('7 crater_extra_big, 6 crater_big, 5 crater_big').join(', '), 'tank.inc on spawn_shellhole'); K.is('B-11 tank.inc: crater rows on the flag nothing sets', /\{if "big_explosion"/.test(text), false, 'tank.inc on spawn_shellhole');
  for (const [n, folder, few, full] of [['ha-to', 'btr', 60, 270], ['sturmtiger', 'tank_heavy', 60, 932]]) {
    const V = S.unit(n, folder), go = (ev, amount, crush) => { const W = L.luck(S, V, null, () => true, { explosiveAmount: amount }); if (crush) W.state.flags.add('crush'); L.call(W, ev); L.run(W, 100); return crater(W); };
    K.is('B-11 ' + n + ' big crater: full load, ammunition fire with a full load, nearly empty, crushed, quiet wreck', [go('explosion', full), go('robz_af_start', full), go('explosion', few), go('explosion', full, true), go('destroy_energy_overload', full)].join(' '), 'true true false false false', 'tank.inc on spawn_shellhole');
  }
}
module.exports = { about: 'ammunition fire by the propellant load and the place hit', run: (S, K) => { run(S, K); faults(S, K); },
  breaks: [{ what: 'fire chance 0.34 of a load of half to full set to 0.5 (safety_fire.inc)', edits: [{ file: 'tank/safeties/safety_fire.inc', from: '("robz_fire_try" p(0.34))', to: '("robz_fire_try" p(0.5))' }] }] };

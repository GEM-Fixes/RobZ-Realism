// stall: engine stall and stuck turret. The effects must not end each other early and must not start twice.
// Expected: BALANCE.md 0zzzzzzzzzN and open item N-869. The hooks zz_* of lib.js start the real handlers of the mod.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const drives = W => W.state.chassis !== false, turns = W => W.state.ik.get('turret') !== false;
// events: [second, function]. Returns the second at which the thing works again for good (0.5 s steps), or "never".
function back(S, U, events, works, lucky = false, until = 90) {
  const W = L.luck(S, U, null, () => lucky), ev = events.slice(); let last = 0, t = 0;
  for (; t <= until; t += .5) { while (ev.length && ev[0][0] <= t) ev.shift()[1](W); if (!works(W)) last = t + .5; L.run(W, .5); }
  return works(W) ? last : 'never';
}
const ev = n => W => L.call(W, n), fix = (p, d) => W => L.part(W, p, d);

function run(S, K) {
  const U = C.unit(S, 't34'), H = 'robz_crash.inc robz_engine_stall, vehicle.inc check_work_mover', T = 'safety_modules.inc robz_mod_turret_stick, tank.inc update_turret';
  const d = (n, e, want) => K.is(n, back(S, U, e, drives), want, H), r = (n, e, want) => K.is(n, back(S, U, e, turns), want, T);
  d('ram at 1 s: drives again at', [[1, ev('zz_ram')]], 7);
  d('ram at 1 s and again at 3 s: drives again at', [[1, ev('zz_ram')], [3, ev('zz_ram')]], 7);
  d('stall by a hit at 1 s: drives again at', [[1, ev('zz_stall')]], 11);
  d('stall by a hit at 1 s, crew shock at 2 s: drives again at', [[1, ev('zz_stall')], [2, ev('zz_shock5')]], 11);
  d('ram at 1 s, gearbox broken at 2 s and repaired at 5 s: drives again at', [[1, ev('zz_ram')], [2, fix('transmission', 1)], [5, fix('transmission', 0)]], 7);
  d('ram at 1 s, engine broken at 3 s: drives again', [[1, ev('zz_ram')], [3, fix('engine', 1)]], 'never');
  r('stick at 1 s: turns again at', [[1, ev('zz_stick')]], 31);
  r('stick at 1 s and again at 20 s: turns again at', [[1, ev('zz_stick')], [20, ev('zz_stick')]], 31);
  r('stick at 1 s, turret drive broken at 5 s and repaired at 20 s: turns again at', [[1, ev('zz_stick')], [5, fix('turret_drive', 1)], [20, fix('turret_drive', 0)]], 20);
  r('stick at 1 s, turret destroyed at 5 s: turns again', [[1, ev('zz_stick')], [5, fix('turret', 2)]], 'never');
  K.is('turret ring jammed at 1 s: turns again', back(S, U, [[1, ev('zz_ring')]], turns, true), 'never', T);
  const ring = L.chances(S, U, null, W => { L.call(W, 'zz_ring'); L.run(W, 1); }, ['turret_drive broken', 'tag robz_turr_stick']);
  K.near('turret hit in the bands of the ring: jam until repaired', ring.get('turret_drive broken').p, .15, .002, T);
  K.near('turret hit in the bands of the ring: stuck for 30 s', ring.get('tag robz_turr_stick').p, .25, .002, T);
  // 2026-12-22 (B-5): a part broken and repaired during a stun of the crew does not end the driving halt. The halt is half of the stun time
  for (const [n, p] of [['t34', 'trackleft'], ['t34', 'transmission'], ['222', 'wheelleft1'], ['222', 'transmission'], ['251', 'wheelleft1']]) {
    const V = C.unit(S, n), stun = n === 't34' ? ev('zz_shock15') : null, Q = 'check_work_mover, tags stopped and stopped1';
    if (stun) { const free = back(S, V, [[1, stun]], drives), hurt = back(S, V, [[1, stun], [2, fix(p, 1)], [4, fix(p, 0)]], drives); K.put(n + ' crew stun of 15 s: driving stops for some seconds', free > 5 && free < 20, '5 to 20 s', free, Q); K.is(n + ' crew stun, ' + p + ' broken and repaired in it: drives again at', hurt, free, Q); }
    // the halts themselves: held while the tag is on, free when it is gone and the drive is tested again
    for (const t of ['stopped', 'stopped1']) {
      const X = L.luck(S, V, null, () => false), at = []; X.state.tags.add(t); X.state.chassis = false;
      L.part(X, p, 1); L.run(X, 1); L.part(X, p, 0); L.run(X, 4); at.push(drives(X)); X.state.tags.delete(t); L.call(X, 'update_moveable'); L.run(X, 1); at.push(drives(X));
      K.is(n + ' halt ' + t + ', ' + p + ' broken and repaired: drives during, after', at.join(' '), 'false true', Q);
    }
  }
  // chances of a direct HE hit. Nine wear steps on the engine are step band 5 to 9
  const tag = (n, v, side, s, want, tags) => { const st = L.clone(U.start); tags.forEach(t => st.tags.add(t)); return L.chances(S, U, st, W => { L.hit(W, v, side, C.shell(S, s)); L.run(W, 1); }, want); };
  const eng = C.place(L, U, 'engine'), fresh = tag('', eng, 'back', 'he75', ['tag robz_stall'], []);
  K.near('t34 fresh engine, 75 mm HE: stall', fresh.get('tag robz_stall').p, 0, 0, 'safety_modules.inc robz_mod_stall');
  let W = L.luck(S, U, null, () => false), seen = 0; const list = [];
  for (let i = 1; i < 5; i++) { L.hit(W, eng, 'back', C.shell(S, 'he75')); L.run(W, 20); list.push(L.one(S, U, L.settle(W), X => { L.hit(X, eng, 'back', C.shell(S, 'he75')); L.run(X, 1); }, 'tag robz_stall')); }
  seen = Math.max(...list); K.near('t34 worn engine, 75 mm HE: highest stall chance of the next hit', seen, .3, .002, 'safety_modules.inc robz_mod_stall, chances by hit ' + list.map(L.r4).join(' '));
  W = L.luck(S, U, null, () => true); L.blast(W, 'blast_hit', 'body1', 5, C.shell(S, 'he105')); L.blast(W, 'blast', eng, 5, C.shell(S, 'he105')); L.run(W, 1);
  K.is('t34 near burst of 105 mm, every roll lucky: stall', W.state.tags.has('robz_stall'), false, 'safety_modules.inc robz_mod_stall');
  // the stuck turret: 0.4 in all, 0.15 lasting and 0.25 for 30 s, on a turret hit in the middle bands
  const tur = C.place(L, U, 'turret'); let best = [0, 0]; W = L.luck(S, U, null, () => false);
  for (let i = 0; i < 6; i++) {
    const c = L.chances(S, U, L.settle(W), X => { L.hit(X, tur, 'left', C.shell(S, 'he75')); L.run(X, 1); }, g => [g.has('tag robz_turr_stick') && 'stick', g.has('turret_drive broken') && 'jam'].filter(Boolean));
    const a = [c.get('jam') ? c.get('jam').p : 0, c.get('stick') ? c.get('stick').p : 0]; if (a[1] > best[1]) best = a; L.hit(W, tur, 'left', C.shell(S, 'he75')); L.run(W, 20);
  }
  K.value('t34 turret, 75 mm HE: jam', best[0]); K.value('t34 turret, 75 mm HE: stick', best[1]);
}
module.exports = { about: 'engine stall and stuck turret: times, overlaps and chances', run,
  breaks: [{ what: 'stall after a ram 6 s set to 5 s (robz_crash.inc)', edits: [{ file: 'robz_crash.inc', from: '"robz_engine_stall" args 6', to: '"robz_engine_stall" args 5' }] }] };

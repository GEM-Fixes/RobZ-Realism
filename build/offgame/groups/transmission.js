// transmission: every armoured car and half-track has one gearbox part that breaks, stops the vehicle and can be repaired. Trucks have none.
// Expected: CHANGES.md 2026-12-22, "armoured cars" (gearbox part).
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const drives = W => W.state.chassis !== false;
function run(S, K) {
  for (const [folder, name] of C.every(L, 'btr')) {
    let U; try { U = S.unit(name, 'btr', folder); } catch (e) { K.put(name + ' loads', false, 'the unit loads', e.message, 'btr/' + folder); continue; }
    const towed = !U.start.parts.has('engine'), n = U.all.filter(t => t === 'transmission').length;
    if (towed) { K.value(name + ' has no engine, not tested', 1); continue; }
    if (U.all.includes('truck')) { K.value(name + ' is a truck by its class, not tested', 1); continue; }
    if (!K.is(name + ' has a gearbox part', U.start.parts.has('transmission'), true, 'btr/' + folder + '/' + name + '.def')) continue;
    const W = L.luck(S, U, null, () => false), ok = drives(W);
    L.part(W, 'transmission', 1); L.run(W, 6); const stop = drives(W); L.part(W, 'transmission', 0); L.run(W, 6); const again = drives(W);
    K.is(name + ' drives, gearbox broken, repaired', [ok, stop, again].join(' '), 'true false true', 'vehicle.inc and car.inc check_work_mover, general_scripts_defines.inc transmission_break');
    if (n > 1) K.value(name + ' words transmission', n);
  }
  for (const n of ['truck', 'rocket']) {
    const U = C.unit(S, n), W = L.luck(S, U, null, () => true); K.is(n + ' has a gearbox part', U.start.parts.has('transmission'), false, 'car def');
    L.call(W, 'enginetoggle'); L.run(W, 2); L.call(W, 'enginetoggle'); L.run(W, 8);
    K.is(n + ' engine off and on: gearbox reports', W.state.reports.filter(r => /ransmission/.test(r.text + r.part)).length, 0, 'vehicle.inc enginetoggle'); K.is(n + ' engine off and on: drives', drives(W), true, 'vehicle.inc enginetoggle');
  }
}
module.exports = { about: 'gearbox part of every armoured car and half-track, none on trucks', run,
  breaks: [{ what: 'a broken gearbox no longer stops the vehicle (car.inc, vehicle.inc)', edits: ['car.inc', 'vehicle.inc'].map(file => ({ file, from: '{chassis_work 0}', to: '{chassis_work 1}' })) }] };

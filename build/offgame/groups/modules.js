// modules: broken parts do what they should. Expected: CHANGES.md 2026-12-22, BALANCE.md 0zzzzzzzzzR part 3, open item N-918.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const AGAIN = { engine: .5, trackleft: .5, transmission: .5, turret: .3, gun: .2 };   // red part hit again: chance to go black
const on = (W, w) => W.state.weapons.get(w) !== false, ik = (W, n) => W.state.ik.get(n) !== false;

function run(S, K) {
  const U = C.unit(S, 't34'), M = L.luck;
  // 1. a red part goes black when it is hit through again. An empty expected row in robz_redblack.inc means an owner value
  for (const p in AGAIN) {
    const W = M(S, U, null, () => false); L.part(W, p, 1); L.run(W, 5); const st = L.settle(W); K.is('t34 ' + p + ' broken once is red', L.partIs(W, p), 'broken', 'the break handler of ' + p);
    const v = U.volumes.find(x => x.name === p) ? p : L.vol(U, p);
    const c = L.one(S, U, st, X => { L.ia.fire(X, 'break_armor_again', { volume: v, part: p, value: 0, bullet: true, source: { tags: new Set(C.shell(S, 'ap75')) }, shot: { detonate: false } }); }, p + ' destroyed');
    K.near('t34 ' + p + ' red, hit through again by 75 mm: black', c, AGAIN[p], .002, 'robz_redblack.inc robz_rb_again');
  }
  // 2. what a broken part does
  for (const n of ['t34', 'pz4h', 'tiger', 'is2']) {
    const V = C.unit(S, n), one = (p, d) => { const W = M(S, V, null, () => false); L.part(W, p, d); L.run(W, 3); return W; };
    K.is(n + ' gun broken: fires', on(one('gun', 1), 'gun'), false, 'tank.inc gun on break');
    K.is(n + ' turret drive broken: turns', ik(one('turret_drive', 1), 'turret'), false, 'tank.inc update_turret');
    K.is(n + ' elevation drive broken: elevates', ik(one('vertical_drive', 1), 'gun_rot'), false, 'tank.inc vertical_drive on break');
    K.is(n + ' engine broken: drives', one('engine', 1).state.chassis !== false, false, 'vehicle.inc check_work_mover');
    K.is(n + ' left track broken: drives', one('trackleft', 1).state.chassis !== false, false, 'vehicle.inc check_work_mover');
    const W = one('gun', 1); L.part(W, 'gun', 0); L.run(W, 3); K.is(n + ' gun repaired: fires', on(W, 'gun'), true, 'tank.inc gun on repair');
    const X = one('gun', 1); L.call(X, 'zz_shock5'); L.run(X, 20); K.is(n + ' gun broken, then a crew stun of 5 s: fires after it', on(X, 'gun'), false, 'tank.inc crew stun, end');
    const Y = one('mantlet', 1); K.is(n + ' mantlet broken: elevates at 3 s', ik(Y, 'gun_rot'), false, 'tank.inc mantlet jam'); L.run(Y, 92); K.is(n + ' mantlet broken: elevates at 95 s', ik(Y, 'gun_rot'), true, 'tank.inc mantlet jam 90 s');
  }
  // 3. direct HE on the turret of a tank at the strongest step: the gun is red at most below 95 mm
  for (const s of ['he20', 'he75']) for (const n of ['t34', 'tiger']) {
    const V = C.unit(S, n), W = M(S, V, null, () => true); for (let i = 0; i < 8; i++) { L.hit(W, C.place(L, V, 'turret'), 'front', C.shell(S, s)); L.run(W, 5); }
    K.is(n + ' turret front, 8 hits of ' + s + ', every roll lucky: gun destroyed', L.partIs(W, 'gun') === 'destroyed', false, 'safety_modules.inc robz_modules_front');
  }
  // 4. direct HE of 20 to 57 mm: a working engine or gearbox is red at most after one hit, also when the shell breaks the plate over the part it
  //    just made red; a red one can be destroyed by a later hit (owner 2026-12-22: "Small HE only damages a cars gearbox and engine, and both
  //    can be repaired", then "Destroying already damaged should be the case no?"). Every roll lucky; the engine is repaired once, then hit again
  for (const n of ['222', 'm8', '251', 't70', 'pz4h']) for (const [p, place, side] of [['engine', 'engine', 'back'], ['transmission', 'hull', 'front'], ['transmission', 'transmission', 'front']]) {
    const V = C.unit(S, n), v = place === 'transmission' ? (V.volumes.find(x => x.name === 'transmission') || {}).name : C.place(L, V, place); if (!v) continue;
    for (const s of ['he20', 'bullet37.ger.fg', 'bullet57.fg']) for (const mend of [false, true]) {
      const W = M(S, V, null, () => true), id = n + ' ' + place + ' ' + side + ', ' + s + (mend ? ', repaired once' : '') + ', every roll lucky: ' + p; let jump = 'none', red = 0, black = 0, fixed = !mend;
      for (let i = 1; i <= 30 && !black && !W.state.tags.has('destroyed'); i++) {
        const was = L.partIs(W, p); L.hit(W, v, side, C.shell(S, s));
        if (L.partIs(W, p) === 'broken' && place !== 'hull') L.ia.fire(W, 'break_armor_again', { volume: v, part: p, value: 0, bullet: true, source: { tags: new Set(C.shell(S, s)) }, shot: { detonate: false } });
        L.run(W, 3); if (W.state.tags.has('destroyed')) break;
        const now = L.partIs(W, p); if (was === 'work' && now === 'destroyed') jump = 'hit ' + i; if (now === 'broken') red = red || i; if (now === 'destroyed') black = i;
        if (now === 'broken' && !fixed) { fixed = true; L.part(W, p, 0); L.run(W, 3); }
      }
      K.is(id + ' from working to destroyed in one hit', jump, 'none', 'safety_pool.inc robz_pool_newred, robz_redblack.inc robz_rb_cur');
      if (place === 'engine') K.is(id + ' red first', red > 0, true, 'safety_modules.inc, safety_pool.inc');
      if (place !== 'hull' && red) { K.is(id + ' destroyed by a later hit', black > red, true, 'safety_pool.inc robz_wp_full_' + p); }
    }
  }
  // 5. the damage roll itself, on a part that is already red: one direct small HE hit, wear pool empty, no plate break. Exact chance to be destroyed
  const MODS = 'safety_modules.inc robz_mod_engine_small, robz_mod_transmission_small', bare = { load: 'none', explosiveAmount: 0 };
  const red = (V, p) => { const W = M(S, V, null, () => false); L.part(W, p, 1); L.run(W, 5); return L.settle(W); };
  for (const [p, place, side, list] of [
    ['engine', 'engine', 'back', [['sdkfz222', 'btr', .35], ['m8grayhound', 'btr', .35], ['sdkfz232', 'btr', .35], ['sdkfz251_1', 'btr', .35], ['m2halftrack', 'btr', .35], ['t70', 'tank_light', .15], ['pz2f', 'tank_light', .15], ['ab41', 'btr', .15]]],
    ['transmission', 'hull', 'front', [['sdkfz222', 'btr', .05], ['m8grayhound', 'btr', .05], ['sdkfz251_1', 'btr', .05], ['sdkfz232', 'btr', .15], ['m2halftrack', 'btr', .15], ['bt5', 'tank_light', .15]]]]) for (const [n, folder, want] of list) {
    const V = S.unit(n, folder), v = C.place(L, V, place);
    K.near(n + ' ' + p + ' red, one hit of he20 on ' + place + ' ' + side + ': destroyed', L.one(S, V, red(V, p), W => { L.hit(W, v, side, C.shell(S, 'he20')); L.run(W, 3); }, p + ' destroyed', bare), want, .002, MODS);
  }
  // the same roll while the mark of the same hit is on: the mark is put on at the moment of the roll
  for (const [p, place, side] of [['engine', 'engine', 'back'], ['transmission', 'hull', 'front']]) for (const mark of [true, false]) {
    const V = C.unit(S, '222'); let rolls = 0;
    const W = M(S, V, red(V, p), r => { if (r.file !== 'safety_modules.inc') return false; rolls++; if (mark) W.state.tags.add('sg_nw_' + p); return true; }, bare);
    L.hit(W, C.place(L, V, place), side, C.shell(S, 'he20')); L.run(W, 3);
    K.is('222 ' + p + ' red, the roll succeeds ' + (mark ? 'with' : 'without') + ' the mark of the same hit: rolled, part', (rolls > 0) + ' ' + L.partIs(W, p), 'true ' + (mark ? 'broken' : 'destroyed'), MODS);
  }
  // small HE makes the part red, an AP shell breaks the plate over it 0.1 s later: every direct hit ends the mark, so the red part is destroyed
  for (const n of ['222', '251', 't70']) for (const [p, place, side] of [['engine', 'engine', 'back'], ['transmission', 'hull', 'front']]) {
    if (n === 't70' && p === 'transmission') continue;   // its hull front is too thick for a 20 mm shell to reach the gearbox roll
    const V = C.unit(S, n), W = M(S, V, null, () => true, bare), at = []; L.hit(W, C.place(L, V, place), side, C.shell(S, 'he20')); at.push(L.partIs(W, p)); L.run(W, .1);
    const v = (V.volumes.find(x => x.name === p) || {}).name || L.vol(V, p); L.hit(W, v, side, C.shell(S, 'ap45'));
    L.ia.fire(W, 'break_armor_again', { volume: v, part: p, value: 0, bullet: true, source: { tags: new Set(C.shell(S, 'ap45')) }, shot: { detonate: false } }); at.push(L.partIs(W, p));
    K.is(n + ' ' + p + ', he20, then 45 mm AP at 0.1 s, every roll lucky', at.join(' '), 'broken destroyed', 'safety_pool.inc robz_pool_direct');
  }
}
// The tank faults of the bug list of 2026-12-22 (notes/robz-script-bugs-2026-12-22.md). Expected: the right behaviour written there.
// the damage counter of shells that go through: one event, ten step sizes (damage_counter.inc, 2026-12-22)
function counter(S, K) {
  const U = C.unit(S, 't34'), bad = [], at = 'damage_counter.inc robz_dam_add, robz_dam_row_1 to _10';
  for (let step = 1; step <= 10; step++) for (let total = 0; total <= 12; total++) {
    const W = L.luck(S, U, null, () => false), T = W.state.tags;
    for (const t of [...T]) if (/^\d+_(2_)?dam$/.test(t)) T.delete(t);
    T.add(total + '_dam'); T.add(step + (step === total ? '_2_dam' : '_dam')); T.add('robz_dam_s' + step);
    L.call(W, 'robz_dam_add');
    const now = [...T].filter(t => /_dam$|^robz_dam_s\d/.test(t)).join(' '); if (now !== (total + step) + '_dam') bad.push(total + '+' + step + '=' + now);
  }
  K.is('damage counter, totals 0 to 12 and steps 1 to 10: wrong sums', bad.join(', ') || 'none', 'none', at);
  const W = L.luck(S, U, null, () => false); L.call(W, 'robz_dam_add'); K.is('damage counter called without a step: alert', L.alertsOf(W).join(' '), 'robz_dam_step_missing', at);
}
function faults(S, K) {
  const M = L.luck, never = () => false, always = () => true, has = (W, t) => W.state.tags.has(t), said = W => JSON.stringify(W.state.reports || []);
  // B-2: a rifle bullet through thin plate (stun 0) does not end a longer stun, at the hull and at the turret
  for (const p of ['hull', 'turret']) {
    const U = C.unit(S, 't34'), W = M(S, U, null, never); L.call(W, 'zz_shock15'); L.run(W, 1); L.pierce(W, C.place(L, U, p), 'left', ['bullet', 'rifle', 'ap']); L.run(W, 6);
    K.is('B-2 t34 stun of 15 s, rifle AP through the ' + p + ' at 1 s: gun, turret and driving at 7 s', [on(W, 'gun'), ik(W, 'turret'), W.state.chassis !== false].join(' '), 'false false false', 'tank.inc damage_process_pierce, stun rows');
    L.run(W, 14); K.is('B-2 the same (' + p + ') at 21 s', [on(W, 'gun'), ik(W, 'turret'), W.state.chassis !== false].join(' '), 'true true true', 'general_scripts_defines.inc robz_stun_release');
  }
  // B-4: on a unit with the tag sg_rf the side called right is the nose: gearbox and driver, not the right track and the loader
  for (const [n, folder, nose, part, not] of [['m26_pershing', 'tank_heavy', 'right', 'transmission', 'trackright'], ['pz6e', 'tank_heavy', 'right', 'trackright', 'transmission'], ['pz6e', 'tank_heavy', 'front', 'transmission', 'trackright']]) {
    const U = S.unit(n, folder), c = L.chances(S, U, null, W => { L.hit(W, C.place(L, U, 'hull'), nose, C.shell(S, 'he150')); L.run(W, 5); }, [part + ' destroyed', not + ' destroyed'], { load: 'none', explosiveAmount: 0 });
    K.near('B-4 ' + n + ' hull ' + nose + ' he150: ' + part + ' destroyed', c.get(part + ' destroyed').p, .2, .002, 'safety_bighe.inc robz_bighe_direct, face'); K.near('B-4 ' + n + ' hull ' + nose + ' he150: ' + not + ' destroyed', c.get(not + ' destroyed').p, 0, .002, 'safety_bighe.inc robz_bighe_direct, face');
  }
  // B-7: a casemate has no turret, so a mantlet hit never wears one. A tank with a turret keeps its turret wear
  for (const [n, folder, turret] of [['stug3g', 'tank_medium', false], ['jagdtiger', 'tank_heavy', false], ['isu152', 'tank_heavy', false], ['pz6e', 'tank_heavy', true], ['t34_41', 'tank_medium', true]]) for (const s of ['he105', 'he150']) {
    const U = S.unit(n, folder), v = C.place(L, U, 'mantlet'); if (!v) { K.put('B-7 ' + n + ' has a mantlet volume', false, 'a volume', 'none'); continue; }
    const W = M(S, U, null, r => /^safety_(pool|rungs)/.test(r.file), { load: 'none', explosiveAmount: 0 }), seen = new Set(); L.part(W, 'gun', 1); L.run(W, 3);
    for (let i = 0; i < 3 && !has(W, 'destroyed'); i++) { L.hit(W, v, 'front', C.shell(S, s)); L.run(W, 5); for (const t of W.state.tags) { const m = /^wp_(turret|body)_\d/.exec(t); if (m) seen.add(m[1]); } }
    K.is('B-7 ' + n + ' gun red, 3 mantlet hits of ' + s + ': wear goes to', [...seen].join(' ') || 'none', turret ? 'turret' : 'body', 'safety_pool.inc robz_wp_feed, safety_bighe.inc bh_gt');
  }
  { const c = L.one(S, C.unit(S, 'stug'), null, W => { L.hit(W, C.place(L, C.unit(S, 'stug'), 'mantlet'), 'front', C.shell(S, 'he150')); L.run(W, 5); }, 'knocked out', { load: 'none', explosiveAmount: 0 }); K.near('B-7 stug mantlet front he150: knocked out by the first hit, as the hull front', c, .65, .002, 'safety_bighe.inc robz_bighe_class'); }
  // B-6: a repaired hull does not make a knocked-out tank selectable again
  for (const dead of [false, true]) {
    const W = M(S, C.unit(S, 't34'), null, never); L.part(W, 'body', 1); L.run(W, 1); if (dead) W.state.tags.add('destroyed'); W.state.ables.set('select', false); L.part(W, 'body', 0); L.run(W, 1);
    K.is('B-6 t34 ' + (dead ? 'knocked out' : 'alive') + ', hull repaired: can be selected', W.state.ables.get('select') !== false, !dead, 'tank.inc on repair, body');
  }
  // B-8: a repair ends the timer of the jam it cured, so the next jam lasts its full time. The two jams come from two places of the script
  //    (each place has its own timer; the same place starts its own timer again)
  { const U = C.unit(S, 't34'), W = M(S, U, null, x => pool && x.file === 'safety_pool.inc'); let pool = false; L.part(W, 'mantlet', 1); L.run(W, 60); L.part(W, 'mantlet', 0); L.run(W, 2); K.is('B-8 t34 jam repaired at 60 s: elevates', ik(W, 'gun_rot'), true, 'tank.inc on repair, mantlet');
    pool = true; L.pierce(W, C.place(L, U, 'mantlet'), 'front', C.shell(S, 'ap75')); pool = false; L.run(W, 40); K.is('B-8 the next jam, by a shell through the mantlet, from 62 s, at 102 s: elevates', ik(W, 'gun_rot'), false, 'safety_pool.inc robz_wp_elev_jam_go'); L.run(W, 55); K.is('B-8 the same at 157 s: elevates', ik(W, 'gun_rot'), true, 'safety_pool.inc robz_wp_elev_jam_go'); }
  { const W = M(S, C.unit(S, 't34'), null, x => Math.abs(x.p - .294) < .001); L.call(W, 'zz_stick'); L.run(W, 20); L.part(W, 'turret_drive', 1); L.part(W, 'turret_drive', 0); L.run(W, 1); K.is('B-8 t34 stuck turret, drive repaired at 20 s: turns', ik(W, 'turret'), true, 'tank.inc on repair, turret_drive');
    L.call(W, 'zz_ring'); L.run(W, 15); K.is('B-8 stuck again at 21 s, at 36 s: turns', ik(W, 'turret'), false, 'safety_modules.inc robz_mod_turret_stick_go'); L.run(W, 16); K.is('B-8 the same at 52 s: turns', ik(W, 'turret'), true, 'safety_modules.inc robz_mod_turret_stick_go'); }
  // B-9: a big shell tears every skirt plate off that it goes through, a 75 mm none
  for (const [n, v] of [['pz6e', 'shieldl6'], ['pz6e', 'shieldl7'], ['pz6e', 'shieldl9'], ['pz6bh', 'shieldl7']]) for (const [s, want] of [['ap88', 'destroyed'], ['ap75', 'work']]) {
    const U = S.unit(n, 'tank_heavy'), W = M(S, U, null, always); L.pierce(W, v, 'left', C.shell(S, s)); L.run(W, 1); K.is('B-9 ' + n + ' ' + v + ' hit through by ' + s, L.partIs(W, v), want, 'tank.inc cut_shield_part lists');
  }
  // B-10: a hull that breaks stops the tank and keeps the crew in; a repair makes it drive again
  { const W = M(S, C.unit(S, 't34'), null, never); L.part(W, 'body', 1); L.run(W, 5); K.is('B-10 t34 hull broken: drives, men lost', (W.state.chassis !== false) + ' ' + W.state.crew.dead.size, 'false 0', 'general_scripts_defines.inc on break, body');
    L.part(W, 'body', 0); L.run(W, 5); K.is('B-10 the same, hull repaired: turret turns', ik(W, 'turret'), true, 'tank.inc on repair, body'); }
  // B-13: an armoured car has no turret drive part: jam and bent ring are a turret that sticks for 30 s, and no line names a jam or a bend
  for (const n of ['222', 'm8', '251']) {
    const U = C.unit(S, n); K.is('B-13 ' + n + ' turret drive part', L.partIs(M(S, U, null, never), 'turret_drive'), 'none', 'armoredcar.ext');
    const W = M(S, U, null, always); L.call(W, 'zz_ring'); L.run(W, 1); K.is('B-13 ' + n + ' ring jam: turns at 1 s', ik(W, 'turret'), false, 'safety_modules.inc robz_mod_ring_jam');
    L.call(W, 'update_turret'); K.is('B-13 ' + n + ' the same after a repair of another part', ik(W, 'turret'), false, 'tank.inc update_turret'); L.run(W, 31); K.is('B-13 ' + n + ' the same at 32 s', ik(W, 'turret'), true, 'safety_modules.inc robz_mod_turret_stick_go');
    K.is('B-13 ' + n + ' lines jammed or bent', /jammed|bent/.test(said(W)), false, 'safety_modules.inc'); K.is('B-13 ' + n + ' alert no_drive', L.alertsOf(W).includes('robz_turr_stick_no_drive'), false, 'safety_modules.inc');
  }
  // a bent ring (75 mm HE on the turret) on a unit with no drive part: 90 s, on a tank the drive is gone for good
  for (const [n, p, want] of [['m8', 'none', 'false true'], ['pz4h', 'destroyed', 'false false']]) {
    const U = C.unit(S, n), W = M(S, U, null, r => /safety_modules/.test(r.file), { load: 'none', explosiveAmount: 0 }), at = []; L.hit(W, C.place(L, U, 'turret'), 'left', C.shell(S, 'he75')); L.run(W, 45); at.push(ik(W, 'turret')); L.run(W, 50); at.push(ik(W, 'turret'));
    K.is('B-13 ' + n + ' bent ring: drive part, turns at 45 s and at 95 s', L.partIs(W, 'turret_drive') + ' ' + at.join(' '), p + ' ' + want, 'safety_modules.inc robz_mod_ring');
  }
  { const W = M(S, C.unit(S, 't34'), null, always); L.call(W, 'zz_ring'); L.run(W, 60); K.is('B-13 t34 ring jam: drive part, turns at 60 s', L.partIs(W, 'turret_drive') + ' ' + ik(W, 'turret'), 'broken false', 'safety_modules.inc robz_mod_ring_jam'); }
  // MINE: the burst rows of the class do not decide for a mine: with every roll failing it lives (robz_mine.inc rolls 0.70, 0.40, 0.30). The group mines has the chances
  const AT = ['antitank', 'mine', 'mine_heavy'];
  for (const [n, folder] of [['m8grayhound', 'btr'], ['staghound', 'btr'], ['mk2daimler', 'btr'], ['np_sdkfz251_9', 'btr'], ['t70', 'tank_light'], ['m5a1', 'tank_light'], ['bt5', 'tank_light']]) {
    const U = S.unit(n, folder), v = (U.volumes.find(x => /^wheel/.test(x.name)) || U.volumes.find(x => x.name === 'trackleft')).name, out = t => { const W = M(S, U, null, never); L.blast(W, 'blast_hit', v, 40, t); L.run(W, 5); return has(W, 'destroyed'); };
    K.is('MINE ' + n + ' burst of 40 at ' + v + ', every roll failing: knocked out by a mine', out(AT), false, 'tank.inc on blast_hit, armored_car and light tank');
  }
}
module.exports = { about: 'red and black parts, and what a broken part does', run: (S, K) => { run(S, K); faults(S, K); counter(S, K); },
  breaks: [{ what: 'a mine runs the burst rows of the armoured cars again (tank.inc)', edits: [{ file: 'tank.inc', from: '{if stuff "mine"\r\n\t\t\t{if min_energy 1 {impulse up 0.1 0.1 dir 0.4 0.2}}', to: '{if stuff "no_such_word"\r\n\t\t\t{if min_energy 1 {impulse up 0.1 0.1 dir 0.4 0.2}}' }] },
    { what: 'a jam timer that runs on after a repair (tank.inc, safety_pool.inc)', edits: [{ file: 'tank/safeties/safety_pool.inc', from: '{delay 90 "robz_elev_free"', to: '{delay 90' }] },
    { what: 'red gun hit again 0.2 set to 0.4 (robz_redblack.inc)', edits: [{ file: 'robz_redblack.inc', from: '("robz_rb_cur" k(0.2) p(gun)', to: '("robz_rb_cur" k(0.4) p(gun)' }] },
    { what: 'the damage roll of small HE leaves a red engine red (safety_modules.inc)', edits: [{ file: 'tank/safeties/safety_modules.inc', from: '{if not tagged "sg_nw_engine" ("robz_mod_engine")}', to: '' }] },
    { what: 'the damage roll of small HE leaves a red gearbox red (safety_modules.inc)', edits: [{ file: 'tank/safeties/safety_modules.inc', from: '{if not tagged "sg_nw_transmission" ("robz_mod_transmission")}', to: '' }] },
    { what: 'the engine roll does not read the mark of the same hit (safety_modules.inc)', edits: [{ file: 'tank/safeties/safety_modules.inc', from: '{if not tagged "sg_nw_engine" ("robz_mod_engine")}', to: '("robz_mod_engine")' }] },
    { what: 'the gearbox roll does not read the mark of the same hit (safety_modules.inc)', edits: [{ file: 'tank/safeties/safety_modules.inc', from: '{if not tagged "sg_nw_transmission" ("robz_mod_transmission")}', to: '("robz_mod_transmission")' }] },
    { what: 'an AP hit does not end the marks of small HE (safety_pool.inc)', edits: [{ file: 'tank/safeties/safety_pool.inc', from: '\t{tags remove "sg_nw_engine sg_nw_transmission"}\r\n\t{tags remove "sg_hd"}', to: '\t{if stuff "fg" {tags remove "sg_nw_engine sg_nw_transmission"}}\r\n\t{tags remove "sg_hd"}' }] },
    { what: 'no mark for an engine that still worked when the small HE shell came (safety_pool.inc)', edits: [{ file: 'tank/safeties/safety_pool.inc', from: '{if work "engine" 1 {tags add "sg_nw_engine"}}', to: '' }] },
    { what: 'the mark is not read when the plate over a red part breaks (robz_redblack.inc)', edits: [{ file: 'robz_redblack.inc', from: '{if tagged "sg_nw_%p"\t; 2026-12-22', to: '{if tagged "zz_never"\t; 2026-12-22' }] }] };

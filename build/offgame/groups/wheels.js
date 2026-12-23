// wheels: rifle and machine gun fire can flatten a wheel, it never blackens one. Small guns take red damage from AT rifles and HMGs.
// Expected: CHANGES.md 2026-12-22 (wheels), BALANCE.md part 3, open items N-917 and N-918.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const SHOT = { rifle: ['bullet', 'rifle', '7-92_rifle'], mg42: ['bullet', 'mgun', '7-92_rifle'], pistol: ['bullet', '9_pistol'], smg: ['bullet', 'smg', '9_pistol'], mgAP: ['bullet', 'mgun', '7-92_rifle', 'ap'], hmg: ['bullet', 'hmgun', 'ap'], ptr: ['small', 'zenite', 'ptr', 'pierce', 'ptr20'] };
const cmd = (v, tags) => ({ volume: v, value: 2, bullet: true, source: { tags: new Set(tags) }, shot: { detonate: false } });
// 2026-12-22: smoke and craters are effects, which iasim does not follow. For the time of the test they become tags, in memory only:
// {add_view .. "smokeN"} -> zzhas_smokeN, {view start / stop "smokeN"} -> zzshow_smokeN on / off, {spawn "crater_extra_big" ..} -> zzcrater, {spawn "crater_big" ..} -> zzcrater4,
// {play_sound / stop_sound "idle"} -> zzidle on / off
function effects(S, fn) {
  const seen = new Set(), undo = [], word = x => x && x.k === 'IDENT' ? String(x.text).toLowerCase() : '';
  const swap = (it, t, op, tag) => { const at = { file: t[0].file, line: t[0].line }; undo.push([it, it.items]); it.items = [{ k: 'IDENT', text: 'tags', ...at }, { k: 'IDENT', text: op, ...at }, { k: 'STRING', value: tag, ...at }]; };
  (function go(list) { for (const it of list || []) {
    if (!it || typeof it !== 'object' || seen.has(it)) continue; seen.add(it);
    const t = (it.items || []).filter(x => x.k !== 'BLOCK' && x.k !== 'MOD'), s = t.filter(x => x.k === 'STRING').map(x => x.value), smoke = s.find(x => /^smoke\d$/.test(x));
    if (it.k === 'BLOCK' && word(t[0]) === 'add_view' && smoke) swap(it, t, 'add', 'zzhas_' + smoke);
    else if (it.k === 'BLOCK' && word(t[0]) === 'view' && smoke && /^(start|stop)$/.test(word(t[1]))) swap(it, t, word(t[1]) === 'start' ? 'add' : 'remove', 'zzshow_' + smoke);
    else if (it.k === 'BLOCK' && word(t[0]) === 'spawn' && (s[0] === 'crater_extra_big' || s[0] === 'crater_big')) swap(it, t, 'add', s[0] === 'crater_big' ? 'zzcrater4' : 'zzcrater');
    else if (it.k === 'BLOCK' && /^(play|stop)_sound$/.test(word(t[0])) && s[0] === 'idle') swap(it, t, word(t[0]) === 'play_sound' ? 'add' : 'remove', 'zzidle');
    else go(it.items);
  } })(S.lib.blocks.flatMap(b => [...b.on.values()].map(h => h.body)));
  try { fn(); } finally { for (const [it, items] of undo) it.items = items; }
}
// smoke of a broken part, big crater of a rocket launcher, second hit and fire on a motorcycle
function cars(S, K) {
  const smokes = W => [...W.state.tags].filter(t => /^zzshow_/.test(t)), Q = 'car.inc and moto.inc on spawn, on break, on repair (B-17)';
  effects(S, () => {
    for (const n of ['truck', 'jeep', 'kubel', '222', '251', 'moto']) for (const p of n === 'moto' ? ['body'] : ['cabin', 'engine']) {
      const U = C.unit(S, n); if (!U.start.parts.has(p)) { K.value(n + ' has no part ' + p, 1); continue; }
      const go = () => { const W = L.luck(S, U, null, () => false); L.call(W, 'spawn'); L.run(W, 5); L.part(W, p, 1); return W; };
      let W = go(); const s = smokes(W); K.is(n + ' ' + p + ' broken: smoke, and the vehicle has that smoke', s.length > 0 && s.every(t => W.state.tags.has(t.replace('show', 'has'))), true, Q);
      const own = p === 'engine' ? 'zzshow_smoke2' : p === 'cabin' ? 'zzshow_smoke1' : 'zzshow_smoke4';   // an armoured car also shows the steam of the tank rules (smoke1), tested below
      L.part(W, p, 0); L.run(W, 1); K.is(n + ' ' + p + ' repaired: its smoke', smokes(W).includes(own), false, Q);
      W = go(); L.run(W, 60); K.is(n + ' ' + p + ' broken, 60 s later: smoke', smokes(W).join(' '), '', Q);
    }
    // the steam of a broken engine ends with its repair, and the 30 s timer of the first steam does not end a second one
    for (const n of ['pz4h', 'm8']) { const U = C.unit(S, n), W = L.luck(S, U, null, () => false), T = 'tank.inc {"tank"} on repair (N-894)', steam = () => W.state.tags.has('zzshow_smoke1');
      L.call(W, 'spawn'); L.run(W, 5); L.part(W, 'engine', 1); L.run(W, 5); K.is(n + ' engine broken 5 s ago: steam', steam(), true, T);
      L.part(W, 'engine', 0); L.run(W, 1); K.is(n + ' engine repaired: steam', steam(), false, T);
      L.run(W, 14); L.part(W, 'engine', 1); L.run(W, 15); K.is(n + ' engine broken again after 20 s, 35 s after the first break: steam', steam(), true, T); }
    // the big crater: only when the rockets aboard go up. Blast step 5 and 6 (40 to about 160 kg): crater_big, 4 m across the rim; step 7: crater_extra_big, 12 m
    const B = 'car.inc katusha, cannon.inc nebelwerfer: spawn_shellhole (B-11)', launchers = [C.unit(S, 'rocket'), S.unit('sdkfz251_1_stuka', 'btr'), S.unit('nebelwerfer41', 'cannon')];
    for (const U of launchers) {
      const boom = (kg, crush) => { const W = L.luck(S, U, null, () => false, { explosiveAmount: kg }); if (crush) W.state.flags.add('crush'); L.call(W, 'explosion'); L.run(W, 3); return [W.state.tags.has('destroyed') || W.state.ables.get('exploded') === true, W.state.tags.has('zzcrater') ? '12 m' : W.state.tags.has('zzcrater4') ? '4 m' : 'normal hole'].join(' '); }, full = { bm13: '4 m', nebelwerfer41: '4 m', sdkfz251_1_stuka: '12 m' }[U.name];
      K.is(U.name + ' blown up with its rockets: destroyed, crater', boom(U.loads.full || 400, false), 'true ' + full, B);
      K.is(U.name + ' rockets fired: destroyed, crater', boom(0, false), 'true normal hole', B);
      if (U.name === 'bm13') K.is(U.name + ' blown up with a quarter of its rockets: destroyed, crater', boom(U.loads.full / 4, false), 'true normal hole', B);
      K.is(U.name + ' crushed with its rockets: destroyed, crater', boom(U.loads.full || 400, true), 'true normal hole', B);
    }
  });
  // a motorcycle whose part is red already
  const M = C.unit(S, 'moto'), A = 'moto.inc break_armor_again (B-18)', by = (sender, v, value, tags) => ({ volume: v, value, sender, bullet: sender !== 'blast', source: { tags: new Set(tags) }, shot: { detonate: false }, position: [0, 0, 0], localX: 1 });
  const red = (lucky) => { const W = L.luck(S, M, null, () => lucky); L.part(W, 'body', 1); L.part(W, 'engine', 1); L.run(W, 15); return W; }, dead = W => W.state.tags.has('destroyed'), he = C.shell(S, 'he75');
  let W = L.luck(S, M, null, () => false); L.ia.fire(W, 'break_armor', by('blast', 'body', 5, he)); L.run(W, 30); const first = [dead(W), !!W.state.crew.out, [...W.state.crew.dead].sort().join('+')].join(' ');
  W = red(false); L.ia.fire(W, 'break_armor_again', by('blast', 'body', 5, he)); L.run(W, 30);
  K.is('moto red, blast of energy 5: wrecked', dead(W), true, A); K.is('moto red, blast of energy 5: end and crew as on the first hit', [dead(W), !!W.state.crew.out, [...W.state.crew.dead].sort().join('+')].join(' '), first, A);
  W = red(true); L.ia.fire(W, 'break_armor_again', by('blast', 'body', 2, he)); L.run(W, 30); K.is('moto red, blast of energy 2: wrecked', dead(W), false, A);
  W = red(true); L.ia.fire(W, 'break_armor_again', by('blast', 'body', 5, ['mine', 'mine_light'])); L.run(W, 30); K.is('moto red, a mine reaches a red plate: wrecked, as on the first hit', dead(W), true, A);
  W = red(true); for (const s in SHOT) for (let i = 0; i < 10; i++) for (const v of ['body', 'engine']) { L.ia.fire(W, 'break_armor_again', by('pierce', v, 5, SHOT[s])); L.run(W, 1); } K.is('moto red, 10 rounds of every small arm, every roll lucky: wrecked', dead(W), false, A);
  // fire on a motorcycle: once, then a wreck
  const N = 'moto.inc _burn (B-19)';
  const burn = again => { const X = L.luck(S, M, null, () => false); let t = 0, end = -1, lit = 0; for (; t <= 60; t++) { if (t === 1 || again.includes(t)) { const b = X.state.burning.length; L.call(X, '_burn'); if (t > 1 && X.state.burning.length > b) lit++; } L.run(X, 1); if (end < 0 && dead(X)) end = t; } return { X, end, lit }; };
  const one = burn([]), more = burn([3, 5, 7, 30, 50]);
  K.put('moto set on fire: burned out after', one.end >= 4 && one.end <= 8, '4 to 8 s', one.end, N); K.is('moto set on fire: crew leaves', !!one.X.state.crew.out, true, N); K.is('moto set on fire: explodes', one.X.state.blasts.length, 0, N);
  K.is('moto lit again at 3, 5, 7, 30 and 50 s: burned out after', more.end, one.end, N); K.is('moto lit again at 3, 5, 7, 30 and 50 s: new fires', more.lit, 0, N); K.is('moto lit again: alerts', L.alertsOf(more.X).join(' '), '', N);
}
function run(S, K) {
  cars(S, K);
  for (const [n, w] of [['truck', 'wheelleft1'], ['rocket', 'wheelright2'], ['222', 'wheelleft1'], ['251', 'wheelleft1']]) {
    const U = C.unit(S, n), fire = (W, s) => { const again = L.partIs(W, w) !== 'work'; L.hit(W, w, 'left', SHOT[s]); L.ia.fire(W, 'pierce', cmd(w, SHOT[s])); L.ia.fire(W, again ? 'break_armor_again' : 'break_armor', cmd(w, SHOT[s])); if (!again) L.part(W, w, 1); L.run(W, 1); };
    for (const s of ['rifle', 'mg42', 'pistol', 'smg', 'mgAP']) { const W = L.luck(S, U, null, () => true); for (let i = 0; i < 10; i++) fire(W, s); K.is(n + ' wheel, 10 hits of ' + s + ', every roll lucky', L.partIs(W, w), 'broken', 'robz_redblack.inc robz_rb_again, component wheel'); }
    if (n === 'truck') { const W = L.luck(S, U, null, () => true); for (let i = 0; i < 3; i++) fire(W, 'hmg'); K.is(n + ' wheel, 3 hits of .50, every roll lucky: may be black', L.partIs(W, w), 'destroyed', 'robz_redblack.inc robz_rb_again, component wheel'); }
  }
  // too many flat wheels stop a truck, also after engine off and on. 4 wheels: one flat = slow, two = stop; 6 wheels: 2 / 3
  for (const [n, drive, stop] of [['truck', 1, 2], ['rocket', 2, 3]]) {
    const U = C.unit(S, n), wh = [...U.start.parts.keys()].filter(p => /^wheel/.test(p)), W = L.luck(S, U, null, () => false); let i = 0;
    const flat = k => { while (i < k) L.part(W, wh[i++], 1); L.run(W, 3); L.call(W, 'enginetoggle'); L.run(W, 2); L.call(W, 'enginetoggle'); L.run(W, 8); return W.state.chassis !== false; };
    K.is(n + ' (' + wh.length + ' wheels), ' + drive + ' flat, engine off and on: drives', flat(drive), true, 'car.inc update_moveable'); K.is(n + ' (' + wh.length + ' wheels), ' + stop + ' flat, engine off and on: drives', flat(stop), false, 'car.inc update_moveable');
  }
  // the word that picks the wheel rule must fit the number of wheels: wheeled = 4, wheeled_6 = 6, wheeled_8 = 8
  const odd = []; let count = 0;
  for (const c of ['btr', 'car']) for (const [folder, name] of C.every(L, c)) {
    let U; try { U = S.unit(name, c, folder); } catch (e) { K.put(name + ' loads', false, 'the unit loads', e.message, c + '/' + folder); continue; }
    const k = [...U.start.parts.keys()].filter(p => /^wheel/.test(p)).length, w = ['wheeled', 'wheeled_6', 'wheeled_8'].find(x => U.all.includes(x)); if (!w || !k || U.start.parts.has('trackleft')) continue;
    if (k < 4) continue; count++; const need = k >= 8 ? 'wheeled_8' : k >= 6 ? 'wheeled_6' : 'wheeled'; if (w !== need) odd.push(name + ' (' + k + ' wheels, has ' + w + ')');
  }
  K.value('vehicles with 4 or more wheels', count); K.is('vehicles whose wheel rule does not fit their number of wheels', odd.join(', ') || 'none', 'none', 'props of the unit def; car.inc blocks wheeled, wheeled_6, wheeled_8 check_work_mover');
  // the carriage of a small gun
  const U = C.unit(S, 'pak36'), body = L.vol(U, 'body');
  for (const [s, p] of [['ptr', .3], ['hmg', .15], ['mgAP', .04], ['mg42', 0]]) K.near('pak36 round through the carriage, ' + s + ': gun hurt', L.one(S, U, null, W => L.ia.fire(W, 'pierce', cmd(body, SHOT[s])), 'gun hurt'), p, .002, 'cannon.inc pierce, small gun rule');
  const W = L.luck(S, U, null, () => true); for (let i = 0; i < 20; i++) { L.ia.fire(W, 'pierce', cmd(body, SHOT.hmg)); L.run(W, 1); } K.is('pak36 20 rounds of .50 through the carriage, every roll lucky', L.partIs(W, 'gun'), 'broken', 'cannon.inc pierce, small gun rule');
}
module.exports = { effects, about: 'wheels under small arms, flat wheels, small guns under AT rifle and .50 fire, smoke of cars, rocket craters, motorcycles', run,
  breaks: [{ what: 'the steam ignores the repair (tank.inc)', edits: [{ file: 'tank.inc', from: '{kill_delay "robz_steam"}\r\n\t\t\t{view stop "smoke1"}', to: '' }] },
    { what: 'plain bullets may tear a flat wheel (robz_redblack.inc)', edits: [{ file: 'robz_redblack.inc', from: 'else not stuff "bullet"', to: 'else stuff "bullet"' }] }] };

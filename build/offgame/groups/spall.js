// spall: what happens after a hit that does not go through but breaks steel off the inside of the plate.
// Expected: computed here from the approved plan (notes/robz-spalling-numbers.md, Proposal) and from expected/pierce.json, which
// holds the seat chances and the spall chances from BEFORE the spall build. Nothing is read from the scripts under test.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const ROWS = require('../expected/pierce.json');
const FILE = 'safety_spall.inc', MEN = { driver: 'driver', gunner: 'gunner_main', charger: 'charger', commander: 'commander', gunner2: 'gunner2' };
// shell -> calibre for the plate step, base of the fraction, seat row of the penetration table, row that holds the spall chance, HE plate limit
const SHELL = {
  ap57:  { mm: 57,  base: .15, seat: 'shell_small',   chance: 'highvel_small' },
  ap75:  { mm: 76,  base: .25, seat: 'shell_medium',  chance: 'highvel_medium' },
  ap88:  { mm: 92,  base: .25, seat: 'shell_big',     chance: 'highvel_medium' },
  ap88l: { mm: 92,  base: .35, seat: 'shell_big',     chance: 'highvel_big' },
  ap122: { mm: 122, base: .45, seat: 'shell_verybig', chance: 'highvel_verybig' },
  he100: { mm: 92,  base: .25, seat: 'shell_big',     chance: 'shell_big fg', lodge: 50, he: true },
  he105: { mm: 92,  base: .25, seat: 'shell_big',     chance: 'shell_big fg', lodge: 50, he: true },
  he122: { mm: 122, base: .45, seat: 'shell_verybig', chance: 'shell_verybig fg', lodge: 60, he: true },
};
// real plate in mm at the place, from the plate tags of the units on 2026-12-22
const PLATE = {
  t70: { 'hull front': 35, 'turret left': 35 }, t34: { 'hull front': 45, 'hull left': 40, 'turret front': 45, 'turret left': 45 },
  pz4h: { 'hull front': 80, 'hull left': 30, 'turret front': 50, 'turret left': 30 }, stug: { 'hull front': 80 },
  tiger: { 'hull front': 100, 'hull left': 80, 'hull back': 80, 'turret front': 120, 'turret left': 80 },
  is2: { 'hull front': 90, 'turret left': 90 }, churchill: { 'hull front': 150, 'hull left': 100 },
};
const CELLS = [
  ['t34', 'hull front', 'ap57 ap75 ap88 he105 he122'], ['t34', 'turret left', 'ap75 ap88 he105 he122'], ['t70', 'hull front', 'ap75 he105'],
  ['pz4h', 'hull front', 'ap57 ap75 ap88 ap88l ap122 he100 he105 he122'], ['pz4h', 'hull left', 'he105 he122'], ['stug', 'hull front', 'ap75 he122'],
  ['tiger', 'hull front', 'ap75 ap88 ap122 he100 he105 he122'], ['tiger', 'hull back', 'ap75'], ['tiger', 'turret left', 'ap88 ap88l ap122 he105 he122'], ['tiger', 'turret front', 'ap75 ap122'],
  ['is2', 'hull front', 'ap88 he122'], ['churchill', 'hull front', 'ap75 he105'],
];
const FACE = { front: .7, back: 1.2, left: 1, right: 1 };                                     // faces of the spall chance, unchanged
const step = (mm, plate) => mm < plate ? .85 : mm < 2 * plate ? 1 : 1.2;
const share = (x, plate) => Math.min(.55, x.base * step(x.mm, plate));
const clsOf = U => ['light', 'medium', 'heavy'].find(c => U.start.flags.has(c + '_tank'));

function run(S, K) {
  const bare = { load: 'none', explosiveAmount: 0 }, act = (U, w, side, s) => W => { L.hit(W, C.place(L, U, w), side, C.shell(S, s)); L.run(W, 5); };
  const deaths = Object.keys(MEN).map(m => 'dead ' + m), alerts = 'after_pierce no_class wrong_volume no_seat_row no_tank_class plate_missing no_shock_time'.split(' ').map(a => 'alert robz_spall_' + a);
  // 1. men, parts and knock-out by shell, place and tank class
  for (const [n, p, list] of CELLS) for (const s of list.split(' ')) {
    const U = C.unit(S, n), x = SHELL[s], [w, side] = p.split(' '), plate = PLATE[n][p], rows = ROWS[clsOf(U)], seat = rows.pierce[x.seat];
    const lodged = x.he && plate <= x.lodge, f = lodged ? x.base * 1.2 : share(x, plate), hit = lodged ? 1 : Math.min(1, rows.bullet_hit[x.chance].hit_tank__inter_spall * FACE[side]);
    const want = deaths.concat('gun broken', 'gun destroyed', 'tag robz_turr_stick', 'knocked out', alerts), c = L.chances(S, U, null, act(U, w, side, s), want, bare), id = [n, p, s, lodged ? '(bursts inside)' : ''].join(' ').trim();
    const rate = m => hit * f * seat['pierce_' + (w === 'hull' ? 'body' : 'turret') + '__kill_' + MEN[m]];
    // a burst inside the plate also wears it, and the wear rule may break the turret or finish the vehicle, with its own crew roll
    // (group wear). Then the spall must not roll the crew: so the men are counted over the outcomes with a whole turret and a living tank
    if (lodged) {
      const well = 'not turret hurt & not knocked out', q = L.chances(S, U, null, act(U, w, side, s), [well].concat(deaths.map(d => d + ' & ' + well)), bare), live = q.get(well).p; K.value(id + ' turret whole and tank alive', live);
      for (const m in MEN) K.near(id + ' dead ' + m, q.get('dead ' + m + ' & ' + well).p, live * rate(m), .0015, FILE + ' robz_spall_seats, no wear knock-out and no broken turret');
      K.value(id + ' knocked out by wear', c.get('knocked out').p);
    } else for (const m in MEN) K.near(id + ' dead ' + m, c.get('dead ' + m).p, rate(m), .0015, FILE + ' robz_spall_seats, rolls ' + c.get('dead ' + m).rolls.join(' '));
    if (!lodged) K.near(id + ' knocked out', c.get('knocked out').p, 0, 0, 'no knock-out by a spall');
    K.near(id + ' gun destroyed', c.get('gun destroyed').p, 0, 0, FILE + ' robz_spall_parts');
    if (!x.he) {
      K.near(id + ' gun broken', c.get('gun broken').p, p === 'turret front' ? hit * f * .25 : 0, .0015, FILE + ' robz_spall_parts');
      K.near(id + ' turret stuck', c.get('tag robz_turr_stick').p, w === 'turret' ? hit * f * .4 : 0, .0015, FILE + ' robz_spall_parts');
    }
    K.is(id + ' alerts', alerts.filter(a => c.get(a).p > 0).join(' ') || 'none', 'none', FILE);
  }
  // 2. engine hit: nobody dies, the engine may stall, AP only
  for (const [n, s] of [['t34', 'ap75'], ['tiger', 'ap122'], ['tiger', 'he122']]) {
    const U = C.unit(S, n), x = SHELL[s], plate = { t34: 40, tiger: 80 }[n], c = L.chances(S, U, null, act(U, 'engine', 'back', s), deaths.concat('tag robz_stall', 'knocked out'), { load: 'd' });
    K.near([n, 'engine', s, 'a man dies'].join(' '), Math.max(...deaths.map(d => c.get(d).p)), 0, 0, FILE); K.near([n, 'engine', s, 'knocked out'].join(' '), c.get('knocked out').p, 0, 0, FILE);
    if (!x.he) K.near([n, 'engine', s, 'engine stalls'].join(' '), c.get('tag robz_stall').p, ROWS[clsOf(U)].bullet_hit[x.chance].hit_tank__inter_spall * 1.2 * share(x, plate) * .4, .0015, FILE + ' robz_spall_parts');
  }
  // 3. ammunition fire: chance of the penetration at that place and load (group fire) x fraction x 0.4; never for the small class or a burst inside the plate
  for (const [n, s, load, pen] of [['pz4h', 'ap75', 'd', .425], ['pz4h', 'ap75', 'c', .34], ['pz4h', 'ap57', 'd', 0], ['tiger', 'ap122', 'd', .425], ['tiger', 'he122', 'd', .425], ['t34', 'he122', 'd', 0]]) {
    const U = C.unit(S, n), x = SHELL[s], lodged = x.he && PLATE[n]['hull front'] <= x.lodge, hit = ROWS[clsOf(U)].bullet_hit[x.chance].hit_tank__inter_spall * .7;
    const out = o => L.one(S, U, null, act(U, 'hull', 'front', s), 'knocked out', o), none = out(bare);
    K.near([n, 'hull front', s, 'load band', load, 'ammunition fire'].join(' '), 1 - (1 - out({ load })) / (1 - none), lodged ? 0 : hit * share(x, PLATE[n]['hull front']) * pen * .4, .0015, FILE + ' robz_spall_fire');
  }
  // 4. 149 mm and more: one crew roll per hit. A spall gives the seat rolls (0.45 x step), else one man at 0.25 as safety_bighe.inc has it
  for (const [n, p, man] of [['tiger', 'hull front', 'driver'], ['tiger', 'hull left', 'charger'], ['is2', 'hull front', 'driver']]) {
    const U = C.unit(S, n), [w, side] = p.split(' '), row = ROWS[clsOf(U)], hit = Math.min(1, row.bullet_hit['shell_maximum fg'].hit_tank__inter_spall * FACE[side]), f = .45 * step(152, PLATE[n][p]);
    const c = L.chances(S, U, null, act(U, w, side, 'he150'), deaths, bare);
    for (const m in MEN) K.near([n, p, 'he150 dead', m].join(' '), c.get('dead ' + m).p, hit * f * row.pierce.shell_maximum['pierce_body__kill_' + MEN[m]] + (m === man ? (1 - hit) * .25 : 0), .0015, FILE + ' and safety_bighe.inc, one crew roll');
    // with a load of half to full (band c) a spall may also light the ammunition: penetration chance 0.34 x fraction x 0.4
    const ko = o => L.one(S, U, null, act(U, w, side, 'he150'), 'knocked out', o);
    K.near([n, p, 'he150 load band c, ammunition fire'].join(' '), 1 - (1 - ko({ load: 'c' })) / (1 - ko(bare)), hit * f * .34 * .4, .0015, FILE + ' robz_spall_fire');
  }
  // 5. shock: a hull hit stops the vehicle, a turret hit stops turret and guns only
  const U = C.unit(S, 'tiger'), spall = r => r.file === 'tank.inc';
  for (const [p, drive] of [['hull left', false], ['turret left', true]]) {
    const W = L.luck(S, U, null, spall), [w, side] = p.split(' '); L.hit(W, C.place(L, U, w), side, C.shell(S, 'ap88')); L.run(W, .5);
    K.is('tiger ' + p + ' ap88 spall: Internal spalling reported', W.state.reports.filter(r => /spalling/i.test(r.text)).length, 1, FILE + ' robz_spall_effect');
    K.is('tiger ' + p + ' ap88 spall: can drive at 0.5 s', W.state.chassis !== false, drive, FILE + ' robz_spall_shock');
    L.run(W, 40); K.is('tiger ' + p + ' ap88 spall: drives and turns the turret after 40 s', W.state.chassis !== false && W.state.ik.get('turret') !== false, true, FILE);
    K.is('tiger ' + p + ' ap88 spall: tags left over', [...W.state.tags].filter(t => /^(sp_|bq_)/.test(t) && !/^sp_(okp|cap)$/.test(t)).join(' ') || 'none', 'none', FILE + ' robz_spall_clear');
  }
  // 6. the 100 mm Soviet HE shell carries two size words and spalls once
  const W = L.luck(S, U, null, spall); L.hit(W, C.place(L, U, 'hull'), 'left', C.shell(S, 'he100')); L.run(W, 3);
  K.is('tiger hull left he100: spalls of one hit', W.state.reports.filter(r => /spalling/i.test(r.text)).length, 1, 'tank.inc damage_process_bullet_hit');
  // 7. a unit without plate tags: step 1, and an alert that names it, once
  const T = C.unit(S, 'tiger'), st = L.clone(T.start); for (const t of [...st.tags]) if (/^sg[a-z]*_\d+/.test(t)) st.tags.delete(t);
  const Q = L.luck(S, T, st, spall); for (let i = 0; i < 2; i++) { L.hit(Q, C.place(L, T, 'hull'), 'left', C.shell(S, 'ap88')); L.run(Q, 20); }
  K.is('tiger without plate tags: alerts of two spalls', Q.tagLog.filter(l => l.op === 'add' && l.tag === 'zzalert_robz_spall_plate_missing').length, 1, FILE + ' robz_spall_step');
  // 8. armoured cars: no spall
  for (const s of ['ap75', 'he105', 'he122']) { const A = C.unit(S, '222'), X = L.luck(S, A, null, () => true); L.hit(X, C.place(L, A, 'hull'), 'front', C.shell(S, s)); L.run(X, 3); K.is('222 hull front ' + s + ': spalls', X.state.reports.filter(r => /spalling/i.test(r.text)).length, 0, 'tank_armoredcar.inc'); }
  more(S, K);
}

const bare0 = { load: 'none', explosiveAmount: 0 };
const roll = r => (r.file === 'tank.inc' && r.line > 1300 && r.line < 1480) || r.file === FILE;   // the rolls of a spall and nothing else
const isSpall = r => r.file === 'tank.inc' && r.line > 1300 && r.line < 1480;                      // only the chance of a spall itself
function more(S, K) {
  const U = C.unit(S, 'tiger'), hitAt = (w, side, s, ev = 'hit') => W => L[ev](W, C.place(L, U, w), side, C.shell(S, s));
  // 9. plate step for every plate tag: the fraction is the first roll that a spall makes
  const first = (n, plate, s) => { const T = C.unit(S, n), st = L.clone(T.start), seen = []; for (const t of [...st.tags]) if (/^sg[a-z]*_\d+/.test(t)) st.tags.delete(t); for (const g of ['sgf', 'sgs', 'sgr', 'sgtf', 'sgts', 'sgtr']) st.tags.add(g + '_' + plate);
    const W = L.luck(S, T, st, r => { if (r.file === FILE) seen.push(r.p); return isSpall(r); }); L.hit(W, C.place(L, T, 'hull'), 'front', C.shell(S, s)); L.run(W, .1); return seen.length ? seen[0] : 0; };
  for (const plate of [5, 8, 10, 13, 16, 20, 25, 30, 35, 40, 45, 50, 60, 70, 80, 90, 100, 120, 150, 180, 220, 260]) {
    const out = [], want = [];
    for (const s of ['ap57', 'ap75', 'ap88', 'ap88l', 'ap122', 'he105', 'he122']) { const x = SHELL[s]; want.push(s + ' ' + L.r4(x.he && plate <= x.lodge ? x.base * 1.2 : share(x, plate))); out.push(s + ' ' + L.r4(first('tiger', plate, s))); }
    K.is('fraction on a plate of ' + plate + ' mm', out.join(', '), want.join(', '), FILE + ' robz_spall_plate, robz_spall_step, robz_spall_fraction');
  }
  // 10. shock: seconds until turret and guns work again (class row, as before the build), the driving after half the time
  const works = { gun: W => W.state.weapons.get('gun') !== false, turret: W => W.state.ik.get('turret') !== false, drive: W => W.state.chassis !== false };
  const back = (T, ev, what, yes = isSpall) => { const W = L.luck(S, T, null, yes), e = ev.slice(); let last = 0; for (let t = 0; t <= 40; t += .5) { while (e.length && e[0][0] <= t) e.shift()[1](W); if (!works[what](W)) last = t; L.run(W, .5); } return last ? last - .5 : 0; };   // seconds after the first hit, which comes at 1 s; seen every 0.5 s
  const rows = ROWS.heavy.bullet_hit;
  for (const s of ['ap57', 'ap75', 'ap88l', 'ap122', 'he105', 'he122']) {
    const T = rows[SHELL[s].chance].crew_shock_time;
    for (const [w, d] of [['hull', T / 2], ['turret', 0]]) { const e = [[1, hitAt(w, 'left', s)]]; K.near('tiger ' + w + ' left ' + s + ' spall: guns work again after', back(U, e, 'gun'), T, 0, FILE + ' robz_spall_shock'); K.near('tiger ' + w + ' left ' + s + ' spall: turret works again after', back(U, e, 'turret'), T, 0, FILE + ' robz_spall_shock'); K.near('tiger ' + w + ' left ' + s + ' spall: drives again after', back(U, e, 'drive'), d, .5, FILE + ' robz_spall_shock'); }
  }
  { const T = C.unit(S, 't34'), e = [[1, W => L.hit(W, C.place(L, T, 'hull'), 'front', C.shell(S, 'he105'))]]; K.near('t34 hull front he105 bursts inside: guns work again after', back(T, e, 'gun'), ROWS.medium.bullet_hit['shell_big fg'].crew_shock_time, 0, FILE + ' robz_spall_shock'); }
  // 11. two stuns: the guns come back when the longest one ends. Times: spall as above, a 57 mm that goes through 7 s, near burst 1 s
  const big = rows.highvel_verybig.crew_shock_time, small = rows.highvel_small.crew_shock_time, he = rows['shell_verybig fg'].crew_shock_time;
  const near = W => { L.blast(W, 'blast_hit', 'body1', 5, C.shell(S, 'he105')); L.blast(W, 'blast', 'body1', 5, C.shell(S, 'he105')); };
  const STUN = 'tank.inc: the end of this stun gives weapons and driving back without asking robz_stun_over (penetration rows, blast_damage_contusion)';
  K.near('tiger ap122 spall, ap57 spall 3 s later: guns work again after', back(U, [[1, hitAt('hull', 'left', 'ap122')], [4, hitAt('hull', 'left', 'ap57')]], 'gun'), Math.max(big, 3 + small), 0, 'general_scripts_defines.inc robz_stun_over');
  K.near('tiger ap57 spall, ap122 spall 3 s later: guns work again after', back(U, [[1, hitAt('hull', 'left', 'ap57')], [4, hitAt('hull', 'left', 'ap122')]], 'gun'), 3 + big, 0, 'general_scripts_defines.inc robz_stun_over');
  K.near('tiger ap122 spall, ap57 goes through 1 s later: guns work again after', back(U, [[1, hitAt('hull', 'left', 'ap122')], [2, hitAt('hull', 'left', 'ap57', 'pierce')]], 'gun'), Math.max(big, 1 + ROWS.heavy.pierce.shell_small.crew_shock_time), 0, STUN);
  K.near('tiger he122 spall, near burst 1 s later: guns work again after', back(U, [[1, hitAt('hull', 'left', 'he122')], [2, near]], 'gun'), he, 0, STUN);
  K.near('tiger he122 spall, near burst 1 s later: drives again after', back(U, [[1, hitAt('hull', 'left', 'he122')], [2, near]], 'drive'), he / 2, .5, STUN);
  // the same without a spall: a crew stun of 15 s (as 149 mm and more gives it) and a near burst. Shows whether the fault is older
  K.near('tiger crew stun of 15 s, near burst 1 s later: guns work again after', back(U, [[1, W => L.call(W, 'zz_shock15')], [2, near]], 'gun'), 15, 0, STUN);
  // 2026-12-22 owner: "yes" to "Stop a short stun from ending a longer one early": a pierce and a rifle bullet through thin plate (B-2) too
  const GDI = 'general_scripts_defines.inc robz_stun_release', deep = ROWS.heavy.pierce.shell_verybig.crew_shock_time, thin = W => L.pierce(W, C.place(L, U, 'hull'), 'left', ['bullet', 'rifle', 'ap']);
  K.near('tiger ap122 goes through, rifle AP goes through 1 s later: guns work again after', back(U, [[1, hitAt('hull', 'left', 'ap122', 'pierce')], [2, thin]], 'gun'), deep, 0, GDI);
  K.near('tiger ap122 goes through, rifle AP goes through 1 s later: drives again after', back(U, [[1, hitAt('hull', 'left', 'ap122', 'pierce')], [2, thin]], 'drive'), deep / 2, .5, GDI);
  K.near('tiger ap122 goes through, ap57 goes through 1 s later: guns work again after', back(U, [[1, hitAt('hull', 'left', 'ap122', 'pierce')], [2, hitAt('hull', 'left', 'ap57', 'pierce')]], 'gun'), deep, 0, GDI);
  K.near('tiger ap122 goes through, near burst 1 s later: guns work again after', back(U, [[1, hitAt('hull', 'left', 'ap122', 'pierce')], [2, near]], 'gun'), deep, 0, GDI);
  K.near('tiger rifle AP goes through alone: guns work again after', back(U, [[1, thin]], 'gun'), 0, 0, 'tank.inc damage_process_pierce, stun 0');
  // every row with a stun has its tags in the lists of robz_stun_release
  { const list = require('fs').readFileSync(S.scripts + '/tank/general_scripts_defines.inc', 'latin1'), miss = [];
    for (const [c, r] of Object.entries(ROWS)) for (const [s, v] of Object.entries(r.pierce)) if (v.crew_shock_time > 0) for (const p of ['ph_', 'pw_', 'pt_']) if (!list.includes('tagged "' + p + s + '"')) miss.push(c + ' ' + p + s);
    K.is('penetration rows with a stun that robz_stun_release does not know', miss.join(', ') || 'none', 'none', GDI); }
  // the same gun hits hull and turret, 5 s apart: both stuns have the same length, the second one counts to its end
  const big88 = rows.highvel_big.crew_shock_time;
  for (const [a, b] of [['hull', 'turret'], ['turret', 'hull']]) K.near('tiger ap88l spall at the ' + a + ', at the ' + b + ' 5 s later: guns work again after', back(U, [[1, hitAt(a, 'left', 'ap88l')], [6, hitAt(b, 'left', 'ap88l')]], 'gun'), 5 + big88, 0, 'general_scripts_defines.inc crew_shock_turret, own tag sv_');
  // two shells in one tick: one roll, and its chance and its fraction belong to the same shell (the first)
  for (const [a, b] of [['he122', 'ap57'], ['ap57', 'he122']]) {
    const chance = [], frac = [], W = L.luck(S, U, null, r => { (isSpall(r) ? chance : r.file === FILE ? frac : []).push(L.r4(r.p)); return isSpall(r); });
    hitAt('hull', 'front', a)(W); hitAt('hull', 'front', b)(W); L.run(W, .1); const x = SHELL[a];
    K.is('tiger hull front ' + a + ' and ' + b + ' in one tick: chance and fraction', chance.join(' ') + ', ' + frac[0], L.r4(rows[x.chance].hit_tank__inter_spall * FACE.front) + ', ' + L.r4(share(x, 100)), 'tank.inc damage_process_bullet_hit, tag sp_pend');
  }
  // full turret pool while the player drives (then a broken turret leaves no mark sp_tbrk): the pool rolled the crew, the 149 mm rule must not
  { const st = L.clone(U.start); st.tags.add('wp_turret_10'); const W = L.luck(S, U, st, r => r.file === 'safety_bighe.inc', { env: { user_control: true } }); hitAt('turret', 'left', 'he150')(W); L.run(W, 5);
    K.is('tiger he150, turret pool full, driven by the player: men dead by the 149 mm rule', [...W.state.crew.dead].join(' ') || 'none', 'none', 'safety_bighe.inc robz_bighe_direct'); }
  // open top with thin plate: the burst inside the plate and the burst over the open turret are two systems. Watched, not judged
  { const T = C.unit(S, 'm10'), go = own => L.sample(S, T, null, W => { const v = C.place(L, T, 'turret'), s = C.shell(S, 'he105'); L.hit(W, v, 'left', s); if (own) L.blast(W, 'blast_hit', v, 8.5, s); L.run(W, 1); }, g => [...g].some(x => /^dead/.test(x)) ? ['any'] : [], 300, 11, bare0).p('any');
    K.value('m10 turret left he105, burst inside the plate: someone dies', go(false)); K.value('m10 turret left he105, with the burst over the open top: someone dies', go(true)); }
  // 12. HE on the turret front may damage the gun: chance after a spall = the product of the rolls of the spall that it needs
  for (const s of ['he105', 'he122']) {
    const seen = new Map(), go = off => { const W = L.luck(S, U, null, r => { if (r.file === FILE) seen.set(r.id, r.p); return roll(r) && r.id !== off; }); hitAt('turret', 'front', s)(W); L.run(W, 5); return W; };
    const W = go(null), need = [...seen].filter(([id]) => L.partIs(go(id), 'gun') === 'work');
    K.is('tiger turret front ' + s + ' spall, every spall roll lucky: gun', L.partIs(W, 'gun'), 'broken', FILE + ' robz_spall_parts'); K.near('tiger turret front ' + s + ' spall: gun damaged', need.reduce((a, x) => a * x[1], 1), share(SHELL[s], 120) * .25, .0015, FILE + ' robz_spall_parts');
    K.is('tiger turret front ' + s + ' spall, every spall roll lucky: turret stuck', W.state.tags.has('robz_turr_stick'), false, FILE + ' robz_spall_parts, AP only');
  }
  // 13. ammunition fire at the turret, side and engine: penetration of the same place and load x fraction x 0.4
  for (const [w, side, s] of [['turret', 'left', 'ap122'], ['turret', 'front', 'ap88l'], ['hull', 'left', 'ap75'], ['hull', 'left', 'ap57'], ['engine', 'back', 'ap122']]) {
    const fire = ev => { const f = o => L.one(S, U, null, W => { hitAt(w, side, s, ev)(W); L.run(W, 5); }, 'knocked out', o); return 1 - (1 - f({ load: 'd' })) / (1 - f({ load: 'none', explosiveAmount: 0 })); };
    const x = SHELL[s], plate = w === 'engine' ? 80 : PLATE.tiger[w + ' ' + side], hit = Math.min(1, rows[x.chance].hit_tank__inter_spall * FACE[side]);
    K.near(['tiger', w, side, s, 'load band d: ammunition fire'].join(' '), fire('hit'), s === 'ap57' || w === 'engine' ? 0 : fire('pierce') * hit * share(x, plate) * .4, .0015, FILE + ' robz_spall_fire');
  }
  // 14. never two crew rolls: a turret that breaks in the hit rolls its crew, then the spall and the 149 mm rule must not
  for (const s of ['he105', 'he122', 'he150']) {
    const W = L.luck(S, U, null, r => roll(r) || r.file === 'safety_bighe.inc'); L.part(W, 'turret', 1); hitAt('turret', 'left', s)(W); L.run(W, 5);
    K.is('tiger ' + s + ' breaks the turret and spalls, break rolls fail: men dead', [...W.state.crew.dead].join(' ') || 'none', 'none', FILE + ' robz_spall_effect, tag sp_tbrk');
  }
  // 15. a shell that goes through does not spall
  { const W = L.luck(S, U, null, isSpall); hitAt('hull', 'left', 'ap122', 'pierce')(W); L.run(W, 3); K.is('tiger ap122 goes through: spalls', W.state.reports.filter(r => /spalling/i.test(r.text)).length, 0, 'tank.inc damage_process_pierce, tag sp_pend'); }
  // 16. every tank in the mod: one plate tag for hull front, side and rear, so that no plate has to be guessed
  const fs = require('fs'), bad = []; let n = 0;
  for (const c of ['tank_light', 'tank_medium', 'tank_heavy']) { const d = L.MOD + '/resource/entity/-vehicle/' + c; for (const f of fs.readdirSync(d)) if (fs.statSync(d + '/' + f).isDirectory()) for (const x of fs.readdirSync(d + '/' + f)) {
    const m = /^(.*)\.def$/i.exec(x); if (!m || /_x+$/i.test(m[1])) continue; n++; const held = S.units.has(m[1]);
    try { const T = [...S.unit(m[1], c, f).start.tags], miss = ['sgf', 'sgs', 'sgr'].filter(p => !T.some(t => new RegExp('^' + p + '_\\d+$').test(t))); if (miss.length) bad.push(m[1] + ' (' + miss.join(' ') + ')'); } catch (e) { bad.push(m[1] + ': ' + e.message); }
    if (!held) S.units.delete(m[1]);
  } }
  K.value('tanks looked at', n); K.is('tanks without a plate tag', bad.join(', ') || 'none', 'none', 'tag line SAFETYGEN of the unit def');
}
module.exports = { about: 'men, parts, fire and shock after a spall, by shell, place and plate', run,
  breaks: [{ what: 'loader behind the Tiger hull at a big shell 0.3 set to 0.6 (safety_spall.inc)', edits: [{ file: 'tank/safeties/safety_spall.inc', from: 'd(1)     g(0.25)  l(0.3)   c(0.25)  s(0.25)', to: 'd(1)     g(0.25)  l(0.6)   c(0.25)  s(0.25)' }] },
    { what: 'spall chance of 75 mm AP on medium tanks 0.15 set to 0.3 (tank_medium.inc)', edits: [{ file: 'tank/tank_medium.inc', from: 'hit_tank__inter_spall(0.15)', to: 'hit_tank__inter_spall(0.3)' }] },
    { what: 'plate of 80 mm counts as thin for a 76 mm shell (safety_spall.inc)', edits: [{ file: 'tank/safeties/safety_spall.inc', from: '%t_80" {tags add "sp_px sp_g_57 sp_h_57 sp_g_76 ', to: '%t_80" {tags add "sp_px sp_g_57 sp_h_57 ' }] }] };

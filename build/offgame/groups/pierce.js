// pierce: a shell goes through hull, turret or engine. Every man and every part has its chance row by tank class and shell.
// Expected: expected/pierce.json (the rows before the spall build of 2026-12-22, which must not change them) times the fixed
// factors of the rule. The load is set to "no propellant", so ammunition fire does not mix in (that is the group fire).
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const ROWS = require('../expected/pierce.json');
const SIZE = { ap57: 'shell_small', ap75: 'shell_medium', ap88: 'shell_big', ap122: 'shell_verybig' };
const UNCAPPED = ['ap57', 'ap122'];                        // tag aphe or aphebc: the owner's shatter rule is for uncapped shells only
const MEN = { driver: 'driver', gunner: 'gunner_main', charger: 'charger', commander: 'commander', gunner2: 'gunner2' };
const CELLS = { t70: ['ap75', 'ap88'], t34: ['ap57', 'ap75', 'ap88', 'ap122'], pz4h: ['ap88'], stug: ['ap75'], tiger: ['ap75', 'ap122'], is2: ['ap88'], churchill: ['ap88'], m10: ['ap75'] };
const both = (first, then) => (1 - first) * then;         // the second roll runs only when the first failed

function expected(r, where, side, turret) {
  const e = {}, put = (n, d, b) => { e[n + ' destroyed'] = d; e[n + ' broken'] = both(d, b); };
  if (where === 'engine') { put('engine', .3 * r.pierce_engine__engine_brake, r.pierce_engine__engine_brake); for (const m in MEN) e['dead ' + m] = 0; return e; }
  const p = where === 'hull' ? 'body' : 'turret';
  for (const m in MEN) e['dead ' + m] = r['pierce_' + p + '__kill_' + MEN[m]];   // turret: a broken turret adds its own crew roll, below
  if (where === 'hull') {
    const t = r.pierce_transmission_break, bd = both(r.pierce_body__body_brake, .75 * r.pierce_body__body_destroy);
    if (side === 'front') put('transmission', .3 * t, .85 * t); else { e['transmission destroyed'] = 0; e['transmission broken'] = (side === 'back' ? .2 : .4) * t; }
    e['body destroyed'] = bd; e['body broken'] = r.pierce_body__body_brake;
    e['gun broken'] = r.pierce_gun_breech * (turret ? .2 : 1);
    if (turret) put('turret_drive', .05 * r.pierce_turret_drive_break, .25 * r.pierce_turret_drive_break);
    e['knocked out'] = 1 - (1 - .8 * r.pierce_internal_damage) * (1 - bd);
  } else {
    const k = side === 'front' ? 'front' : side === 'back' ? 'back' : 'left_right';
    const g = r['pierce_turret_' + k + '__gun_brake'] * (side === 'front' || side === 'back' ? .5 : .75);
    e['gun hurt'] = 1 - (1 - r.pierce_gun_breech) * (1 - g);
    // a broken or destroyed turret kills gunner, loader and commander at 0.5 each (tank.inc, {"turret"} on break).
    // The engine sends a working part that is destroyed through broken first, so a destroyed turret gives two such rolls (0.75)
    const tb = r['pierce_turret_' + k + '__turret_brake'] * (side === 'front' ? .5 : .6), td = r.pierce_turret__turret_destroy;
    for (const m of ['gunner', 'charger', 'commander']) e['dead ' + m] = 1 - (1 - e['dead ' + m]) * (td * .25 + (1 - td) * (1 - tb * .5));
    e['turret_drive destroyed'] = .4 * r.pierce_turret_drive_break;
    e['vertical_drive destroyed'] = .4 * r.pierce_gun_drive_break;
  }
  return e;
}
function run(S, K) {
  for (const n in CELLS) for (const s of CELLS[n]) {
    const U = C.unit(S, n), cls = ['light', 'medium', 'heavy'].find(c => U.start.flags.has(c + '_tank')), turret = U.tags.has('turret') || U.all.includes('turret') || U.start.flags.has('turret');
    for (const [w, side] of [['hull', 'front'], ['hull', 'left'], ['turret', 'front'], ['engine', 'back']]) {
      if (w === 'turret' && !turret) continue;
      const e = expected(ROWS[cls].pierce[SIZE[s]], w, side, turret), v = C.place(L, U, w), t = C.shell(S, s);
      // an uncapped shell can break up on the main plate (row value shell_shatter): then nothing goes through
      if (UNCAPPED.includes(s) && w !== 'engine') for (const k in e) e[k] *= 1 - ROWS[cls].pierce[SIZE[s]].shell_shatter;
      const c = L.chances(S, U, null, W => { L.pierce(W, v, side, t); L.run(W, 5); }, Object.keys(e), { load: 'none', explosiveAmount: 0 });
      for (const k in e) K.near([n, w, side, s, k].join(' '), c.get(k).p, e[k], .0015, 'tank_' + cls + '.inc row ' + SIZE[s] + ', tank.inc damage_process_pierce, rolls ' + c.get(k).rolls.slice(0, 5).join(' '));
    }
  }
}
module.exports = { about: 'chances of men and parts when a shell goes through, by tank class, shell and place: unchanged', run,
  breaks: [{ what: 'chance 1 of a dead driver behind the hull front set to 0.9 (tank_medium.inc)', edits: [{ file: 'tank/tank_medium.inc', from: 'pierce_body__kill_driver(1.00)', to: 'pierce_body__kill_driver(0.90)' }] }] };

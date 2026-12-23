// ground: trenches under HE, smoke and white phosphorus on the grounds, the end of the smoke screens, a burning man saved by water.
// Expected: BALANCE.md (trench table) and the faults B-21 to B-25 of 2026-12-22.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const FORT = 'fortify.inc trench blast_hit', SMOKE = 'grenade.inc', MAN = 'human.inc';

// a thing without a def file: only its tag words and the abilities it starts with
function thing(S, words, ables = {}) {
  return { name: null, ent: L.ia.entity(S.lib, { tags: words }), loads: { full: 0 }, ctx: null, armor: null,
    start: { parts: new Map(), wounds: [], volOff: new Map(), tags: new Set(words), flags: new Set(), ables: new Map(Object.entries(ables)) } };
}

// ---------------------------------------------------------------- trenches
// shell -> [ammo file, energy of each layer at the point of the hit], from the ammo files
const HE = {
  flak20: ['bullet20.ger.zenite.fg', [.5]], 75: ['bullet75.fg', [4.025]], 105: ['bullet105.ger.fg', [5.8, 1]], 122: ['bullet122.rus.fg', [8.625, 1.5]],
  150: ['bullet150.ger.fg', [10.7, 2]], 155: ['bullet155.us.fg', [14, 2]], 203: ['bullet203', [33, 9.45]], '203 near': ['bullet203', [9.45]],
  'M31 near': ['../reactive/m31', [10]],                                                  // its second layer, about 8 m from the piece
};
const POINTS = { flak20: 0, 75: 1, 105: 3, 122: 6, 150: 8, 155: 8, '203 near': 6, 'M31 near': 6 };
// all layers of one shell arrive in the same moment, each is one blast_hit
function shoot(S, W, n) { const [ammo, e] = HE[n], t = C.shell(S, ammo); for (const x of e) L.blast(W, 'blast_hit', null, x, t); }
const broke = W => W.trace.some(t => t.event === 'break');
const points = W => { const m = [...W.state.tags].map(t => /^(\d+)_dam$/.exec(t)).filter(Boolean).map(m => +m[1]); return m.length ? Math.max(...m) : 0; };
function trenches(S, K) {
  const go = (shots, gap) => { const U = thing(S, ['trench']), W = S.world(U, null, null, { trace: true }); for (const n of shots) { shoot(S, W, n); L.run(W, gap === undefined ? 2 : gap); } L.run(W, 2); return W; };
  for (const n in POINTS) { const W = go([n]); K.is('trench, one ' + n + ' counts', points(W), POINTS[n], FORT); K.is('trench, one ' + n + ' breaks it', broke(W), false, FORT); }
  K.is('trench, one 203 breaks it', broke(go(['203'])), true, FORT);
  for (const [shots, want] of [[['150', '150'], true], [['155', '155'], true], [['122', '122'], true], [['155', '105'], true], [['155', '75'], false], [['122', '105'], false],
    [['105', '105', '105'], false], [['105', '105', '105', '105'], true], [Array(10).fill('75'), false], [Array(11).fill('75'), true], [Array(40).fill('flak20'), false]])
    K.is('trench, ' + shots.length + ' hits ' + [...new Set(shots)].join(' and ') + ' break it', broke(go(shots)), want, FORT);
  // B-21: a weak burst just before the shell does not keep the shell out, and a run of them does not either
  K.is('trench, 155 at 0.1 s after a 20 mm burst counts', points(go(['flak20', '155'], .1)), 8, FORT + ' lock "blasted"');
  K.is('trench, 155 inside a run of 20 mm bursts counts', points(go(['flak20', 'flak20', 'flak20', '155', 'flak20', 'flak20'], .1)), 8, FORT + ' lock "blasted"');
  K.is('trench, the lock is gone 2 s after a hit', go(['155']).state.tags.has('blasted'), false, FORT + ' lock "blasted"');
}

// ---------------------------------------------------------------- smoke and WP on the grounds: which branch a round takes, against bare ground
function branches(S, file, surface) {
  const t = S.src.get('resource/set/interaction_terrain/effects/' + file).toString('latin1').replace(/;.*$/gm, '').split(/^(?=\{")/m).find(x => x.startsWith('{"' + surface + '"')), out = [];
  const at = t.indexOf('{on detonate'), body = t.slice(at < 0 ? t.indexOf('{if stuff "molotov') : at);
  for (const m of body.matchAll(/(?:\{if|else)\s+stuff\s+"([^"]+)"([\s\S]*?)(?=\belse\b|\{if\b|\{on\b|$)/g)) out.push([m[1], [...m[2].matchAll(/spawn\s+"([^"]+)"/g)].map(x => x[1]).join(' ')]);
  return out;
}
// the tag words of a round: the words of its file name (mortar50.eng.sm.ammo gives mortar50 eng sm ammo) and its {tag} words, as the game counts them
function roundWords(S, file) {
  const t = S.src.get('resource/set/stuff/' + file).toString('latin1').replace(/;.*$/gm, ''); if (/\{\s*from\b/.test(t)) throw new Error(file + ' is made from a pattern: its words are not read here');
  return [...file.split('/').pop().toLowerCase().split('.'), ...[...t.matchAll(/\{tag\b([^}]*)\}/g)].flatMap(m => m[1].replace(/"/g, ' ').trim().toLowerCase().split(/\s+/))];
}
const M = 'reactive/', SMOKES = [   // round, ammo file, effect on every ground
  ['2 inch smoke', M + 'mortar50/mortar50.eng.sm.ammo', 'smoke_shell'], ['81 mm smoke', M + 'mortar81/mortar81.eng.sm.ammo', 'ex_arm_big smoke_shell'], ['D-832 smoke', M + 'mortar81/mortar81.d832.ammo', 'ex_arm_big smoke_shell'],
  ['107 mm smoke', M + 'mortar107/mortar107.eng.sm.ammo', 'ex_arm_big smoke_shell_medium'], ['120 mm smoke', M + 'mortar120/mortar120.ger.sm.ammo', 'ex_arm_big smoke_shell_big'], ['smoke gun', 'smokegun/smoke.ammo', 'smoke_shell'],
  ['60 mm WP', M + 'mortar60/mortar60.us.wp.ammo', 'ex_wp_small'], ['81 mm WP', M + 'mortar81/mortar81.us.wp.ammo', 'ex_wp'], ['120 mm WP', M + 'mortar120/mortar120.rus.wp.ammo', 'ex_wp_big'],
];
function grounds(S, K) {
  const pick = (B, w) => { const b = B.find(b => b[0].split(/\s+/).every(x => w.includes(x))); return b ? b[1] : 'nothing'; };
  const rounds = SMOKES.map(([n, f, want]) => [n, roundWords(S, f), want]), he = roundWords(S, M + 'mortar50/mortar50.eng.fg.ammo');
  // smoke and WP rounds work on every ground, and small HE mortar rounds still burst there. A file can hold two grounds (road, bridge); of water only the puddle
  for (const f of ['rock', 'ground', 'grass', 'sand', 'mud', 'road', 'ice', 'snow', 'bridge', 'water'])
    for (const g of S.src.get('resource/set/interaction_terrain/effects/' + f + '.inc').toString('latin1').matchAll(/^\{"(\w+)"/gm)) {
      if (f === 'water' && g[1] !== 'puddle') continue;
      const B = branches(S, f + '.inc', g[1]), at = 'interaction_terrain/effects/' + f + '.inc ' + g[1];
      for (const [n, w, want] of rounds) K.is(g[1] + ', ' + n, pick(B, w), want, at);
      K.is(g[1] + ', 50 mm HE bursts', /^ex_(gren|bomb|mort)/.test(pick(B, he)), true, at);
    }
}

// ---------------------------------------------------------------- smoke: the sight block goes with the entity
function smoke(S, K) {
  for (const [n, sec] of [['smoke_shell', 92], ['smoke_shell_medium', 122], ['smoke_shell_big', 122]]) {
    const W = S.world(thing(S, [n])); L.call(W, 'spawn'); L.run(W, 200);
    const e = W.happened.find(h => h.what === 'removed from the map');
    K.is(n + ' and its sight block end at s', e ? e.at : 'never', sec, SMOKE + ' ' + n);
  }
}

// ---------------------------------------------------------------- the burning man
function man(S, K) {
  const go = (able, water) => { const W = S.world(thing(S, ['human'], { select: able })); L.call(W, '_burn'); const during = W.state.ables.get('select'); L.run(W, 1); if (water) L.call(W, 'stop_burn'); L.run(W, 3); return { W, during, after: W.state.ables.get('select'), burning: W.state.ables.get('burning') }; };
  const a = go(true, true), b = go(true, false), c = go(false, true);
  K.is('burning man can be selected while he burns', a.during, false, MAN + ' _burn');
  K.is('man saved by water burns no more', a.burning, false, MAN + ' burn_scream');
  K.is('man saved by water can be selected again', a.after, true, MAN + ' burn_scream');
  K.is('man still burning can be selected', b.after, false, MAN + ' burn_scream');
  K.is('man who never could be selected, saved by water, can be selected', c.after, false, MAN + ' burn_scream');
}

function run(S, K) { trenches(S, K); grounds(S, K); smoke(S, K); man(S, K); }
module.exports = { about: 'trenches under HE, smoke and WP on the grounds, end of smoke screens, burning man saved by water', run,
  breaks: [
    { what: 'a man saved by water stays out of reach (human.inc)', edits: [{ file: 'human.inc', from: '{able select 1}\r\n\t\t\t\t\t}', to: '}' }] },
    { what: 'sight block of smoke_shell back to 122 s (grenade.inc)', edits: [{ file: 'grenade.inc', from: '{delay 92\t; 2026-12-22', to: '{delay 122\t; 2026-12-22' }] },
    { what: '150 mm counts 6 as 122 mm (fortify.inc)', edits: [{ file: 'fortify.inc', from: 'else stuff "size_big shell_maximum"', to: 'else stuff "never"' }] },
  ] };

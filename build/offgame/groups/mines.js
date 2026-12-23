// mines: a heavy anti-tank mine under a wheel, a track, the belly or the engine, on the real armour shapes.
// Expected: the owner on 2026-12-11 ("At mine under a wheel should definitely kill a truck and a high chance to kill armored cars") and the
// tables of robz_mine.inc (robz_mine_wheel_ko, robz_mine_ko_roll, robz_mine_car). Reads antitank.mine of the mod, so a change of a layer shows up.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const sim = require(L.TOOLS + '/armorsim/sim.js'), fx = require(L.TOOLS + '/armorsim/effects.js');
const FILE = 'resource/set/stuff/explosive/antitank.mine', TAGS = ['antitank', 'mine', 'mine_heavy'], N = 150;
// [vehicle, place, chance of a knock-out, what a survivor always has (black = torn off or destroyed)]. '>= x' = at least x: the vehicle has a stronger rule of its own
const CELLS = [
  ['blitz', 'wheel', 1], ['blitz', 'belly', .5], ['gaz', 'wheel', 1], ['gaz', 'belly', .5], ['gmc', 'wheel', 1], ['gmc', 'belly', .5], ['jeep', 'wheel', 1], ['jeep', 'belly', .5],
  ['kubel', 'wheel', 1], ['kubel', 'belly', .5], ['rocket', 'wheel', 1], ['rocket', 'belly', '>= .5'], ['fueltruck', 'wheel', 1], ['fueltruck', 'belly', '>= .5'], ['guntruck', 'wheel', 1], ['guntruck', 'belly', .5],
  ['222', 'wheel', .7, 'wheel'], ['222', 'belly', .3], ['m8', 'wheel', .7, 'wheel'], ['np8', 'wheel', .4, 'wheel'],
  ['251', 'wheel', .4, 'wheel'], ['251', 'track', 0, 'track'], ['251', 'belly', .3], ['251', 'engine', .3], ['m3ht', 'wheel', .4, 'wheel'], ['m3ht', 'track', 0, 'track'], ['m3ht', 'belly', .3],
  ['zgkw', 'wheel', .4, 'wheel'], ['zgkw', 'belly', .37],   // a half-track of the car class, without the tag armored_car
  // 2026-12-22 (N-894). Flame fuel: class roll and .2 (track .1). Rockets: class roll and .1. Before: a sure loss
  ['wasp', 'track', .1, 'track'], ['wasp', 'belly', .44], ['np251_16', 'track', .1, 'track'], ['np251_16', 'belly', .44],
  ['stuka', 'wheel', .4, 'wheel'], ['stuka', 'track', .1, 'track'], ['stuka', 'belly', .37], ['sdkfz4', 'wheel', .4, 'wheel'], ['sdkfz4', 'track', 0, 'track'], ['sdkfz4', 'belly', .37],
  // review of the same day: every rocket truck rolls for its rockets; the flame tank SS-Ki was a sure loss too (heavy tank row .03 and .2)
  ['bm8', 'belly', .55], ['bm31', 'belly', .55], ['ssd', 'track', .1, 'track'], ['ssd', 'belly', .22],
  // car and light tank in one: the rule of the light tank alone. Its middle counts as the rear half, so the engine is lost
  ['wanze', 'track', 0, 'track'], ['wanze', 'belly', 0, 'engine'],
  // a floor 0.51 to 0.78 m over the mine: the marker layer of antitank.mine and robz_mine_under. Before: nothing happened
  ['m8', 'belly', .3], ['m20', 'belly', .3], ['232', 'belly', .3], ['sdkfz7', 'belly', .3], ['sdkfz7_2', 'belly', .3], ['sdkfz8', 'belly', .3], ['np8', 'track', 0, 'track'], ['np8', 'belly', .3],
  ['np8flak', 'belly', .3], ['lancia', 'belly', .3], ['m15a1', 'belly', .3], ['m15a1', 'track', 0, 'track'],
  ['jagdtiger', 'belly', .03], ['jagdtiger', 'rear', 0, 'engine'], ['m4a3m', 'belly', .1], ['m4a3m', 'rear', 0, 'engine'],
  // a mine beside the vehicle, metres from its outer edge: no belly rule for a low floor; the marker layer harms no gun
  ['humber', 'beside0.7', 0], ['staghound', 'beside0.3', 0], ['staghound', 'beside0.7', 0], ['m8', 'beside0.7', 0], ['lancia', 'beside0.7', 0], ['nw41', 'beside0.7', 0], ['nw42', 'beside0.7', 0],
  ['pz4h', 'track', 0, 'track'], ['pz4h', 'belly', .1], ['pz4h', 'engine', 0, 'engine'], ['tiger', 'track', 0, 'track'], ['tiger', 'belly', .03], ['tiger', 'engine', 0, 'engine'],
  ['is2', 'track', 0, 'track'], ['is2', 'belly', .03], ['is2', 'engine', 0, 'engine'], ['pak', 'wheel', 1], ['moto', 'wheel', 1],
];
function mine(S) {
  const t = S.src.get(FILE).toString('latin1').replace(/;.*$/gm, ''), damage = [...t.matchAll(/\{energy ([\d.]+)\}\s*\{area ([\d.]+) ([\d.]+)\}/g)].map(m => ({ type: 'blastwave', energy: +m[1], area: [+m[2], +m[3]] }));
  if (!damage.length) throw new Error('no blast layer read from ' + FILE);
  return { weapon: '(json)', name: 'antitank.mine', tags: TAGS, damage };
}
// under the lowest point of the wheel or track; under the belly and the engine the mine lies on the ground (z = 1)
function where(U, ctx, place) {
  const c = sim.centre(ctx), at = (x, y, z) => ({ origin: [x, y, z], dir: [0, 0, -1], ground: z - .1 });
  if (place === 'belly') return at(c[0], c[1], 1);
  if (place === 'rear') return at(c[0] - 30, c[1], 1);
  if (/^beside/.test(place)) { for (let i = 300; i > 0; i--) { const y = c[1] - i * .5; if (sim.hitsOf(ctx, { origin: [c[0], y, 400], dir: [0, 0, -1] }).length) return at(c[0], y - 20 * place.slice(6), 1); } }
  if (place === 'engine') return at(sim.aimVolume(ctx, 'engine')[0], c[1], 1);
  const p = place === 'track' ? 'trackleft' : [...U.start.parts.keys()].find(k => /^wheel/.test(k)), a = sim.aimVolume(ctx, p), h = sim.hitsOf(ctx, { origin: [a[0], a[1], 400], dir: [0, 0, -1] });
  return at(a[0], a[1], 400 - Math.max(...h.map(q => q.distanceM * 20)) - .2);
}
function run(S, K) {
  const M = 'robz_mine.inc ', ctxs = new Map();
  for (const [n, place, want, black] of CELLS) {
    const U = C.unit(S, n), id = n + (/^beside/.test(place) ? ', mine beside the hull at ' + place.slice(6) + ' m' : ', mine under the ' + place), R = M + (place === 'wheel' ? 'robz_mine_wheel_ko' : U.all.includes('car') ? 'robz_mine_car' : 'robz_mine_break');
    if (!ctxs.has(n)) { const c = sim.open(U.key, { src: S.src, shared: true, entityGeometry: true }); if (!c.error) c.armor.tags = U.all; ctxs.set(n, c); }   // U.all: the words after "-wheeled"
    const ctx = ctxs.get(n); if (ctx.error) { K.put(n + ' geometry', false, 'loads', ctx.error); continue; }
    const ray = where(U, ctx, place), al = new Set(); let lived = 0, dark = 0, men = 0, driver = 0;
    const go = (k, seed) => { const r = fx.effects(ctx, mine(S), 100, ray, { samples: k, seed, rng: fx.mulberry(seed), states: Array.from({ length: k }, () => fx.cloneState(U.start)), spawn: false, keepRuns: true, lib: S.lib, until: 3 });
      let d = 0; lived = dark = men = driver = 0;
      for (const q of r.runs) { const dead = (q.state.crew && q.state.crew.dead) || new Set(); men += dead.size; if (dead.has('driver')) driver++;
        if (q.state.tags.has('destroyed')) d++; else { lived++; if (black && [...q.state.parts].some(([p, x]) => p.startsWith(black) && x.damage === 2)) dark++; } L.alertsOf(q).forEach(a => al.add(a)); }
      men /= k; driver /= k; return d / k; };
    if (typeof want === 'string') { const g = go(N, 11); K.value(id + ': knocked out', g); K.put(id + ': knocked out', g >= +want.slice(3) - .13, 'at least ' + want.slice(3), g, R); }
    else if (want === 0 || want === 1) K.is(id + ': knocked out', go(N, 11), want, R);
    else K.rate(id + ': knocked out', go, want, N, R);
    if (black && lived) K.is(id + ': a vehicle that lives always has a black ' + black, dark / lived, 1, R);
    K.value(id + ': men dead', men); K.value(id + ': driver dead', driver);
    K.is(id + ': alerts', [...al].filter(a => /mine_(ko_family|volume|class|part)|wheel_class|pool_ko_twice/.test(a)).join(' '), '', M);
  }
  // a motorcycle with a red body and a red engine: a mine under its middle reaches the hull first, no wheel
  { const U = C.unit(S, 'moto'), ctx = ctxs.get('moto'), k = 20;
    for (const red of [[], ['body', 'engine']]) { const W = L.luck(S, U, null, () => false); for (const p of red) L.part(W, p, 1); L.run(W, 20); const st = L.settle(W);
      const r = fx.effects(ctx, mine(S), 100, where(U, ctx, 'belly'), { samples: k, seed: 3, rng: fx.mulberry(3), states: Array.from({ length: k }, () => fx.cloneState(st)), spawn: false, keepRuns: true, lib: S.lib, until: 8 });
      K.is('moto' + (red.length ? ' with body and engine red' : '') + ', mine under the belly: knocked out', r.runs.filter(q => q.state.tags.has('destroyed')).length / k, 1, 'moto.inc break_armor_again (B-18)'); } }
  // every car, truck and motorcycle: with every roll failing a wheel strike still ends it
  const alive = [], cut = []; let count = 0;
  for (const c of ['car', 'btr']) for (const [folder, name] of C.every(L, c)) {
    let U; try { U = S.unit(name, c, folder); } catch (e) { K.put(name + ' loads', false, 'the unit loads', e.message, c + '/' + folder); continue; }
    const v = (U.volumes.find(x => /^wheel/.test(x.name)) || {}).name; if (!v || U.start.tags.has('armored_car') || U.start.parts.has('trackleft')) continue; count++;   // a half-track has its own row (0.4)
    const W = L.luck(S, U, null, () => false); L.blast(W, 'blast_hit', v, 40, TAGS); L.blast(W, 'blast', v, 40, TAGS); L.run(W, 3);
    if (!W.state.tags.has('destroyed')) alive.push(name); if (L.alertsOf(W).some(a => /mine_(ko_family|class|part)/.test(a))) cut.push(name);
  }
  K.value('cars, trucks and motorcycles tested', count); K.is('cars, trucks and motorcycles that live through a mine under a wheel', alive.join(', ') || 'none', 'none', M + 'robz_mine_wheel_ko');
  K.is('cars, trucks and motorcycles with a mine alert', cut.join(', ') || 'none', 'none', M + 'robz_mine_wreck');
}
module.exports = { about: 'a heavy anti-tank mine under wheel, track, belly and engine, all cars and trucks', run,
  breaks: [{ what: 'a mine sets off every rocket vehicle again (cannon.inc)', edits: [{ file: 'cannon.inc', from: '{if tagged "armored_car" {tags add "rzm_lv"}}', to: '' }] },
    { what: 'the high floors are not found (robz_mine.inc)', edits: [{ file: 'robz_mine.inc', from: 'else min_energy 0.009', to: 'else min_energy 105' }] },
    { what: 'every vehicle takes the high floor rule (robz_mine.inc)', edits: [{ file: 'robz_mine.inc', from: '{tags remove "rzm_hf"}\r\n\t{if tagged', to: '{tags add "rzm_hf"}\r\n\t{if tagged' }] },
    { what: 'a mine sets off the flame tank every time (tank.inc)', edits: [{ file: 'tank.inc', from: '{if stuff "mine" ("robz_mine_fuel") else {call "explosion"}}', to: '{call "explosion"}' }] },
    { what: 'wheel strike on cars and trucks asks for the tag car again (robz_mine.inc)', edits: [{ file: 'robz_mine.inc', from: 'else\t; 2026-12-22 (owner: "yes" to the mine repair): cars, trucks', to: 'else tagged "car"\t; 2026-12-22 (owner: "yes" to the mine repair): cars, trucks' }] },
    { what: 'the crew space decides the strike again (robz_mine.inc)', edits: [{ file: 'robz_mine.inc', from: 'else volume "inbody"\r\n', to: '\r\n' }, { file: 'robz_mine.inc', from: 'else volume "op_in"', to: '' }] }] };

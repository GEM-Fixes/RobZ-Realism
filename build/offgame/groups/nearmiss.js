// nearmiss: a 150 or 203 mm shell bursts beside the vehicle. One roll per part and shell, by class, distance and line of sight.
// Expected: BALANCE.md 0zzzzzzzzzO, tables light / medium / heavy, in percent. The energies are those of the distance in the table.
'use strict';
const L = require('../lib.js'), C = require('../common.js');
const W_ = 'robz_nearmiss.inc and robz_nearmiss_cap.inc';
const TAGS = { 203: ['gc_he203', 'shell'], 150: ['gc_he150', 'shell'] };
// 203 mm at 0.9 m: two shell layers. [volume, energy, time, first volume of the layer]
const OUTER = [['body1', 24.1, .13, 1], ['trackleft', 24.1, .13], ['body1', 10.85, .13, 1], ['trackleft', 10.85, .13], ['trackright', 8, .30], ['trackright', 6, .30]];
const BOW = OUTER.map(e => [e[0], e[1], .13, e[3]]);
const FAR150 = [['body1', 14, .13, 1], ['trackleft', 14, .13], ['body1', 9.5, .13, 1], ['trackleft', 9.5, .13], ['trackright', 5, .30], ['trackright', 4, .30]];
const INNER = [['engine', 6, .2, 0, 1], ['turret1', 8, .2, 0, 1], ['gun', 8, .2], ['inbody', 6, .2]];   // the last number: the plate broke
function shell(W, U, events, tags) {
  let t = 0;
  for (const [v, e, at, first, broke] of events.slice().sort((a, b) => a[2] - b[2])) {
    const name = U.volumes.some(x => x.name === v) ? v : v === 'turret1' ? 'turret' : null; if (!name) continue;
    if (at > t) { L.run(W, at - t); t = at; }
    if (first) L.blast(W, 'blast_hit', name, e, tags); L.blast(W, 'blast', name, e, tags); if (broke) L.blast(W, 'break_armor', name, e, tags);
  }
  L.run(W, 4);
}
// engine, transmission, turret, turret_drive, vertical_drive, gun: [reached, not reached]; crew; tracks: [burst side, far, unknown]
const T = {
  t34:   { c: 'medium', 203: { engine: [30, 6], transmission: [12, 4], turret: [10, 2], turret_drive: [8, 3], vertical_drive: [6, 2], gun: [30, 10], 'dead driver': [12, 4], track: [75, 20, 45] },
           150: { engine: [21, 4], transmission: [8, 2], turret: [7, 1], gun: [20, 6], 'dead driver': [8, 2], track: [55, 12, 31] } },
  tiger: { c: 'heavy, side 80 mm', thick: true, 203: { engine: [4, 4], transmission: [2, 2], turret: [7, 1], turret_drive: [2, 2], gun: [24, 8], 'dead driver': [3, 3], track: [65, 15, 38] },
           150: { engine: [2, 2], transmission: [1, 1], turret: [4, 0], gun: [16, 5], 'dead driver': [1, 1], track: [45, 9, 25] } },
  t70:   { c: 'light', 203: { engine: [55, 20], transmission: [35, 10], turret: [18, 4], gun: [45, 15], 'dead driver': [25, 10], track: [82, 25, 56] },
           150: { engine: [40, 13], transmission: [24, 6], turret: [12, 2], gun: [32, 10], 'dead driver': [17, 6], track: [62, 16, 38] } },
};
function run(S, K) {
  for (const n in T) for (const cal of [203, 150]) {
    const U = C.unit(S, n), t = T[n][cal], out = cal === 203 ? OUTER : FAR150, bow = cal === 203 ? BOW : FAR150.map(e => [e[0], e[1], .13, e[3]]);
    const words = Object.keys(t).filter(k => k !== 'track').map(k => k.startsWith('dead') ? k : k + ' hurt'), go = ev => L.chances(S, U, null, W => shell(W, U, ev, TAGS[cal]), words.concat('trackleft hurt', 'trackright hurt', 'knocked out'));
    const res = [go(out.concat(INNER)), go(out)], b = go(bow), id = n + ' (' + T[n].c + ') ' + cal + ' mm beside: ';
    for (const w of words) ['reached', 'not reached'].forEach((r, i) => K.near(id + w + ', ' + r, res[i].get(w).p, t[w.replace(' hurt', '')][i] / 100, .002, W_));
    K.near(id + 'track of the burst side', res[1].get('trackleft hurt').p, t.track[0] / 100, .002, W_);
    K.near(id + 'far track', res[1].get('trackright hurt').p, t.track[1] / 100, .002, W_);
    K.near(id + 'burst at the bow, each track', b.get('trackright hurt').p, t.track[2] / 100, .002, W_);
    // the owner's rule: a first near miss never knocks out, not even when every roll succeeds
    const W = L.luck(S, U, null, () => true); shell(W, U, out.concat(INNER), TAGS[cal]);
    K.is(id + 'first near miss with every roll lucky: knocked out', W.state.tags.has('destroyed'), false, W_ + ' robz_nm_step_back');
    K.is(id + 'near miss tags left after 4 s', [...W.state.tags].filter(x => /^nm_/.test(x) && x !== 'nm_hull').join(' '), '', W_ + ' robz_nm_end');
    K.is(id + 'alerts', L.alertsOf(W).filter(a => a.startsWith('robz_nm')).join(' '), '', W_);
  }
  // farther away only one layer of 203 mm reaches the tank: 7.6 m and 12 m, tracks on the burst side and on the far side
  for (const [m, e, near, far] of [['7.6', 10.85, .62, .05], ['12', 5, .52, .03]]) {
    const U = C.unit(S, 't34'), c = L.chances(S, U, null, W => shell(W, U, [['body1', e, .13, 1], ['trackleft', e, .13], ['trackright', e * .6, .30]], TAGS[203]), ['trackleft hurt', 'trackright hurt', 'engine hurt']);
    K.near('t34 203 mm at ' + m + ' m: track of the burst side', c.get('trackleft hurt').p, near, .002, W_); K.near('t34 203 mm at ' + m + ' m: far track', c.get('trackright hurt').p, far, .002, W_);
    K.near('t34 203 mm at ' + m + ' m: engine, not reached', c.get('engine hurt').p, 0, .002, W_);
  }
  // small HE near a gun: damaged at most, also a second time and with every roll lucky
  for (const n of ['pak', 'aa']) for (const s of ['he20', 'he75']) {
    const U = C.unit(S, n), W = L.luck(S, U, null, () => true), tags = C.shell(S, s), vs = ['gun', 'gun1', 'body', 'turret'].filter(v => U.volumes.some(x => x.name === v));
    for (let i = 0; i < 2; i++) { vs.forEach((v, j) => { if (!j) L.blast(W, 'blast_hit', v, 3, tags); L.blast(W, 'blast', v, 3, tags); }); L.run(W, 10); }
    K.is(n + ' two near bursts of ' + s + ', every roll lucky: gun destroyed', L.partIs(W, 'gun') === 'destroyed', false, 'cannon.inc blast and blast_hit');
  }
}
module.exports = { about: 'near misses of 150 and 203 mm: parts, crew, tracks; small HE near a gun', run,
  breaks: [{ what: 'engine reached by 203 mm at 0.9 m, medium, 0.30 set to 0.75 (robz_nearmiss_cap.inc)', edits: [{ file: 'robz_nearmiss_cap.inc', from: '{if rand 0.30 ("robz_nm_deg_h" p(engine) n(Engine))}', to: '{if rand 0.75 ("robz_nm_deg_h" p(engine) n(Engine))}' }] }] };

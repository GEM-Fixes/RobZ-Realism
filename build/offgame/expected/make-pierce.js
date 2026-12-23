// make-pierce.js: writes pierce.json, the chance rows of a shell that goes through, as they were before the spall build.
// These rows are the reference "unchanged": run this again only after the owner approved a change of a pierce row.
//   node build/offgame/expected/make-pierce.js <mod folder>
'use strict';
const fs = require('fs'), dir = process.argv[2]; if (!dir) throw new Error('mod folder missing');
const out = {};
for (const c of ['light', 'medium', 'heavy']) {
  const t = fs.readFileSync(dir + '/resource/set/interaction_entity/tank/tank_' + c + '.inc', 'latin1').split(/\r?\n/).map(l => l.replace(/;.*$/, '')).join('\n');
  out[c] = { pierce: {}, bullet_hit: {} };
  for (const m of t.matchAll(/\("damage_process_(pierce|bullet_hit)"([\s\S]*?)\n\t*\)/g)) {
    const s = /staff\(([^)]*)\)/.exec(m[2])[1]; if (out[c][m[1]][s] || /^(bullet|ptr|cumul|20mm)/.test(s)) continue;
    const row = {}; for (const k of m[2].matchAll(/(\w+)\(([\d.]+)\)/g)) row[k[1]] = +k[2]; out[c][m[1]][s] = row;
  }
}
fs.writeFileSync(__dirname + '/pierce.json', JSON.stringify(out, null, 1));
console.log(Object.keys(out).map(c => c + ' ' + Object.keys(out[c].pierce).length + ' + ' + Object.keys(out[c].bullet_hit).length).join(', '));

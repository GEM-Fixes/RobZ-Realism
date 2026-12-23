// flagsectors.js: makes the flag table of the bots (resource/script/multiplayer/flag_sectors.lua) from the map files.
//
//   node build/flagsectors/flagsectors.js --check          rebuild the 54 maps that came with the source mod and compare
//   node build/flagsectors/flagsectors.js                  list the maps that have no entry yet (writes nothing)
//   node build/flagsectors/flagsectors.js --write          add the missing maps below the marker line; entries above it stay
//
// Where the figures come from: battle_zones.mi of each map (mod folder first, then map.pak and the two DLC paks of the game,
// read only). Maps whose battle_zones.mi lacks the flags or the spawn points have them in the file "map" of the same folder
// (3v3_livonia, 5v5_winter_road, 6v6_transylvanian pass, 8v8_maastricht; of 8v8_steppetown only the spawn points); there
// both files are read together. A flag is an entity flag_point..., as in the game; its visor and phase do not matter.
// 6v6_desert_plains gets no entry: all 13 flags have the name f1, and the bots know a flag by its name only.
// The rules were fitted on the 54 known maps, 487 flags (2026-12-22). --check prints the counts below; the whole line of a
// flag is the same for 433 of 487. The one other place and axis is f1 of 3v3_vapi:
//   x, y   the position of the flag, rounded                                            486 of 487 the same
//   axis   da / (da + db): distance to the nearest spawn point of team a and of team b  486 of 487 the same
//   nb     each flag and its two nearest flags, in both directions                       446 of 487 the same
//   base   the two flags nearest to each spawn point, when they lie on that team's half  95 of 108 sides the same
//          (the rest of the known maps looks touched by hand)
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.join(__dirname, '..', '..'), MOD = path.join(ROOT, 'robz realism mod 1.31.0');
const GAME = process.env.MOW_GAME || 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2';
const TOOLS = process.env.ARSENAL_TOOLS || 'C:/dev/as64/src/tools';
const FILE = path.join(MOD, 'resource/script/multiplayer/flag_sectors.lua'), MAPS = path.join(MOD, 'resource/map/multi');
const UNDO = path.join(ROOT, 'robz realism mod 1.31.0.arsenal-undo/par-20261222/resource/script/multiplayer/flag_sectors.lua');
const MARK = '  -- RobZ Realism 2026-12-22, owner: "Do all 29 but review that it doesn\'t break anything or becomes unrealistic".';
const NOTE = [MARK,
  '  -- Added below: the maps that had no entry (all 4v4 to 8v8 maps and the others). Without an entry the bots do not know',
  '  -- where the flags lie: their artillery stayed at the spawn and all groups marched to one flag. Made from the map files by',
  '  -- build/flagsectors/flagsectors.js, do not edit by hand. The 54 maps above this line are unchanged.'];
const round = v => { const r = Math.round(v); return (Math.abs(v % 1) === 0.5 && r % 2 !== 0 ? r - 1 : r) + 0; };   // a half goes to the even number, as in the source table
const dist = (p, q) => Math.hypot(p.x - q.x, p.y - q.y);

// ---------------------------------------------------------------- map files -> flags and spawn points
function points(text) {
  const flags = new Map(), bases = new Map(), names = [], re = /\{Entity "([^"]+)" (0x[0-9a-f]+)/g;
  for (let m; (m = re.exec(text));) {
    let depth = 0, i = m.index;
    for (; i < text.length; i++) { const c = text[i]; if (c === '"') { i = text.indexOf('"', i + 1); if (i < 0) return { flags, bases, names }; } else if (c === '{') depth++; else if (c === '}' && --depth === 0) break; }
    const block = text.slice(m.index, i + 1); if (!block.includes('{Extender "map_point"')) continue;
    const get = k => { const r = new RegExp('\\{' + k + ' "?([^\\s}"]+)').exec(block); return r && r[1]; }, pos = /\{Position (\S+) ([^\s}]+)/.exec(block);
    const name = get('name'), team = get('team'), flag = /^flag_point/.test(m[1]), spawn = !flag, at = { x: round(pos ? +pos[1] : 0), y: round(pos ? +pos[2] : 0) };
    if (!name && !spawn) continue;
    // a spawn point without a name, or with the letter of the other team, gets a name that starts with its team
    if (spawn && (team === 'a' || team === 'b')) { const key = name && name[0] === team ? name : team + '_' + (name || bases.size + 1); if (!bases.has(key)) bases.set(key, { ...at, team }); }
    else if (flag) { names.push(name); if (!flags.has(name)) flags.set(name, at); }
  }
  return { flags, bases, names };
}

// ---------------------------------------------------------------- flags and spawn points -> one entry, or a reason why not
function entry({ flags, bases, names = [] }) {
  const F = [...flags].map(([name, p]) => ({ name, ...p })), side = t => [...bases.values()].filter(b => b.team === t), A = side('a'), B = side('b');
  if (F.length < 2) return { why: names.length > 1 ? 'all ' + names.length + ' flags have the name ' + names[0] : 'fewer than two flags' }; if (!A.length || !B.length) return { why: 'no spawn point for team ' + (A.length ? 'b' : 'a') };
  const near = (p, list) => Math.min(...list.map(q => dist(p, q))), nb = new Map(F.map(f => [f.name, new Set()]));
  for (const f of F) { f.share = near(f, A) / (near(f, A) + near(f, B)); f.base = []; for (const g of F.filter(q => q !== f).sort((p, q) => dist(f, p) - dist(f, q)).slice(0, 2)) { nb.get(f.name).add(g.name); nb.get(g.name).add(f.name); } }
  for (const [t, list] of [['a', A], ['b', B]]) for (const b of list) for (const f of [...F].sort((p, q) => dist(p, b) - dist(q, b)).slice(0, 2)) if ((t === 'a' ? f.share : 1 - f.share) < 0.495 && !f.base.includes(t)) f.base.push(t);
  const order = (p, q) => p.localeCompare(q, 'en', { numeric: true });
  return { bases: [...bases].sort((p, q) => order(p[0], q[0])).map(([name, b]) => ({ name, x: b.x, y: b.y })), flags: F.sort((p, q) => order(p.name, q.name)).map(f => ({ name: f.name, x: f.x, y: f.y, axis: f.share.toFixed(2), nb: [...nb.get(f.name)].sort(order), base: f.base })) };
}
const key = n => /^[A-Za-z_]\w*$/.test(n) ? n : '["' + n + '"]', words = l => '{' + l.map(s => '"' + s + '"').join(',') + '}';
const lines = (name, e) => ['  ["' + name + '"] = {', '    bases = {', ...e.bases.map(b => `      ${key(b.name)}={x=${b.x}, y=${b.y}},`), '    },', '    flags = {',
  ...e.flags.map(f => `      ${key(f.name)}={x=${f.x}, y=${f.y}, axis=${f.axis}, nb=${words(f.nb)}${f.base.length ? ', base=' + words(f.base) : ''}},`), '    },', '  },'];

// ---------------------------------------------------------------- one map: battle_zones.mi, and the file "map" when that is not enough
function build(m) {
  const e = entry(points(m.text())); if (!e.why || !m.map) return e;
  const both = entry(points(m.text() + '\n' + m.map())); return both.why ? e : both;
}

// ---------------------------------------------------------------- all maps with a battle zones file
function maps() {
  const all = new Map(), { list, read } = require(TOOLS + '/lib/pak.js');
  for (const pak of ['map.pak', 'map_dlc_1.pak', 'map_dlc_2.pak']) {
    const file = path.join(GAME, 'resource', pak); if (!fs.existsSync(file)) continue;
    const ents = list(file); for (const e of ents) { const m = /^map\/multi\/([^/]+)\/battle_zones\.mi$/i.exec(e.name); if (m) all.set(m[1].toLowerCase(), { from: pak, text: () => Buffer.from(read(ents, e)).toString('latin1') }); }
  }
  for (const n of fs.readdirSync(MAPS)) { const f = path.join(MAPS, n, 'battle_zones.mi'); if (fs.existsSync(f)) all.set(n.toLowerCase(), { from: 'mod', text: () => fs.readFileSync(f, 'latin1'), map: () => { const g = path.join(MAPS, n, 'map'); return fs.existsSync(g) ? fs.readFileSync(g, 'latin1') : ''; } }); }
  return all;
}
module.exports = { points, entry, build, lines, maps, FILE, MARK };
if (require.main !== module) return;

const now = fs.readFileSync(FILE, 'latin1'), cut = now.indexOf(MARK), old = cut < 0 ? now.slice(0, now.lastIndexOf('}')) : now.slice(0, cut), known = new Set([...old.matchAll(/^  \["([^"]+)"\] = \{/gm)].map(m => m[1]));
const all = maps(), made = [], left = [];
if (process.argv.includes('--check')) {
  let same = 0, n = 0, axis = 0, place = 0, nb = 0, sides = 0; const miss = [], odd = [], set = l => [...l].sort().join();
  for (const name of known) { const m = all.get(name); if (!m) { miss.push(name); continue; } const e = build(m); if (e.why) { miss.push(name + ': ' + e.why); continue; }
    const body = old.slice(old.indexOf('["' + name + '"]')), want = body.slice(0, body.indexOf('\n  },')), home = { a: [], b: [] };
    for (const f of e.flags) { n++; const l = lines(name, { bases: [], flags: [f] })[4]; if (want.includes(l)) same++; const w = new RegExp('      ' + f.name + '=\\{x=(\\S+), y=(\\S+), axis=([\\d.]+), nb=\\{(.*?)\\}(?:, base=\\{(.*?)\\})?').exec(want), list = i => (w && w[i] || '').replace(/"/g, '').split(',').filter(Boolean);
      if (w && +w[1] === f.x && +w[2] === f.y) place++; else odd.push(name + " " + f.name + " " + f.x + "," + f.y + " was " + (w ? w[1] + "," + w[2] : "none")); if (w && w[3] === f.axis) axis++;
      if (w && set(list(4)) === set(f.nb)) nb++; for (const t of list(5)) home[t].push(f.name); }
    for (const t of ['a', 'b']) if (set(home[t]) === set(e.flags.filter(f => f.base.includes(t)).map(f => f.name))) sides++; }
  console.log(`known maps ${known.size}, not rebuilt: ${miss.join(', ') || 'none'}\nflags ${n}: place the same ${place}, axis the same ${axis}, neighbours the same ${nb}, whole line the same ${same}\nhome flags: ${sides} of ${2 * (known.size - miss.length)} sides the same\nother place: ${odd.join("; ") || "none"}`);
  process.exitCode = miss.length || place < n * 0.99 || axis < n * 0.99 ? 1 : 0;
} else {
  for (const name of [...all.keys()].sort((p, q) => p.localeCompare(q, 'en', { numeric: true }))) { if (known.has(name)) continue; const e = build(all.get(name)); if (e.why) left.push(name + ' (' + e.why + ')'); else made.push([name, e]); }
  console.log(`${known.size} known, ${made.length} to add (${made.reduce((s, m) => s + m[1].flags.length, 0)} flags), left out: ${left.join(', ') || 'none'}`);
  if (process.argv.includes('--write')) {
    if (!fs.existsSync(UNDO)) { fs.mkdirSync(path.dirname(UNDO), { recursive: true }); fs.copyFileSync(FILE, UNDO); }
    fs.writeFileSync(FILE, Buffer.from(old + [...NOTE, ...made.flatMap(([n, e]) => lines(n, e))].join('\n') + '\n}\n', 'latin1')); console.log('written: ' + FILE);
  }
}

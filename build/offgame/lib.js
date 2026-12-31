// lib.js: runs the mod's real script files outside the game, for the off-game tests (see README.md).
//
//   open({ mod, base, game, edits })  loads the scripts of one mod folder           -> suite S
//   S.unit(name, folder)              loads one unit def and spawns it              -> unit U
//   S.world(U, state, rng)            one unit in one state, ready for events       -> world W
//   hit / pierce / blast / part       feed one event into a world
//   chances(...)                      exact chance of each result (the rolls are walked, not sampled)
//   sample(...)                       seeded samples, for results that need too many rolls
//   Checks                            collects PASS and FAIL
//
// What runs the scripts: C:/dev/as64/src/tools/iasim. What reads the units: tools/armorsim. Both follow the engine source.
// Four things are corrected here, in memory only:
//   1. {tagged "x"} sees real {tag} words only, never {props} words (engine: eIA conditions, note N-859).
//   2. {con "ROBZ-ALERT name: ..."} is turned into the tag zzalert_name, so a test can see that an alert came.
//   3. {volume_bone_level 0} is unknown to iasim. A hit in these tests always has a volume, so it is read as "yes".
//   4. A {delay} restarts per action object (engine: eIA_Generic.cpp, AddTimer(this, ...)). iasim tells delays apart by file and line,
//      so two copies of one macro would end each other. Every delay gets a line name of its own.
'use strict';
const fs = require('fs'), path = require('path');
const TOOLS = process.env.ARSENAL_TOOLS || 'C:/dev/as64/src/tools';
const GAME = process.env.AS2_DIR || 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2';
const MOD = path.resolve(__dirname, '../../robz realism mod 1.31.0').replace(/\\/g, '/');
const SCRIPTS = 'resource/set/interaction_entity';
const ia = require(TOOLS + '/iasim/iasim.js'), ad = require(TOOLS + '/armorsim/armordata.js'), after = require(TOOLS + '/armorsim/after.js');
const sdlset = require(TOOLS + '/lib/sdlset.js');

const SIDE = { front: 0, top: 1, left: 2, right: 3, back: 4, bottom: 5 };

// ---------------------------------------------------------------- seeded random numbers
function mulberry(a) { return () => { a |= 0; a = a + 0x6D2B79F5 | 0; let t = Math.imul(a ^ a >>> 15, 1 | a); t = t + Math.imul(t ^ t >>> 7, 61 | t) ^ t; return ((t ^ t >>> 14) >>> 0) / 4294967296; }; }

// ---------------------------------------------------------------- files
// mod = the folder under test. A folder with scripts but no units (a small copy) takes its units from base.
// edits = [{ file, from, to }] are made in memory only: they break a value on purpose, to prove that a test can fail.
// Files are looked up one by one (edits, folder under test, base mod, game). The mod folder is never listed: that takes minutes.
function openSource(mod, base, edits) {
  const roots = [...new Set([mod, base])], over = new Map();
  const loose = k => { for (const r of roots) { try { return fs.readFileSync(r + '/' + k); } catch (e) { /* not in this folder */ } } return null; };
  for (const e of edits || []) {
    const k = SCRIPTS + '/' + e.file, t = (over.get(k) || loose(k)).toString('latin1'), n = t.split(e.from).length - 1;
    if (!n) throw new Error('self test: text not found in ' + e.file + ': ' + e.from);
    over.set(k, Buffer.from(t.split(e.from).join(e.to), 'latin1'));
  }
  const game = sdlset.createSource({ gameDir: GAME }), src = Object.create(game), lost = new Map();
  src.get = k => { if (over.has(k)) return over.get(k); if (lost.has(k)) return game.get(k); const b = loose(k); if (!b) lost.set(k, 1); return b || game.get(k); };
  src.open = (r, from) => { if (r.kind === 'fs' || r.kind === 'user') return game.open(r, from); const b = src.get(r.key); return b ? { buf: b, file: r.key, key: r.key } : null; };
  src.preInclude = key => {
    if (!key.startsWith('resource/set/stuff/') || key.endsWith('/.presets')) return [];
    const k = key.slice(0, key.lastIndexOf('/') + 1) + '.presets'; return src.get(k) ? [k] : [];
  };
  // the shells of the mod are listed (one folder), so that they can be found by name; units are added when they are loaded
  const keys = new Set(ad.keys(game));
  for (const r of roots) for (const k of list(r + '/resource/set/stuff', 'resource/set/stuff', [])) keys.add(k.toLowerCase());
  src._armorKeys = [...keys];
  return { src, folder: fs.existsSync(mod + '/resource/entity') ? mod : base };
}
function list(dir, rel, out) {
  if (fs.existsSync(dir)) for (const e of fs.readdirSync(dir, { withFileTypes: true })) { if (e.isDirectory()) list(dir + '/' + e.name, rel + '/' + e.name, out); else out.push(rel + '/' + e.name); }
  return out;
}
// the same files with {props} renamed, so that only {tag} words are read
function tagOnly(src) {
  const s = Object.create(src), fix = b => Buffer.from(b.toString('latin1').replace(/\{(\s*)props\b/gi, '{$1xprops'), 'latin1');
  s.get = k => { const b = src.get(k); return b && /\.(def|ext|inc)$/i.test(k) ? fix(b) : b; };
  s.open = (r, f) => { const x = src.open(r, f); return x && x.buf && /\.(def|ext|inc)$/i.test(x.key) ? Object.assign({}, x, { buf: fix(x.buf) }) : x; };
  return s;
}

// ---------------------------------------------------------------- prepare the loaded scripts (memory only)
let lastRoll = null;             // set when iasim reads the number of a {rand}: { p, id }
let lastMass = 0;                // set when iasim reads the number of a {min_mass}; iasim itself knows min_mass as yes or no only
function prepare(lib) {
  const seen = new Set(), alerts = new Map(); let delays = 0;
  (function go(items) {
    for (const it of items || []) {
      if (!it || typeof it !== 'object' || seen.has(it)) continue;
      seen.add(it);
      if (it.k === 'BLOCK') {
        const t = (it.items || []).filter(x => x.k !== 'BLOCK' && x.k !== 'MOD');
        const word = t[0] && t[0].k === 'IDENT' ? String(t[0].text).toLowerCase() : '';
        if (word === 'delay' || word === 'delay_ex') it.line = it.line + '~' + ++delays;
        if (word === 'con') {
          const s = t.find(x => x.k === 'STRING'), m = s && /ROBZ-ALERT\s+([A-Za-z0-9_]+)/.exec(s.value);
          if (m) {
            const at = { file: t[0].file, line: t[0].line }, n = m[1].toLowerCase();
            alerts.set(n, at);
            it.items = [{ k: 'IDENT', text: 'tags', ...at }, { k: 'IDENT', text: 'add', ...at }, { k: 'STRING', value: 'zzalert_' + n, ...at }];
            continue;
          }
        }
        if (word === 'if') {
          const all = flatItems(it.items);
          for (let i = 0; i < all.length; i++) {
            const a = all[i], b = all[i + 1];
            if (a.k !== 'IDENT') continue;
            const w = String(a.text).toLowerCase();
            if (w === 'volume_bone_level') a.text = 'true';
            if (w === 'min_mass' && b && (b.k === 'INTEGER' || b.k === 'FLOAT') && !b.massed) {
              const kg = b.value;
              Object.defineProperty(b, 'massed', { value: true });
              Object.defineProperty(b, 'value', { get() { lastMass = kg; return kg; } });
            }
            if (w === 'rand' && b && (b.k === 'INTEGER' || b.k === 'FLOAT') && !b.rolled) {
              const p = b.value, id = path.posix.basename(String(a.file || b.file || it.file || '?')) + ':' + (a.line || b.line || it.line);
              Object.defineProperty(b, 'rolled', { value: true });
              Object.defineProperty(b, 'value', { get() { lastRoll = { p, id }; return p; } });
            }
          }
        }
      }
      if (it.items) go(it.items);
    }
  })(lib.blocks.flatMap(b => [...b.on.values()].map(h => h.body)));
  return alerts;
}
function flatItems(list) { const o = []; for (const x of list || []) if (x.k === 'MOD') o.push(...flatItems(x.items)); else o.push(x); return o; }

// ---------------------------------------------------------------- open
// Test events: they start a real define of the mod, which has no event name of its own. In memory only, never in the mod.
const HOOK = { file: 'tank.inc', from: '\t{on "update_turret"', to: ['\t{on "zz_ram" ("robz_crash_stall")}', '\t{on "zz_stall" ("robz_engine_stall" args 10)}', '\t{on "zz_stick" ("robz_mod_turret_stick")}',
  '\t{on "zz_ring" ("robz_mod_ring_jam")}', '\t{on "zz_shock5" ("crew_shock" crew_shock_time(5))}', '\t{on "zz_shock15" ("crew_shock" crew_shock_time(15))}', '\t{on "update_turret"'].join('\r\n') };
function open(o = {}) {
  const mod = (o.mod || MOD).replace(/\\/g, '/'), base = (o.base || MOD).replace(/\\/g, '/');
  const { src, folder } = openSource(mod, base, [...(o.edits || []), HOOK]);
  const lib = ia.load(src, {});
  if (lib.error || !lib.blocks.length) throw new Error('no scripts read from ' + mod + ': ' + lib.error);
  const S = { mod, folder, src, lib, alerts: prepare(lib), units: new Map(), unknown: new Map(), scripts: mod + '/' + SCRIPTS };
  S.unit = (name, where, folder = name) => S.units.get(name) || loadUnit(S, name, where, folder);
  S.world = (U, state, rng, x) => world(S, U, state, rng, x);
  return S;
}
function loadUnit(S, name, where, folder) {
  const key = ('resource/entity/-vehicle/' + where + '/' + folder + '/' + name + '.def').toLowerCase();
  if (!S.src.get(key)) throw new Error('unit def not found: ' + key);
  if (!S.src._armorKeys.includes(key)) S.src._armorKeys.push(key);
  const armor = ad.vehicleArmor(key, { src: S.src }), only = ad.vehicleArmor(key, { src: tagOnly(S.src) });
  const U = { name, where, armor, ctx: { armor }, tags: new Set(minus(only.tags)), all: minus(armor.tags), key };
  U.ent = ia.entity(S.lib, { tags: U.all, name });
  U.volumes = Object.values(armor.volumes);
  U.parts = new Set(armor.parts.map(p => p.name.toLowerCase()));
  U.loads = loadRow(S, ([...U.tags].find(t => t.startsWith('robz_pm_')) || name).replace('robz_pm_', ''));   // the name tag, as the scripts read it: bm8-48 is bm8_48 there
  U.start = freshState(U);
  const W = world(S, U, U.start, () => .5); ia.fire(W, 'spawn', {}); ia.drain(W, 30);
  U.start = settle(W);
  S.units.set(name, U);
  return U;
}
// the ammunition load: the mass edges of the propellant bands and the full explosive count, from the generated rows of
// robz_cookoff_gen.inc. A test asks for a band by letter (world option load: 'a' to 'e', or 'none'); the usual load is c.
function loadRow(S, name) {
  if (!S.rows) { S.rows = new Map(); const b = S.src.get(SCRIPTS + '/robz_cookoff_gen.inc'); for (const l of (b ? b.toString('latin1') : '').split(/\r?\n/)) { const m = /tagged "robz_pm_([^"]+)"/.exec(l); if (m) S.rows.set(m[1], (S.rows.get(m[1]) || '') + l); } }
  const row = S.rows.get(name.toLowerCase()) || '', o = { full: 0 };
  for (const m of row.matchAll(/min_mass ([\d.]+) \{tags add "pb_(\w+)"\}/g)) o[m[2]] = +m[1];
  const g = /explosive_amount ([\d.]+) \{tags add "ck_gun100"\}/.exec(row); if (g) o.full = +g[1] + 1;
  return o;
}
// tag words in reading order; "-turret" takes away a turret word read before it (eTags::Apply)
function minus(words) { const s = new Set(); for (const w of words.map(t => t.toLowerCase())) if (w[0] === '-') s.delete(w.slice(1)); else s.add(w); return [...s]; }
function freshState(U) { const s = after.newState(U.ctx); s.tags = new Set(U.tags); return s; }

// ---------------------------------------------------------------- states and worlds
function clone(s) {
  const c = Object.assign({}, s);
  c.parts = new Map([...s.parts].map(([k, p]) => [k, Object.assign({}, p)]));
  c.wounds = s.wounds.slice(); c.volOff = new Map([...s.volOff].map(([k, v]) => [k, new Set(v)]));
  for (const k of ['tags', 'flags']) if (s[k]) c[k] = new Set(s[k]);
  for (const k of ['ables', 'weapons', 'ik']) if (s[k]) c[k] = new Map(s[k]);
  if (s.crew) c.crew = Object.assign({}, s.crew, { dead: new Set(s.crew.dead), off: new Set(s.crew.off || []) });
  for (const k of ['burning', 'fires', 'blasts', 'torn', 'reports']) if (s[k]) c[k] = s[k].slice();
  return c;
}
// the state after a world, with the timers that still run dropped (use one world for things that must overlap in time)
function settle(W) { return clone(W.state); }
function world(S, U, state, rng, x) {
  const o = x || {}, L = U.loads, kg = o.mass !== undefined ? o.mass : (L[o.load || 'c'] || L.b || L.a || 0) + 1;
  const env = Object.assign({}, o.env); Object.defineProperty(env, 'min_mass', { get: () => kg > lastMass });
  const st = clone(state || U.start); if (o.explosiveAmount !== undefined) st.explosiveAmount = o.explosiveAmount; else if (st.explosiveAmount == null) st.explosiveAmount = L.full;
  const W = ia.newWorld(U.ent, st, Object.assign({ ctx: U.ctx, armor: U.armor, rng: rng || (() => .5) }, o, { env }));
  W.unknown = S.unknown;
  return W;
}

// ---------------------------------------------------------------- events
// name of the volume of the unit that carries the tag; exact names first
function vol(U, tag, not = []) {
  const m = U.volumes.filter(v => v.tags.includes(tag) && !not.some(n => v.tags.includes(n)));
  const v = m.find(v => v.name === tag + '1') || m.find(v => v.name === tag) || m[0];
  return v ? v.name : null;
}
const shellCmd = (volume, side, tags) => ({ volume, value: SIDE[side], bullet: true, source: { tags: new Set(tags) }, shot: { detonate: false } });
function hit(W, volume, side, tags) { ia.fire(W, 'bullet_hit', shellCmd(volume, side, tags)); }
function pierce(W, volume, side, tags) { hit(W, volume, side, tags); ia.fire(W, 'pierce', shellCmd(volume, side, tags)); }
// ev = blast_hit (once per shell layer) or blast (once per volume reached); front = burst in front of the middle of the unit
function blast(W, ev, volume, energy, tags, front = true) {
  ia.fire(W, ev, { volume, value: energy, source: { tags: new Set(tags) }, position: [0, 0, 0], localX: front ? 1 : -1 });
}
const run = (W, seconds) => { ia.drain(W, W.time0 = (W.time0 || 0) + seconds); W.time = W.time0; };
const call = (W, ev) => ia.fire(W, ev, {});
// a part goes work (0), broken (1) or destroyed (2), with the break and repair handlers the engine fires
function part(W, name, damage) {
  const p = W.state.parts.get(name); if (!p) return false;
  after.setDamage(W.state, p, damage, {}, (ev, c) => ia.fire(W, ev, c));
  return true;
}
const partIs = (W, n) => { const p = W.state.parts.get(n); return p ? ['work', 'broken', 'destroyed'][p.damage] : 'none'; };
const alertsOf = W => [...W.state.tags].filter(t => t.startsWith('zzalert_')).map(t => t.slice(8));

// what happened between two states, as plain words
function results(W, before) {
  const S = W.state, out = new Set(), old = before.crew || { dead: new Set() };
  for (const c of S.crew.dead) if (!old.dead.has(c)) out.add('dead ' + c);
  for (const [k, p] of S.parts) { const d = before.parts.get(k).damage; if (p.damage > d) { out.add(k + ' hurt'); out.add(k + (p.damage === 2 ? ' destroyed' : ' broken')); } }
  if (S.tags.has('destroyed') && !before.tags.has('destroyed')) out.add('knocked out');
  for (const l of W.tagLog) if (l.op === 'add') { if (l.tag.startsWith('zzalert_')) out.add('alert ' + l.tag.slice(8)); else out.add('tag ' + l.tag); }
  if (S.burning.some(b => !(before.burning || []).includes(b))) out.add('burns');
  if (S.blasts.length > (before.blasts || []).length) out.add('explodes');
  return out;
}

// ---------------------------------------------------------------- exact chances
// One run of the event with chosen rolls. yes = Set of roll names that succeed; every other roll fails.
function forced(S, U, state, act, yes, x) {
  const seen = new Map(), count = new Map();
  const W = world(S, U, state, () => {
    const r = lastRoll; lastRoll = null;
    if (!r) return .5;                                     // a time with a spread, taken at its middle
    if (r.p <= 0) return 0; if (r.p >= 1) return 0;        // no real roll
    const n = (count.get(r.id) || 0) + 1; count.set(r.id, n);
    const id = r.id + '#' + n; seen.set(id, r.p);
    return yes.has(id) ? 0 : 1;
  }, x);
  lastRoll = null;
  act(W);
  return { got: results(W, state || U.start), seen, W };
}
// chances(S, U, state, act, want) -> Map result -> { p, runs, rolls }
//   want: list of results (exact words of results()) or a function that turns a result set into a list of own words.
//   A word may join results: 'dead gunner & not knocked out'.
//   Steps: 1. all rolls fail; 2. each roll alone succeeds, and what it opens; this finds the rolls that matter for a result;
//   3. only those are walked through, with the product of their chances. Rolls that do not matter stay failed.
function chances(S, U, state, act, want, x) {
  const list = Array.isArray(want) ? want : null, split = w => w.split(' & ').map(q => q.replace(/^not /, ''));
  const has = (g, w) => w.split(' & ').every(q => q.startsWith('not ') ? !g.has(q.slice(4)) : g.has(q));
  const single = list && [...new Set(list.flatMap(split))], words = g => list ? single.filter(w => g.has(w)) : want(g), seen_ = (g, w) => list ? has(g, w) : want(g).includes(w);
  const base = forced(S, U, state, act, new Set(), x), memo = new Map(), matter = new Map(), info = [], found = [];
  let runs = 1;
  const add = (w, ids) => { if (!matter.has(w)) matter.set(w, new Set()); ids.forEach(i => matter.get(w).add(i)); };
  (function look(par, chain, depth) {
    const pw = new Set(words(par.got));
    for (const id of par.seen.keys()) {
      if (chain.includes(id) || depth > 1 && info[0].seen.has(id)) continue;
      const c = chain.concat(id), key = c.slice().sort().join('|'); if (memo.has(key)) continue; memo.set(key, 1);
      if (runs++ > 6000) throw new Error('too many rolls, use sample()');
      const r = forced(S, U, state, act, new Set(c), x), rw = new Set(words(r.got));
      info.push({ chain: c, seen: r.seen, par: par.seen });
      for (const w of new Set([...pw, ...rw])) if (pw.has(w) !== rw.has(w)) found.push([w, c]);
      if (depth < 4 && [...r.seen.keys()].some(k => !par.seen.has(k))) look({ got: r.got, seen: new Map([...r.seen].filter(([k]) => !par.seen.has(k))) }, c, depth + 1);
    }
  })((info.push({ chain: [], seen: base.seen, par: new Map() }), base), [], 1);
  // the same roll is also met behind rolls that have nothing to do with it (the gunner's roll behind the driver's): only the shortest
  // chains count. Needed since the seats gunner1 and gunner3 roll too (2026-12-31): 18 rolls were walked for one man, 2 are his
  for (const [w, c] of found) if (!found.some(([v, d]) => v === w && d.length < c.length && d.every(i => c.includes(i)))) add(w, c);
  // a roll that takes away a roll that matters, matters too (else branches)
  for (const ids of matter.values()) for (let more = true; more;) {
    more = false;
    for (const i of info) if (i.chain.length) { const last = i.chain[i.chain.length - 1]; if (!ids.has(last)) for (const y of ids) if (i.par.has(y) && !i.seen.has(y)) { i.chain.forEach(z => ids.add(z)); more = true; break; } }
  }
  const out = new Map();
  for (const w of list || matter.keys()) {
    const ids = new Set((list ? split(w) : [w]).flatMap(q => [...(matter.get(q) || [])])); let p = 0, n = 0;
    const stack = [new Map()];
    while (stack.length) {
      const pre = stack.pop();
      if (n++ > 5000) throw new Error('too many rolls for "' + w + '" (' + ids.size + '), use sample()');
      const r = forced(S, U, state, act, new Set([...pre].filter(e => e[1]).map(e => e[0])), x);
      let q = 1; const path_ = new Map();
      for (const [id, c] of r.seen) {
        if (!ids.has(id)) continue;
        const v = pre.get(id) === true;
        if (!pre.has(id)) stack.push(new Map([...path_, [id, true]]));
        path_.set(id, v); q *= v ? c : 1 - c;
      }
      if (seen_(r.got, w)) p += q;
    }
    out.set(w, { p, runs: n, rolls: [...ids] }); runs += n;
  }
  out.runs = runs;
  return out;
}
// luck(S, U, state, fn) -> world whose rolls are decided by fn({ p, file, line, id }): true = the roll succeeds
function luck(S, U, state, fn, x) {
  return world(S, U, state, () => { const r = lastRoll; lastRoll = null; if (!r) return .5; if (r.p <= 0 || r.p >= 1) return 0; const [file, line] = r.id.split(':'); return fn({ p: r.p, file, line: +line, id: r.id }) ? 0 : 1; }, x);
}
const one = (S, U, state, act, want, x) => chances(S, U, state, act, [want], x).get(want).p;

// ---------------------------------------------------------------- samples
function sample(S, U, state, act, words, n = 300, seed = 11, x) {
  const c = new Map();
  for (let i = 0; i < n; i++) {
    const W = world(S, U, state, mulberry(seed * 7919 + i * 104729), x);
    act(W);
    for (const w of new Set(words(results(W, state || U.start), W))) c.set(w, (c.get(w) || 0) + 1);
  }
  return { n, p: w => (c.get(w) || 0) / n, words: [...c.keys()] };
}

// ---------------------------------------------------------------- checks
class Checks {
  constructor(group) { this.group = group; this.rows = []; this.values = {}; }
  put(name, ok, want, got, where) { this.rows.push({ group: this.group, name, ok: !!ok, want: String(want), got: String(got), where: where || '' }); return !!ok; }
  is(name, got, want, where) { this.value(name, got); return this.put(name, String(got) === String(want), want, got, where); }
  near(name, got, want, tol, where) { this.value(name, got); return this.put(name, Math.abs(got - want) <= tol + 1e-9, r4(want) + (tol > .002 ? ' +- ' + r4(tol) : ''), r4(got), where); }
  below(name, got, max, where) { this.value(name, got); return this.put(name, got <= max + 1e-9, 'at most ' + r4(max), r4(got), where); }
  // a sampled chance: pass inside 3.3 standard errors, else once more with four times the samples
  rate(name, fn, want, n, where, extra = 0) {
    const lim = k => 3.3 * Math.sqrt(Math.max(want * (1 - want), .0025) / k) + extra;
    let g = fn(n, 11); if (Math.abs(g - want) > lim(n)) { n *= 4; g = fn(n, 977); }
    this.value(name, g); return this.put(name, Math.abs(g - want) <= lim(n), r4(want) + ' +- ' + r4(lim(n)), r4(g) + ' (' + n + ' samples)', where);
  }
  value(name, v) { this.values[name] = typeof v === 'number' ? Math.round(v * 1e5) / 1e5 : String(v); }   // kept for --compare
}
const r4 = x => typeof x === 'number' ? String(Math.round(x * 1e4) / 1e4) : String(x);

// ---------------------------------------------------------------- shells: tags read from the mod's ammo file
// words of the file name, the {tag} words of the pattern files it is made from, then its own {tag} words
function shellTags(S, name) {
  const out = [];
  (function read(key) {
    const root = ad.parse(S.src, key); if (!root) throw new Error('ammo file not found: ' + key);
    (function go(b) {
      const items = flatItems(b.items);
      for (let i = 0; i < items.length; i++) {
        const it = items[i];
        if (it.k === 'IDENT' && it.text === 'from' && items[i + 1]) { const w = items[i + 1].value.split(/\s+/); read('resource/set/stuff/shell/' + w.filter(x => x !== 'pattern').join('.') + '.pattern'); }
        if (it.k !== 'BLOCK') continue;
        const w = flatItems(it.items), h = w[0] && w[0].k === 'IDENT' ? w[0].text.toLowerCase() : '';
        if (h === 'tag') out.push(...w.filter(x => x.k === 'STRING').flatMap(x => x.value.split(/\s+/))); else if (h === 'from' || !h || i === 0) go(it);
      }
    })(root);
  })('resource/set/stuff/shell/' + name + '.ammo');
  return minus(['shell', ...name.split('.'), ...out]);
}

module.exports = { open, chances, luck, one, sample, forced, hit, pierce, blast, run, call, part, partIs, alertsOf, results, settle, clone, vol, shellTags, Checks, mulberry, SIDE, SCRIPTS, MOD, GAME, TOOLS, ia, ad, after, r4 };

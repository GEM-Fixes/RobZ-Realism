// =====================================================================================================================
// layered_vehicle_gen.js - writes set/interaction_entity/layered_sounds.inc: the mid and far layers (and the tails) of the
//   layered gun sounds for every RobZ unit with a weapon place, and counts the event budget of every unit with it.
// =====================================================================================================================
// 2026-12-24 godny merge (owner: "smart merge this ... into the robz repo"; "Sounds uniforms and textures can all be brought over").
//   The item (workshop 3276952902) had build_layered_sounds.py: a {"vehicle"} block with {on "link_weapon"} and {on fire "<slot>"}
//   for 16 slot names on EVERY vehicle, plus one {on "layered_default_<slot>"} per unit, made from the 1.30.10 vehicle defs.
//   That is 17 to 20 events more on every vehicle; RobZ units are at 249 of 250 (N-793). This generator writes the same sounds with
//   no new event on almost every unit:
//     - only the slots a unit really has, with the sound of the weapon its def puts there (RobZ defs and RobZ guns, {from} followed)
//     - the sounds are linked in {on spawn} (every vehicle and gun has that event already), which also runs again after a save is
//       loaded: linked sounds are not in a save (eInteractionEntity m_sounds), tags are. The item linked them once behind a saved tag,
//       so after a load only the near layer was left.
//     - no {on "link_weapon"} and no {on "layered_default_*"}: those were 1 to 4 custom events per unit.
//   What is lost: a weapon put into a vehicle slot by hand keeps the mid and far layer of the def's weapon (the near layer is the
//   fireSound of the weapon itself and follows it).
//
// usage
//   node layered_vehicle_gen.js --mod "<RobZ mod folder>" --game "<AS2 folder>" --types layered_types.json --out <file>
//        [--stuff <dir>]...    stuff folders (dir holding set/stuff/...), first given wins, the mod's own is always last
//        [--set <dir>]...      interaction_entity overlays for the count (dir holding set/interaction_entity/...), first wins
//        [--set64 <dir>]...    the same for the AS64 Enhanced reader (before the mod's as64/resource)
//        [--entityset <file>]  entity.set to count with (default: the overlays' / the mod's)
//        [--sounds <dir>]      sound root (holding weapon/shot/layered) to check every linked folder
//        [--report <file>]     table of units, slots, weapons and sounds
//        [--no-game-units]     leave out the base game's vehicles that the mod has no def for
//        [--min N]             list units at N events or more (default 247)
//   exit 1 when a unit goes over 250 events on a reader, or a weapon names a sound type the table does not have.
// Reads only. Writes only --out and --report. node, no other tool needed but C:/dev/as64/src/tools (sdlx) for the count.
// ---------------------------------------------------------------------------------------------------------------------
'use strict';
const fs = require('fs'), path = require('path');
const A = process.argv.slice(2);
const arg = (n, d) => { const i = A.indexOf(n); return i >= 0 ? A[i + 1] : d; };
const args = n => A.reduce((a, x, i) => (x === n ? a.concat(A[i + 1]) : a), []);
const MOD = arg('--mod'), GAME = arg('--game'), OUT = arg('--out'), TYPES = arg('--types', path.join(__dirname, 'layered_types.json'));
const LIMIT = 250, MIN = Number(arg('--min', 247));
if (!MOD || !GAME || !OUT) { console.error('usage: see the head of this file'); process.exit(2); }
const T = 'C:/dev/as64/src/tools/';
const sdlset = require(T + 'lib/sdlset'), sdlx = require(T + 'lib/sdlx'), M = require(T + 'keylint/model');
const rd = p => fs.readFileSync(p, 'latin1');
const exists = p => { try { return fs.statSync(p).isFile(); } catch (e) { return false; } };

// ---- 1. sound type table (from the item's layered_fire: link layers, tail delay) ----------------------------------------
const TT = JSON.parse(fs.readFileSync(TYPES, 'utf8'));   // {order:[type], types:{type:{links:[[layer,folder]],delay,plays,tailPlays}}}

const src = sdlset.createSource({ gameDir: GAME, mods: [path.basename(MOD)], folder: MOD, exe: 'as64' });

// ---- 2. stuff: name -> {from, ls (own ls_ tags), fire (own fireSound)} over the stuff layers --------------------------------
const stuffLayers = args('--stuff').concat(path.join(MOD, 'resource'));
const stuff = new Map();
const walk = (dir, acc) => { let l; try { l = fs.readdirSync(dir, { withFileTypes: true }); } catch (e) { return acc; }
  for (const e of l) { const p = path.join(dir, e.name); if (e.isDirectory()) walk(p, acc); else acc.push(p); } return acc; };
for (const layer of stuffLayers) {
  for (const p of walk(path.join(layer, 'set', 'stuff'), [])) {
    const name = path.basename(p).toLowerCase();
    if (name.includes('.')) continue;                      // patterns (x.pattern), presets: no weapon
    if (stuff.has(name)) continue;                         // a higher layer has it
    stuff.set(name, parseStuff(rd(p), p));
  }
}
function parseStuff(raw, p) {
    const txt = raw.replace(/^<<<<<<<[^\n]*\n|^=======[^\n]*\n[\s\S]*?^>>>>>>>[^\n]*\n/gm, '');   // a conflict left: HEAD side
    const code = txt.split(/\r?\n/).map(l => l.replace(/;.*$/, ''));   // CRLF files: \r would keep the comment
    const from = (code.join('\n').replace(/^\s+/, '').match(/^\{from\s+"([^"]+)"/) || [])[1];   // the first word of the file, after its comment head
    const ls = []; let fire = null;
    for (const l of code) { let m = l.match(/\{tag\s+"([^"]+)"/); if (m) for (const w of m[1].split(/\s+/)) if (/^ls_/.test(w)) ls.push(w.slice(3));
      m = l.match(/\{fireSound\s+"([^"]+)"/i); if (m && fire === null) fire = m[1]; }
    const was = (txt.match(/;LSWAS\s*\{fireSound\s+"([^"]+)"/i) || [])[1] || null;
    return { from: from && from.toLowerCase(), ls, fire, was, file: p };
}
// a weapon of the base game that no layer has: the game's own file (vfs)
const STUFF_DIRS = ['gun', 'mgun', 'rifle', 'smg', 'pistol', 'bazooka', 'flame', 'smokegun', 'special', 'reactive', 'missile', 'bombing'];
function stuffGet(n) {
  if (stuff.has(n)) return stuff.get(n);
  for (const d of STUFF_DIRS) { const k = 'resource/set/stuff/' + d + '/' + n; const b = src.readVfs ? src.readVfs(k) : src.get(k);
    if (b) { const s = parseStuff(b.toString('latin1'), '(game) ' + k); stuff.set(n, s); return s; } }
  stuff.set(n, null); return null;
}
// old single fireSound -> type, for a RobZ gun that has no ls_ tag (yet) but the sound of a gun that has one
const norm = s => (s || '').toLowerCase().replace(/\\/g, '/').replace(/^\/+|\/+$/g, '');
const oldFire = new Map();
for (const [, s] of stuff) if (s && s.ls.length && s.was) { const k = norm(s.was); if (!oldFire.has(k)) oldFire.set(k, s.ls[0]); }
const chain = n => { const c = []; const seen = new Set(); while (n && stuffGet(n) && !seen.has(n)) { seen.add(n); c.push(n); n = stuff.get(n).from; } return c; };
// the weapon's type: its own ls_ tag first (the most derived file), then up the {from} chain; then its fireSound
function typeOf(weapon) {
  const c = chain(weapon); if (!c.length) return { type: null, why: 'no stuff file' };
  for (const n of c) { const s = stuff.get(n); if (s.ls.length) return { type: s.ls[0], why: n === weapon ? 'tag' : 'tag of ' + n }; }
  for (const n of c) { const s = stuff.get(n); if (s.fire) { const t = oldFire.get(norm(s.fire)); return t ? { type: t, why: 'fireSound ' + s.fire } : { type: null, why: 'no layered sound for ' + s.fire }; } }
  return { type: null, why: 'no fireSound' };
}

// ---- 3. entities: props (as evcount) and weapon places ---------------------------------------------------------------
const ents = [];
// the mod's defs, then the base game's vehicles the mod does not have (is3, pz3m, u-boat ...: they still spawn in missions)
const folderDefs = src.folderItems();
const haveName = new Set(folderDefs.map(it => path.basename(it.key).toLowerCase()));
const gameDefs = A.includes('--no-game-units') ? [] : src.vfsItems().filter(it => /^resource\/entity\/-vehicle\/.*\.def$/i.test(it.key) && !haveName.has(path.basename(it.key).toLowerCase()));
for (const it of folderDefs.concat(gameDefs)) {
  if (!/\.def$/i.test(it.key) || !/(^|\/)entity\//i.test(it.key)) continue;
  let t; try { t = sdlx.read(it.get(), { file: it.file, key: it.key, open: src.open, onError() {} }); } catch (e) { continue; }
  if (!t || !t.root) continue;
  const tags = new Set(), places = {};
  const w = n => { const p = M.parts(n, false); const k = p.keyTok && p.keyTok.k === 'IDENT' ? p.keyTok.text.toLowerCase() : null;
    if (k === 'props') for (const x of p.toks) if (x.k === 'STRING') x.value.toLowerCase().split(/\s+/).filter(Boolean).forEach(s => s[0] === '-' ? tags.delete(s.slice(1)) : tags.add(s));
    if (k === 'place' && p.toks[0] && p.toks[0].k === 'STRING') { const slot = p.toks[0].value.toLowerCase();
      for (const c of p.kids) { const cp = M.parts(c, false);
        if (cp.keyTok && cp.keyTok.k === 'IDENT' && cp.keyTok.text.toLowerCase() === 'weapon' && cp.toks[0] && cp.toks[0].k === 'STRING' && !(slot in places)) places[slot] = cp.toks[0].value.toLowerCase(); } }
    for (const c of p.kids) w(c); };
  for (const c of M.parts(t.root, true).kids) w(c);
  const name = path.basename(it.key).replace(/\.def$/i, '').toLowerCase(); tags.add(name); tags.add('generic');
  ents.push({ name, key: it.key, tags, places, cfg: {}, game: gameDefs.includes(it) });
}
const byName = new Map(ents.map(e => [e.name, e]));
let bad = 0; const noSound = [];
for (const e of ents) for (const slot of Object.keys(e.places).sort()) {
  const r = typeOf(e.places[slot]);
  if (r.type && !TT.types[r.type]) { console.error('ERROR type ' + r.type + ' of ' + e.places[slot] + ' is not in the table'); bad++; continue; }
  if (r.type) { e.cfg[slot] = r.type; (e.why = e.why || {})[slot] = r.why; } else if (stuffGet(e.places[slot]) && /[\\/](gun|mgun)[\\/]/.test(stuff.get(e.places[slot]).file)) noSound.push([e.name, slot, e.places[slot], r.why]);
}

// ---- 4. blocks: one per unit with sounds, keyed by its name; gated by a tag where the block also matches other units -------
const own = ents.filter(e => Object.keys(e.cfg).length);
const matches = (blockTag, e) => e.tags.has(blockTag);
const blocks = new Map();   // owner name -> {owner, hs: Map slot -> type, gated:Set slot, remove:[tags]}
for (const e of own) blocks.set(e.name, { owner: e, hs: new Map(), gated: new Set(), remove: [] });
// a unit whose name is a prop of another unit (sdkfz234 in sdkfz234_ger2): its block runs on both
const others = new Map();   // block owner -> [entities other than the owner it matches]
// (only units with a weapon place: an inventory model of the same name never fires)
const armed = x => Object.keys(x.places).length > 0;
for (const b of blocks.values()) others.set(b.owner.name, ents.filter(x => x !== b.owner && armed(x) && matches(b.owner.name, x)));
// any unit matched by a foreign block needs its own block (even with no sound) to set its own state, after the foreign one
for (const b of [...blocks.values()]) for (const x of others.get(b.owner.name)) if (!blocks.has(x.name)) { blocks.set(x.name, { owner: x, hs: new Map(), gated: new Set(), remove: [] }); others.set(x.name, ents.filter(y => y !== x && armed(y) && matches(x.name, y))); }
// order: a block that matches the owner of another comes first (its handlers are the lower level)
const foreign = x => [...blocks.values()].filter(b => b.owner !== x && matches(b.owner.name, x));
const depth = new Map(); const dep = x => { if (depth.has(x.name)) return depth.get(x.name); depth.set(x.name, 0); const d = Math.max(-1, ...foreign(x).map(b => dep(b.owner))) + 1; depth.set(x.name, d); return d; };
const order = [...blocks.values()].sort((a, b) => dep(a.owner) - dep(b.owner) || (a.owner.name < b.owner.name ? -1 : 1));
for (const b of order) {
  const x = b.owner, prov = new Map();     // slot|type handlers that lower blocks already give this unit
  for (const f of foreign(x)) for (const [s, t] of f.hs) prov.set(s + '|' + t, f);
  for (const [s, t] of Object.entries(x.cfg)) if (!prov.has(s + '|' + t)) b.hs.set(s, t);
  // tags a lower gated handler adds that are not this unit's sound
  for (const f of foreign(x)) for (const [s, t] of f.hs) if (x.cfg[s] !== t) b.remove.push('ls_' + s + '_' + t);
}
// gate: a handler plays on a tag when its block also runs on a unit with another sound in that slot
for (const b of order) for (const [s, t] of b.hs) if (others.get(b.owner.name).some(y => y.cfg[s] !== t)) b.gated.add(s);
// (after gating) a lower gated handler with the same sound as this unit keeps its tag: nothing to remove; ungated ones: see check 6

// ---- 5. write ------------------------------------------------------------------------------------------------------
const L = [];
const today = '2026-12-24';
L.push('; =====================================================================================================================');
L.push('; layered_sounds.inc - mid and far layers (and tails) of the layered gun sounds of vehicles, guns and mounted machine guns');
L.push('; =====================================================================================================================');
L.push('; ' + today + ' godny merge (owner: "smart merge this F:\\SteamLibrary\\steamapps\\workshop\\content\\244450\\3276952902 into the robz');
L.push(';   repo"; then "Sounds uniforms and textures can all be brought over from the workshop linked"). Sounds of that item (godny mod);');
L.push(';   the near layer is the fireSound of the weapon (set/stuff/gun, set/stuff/mgun), this file adds the layers heard farther off.');
L.push('; GENERATED by build/layered/layered_vehicle_gen.js from the RobZ vehicle defs and the RobZ guns: do not edit by hand, run it again');
L.push(';   after a unit or a gun changes. Was in the item: build_layered_sounds.py, made from the 1.30.10 defs.');
L.push('; Event budget (N-793, 250 a unit): no new event on a unit but {on fire "<slot>"} for a slot the unit had no fire event for;');
L.push(';   the generator counts every unit on both readers. The sounds are linked in {on spawn}, which runs again after a save is loaded');
L.push(';   (linked sounds are not in a save). A block that also runs on another unit (its name is a prop there) plays on a tag ls_<slot>_<sound>.');
L.push('; Script numbers: included by entity.set after robz_load.inc (the end of the scripts but for robz_late.inc). A save names a running');
L.push(';   timer by its line: the tail {delay} lines here only last a fraction of a second. Regenerating moves only lines of this file.');
L.push('; ---------------------------------------------------------------------------------------------------------------------');
const tq = (b, s, t) => 'ls_' + s + '_' + t;
let nH = 0;
for (const b of order) {
  const x = b.owner;
  if (!b.hs.size && !b.remove.length) continue;
  const list = Object.keys(x.places).filter(s => x.cfg[s]).map(s => s + ' ' + x.places[s] + ' = ' + x.cfg[s]).join(', ');
  L.push('{"' + x.name + '"' + '\t; ' + (list || 'no layered sound') );
  // spawn: tags (gated), links
  const sp = [];
  if (b.remove.length) sp.push('\t\t{tags remove "' + [...new Set(b.remove)].join(' ') + '"}');
  const add = [...b.hs].filter(([s]) => b.gated.has(s)).map(([s, t]) => tq(b, s, t));
  if (add.length) sp.push('\t\t{tags add "' + add.join(' ') + '"}');
  for (const [s, t] of b.hs) for (const [layer, folder] of TT.types[t].links) sp.push('\t\t{link_sound "ls_' + s + '_' + t + '_' + layer + '" "' + folder + '"}');
  if (sp.length) { L.push('\t{on spawn'); L.push(...sp); L.push('\t}'); }
  for (const [s, t] of b.hs) {
    const ty = TT.types[t], ind = b.gated.has(s) ? '\t\t\t' : '\t\t';
    L.push('\t{on fire "' + s + '"'); nH++;
    if (b.gated.has(s)) L.push('\t\t{if tagged "' + tq(b, s, t) + '"');
    for (const p of ty.plays) L.push(ind + '{play_sound "ls_' + s + '_' + t + '_' + p + '"}');
    if (ty.delay) {
      L.push(ind + '{kill_delay "layered_tail_' + s + '"}');
      L.push(ind + '{delay ' + ty.delay + ' "layered_tail_' + s + '"');
      for (const p of ty.tailPlays) L.push(ind + '\t{play_sound "ls_' + s + '_' + t + '_' + p + '"}');
      L.push(ind + '}');
    }
    if (b.gated.has(s)) L.push('\t\t}');
    L.push('\t}');
  }
  L.push('}');
}
fs.mkdirSync(path.dirname(OUT), { recursive: true });
fs.writeFileSync(OUT, L.join('\n') + '\n', 'latin1');
console.log('written', OUT, 'blocks', order.filter(b => b.hs.size || b.remove.length).length, 'fire handlers', nH, 'units with sound', own.length);

// ---- 6. checks: each unit gets exactly its sounds -----------------------------------------------------------------------
let wrong = 0;
for (const x of ents.filter(armed)) {
  const got = {};   // slot -> [types that would play]
  const tagsOn = new Set();
  const bl = order.filter(b => matches(b.owner.name, x) && (b.hs.size || b.remove.length));
  for (const b of bl) { for (const [s, t] of b.hs) if (b.gated.has(s)) tagsOn.add(tq(b, s, t)); for (const r of b.remove) tagsOn.delete(r); }
  for (const b of bl) for (const [s, t] of b.hs) if (!b.gated.has(s) || tagsOn.has(tq(b, s, t))) (got[s] = got[s] || []).push(t);
  for (const s of new Set(Object.keys(got).concat(Object.keys(x.cfg)))) {
    const g = got[s] || [], want = x.cfg[s];
    if (want ? !(g.length === 1 && g[0] === want) : g.length) { if (wrong++ < 20) console.error('WRONG', x.name, s, 'wants', want, 'gets', g.join(',')); }
  }
}
console.log('sound check: units with a wrong sound', wrong);

// ---- 7. sound folders ------------------------------------------------------------------------------------------------
const SND = arg('--sounds');
if (SND) { const miss = new Set(); for (const b of order) for (const [, t] of b.hs) for (const [, f] of TT.types[t].links) if (!exists(path.join(SND, f, 'folder.set'))) miss.add(f);
  console.log('linked sound folders missing:', miss.size, [...miss].slice(0, 10).join(' ')); if (miss.size) bad++; }

// ---- 8. event budget on both readers --------------------------------------------------------------------------------
function blocksOf(layers, entitySet) {
  const open = (r, from) => {
    if (r.kind !== 'fs' && r.kind !== 'user' && /^resource\/set\/interaction_entity\//.test(r.key)) {
      const rel = r.key.replace(/^resource\//, '');
      for (const l of layers) { const p = path.join(l, rel); if (exists(p)) {
        let buf = fs.readFileSync(p); const s = buf.toString('latin1');
        if (s.includes('\n<<<<<<<')) buf = Buffer.from(s.replace(/^<<<<<<<[^\n]*\n|^=======[^\n]*\n[\s\S]*?^>>>>>>>[^\n]*\n/gm, ''), 'latin1');
        return { buf, file: p, key: r.key }; } }
    }
    return src.open(r, from);
  };
  const k = 'resource/set/interaction_entity/entity.set';
  const first = entitySet ? { buf: fs.readFileSync(entitySet) } : open({ key: k, kind: 'vfs' });
  const t = sdlx.read(first.buf, { file: k, key: k, open, onError() {} });
  const lc = t => t.k === 'STRING' ? '"' + t.value.toLowerCase() + '"' : t.k === 'IDENT' ? t.text.toLowerCase() : String(t.text || '').toLowerCase();
  const key = n => { const kk = M.parts(n, false).keyTok; return kk && kk.k === 'IDENT' ? kk.text.toLowerCase() : null; };
  const out = [];
  const w = (n, root) => { for (const c of M.parts(n, root).kids) { const cp = M.parts(c, false);
    if (cp.keyTok && cp.keyTok.k === 'STRING') { const ev = new Set();
      for (const h of cp.kids) { if (key(h) !== 'on') continue; const tk = M.parts(h, false).toks.filter((x, i, a) => !(i === a.length - 1 && x.k === 'IDENT' && /^(overload|inherit)$/i.test(x.text))); ev.add(tk.map(lc).join(' ')); }
      out.push({ tags: cp.keyTok.value.toLowerCase().split(/\s+/).filter(Boolean), ev, file: c.file });
    } else w(c, false); } };
  w(t.root, true);
  return out;
}
function count(blocks, label) {
  const res = [];
  for (const e of ents) { const ev = new Set(); let mine = 0;
    for (const b of blocks) if (b.tags.every(x => e.tags.has(x))) for (const k of b.ev) if (!ev.has(k)) { ev.add(k); if (/layered_sounds/.test(b.file)) mine++; }
    res.push({ name: e.name, n: ev.size, mine }); }
  res.sort((a, b) => b.n - a.n);
  const over = res.filter(r => r.n > LIMIT);
  console.log(label + ': highest ' + res[0].n + ' (' + res[0].name + '), over ' + LIMIT + ': ' + over.length + ', units with a new event from this file: ' + res.filter(r => r.mine).length);
  for (const r of res.filter(r => r.n >= MIN)) console.log('   ', r.n, r.name, r.mine ? '(+' + r.mine + ' here)' : '');
  return { over, res };
}
const ES = arg('--entityset');
const rootLayers = args('--set').concat(path.join(MOD, 'resource'));
const as64Layers = args('--set64').concat(path.join(MOD, 'as64', 'resource')).concat(rootLayers);
const c1 = count(blocksOf(rootLayers, ES), 'root reader (original game, AS64 Classic)');
const c2 = count(blocksOf(as64Layers, ES), 'as64 reader (AS64 Enhanced)');
const REP = arg('--report');
if (REP) {
  const R = ['unit\tslot\tweapon\tsound\tfrom', ...own.flatMap(e => Object.keys(e.cfg).map(s => [e.name, s, e.places[s], e.cfg[s], e.why[s] + (e.game ? ' (base game unit)' : '')].join('\t'))), '', 'no layered sound (gun and mgun stuff only)\tslot\tweapon\twhy', ...noSound.map(r => r.join('\t'))];
  const m1 = new Map(c1.res.map(r => [r.name, r])), m2 = new Map(c2.res.map(r => [r.name, r]));
  R.push('', 'events\tunit\troot\tas64\tnew here');
  for (const e of own) R.push(['', e.name, m1.get(e.name).n, m2.get(e.name).n, m1.get(e.name).mine].join('\t'));
  fs.writeFileSync(REP, R.join('\n') + '\n', 'latin1');
}
if (c1.over.length || c2.over.length || bad || wrong) process.exit(1);

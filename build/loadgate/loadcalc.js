// loadcalc.js - RobZ Realism load figures per vehicle (job "loadgate", wave 23, 2026-12-04). READ ONLY on the mod.
// =================================================================================================================
// The data core of build/loadgate/loadgate_gen.js (copied from the survey script E:\arsenal-tmp\wave23\loadgate\
// loadcalc.js; same figures). Run on its own it writes the survey tables into --out (default E:\arsenal-tmp\
// loadgate-calc, never the mod); required as a module it writes nothing and exports the tables (end of file).
// Needs the ARSENAL tools (blastscale/lib.js, lib/sdlx.js, blastscale seed rows): --tools <dir> or env
// LOADGATE_TOOLS, default C:\dev\as64\src\tools.
// =================================================================================================================
//
// What it does
//   1. Charge table: every stuff item a vehicle or gun can carry (shell, reactive, bazooka, explosive, grenade, mine,
//      ammo, missile, bombing, flame) with the charge the engine counts per round = sum of the energy of EVERY
//      blastwave layer of the item (eIA_GameEntity.cpp GetExplosiveAmount, l.1053), patterns and macros resolved.
//   2. Per vehicle / gun def: inventory items and counts, explosive_amount at full load, class, gate, pass / fail,
//      the blast it makes today, and the proposed per-vehicle figures of design (c).
//
// Run      node loadcalc.js [--mod <mod folder>] [--game <AS2 folder>] [--out <dir>]
// Output   charges.json, vehicles.json, tables.txt (text tables for survey.md) in --out (default: this folder)
// Inputs   live mod loose tree (rerun after edits), base game paks (read only), blastscale seed (filler kg rows)
// Needs    C:\dev\as64\src\tools (blastscale/lib.js openSource + itemOf, lib/sdlx.js)
'use strict';
const fs = require('fs'), path = require('path');
// ------------------------------------------------------------------ arguments
const argv = process.argv.slice(2);
const opt = (k, d) => { const i = argv.indexOf(k); return i >= 0 ? argv[i + 1] : d; };
const TOOLS = opt('--tools', process.env.LOADGATE_TOOLS || 'C:/dev/as64/src/tools').replace(/\\/g, '/');
const B = require(TOOLS + '/blastscale/lib.js');
const sdlx = require(TOOLS + '/lib/sdlx.js');
const MOD = opt('--mod', path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0').replace(/\\/g, '/'));
const GAME = opt('--game', 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2');
const OUT = opt('--out', 'E:/arsenal-tmp/loadgate-calc');
const SEED = opt('--seed', TOOLS + '/blastscale/rules/robz.seed.inc');

const STUFF = 'resource/set/stuff/';
const VEH = 'resource/entity/-vehicle/';
const lc = s => String(s).toLowerCase();
const r2 = x => x == null ? null : Math.round(x * 100) / 100;

// ------------------------------------------------------------------ the source (mod over base game)
const src = B.openSource({ mod: MOD, game: GAME });
const allKeys = src.keys();

// stuff name -> key. Engine naming: file "a.b.c.ext" is the stuff "ext a b c"; a file with no dot is its own name.
const stuffByName = new Map();
for (const k of allKeys) {
  if (!k.startsWith(STUFF)) continue;
  const b = k.slice(k.lastIndexOf('/') + 1);
  if (!b || b.startsWith('.')) continue;
  const parts = b.split('.');
  const name = parts.length > 1 ? [parts[parts.length - 1]].concat(parts.slice(0, -1)).join(' ') : b;
  const add = n => { n = lc(n); if (!stuffByName.has(n)) stuffByName.set(n, []); if (!stuffByName.get(n).includes(k)) stuffByName.get(n).push(k); };
  add(name);
  // stems: the words of the file name in file order, with and without the last word (defs write "bullet40 eng ap",
  // "ammo bullet75 us fg" for bullet75.us.fg, "f1" for f1.grenade) [I] engine name rule not read; match rate reported
  add(parts.join(' '));
  if (parts.length > 1) add(parts.slice(0, -1).join(' '));
}
const TYPE_WORDS = /^(ammo|grenade|mine|pattern|weapon|shell)\s+/;
// 2026-12-04 review fixes B18 (owner: "Launch a couple of negatively biased fable agents to see if there are any errors in
//   our systems from a high level."): a request that starts with a type word ("ammo nebel") resolves only to files of that
//   type (.ammo); the stem of another type no longer answers it. Was: "ammo nebel" -> reactive/nebel.weapon (count 0)
//   through the stem "nebel", so the Stuka zu Fuss carried no rockets in the gate. Resolution facts per request name are
//   kept in resolveInfo (stage exact / strip / prefix / words, candidate count) for the --plan and --check report.
const TYPE_EXT = { ammo: '.ammo', shell: '.ammo', grenade: '.grenade', mine: '.mine', weapon: '.weapon', pattern: '.pattern' };
const prefixHits = new Map();
const resolveInfo = new Map();   // request name -> { stage, cands, hit }
// local (mod) key wins; then the shortest path
function stuffKey(name) {
  const n0 = lc(name).trim().replace(/\s+/g, ' ');
  const tw = (TYPE_WORDS.exec(n0) || [])[1], ext = tw ? TYPE_EXT[tw] : null, bare = n0.replace(TYPE_WORDS, '');
  // with a type word: keep only keys of that file type (a key with no dot is its own name and always kept)
  const typed = l => !l ? l : !ext ? l : (l.filter(k => k.toLowerCase().endsWith(ext) || !k.slice(k.lastIndexOf('/') + 1).includes('.')).length ? l.filter(k => k.toLowerCase().endsWith(ext) || !k.slice(k.lastIndexOf('/') + 1).includes('.')) : null);
  let stage = 'exact', cands = 1;
  let list = stuffByName.get(n0);
  if (!list) { stage = 'strip'; list = typed(stuffByName.get(bare)); }
  if (!list) { // prefix: "ammo bullet75 us fg" -> bullet75.us.fg.art.ammo [I]; the shortest name that starts with the request
    stage = 'prefix';
    const p = bare + ' ';
    const all = [...stuffByName.keys()].filter(n => (n.startsWith(p) || n.startsWith('ammo ' + p)) && typed(stuffByName.get(n))).sort((a, b) => a.length - b.length);
    const hit = all[0];
    if (hit) { list = typed(stuffByName.get(hit)); prefixHits.set(n0, hit); cands = new Set(all.filter(n => n.length === hit.length).flatMap(n => typed(stuffByName.get(n)))).size; }
  }
  if (!list) { // word set: every requested word in the name ("bullet57 eng apcbc" -> bullet57.us-eng.eng.apcbc.ammo) [I]
    stage = 'words';
    const w = bare.split(' ');
    const all = [...stuffByName.keys()].filter(n => { const s = new Set(n.split(' ')); return w.every(x => s.has(x)) && typed(stuffByName.get(n)); }).sort((a, b) => a.length - b.length);
    const hit = all[0];
    if (hit) { list = typed(stuffByName.get(hit)); prefixHits.set(n0, 'words: ' + hit); cands = new Set(all.flatMap(n => typed(stuffByName.get(n)))).size; }
  }
  if (!list) { resolveInfo.set(n0, { stage: 'unresolved', cands: 0, hit: null }); return null; }
  const loc = list.filter(k => src.local.has(k));
  const hit = (loc.length ? loc : list).slice().sort((a, b) => a.length - b.length)[0];
  resolveInfo.set(n0, { stage, cands, hit });
  return hit;
}
// ambiguous: the prefix or word stage chose among more than one file (the shortest name won)
const isAmbiguous = n => { const r = resolveInfo.get(lc(n).trim().replace(/\s+/g, ' ')); return !!r && r.cands > 1 && (r.stage === 'prefix' || r.stage === 'words'); };

// ------------------------------------------------------------------ real explosive mass (kg) per item
// Seed rows of tools/blastscale (filler kg with source tags V/G/GM/H/R/A/I); AP bursters from the table below.
const seed = new Map();
try {
  for (const line of fs.readFileSync(SEED, 'latin1').split(/\r?\n/)) {
    const m = line.match(/^\((file|keep|gap)\s+"([^"]+)"(.*)$/); if (!m) continue;
    const kg = (m[3].match(/\bkg\(([-0-9.]+)\)/) || [])[1], tag = (m[3].match(/\btag\(([A-Z]+)\)/) || [])[1];
    const kind = (m[3].match(/\bkind\(([a-z_]+)\)/) || [])[1];
    seed.set(lc(m[2]), { row: m[1], kg: kg != null ? +kg : null, tag: tag || null, kind: kind || null });
  }
} catch (e) { console.error('seed not read: ' + e.message); }
const seedTag = t => !t ? 'E' : /^(G|GM)$/.test(t) ? 'G' : /^(H|R)$/.test(t) ? 'H' : t === 'V' ? 'H' : 'E';

// AP bursters, kg, [H] historical (well known figures) else [E] = projectile mass x nation share.
// Projectile mass estimate [E]: 0.016 x (calibre cm)^3 kg (7.5 cm 6.8 kg, 8.8 cm 10.9 kg, 3.7 cm 0.81 kg).
const BURSTER_KNOWN = [
  // [regex on file name, kg, source]
  [/bullet75\.(ger|gerl|gerp)\.(apcbc|apc)/, 0.018, 'H PzGr 39 7.5 cm, about 17-18 g'],
  [/bullet75\.gerlg\.(apcbc|apc)|bullet75\.ger70/, 0.028, 'E PzGr 39/42 7.5 cm L70'],
  [/bullet88\.ger\.(apcbc|apc|aphe)/, 0.059, 'H PzGr 39 8.8 cm L56, 59 g'],
  [/bullet88\.ger(43|l)\.(apcbc|apc)/, 0.050, 'E PzGr 39/43 8.8 cm L71'],
  [/bullet76\.rus.*(aphe|br350a)/, 0.155, 'H BR-350A, 155 g TNT'],
  [/bullet76\.rus.*br350b/, 0.119, 'H BR-350B, 119 g TNT'],
  [/bullet75\.us.*\.apc|bullet75\.eng.*\.apc/, 0.067, 'H M61 APC, 0.148 lb Explosive D'],
  [/bullet76\.us.*\.apc/, 0.065, 'H M62 APC, 0.144 lb Explosive D'],
];
const NATION_SHARE = [ // burster share of projectile mass for an APHE / APC with filler [E]
  [/\.(rus|sov)/, 0.022, 'E Soviet APHE about 2-2.5 % of projectile'],
  [/\.(us|usa|eng)/, 0.010, 'E US APC about 1 %'],
  [/\.(jap|japl|japs)/, 0.010, 'E Japanese APHE about 1 %'],
  [/\.(ita|it)|_ita/, 0.010, 'E Italian EP about 1 %'],
  [/\.(ger|gers|gerl|gerp|gerlg)|_hun|_fin/, 0.004, 'E German PzGr about 0.3-0.6 %'],
];
function calOf(key) { const m = key.match(/bullet(\d+)/); return m ? +m[1] : null; }

// ------------------------------------------------------------------ round type
const KIND_TYPE = { shell: 'he', autocannon: 'he', mortar: 'mortar', rocket: 'rocket', heat: 'heat', heat_grenade: 'heat',
  grenade: 'grenade', at_grenade: 'grenade', mine: 'mine_charge', charge: 'mine_charge' };
function typeOf(key, tags) {
  const b = lc(key.slice(key.lastIndexOf('/') + 1));
  const t = new Set(tags);
  if (/\/(ammo|mgun|rifle|pistol|smg)\//.test(key)) return 'small_arms';
  const s = seed.get(lc(key.slice(STUFF.length)));
  if (s && s.row === 'file' && KIND_TYPE[s.kind] && !/canister|shrapnel/.test(b)) return KIND_TYPE[s.kind];
  if ([...t].some(x => /^cumulative/.test(x)) && !t.has('fg')) return 'heat';
  if (t.has('fg') && !/\.(ap|apc|apbc|apcbc|aphe\d?|aphebc)(\.|$)/.test(b)) return key.includes('/reactive/') ? 'mortar' : 'he';
  if (key.includes('/grenade/')) return t.has('smoke') || /smoke/.test(key) ? 'smoke' : 'grenade';
  if (key.includes('/explosive/') || /\.mine$/.test(b)) return 'mine_charge';
  if (/canister/.test(b)) return 'canister';
  if (/shrapnel/.test(b)) return 'shrapnel';
  if (/\.(sm|smoke)(\.|$)|smoke/.test(b) || t.has('smoke')) return 'smoke';
  if (/\.wp(\.|$)/.test(b) || t.has('wp')) return 'wp';
  if (/heat|\.cu(\.|$)/.test(b) || t.has('heat_shell') || t.has('cumulative')) return 'heat';
  if (/apcr|hvap|apds|\.apc\.ammo$|apcnr/.test(b) && !/apcbc/.test(b) && (/apcr|hvap|apds|apcnr/.test(b) || [...t].some(x => /_apcr$|_apds$/.test(x)))) return 'apcr';
  if ([...t].some(x => /_apcr$|_apds$/.test(x))) return 'apcr';
  if (/\.(ap|apc|apbc|apcbc|aphe|aphe2|aphe3|aphebc|br350a|br350b|br350sp)(\.|$)/.test(b) || t.has('ap') || t.has('aphe') || t.has('apcbc')) {
    if ([...t].some(x => /no_filler/.test(x))) return 'ap_solid';
    if (/\.ap(\.|$)|\.apbc(\.|$)/.test(b) && !/(rus|ger|jap)/.test(b)) return 'ap_solid';
    return 'aphe';
  }
  if (key.includes('/reactive/') || key.includes('/bazooka/') || key.includes('/missile/')) {
    if (/smoke|\.sm/.test(b)) return 'smoke';
    if (key.includes('/bazooka/') || t.has('cumulative')) return 'heat';
    return /mortar|grenade|wurf|sgrw|granat/.test(b) ? 'mortar' : 'rocket';
  }
  if (/\.(fg|he|hefg|art)(\.|$)|\.fg$/.test(b) || t.has('fg')) return 'he';
  if (key.includes('/ammo/') || key.includes('/mgun/') || key.includes('/rifle/') || key.includes('/pistol/') || key.includes('/smg/')) return 'small_arms';
  return 'other';
}

// real explosive kg, source tag
function realKg(key, type, tags) {
  const rel = key.slice(STUFF.length);
  const s = seed.get(lc(rel));
  if (s && s.kg != null) return { kg: s.kg, src: seedTag(s.tag), note: 'blastscale seed ' + (s.tag || '') };
  if (type === 'ap_solid' || type === 'apcr' || type === 'canister' || type === 'small_arms') return { kg: 0, src: 'H', note: 'no filler' };
  const b = lc(rel.slice(rel.lastIndexOf('/') + 1)), cal = calOf(b);
  if (type === 'aphe') {
    for (const [re, kg, n] of BURSTER_KNOWN) if (re.test(b)) return { kg, src: n[0], note: n.slice(2) };
    if (cal) for (const [re, sh, n] of NATION_SHARE) if (re.test(b)) { const p = 0.016 * Math.pow(cal / 10, 3); return { kg: r3(p * sh), src: 'E', note: n.slice(2) + ', projectile ' + r2(p) + ' kg' }; }
    return { kg: null, src: 'E', note: 'burster unknown' };
  }
  if (type === 'shrapnel' && cal) return { kg: r3(0.0012 * cal), src: 'E', note: 'black powder expelling charge, about 0.09 kg at 75 mm' };
  if ((type === 'smoke' || type === 'wp') && cal) return { kg: r3(0.0008 * cal), src: 'E', note: 'burster of a smoke / WP shell' };
  return { kg: null, src: 'E', note: 'not known' };
}
function r3(x) { return Math.round(x * 1000) / 1000; }
// propellant kg [E]: a fixed round carries about 0.016 x (cal cm)^3 x 0.35 of propellant (KwK 40 L48 about 2.4 kg)
function propKg(key, type) {
  const cal = calOf(key);
  if (!cal || !key.includes('/shell/')) return null;
  return r2(0.016 * Math.pow(cal / 10, 3) * 0.35);
}

// ------------------------------------------------------------------ one stuff item -> charge
const charges = new Map();
function charge(key) {
  if (charges.has(key)) return charges.get(key);
  const it = B.itemOf(src, key);
  const c = { key: key.slice(STUFF.length), layers: [], count: 0, type: null, tags: [], kg: null, kgSrc: null, kgNote: null, prop: null, carried: 0, parent: null, errs: 0 };
  if (it) {
    c.layers = it.layers.map(l => [r2(l.E), r2(l.r0), r2(l.r1)]);
    c.count = r2(it.layers.reduce((s, l) => s + (l.E || 0), 0));
    c.dead = r2(it.layers.filter(l => !(l.r1 > 0)).reduce((s, l) => s + (l.E || 0), 0)); // layers with area 0 0 [I]
    c.tags = it.tags; c.parent = it.parent ? it.parent.slice(STUFF.length) : null; c.errs = it.errs.length;
    c.mass = it.mass;   // 2026-12-04 job cookoff build 1: stuff {mass} (kg per item, engine eItemDesc::GetMass), for min_mass rows
  }
  c.type = typeOf(key, c.tags);
  const rk = realKg(key, c.type, c.tags); c.kg = rk.kg; c.kgSrc = rk.src; c.kgNote = rk.note;
  c.prop = propKg(key, c.type);
  charges.set(key, c);
  return c;
}

// ------------------------------------------------------------------ defs
function walk(node, fn, depth) { if (!node || !node.items) return; for (const i of node.items) if (i.k === 'BLOCK') { fn(i, depth || 0); walk(i, fn, (depth || 0) + 1); } }
const tokVal = t => !t ? null : t.k === 'STRING' ? t.value : (t.k === 'INTEGER' || t.k === 'FLOAT') ? t.value : t.text;
const bname = b => b.items && b.items.length ? lc(tokVal(b.items[0])) : '';

function readDef(key) {
  const buf = src.get(key); if (!buf) return null;
  let root = null; const errs = [];
  try { root = sdlx.read(buf, { file: key, key, open: src.open, preInclude: [], onError: (f, l, c) => errs.push(c) }).root; } catch (e) { errs.push('READ'); }
  if (!root) return null;
  const top = root.items.find(i => i.k === 'BLOCK');
  const d = { items: [], props: new Set(), tags: new Set(), fillings: [], errs: errs.length, ext: [], mass: null };
  const text = buf.toString('latin1').replace(/;[^\n]*/g, '');
  let m; const re = /\(include\s+"\/properties\/([^"]+)"/g; while ((m = re.exec(text))) d.ext.push(lc(m[1]));
  if (!top) return d;
  for (const b of top.items.filter(i => i.k === 'BLOCK')) {
    const n = bname(b);
    if (n === 'props') for (const t of b.items.slice(1)) if (t.k === 'STRING') String(t.value).split(/\s+/).forEach(w => w && d.props.add(lc(w)));
    if (n === 'tag' || n === 'tags') for (const t of b.items.slice(1)) if (t.k === 'STRING') String(t.value).split(/\s+/).forEach(w => w && d.tags.add(lc(w)));
    // 2026-12-04 job cookoff build 1: the def {mass} (engine m_mass [I], min_mass = m_mass + inventory mass); last one wins
    if (n === 'mass') { const v = +tokVal(b.items[1]); if (isFinite(v) && v > 0) d.mass = v; }
  }
  walk(top, (b) => {
    const n = bname(b);
    if (n === 'extender' && lc(tokVal(b.items[1])) === 'inventory') {
      walk(b, (x) => {
        if (bname(x) !== 'item') return;
        const nm = tokVal(x.items[1]); if (typeof nm !== 'string') return;
        const ct = x.items.slice(2).find(t => t.k === 'INTEGER' || t.k === 'FLOAT');
        // 2026-12-04 job cookoff build 1: the true item count and its filling ({item "can" filling "fuel" 60} is ONE can
        //   holding 60 fuel), for the mass rows only; count keeps its old reading so the explosive figures do not move.
        const rest = x.items.slice(2), fi = rest.findIndex(t => t.k === 'IDENT' && lc(t.text) === 'filling');
        const pre = fi >= 0 ? rest.slice(0, fi) : rest, cnt = pre.find(t => t.k === 'INTEGER' || t.k === 'FLOAT');
        const fnm = fi >= 0 ? tokVal(rest[fi + 1]) : null, fct = fi >= 0 ? rest.slice(fi + 2).find(t => t.k === 'INTEGER' || t.k === 'FLOAT') : null;
        d.items.push({ name: lc(nm), count: ct ? +ct.value : 1, trueCount: cnt ? +cnt.value : 1,
          fill: typeof fnm === 'string' ? lc(fnm) : null, fillCount: fct ? +fct.value : 0 });
      });
    }
    if (n === 'weapon') {
      const i = b.items.findIndex(t => t.k === 'IDENT' && lc(t.text) === 'filling');
      if (i > 0 && b.items[i + 1]) d.fillings.push(lc(tokVal(b.items[i + 1])));
    }
  });
  return d;
}

// fielded units: names in the multiplayer unit lists
const fielded = new Set();
for (const k of allKeys) {
  if (!k.startsWith('resource/set/multiplayer/units/')) continue;
  const b = src.get(k); if (!b) continue;
  const t = b.toString('latin1').replace(/;[^\n]*/g, '');
  // 2026-12-04 review fixes B17: also the short lines v1(...) / v2(...) of the unit lists. Was: not read.
  let m; const re = /\b(?:name|vehicle\d*|unit\d*|gun\d*|cannon\d*|entity\d*|v\d+)\(([A-Za-z0-9_\-]+)\)/g;
  while ((m = re.exec(t))) fielded.add(lc(m[1]));
}

// class of a def (the interaction blocks "light tank" / "medium tank" / "heavy tank" / "armored_car" / cannon / car)
function classOf(d, key) {
  const p = d.props, ext = d.ext.join(' ');
  const isTank = /(^|\s)tank(_unarmed)?\.ext/.test(ext) || p.has('tank');
  if (p.has('maus') || p.has('super_heavy')) return 'super_heavy';
  if (/train/.test(key) || p.has('train')) return 'train';
  if (isTank && p.has('heavy')) return 'heavy_tank';
  if (isTank && p.has('medium')) return 'medium_tank';
  if (isTank && p.has('light')) return 'light_tank';
  if (/armoredcar\.ext/.test(ext) || p.has('armored_car')) return 'armored_car';
  if (/cannon/.test(ext) || key.includes('/cannon/') || key.includes('/mortars/') || key.includes('/mg_tripods/')) return 'gun';
  if (/marine|boat/.test(key) || /boat/.test(ext)) return 'boat';
  if (isTank) return 'tank_noclass';
  if (/car1?\.ext/.test(ext) || key.includes('/car/')) return 'car';
  if (key.includes('/btr/')) return 'armored_car?';
  return 'other';
}
// today's gate (vehicle.inc robz_nx_check, order kept)
function gateOf(cls, tags) {
  if (tags.has('robz_nx_free')) return { gate: 'always (robz_nx_free)', T: -1 };
  if (tags.has('robz_ammo_box')) return { gate: 'always (robz_ammo_box)', T: -1 };
  if (tags.has('robz_he_stock')) return { gate: 'always (robz_he_stock)', T: -1 };
  if (cls === 'train') return { gate: 'always (train)', T: -1 };
  if (cls === 'boat') return { gate: 'always (boat, nx_free on spawn) [I]', T: -1 };
  if (cls === 'light_tank') return { gate: 'light_tank > 37.5', T: 37.5 };
  if (cls === 'medium_tank') return { gate: 'medium_tank > 45', T: 45 };
  if (cls === 'heavy_tank') return { gate: 'heavy_tank > 54', T: 54 };
  if (tags.has('robz_he_load')) return { gate: 'robz_he_load > 37.5', T: 37.5 };
  return { gate: 'never (burns out)', T: null };
}
// today's blast at death (tank.inc class _explosion, vehicle.inc _explosion and explosion_blastwave) [V read]
const REF = { light_tank: 250, medium_tank: 300, heavy_tank: 360 };
function blastOf(cls, tags, L) {
  const ref = REF[cls] || 250, f = L / ref;
  const load = f > 1 ? 'overload' : f > 0.5 ? 'normal' : 'low';
  const base = 'c4 3 r3-8';
  if (tags.has('robz_he_stock')) return 'c4 20 r10-25 + ' + base;
  if (tags.has('robz_ammo_box')) return 'c4 22.1 r0.5 + c4 6.6 r3-12';
  if (cls === 'light_tank') return 'c4 5 r2.5-10' + (load === 'overload' ? ' + c4 2 r10-20' : load === 'normal' ? ' + c4 2 r6-12' : '') + ' + ' + base;
  if (cls === 'medium_tank') return 'c4 10 r2.5-10' + (load === 'overload' ? ' + c4 2 r15-25' : load === 'normal' ? ' + c4 2 r10-15' : '') + ' + ' + base;
  if (cls === 'heavy_tank') return 'c4 15 r2.5-10' + (load === 'overload' ? ' + c4 2 r20-30' : load === 'normal' ? ' + c4 2 r10-20' : '') + ' + ' + base;
  if (cls === 'armored_car') return 'c4 3 r2.5-10 + ' + base;
  return base;
}

// ------------------------------------------------------------------ the HE count curve (design b): count = a x kg^b over HE rounds
function fitHe() {
  const pts = [];
  for (const c of charges.values()) if (c.type === 'he' && c.kg > 0 && c.count > 0 && c.key.startsWith('shell/')) pts.push([Math.log(c.kg), Math.log(c.count)]);
  const n = pts.length; if (n < 3) return { a: 5.3 / Math.pow(0.68, 0.3), b: 0.3, n };
  const mx = pts.reduce((s, p) => s + p[0], 0) / n, my = pts.reduce((s, p) => s + p[1], 0) / n;
  const b = pts.reduce((s, p) => s + (p[0] - mx) * (p[1] - my), 0) / pts.reduce((s, p) => s + (p[0] - mx) ** 2, 0);
  return { a: Math.exp(my - b * mx), b, n };
}

// ------------------------------------------------------------------ design (c) figures
// cube-root blast curve of the mod (BALANCE 0zf large blocks): from the 28 cm anchor 50 kg = 40 @3-8, 18 @8-15, 1.2 @25-35;
// f = (kg / 50)^(1/3): inner energies and radii x f. Step ladder of the live load (kg TNT equivalent):
const STEPS = [2, 5, 10, 20, 40, 80, 160];    // kg; a step is taken when the live load is over it
function blastStep(kg) {
  const f = Math.cbrt(kg / 50), q = x => Math.round(x * 10) / 10, h = x => Math.round(x * 2) / 2;
  return `c4 ${q(40 * f)} r${h(3 * f)}-${h(8 * f)} + c4 ${q(18 * f)} r${h(8 * f)}-${h(15 * f)}`;
}
const FLOOR_KG = 2.0;   // proposed absolute floor [E]: about 2 kg of HE going off inside wrecks a vehicle
const SHARE = 0.15;     // proposed share of the vehicle's own base load (keeps the 0.15 band edge of the fire bands)

// ------------------------------------------------------------------ run
const defKeys = [];
for (const k of allKeys) {
  if (!k.startsWith(VEH) || !k.endsWith('.def')) continue;
  const base = lc(k.slice(k.lastIndexOf('/') + 1, -4));
  if (/\/x\//.test(k) || /_xx?$/.test(base)) continue;       // wreck defs
  const local = src.local.has(k);
  if (!local && !fielded.has(base)) continue;                  // base game defs only when fielded
  defKeys.push(k);
}
defKeys.sort();

// every carried stuff and every file in the ammunition folders
const AMMO_DIRS = ['shell/', 'reactive/', 'bazooka/', 'explosive/', 'grenade/', 'missile/', 'bombing/'];
for (const k of allKeys) if (k.startsWith(STUFF) && AMMO_DIRS.some(d => k.startsWith(STUFF + d)) && !/\.(pattern|weapon|presets)$/.test(k) && !k.endsWith('/.presets')) {
  const b = k.slice(k.lastIndexOf('/') + 1); if (b.startsWith('.') || /\.(weapon|pattern)$/.test(b)) continue;
  charge(k);
}

const vehicles = [];
const unresolved = new Map();
for (const k of defKeys) {
  const d = readDef(k); if (!d) continue;
  const base = lc(k.slice(k.lastIndexOf('/') + 1, -4));
  const cls = classOf(d, k);
  const g = gateOf(cls, d.tags);
  const byType = {}, rows = [];
  let L = 0, kgTot = 0, kgUnknown = 0, rounds = 0;
  // 2026-12-04 job cookoff build 1: every inventory line with its mass, small arms and kit included (min_mass rows)
  const all = []; let unresolvedN = 0;
  const unresolvedItems = [], ambiguousItems = [];   // 2026-12-04 review fixes B18: names per def for --plan / --check
  for (const it of d.items) {
    const sk = stuffKey(it.name);
    if (!sk) { unresolved.set(it.name, (unresolved.get(it.name) || 0) + 1); unresolvedN += it.count; unresolvedItems.push(it.name); continue; }
    if (isAmbiguous(it.name)) ambiguousItems.push(it.name + ' -> ' + sk.slice(STUFF.length));
    const c = charge(sk); c.carried++;
    let fm = 0;
    if (it.fill) { const fk = stuffKey(it.fill), fc = fk && charge(fk); if (fc && fc.mass > 0) fm = fc.mass * it.fillCount; }
    all.push({ item: it.name, key: sk, n: it.trueCount, type: c.type, mass: c.mass, fillMass: fm, prop: c.prop, per: c.count, kg: c.kg,
      fill: it.fill, fillCount: it.fillCount });
    if (!(c.count > 0) && c.type === 'small_arms') continue;
    const e = c.count * it.count; L += e;
    if (c.count > 0 || c.type !== 'other') {
      byType[c.type] = (byType[c.type] || 0) + it.count;
      rows.push({ item: it.name, key: sk, n: it.count, type: c.type, per: c.count, sum: r2(e), kg: c.kg });
      if (c.kg != null) kgTot += c.kg * it.count; else if (c.count > 0) kgUnknown += it.count;
      if (/^(he|aphe|ap_solid|apcr|heat|smoke|wp|canister|shrapnel|mortar|rocket)$/.test(c.type)) rounds += it.count;
    }
  }
  L = r2(L);
  const pass = g.T === -1 ? 'pass (tag)' : g.T == null ? 'fail (no gate)' : L > g.T ? 'pass' : 'fail';
  // rounds to fire before it stops exploding: proportional firing (every type in its share)
  let fireProp = null;
  if (g.T > 0 && L > g.T && rounds > 0) fireProp = Math.ceil(rounds * (L - g.T) / L);
  const mainHe = rows.filter(r => r.type === 'he').sort((a, b) => b.n - a.n)[0];
  const fireHe = (g.T > 0 && L > g.T && mainHe) ? Math.min(mainHe.n, Math.ceil((L - g.T) / mainHe.per)) + (Math.ceil((L - g.T) / mainHe.per) > mainHe.n ? '+' : '') : null;
  // design (c): base explosive figure (kg), threshold, full-load blast step
  const thrKg = Math.max(FLOOR_KG, SHARE * kgTot);
  const ratio = kgTot > 0 ? L / kgTot : null;          // counts per kg of this unit's own mix
  const thrCount = ratio ? r2(thrKg * ratio) : null;
  const step = STEPS.filter(s => kgTot > s).length;     // full-load step index 0..7
  vehicles.push({
    def: k.slice(VEH.length), name: base, local: src.local.has(k), fielded: fielded.has(base), cls,
    tags: [...d.tags].filter(t => /^robz_|^train$/.test(t)), props: [...d.props], byType, items: rows, explosive_amount: L,
    gate: g.gate, threshold: g.T, result: pass, margin: g.T > 0 ? r2(L - g.T) : null, fire_prop: fireProp, fire_main_he: fireHe,
    blast_today: g.T == null ? 'none (burn-out / quiet wreck)' : blastOf(cls, d.tags, L),
    real_kg: r2(kgTot), kg_unknown_rounds: kgUnknown, count_per_kg: ratio ? r2(ratio) : null,
    c_threshold_kg: r2(thrKg), c_threshold_count: thrCount, c_explodes: kgTot > thrKg, c_full_step: step,
    c_full_blast: kgTot > FLOOR_KG ? blastStep(kgTot * 0.65) : 'none', fillings: d.fillings, errs: d.errs,
    mass: d.mass, all, unresolved_n: unresolvedN,   // 2026-12-04 job cookoff build 1
    unresolved_items: unresolvedItems, ambiguous_items: ambiguousItems,   // 2026-12-04 review fixes B18
  });
}

const fit = fitHe();
const he = kg => fit.a * Math.pow(kg, fit.b);
for (const c of charges.values()) {
  if (c.kg == null) { c.proposed = null; continue; }
  let p;
  if (c.type === 'ap_solid' || c.type === 'apcr' || c.type === 'canister') p = 0;
  else if (c.type === 'aphe' && !(c.kg >= 0.01)) p = 0;   // bursters under 10 g (autocannon, 37 mm German AP) count 0 like belts
  else if (c.type === 'aphe' || c.type === 'heat' || c.type === 'shrapnel') p = c.kg > 0 ? he(c.kg) : 0;
  // smoke and WP keep today's count (about 0): the burster is a few tens of grams; the fire side is the fire bands' job
  else p = c.count;  // HE, mortar, rocket, grenade, charges: unchanged (the scale)
  c.proposed = r2(p);
  c.dead_layer_to_add = (c.type === 'ap_solid' || c.type === 'apcr' || c.type === 'aphe' || c.type === 'canister') ? r2(p - (c.count - (c.dead || 0))) : null;
}

// design (b) option B1: explosive_amount with the proposed per-round counts; same gate; rounds to fire then
for (const v of vehicles) {
  let L1 = 0, rounds = 0;
  for (const r of v.items) {
    const c = charges.get(r.key), p = c && c.proposed != null ? c.proposed : r.per;
    L1 += p * r.n; if (r.type !== 'small_arms' && r.type !== 'other' && r.type !== 'grenade' && r.type !== 'mine_charge') rounds += r.n;
  }
  v.b1_amount = r2(L1);
  v.b1_result = v.threshold === -1 ? 'pass (tag)' : v.threshold == null ? 'fail (no gate)' : L1 > v.threshold ? 'pass' : 'fail';
  v.b1_fire_prop = v.threshold > 0 && L1 > v.threshold && rounds ? Math.ceil(rounds * (L1 - v.threshold) / L1) : null;
}
// ------------------------------------------------------------------ module use (loadgate_gen.js): no files written
if (require.main !== module) {
  module.exports = { MOD, VEH, STUFF, fit, charges, vehicles, unresolved, stuffKey, charge, calOf, close: () => src.close() };
  return;
}
fs.mkdirSync(OUT, { recursive: true });
const chargesOut = [...charges.values()].sort((a, b) => a.key < b.key ? -1 : 1);
fs.writeFileSync(path.join(OUT, 'charges.json'), JSON.stringify({ generated: new Date().toISOString(), mod: MOD, he_fit: fit, rows: chargesOut }, null, 1).replace(/\r/g, ''));
fs.writeFileSync(path.join(OUT, 'vehicles.json'), JSON.stringify({ generated: new Date().toISOString(), mod: MOD, floor_kg: FLOOR_KG, share: SHARE, steps_kg: STEPS, unresolved: [...unresolved], prefix_matches: [...prefixHits], rows: vehicles }, null, 1));

// ------------------------------------------------------------------ text tables
const L = [];
const pad = (s, n) => String(s == null ? '-' : s).padEnd(n).slice(0, n);
L.push(`HE fit: count = ${r2(fit.a)} x kg^${r2(fit.b)} over ${fit.n} HE shell rows`);
L.push(`defs ${vehicles.length}, fielded ${vehicles.filter(v => v.fielded).length}, unresolved item names ${unresolved.size}`);
const cnt = {}; for (const v of vehicles) { const k2 = v.cls + ' | ' + v.result; cnt[k2] = (cnt[k2] || 0) + 1; }
L.push('class | result | defs'); for (const k2 of Object.keys(cnt).sort()) L.push(k2 + ' | ' + cnt[k2]);
const cntF = {}; for (const v of vehicles.filter(v => v.fielded)) { const k2 = v.cls + ' | ' + v.result; cntF[k2] = (cntF[k2] || 0) + 1; }
L.push('FIELDED class | result | defs'); for (const k2 of Object.keys(cntF).sort()) L.push(k2 + ' | ' + cntF[k2]);
const cntC = {}; for (const v of vehicles.filter(v => v.fielded)) { const k2 = v.cls + ' | today ' + (v.result.startsWith('pass') ? 'X' : '-') + ' | (c) ' + (v.c_explodes ? 'X' : '-'); cntC[k2] = (cntC[k2] || 0) + 1; }
L.push('FIELDED class | today explodes | (c) explodes | defs'); for (const k2 of Object.keys(cntC).sort()) L.push(k2 + ' | ' + cntC[k2]);
L.push('');
L.push('per type: rounds, mean count, mean kg');
const agg = {}; for (const c of charges.values()) { const a = agg[c.type] || (agg[c.type] = { n: 0, cs: 0, kgs: 0, kgn: 0 }); a.n++; a.cs += c.count; if (c.kg != null) { a.kgs += c.kg; a.kgn++; } }
for (const t of Object.keys(agg).sort()) L.push(`${pad(t, 12)} ${pad(agg[t].n, 5)} ${pad(r2(agg[t].cs / agg[t].n), 7)} ${r2(agg[t].kgn ? agg[t].kgs / agg[t].kgn : null)}`);
// (a) rounds needed to pass each gate, by calibre and type (count of the most carried file of that calibre and type)
L.push('');
L.push('(a) rounds to pass gate 37.5 / 45 / 54 (n = floor(T / count) + 1), most carried file per calibre and type');
for (const cal of [37, 50, 75, 76, 85, 88, 105, 122, 152]) for (const t of ['he', 'aphe', 'ap_solid', 'apcr', 'heat']) {
  const cs = [...charges.values()].filter(c => c.type === t && c.count > 0 && new RegExp('bullet' + cal + '(?![0-9])').test(c.key));
  if (!cs.length) continue;
  cs.sort((a, b) => b.carried - a.carried || b.count - a.count);
  const c = cs[0], n = T => Math.floor(T / c.count) + 1;
  L.push(`${pad(cal, 4)} ${pad(t, 9)} ${pad(c.count, 6)} ${pad(n(37.5), 4)} ${pad(n(45), 4)} ${pad(n(54), 4)} ${c.key} (carried ${c.carried}, files ${cs.length})`);
}
L.push('');
L.push('10 vehicles: def | class | count | gate | margin | fire_prop | fire_main_he | real kg | (c) thr kg | (c) explodes | (c) blast');
for (const nm of ['pz4h', 'pz5g', 'pz6e', 't34_3', 'is2', 'm4a1', 'm3stuart_early', 'm5a1', 'np_sdkfz251_9', 'np_t15', 'sdkfz234']) {
  const v = vehicles.find(x => x.name === nm && x.local) || vehicles.find(x => x.name === nm);
  if (!v) { L.push(nm + ' not found'); continue; }
  L.push([v.def, v.cls, v.explosive_amount, v.threshold, v.margin, v.fire_prop, v.fire_main_he, v.real_kg, v.c_threshold_kg, v.c_explodes, v.c_full_blast, 'B1 ' + v.b1_amount + ' fire ' + v.b1_fire_prop].join(' | '));
  L.push('   ' + v.items.map(r => r.n + 'x ' + r.item + '=' + r.per).join(', '));
}
fs.writeFileSync(path.join(OUT, 'tables.txt'), L.join('\n') + '\n');
console.log(L.join('\n'));
if (unresolved.size) console.log('unresolved (first 30):', [...unresolved].slice(0, 30).map(x => x.join(':')).join(', '));
src.close();

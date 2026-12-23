// scorecheck.js - RobZ Realism: kill score from price, and capture weight of cannons, cars and armoured cars
// =================================================================================================================
// Owner, 2026-12-05: "Make sure all the score are setup based on price for vehicles"
//                    "Make sure cannons, cars, and armored cars have capture weight"
// Plain words: notes/robz-score-and-capture.md (job scorecap, notes N-245, BALANCE.md 0zzzzzq)
//
// How the engine uses the two numbers (AS64 source, [V] code read)
//   score  kill score. The card the engine gives a unit is the buy card NAMED EXACTLY AS the unit (entity name for a
//          vehicle or gun, breed for a soldier): GetUnitCard, game/multiplayer/mp_unit.cpp:135. A kill adds that card's
//          score to the killer (personal score, mp_game.cpp:713-723) and to his team (combat modes, mp_game_combat.cpp:
//          30-48, score limit win mp_game_combat.cpp:163-167); frontline needs score != 0 for its vehicle rule
//          (mp_game_frontline.cpp:731). No card named as the unit = score 0. Cards named "x(side)" are never a unit's
//          card: their score() only feeds the buy tooltip sum when their content has "*" (mp_unit.cpp:215-247).
//   cw     capture weight, same card (mp_mappointcapture.cpp:340-342); no card = 1, a card without {cw} = 1.
//
// The rules this script checks (score: owner rule in BALANCE.md section 0b, "score = cost except officer cards")
//   R1  a vehicle card line (button v1..v6, v22) with score(N) / sc(N): score = its own cost
//   R2  a hero card line with score(N): score = the MP price of its vehicle (hero points are no MP)
//   R3  an "extra" line {"E" ("extra" ... sc(N) ...)} (vehicles_x.set, a few side files): sc = MP price of entity E
//   A1  ace: a hero-only vehicle priced by its base (step 3 below) whose entity def mounts an ace weapon preset
//       ({weapon "X"} with X ending _ace or _elite; the Fury special _fury counts as ace): R2 / R3 expect
//       round(1.5 x base MP price). Owner 2026-12-05: "The ace tanks should be 150 percent of base mp" / "Base score*"
//   A2  veteran: same, weapon preset ending _vet or _veteran (and no ace preset): round(1.25 x base MP price).
//       Owner 2026-12-05: "Veterans that do not have an mp buy equivalent to service score should be 125% of base"
//   A0  same, no ace or vet weapon preset: score = base MP price. Owner 2026-12-05: "Also this is only for u[nits]
//       with the ace or vet weapon presets". (jobs acescore, acescore2; notes/robz-score-and-capture.md section 2b)
//   A3  same rules for the hero-only vehicles in the HERO_BASE table (base found by the table, not by name).
//       Owner 2026-12-05: "Yes same rule" (job acescore3)
//   MP price of an entity in one era list (units_41 .. units_45.set), first that applies:
//     1 own card: the card named as the entity, sold on a v-button, holding only that entity: its cost
//     2 single cards: cards on a v-button holding only that entity (later sequence buys seqx2 / seq2 / x2 left out
//       when a first buy exists): the most common cost, tie = the lower
//     3 hero only: the price of the base vehicle by name (_ace _veteran _vet _elite _2 _44 ... stripped)
//     4 composite (towed gun with its tractor): card cost minus the other vehicles' prices (a tractor with no price of
//       its own: its current score), rounded to 5, most common, tie = the lower
//     none: not checked, listed (hero or tractor-only vehicles with no MP base)
//   One "extra" line is read by every era list: when the entity price differs between eras, the line takes the most
//   common price (tie = the lower); --check lists the spread as info.
//   C1  every cannon (entity folders cannon, mg_tripods, mortars), car (folder car, and car.ext trucks) and armoured
//       car (folder btr: armoured cars, scout cars, half-tracks, carriers) sold in an era list has cw > 0
//       (values: resource/set/multiplayer/units/robz_capture_weight.inc)
//
// Usage (node only; needs the ARSENAL SDL reader C:\dev\as64\src\tools\lib\sdlx.js, or --tools <dir>)
//   node scorecheck.js --check            exit 1 when a line breaks R1-R3 or an entity of C1 has cw 0
//   node scorecheck.js --check --verbose  also every era spread, unpriced entity and capture weight
//   node scorecheck.js --targets <file>   write the score target of every line as JSON (for a fix script)
//   options: --mod <dir> (default: the main mod beside this folder), --tools <dir>
// When to run: after any change to a vehicle card price, a card list, vehicles_x.set or robz_capture_weight.inc;
//   with node build/pricecheck/pricecheck.js --check (prices) after price changes.
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const argv = process.argv.slice(2);
const has = f => argv.includes(f);
const opt = (f, d) => { const i = argv.indexOf(f); return i >= 0 && argv[i + 1] ? argv[i + 1] : d; };
const MOD = path.resolve(opt('--mod', path.join(__dirname, '..', '..', 'robz realism mod 1.31.0')));
const TOOLS = opt('--tools', 'C:/dev/as64/src/tools');
const UNITS = path.join(MOD, 'resource', 'set', 'multiplayer', 'units');
const ENTITY = path.join(MOD, 'resource', 'entity');
const ERAS = ['41', '42', '43', '44-45', '45'];
const VBUTTON = /^v\d+$/;
const ACE = 1.5;   // owner 2026-12-05: "The ace tanks should be 150 percent of base mp" / "Base score*" (job acescore)
const VET = 1.25;  // owner 2026-12-05: "Veterans that do not have an mp buy equivalent to service score should be 125% of base"
const PRESET_ACE = /_(ace|elite|fury)$/i, PRESET_VET = /_(vet|veteran)$/i;

// ---------------------------------------------------------------------------------------------------- weapon preset
// Preset class of an entity from its own def: the {weapon "X"} names ("weapon X" read as X). ace beats vet.
let defIndex = null;
function presetOf(name) {
  if (!defIndex) {
    defIndex = new Map();
    (function walk(dir, depth) {
      if (depth > 5) return;
      for (const d of fs.readdirSync(dir, { withFileTypes: true })) {
        const p = path.join(dir, d.name);
        if (d.isDirectory()) walk(p, depth + 1);
        else if (/\.def$/i.test(d.name)) { const k = d.name.replace(/\.def$/i, '').toLowerCase(); if (!defIndex.has(k)) defIndex.set(k, p); }
      }
    })(path.join(ENTITY, '-vehicle'), 0);
  }
  const def = defIndex.get(name.toLowerCase());
  if (!def) return { cls: 'none', def: null, weapons: [] };
  const text = fs.readFileSync(def, 'latin1').split('\n').map(l => l.replace(/;.*$/, '')).join('\n');
  const weapons = [...new Set([...text.matchAll(/\{weapon\s+"(?:weapon\s+)?([^"]+)"/g)].map(m => m[1]))];
  const ace = weapons.find(w => PRESET_ACE.test(w)), vet = weapons.find(w => PRESET_VET.test(w));
  return { cls: ace ? 'ace' : vet ? 'vet' : 'none', weapon: ace || vet || null, weapons,
    def: path.relative(MOD, def).split(path.sep).join('/') };
}
// HERO_BASE: hero-only vehicles whose base the price steps can not find (owner 2026-12-05 "Yes same rule", job
// acescore3). Key = extra line name (lower case), value = base entity. Base price = most common over the era lists,
// tie = the lower (scorecap convention). Why each needs the table:
//   stug4g_vet        -> stug4g        sold by no card, so step 3 never sees it (base 44-45 = 575, 45 = 550 -> 550)
//   m4a4_firefly_vet  -> m4a4_firefly  sold by no card (base 900)
//   type4_75mm_elite  -> type4_75mm    base priced only by step 4 (gun with tractor), after step 3 ran (base 600)
//   elite_resita      -> resita        prefix name elite_, step 3 strips suffixes only (base 300, card resita_seq)
const HERO_BASE = {
  stug4g_vet:       'stug4g',
  m4a4_firefly_vet: 'm4a4_firefly',
  type4_75mm_elite: 'type4_75mm',
  elite_resita:     'resita',
};
const heroFactor = name => { const p = presetOf(name); return { f: p.cls === 'ace' ? ACE : p.cls === 'vet' ? VET : 1, p }; };

// ---------------------------------------------------------------------------------------------------- era lists
// Expands each era list with its includes and macros; one record per card block, last read wins per field later.
function readEras() {
  const sdlx = require(path.join(TOOLS, 'lib', 'sdlx.js'));
  const open = r => { const p = path.join(MOD, r.key); return fs.existsSync(p) ? { buf: fs.readFileSync(p), file: p.split(path.sep).join('/'), key: r.key } : null; };
  const cards = [];
  for (const era of ERAS) {
    const key = 'resource/set/multiplayer/units/units_' + era + '.set';
    const r = sdlx.read(fs.readFileSync(path.join(MOD, key)), { file: key, key, open, onError: () => {} });
    const units = r.root.items.find(i => i.k === 'BLOCK' && i.items[0] && i.items[0].text === 'units');
    for (const b of units.items) {
      if (b.k !== 'BLOCK' || !b.items[0] || b.items[0].k !== 'STRING') continue;
      const f = {}, at = {};
      for (const c of b.items.slice(1)) if (c.k === 'BLOCK' && c.items[0]) {
        const k = c.items[0].text; f[k] = c.items.slice(1).map(x => x.k === 'STRING' ? x.value : x.text).join(' '); at[k] = c;
      }
      const site = (node) => { let v = node, s = null; while (v) { const m = /units\/(\w+\/[^/]+\.set|vehicles_x\.set|robz_capture_weight\.inc)$/.exec(v.file || ''); if (m) s = m[1] + ':' + v.line; v = v.via; } return s; };
      cards.push({ era, name: b.items[0].value, score: f.score, cw: f.cw, cost: f.cost, button: f.button, content: f.content,
        line: site(at.score || b), cwLine: at.cw ? site(at.cw) : null });
    }
  }
  return cards;
}
function entitiesOf(c) {
  const s = c.content === undefined || c.content === '' ? '*' : c.content;
  const res = []; let depth = 0;
  for (const t of s.split(/\s+/).filter(Boolean)) {
    if (t === '(') { depth++; continue; } if (t === ')') { depth--; continue; }
    if (depth > 0 || /^mp\//.test(t)) continue;
    if (t === '*') { res.push(c.name); continue; }
    const [n, k] = t.split(':'); for (let i = 0; i < (k ? +k : 1); i++) res.push(n);
  }
  return res;
}
const mostCommon = vals => { const n = {}; for (const v of vals) n[v] = (n[v] || 0) + 1; const e = Object.entries(n).sort((x, y) => y[1] - x[1] || x[0] - y[0]); return e.length ? +e[0][0] : null; };

// ---------------------------------------------------------------------------------------------------- entity classes
// class by the folder of the entity def: cannon | car | motorcycle | armoured_car | tank | other
function entityClasses() {
  const idx = new Map();
  (function walk(dir, depth) {
    if (depth > 4) return;
    for (const d of fs.readdirSync(dir, { withFileTypes: true })) {
      const p = path.join(dir, d.name);
      if (d.isDirectory()) { if (!idx.has(d.name.toLowerCase())) idx.set(d.name.toLowerCase(), p); walk(p, depth + 1); }
      else if (/\.def$/i.test(d.name)) { const n = 'def:' + d.name.replace(/\.def$/i, '').toLowerCase(); if (!idx.has(n)) idx.set(n, p); }
    }
  })(ENTITY, 0);
  const cache = new Map();
  return name => {
    if (cache.has(name)) return cache.get(name);
    const p = idx.get('def:' + name.toLowerCase()) || idx.get(name.toLowerCase());
    let cls = 'other';
    if (p) {
      const rel = path.relative(ENTITY, p).split(path.sep).join('/');
      const folder = (/^-vehicle\/([^/]+)/.exec(rel) || [])[1] || '';
      let def = p; if (fs.statSync(p).isDirectory()) { const d = path.join(p, name + '.def'); def = fs.existsSync(d) ? d : null; }
      const text = def ? fs.readFileSync(def, 'latin1') : '';
      if (/^(cannon|mg_tripods|mortars)$/.test(folder)) cls = 'cannon';
      else if (folder === 'car') cls = /\/moto\//.test(rel) || /^guzzi/i.test(name) ? 'motorcycle' : 'car';
      else if (folder === 'btr') cls = /properties\/car\.ext/i.test(text) ? 'car' : 'armoured_car';
      else if (/^tank_/.test(folder)) cls = 'tank';
      else cls = folder || 'other';
    }
    cache.set(name, cls);
    return cls;
  };
}

// ---------------------------------------------------------------------------------------------------- prices
function prices(cards) {
  const price = {}, curScore = {};
  for (const era of ERAS) {
    const m = new Map(), sellers = new Map(), cur = new Map();
    for (const c of cards) if (c.era === era && c.score !== undefined) cur.set(c.name, +c.score);
    for (const c of cards) {
      if (c.era !== era || !c.button || c.cost === undefined || /^mp\//.test(c.name)) continue;
      const es = entitiesOf(c);
      for (const e of new Set(es)) { if (!sellers.has(e)) sellers.set(e, []); sellers.get(e).push({ c, es }); }
    }
    for (const [e, list] of sellers) {                                         // 1 own card, 2 single cards
      const own = list.find(x => x.c.name === e && VBUTTON.test(x.c.button) && x.es.length === 1);
      if (own) { m.set(e, { p: +own.c.cost, how: 'own card' }); continue; }
      let singles = list.filter(x => VBUTTON.test(x.c.button) && x.es.length === 1);
      const LATER = /(seqx\d+|_seq\d+|x\d+)(\(|$)/i;
      if (singles.some(x => !LATER.test(x.c.name))) singles = singles.filter(x => !LATER.test(x.c.name));
      if (singles.length) m.set(e, { p: mostCommon(singles.map(x => +x.c.cost)), how: 'card ' + [...new Set(singles.map(x => x.c.name + '=' + x.c.cost))].join(',') });
    }
    price[era] = { m, sellers }; curScore[era] = cur;
  }
  const SUF = /_(ace|veteran|vet|elite|elite_gun|fury|tulip|hungarian|single|2|44|guard|ger2|ss)$/;
  for (const era of ERAS) {                                                    // 3 hero only: base by name
    const { m, sellers } = price[era];
    for (const [e, list] of sellers) {
      if (m.has(e) || !list.every(x => x.c.button === 'hero')) continue;
      let n = e;
      for (let i = 0; i < 3 && SUF.test(n) && !m.has(e); i++) {
        n = n.replace(SUF, '');
        const hit = [era, ...ERAS].map(er => price[er].m.get(n)).find(Boolean);
        if (hit) m.set(e, { p: hit.p, how: 'hero, base ' + n });
      }
    }
  }
  for (const era of ERAS) {                                                    // 4 composite
    const { m, sellers } = price[era];
    for (const [e, list] of sellers) {
      if (m.has(e)) continue;
      const ds = [];
      for (const x of list) {
        if (!VBUTTON.test(x.c.button) || x.es.filter(o => o === e).length !== 1) continue;
        const pr = o => m.has(o) && !/composite/.test(m.get(o).how) ? m.get(o).p : (curScore[era].get(o) || null);
        const others = x.es.filter(o => o !== e);
        if (!others.every(o => pr(o) !== null)) continue;
        const d = Math.round((+x.c.cost - others.reduce((s, o) => s + pr(o), 0)) / 5) * 5;
        if (d > 0) ds.push(d);
      }
      if (ds.length) m.set(e, { p: mostCommon(ds), how: 'composite' });
    }
  }
  return price;
}

// ---------------------------------------------------------------------------------------------------- source lines
// every card line with score(N) or sc(N) in units/<side>/*.set and vehicles_x.set, with its target
function sourceLines(cards, price, classOf) {
  const files = ['vehicles_x.set'];
  for (const d of fs.readdirSync(UNITS, { withFileTypes: true })) if (d.isDirectory()) for (const f of fs.readdirSync(path.join(UNITS, d.name))) if (/\.set$/.test(f)) files.push(d.name + '/' + f);
  const bySite = new Map();
  for (const c of cards) if (c.line) { if (!bySite.has(c.line)) bySite.set(c.line, []); bySite.get(c.line).push(c); }
  const out = [];
  for (const f of files) {
    const L = fs.readFileSync(path.join(UNITS, f), 'latin1').split('\n');
    L.forEach((raw, i) => {
      const s = raw.replace(/\r$/, '');
      if (/^\s*;/.test(s)) return;
      const code = s.replace(/([)}])\s*;.*$/, '$1');
      let m, r = { file: f, line: i + 1 };
      if (/^\s*\(/.test(code) && (m = /\bscore\(\s*([\d.]+)\s*\)/.exec(code))) {
        r.form = 'score'; r.cur = +m[1];
        const c = /\bcost\(\s*([\d.]+)\s*\)/.exec(code), b = /\bbutton\(([^)]*)\)/.exec(code), n = /\bname\(([^)]*)\)/.exec(code);
        r.cost = c ? +c[1] : null; r.button = b ? b[1] : null; r.name = n ? n[1] : '?';
      } else if (/^\s*\{"/.test(code) && (m = /\bsc\(\s*([\d.]+)\s*\)/.exec(code))) {
        r.form = 'sc'; r.cur = +m[1];
        const c = /\{cost\s+([\d.]+)\s*\}/.exec(code), b = /\bb\(([^)]*)\)/.exec(code);
        r.cost = c ? +c[1] : null; r.button = /\("extra"/.test(code) ? 'extra' : (b ? b[1] : null); r.name = /^\s*\{"([^"]+)"/.exec(code)[1];
      } else return;
      const exp = bySite.get(f + ':' + (i + 1)) || [];
      r.eras = [...new Set(exp.map(c => c.era))];
      const cls = classOf(r.name);
      if (r.button === 'extra') {
        if (/^(airdrop|off_map|ammo_box)$/.test(cls)) { r.skip = 'not a vehicle (' + cls + ')'; }
        else if (!r.eras.length) { r.skip = 'read by no era list'; }
        else {
          const ps = r.eras.map(er => ({ er, p: price[er].m.get(r.name) })).filter(x => x.p);
          const hb = HERO_BASE[r.name.toLowerCase()];
          if (!ps.length && hb) {                                              // A3: hero base by the table
            const bs = ERAS.map(er => price[er].m.get(hb)).filter(Boolean);
            if (!bs.length) r.skip = 'HERO_BASE ' + hb + ' has no MP price';
            else {
              const { f, p } = heroFactor(r.name);
              r.base = mostCommon(bs.map(x => x.p)); r.target = Math.round(f * r.base); r.preset = p.cls;
              r.why = p.cls + ' preset ' + (p.weapon || '-') + ': ' + f + ' x MP price of ' + hb + ' (HERO_BASE table) ' + r.base;
              r.spread = [...new Set(bs.map(x => x.p))].length > 1 ? ERAS.filter(er => price[er].m.get(hb)).map(er => er + '=' + price[er].m.get(hb).p).join(' ') : '';
            }
          } else if (!ps.length) r.skip = 'no MP price (hero or tractor only)';
          else {
            r.target = mostCommon(ps.map(x => x.p.p)); r.why = ps[0].p.how; r.spread = [...new Set(ps.map(x => x.p.p))].length > 1 ? ps.map(x => x.er + '=' + x.p.p).join(' ') : '';
            if (ps.every(x => /^hero, base /.test(x.p.how))) {
              const { f, p } = heroFactor(r.name);
              r.base = r.target; r.target = Math.round(f * r.base); r.preset = p.cls; r.why = p.cls + ' preset ' + (p.weapon || '-') + ': ' + f + ' x ' + r.why + ' ' + r.base;
            }
          }
        }
      } else if (r.button && VBUTTON.test(r.button)) {
        if (r.cost === null) r.skip = 'no cost on the line'; else { r.target = r.cost; r.why = 'own cost'; }
      } else if (r.button === 'hero') {
        const c0 = exp[0];
        const es = c0 ? [...new Set(entitiesOf(c0))].filter(e => !/^(airdrop|off_map)$/.test(classOf(e))) : [];
        if (es.length !== 1) r.skip = 'hero card with ' + es.length + ' vehicles';
        else {
          const ps = r.eras.map(er => price[er].m.get(es[0])).filter(Boolean);
          if (!ps.length) r.skip = 'hero vehicle ' + es[0] + ' has no MP price';
          else if (ps.every(p => /^hero, base /.test(p.how))) {
            const { f, p } = heroFactor(es[0]);
            r.base = mostCommon(ps.map(p => p.p)); r.target = Math.round(f * r.base); r.preset = p.cls; r.why = p.cls + ' preset ' + (p.weapon || '-') + ': ' + f + ' x MP price of the base of ' + es[0] + ' ' + r.base;
          }
          else { r.target = mostCommon(ps.map(p => p.p)); r.why = 'hero: MP price of ' + es[0]; }
        }
      } else r.skip = 'button ' + r.button;
      out.push(r);
    });
  }
  return out;
}

// ---------------------------------------------------------------------------------------------------- capture weight
function capture(cards, classOf) {
  const rows = [];
  for (const era of ERAS) {
    const last = new Map();   // 2026-12-23: names in lower case, as the game keeps them. Was: compared as typed, so Lancia1ZM and bredaM31 showed cw 0
    for (const c of cards) if (c.era === era) { const o = last.get(c.name.toLowerCase()) || {}; if (c.cw !== undefined) { o.cw = c.cw; o.cwLine = c.cwLine; } o.card = true; last.set(c.name.toLowerCase(), o); }
    const sold = new Set();
    for (const c of cards) if (c.era === era && c.button && c.cost !== undefined && !/^mp\//.test(c.name)) for (const e of entitiesOf(c)) sold.add(e);
    for (const e of sold) {
      const cls = classOf(e);
      const o = last.get(e.toLowerCase());
      const cw = !o ? 1 : (o.cw === undefined ? 1 : parseFloat(o.cw));    // engine: no card or no {cw} = 1
      rows.push({ era, entity: e, cls, cw, from: o ? (o.cwLine || 'card without cw') : 'no card' });
    }
  }
  return rows;
}

// ---------------------------------------------------------------------------------------------------- main
function main() {
  if (!has('--check') && !has('--targets')) { process.stderr.write('usage: node scorecheck.js --check [--verbose] | --targets <file>  (see the header)\n'); process.exit(2); }
  const cards = readEras(), classOf = entityClasses(), price = prices(cards);
  const lines = sourceLines(cards, price, classOf);
  if (has('--targets')) { fs.writeFileSync(opt('--targets'), JSON.stringify(lines, null, 1)); console.log('targets: ' + lines.length + ' lines -> ' + opt('--targets')); return; }
  const verbose = has('--verbose');
  const bad = lines.filter(r => r.target !== undefined && r.cur !== r.target);
  const ok = lines.filter(r => r.target !== undefined && r.cur === r.target);
  const skip = lines.filter(r => r.skip);
  console.log('scorecheck --check: ' + lines.length + ' score lines: ' + ok.length + ' on the rule, ' + bad.length + ' off, ' + skip.length + ' not checked');
  for (const r of bad) console.log('  OFF ' + r.file + ':' + r.line + ' ' + r.name + ' score ' + r.cur + ' rule ' + r.target + ' (' + r.why + ')');
  const spread = lines.filter(r => r.spread);
  console.log('info: ' + spread.length + ' extra lines whose entity price differs between era lists (one global score)');
  if (verbose) { for (const r of spread) console.log('  ' + r.file + ':' + r.line + ' ' + r.name + ' ' + r.spread + ' -> ' + r.target); for (const r of skip) console.log('  not checked ' + r.file + ':' + r.line + ' ' + r.name + ' ' + r.cur + ': ' + r.skip); }
  const cap = capture(cards, classOf);
  const need = cap.filter(r => /^(cannon|car|motorcycle|armoured_car)$/.test(r.cls));
  const zero = need.filter(r => !(r.cw > 0));
  const by = {}; for (const r of need) { const k = r.cls + ' cw ' + r.cw; by[k] = (by[k] || 0) + 1; }
  console.log('capture weight (entity x era list): ' + Object.entries(by).sort().map(([k, n]) => k + ': ' + n).join(', '));
  for (const r of zero) console.log('  CW0 ' + r.era + ' ' + r.entity + ' (' + r.cls + ') cw ' + r.cw + ' from ' + r.from);
  if (verbose) { const t = {}; for (const r of cap.filter(r => r.cls === 'tank')) { const k = 'tank cw ' + r.cw; t[k] = (t[k] || 0) + 1; } console.log('left alone: ' + JSON.stringify(t)); }
  // 2026-12-23: a capital in a name of robz_capture_weight.inc makes a second, empty card that hides the real one (the Lancia fault)
  const caps = fs.readFileSync(path.join(UNITS, 'robz_capture_weight.inc'), 'latin1').split(/\r?\n/).map((t, i) => [i + 1, (t.match(/^\s*\{"([^"]+)"/) || [])[1]]).filter(x => x[1] && /[A-Z]/.test(x[1]));
  for (const [l, n] of caps) console.log('  CAPITAL robz_capture_weight.inc:' + l + ' ' + n + ': write it in lower case, else the card disappears');
  const fail = bad.length + zero.length + caps.length;
  console.log(fail ? 'FAIL: ' + bad.length + ' score lines off the rule, ' + zero.length + ' cannons / cars / armoured cars with cw 0, ' + caps.length + ' names with a capital' : 'OK');
  process.exit(fail ? 1 : 0);
}
if (require.main === module) main();
module.exports = { readEras, entityClasses, prices, sourceLines, capture, entitiesOf, presetOf, ERAS };

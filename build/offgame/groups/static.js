// static: rules that can be read from the script text without running it. Faults that would only show in the game log or as "nothing happens".
// expected/static.json holds the places that were there on 2026-12-22 and are accepted or already listed as open items. Only new places FAIL.
'use strict';
const fs = require('fs'), path = require('path'), L = require('../lib.js');
const KNOWN = JSON.parse(fs.readFileSync(path.join(__dirname, '../expected/static.json'), 'utf8'));
const ROOT = 'resource/set/interaction_entity/', OWN = /^(tank|tank\/.*|vehicle|car|cannon|moto|robz_.*)\.inc$/;
// parts that many vehicles lack: {if work "x"} without a number is true for a part that does not exist
const OPTIONAL = new Set(['turret_drive', 'vertical_drive', 'transmission', 'gun2', 'turret', 'mantlet', 'trackleft', 'trackright', 'engine', 'gun', 'wheel', 'track']);

// tokens: { t text, s is a "string", l line, b bracket }
function lex(text) {
  const out = []; let l = 1; const re = /;[^\n]*|"([^"\n]*)"|[{}()]|\n|[^\s{}()";]+/g; let m;
  while ((m = re.exec(text))) { if (m[0] === '\n') l++; else if (m[0][0] === ';') continue; else if (m[1] !== undefined) out.push({ t: m[1], s: true, l }); else out.push({ t: m[0], b: /[{}()]/.test(m[0]), l }); }
  return out;
}
// nested lists. A bracket that does not fit is noted with the define it stands in; the reading goes on as the game does.
// The original mod splits brackets over two defines on purpose (small_expl opens a delay, small_expl_script closes it)
function tree(tokens) {
  const root = { open: '', in: [] }, st = [root], bad = [], top = () => st[st.length - 1];
  const def = () => { const d = st.find(x => x.open === '(' && x.in[0] && x.in[0].t === 'define'); return d && d.in[1] ? d.in[1].t : ''; };
  for (const k of tokens) {
    if (!k.b) { top().in.push(k); continue; }
    if (k.t === '{' || k.t === '(') { const n = { open: k.t, l: k.l, in: [] }; top().in.push(n); st.push(n); continue; }
    const need = k.t === '}' ? '{' : '('; if (top().open === need) { st.pop(); continue; }
    bad.push({ l: k.l, in: def() });
    if (need === '(' && st.some(x => x.open === '(')) { while (top().open !== '(') st.pop(); st.pop(); }
  }
  if (st.length > 1) bad.push({ l: top().l, in: def() });
  return { r: root.in, bad };
}
function files(dir, rel = '') { return fs.existsSync(dir) ? fs.readdirSync(dir, { withFileTypes: true }).flatMap(e => e.isDirectory() ? files(dir + '/' + e.name, rel + e.name + '/') : /\.(inc|set)$/.test(e.name) ? [rel + e.name] : []) : []; }

function run(S, K) {
  const flags = new Set(), added = new Map(), removed = new Set(), tested = new Map(), work = [], stray = [], early = [], defs = new Map(), missing = new Set();
  const at = (f, k) => f + ':' + k.l, trees = new Map();
  const parse = key => { if (!trees.has(key)) { const b = S.src.get(key); trees.set(key, b ? tree(lex(b.toString('latin1'))) : null); } return trees.get(key); };
  // 1. text faults in the mod's own files. An edit of the self test is seen through S.src
  for (const top of ['', 'as64/']) for (const f of files(S.mod + '/' + top + ROOT)) {
    const b = (!top && S.src.get((ROOT + f).toLowerCase())) || fs.readFileSync(S.mod + '/' + top + ROOT + f), t = b.toString('latin1'), bare = (t.match(/(^|[^\r])\n/g) || []).length;
    if (!KNOWN.bare_lf.includes(top + f)) K.is('line ends of ' + top + f + ': bare LF', bare, 0, top + ROOT + f);
    const p = tree(lex(t)), x = p.bad.filter(q => !KNOWN.brackets.includes(q.in)); K.is('brackets of ' + top + f, x.length ? 'broken near line ' + x[0].l : 'fit', 'fit', top + ROOT + f);
  }
  // 2. walk the scripts in the order the game reads them, from entity.set
  const calls = (list, set) => { for (const k of list) if (k.open) { const h = k.in[0]; if (k.open === '(' && h && h.s) set.add(h.t.toLowerCase()); calls(k.in, set); } return set; };
  const closure = (n, seen) => { const d = defs.get(n); if (!d || seen.has(n)) return seen; seen.add(n); for (const c of d.calls) { if (!defs.has(c)) seen.add('!' + c); closure(c, seen); } return seen; };
  const checked = new Set();
  const scan = (list, f, own, inDef) => { for (let i = 0; i < list.length; i++) {
    const k = list[i];
    if (!k.open) { if (own && !inDef && /%[a-z_0-9]/i.test(k.t)) stray.push(at(f, k) + ' ' + k.t); continue; }
    const h = k.in[0], w = h && !h.open && !h.s ? h.t.toLowerCase() : '';
    if (k.open === '(' && w === 'include') { const inc = k.in[1].t, key = (inc[0] === '/' ? 'resource' + inc : path.posix.join(path.posix.dirname(ROOT + f), inc)).toLowerCase(), p = parse(key); if (!p) { missing.add(inc); continue; } const g = key.startsWith(ROOT) ? key.slice(ROOT.length) : '../' + key; scan(p.r, g, OWN.test(g) && fs.existsSync(S.mod + '/' + key), inDef); continue; }
    if (k.open === '(' && w === 'define') { const n = k.in[1].t.toLowerCase(), body = k.in.slice(2); scan(body, f, own, true); defs.set(n, { calls: [...calls(body, new Set())].filter(c => !c.includes('%')) }); continue; }
    if (k.open === '(' && h && h.s && !inDef && !h.t.includes('%')) { const n = h.t.toLowerCase(); if (own) { if (!defs.has(n)) early.push(at(f, h) + ' ' + n); else if (!checked.has(n)) { for (const x of closure(n, new Set())) if (x[0] === '!') early.push(at(f, h) + ' ' + n + ' needs ' + x.slice(1)); checked.add(n); } } }
    if (k.open === '{') {
      const strs = k.in.slice(1).filter(x => x.s), word = (x) => x && !x.open && !x.s ? x.t.toLowerCase() : '';
      if (w === 'set' && k.in[1] && k.in[1].s) flags.add(k.in[1].t.toLowerCase());
      if (w === 'tags') { const op = word(k.in[1]); for (const x of strs) for (const t of x.t.toLowerCase().split(/\s+/)) if (t) { if (op === 'add') { if (own && !added.has(t)) added.set(t, at(f, x)); } else removed.add(t); } }
      if (w === 'if' || w === 'delay_effect') for (let j = 0; j < k.in.length; j++) {
        let p = j; const x = word(k.in[j]); if (x !== 'if' && x !== 'else') { if (own && x === 'tagged' && k.in[j + 1] && k.in[j + 1].s) for (const t of k.in[j + 1].t.toLowerCase().split(/\s+/)) if (!t.includes('%') && !tested.has(t)) tested.set(t, at(f, k.in[j]));
          if (own && x === 'work' && k.in[j + 1] && k.in[j + 1].s && OPTIONAL.has(k.in[j + 1].t.toLowerCase()) && !(word(k.in[j + 2]).match(/^\d+$/))) work.push(f + ' ' + k.in[j + 1].t.toLowerCase()); continue; }
        p = j + 1; if (word(k.in[p]) === 'not') p++; if (k.in[p] && k.in[p].s) flags.add(k.in[p].t.toLowerCase());
      }
    }
    scan(k.in, f, own, inDef);
  } };
  const e = parse(ROOT + 'entity.set'); if (!e) { K.put('entity.set is read', false, 'a file', 'not found'); return; } scan(e.r, 'entity.set', false, false);
  const names = [...flags].filter(x => !x.includes('%'));
  K.value('flag names', names.length); K.below('flag names in the whole script set', names.length, 118, 'the engine stops at 128 and adds up to 3 names by itself; about 7 more come in as macro parameters (tools/ialint counts 120 when this counts 113)');
  const fresh = (list, known) => [...new Set(list)].filter(x => !known.includes(x)).slice(0, 12).join(', ') || 'none';
  K.is('%param outside a define', fresh(stray, []), 'none', 'the engine does not replace it');
  K.is('defines used before they stand', fresh(early.map(x => x.replace(/:\d+/, '')), KNOWN.early), 'none', 'the game stops while loading');
  const count = {}; for (const x of work) count[x] = (count[x] || 0) + 1; K.value('{if work} without number', work.length);
  K.is('{if work "part"} without a number, more places than on 2026-12-22', Object.keys(count).filter(x => count[x] > (KNOWN.work[x] || 0)).map(x => x + ' ' + (KNOWN.work[x] || 0) + ' -> ' + count[x]).join(', ') || 'none', 'none', 'true for a part that does not exist; write the number 1');
  const pat = [...removed].filter(x => x.includes('%') && x.replace(/%\w+/g, '').length > 2).map(x => new RegExp('^' + x.replace(/[.*+?^${}()|[\]\\]/g, '\\$&').replace(/%\w+?(?=_|$)/g, '.+') + '$'));
  const never = [...added.keys()].filter(t => !t.includes('%') && !removed.has(t) && !pat.some(p => p.test(t))); K.value('tags set and never cleared', never.length);
  K.is('tags that are set but never cleared, new ones', fresh(never, KNOWN.never_cleared), 'none', 'first place of each: ' + never.filter(t => !KNOWN.never_cleared.includes(t)).slice(0, 5).map(t => added.get(t)).join(', '));
  // 3. {tagged "x"} for a word that only stands in {props}: always false (N-859, N-871)
  const prop = new Set(), tag = new Set(); (function go(d) { for (const x of fs.readdirSync(d, { withFileTypes: true })) if (x.isDirectory()) go(d + '/' + x.name); else if (/\.(def|ext)$/.test(x.name)) for (const m of fs.readFileSync(d + '/' + x.name, 'latin1').replace(/;.*$/gm, '').matchAll(/\{(props|tags?)\s+([^{}]*)\}/g)) for (const w of m[2].toLowerCase().match(/[^\s"]+/g) || []) (m[1] === 'props' ? prop : tag).add(w); })(L.MOD + '/resource/entity/-vehicle');
  const never2 = [...tested.keys()].filter(t => prop.has(t) && !tag.has(t) && !added.has(t));
  K.is('{tagged "x"} for a word that is only a {props} word', never2.map(t => t + ' (' + tested.get(t) + ')').join(', ') || 'none', 'none', 'tagged never sees props: the test is always no');
  run.found = { early: [...new Set(early.map(x => x.replace(/:\d+/, '')))], work: count, never_cleared: never.sort(), missing: [...missing] };
  // 2026-12-22: events per unit. The game keeps the event number in one byte: from the 256th on, an event runs the wrong handler or
  // none. The units with the most events of each kind; the whole mod is counted by build/evcount/evcount.js
  for (const [n, where] of [['m16', 'btr'], ['np_sdkfz234_1', 'btr'], ['sdkfz234_1', 'btr'], ['sdkfz222', 'btr'], ['sdkfz7_2', 'btr'], ['mk2daimler', 'btr'], ['pz2f', 'tank_light'], ['pz2l', 'tank_light']]) {
    const ev = new Set(S.unit(n, where).ent.levels.flatMap(b => [...b.on.keys()]).filter(k => !/zz_(ram|stall|stick|ring|shock)/.test(k)));   // without the test events of lib.js
    K.below(n + ': events the unit reacts to', ev.size, 250, 'limit of the game 255; new event names on tanks or cars add to it');
  }
  // 4. the AS64+ copies are in step with the root files (the check of the deploy script)
  const tw = path.join(__dirname, '../../as64twin/as64twin.js');
  if (S.mod === L.MOD && fs.existsSync(tw)) { const r = require('child_process').spawnSync(process.execPath, [tw, '--check'], { encoding: 'utf8' }); K.is('AS64+ copies equal their root files', r.status === 0 ? 'equal' : (r.stdout || r.stderr).trim().split('\n').slice(-6).join(' | '), 'equal', 'build/as64twin/as64twin.js --check'); }
}
const BREAK = '\t{on "check_work_mover" overload';      // the self test puts its faults in front of this line
module.exports = { about: 'text checks: brackets, line ends, flags, tags, defines, parameters, AS64+ copies', run,
  breaks: [['a new tag that nothing clears', '{tags add "zz_new_tag"}'], ['a bracket too many', '{tags remove "robz_stall"}}'], ['a macro parameter outside a define', '{call "%nothing"}'], ['a define that does not exist', '("zz_no_such_define")'],
    ['a bare line end', '{tags remove "robz_stall"}\n'], ['{if work "gun"} without a number', '{if work "gun" {tags remove "robz_stall"}}'], ['eight new events', '1234567890'.slice(0, 8).replace(/./g, n => '{on "zz_event_' + n + '" {fire}}')], ['ten new flags', '1234567890'.replace(/./g, n => '{set "zz_flag_' + n + '" 1}')]]
    .map(([what, to]) => ({ what: what + ' (car.inc)', edits: [{ file: 'car.inc', from: BREAK, to: to + BREAK }] })) };

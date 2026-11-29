#!/usr/bin/env node
// =============================================================================
// jam-models-gen.js - RobZ Realism: per-gun-model jam binding, generated script
// =============================================================================
//
// WHAT IT IS
//   The weapon jam in set/interaction_entity/human.inc blocks only the jammed gun
//   MODEL (tag jamweapon-20261128). The script needs one line per gun model that
//   can jam. This tool reads the weapon stuff files of the mod, works out which
//   of them the {on "link_weapon"} class branches in human.inc make "jammable",
//   and writes the include file human_jam_models.inc with five generated
//   handlers:
//     jam_cur        sets cur_<model> for the gun now in hand (most specific first)
//     jam_held_find  adds jam_held when the gun in hand is jammed
//     jam_mark       adds jam_<model> for the gun in hand (a jam starts)
//     jam_unmark     removes jam_<model> for the gun in hand (the jam is cleared)
//     jam_some_find  adds jam_some while any gun model is still jammed
//   A jammable gun that is not in the list (a weapon only in the vanilla paks or
//   in another mod) falls back to the shared key "other" (cur_other, jam_other).
//
// HOW TO RUN
//   node jam-models-gen.js --mod "<mod folder>" --out <file>  [--check] [--list]
//     --mod    the mod folder that holds resource\set\stuff
//              (e.g. "E:\RobZ Realism\robz realism mod 1.31.0")
//     --out    the file to write; for the mod itself:
//              <mod>\resource\set\interaction_entity\human_jam_models.inc
//     --check  write nothing; exit 1 if --out differs from a fresh run
//     --list   also print the bound models (key, test tags, stuff file)
//
// WHEN TO RUN IT AGAIN
//   Whenever a hand weapon stuff file is added, renamed, removed, or its {from}
//   or {tag} lines change (pistol, smg, rifle, sniper, shotgun, mgun). Run with
//   --check first: exit 1 means the include is out of date.
//
// RULES IT FOLLOWS (AS64 engine, read in C:\dev\as64\src)
//   - a stuff's tags = its file name split on "." (game/entity/eStuffs.cpp:182-189)
//     plus its {tag} lines plus the {tag} lines of its {from} base; the base's
//     FILE NAME is not inherited (eStuff::CopyFrom copies m_extraTags only,
//     game/entity/eStuff.cpp:152-154, 190-195)
//   - {tag "a b"} one string = split on spaces; {tag "a" "-b"} several strings =
//     each whole, "-x" removes x; {tag clear ...} empties first (gem/core/eTags.cpp:77-100)
//   - {if stuff "a b"} = the stuff has all of a and b (game/interaction/eIA_If.cpp:331-345)
//   - {call} keeps the event's source stuff, so jam_cur can test it
//     (game/interaction/eIA_Generic.cpp:195-205, eInteractionInfo.cpp:221-223)
//   - only stuffs with the tag "weapon" are bound (ammo files such as
//     ammo/mgun.ammo carry a class word in their name but never reach the hand)
//   Not read: macros (define calls) that might expand to {tag}; the stuff files
//   of the vanilla paks (those guns get the key "other").
//
// OUTPUT
//   Deterministic: same input files, same bytes. CRLF line ends, ASCII only.
//   Exit 0 ok, 1 --check found a difference, 2 error (nothing written).
// =============================================================================
'use strict';
const fs = require('fs');
const path = require('path');

// ---- arguments --------------------------------------------------------------
function parseArgs(argv) {
  const a = { mod: null, out: null, check: false, list: false };
  for (let i = 0; i < argv.length; i++) {
    const k = argv[i];
    if (k === '--mod') a.mod = argv[++i];
    else if (k === '--out') a.out = argv[++i];
    else if (k === '--check') a.check = true;
    else if (k === '--list') a.list = true;
    else if (k === '-h' || k === '--help') { a.help = true; }
    else die('unknown argument: ' + k);
  }
  return a;
}
function die(msg) { process.stderr.write('jam-models-gen: ' + msg + '\n'); process.exit(2); }

// ---- the link_weapon class branches of human.inc, in their order -------------
// (first branch whose stuff tag matches wins; jam = the branch adds "jammable")
const CLASS_BRANCHES = [
  { tag: 'pistol',        jam: true  },
  { tag: 'smg',           jam: true  },
  { tag: 'rifle',         jam: true  },
  { tag: 'ptr',           jam: false },
  { tag: 'sniper',        jam: true  },
  { tag: 'shotgun',       jam: true  },
  { tag: 'm12_shotgun',   jam: true  },
  { tag: 'mgun',          jam: true  },
  { tag: 'flame_thrower', jam: false },
];

// keys the hand-written script uses after "jam_" / "cur_"; a model key must not clash
const RESERVED_KEYS = new Set(['other', 'held', 'some', 'count', 'ticking', 'free', 'anim',
  'enable', 'fix', 'modifiers_menu', 'mark', 'unmark', 'need', 'step', 'tick', 'tick_arm',
  'recheck', 'start', 'ani_stop', 'cur', 'held_find', 'some_find', 'work_fx']);

// ---- a small SDL tokenizer: strings, braces, words; ";" comments skipped ------
function tokenize(text) {
  const out = [];
  let i = 0;
  const n = text.length;
  while (i < n) {
    const c = text[i];
    if (c === ';') { while (i < n && text[i] !== '\n') i++; continue; }
    if (c === '"') {
      let j = i + 1;
      while (j < n && text[j] !== '"') j++;
      out.push({ k: 'S', v: text.slice(i + 1, j) });
      i = j + 1; continue;
    }
    if (c === '{' || c === '}' || c === '(' || c === ')') { out.push({ k: c }); i++; continue; }
    if (/\s/.test(c)) { i++; continue; }
    let j = i;
    while (j < n && !/[\s{}()";]/.test(text[j])) j++;
    out.push({ k: 'W', v: text.slice(i, j) });
    i = j;
  }
  return out;
}

// returns { from: "base tags" | null, tagOps: [ {clear, strings[]} ... ] }
function readStuffFile(text) {
  const t = tokenize(text);
  let depth = 0, from = null, first = true;
  const tagOps = [];
  for (let i = 0; i < t.length; i++) {
    const tok = t[i];
    if (tok.k === '{') {
      depth++;
      const next = t[i + 1];
      if (depth === 1 && first) {
        first = false;
        if (next && next.k === 'W' && next.v.toLowerCase() === 'from' && t[i + 2] && t[i + 2].k === 'S') from = t[i + 2].v;
      } else if (depth === 2 && next && next.k === 'W' && next.v.toLowerCase() === 'tag') {
        const op = { clear: false, strings: [] };
        let j = i + 2;
        if (t[j] && t[j].k === 'W' && t[j].v.toLowerCase() === 'clear') { op.clear = true; j++; }
        while (t[j] && t[j].k === 'S') { op.strings.push(t[j].v); j++; }
        tagOps.push(op);
      }
    } else if (tok.k === '}') depth--;
  }
  return { from, tagOps };
}

// eTags::Read + Apply: one string = split on spaces, several = each whole; "-x" removes
function applyTagOps(set, ops) {
  for (const op of ops) {
    if (op.clear) set.clear();
    const names = op.strings.length === 1 ? op.strings[0].split(' ').filter(Boolean) : op.strings;
    for (const name of names) {
      if (!name) continue;
      if (name[0] === '-') set.delete(name.slice(1)); else set.add(name);
    }
  }
}

// ---- list the stuff files like LoadStuff (no .presets, no .fsm) --------------
function listStuffFiles(root) {
  const files = [];
  (function walk(dir) {
    const names = fs.readdirSync(dir).sort();
    for (const name of names) {
      const full = path.join(dir, name);
      const st = fs.statSync(full);
      if (st.isDirectory()) { walk(full); continue; }
      if (name === '.presets' || name.toLowerCase().endsWith('.fsm')) continue;
      files.push(full);
    }
  })(root);
  return files;
}

function build(modDir) {
  const root = path.join(modDir, 'resource', 'set', 'stuff');
  if (!fs.existsSync(root)) die('no stuff folder: ' + root);
  const files = listStuffFiles(root);
  const stuffs = files.map(f => {
    const name = path.basename(f);
    const rel = path.relative(root, f).split(path.sep).join('/');
    const tokens = name.split('.').filter(Boolean);
    const parsed = readStuffFile(fs.readFileSync(f, 'latin1'));
    return { name, rel, tokens, from: parsed.from, tagOps: parsed.tagOps, extra: null, all: null, warn: [] };
  });
  // the engine skips a second file whose name tags equal an earlier one (ReadStuff -> FindStuff)
  const seen = new Map();
  for (const s of stuffs) {
    const key = s.tokens.join(' ');
    if (seen.has(key)) s.dupOf = seen.get(key); else seen.set(key, s);
  }
  const live = stuffs.filter(s => !s.dupOf);
  function findBase(baseText) {
    const want = baseText.split(' ').filter(Boolean);
    const hits = live.filter(s => want.every(w => s.tokens.includes(w)));
    return hits;
  }
  function resolve(s, stack) {
    if (s.extra) return s.extra;
    if (stack.includes(s)) { s.warn.push('from-loop'); s.extra = new Set(); return s.extra; }
    let extra = new Set();
    if (s.from) {
      const hits = findBase(s.from);
      if (hits.length === 0) s.warn.push('base not in mod stuff: "' + s.from + '"');
      else {
        if (hits.length > 1) s.warn.push('base "' + s.from + '" matches ' + hits.length + ' files, first taken');
        extra = new Set(resolve(hits[0], stack.concat([s])));
      }
    }
    applyTagOps(extra, s.tagOps);
    s.extra = extra;
    return extra;
  }
  for (const s of live) {
    resolve(s, []);
    s.all = new Set([...s.tokens, ...s.extra]);
  }
  // class by the link_weapon branch order; patterns are not items; ammo files
  // (e.g. ammo/mgun.ammo has the name tag "mgun") never reach the hand: a weapon
  // carries the tag "weapon" from its pattern
  const jammable = [];
  for (const s of live) {
    if (s.tokens.includes('pattern')) continue;
    if (!s.all.has('weapon')) continue;
    const branch = CLASS_BRANCHES.find(b => s.all.has(b.tag));
    if (branch && branch.jam) { s.cls = branch.tag; jammable.push(s); }
  }
  // one entry per model: test = all own file-name tags; key = sanitized
  const entries = jammable.map(s => ({
    test: s.tokens.slice(),
    key: s.tokens.join('_').toLowerCase().replace(/[^a-z0-9_]/g, '_'),
    stuff: s,
  }));
  // clashes
  const byKey = new Map();
  for (const e of entries) {
    if (RESERVED_KEYS.has(e.key)) die('model key "' + e.key + '" (' + e.stuff.rel + ') clashes with a reserved script tag');
    if (byKey.has(e.key)) die('two models give the key "' + e.key + '": ' + byKey.get(e.key).stuff.rel + ', ' + e.stuff.rel);
    byKey.set(e.key, e);
  }
  // most specific first: fewest jammable stuffs matched by the test, then more test tags, then key
  const matches = (e, s) => e.test.every(t => s.all.has(t));
  for (const e of entries) e.hits = jammable.filter(s => matches(e, s)).length;
  entries.sort((a, b) => (a.hits - b.hits) || (b.test.length - a.test.length) || (a.key < b.key ? -1 : a.key > b.key ? 1 : 0));
  // proof: for every model the first matching entry is its own
  for (const s of jammable) {
    const first = entries.find(e => matches(e, s));
    if (!first || first.stuff !== s) die('chain order fails for ' + s.rel + ' (first match: ' + (first ? first.stuff.rel : 'none') + ')');
  }
  const warnings = [];
  for (const s of stuffs) {
    if (s.dupOf) warnings.push(s.rel + ': same name tags as ' + s.dupOf.rel + ' (engine reads only one)');
    for (const w of s.warn) if (jammable.includes(s) || /from-loop/.test(w)) warnings.push(s.rel + ': ' + w);
  }
  return { entries, warnings, fileCount: files.length };
}

// ---- writing the include ------------------------------------------------------
function render(entries, fileCount) {
  const L = [];
  const T = '\t';
  const counts = {};
  for (const e of entries) counts[e.stuff.cls] = (counts[e.stuff.cls] || 0) + 1;
  const countLine = Object.keys(counts).sort().map(k => k + ' ' + counts[k]).join(', ');
  L.push(T + '; =============================================================================');
  L.push(T + '; human_jam_models.inc - jamweapon-20261128: GENERATED, do not edit by hand');
  L.push(T + '; =============================================================================');
  L.push(T + '; Made by:   E:\\RobZ Realism\\notes\\tools\\jam-models-gen.js');
  L.push(T + ';            from resource\\set\\stuff (' + fileCount + ' files read)');
  L.push(T + '; Run again: when a hand weapon (pistol, smg, rifle, sniper, shotgun, mgun)');
  L.push(T + ';            is added, renamed or removed, or its from / tag lines change.');
  L.push(T + '; Included:  from human.inc, inside the human entity block, next to the jam handlers.');
  L.push(T + '; Models:    ' + entries.length + ' bound (' + countLine + '), plus "other" for any');
  L.push(T + ';            jammable gun not in this list (vanilla-only or another mod).');
  L.push(T + '; Tags:      cur_<model> = this model is in hand now; jam_<model> = it is jammed.');
  L.push(T + '; Order:     most specific test first, so a gun never takes another model\'s key.');
  L.push(T + '; =============================================================================');
  L.push('');

  const allCur = entries.map(e => 'cur_' + e.key).concat(['cur_other']);
  L.push(T + '; jam_cur: which model is in hand (called from link_weapon; call keeps the event stuff)');
  L.push(T + '{on "jam_cur"');
  for (let i = 0; i < allCur.length; i += 10) L.push(T + T + '{tags remove "' + allCur.slice(i, i + 10).join(' ') + '"}');
  L.push(T + T + '{if tagged "jammable"');
  entries.forEach((e, i) => {
    L.push(T + T + T + (i === 0 ? '{if ' : 'else ') + 'stuff "' + e.test.join(' ') + '"');
    L.push(T + T + T + '{tags add "cur_' + e.key + '"}');
  });
  L.push(T + T + T + 'else');
  L.push(T + T + T + '{tags add "cur_other"}');
  L.push(T + T + T + '}');
  L.push(T + T + '}');
  L.push(T + '}');
  L.push('');

  const keys = entries.map(e => e.key).concat(['other']);
  function chain(name, comment, body) {
    L.push(T + '; ' + name + ': ' + comment);
    L.push(T + '{on "' + name + '"');
    keys.forEach((k, i) => {
      L.push(T + T + (i === 0 ? '{if ' : 'else ') + body(k));
    });
    L.push(T + T + '}');
    L.push(T + '}');
    L.push('');
  }
  chain('jam_held_find', 'adds jam_held when the model in hand is jammed',
    k => 'tagged "cur_' + k + '" {if tagged "jam_' + k + '" {tags add "jam_held"}}');
  chain('jam_mark', 'the model in hand is now jammed',
    k => 'tagged "cur_' + k + '" {tags add "jam_' + k + '"}');
  chain('jam_unmark', 'the model in hand is cleared',
    k => 'tagged "cur_' + k + '" {tags remove "jam_' + k + '"}');
  chain('jam_some_find', 'adds jam_some while any model is still jammed (keeps the tick alive)',
    k => 'tagged "jam_' + k + '" {tags add "jam_some"}');
  L.push(T + '; end of human_jam_models.inc');
  const text = L.join('\r\n') + '\r\n';
  if (/[^\x09\x0a\x0d\x20-\x7e]/.test(text)) die('output is not plain ASCII (a stuff file name has other bytes)');
  return text;
}

// ---- main -------------------------------------------------------------------------
function main() {
  const a = parseArgs(process.argv.slice(2));
  if (a.help) { process.stdout.write(fs.readFileSync(__filename, 'utf8').split('\n').slice(1).filter((l, i, all) => i < all.findIndex(x => x.startsWith("'use strict'"))).join('\n') + '\n'); return; }
  if (!a.mod || !a.out) die('need --mod <mod folder> and --out <file> (see --help)');
  const { entries, warnings, fileCount } = build(a.mod);
  const text = render(entries, fileCount);
  for (const w of warnings) process.stderr.write('warn: ' + w + '\n');
  if (a.list) for (const e of entries) process.stdout.write(e.key.padEnd(28) + ' ' + ('"' + e.test.join(' ') + '"').padEnd(30) + ' ' + e.stuff.cls.padEnd(12) + ' ' + e.stuff.rel + '\n');
  if (a.check) {
    const old = fs.existsSync(a.out) ? fs.readFileSync(a.out, 'latin1') : null;
    if (old === text) { process.stdout.write('up to date: ' + a.out + ' (' + entries.length + ' models)\n'); return; }
    process.stdout.write('OUT OF DATE: ' + a.out + ' - run without --check\n');
    process.exit(1);
  }
  fs.writeFileSync(a.out, text, 'latin1');
  process.stdout.write('wrote ' + a.out + ': ' + entries.length + ' models + "other", ' + text.length + ' bytes\n');
}
main();

// as64twin.js - RobZ Realism: the AS64+ (Enhanced) copies of root files, robz realism mod 1.31.0/as64/resource/...
// =================================================================================================================
// Owner, 2026-12: "The new keys added for the 1.3.0 update to all entities need be under duplicate .def under as64
// folder of the mod following the same directory path. Not a 'mod' modifier."
//
// The root file holds what every game reads and no (mod "as64_enhanced" ...) list. The as64 copy is the same file with
// the AS64+ keys written plainly. AS64+ mounts <mod>/as64/ over <mod>/ and takes the copy INSTEAD of the root file.
// The two files are equal except at numbered places, each marked by the comment word "as64-keys N" in both files.
//
//   node as64twin.js --migrate --list <files.txt> [--write | --out <dir>]   once: split the gated files into the pairs
//   node as64twin.js --sync    [--write | --out <dir>]    after an edit of a root file: build the copy again from the
//                                                         root text, keeping the copy's own as64-keys places
//   node as64twin.js --check   [--full]                   exit 1 when a pair differs outside the places (run by deploy)
//                              --full also reads the root trees that may hold a gate or a drive key (entity/-vehicle,
//                              properties, set) and reports any that is left there
//   node as64twin.js --gate    [--write | --out <dir>]    put the as64-keys places of the copies behind a condition, so
//                                                         that AS64 before 1.3.0 reads there what the root file says
//   options: --src <loose mod folder>, --only <text in the path>
// Owner, 2026-12-24: "how do I not break stable as64 while keeping that functionality key". AS64 1.2.31 mounts the as64
// folder too, but ends on the drive keys. The list (mod "as64_enhanced" ...) is read by AS64 1.3.0 in Enhanced alone, so in
// the copies (never in a root file) each place is: (mod "as64_enhanced" <AS64+ text>) (mod not "as64_enhanced" <root text>).
// Stopgap until AS64 1.3.0 or later is the stable release: N-930, as2 todo/launcher-and-release/robz-condition-goes-when-1-3-0-is-stable.md.
// --check proves for each pair that a reader without the word gets the root file's text.
// Owner, 2026-12-24: "They should be remembered by a save": a save names a script timer by the number of its line over all scripts of
// set/interaction_entity, so 1.2.31 and 1.3.0 must count the same lines there. A place of those files that 1.3.0 skips is marked
// "as64-keys N late:" in the copy, one line with no text; its root text stands in the as64 copy of robz_late.inc, the last script file.
// Without --write and --out nothing is written. Bytes are kept (latin1 round trip, each line's own line end).
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const DAY = process.env.TWIN_DAY || '2026-12-22', MARK = 'as64-keys', GATE = 'as64_enhanced';
const ARGS = ['dpower', 'dmass', 'drolling', 'dgears', 'dbrake'];           // include parameters that only feed AS64+ keys
const ONLY_ENH = ['Power', 'DriveClass', 'DriveMass', 'DriveGears', 'DriveRearGears', 'DriveBrakeTime', 'RollingResistance', 'DriveTerrain', 'Drive',
  'DriveEfficiency', 'TorquePeak', 'TorqueDrop', 'Grip', 'EngineBrake', 'GearInertia', 'ShiftTime', 'ShiftPull',
  'ReleaseBrake', 'IdleBrake', 'CoastTime', 'ReverseDelay', 'TurnBrake', 'TurnDrag', 'LateralGrip', 'DriverLossDelay',
  'TowBrake', 'TowRolling', 'BrakeRise', 'PullRise', 'DriveShift', 'DriveDwell', 'DriveIdle', 'DriveWait',
  'DriveHandover', 'DriveControl', 'DriveKind', 'DriveHull'];
const FULL_RE = new RegExp(`${GATE}|\\{\\s*(?:${ONLY_ENH.join("|")})\\b|\\b(?:dpower|drolling|dgears|dbrake)\\(`, "i");   // --full: quick test before the lexer
const HEAD = rel => `; ${MARK} copy: read by AS64+ (Enhanced) instead of resource/${rel}. Edit the root file, then run build/as64twin/as64twin.js --sync --write; edit here only the places marked "${MARK} N"`;

// ---- lexer (engine rules, gem/io/eSDLParser.cpp): ";" comment to the line end, "..." string with backslash escapes
function lex(s) {
  const o = []; let i = 0, line = 1; const n = s.length;
  while (i < n) {
    const c = s[i];
    if (c === '\n') { line++; i++; continue; }
    if (c === ' ' || c === '\t' || c === '\r' || c === '=') { i++; continue; }
    if (c === ';') { while (i < n && s[i] !== '\n' && s[i] !== '\r') i++; continue; }
    const a = i;
    if (c === '"') { i++; while (i < n && s[i] !== '"' && s[i] !== '\n' && s[i] !== '\r') i += s[i] === '\\' ? 2 : 1; if (s[i] === '"') i++; }
    else if ('(){}'.includes(c)) i++;
    else while (i < n && !' \t\r\n=;"(){}'.includes(s[i])) i++;
    o.push({ t: s.slice(a, i), a, b: i, line });
  }
  return o;
}
function balance(s) {                                                       // (), {} nest rightly over the whole file
  const st = []; for (const k of lex(s)) { if (k.t === '(' || k.t === '{') st.push(k); else if (k.t === ')' || k.t === '}') { const o = st.pop(); if (!o || (o.t === '(') !== (k.t === ')')) return `line ${k.line}: ${k.t} without its opener`; } }
  return st.length ? `line ${st[0].line}: ${st[0].t} not closed` : '';
}
function gates(s) {                                                         // [{a,b (whole list), ba,bb (body), not, line}]
  const k = lex(s), out = [];
  for (let i = 0; i < k.length; i++) if (k[i].t === '(' && k[i + 1] && k[i + 1].t === 'mod') {
    const not = k[i + 2].t === 'not', nm = k[i + (not ? 3 : 2)];
    if (nm.t !== `"${GATE}"`) continue;
    let d = 1, j = i + 1; for (; j < k.length && d; j++) d += k[j].t === '(' ? 1 : k[j].t === ')' ? -1 : 0;
    if (d) throw new Error('gate not closed, line ' + k[i].line);
    out.push({ a: k[i].a, b: k[j - 1].b, ba: nm.b, bb: k[j - 1].a, not, line: k[i].line });
  }
  return out;
}
// what a mode reads: the token stream with the as64_enhanced lists resolved
function view(s, enhanced) { let r = '', p = 0; for (const g of gates(s)) { r += s.slice(p, g.a) + ' '; if (g.not !== enhanced) r += s.slice(g.ba, g.bb) + '\n'; p = g.b; } return lex(r + s.slice(p)).map(k => k.t); }
const same = (a, b) => a.length === b.length && a.every((x, i) => x === b[i]);

// ---- places
const lineOf = (s, a, b) => { const l = s.lastIndexOf('\n', a - 1) + 1; let e = s.indexOf('\n', b); if (e < 0) e = s.length; else if (s[e - 1] === '\r') e--; return [l, e]; };
const flat = s => lex(s).map(k => k.t).join(' ').replace(/([({]) /g, '$1').replace(/ ([)}])/g, '$1');
const argRe = names => new RegExp('[ \\t]+(?:' + names.join('|') + ')\\([^()]*\\)', 'g');
function migrate(s, rel, inc) {
  const eol = /\r\n/.test(s) ? '\r\n' : '\n'; let root = '', copy = '', p = 0, n = 0;
  const put = (a, b, r, c) => { root += s.slice(p, a) + r; copy += s.slice(p, a) + c; p = b; };
  const pl = [];
  for (const g of gates(s)) {
    const [l, e] = lineOf(s, g.a, g.b), ind = s.slice(l, g.a), tail = s.slice(g.b, e);
    if (ind.trim() || (tail.trim() && !/^\s*;/.test(tail))) throw new Error(`${rel}:${g.line}: other data on the gate's line; split by hand`);
    n++; const body = s.slice(g.ba, g.bb), one = !/\n/.test(body), old = `was (mod ${g.not ? 'not ' : ''}"${GATE}" ${flat(body)})`;
    const tc = tail.trim().replace(/^;\s*/, '');
    const plain = why => one ? `${ind}${body.trim()}\t; ${MARK} ${n}: ${DAY} ${why}${tc ? ' | ' + tc : ''}`
      : `${ind}; ${MARK} ${n} begin: ${DAY} ${why}${body.slice(0, body.indexOf('\n')).trim() ? ' | ' + body.slice(0, body.indexOf('\n')).trim().replace(/^;\s*/, '') : ''}${eol}` +
        `${body.slice(body.indexOf('\n') + 1).replace(/[ \t]+$/, '').replace(/\r?\n$/, '')}${eol}${ind}; ${MARK} ${n} end${tc ? ' | ' + tc : ''}`;
    if (g.not) put(l, e, plain('not in the as64 copy (AS64+ does not read it); was in (mod not "' + GATE + '" ...)'), `${ind}; ${MARK} ${n}: ${DAY} left out for AS64+; ${old}`);
    else put(l, e, `${ind}; ${MARK} ${n}: ${DAY} AS64+ only, now in the as64 copy of this file; ${old}`, plain('AS64+ only, not in the root file; was in (mod "' + GATE + '" ...)'));
    pl.push({ line: g.line, kind: g.not ? 'not' : 'keys', old: flat(s.slice(g.a, g.b)) });
  }
  if (inc) for (const k of lex(s)) if (k.t === `"${inc.file}"`) {           // include line with the AS64+ parameters
    const [l, e] = lineOf(s, k.a, k.b), ln = s.slice(l, e), ci = ln.indexOf(';'), dat = ci < 0 ? ln : ln.slice(0, ci), com = ci < 0 ? '' : ln.slice(ci + 1).trim();
    const cut = dat.match(argRe(inc.args)); if (!cut) continue; n++;
    const c = com ? ' | ' + com : '', d = dat.replace(/[ \t]+$/, '');
    put(l, e, `${d.replace(argRe(inc.args), '')}\t; ${MARK} ${n} args: ${DAY} AS64+ only, now in the as64 copy of this file; was${cut.join('')}${c}`, `${d}\t; ${MARK} ${n} args: ${DAY} ${inc.args.join(', ')} are not in the root file${c}`);
    pl.push({ line: k.line, kind: 'args', old: cut.join('').trim() });
  }
  root += s.slice(p); copy += s.slice(p);
  return { root, copy: gate(root, head(copy, rel, eol), rel), places: pl };
}
const BOM = '\xEF\xBB\xBF';
const head = (s, rel, eol) => (s.startsWith(BOM) ? BOM + HEAD(rel) + eol + s.slice(3) : HEAD(rel) + eol + s);
const unhead = s => { const b = s.startsWith(BOM) ? BOM : '', t = s.slice(b.length); return t.startsWith(`; ${MARK} copy:`) ? b + t.slice(t.indexOf('\n') + 1) : null; };
// text -> [plain, place, plain, ...]; a place is one marked line, or "N begin" .. "N end"
function split(s) {
  const L = s.split(/(?<=\n)/), out = ['']; const pl = [];
  for (let i = 0; i < L.length; i++) {
    const m = new RegExp(`; ${MARK} (\\d+)( begin| args| late)?:`).exec(L[i]);
    if (!m) { out[out.length - 1] += L[i]; continue; }
    let t = L[i]; if (m[2] === ' begin') { const end = new RegExp(`; ${MARK} ${m[1]} end`); do { if (++i >= L.length) throw new Error(`place ${m[1]}: no end line`); t += L[i]; } while (!end.test(L[i])); }
    pl.push({ n: +m[1], kind: m[2] === ' args' ? 'args' : m[2] === ' late' ? 'late' : 'keys', t }); out.push('');
  }
  return { plain: out, pl };
}
const data = t => t.split(/(?<=\n)/).filter(l => l.replace(/;.*/s, '').trim()).join('');
// a place of a copy, with its text and the root's text behind the condition; the root's part is written anew each time
function gatePlace(c, r, eol) {
  if (c.kind === 'args' || c.kind === 'late') return c.t;                                          // more include parameters: older readers never use them
  const own = gates(c.t), enh = own.length ? own.filter(g => !g.not).map(g => c.t.slice(g.ba, g.bb)).join('') : c.t;
  const rows = data(enh), old = data(r.t); if (!rows.trim() && !old.trim()) return c.t;
  const L = c.t.split(/(?<=\n)/), ind = /^[ \t]*/.exec(L[0])[0], bare = x => x.replace(/^[ \t]*\r?\n/, '').replace(/[ \t]*(\r?\n)?[ \t]*$/, '');
  const list = (not, x) => /\n/.test(bare(x)) ? `${ind}(mod ${not}"${GATE}"${eol}${bare(x)}${eol}${ind})${eol}` : null;
  const one = L.length === 1 && !old.trim();                                  // {keys}\t; as64-keys N: ...  ->  (mod "as64_enhanced" {keys})\t; ...
  if (one) { const ci = c.t.indexOf(`; ${MARK} `), body = (own.length ? enh : c.t.slice(0, ci)).trim(); return `${ind}(mod "${GATE}" ${body})\t${c.t.slice(ci)}`; }
  const m = L.length === 1 ? c.t.slice(c.t.indexOf(`; ${MARK} `)).replace(new RegExp(`^; ${MARK} (\\d+):`), `; ${MARK} $1 begin:`) : L[0].slice(ind.length);
  const end = L.length === 1 ? `; ${MARK} ${c.n} end${/\r?\n$/.exec(c.t) || ''}` : L[L.length - 1].slice(/^[ \t]*/.exec(L[L.length - 1])[0].length);
  const wrap = (not, x) => !x.trim() ? '' : list(not, x) || `${ind}(mod ${not}"${GATE}" ${bare(x).trim()}${/;/.test(bare(x)) ? eol + ind : ''})${eol}`;
  return `${ind}${m.replace(/\r?\n$/, '')}${eol}${wrap('', rows)}${wrap('not ', old)}${ind}${end}`;
}
function gate(root, copy, rel) {
  const eol = /\r\n/.test(root) ? '\r\n' : '\n', a = split(root), b = split(unhead(copy)); let o = b.plain[0];
  b.pl.forEach((x, i) => { o += gatePlace(x, a.pl[i], eol) + b.plain[i + 1]; });
  return head(o, rel, eol);
}
const bareArgs = v => v.join('\x01').replace(new RegExp('\x01(?:' + ARGS.join('|') + ')\x01\\(\x01[^()]*\\)', 'g'), '').split('\x01');
// a "late" place: the root text without it, and '' or the text that robz_late.inc must hold for AS64 before 1.3.0
const LATE = 'set/interaction_entity/robz_late.inc'; let lateText = null;     // lateText: what AS64 before 1.3.0 reads in the as64 copy of LATE
const noLate = (a, b) => a.plain.map((x, i) => x + (a.pl[i] && b.pl[i].kind !== 'late' ? a.pl[i].t : '')).join('');
const holds = (all, part) => { for (let i = 0; i + part.length <= all.length; i++) if (part.every((x, k) => all[i + k] === x)) return true; return false; };
const olderReadsRoot = (root, copy, a, b) => same(bareArgs(view(copy, false)), bareArgs(view(noLate(a, b), false)));
const argsBare = t => flat(t.replace(/;.*/, '').replace(argRe(ARGS), ''));
function compare(root, copy) {                                              // '' or why the pair is out of step
  const c = unhead(copy); if (c === null) return 'the as64 copy has no header line';
  const a = split(root), b = split(c);
  const kd = x => x.n + (x.kind === 'late' ? 'keys' : x.kind);
  if (a.pl.map(kd).join() !== b.pl.map(kd).join()) return `places differ: root [${a.pl.map(x => x.n)}] copy [${b.pl.map(x => x.n)}]`;
  if (!a.pl.length) return 'no as64-keys place: the copy is not needed';
  let ln = 1;
  for (let i = 0; i < a.plain.length; i++) {
    if (a.plain[i] !== b.plain[i]) { const x = a.plain[i].split('\n'), y = b.plain[i].split('\n'); let k = 0; while (x[k] === y[k]) k++; return `text differs outside the places, root line ${ln + k}`; }
    ln += a.plain[i].split('\n').length - 1; if (a.pl[i]) { if (a.pl[i].kind === 'args' && argsBare(a.pl[i].t) !== argsBare(b.pl[i].t)) return `include line ${ln} differs in other parameters`; ln += a.pl[i].t.split('\n').length - 1; }
  }
  for (const [i, x] of b.pl.entries()) if (x.kind === 'late') {
    if (data(x.t).trim()) return `place ${x.n} is "late" and must hold no text`;
    if (lateText && !holds(lateText, view(a.pl[i].t, false))) return `place ${x.n}: its root text is not in the as64 copy of ${LATE}`;
  }
  return balance(root) || balance(copy) || (olderReadsRoot(root, copy, a, b) ? '' : 'AS64 before 1.3.0 would not read the root text at a place: run --gate --write');
}
function sync(root, copy, rel) {
  const eol = /\r\n/.test(root) ? '\r\n' : '\n', a = split(root), b = split(unhead(copy) === null ? copy : unhead(copy)), by = new Map(b.pl.map(x => [x.n, x]));
  if (a.pl.length !== b.pl.length || a.pl.some(x => !by.has(x.n))) throw new Error('places differ; a marked line was added or lost, fix by hand');
  let o = a.plain[0];
  a.pl.forEach((x, i) => { let t = by.get(x.n).t;
    if (x.kind === 'args' && argsBare(x.t) !== argsBare(t)) { const add = (t.replace(/;.*/s, '').match(argRe(ARGS)) || []).filter(v => !x.t.replace(/;.*/s, '').includes(v)), ci = x.t.indexOf(';'), d = x.t.slice(0, ci), q = d.lastIndexOf(')'); t = d.slice(0, q) + add.join('') + d.slice(q) + t.slice(t.indexOf(';')); }
    o += t + a.plain[i + 1]; });
  return gate(root, head(o, rel, eol), rel);
}
// proof of a migrated pair against the file it came from
function prove(old, r, inc) {
  const bad = []; const strip = v => inc ? v.join('\x01').replace(new RegExp('\x01(?:' + inc.args.join('|') + ')\x01\\(\x01[^()]*\\)', 'g'), '').split('\x01') : v;
  if (gates(r.root).length) bad.push('a gate is left');
  if (!same(view(r.copy, true), view(old, true))) bad.push('copy differs from what Enhanced reads now');
  if (!same(view(r.root, false), strip(view(old, false)))) bad.push('root differs from what vanilla and Classic read now');
  for (const [w, s] of [['root', r.root], ['copy', r.copy]]) if (balance(s)) bad.push(w + ' ' + balance(s));
  const c = compare(r.root, r.copy); if (c) bad.push('pair: ' + c);
  let y = ''; try { y = sync(r.root, r.copy, r.rel); } catch (e) { bad.push(e.message); } if (y !== r.copy) bad.push('sync does not give the same copy');
  return bad;
}
const INCS = { 'moto.inc': ARGS.filter(x => x !== 'dmass'), 'churchill_mk_vii.inc': ARGS };   // moto.inc reads dmass in every mode ({mass %dmass})
const incOf = s => { for (const f in INCS) if (new RegExp(`\\(include "${f.replace(/\./g, '\\.')}"[^;\\n]*\\bdpower\\(`).test(s)) return { file: f, args: INCS[f] }; return null; };
module.exports = { lex, balance, gates, view, same, migrate, compare, sync, prove, incOf, split, flat, gate, ONLY_ENH, GATE, ARGS };

if (require.main === module) {
  const av = process.argv.slice(2), has = x => av.includes(x), arg = (x, d) => (has(x) ? av[av.indexOf(x) + 1] : d);
  const SRC = path.resolve(arg('--src', path.join(__dirname, '..', '..', 'robz realism mod 1.31.0'))), OUT = arg('--out'), only = arg('--only', '');
  const R = path.join(SRC, 'resource'), A = path.join(SRC, 'as64', 'resource'), rd = f => fs.readFileSync(f, 'latin1');
  const walk = (d, f = []) => { if (fs.existsSync(d)) for (const e of fs.readdirSync(d, { withFileTypes: true })) e.isDirectory() ? walk(path.join(d, e.name), f) : f.push(path.join(d, e.name)); return f; };
  const wr = (top, rel, s) => { if (!OUT && !has('--write')) return; const f = path.join(OUT ? path.join(OUT, path.relative(SRC, top)) : top, rel); fs.mkdirSync(path.dirname(f), { recursive: true }); fs.writeFileSync(f, s, 'latin1'); };
  { const f = path.join(A, LATE); lateText = fs.existsSync(f) ? view(rd(f), false) : []; }
  let bad = 0, n = 0, ch = 0; const err = (r, m) => { bad++; console.log(`AS64TWIN ${r}: ${m}`); };
  if (has('--migrate')) {
    const list = fs.readFileSync(arg('--list'), 'utf8').split(/\r?\n/).map(x => x.split('\t')[0].trim()).filter(x => x && x !== 'path' && x.includes(only)), todo = [];
    for (const rel of list) { const old = rd(path.join(R, rel)), inc = incOf(old);
      if (fs.existsSync(path.join(A, rel))) { err(rel, 'has an as64 copy already'); continue; }
      try { const r = migrate(old, rel, inc); r.rel = rel; const b = r.places.length ? prove(old, r, inc) : ['no gate found']; if (b.length) err(rel, b.join('; ')); else todo.push(r); } catch (e) { err(rel, e.message); } }
    if (!bad || OUT) for (const r of todo) { wr(R, r.rel, r.root); wr(A, r.rel, r.copy); n++; }     // all or nothing in the mod
  } else for (const f of walk(A)) {
    const rel = path.relative(A, f).split(path.sep).join('/'), rf = path.join(R, rel); if (!rel.includes(only) || !rd(f).includes(MARK)) continue; n++;
    if (!fs.existsSync(rf)) { err(rel, 'the root file is gone'); continue; }
    try { if (has('--gate')) { const o = rd(f), s = gate(rd(rf), o, rel), c = compare(rd(rf), s); if (c) err(rel, c); else if (!same(view(o, true), view(s, true))) err(rel, 'AS64 1.3.0 would read other text'); else if (gate(rd(rf), s, rel) !== s) err(rel, 'a second --gate changes the text'); else if (s !== o) { ch++; wr(A, rel, s); } } else if (has('--sync')) { const o = rd(f), s = sync(rd(rf), o, rel), c = compare(rd(rf), s); if (c) err(rel, c); else if (s !== o) { ch++; console.log('changed ' + rel); wr(A, rel, s); } } else { const c = compare(rd(rf), rd(f)); if (c) err(rel, c); } } catch (e) { err(rel, e.message); }
  }
  if (has('--full')) for (const top of ['entity/-vehicle', 'properties', 'set']) for (const f of walk(path.join(R, top))) if (/\.(def|inc|ext|set)$/i.test(f)) {
    const s = rd(f); if (!FULL_RE.test(s)) continue; const rel = path.relative(R, f).split(path.sep).join('/'), k = lex(s);
    if (k.some((x, i) => x.t === `"${GATE}"` || (x.t === '{' && k[i + 1] && ONLY_ENH.some(e => e.toLowerCase() === k[i + 1].t.toLowerCase())) || (/^(dpower|drolling|dgears|dbrake)$/.test(x.t) && k[i + 1] && k[i + 1].t === '('))) err(rel, 'an AS64+ gate or key is in the root file');
  }
  console.log(`${n} pair(s), ${ch} changed, ${bad} fault(s)${OUT ? ', written to ' + OUT : has('--write') ? ', written' : ', nothing written'}`); process.exitCode = bad ? 1 : 0;
}

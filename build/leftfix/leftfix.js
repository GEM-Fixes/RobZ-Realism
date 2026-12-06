#!/usr/bin/env node
// =====================================================================================================================
// leftfix.js : the items job sortfix left for the owner (job leftfix, 2026-12-05)
// Owner 2026-12-05: "Do all suggested. Fix the ones you left unchanged as you think best."
// Records: E:/arsenal-tmp/wave23/leftfix.records.md (what was chosen per item and why, game checks).
//
// What it does (paths under robz realism mod 1.31.0/resource/)
//   A1 set/multiplayer/units/ger_ss/vehicles_44.set: the 4 SS MG 42 tripod and ZB 53 sequence cards cp(10) -> cp(5),
//      as every other MG 42 / MG 34 tripod card (points(5)) and the zb53_stan / mg42_lafette extra cards (cp(5)).
//   A2 entity/-vehicle/tank_heavy/x/sdkfz182b_xx/sdkfz182b_xx.def: wreck volume "mantlet" had no thickness (0 mm);
//      now 117.4 on all sides = the live sdkfz182b ("armor_mantlet" t(117.4), one armour area, all sides).
//   A3 set/multiplayer/units/soldiers.set: card mp/eng/eng_elite_tankcommander (no breed file, named by nothing)
//      turned into a comment.
//   A4 entity/-vehicle/btr/t20/t20_fin.def: (mod "mp" {item "tow_rope" 1}) turned into comments: no item def named
//      tow_rope exists (mod or base game) and no other tractor carries a tow item.
//   B5 map/single/0x_*-skirmish/02b_*/0.mi (5 missions): the {"task" {name "all_flags"} {state fail}} action has no
//      task of that name (base missions the same): action turned into comments, the sound action stays.
//   B7 entity/-vehicle/btr|car np_sdkfz251_* models (10 .mdl): bone pivot_back added under basis, 58.4472 units
//      (2.92 m, the base game Sd.Kfz. 251 pivot_front to pivot_back distance) behind pivot_front at its height.
//   B8 set/interaction_terrain/effects/*.inc: branches else stuff "mortar_ab_light" / "(big )mortar_smoke" and their
//      spawn lines turned into comments: no stuff in the mod or the base game carries either tag (dead branches).
//   B9 car/3ro/3ro.def {base "doorback"}, tank_medium/m4a1_76w(_eng) {base "open_driver"}: the models have no such
//      sequence; the base token is taken off the line and kept in the line comment.
//
// Usage:   node leftfix.js            apply
//          node leftfix.js --check    report only, writes nothing
// Rules:   latin1 in and out, each line keeps its own line end, every anchor must match exactly once, an edit already
//          applied is skipped, live brace balance and line end mix compared before and after. Nothing deleted.
// =====================================================================================================================
'use strict';
const fs = require('fs');

const RES   = 'E:/RobZ Realism/robz realism mod 1.31.0/resource/';
const CHECK = process.argv.includes('--check');
const TAG   = 'job leftfix';
const OWNER = '2026-12-05 owner: "Do all suggested. Fix the ones you left unchanged as you think best." (' + TAG + ')';

// ---- text helpers ---------------------------------------------------------------------------------------------------
function splitLines(t) {                       // [{body, eol}]
  const out = [];
  let i = 0;
  while (i < t.length) {
    const j = t.indexOf('\n', i);
    if (j < 0) { out.push({ body: t.slice(i), eol: '' }); break; }
    const cr = j > i && t[j - 1] === '\r';
    out.push({ body: t.slice(i, cr ? j - 1 : j), eol: cr ? '\r\n' : '\n' });
    i = j + 1;
  }
  return out;
}
const join = (ls) => ls.map((l) => l.body + l.eol).join('');
function liveBraces(t) {                       // open - close outside ; comments and strings
  let n = 0, o = 0, c = 0;
  for (const line of t.split('\n')) {
    let inStr = false;
    for (const ch of line) {
      if (ch === '"') inStr = !inStr;
      else if (!inStr && ch === ';') break;
      else if (!inStr && ch === '{') { o++; n++; }
      else if (!inStr && ch === '}') { c++; n--; }
    }
  }
  return { o, c, n };
}
function eols(t) {
  const crlf = (t.match(/\r\n/g) || []).length;
  return { crlf, lf: (t.match(/\n/g) || []).length - crlf };
}
function fail(msg) { console.error('STOP: ' + msg); process.exit(2); }
function count(text, s) { return text.split(s).length - 1; }

// replace: anchor (exact, once) -> text; skipped when the job tag is already in the file
function replaceOnce(text, label, anchor, repl, done) {
  if (done && text.includes(done)) { console.log('  ' + label + ': already applied, skipped'); return text; }
  const n = count(text, anchor);
  if (n !== 1) fail(label + ': anchor found ' + n + ' times');
  console.log('  ' + label + ': applied');
  return text.replace(anchor, () => repl);
}

// one whole line (exact body) -> commented, with the dated note appended
function commentLine(text, label, body, note) {
  const ls = splitLines(text);
  const hit = ls.filter((l) => l.body === body);
  if (!hit.length && ls.some((l) => l.body.startsWith(';' + body) && l.body.includes(TAG))) {
    console.log('  ' + label + ': already applied, skipped'); return text;
  }
  if (hit.length !== 1) fail(label + ': line found ' + hit.length + ' times');
  hit[0].body = ';' + body + '\t; ' + OWNER + ': ' + note;
  console.log('  ' + label + ': line commented out');
  return join(ls);
}

// a {base "..."} token taken off a boarder line, kept in the line comment
function dropBase(text, label, line, token, note) {
  const fixed = line.replace(' ' + token, '');
  if (fixed === line) fail(label + ': token not in anchor');
  return replaceOnce(text, label + ' ' + token, line, fixed + '\t; ' + OWNER + ': ' + note + ', was ' + token,
    fixed + '\t; ' + OWNER);
}

// ---- A1 -------------------------------------------------------------------------------------------------------------
function a1(t, f) {
  const ls = splitLines(t);
  let n = 0, done = 0;
  for (const l of ls) {
    if (!/^\{"(zb53_stan_seq|zb53_stan_seqx2|mg42_lafette_ss|mg42_lafette_ssx2)/.test(l.body)) continue;
    if (l.body.includes(' cw(2) cp(5))') && l.body.includes(TAG)) { done++; continue; }
    if (count(l.body, ' cw(2) cp(10))') !== 1) fail(f + ': no single cw(2) cp(10) on ' + l.body.slice(0, 40));
    l.body = l.body.replace(' cw(2) cp(10))', ' cw(2) cp(5))') + '\t; ' + OWNER + ': cp 5 as every other MG 42 / MG 34 ' +
      'tripod card (points 5) and the zb53_stan / mg42_lafette extra cards (cp 5), was cp(10)';
    n++;
  }
  if (done === 4) { console.log('  ' + f + ': already applied, skipped'); return t; }
  if (n !== 4) fail(f + ': ' + n + ' of 4 card lines found');
  console.log('  ' + f + ': cp 10 -> 5 on 4 cards');
  return join(ls);
}

// ---- A2 -------------------------------------------------------------------------------------------------------------
function a2(t, f) {
  const eol = t.includes('\r\n') ? '\r\n' : '\n';
  const a = '\t{Volume "mantlet"' + eol + '\t}';
  const b = [
    '\t{Volume "mantlet"\t; ' + OWNER + ': wreck mantlet had no thickness (read 0 mm, every shot passed); now ' +
      'the live sdkfz182b mantlet ("armor_mantlet" t(117.4), all sides), was no thickness block',
    '\t\t{thickness 117.4}\t; was none (0/0/0/0/0/0 front/top/left/right/rear/bottom)',
    '\t}',
  ].join(eol);
  return replaceOnce(t, f, a, b, '{Volume "mantlet"\t; ' + OWNER);
}

// ---- A3 -------------------------------------------------------------------------------------------------------------
const a3 = (t, f) => commentLine(t, f, '{"mp/eng/eng_elite_tankcommander" ("tankman" side(eng))}',
  'card with no breed file (set/breed/mp/eng has no eng_elite_tankcommander) and named by no list, map or script; ' +
  'was a live line');

// ---- A4 -------------------------------------------------------------------------------------------------------------
function a4(t, f) {
  const eol = t.includes('\r\n') ? '\r\n' : '\n';
  const a = '\t\t\t(mod "mp"' + eol + '\t\t\t\t{item "tow_rope" 1}' + eol + '\t\t\t)';
  const b = '\t\t\t; ' + OWNER + ': no item def named tow_rope exists (mod or base game) and no other ' +
    'tractor carries a tow item; the line gave nothing. Was the live block below' + eol +
    ';\t\t\t(mod "mp"' + eol + ';\t\t\t\t{item "tow_rope" 1}' + eol + ';\t\t\t)';
  return replaceOnce(t, f, a, b, OWNER + ': no item def named tow_rope');
}

// ---- B5 -------------------------------------------------------------------------------------------------------------
function b5(t, f) {
  const ls = splitLines(t);
  if (ls.some((l) => l.body.includes(TAG) && l.body.includes('all_flags'))) {
    console.log('  ' + f + ': already applied, skipped'); return t;
  }
  const idx = ls.map((l, i) => (l.body === '\t\t\t\t\t\t{name "all_flags"}' ? i : -1)).filter((i) => i >= 0);
  if (idx.length !== 1) fail(f + ': {name "all_flags"} found ' + idx.length + ' times');
  const i = idx[0];
  if (ls[i - 1].body !== '\t\t\t\t\t{"task"' || ls[i + 1].body !== '\t\t\t\t\t\t{state fail}' ||
      ls[i + 2].body !== '\t\t\t\t\t}') fail(f + ': task block around line ' + (i + 1) + ' not as expected');
  for (let k = i - 1; k <= i + 2; k++) ls[k].body = ';' + ls[k].body;
  ls[i - 1].body += '\t; ' + OWNER + ': no task all_flags in this mission (base mission the same), the action ' +
    'did nothing; kept as comment so the mission plays as before. Was a live block (4 lines)';
  console.log('  ' + f + ': all_flags task action commented out at line ' + i);
  return join(ls);
}

// ---- B7 -------------------------------------------------------------------------------------------------------------
function b7(t, f) {
  if (t.includes('{bone "pivot_back"')) { console.log('  ' + f + ': already has pivot_back, skipped'); return t; }
  const ls = splitLines(t);
  const pf = ls.findIndex((l) => l.body === '\t\t{bone "pivot_front"');
  if (pf < 0 || ls.filter((l) => l.body === '\t\t{bone "pivot_front"').length !== 1) fail(f + ': pivot_front not once');
  if (!ls.slice(pf, pf + 4).some((l) => l.body === '\t\t\t{Position 0.410746\t-0.131818\t20.0197}'))
    fail(f + ': pivot_front position not the known one');
  const w = ls.map((l, i) => (/^\t\t\{bone "wheelsR"$/.test(l.body) ? i : -1)).filter((i) => i >= 0);
  if (w.length !== 1 || w[0] < pf) fail(f + ': wheelsR anchor not once after pivot_front');
  const eol = ls[w[0]].eol;
  const add = [
    '\t\t; ' + OWNER + ': no pivot_back (game warned, wheelbase default 5 m and +-2.5 m); now 58.4472 units ' +
      '(2.92 m, base game sdkfz251 pivot_front to pivot_back) behind pivot_front at its height. Was no bone',
    '\t\t{bone "pivot_back"',
    '\t\t\t{Position -58.0365\t-0.131818\t20.0197}',
    '\t\t}',
  ].map((body) => ({ body, eol }));
  ls.splice(w[0], 0, ...add);
  console.log('  ' + f + ': pivot_back added before line ' + (w[0] + 1));
  return join(ls);
}

// ---- B8 -------------------------------------------------------------------------------------------------------------
function b8(t, f) {
  const ls = splitLines(t);
  const re = /^(\s*)else stuff "(big )?(mortar_smoke|mortar_ab_light)"\s*$/;
  let n = 0, spawns = 0, done = 0;
  for (let i = 0; i < ls.length; i++) {
    if (/^;\s*else stuff "(big )?(mortar_smoke|mortar_ab_light)"/.test(ls[i].body) && ls[i].body.includes(TAG)) {
      done++; continue;
    }
    const m = re.exec(ls[i].body);
    if (!m) continue;
    let j = i + 1;
    while (j < ls.length && /^\s*\{spawn "[^"]*"\}\s*$/.test(ls[j].body)) j++;
    if (j === i + 1) fail(f + ': branch at line ' + (i + 1) + ' has no spawn line');
    let q = j;                                 // comment / blank lines may follow; the next live line must end the branch
    while (q < ls.length && /^\s*(;.*)?$/.test(ls[q].body)) q++;
    if (!/^\s*(else\b|\})/.test(ls[q].body)) fail(f + ': branch at line ' + (i + 1) + ' not followed by else or }');
    ls[i].body = ';' + ls[i].body + '\t; ' + OWNER + ': no stuff in the mod or the base game carries the tag ' +
      m[3] + ', the branch never ran; kept as comment, was a live branch';
    for (let k = i + 1; k < j; k++) { ls[k].body = ';' + ls[k].body; spawns++; }
    n++;
    i = j - 1;
  }
  if (!n) { console.log('  ' + f + ': ' + (done ? 'already applied, skipped' : 'no branch found')); return t; }
  console.log('  ' + f + ': ' + n + ' branches, ' + spawns + ' spawn lines commented out');
  return join(ls);
}

// ---- B9 -------------------------------------------------------------------------------------------------------------
function b9m4(t, f) {
  const note = 'the model has no driver hatch and no open_driver sequence (only door1 / door2 turret hatches via ' +
    'open / open2), the base did nothing';
  t = dropBase(t, f, '\t\t\t{forward\t{begin\t"board_pz4_driver"} {end "seat_gunner_stand"} {base "open_driver"}}',
    '{base "open_driver"}', note);
  return dropBase(t, f, '\t\t\t{reverse \t{end\t"board_pz4_driver" -1} {base "open_driver" -1}}',
    '{base "open_driver" -1}', note);
}
function b93ro(t, f) {
  const note = 'the model has no back door and no doorback sequence (only doorleft / doorright cab doors and close), ' +
    'the gun crew climbs onto the bed, the base did nothing';
  t = dropBase(t, f, '\t\t\t{forward\t{begin\t"board_body"}{end "pose_61K_gunlayer_left" 10} {base "doorback"}}',
    '{base "doorback"}', note);
  return dropBase(t, f, '\t\t\t{reverse \t{end\t"emit_body"} {base "doorback" -1}}', '{base "doorback" -1}', note);
}

// ---- the edits --------------------------------------------------------------------------------------------------------
const MDL = [
  'btr/np_sdkfz251_1/sdkfz251_1.mdl', 'btr/np_sdkfz251_1/sdkfz251_10.mdl', 'btr/np_sdkfz251_1/sdkfz251_16.mdl',
  'btr/np_sdkfz251_1/sdkfz251_1w.mdl', 'btr/np_sdkfz251_9/sdkfz251_9.mdl', 'car/np_sdkfz251_1/sdkfz251_1.mdl',
  'car/np_sdkfz251_1/sdkfz251_10.mdl', 'car/np_sdkfz251_1/sdkfz251_16.mdl', 'car/np_sdkfz251_1/sdkfz251_1w.mdl',
  'car/np_sdkfz251_1/sdkfz251_hun.mdl',
];
const MIS = ['01_usa-skirmish/02b_usa-bastogne', '02_ger-skirmish/02b_ger-namur', '03_eng-skirmish/02b_eng-husky',
  '04_rus-skirmish/02b_rus-sevastopol', '05_jap-skirmish/02b_jap-guinea'];
const FX = ['air', 'bridge', 'grass', 'ground', 'ice', 'mud', 'road', 'rock', 'sand', 'snow', 'water'];

const EDITS = [
  { file: 'set/multiplayer/units/ger_ss/vehicles_44.set', run: a1 },
  { file: 'entity/-vehicle/tank_heavy/x/sdkfz182b_xx/sdkfz182b_xx.def', run: a2 },
  { file: 'set/multiplayer/units/soldiers.set', run: a3 },
  { file: 'entity/-vehicle/btr/t20/t20_fin.def', run: a4 },
  ...MIS.map((m) => ({ file: 'map/single/' + m + '/0.mi', run: b5 })),
  ...MDL.map((m) => ({ file: 'entity/-vehicle/' + m, run: b7 })),
  ...FX.map((x) => ({ file: 'set/interaction_terrain/effects/' + x + '.inc', run: b8 })),
  { file: 'entity/-vehicle/car/3ro/3ro.def', run: b93ro },
  { file: 'entity/-vehicle/tank_medium/m4a1_76w/m4a1_76w.def', run: b9m4 },
  { file: 'entity/-vehicle/tank_medium/m4a1_76w_eng/m4a1_76w_eng.def', run: b9m4 },
];

// ---- run --------------------------------------------------------------------------------------------------------------
let changed = 0;
for (const e of EDITS) {
  const p = RES + e.file;
  const before = fs.readFileSync(p, 'latin1');
  console.log(e.file);
  const after = e.run(before, e.file);
  if (after === before) continue;
  const b0 = liveBraces(before), b1 = liveBraces(after), l0 = eols(before), l1 = eols(after);
  if (b0.n !== b1.n) fail(e.file + ': live brace balance ' + b0.n + ' -> ' + b1.n);
  if ((l0.lf === 0) !== (l1.lf === 0) || (l0.crlf === 0) !== (l1.crlf === 0)) fail(e.file + ': line end mix changed');
  console.log('    braces open/close ' + b0.o + '/' + b0.c + ' -> ' + b1.o + '/' + b1.c + ' (balance ' + b0.n +
              ' kept), line ends crlf ' + l0.crlf + '->' + l1.crlf + ', lf ' + l0.lf + '->' + l1.lf);
  if (!CHECK) fs.writeFileSync(p, after, 'latin1');
  changed++;
}
console.log((CHECK ? 'check: ' : 'wrote: ') + changed + ' files' + (CHECK ? ' would change' : ''));

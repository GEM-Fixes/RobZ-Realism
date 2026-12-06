#!/usr/bin/env node
// =====================================================================================================================
// sortfix.js : fixes from the sort of the 2026-12-05 full check (job sortfix, 2026-12-05)
// Owner 2026-12-05: "fix issues and build tools as needed"
// Records: E:/arsenal-tmp/wave23/sortfix.records.md (verdict per finding, owner list, tool faults).
//
// What it does (paths under robz realism mod 1.31.0/resource/)
//   1  map/multi/5v5_december, 5v5_disaster, 8v8_forest2 battle_zones.mi: every {Entity "side_star" ...} block and
//      the {Link <id> {<flag> "side_pointer"}} line that hangs it on a flag are turned into comments. No def named
//      side_star exists in the mod, the base game, the published RobZ or any installed Workshop mod; the engine
//      skipped each block ("can not spawn entity", eSceneSerialize.cpp:303-318) and then logged "Link failed".
//   2  map/multi/2v2_gsm_westland/battle_zones.mi:239-245: the 7 Link lines whose entity is gone (same flag stars,
//      blocks already removed earlier) turned into comments.
//   3  map/multi/3v3_russy_2/battle_zones.mi: duplicate MIDs on two chickens: :417 MID 30 -> 176, :953 MID 130 -> 177
//      (175 was the highest MID; 176 and 177 are free in battle_zones.mi, combat.mi and map).
//   4  entity/-vehicle/tank_medium/m3grant/m3grant.def boarder "right": {base "close_gunner"} -> {base "close"}
//      (the model has no close_gunner; its "close" / "open" sequences move bone door_gunner, close.anm / open.anm).
//   5  entity/-vehicle/tank_medium/m19/m19.def:115 "seat_sd222_gunner2" -> "seat_sd222_gunner_2" (the real anm).
//   6  set/interaction_entity/human.inc:2210 {call "hand_right"}: no handler of that name (silent no-op), turned into a
//      comment; the closing brace stays live.
//   7  set/multiplayer/units/ger_ss/vehicles_44.set:31-35: the 4 vs_seq / vs2_seq calls pass no cw(..) cp(..), so the
//      macro text %cw / %cp became "10w" / "10p" (cw 10, cp 10 plus a stray token). Now cw(2) cp(10): cw 2 = the
//      RobZ class value of an MG on a tripod (robz_capture_weight.inc), cp 10 = what the game read before.
//   8  entity/-vehicle/tank_heavy/x/sdkfz182b_xx/sdkfz182b_xx.def: wreck volumes "turret" and "turret2" had no
//      thickness (0 mm, every shot passed); now the live King Tiger (Porsche turret) plates, as turret1 already has.
//
// Usage:   node sortfix.js            apply
//          node sortfix.js --check    report only, writes nothing
// Rules:   latin1 in and out, each line keeps its own line end, every anchor must match exactly once, an edit already
//          applied is skipped, live brace balance and line end counts compared before and after. Nothing deleted.
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');

const RES   = 'E:/RobZ Realism/robz realism mod 1.31.0/resource/';
const CHECK = process.argv.includes('--check');
const OWNER = '2026-12-05 owner: "fix issues and build tools as needed" (job sortfix)';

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

// ---- edit kinds -----------------------------------------------------------------------------------------------------
// replace: anchor (exact, once) -> text; done = a string present only after the edit
function replaceOnce(text, label, anchor, repl, done) {
  if (done && text.includes(done)) { console.log('  ' + label + ': already applied, skipped'); return text; }
  const n = text.split(anchor).length - 1;
  if (n !== 1) fail(label + ': anchor found ' + n + ' times');
  console.log('  ' + label + ': applied');
  return text.replace(anchor, () => repl);
}

// side_star: comment out every block and its Link line
function commentSideStars(text, label) {
  const ls = splitLines(text);
  const eol = ls.length ? ls[0].eol || '\r\n' : '\r\n';
  const ids = new Set();
  const out = [];
  let blocks = 0, links = 0;
  for (let i = 0; i < ls.length; i++) {
    const m = /^\t\{Entity "side_star" (0x[0-9a-f]+)\s*$/i.exec(ls[i].body);
    if (!m) { out.push(ls[i]); continue; }
    ids.add(m[1].toLowerCase());
    out.push({ body: '\t; ' + OWNER + ': no entity def named side_star exists (mod, base game, published RobZ, ' +
      'Workshop mods); the game skipped this block (can not spawn entity) - commented out, was a live block', eol });
    let depth = 0, j = i;
    for (; j < ls.length; j++) {
      const b = liveBraces(ls[j].body).n;
      out.push({ body: ';' + ls[j].body, eol: ls[j].eol });
      depth += b;
      if (depth === 0) break;
    }
    if (depth !== 0) fail(label + ': side_star block at line ' + (i + 1) + ' never closes');
    i = j;
    blocks++;
  }
  const out2 = [];
  for (const l of out) {
    const m = /^\t\{Link (0x[0-9a-f]+) \{/i.exec(l.body);
    if (m && ids.has(m[1].toLowerCase())) {
      out2.push({ body: ';' + l.body + '\t; ' + OWNER + ': hangs a side_star (no def, block commented out above); ' +
        'the game logged Link failed - was a live line', eol: l.eol });
      links++;
    } else out2.push(l);
  }
  if (!blocks) { console.log('  ' + label + ': no live side_star block, skipped'); return text; }
  if (links !== blocks) fail(label + ': ' + blocks + ' blocks but ' + links + ' links');
  console.log('  ' + label + ': ' + blocks + ' side_star blocks + ' + links + ' links commented out');
  return join(out2);
}

// dead Link lines (entity id given) in 2v2_gsm_westland
function commentLinks(text, label, ids) {
  const ls = splitLines(text);
  let n = 0, already = 0;
  for (const l of ls) {
    const m = /^(;?)\t\{Link (0x[0-9a-f]+) \{0x[0-9a-f]+ "side_pointer"\}\}/i.exec(l.body);
    if (!m || !ids.includes(m[2].toLowerCase())) continue;
    if (m[1]) { already++; continue; }
    l.body = ';' + l.body + '\t; ' + OWNER + ': entity ' + m[2] + ' is not in this mission (flag star removed ' +
      'earlier); the game logged Link failed - was a live line';
    n++;
  }
  if (already === ids.length) { console.log('  ' + label + ': already applied, skipped'); return text; }
  if (n !== ids.length) fail(label + ': ' + n + ' of ' + ids.length + ' link lines found');
  console.log('  ' + label + ': ' + n + ' link lines commented out');
  return join(ls);
}

// MID renumber at a given line
function setMid(text, label, line, from, to) {
  const ls = splitLines(text);
  const l = ls[line - 1];
  if (!l) fail(label + ': no line ' + line);
  if (l.body.includes('{MID ' + to + '}')) { console.log('  ' + label + ': already applied, skipped'); return text; }
  if (l.body !== '\t\t{MID ' + from + '}') fail(label + ': line ' + line + ' is not {MID ' + from + '}: ' + l.body);
  if (text.includes('{MID ' + to + '}')) fail(label + ': MID ' + to + ' already used');
  l.body = '\t\t{MID ' + to + '}\t; ' + OWNER + ': MID ' + from + ' was used twice in this file (also by another ' +
    'entity); free number given, was {MID ' + from + '}';
  console.log('  ' + label + ': MID ' + from + ' -> ' + to + ' at line ' + line);
  return join(ls);
}

// ---- the edits --------------------------------------------------------------------------------------------------------
const C = '\t; ' + OWNER;
const turretBlock = (name, eol) => [
  '\t{Volume "' + name + '"' + C + ': no thickness (read 0 mm, every shot passed the wreck turret); now the live ' +
    'sdkfz182b plates as on turret1 (live area turret 100 front, 80 sides and rear, 40 top), was no thickness block',
  '\t\t{thickness 80\t; was none (0/0/0/0/0/0 front/top/left/right/rear/bottom)',
  '\t\t\t{front 100}\t; was 0',
  '\t\t\t{top 40}\t; was 0',
  '\t\t\t{bottom 40}\t; was 0',
  '\t\t}',
  '\t}',
].join(eol);

const EDITS = [
  { file: 'map/multi/5v5_december/battle_zones.mi', run: (t, f) => commentSideStars(t, f) },
  { file: 'map/multi/5v5_disaster/battle_zones.mi', run: (t, f) => commentSideStars(t, f) },
  { file: 'map/multi/8v8_forest2/battle_zones.mi',  run: (t, f) => commentSideStars(t, f) },
  { file: 'map/multi/2v2_gsm_westland/battle_zones.mi',
    run: (t, f) => commentLinks(t, f, ['0xe000', '0xe001', '0xe002', '0x8000', '0x8006', '0x8010', '0x8012']) },
  { file: 'map/multi/3v3_russy_2/battle_zones.mi',
    run: (t, f) => setMid(setMid(t, f, 417, 30, 176), f, 953, 130, 177) },
  { file: 'entity/-vehicle/tank_medium/m3grant/m3grant.def', run: (t, f) => {
    const a = '\t\t\t{forward\t{begin\t"board_tank_right"} {base "close_gunner"}}';
    const b = '\t\t\t{reverse \t{end\t"emit_tank_2_hold"} {base "close_gunner" -1}}';
    const cm = C + ': the model has no sequence close_gunner (door did not move); close / open move bone ' +
      'door_gunner, was {base "close_gunner"}';
    t = replaceOnce(t, f + ' forward', a, a.replace('close_gunner', 'close') + cm, '{base "close"}}' + cm);
    return replaceOnce(t, f + ' reverse', b, b.replace('close_gunner', 'close') + cm, '{base "close" -1}}' + cm);
  } },
  { file: 'entity/-vehicle/tank_medium/m19/m19.def', run: (t, f) => {
    const a = '{end "seat_sd222_gunner2"} {base "open_driver"}}';
    return replaceOnce(t, f, a, '{end "seat_sd222_gunner_2"} {base "open_driver"}}' + C +
      ': no anm seat_sd222_gunner2 exists (base m19 has the same typo); the real file is seat_sd222_gunner_2.anm, ' +
      'was {end "seat_sd222_gunner2"}', 'seat_sd222_gunner_2');
  } },
  { file: 'set/interaction_entity/human.inc', run: (t, f) => {
    const a = '\t\t\t{call "hand_right"} }';
    return replaceOnce(t, f, a, '\t\t\t}' + C + ': no {on hand_right} handler exists, the call did nothing (the ' +
      'jam_recheck call above does the work); was {call "hand_right"} } (call turned into this comment)',
      'was {call "hand_right"} }');
  } },
  { file: 'set/multiplayer/units/ger_ss/vehicles_44.set', run: (t, f) => {
    const cm = C + ': cw and cp were not passed, so %cw / %cp became 10w / 10p (cw 10, cp 10 and a stray ' +
      'token); cw 2 = RobZ MG on tripod class (robz_capture_weight.inc), cp 10 = the value read before; was no cw cp';
    const rows = [
      ['("vs_seq" c(10) v1(zb53_stan) i(20) t(all 39 40 41 42 43 44 45) s(ger_ss) n(2) sc(130) g(c1) b(v2))',
       '{fore -2.0}}\t\t\t;30sec'],
      ['("vs2_seq" c(10) v1(zb53_stan) v2(zb53_stan) i(20) t(all 39 40 41 42 43 44 45) s(ger_ss) sc(195) n(2) g(c1) b(v2))',
       '{fore -2.0}}\t\t\t;30sec'],
      ['("vs_seq" c(10) v1(mg42_lafette_ss) i(21) t(all 42 43 44 45) s(ger_ss) sc(160) n(2) g(c2) b(v2))',
       '{fore -2.0}}\t\t\t;30sec'],
      ['("vs2_seq" c(10) v1(mg42_lafette_ss) v2(mg42_lafette_ss)  i(21) t(all 42 43 44 45) s(ger_ss) sc(240) n(2) g(c2) b(v2))',
       '{fore -2.0}}\t\t\t;30sec'],
    ];
    for (const [call] of rows) {
      const fixed = call.slice(0, -1) + ' cw(2) cp(10))';
      t = replaceOnce(t, f + ' ' + call.slice(0, 40), call, fixed, fixed);
    }
    // the dated comment: after the old ";30sec" tail of each fixed line
    const ls = splitLines(t);
    let n = 0;
    for (const l of ls) {
      if (/ cw\(2\) cp\(10\)\)/.test(l.body) && !l.body.includes('job sortfix')) { l.body += cm; n++; }
    }
    if (n) console.log('  ' + f + ': dated comment on ' + n + ' lines');
    return join(ls);
  } },
  { file: 'entity/-vehicle/tank_heavy/x/sdkfz182b_xx/sdkfz182b_xx.def', run: (t, f) => {
    const eol = t.includes('\r\n') ? '\r\n' : '\n';
    const a = '\t{Volume "turret"' + eol + '\t}';
    if (t.includes('{Volume "turret2"' + C)) { console.log('  ' + f + ': already applied, skipped'); return t; }
    return replaceOnce(t, f, a, turretBlock('turret', eol) + eol + turretBlock('turret2', eol), null);
  } },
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

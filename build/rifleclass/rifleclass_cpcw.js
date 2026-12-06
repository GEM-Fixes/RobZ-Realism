// rifleclass_cpcw.js - lunge mine at kamikaze values, sniper capture weight = own CP (RobZ Realism, 2026-12-05,
// job rifleclass, part 2)
//
// Owner, 2026-12-05: "lunge mine gets kamikaze values. Snipers to their own cp"
// price_model.inc:
//   - {special "lunge_mine_10"} (mp 10, cp 1.34, cw 1.34) commented out; its breed jap/ki_at_stick joins
//     {special "lunge_mine_6"} (mp 6, cp 0.25, cw 0.25 = kamikaze_6)
//   - weapon_group "snipers": {cw_as "smg" "medium"} dropped, so a sniper cw = his own cp (cw_factor 1)
// soldiers.set:
//   - mp/jap/ki_at_stick row: level_55 (cp 1.34, score 10, cw 1.34) -> level_11_v2 (cp 0.25, score 6, cw 0.25),
//     its ;{price} line -> lunge_mine_6
//   - every define that holds a sniper row and has cw != cp: {cw} := its own {cp} (cp and score unchanged); the
//     ;{price} line above each sniper row: {cw} := its {cp}
// Byte safe: latin1 in and out, each line keeps its own line end, anchors exactly once, rerun skips (mark).
// Alerts (console, exit 1, nothing written): ROBZ-ALERT robz_rc2_anchor, robz_rc2_apostrophe, robz_rc2_braces,
//   robz_rc2_crash. Listed in notes/robz-script-alerts.md.
// Use: node build/rifleclass/rifleclass_cpcw.js [--dry]
'use strict';
const fs = require('fs'), path = require('path');
const UNITS = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0', 'resource', 'set', 'multiplayer', 'units');
const MODEL = path.join(UNITS, 'price_model.inc'), SOLD = path.join(UNITS, 'soldiers.set');
const DRY = process.argv.includes('--dry');
const MARK = 'job rifleclass part 2';
const Q = '"lunge mine gets kamikaze values. Snipers to their own cp"';
const HEAD = '; 2026-12-05 ' + MARK + ', owner 2026-12-05: ' + Q;
const alert = (name, msg) => { console.log('ROBZ-ALERT robz_' + name + ': ' + msg); process.exitCode = 1; };
const esc = s => s.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
const bal = t => t.split('\n').map(l => l.replace(/\r$/, '').replace(/;.*$/, '')).join('\n').split('').reduce((a, c) => a + (c === '{') - (c === '}'), 0);

// replace one exact line (found once) by lines (same end); returns text or null
function swap(text, line, lines, what) {
  const re = new RegExp('(^|\\n)(' + esc(line) + ')(\\r?\\n)', 'g');
  const hits = [...text.matchAll(re)];
  if (hits.length !== 1) { alert('rc2_anchor', what + ': line matched ' + hits.length + ' times: ' + line.trim().slice(0, 90)); return null; }
  const m = hits[0], eol = m[3], start = m.index + m[1].length, end = start + m[2].length + eol.length;
  return text.slice(0, start) + lines.map(l => l + eol).join('') + text.slice(end);
}

function model() {
  let t = fs.readFileSync(MODEL, 'latin1');                    // re-read right before the write
  if (t.includes(MARK)) { console.log('skip model: already carries', MARK); return true; }
  const b0 = bal(t);
  const SN = '\t{weapon_group "snipers" {label "snipers"} {skill "rifle"} {cw_as "smg" "medium"}';
  t = swap(t, SN, ['\t' + HEAD + '. Sniper cw = his own cp. Was:',
    '\t;{weapon_group "snipers" {label "snipers"} {skill "rifle"} {cw_as "smg" "medium"}',
    '\t{weapon_group "snipers" {label "snipers"} {skill "rifle"}'], 'snipers group'); if (t === null) return false;
  t = swap(t, '\t\t\t"jap/jap_kamikaze"', ['\t\t\t"jap/jap_kamikaze"',
    '\t\t\t"jap/ki_at_stick"\t; 2026-12-05 ' + MARK + ', owner 2026-12-05: ' + Q + '. Was special lunge_mine_10 (mp 10, cp 1.34, cw 1.34)'],
    'lunge_mine_6 breeds'); if (t === null) return false;
  const L10 = '\t{special "lunge_mine_10" {label "lunge_mine (dummy weapon \'lunge_mine\') [I] mod rows level_55"} {mp 10} {cp 1.34} {cw 1.34}';
  const re = new RegExp('(^|\\n)(' + esc(L10) + '(\\r?\\n)\\t\\t\\{breeds\\r?\\n\\t\\t\\t"jap/ki_at_stick"\\r?\\n\\t\\t\\}\\r?\\n\\t\\})(\\r?\\n)', 'g');
  const hits = [...t.matchAll(re)];
  if (hits.length !== 1) { alert('rc2_anchor', 'lunge_mine_10 block matched ' + hits.length + ' times'); return false; }
  const m = hits[0], eol = m[3], start = m.index + m[1].length, blk = m[2];
  const commented = blk.split(/\r?\n/).map(l => ';' + l);
  const rep = ['\t' + HEAD + '. Its breed jap/ki_at_stick moved to lunge_mine_6 (kamikaze values). Was:'].concat(commented).map(l => l + eol).join('');
  t = t.slice(0, start) + rep + t.slice(start + blk.length + m[4].length);
  if (bal(t) !== b0) { alert('rc2_braces', 'model brace balance would change ' + b0 + ' -> ' + bal(t)); return false; }
  if (!DRY) fs.writeFileSync(MODEL, t, 'latin1');
  console.log((DRY ? 'would write ' : 'wrote ') + MODEL);
  return true;
}

function soldiers() {
  let t = fs.readFileSync(SOLD, 'latin1');                     // re-read right before the write
  if (t.includes(MARK)) { console.log('skip soldiers.set: already carries', MARK); return; }
  const b0 = bal(t);
  // (a) lunge mine row
  t = swap(t, ';{price {rule special} {special "lunge_mine_10"} {mp 10} {cp 1.34} {cw 1.34}}',
    [HEAD + '. Lunge mine at kamikaze values: row level_55 (cp 1.34, score 10, cw 1.34) -> level_11_v2 (cp 0.25, score 6, cw 0.25)',
      ';{price {rule special} {special "lunge_mine_6"} {mp 6} {cp 0.25} {cw 0.25}}'], 'lunge price line'); if (t === null) return;
  t = swap(t, '{"mp/jap/ki_at_stick" ("level_55" side(jap))}', ['{"mp/jap/ki_at_stick" ("level_11_v2" side(jap))}'], 'lunge row');
  if (t === null) return;
  // (b) snipers: rows and their defines
  const L = t.split('\n'), clean = s => s.replace(/\r$/, '');
  const defs = {}; let cur = null;
  L.forEach((raw, i) => {
    const l = clean(raw), m = /^\(define "([^"]+)"/.exec(l);
    if (m) { cur = { name: m[1], cp: null, cwLine: -1, cw: null, n: 0 }; defs[m[1]] = cur; return; }
    if (!cur) return;
    const c = /^\t\{cp\s+([-\d.]+)\}$/.exec(l); if (c) cur.cp = c[1];
    const w = /^\t\{cw ([-\d.]+)\}$/.exec(l); if (w) { cur.cwLine = i; cur.cw = w[1]; cur.n++; }
    if (/^\)/.test(l)) cur = null;
  });
  const snDefs = new Map(), rowEdits = [];
  L.forEach((raw, i) => {
    const m = /^\{"mp\/([^"]+)" \("([^"]+)"/.exec(clean(raw)); if (!m || i === 0) return;
    const p = clean(L[i - 1]); if (!/^;\{price \{class "snipers"\}/.test(p)) return;
    snDefs.set(m[2], (snDefs.get(m[2]) || []).concat(m[1]));
    const cp = /\{cp ([-\d.]+)\}/.exec(p), cw = /\{cw ([-\d.]+)\}/.exec(p);
    if (!cp || !cw) { alert('rc2_anchor', 'sniper price line without cp / cw above ' + m[1]); return; }
    if (cp[1] !== cw[1]) rowEdits.push({ i: i - 1, breed: m[1], def: m[2], was: cw[1], now: cp[1] });
  });
  if (process.exitCode) return;
  const defEdits = [];
  for (const [d, breeds] of snDefs) {
    const D = defs[d];
    if (!D || D.n !== 1 || D.cp === null) { alert('rc2_anchor', 'define ' + d + ' not found with one {cp} and one {cw}'); return; }
    if (Number(D.cw) !== Number(D.cp)) defEdits.push({ d, line: D.cwLine, was: D.cw, now: D.cp, breeds });
  }
  for (const r of rowEdits) {
    const raw = L[r.i], cr = raw.endsWith('\r') ? '\r' : '';
    L[r.i] = clean(raw).replace(/\{cw [-\d.]+\}/, '{cw ' + r.now + '}') + cr;
  }
  // insert comment lines above define cw lines, bottom up so indices stay right
  defEdits.sort((a, b) => b.line - a.line);
  for (const e of defEdits) {
    const raw = L[e.line], cr = raw.endsWith('\r') ? '\r' : '';
    L.splice(e.line, 1, '\t' + HEAD + '. Sniper rows: cw = own cp. Was {cw ' + e.was + '}' + cr, '\t{cw ' + e.now + '}' + cr);
  }
  t = L.join('\n');
  if (bal(t) !== b0) { alert('rc2_braces', 'soldiers.set brace balance would change'); return; }
  if (!DRY) fs.writeFileSync(SOLD, t, 'latin1');
  console.log((DRY ? 'would write ' : 'wrote ') + SOLD);
  console.log('sniper price lines cw := cp: ' + rowEdits.length);
  rowEdits.forEach(r => console.log('  row ' + r.breed.padEnd(36) + ' (' + r.def + ') cw ' + r.was + ' -> ' + r.now));
  console.log('defines cw := cp: ' + defEdits.length);
  defEdits.sort((a, b) => a.line - b.line).forEach(e => console.log('  define ' + e.d.padEnd(12) + ' cw ' + e.was + ' -> ' + e.now + '  rows: ' + e.breeds.join(' ')));
  fs.writeFileSync(path.join(__dirname, 'rifleclass_cpcw.' + (DRY ? 'dry' : 'run') + '.json'), JSON.stringify({ rowEdits, defEdits }, null, 1));
}

try {
  if (/'/.test(HEAD)) alert('rc2_apostrophe', 'apostrophe in the dated comment');
  else if (model()) soldiers();
} catch (e) { alert('rc2_crash', String(e && e.stack || e)); }

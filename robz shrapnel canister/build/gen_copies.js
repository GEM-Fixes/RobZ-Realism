// gen_copies.js - RobZ Shrapnel Canister: writes the whole-file copies of main-mod files WITH the round lines
// =================================================================================================================
// What it is for
//   2026-12-04 the shrapnel and canister rounds left RobZ Realism 1.31.0 for this sub-mod (owner: "batch you can
//   split the shrapnel and canister files into their own mod"; owner then chose: every round leaves the main mod,
//   including the old 37 mm canister). A sub-mod cannot add lines to a main-mod file, only replace the file whole.
//   So for each main-mod file that lost round lines (48 unit defs + properties/resupply_generic.inc) this sub-mod
//   holds a whole copy: the CURRENT main-mod file with the round lines put back from the table round_lines.json.
//
// When to rerun
//   After ANY main-mod change to one of the files listed in round_lines.json (armour, loads, comments, anything),
//   or the copy here goes stale and hides the main-mod change while this sub-mod is enabled.
//
// Usage (from any folder; node only)
//   node gen_copies.js                  write every copy into ../resource/...
//   node gen_copies.js --dry            check every anchor, write nothing
//   node gen_copies.js --check <dir>    also compare each copy, minus its 2 header lines, byte for byte with the
//                                       file of the same path under <dir> (the main-mod file before the split)
//
// Table rows (round_lines.json): {file, anchor, swap, after}
//   file    path under the main-mod folder, e.g. resource/entity/-vehicle/tank_medium/t34_2/t34_2.def
//   anchor  one whole line of the current main-mod file (no line end); must be found exactly once, else FAIL
//   swap    optional: the line that replaces the anchor (the HE line with its old count, or the old supply row)
//   after   lines inserted after it (the round load lines)
// Byte-safe: read and written as latin1; the line end of each file (CRLF or LF) is kept.
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const HERE = __dirname;
const SUB = path.resolve(HERE, '..');                                   // robz shrapnel canister
const table = JSON.parse(fs.readFileSync(path.join(HERE, 'round_lines.json'), 'latin1'));
const MAIN = path.resolve(SUB, '..', table.mainMod);                   // robz realism mod 1.31.0
const DRY = process.argv.includes('--dry');
const ci = process.argv.indexOf('--check');
const CHECK = ci > 0 ? process.argv[ci + 1] : null;
const HEAD = [
  '; COPY for the sub-mod RobZ Shrapnel Canister: the main-mod file WITH the shrapnel / canister round lines' +
    ' (2026-12-04, owner: "batch you can split the shrapnel and canister files into their own mod").',
  '; Made by build/gen_copies.js from the main-mod file of the same path: do not edit here; change the main-mod' +
    ' file, then rerun node build/gen_copies.js.'];

function fail(m) { console.error('FAIL: ' + m); process.exit(1); }

const byFile = new Map();
for (const r of table.rows) { if (!byFile.has(r.file)) byFile.set(r.file, []); byFile.get(r.file).push(r); }

let written = 0, same = 0, diff = 0;
for (const [file, rows] of byFile) {
  const src = path.join(MAIN, file);
  if (!fs.existsSync(src)) fail('main-mod file missing: ' + src);
  const text = fs.readFileSync(src, 'latin1');
  const eol = text.includes('\r\n') ? '\r\n' : '\n';
  const L = text.split(eol);
  // find every anchor first (exactly once each), then apply from the bottom so indexes stay valid
  const hits = rows.map(r => {
    const at = []; L.forEach((l, i) => { if (l === r.anchor) at.push(i); });
    if (at.length !== 1) fail(file + ': anchor found ' + at.length + ' times: ' + r.anchor.slice(0, 120));
    return { i: at[0], r };
  }).sort((a, b) => b.i - a.i);
  for (const { i, r } of hits) {
    if (r.swap !== undefined) L[i] = r.swap;
    L.splice(i + 1, 0, ...r.after);
  }
  const body = L.join(eol);
  const out = HEAD.join(eol) + eol + body;
  const dst = path.join(SUB, file);
  if (!DRY) { fs.mkdirSync(path.dirname(dst), { recursive: true }); fs.writeFileSync(dst, out, 'latin1'); written++; }
  if (CHECK) {
    const ref = path.join(CHECK, file);
    if (!fs.existsSync(ref)) fail('check file missing: ' + ref);
    if (Buffer.from(body, 'latin1').equals(fs.readFileSync(ref))) same++;
    else { diff++; console.error('DIFF: ' + file); }
  }
}
console.log((DRY ? 'dry: ' : '') + 'files ' + byFile.size + ', rows ' + table.rows.length + ', written ' + written +
  (CHECK ? ', check: ' + same + ' equal, ' + diff + ' different' : ''));
if (diff) process.exit(2);

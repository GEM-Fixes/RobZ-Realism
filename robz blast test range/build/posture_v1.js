// ============================================================================================================
// posture_v1.js: engine blast posture factors for the RobZ blast test range only (2026-12-03)
//   Owner (2026-12-03): "one scale". Posture is scaled once, by the engine: GetShieldFactor
//   (edamageblastwave.cpp:368-389) picks blast_cover, blast_crawl_prepared, blast_cover_prepared, blast_squat or
//   blast_crawl for a man, and the blast reads GetDamageAt(factor x distance) (:177). So a man with factor f takes
//   at d metres what a standing man takes at f x d: every blast range shrinks to 1/f for him.
//   knockdown_v3.js no longer has a lying class (it counted lying twice).
//   node posture_v1.js          -> dry run: builds the file, says whether it differs, writes nothing
//   node posture_v1.js --write  -> writes resource/set/difficulty/difficulty_generic.inc of this sub-mod
// Source: the main mod resource/set/difficulty/difficulty_generic.inc (read only), copied with only the five blast
//   values changed, each with a dated comment. latin1 in and out, line endings kept (CRLF), byte-safe anchors: each
//   old line must occur exactly once or the script refuses. A second run changes nothing.
// Reach [V code]: every vanilla set/difficulty/*.dl (easy, normal, hard, heroic, multiplayer) has
//   (include "difficulty_generic.inc"); the {any} block sets all four groups (eSceneDifficulty.cpp:101-159).
//   Competitive multiplayer always reads "multiplayer", ally group (:200-204); single player and the editor read the
//   scene difficulty level, group by relation (:206-222). A map folder *.dl loads after set/difficulty (:181-185)
//   and could override. Not run in the game [T].
// Build order: after knockdown_v3.js.
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const SRC = 'E:/RobZ Realism/robz realism mod 1.31.0/resource/set/difficulty/difficulty_generic.inc';
const DST = path.join('E:/RobZ Realism/robz blast test range', 'resource/set/difficulty/difficulty_generic.inc');
const WRITE = process.argv.includes('--write');
const D = '2026-12-03 owner "one scale" (posture_v1.js): ';

// [old line exactly as in the main mod, new line]
const CHANGES = [
  ['\t{blast_crawl 1.25}\t\t\t; simply lying on the ground',
   '\t{blast_crawl 2.00}\t\t\t; simply lying on the ground. ' + D + 'was 1.25; lying man takes blast ranges at 1/2'],
  ['\t{blast_cover 1.50}          ; in cover from protected side',
   '\t{blast_cover 2.50}          ; in cover from protected side. ' + D + 'was 1.50; cover from the burst side cuts the blast ranges to 1/2.5'],
  ['\t{blast_crawl_prepared 1.75}\t; lying on the ground & waiting for explosion',
   '\t{blast_crawl_prepared 2.40}\t; lying on the ground & waiting for explosion. ' + D + 'was 1.75; braced lying man, 1/2.4'],
  ['\t{blast_cover_prepared 2.00}\t; in cover not from protected side, but waiting for explosion',
   '\t{blast_cover_prepared 1.60}\t; in cover not from protected side, but waiting for explosion. ' + D + 'was 2.00; cover open to the burst side shields less than true cover, 1/1.6'],
  ['\t{blast_squat 1.15}\t\t\t; on the knees',
   '\t{blast_squat 1.30}\t\t\t; on the knees. ' + D + 'was 1.15; kneeling man, 1/1.3'],
];

const raw = fs.readFileSync(SRC, 'latin1');
const crlf = raw.includes('\r\n');
if (crlf && /\r(?!\n)|[^\r]\n/.test(raw)) throw new Error('main mod file: mixed line endings, refusing');
let t = raw.replace(/\r\n/g, '\n');
const cnt = (s, x) => s.split(x).length - 1;
for (const [o, n] of CHANGES) {
  if (cnt(t, o + '\n') !== 1) throw new Error('anchor not found exactly once in the main mod file, refusing: ' + JSON.stringify(o));
  if (n.includes("'")) throw new Error('apostrophe in added line: ' + n);
  if (/[^\x09\x20-\x7e]/.test(n)) throw new Error('non-ASCII in added line: ' + n);
  t = t.replace(o + '\n', n + '\n');
}
const out = crlf ? t.replace(/\n/g, '\r\n') : t;
const code = s => s.split('\n').map(l => l.split(';')[0]).join('\n');
if (cnt(code(t), '{') !== cnt(code(t), '}') || cnt(code(t), '{') !== cnt(code(raw.replace(/\r\n/g, '\n')), '{'))
  throw new Error('brace balance changed, refusing');
const old = fs.existsSync(DST) ? fs.readFileSync(DST, 'latin1') : null;
if (old === out) { console.log('nothing to change: ' + DST + ' already has the five posture values'); process.exit(0); }
console.log((old === null ? 'new file' : 'file differs') + ': ' + DST + ' (' + Buffer.byteLength(out, 'latin1') + ' bytes, ' + (crlf ? 'CRLF' : 'LF') + ')');
for (const [, n] of CHANGES) console.log('  ' + n.trim().split(';')[0].trim());
if (!WRITE) { console.log('dry run: nothing written (use --write)'); process.exit(0); }
fs.mkdirSync(path.dirname(DST), { recursive: true });
fs.writeFileSync(DST, Buffer.from(out, 'latin1'));
console.log('written: ' + DST);

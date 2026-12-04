// ============================================================================================================
// knockdown_v2.js: REMOVES the v2 small round marker again, RobZ blast test range only (2026-12-03)
//   Owner (2026-12-03): "Integrate the knock down chance from blast we factored in. It can become a universal knock
//   down, specific or both. Also see if percentage of variable health current health vs max can be used to cause
//   knock down."
//   History: v2 (87.3, "look for a way") gave each 20-57 mm round a marker blastwave (energy 0.000005, listed before
//   the ladder, ladder turned into {damage add blastwave}) and human.inc a 0.00001 branch in blast_f plus the handler
//   robz_kd_mark (alert robz_kd_mark_late, print robz_kd_small). v3 then let small rounds roll like every round, and
//   the owner said of the 40 unused marker files (2026-12-03): "remove them".
//   Now this script undoes v2 wherever it finds it: each marked ammo file goes back to its plain ladder
//   {damage blastwave ...} (byte-equal to the file before v2), the blast_f branch and the robz_kd_mark section leave
//   human.inc. A file without v2 text is left alone, so a second run changes nothing.
//   node knockdown_v2.js          -> dry run
//   node knockdown_v2.js --write  -> writes
// Build order: after knockdown_v1.js, before knockdown_v3.js (v3 no longer writes the robz_kd_mark section).
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = 'E:/RobZ Realism/robz blast test range';
const INC = path.join(ROOT, 'resource/set/interaction_entity/human.inc');
const STUFF = path.join(ROOT, 'resource/set/stuff');
const WRITE = process.argv.includes('--write');
const C = '\t; 2026-12-03 owner: "Integrate the knock down chance from blast we factored in" (knockdown_v2.js, owner 87.3 "look for a way")';
const AMARK = '(knockdown_v2.js, owner 87.3';
const cnt = (s, x) => s.split(x).length - 1;
const crlf = (t, what) => { if (/\r(?!\n)|[^\r]\n/.test(t)) throw new Error(what + ': not pure CRLF, refusing'); };
const esc = s => s.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');

// ---- ammo: marker block + {damage add blastwave<comment>} -> {damage blastwave ----------------------------------------
const AMMO_RE = new RegExp(
  esc(C) + ': small round marker for human\\.inc\\n' +
  '\\t; \\(20-57 mm\\): energy 0\\.000005 or less out to the ladder end [\\d.]+ m, listed before the ladder so it reaches a man in the\\n' +
  '\\t; same tick just before it \\(same outer radius\\); human\\.inc then skips the knock down for this burst \\[T\\]\\n' +
  '\\t\\{damage blastwave\\n\\t\\t\\{energy 0\\.000005\\}\\n\\t\\t\\{area 0 [\\d.]+\\}\\n\\t\\}\\n' +
  '\\t\\{damage add blastwave' + esc(C) + ': was \\{damage blastwave\\}, add keeps the marker above\\n', 'g');
function ammoFiles() {
  const out = [];
  (function walk(d) { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const p = path.join(d, e.name); if (e.isDirectory()) walk(p); else if (/\.ammo$/.test(e.name)) out.push(p); } })(STUFF);
  return out.sort();
}

// ---- human.inc ---------------------------------------------------------------------------------------------------------
const BRANCH = '\t\t{if not min_energy 0.00001\t{call "robz_kd_mark"}' + C + ': energy 0.00001 or less = the small round marker layer (or the last 0.17 % of a ladder): tag only, no roll\n\t\t\telse dead\t{call "blast_hit_main"}';
const BRANCH_OLD = '\t\t{if dead\t{call "blast_hit_main"}';
const SECTION_RE = /\t; ==== KNOCK DOWN v2 2026-12-03 \(knockdown_v2\.js\) =+\n(?:\t;[^\n]*\n)*\t\{on "robz_kd_mark"[^\n]*\n(?:\t\t[^\n]*\n)*\t\}\t;[^\n]*\n/g;

const jobs = [];
const raw = fs.readFileSync(INC, 'latin1');
crlf(raw, 'human.inc');
let t = raw.replace(/\r\n/g, '\n');
const nb = cnt(t, BRANCH);
if (nb > 1) throw new Error('human.inc: marker branch found ' + nb + ' times, refusing');
if (nb === 1) t = t.replace(BRANCH, () => BRANCH_OLD);
const ns = (t.match(SECTION_RE) || []).length;
if (ns > 1) throw new Error('human.inc: robz_kd_mark section found ' + ns + ' times, refusing');
if (ns === 1) t = t.replace(SECTION_RE, '');
for (const w of ['robz_kd_mark', 'robz_kd_small', 'robz_kd_mark_late', '0.000005'])
  if (t.includes(w)) throw new Error(`human.inc: "${w}" still present after removal, refusing`);
if (nb || ns) jobs.push([INC, t.replace(/\n/g, '\r\n'), `human.inc: branch ${nb}, section ${ns} removed, lines ${cnt(raw, '\n')} -> ${cnt(t, '\n')}`]);

for (const p of ammoFiles()) {
  const a = fs.readFileSync(p, 'latin1');
  if (!a.includes(AMARK)) continue;
  const rel = path.relative(ROOT, p);
  crlf(a, rel);
  const s = a.replace(/\r\n/g, '\n');
  const n = (s.match(AMMO_RE) || []).length;
  if (n !== 1) throw new Error(`${rel}: marker block found ${n} times (want 1), refusing`);
  const s2 = s.replace(AMMO_RE, '\t{damage blastwave\n');
  if (s2.includes(AMARK) || s2.includes('0.000005')) throw new Error(`${rel}: marker text left after removal, refusing`);
  jobs.push([p, s2.replace(/\n/g, '\r\n'), `ammo ${rel}: marker removed`]);
}
if (!jobs.length) { console.log('nothing to change: no v2 marker in human.inc or the ammo files'); process.exit(0); }
for (const j of jobs) console.log(j[2]);
console.log(`files to write: ${jobs.length}`);
if (!WRITE) { console.log('dry run: nothing written (use --write)'); process.exit(0); }
for (const [p, out] of jobs) fs.writeFileSync(p, Buffer.from(out, 'latin1'));
console.log('written');

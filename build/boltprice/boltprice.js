// boltprice.js - interim rifle shot times (RobZ Realism, 2026-12-05, job boltprice)
//
// Owner, 2026-12-05: "store this as a note. For now just move all bolts actions to 1.4 seconds except the lee
// enfield. Adjust for veteran appropriately. Adjust snipers to the similar rifles. SKS and johnson to 0.4 fire rate.
// Then recalculate the rifle firepower and apply the pricing table. Show me firepower and price of an array of
// german squads"
//
// What it does (stuff files under resource/set/stuff/rifle/, shot time recoveryTime only, reload and magazine kept):
//   - bolt rifles and carbines that inherit 2.2 s from rifle.pattern: own {recoveryTime 1.4}, bolt class bolt_r140
//   - their _vet items: 1.65 -> 1.05 s (x 0.75), bolt class bolt_r105
//   - de_lisle (bolt action): 0.6 -> 1.4 s, {Automatic} commented out (single shots)
//   - mosin_s_elite (scoped vet): 0.84 -> 1.05 s (x 0.75 of mosin_s 1.4), bolt class bolt_r105
//   - sks and johnson (Johnson M1941 RIFLE, not the LMG johnson_m1941_rifle): 0.6 -> 0.4 s
// Byte safe: read and write latin1, every anchor a whole line matched exactly once, each line keeps its own line
// end, files that already carry the "(boltprice)" mark are skipped (rerun safe). Fails loudly otherwise.
// Use: node build/boltprice/boltprice.js [--dry]
'use strict';
const fs = require('fs'), path = require('path');

const ROOT = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0', 'resource', 'set', 'stuff', 'rifle');
const DRY = process.argv.includes('--dry');
const MARK = '(boltprice)';
const QUOTE = [
  '; 2026-12-05 owner: "store this as a note. For now just move all bolts actions to 1.4 seconds except the lee enfield.',
  ';   Adjust for veteran appropriately. Adjust snipers to the similar rifles. SKS and johnson to 0.4 fire rate. Then',
  ';   recalculate the rifle firepower and apply the pricing table. Show me firepower and price of an array of german squads"',
];
const note = what => QUOTE.concat([';   ' + MARK + ' ' + what]);

// bolt rifles at 2.2 s from rifle.pattern: replace the bolt_r220 class line with recoveryTime 1.4 + bolt_r140
const BASE = ['zb_24rifle', 'feg_35m', 'feg_43m', 'mannlicher_m1895', 'carcano_m91', 'm91_carcano', 'm38_carcano',
  'm9138_carcano', 'mosin_fin', 'm1903', 'type38rifle', 'type38rifle_bayonet', 'type2rifle', 'type44_carbine'];
const VET = { mosin_fin_vet: 'mosin_fin', m1903_vet: 'm1903', type2rifle_vet: 'type2rifle', type38rifle_vet: 'type38rifle',
  type38rifle_bayonet_vet: 'type38rifle_bayonet' };

const JOBS = [];
for (const f of BASE) JOBS.push({ file: f, edits: [{
  re: /^\t\{tag "bolt_r220"\}\t; bolt animation speed class \(recoveryTime 2\.20s\)$/,
  lines: note('recoveryTime 1.4 set on the item; was 2.2 inherited from rifle.pattern, bolt class was bolt_r220.')
    .map(s => '\t' + s).concat(['\t{recoveryTime 1.4}', '\t{tag "bolt_r140"}\t; bolt animation speed class (recoveryTime 1.40s)']),
}] });
for (const [f, base] of Object.entries(VET)) JOBS.push({ file: f, edits: [
  { re: new RegExp('^\\t\\{recoveryTime 1\\.65\\}\\t; vet: x0\\.75 of ' + base + ' 2\\.20s$'),
    lines: note('vet x0.75 of ' + base + ' 1.40 s = 1.05; was 1.65 (x0.75 of 2.20), bolt class was bolt_r140.')
      .map(s => '\t' + s).concat(['\t{recoveryTime 1.05}\t; vet: x0.75 of ' + base + ' 1.40s']) },
  { re: /^\t\{tag "-bolt_r220" "bolt_r140"\}\t; .*$/,
    lines: ['\t{tag "-bolt_r140" "bolt_r105"}\t; bolt animation speed class (recoveryTime 1.05s); the base class is dropped so the vet has one class'] },
] });
JOBS.push({ file: 'de_lisle', edits: [
  { re: /^\t\{Automatic\}$/,
    lines: note('De Lisle is a bolt action carbine: single shots. {Automatic} made it cycle while the trigger was held;').concat([
      ';   commented out here. Was: {Automatic}', ';{Automatic}']).map(s => '\t' + s) },
  { re: /^\t\{recoveryTime 0\.6\}$/,
    lines: ['\t; ' + MARK + ' bolt action 1.4 s like the other bolt rifles; was 0.6', '\t{recoveryTime 1.4}'] },
] });
JOBS.push({ file: 'sniper/mosin_s_elite', edits: [
  { re: /^\t\{recoveryTime 0\.84\}$/,
    lines: note('elite = vet: x0.75 of mosin_s 1.40 s = 1.05; was 0.84 (x0.6), bolt class was bolt_r084.')
      .map(s => '\t' + s).concat(['\t{recoveryTime 1.05}']) },
  { re: /^\t\{tag "-bolt_r140" "bolt_r084"\}\t; .*$/,
    lines: ['\t{tag "-bolt_r140" "bolt_r105"}\t; bolt animation speed class (recoveryTime 1.05s); the base class is dropped so the vet has one class'] },
] });
for (const f of ['sks', 'johnson']) JOBS.push({ file: f, edits: [{
  re: /^\t\{recoveryTime 0\.60\}$/,
  lines: note('shot time 0.4 s; was 0.60 (rechargeTime and magazine unchanged).').map(s => '\t' + s).concat(['\t{recoveryTime 0.4}']),
}] });

let changed = 0, skipped = 0;
for (const job of JOBS) {
  const p = path.join(ROOT, job.file);
  const text = fs.readFileSync(p, 'latin1');
  if (text.includes(MARK)) { console.log('skip (already done)', job.file); skipped++; continue; }
  // split into [content, eol] pairs, keeping each line's own ending
  const parts = [];
  const re = /([^\r\n]*)(\r\n|\n|\r|$)/g;
  let m;
  while ((m = re.exec(text)) && !(m[0] === '' && m.index >= text.length)) { parts.push([m[1], m[2]]); if (m[2] === '') break; }
  for (const e of job.edits) {
    const hits = parts.map((x, i) => (e.re.test(x[0]) ? i : -1)).filter(i => i >= 0);
    if (hits.length !== 1) throw new Error(job.file + ': anchor ' + e.re + ' matched ' + hits.length + ' times');
    const i = hits[0], eol = parts[i][1] || '\r\n';
    parts.splice(i, 1, ...e.lines.map((s, k) => [s, k === e.lines.length - 1 ? parts[i][1] : eol]));
  }
  const out = parts.map(x => x[0] + x[1]).join('');
  if (/[Ā-￿]/.test(out)) throw new Error(job.file + ': non latin1 text');
  if (!DRY) fs.writeFileSync(p, out, 'latin1');
  console.log((DRY ? 'would change ' : 'changed ') + job.file);
  changed++;
}
console.log('files', JOBS.length, 'changed', changed, 'skipped', skipped, DRY ? '(dry run)' : '');

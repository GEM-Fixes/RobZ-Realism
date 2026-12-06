// mgcap2.js - RobZ Realism, job mgcap correction round (2026-12-05), on top of commit b3666a5b0 (mgcap.js)
// =================================================================================================================
// Owner, 2026-12-05: "no the safat and type 92 keep the same total ammo as the laffetes have but their magazine size
// was to go to 250"
//
// What it does (exact line replacements and two small inserts):
//   Breda-SAFAT stand   weapon breda_safat88 belt 50 -> 250, reload none (pattern 5 s) -> 9 s; def box 200 -> 500
//   Type 92 stand       weapon type92_hmg strip 30 -> 250, reload 1.5 -> 9 s; type92_stan_body.inc box 220 -> 500
//   Type 1 HMG stands   weapon type1hmg keeps 30 rounds and 1.5 s by explicit lines (it inherits type92_hmg);
//                       type1_stan box 220 -> 480, type1hmg_stan box 220 -> 1000 (back to before mgcap)
//   Italian supply      bredasafat_belt {max 200} -> {max 250} (2 lines; the German mg_mauser belt cap is 250)
// Total on board = gun 250 + box 500 = 750 = the MG 34 Lafette (mg34_lafette_body.inc: gun 250 + 400 + 100 AP).
//
// Usage: node build/mgcap/mgcap2.js [--dry]
// Rerun safe: a file that already carries the tag "mgcap2" is skipped. Byte safe: latin1 in and out, every line keeps
// its own line end, each anchor must match the expected number of times (else nothing is written for that file).
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const MOD = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0', 'resource');
const DRY = process.argv.includes('--dry');
const TAG = 'mgcap2';
const Q = '2026-12-05 owner: "no the safat and type 92 keep the same total ammo as the laffetes have but their magazine' +
  ' size was to go to 250" (job ' + TAG + ')';
const TOTAL = 'gun 250 + box 500 = 750 = MG 34 Lafette total (mg34_lafette_body.inc: gun 250, box 400 + 100 AP)';

// op: {file, find (regex on the line body), n (expected hits, default 1), set (body -> body) | after (body -> lines)}
const ops = [
  { file: 'set/stuff/mgun/breda_safat88', find: /^\t\{filling "ammo bredasafat_belt" 50\}\t; 2026-12-05 /,
    set: b => b.replace('" 50}', '" 250}') + `\t; ${Q}: belt (magazine) 250; ${TOTAL}; was 50` },
  { file: 'set/stuff/mgun/breda_safat88', find: /^\t\{filling "ammo bredasafat_belt" 250\}\t; /,
    after: () => [`\t{rechargeTime 9}\t; ${Q}: belt change 9 s like the 250-round tripod belts (mg34_mount_optic,` +
      ' vickers_mgun, maxim_mount, sg_43_mount); was none (pattern mgun 5 s, set for the 1000 belt)'] },
  { file: 'entity/-vehicle/cannon/bredasafat77_stan/bredasafat77_stan.def',
    find: /^\t\t\t\{item "ammo bredasafat_belt" 200\}\t; 2026-12-05 /,
    set: b => b.replace('" 200}', '" 500}') + `\t; ${Q}: ${TOTAL}; was 200` },
  { file: 'set/stuff/mgun/type92_hmg', find: /^\t\{filling "ammo type92_strip" 30\}$/,
    set: b => b.replace('" 30}', '" 250}') + `\t; ${Q}: magazine 250 on the owner word (the real gun fed 30-round` +
      ' strips); type1hmg keeps 30 by its own line; was 30' },
  { file: 'set/stuff/mgun/type92_hmg', find: /^\t\{rechargeTime 1\.5\}$/,
    set: b => b.replace('1.5}', '9}') + `\t; ${Q}: reload 9 s like the 250-round tripod belts; was 1.5 (one strip)` },
  { file: 'set/stuff/mgun/type1hmg', find: /^\{from "type92_hmg"$/,
    after: () => [
      `\t{filling "ammo type92_strip" 30}\t; ${Q}: Type 1 HMG not named by the owner, keeps its 30-round strip` +
        ' (type92_hmg went to 250); was 30 by inheritance',
      `\t{rechargeTime 1.5}\t; ${Q}: keeps its strip reload (type92_hmg went to 9 s); was 1.5 by inheritance`] },
  { file: 'entity/-vehicle/mg_tripods/type92_stan/type92_stan_body.inc',
    find: /^\t\t\{item "ammo type92_strip" 220\}\t; 2026-12-05 /,
    set: b => b.replace('" 220}', '" 500}') + `\t; ${Q}: ${TOTAL} (type92_stan, type92_stan_mohpa); was 220` },
  { file: 'entity/-vehicle/mg_tripods/type92_stan/type1_stan.def',
    find: /^\t\t\t\{item "ammo type92_strip" 220\}\t; 2026-12-04 /,
    set: b => b.replace('" 220}', '" 480}') + `\t; ${Q}: Type 1 HMG not named, back to 480 (before mgcap); was 220` },
  { file: 'entity/-vehicle/cannon/mg42_stan/type1hmg_stan.def',
    find: /^\t\t\t\{item "ammo type92_strip" 220\}\t; 2026-12-04 /,
    set: b => b.replace('" 220}', '" 1000}') + `\t; ${Q}: Type 1 HMG not named, back to 1000 (before mgcap); was 220` },
  { file: 'properties/resupply_generic.inc', n: 2,
    find: /^\t\t\t\{item "bredasafat_belt" "ammo" 100 \{max 200\}\}$/,
    set: b => b.replace('{max 200}', '{max 250}') + `\t; ${Q}: Italian cap raised to the German MG belt cap` +
      ' (mg_mauser belt max 250, owner "Adjust mg ammo resupplies to 250 max"); was max 200' },
];

function load(abs) {
  const parts = fs.readFileSync(abs, 'latin1').split('\n');
  return { abs, body: parts.map(p => p.replace(/\r$/, '')), cr: parts.map(p => p.endsWith('\r')) };
}
function save(f) {
  fs.writeFileSync(f.abs, Buffer.from(f.body.map((b, i) => b + (f.cr[i] ? '\r' : '')).join('\n'), 'latin1'));
}

const files = [...new Set(ops.map(o => o.file))];
let changed = 0;
for (const rel of files) {
  const f = load(path.join(MOD, rel));
  if (f.body.some(b => b.includes(`job ${TAG}`))) { console.log('skip (already done) ' + rel); continue; }
  for (const o of ops.filter(x => x.file === rel)) {
    const hits = [];
    f.body.forEach((b, i) => { if (o.find.test(b)) hits.push(i); });
    if (hits.length !== (o.n || 1)) throw new Error(`${rel}: anchor ${o.find} matched ${hits.length} times: stop, file not written`);
    for (const i of hits.slice().reverse()) {
      if (o.set) {
        const nb = o.set(f.body[i]);
        console.log(`${rel}:${i + 1}\n  was: ${f.body[i].trim().slice(0, 110)}\n  now: ${nb.trim().slice(0, 110)}`);
        f.body[i] = nb;
      } else {
        const add = o.after(f.body[i]);
        f.body.splice(i + 1, 0, ...add); f.cr.splice(i + 1, 0, ...add.map(() => f.cr[i]));
        console.log(`${rel}:${i + 2} + ${add.length} line(s): ${add[0].trim().slice(0, 100)}`);
      }
      changed++;
    }
  }
  for (const b of f.body) if (b.includes(`job ${TAG}`) && /'/.test(b)) throw new Error(rel + ': apostrophe in a new comment');
  if (!DRY) save(f);
}
console.log(`${DRY ? 'dry run: ' : ''}${changed} edit(s)`);

// mgcap.js - RobZ Realism, job mgcap (2026-12-05)
// =================================================================================================================
// Owner, 2026-12-05: "Adjust breda safat and type 92 heavy mg to max ammo of 250. Increase breda safat price to
// mg34 stan/laffette price. Check breda saffat abm. Increase t70 prices by 20mp."
//
// What it does (each edit is one exact line replacement):
//   1. Ammunition cap 250 (gun load + box = 250 at start; resupply never fills past the box stock, see the notes):
//      Breda-SAFAT 7.7 mm on stand  weapon breda_safat88 belt 1000 -> 50, def box 1000 -> 200
//      Type 92 HMG (type92_stan, type92_stan_mohpa via type92_stan_body.inc) box 480 -> 220 (+ 30 strip in the gun)
//      Type 1 HMG on the Type 92 tripod (type1_stan) box 480 -> 220, Type 1 HMG on stand (type1hmg_stan) 1000 -> 220
//   2. Breda-SAFAT card (axis_minor 1944 list): cost and score 75 -> 130 (ger 1944 MG 34 Lafette card, buy 1)
//   4. T-70 MP cards: cost and score + 20 (rus 42, rus 43, rus 44-45, rus_guard 43-45)
// Item 3 (abm) changes nothing: no tripod or stand machine gun has an abm macro (records).
//
// Usage: node build/mgcap/mgcap.js [--dry]
// Rerun safe: a line that already carries the mgcap comment is skipped. Byte safe: latin1 in and out, every line
// keeps its own line end, each anchor must match exactly once (else the file is not written and the script stops).
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const MOD = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0', 'resource');
const DRY = process.argv.includes('--dry');
const D = '2026-12-05';
const Q_AMMO = 'owner: "Adjust breda safat and type 92 heavy mg to max ammo of 250."';
const Q_PRICE = 'owner: "Increase breda safat price to mg34 stan/laffette price."';
const Q_T70 = 'owner: "Increase t70 prices by 20mp."';
const TAG = 'job mgcap';

const CAP_NOTE = 'gun load + box = 250 at start; resupply fills gun + box up to the box stock (eSupplyZoneExtender.cpp:394-401)';

// each edit: file, test (line body before the change), replace (body -> new body)
const edits = [
  {
    file: 'set/stuff/mgun/breda_safat88',
    test: b => /^\s*\{filling "ammo bredasafat_belt" 1000\}\s*$/.test(b),
    to: b => b.replace('1000}', '50}') + `\t; ${D} ${Q_AMMO} ${TAG}: belt 50 [E] + 200 in the box = 250; ${CAP_NOTE}; was 1000`,
  },
  {
    file: 'entity/-vehicle/cannon/bredasafat77_stan/bredasafat77_stan.def',
    test: b => /^\s*\{item "ammo bredasafat_belt" 1000\}\s*$/.test(b),
    to: b => b.replace('1000}', '200}') + `\t; ${D} ${Q_AMMO} ${TAG}: 200 + belt 50 in the gun = 250; Italian boxes serve up to max 200; was 1000`,
  },
  {
    file: 'entity/-vehicle/mg_tripods/type92_stan/type92_stan_body.inc',
    test: b => /^\s*\{item "ammo type92_strip" 480\}\s*$/.test(b),
    to: b => b.replace('480}', '220}') + `\t; ${D} ${Q_AMMO} ${TAG}: 220 + strip 30 in the gun = 250 (type92_stan, type92_stan_mohpa); ${CAP_NOTE}; was 480`,
  },
  {
    file: 'entity/-vehicle/mg_tripods/type92_stan/type1_stan.def',
    test: b => /^\s*\{item "ammo type92_strip" 480\}\t; 2026-12-04 owner: "use actual sources for where AP was given out"/.test(b),
    to: b => b.replace('480}', '220}') + `\t; ${D} ${Q_AMMO} ${TAG}: Type 1 HMG on the Type 92 tripod, same weapon file family (type1hmg from type92_hmg): 220 + strip 30 in the gun = 250; was 480`,
  },
  {
    file: 'entity/-vehicle/cannon/mg42_stan/type1hmg_stan.def',
    test: b => /^\s*\{item "ammo type92_strip" 1000\}\t; 2026-12-04 owner: "use actual sources for where AP was given out"/.test(b),
    to: b => b.replace('1000}', '220}') + `\t; ${D} ${Q_AMMO} ${TAG}: Type 1 HMG on stand, same weapon file family (type1hmg from type92_hmg): 220 + strip 30 in the gun = 250; was 1000`,
  },
  {
    file: 'set/multiplayer/units/axis_minor/vehicles.set',
    test: b => /^\("unit_vehicle_supporters" side\(axis_minor\) name\(bredasafat77_stan\) .* score\(75\) .* cost\(75\) /.test(b),
    to: b => b.replace('score(75)', 'score(130)').replace('cost(75)', 'cost(130)') +
      `\t; ${D} ${Q_PRICE} ${TAG}: MG 34 Lafette prices ger 150 (40-43, 45), ger 1944 130 (buy 1, x2 195), ger2 140, ger_ss 165;` +
      ' this is the 1944 list, so the ger 1944 MG 34 Lafette card 130; kill score = cost; was cost(75) score(75)',
  },
  t70('set/multiplayer/units/rus/vehicles_42.set', 'rus', 't70', 280),
  t70('set/multiplayer/units/rus/vehicles_43.set', 'rus', 't70', 280),
  t70('set/multiplayer/units/rus/vehicles_44-45.set', 'rus', 't70', 230),
  t70('set/multiplayer/units/rus_guard/vehicles_43-45.set', 'rus_guard', 't70_guard', 330),
];

function t70(file, side, name, old) {
  const nw = old + 20;
  const re = new RegExp(`^\\("unit_tank" side\\(${side}\\) name\\(${name}\\) .* score\\(${old}\\) .* cost\\(${old}\\) `);
  return {
    file,
    test: b => re.test(b),
    to: b => b.replace(`score(${old})`, `score(${nw})`).replace(`cost(${old})`, `cost(${nw})`) +
      `\t; ${D} ${Q_T70} ${TAG}: MP cost + 20, kill score = cost; was cost(${old}) score(${old})`,
  };
}

function load(abs) {
  const text = fs.readFileSync(abs, 'latin1');
  const parts = text.split('\n');
  return { abs, body: parts.map(p => p.replace(/\r$/, '')), cr: parts.map(p => p.endsWith('\r')) };
}
function save(f) {
  fs.writeFileSync(f.abs, Buffer.from(f.body.map((b, i) => b + (f.cr[i] ? '\r' : '')).join('\n'), 'latin1'));
}

const byFile = new Map();
for (const e of edits) { if (!byFile.has(e.file)) byFile.set(e.file, []); byFile.get(e.file).push(e); }
let changed = 0, skipped = 0;
for (const [rel, list] of byFile) {
  const f = load(path.join(MOD, rel));
  let dirty = false;
  for (const e of list) {
    const hits = [], done = [];
    f.body.forEach((b, i) => { if (e.test(b)) hits.push(i); });
    if (hits.length === 0) {
      // rerun: the line is already changed when one line carries the job tag and the cap / price
      // (each file holds one edit of this job, so a line with the job tag means this edit is in)
      f.body.forEach((b, i) => { if (b.includes(TAG)) done.push(i); });
      if (done.length >= 1) { skipped++; console.log(`skip (already done) ${rel}:${done[0] + 1}`); continue; }
    }
    if (hits.length !== 1) throw new Error(`${rel}: anchor matched ${hits.length} times (want 1): stop, file not written`);
    const i = hits[0];
    const nb = e.to(f.body[i]);
    if (/'/.test(nb.slice(f.body[i].length))) throw new Error(`${rel}: apostrophe in the new comment`);
    console.log(`${rel}:${i + 1}\n  was: ${f.body[i].trim().slice(0, 200)}\n  now: ${nb.trim().slice(0, 200)}`);
    f.body[i] = nb; dirty = true; changed++;
  }
  if (dirty && !DRY) save(f);
}
console.log(`${DRY ? 'dry run: ' : ''}${changed} line(s) changed, ${skipped} already done`);

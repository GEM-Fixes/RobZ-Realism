// boltprice_model.js - rifle MP tables by rule B after the interim shot times (RobZ Realism, 2026-12-05, job boltprice)
//
// Owner, 2026-12-05: "... Then recalculate the rifle firepower and apply the pricing table ..." (full quote in the
// comment written into the model). Rule B (priceadvice): rifles low unchanged; medium, high, vet = low x factor,
// factor = square root of (tier index / rifles low index) at level 4, rounded to 0.5; vet only for L5 - L10.
// Index = damage randomizer model of priceadvice (E:\arsenal-tmp\wave23\boltprice\fp\new\perf_rand.json).
// Byte safe: latin1 in and out, anchors (tier line + mp line) matched exactly once, line ends kept, rerun safe.
// Use: node build/boltprice/boltprice_model.js [--dry]
'use strict';
const fs = require('fs'), path = require('path');
const FILE = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0', 'resource', 'set', 'multiplayer', 'units',
  'price_model.inc');
const DRY = process.argv.includes('--dry');
const MARK = 'job boltprice';
// index at level 4 (Mauser K98 L4 = 1.00) after the new shot times: low 1.052, medium 1.627, high 2.228, vet 1.226
const ROWS = [
  { tier: '{tier "medium" {label "medium(lee enfeild)"}', old: '10 11 13 13 15 18 21 22 23 24',
    now: '8.5 10 11 11 12.5 13.5 15 16 17.5 18.5', why: 'factor 1.2436 = sqrt(1.627 / 1.052)' },
  { tier: '{tier "high" {label "high (semi auto)"}', old: '9 9 13 13 15 18 21 22 23 24',
    now: '10 11.5 13 13 14.5 16 17.5 19 20.5 22', why: 'factor 1.4553 = sqrt(2.228 / 1.052)' },
  { tier: '{tier "vet" {label "vet rifles"}', old: '-1 -1 -1 -1 14 16 18 20 22 24',
    now: '-1 -1 -1 -1 11 12 13 14 15 16', why: 'factor 1.0795 = sqrt(1.226 / 1.052), L5 - L10 only' },
];
const QUOTE = '"store this as a note. For now just move all bolts actions to 1.4 seconds except the lee enfield. Adjust for '
  + 'veteran appropriately. Adjust snipers to the similar rifles. SKS and johnson to 0.4 fire rate. Then recalculate the rifle '
  + 'firepower and apply the pricing table. Show me firepower and price of an array of german squads"';

let text = fs.readFileSync(FILE, 'latin1');
if (text.includes(MARK)) { console.log('skip: model already carries', MARK); process.exit(0); }
for (const r of ROWS) {
  const re = new RegExp('(\\t\\t' + r.tier.replace(/[.*+?^${}()|[\]\\]/g, '\\$&') + '(\\r?\\n))(\\t\\t\\t)\\{mp '
    + r.old.replace(/[.]/g, '\\.') + '\\}(\\r?\\n)', 'g');
  const hits = [...text.matchAll(re)];
  if (hits.length !== 1) throw new Error('anchor ' + r.tier + ' matched ' + hits.length + ' times');
  const m = hits[0], eol = m[4], ind = m[3];
  const rep = m[1]
    + ind + '; 2026-12-05 ' + MARK + ', owner 2026-12-05: ' + QUOTE + eol
    + ind + ';   Rule B (priceadvice): rifles low x ' + r.why + ', rounded to 0.5, index from the damage randomizer model'
    + ' with the new shot times. Was {mp ' + r.old + '}' + eol
    + ind + '{mp ' + r.now + '}' + eol;
  text = text.slice(0, m.index) + rep + text.slice(m.index + m[0].length);
}
if (/'/.test(QUOTE)) throw new Error('apostrophe in comment');
if (!DRY) fs.writeFileSync(FILE, text, 'latin1');
console.log(DRY ? 'would write' : 'wrote', FILE);

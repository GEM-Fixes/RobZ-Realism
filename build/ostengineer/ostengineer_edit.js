// ostengineer_edit.js - RobZ Realism, job ostengineer (2026-12-05)
// =================================================================================================================
// Owner, 2026-12-05: "Add missing shovels to ostfront engineering truck, its engineering truck and mine disposal
// experts should be 150% of other factions prices". Clarified: "ostfront is ger2. Add a rule to this".
//
// Usage (node only, from any folder):
//   node ostengineer_edit.js model            A: shovels into the ger2 engineering truck def, price rule into
//                                             price_model.inc (class engineer_truck + side_factor ger2)
//   node ostengineer_edit.js prices <calc.json>
//                                             B: cost(N) of the ger2 sappers card and cost(N) + score(N) of the
//                                             ger2 engineering truck card, N read from the price calculator
//                                             output (tools/pricecalc calc --json), never typed here
// Byte safe: files read and written as latin1, every line keeps its own line end, each anchor must match exactly
// once (else the script stops and writes nothing for that file). Running a phase twice stops on the anchor check.
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const MOD = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0');
const OWNER = 'owner: "Add missing shovels to ostfront engineering truck, its engineering truck and mine disposal experts should be 150% of other factions prices", "ostfront is ger2. Add a rule to this"';
const DEF = path.join(MOD, 'resource/entity/-vehicle/car/blitz3_6eng/blitz3_6eng_ger2.def');
const MODEL = path.join(MOD, 'resource/set/multiplayer/units/price_model.inc');
const SQUADS = path.join(MOD, 'resource/set/multiplayer/units/ger2/squads.set');
const VEH = path.join(MOD, 'resource/set/multiplayer/units/ger2/vehicles_all.set');

function load(abs) {
  const text = fs.readFileSync(abs, 'latin1');
  const parts = text.split('\n');
  return { abs, parts, body: parts.map(p => p.replace(/\r$/, '')), cr: parts.map(p => p.endsWith('\r')) };
}
function save(f) {
  fs.writeFileSync(f.abs, Buffer.from(f.body.map((b, i) => b + (f.cr[i] ? '\r' : '')).join('\n'), 'latin1'));
}
// index of the one line whose body (no line end) passes test; stops when there is not exactly one
function one(f, test, what) {
  const hits = [];
  f.body.forEach((b, i) => { if (test(b)) hits.push(i); });
  if (hits.length !== 1) throw new Error(`${path.basename(f.abs)}: anchor "${what}" matched ${hits.length} times (want 1): nothing written`);
  return hits[0];
}
// insert lines before index i, each with the line end of line i
function insertBefore(f, i, lines) {
  f.body.splice(i, 0, ...lines);
  f.cr.splice(i, 0, ...lines.map(() => f.cr[i]));
}
function insertAfter(f, i, lines) {
  f.body.splice(i + 1, 0, ...lines);
  f.cr.splice(i + 1, 0, ...lines.map(() => f.cr[i]));
}

function phaseModel() {
  // 1. def: the trench spades every other engineering truck carries (same item, count and cell)
  const d = load(DEF);
  if (d.body.some(b => /"trench_spade"/.test(b))) throw new Error('def already holds trench_spade: nothing written');
  const at = one(d, b => b.trim() === '{item "barbwire_kit" 1 {cell 2 4}}', 'barbwire_kit cell 2 4');
  const ind = /^\s*/.exec(d.body[at])[0];
  insertBefore(d, at, [ind + '{item "trench_spade" 10 {cell 2 4}}\t; 2026-12-05 ' + OWNER +
    ' - same item, count and cell as the other engineering trucks (blitz3_6eng, bedford_eng, gmc_eng, zis5eng, isuzutx40_eng);' +
    ' was no trench_spade (the barbwire_kit at cell 2 4 has no inventory size and stays)']);
  // 2. price model: class engineer_truck (vehicle cards) and the ger2 side factor 1.5
  const m = load(MODEL);
  if (m.body.some(b => /side_factor/.test(b))) throw new Error('price_model.inc already has a side_factor: nothing written');
  const k = one(m, b => /^\s*\{hand_priced "kamikaze" /.test(b), 'hand_priced kamikaze');
  const mi = /^\s*/.exec(m.body[k])[0];
  insertAfter(m, k, [
    mi + '; 2026-12-05 job ostengineer. Owner 2026-12-05: "Add missing shovels to ostfront engineering truck, its engineering truck',
    mi + '; and mine disposal experts should be 150% of other factions prices", then "ostfront is ger2. Add a rule to this".',
    mi + '; Standing rule: Ostfront = side ger2. The ger2 engineering truck and the ger2 mine disposal experts (2-man sappers) cost',
    mi + '; 1.5 x the price the other sides pay for the same card kind in the same years (the most common one), worked out by the',
    mi + '; calculator ({side_factor}). New class engineer_truck ({vehicles 1}: vehicle cards); was: no such class, every',
    mi + '; engineering truck a plain hand priced vehicle card at 250, ger2 sappers 100.',
    mi + '{hand_priced "engineer_truck" {label "engineering truck"} {cards "^blitz3_6eng" "^bedford_eng$" "^zis5eng" "^gmc_eng$" "^isuzutx40_eng$"} {vehicles 1} {why "owner 2026-12-05: engineering trucks, hand priced vehicle cards; class named for the ger2 side factor"}}',
    mi + '{side_factor "ger2_ostfront_engineers" {sides "ger2"} {classes "engineer_truck" "mine_disposal"} {factor 1.5} {why "owner 2026-12-05: ostfront is ger2; its engineering truck and mine disposal experts should be 150% of other factions prices"}}',
  ]);
  save(d); save(m);
  console.log('model: def +1 line (trench_spade 10 at cell 2 4), price_model.inc +8 lines (class engineer_truck, side_factor ger2_ostfront_engineers)');
}

function phasePrices(jsonPath) {
  const j = JSON.parse(fs.readFileSync(jsonPath, 'utf8'));
  const pick = (file, name) => {
    const xs = j.cards.filter(c => c.file.replace(/\\/g, '/').endsWith(file) && c.name === name);
    if (xs.length !== 1) throw new Error(`calculator output: ${name} in ${file} found ${xs.length} times`);
    const c = xs[0];
    if (!c.sideFactor || typeof c.calc !== 'number') throw new Error(`calculator output: ${name} has no side factor price`);
    return c;
  };
  const sap = pick('units/ger2/squads.set', 'sappers(ger2)');
  const trk = pick('units/ger2/vehicles_all.set', 'blitz3_6eng_ger2');
  const edits = [
    { abs: SQUADS, c: sap, name: 'name(sappers)', score: false },
    { abs: VEH, c: trk, name: 'name(blitz3_6eng_ger2)', score: true },
  ];
  for (const e of edits) {
    const f = load(e.abs);
    const i = one(f, b => /^\s*\(/.test(b) && b.includes('side(ger2)') && b.includes(e.name + ' '), e.name);
    const line = f.body[i];
    const code = line.replace(/\)\s*;.*$/, ')');
    const cm = /\bcost\(\s*(-?[\d.]+)\s*\)/g, costs = [...code.matchAll(cm)];
    if (costs.length !== 1) throw new Error(`${e.name}: ${costs.length} cost() on the line`);
    const old = Number(costs[0][1]);
    if (old !== e.c.cost) throw new Error(`${e.name}: live cost ${old} but the calculator read ${e.c.cost}: stop`);
    const N = Math.round(e.c.calc);
    const sf = e.c.sideFactor;
    let newCode = code.replace(/\bcost\(\s*-?[\d.]+\s*\)/, `cost(${N})`);
    let was = `cost(${old})`;
    if (e.score) {
      const sm = [...newCode.matchAll(/\bscore\(\s*(-?[\d.]+)\s*\)/g)];
      if (sm.length !== 1) throw new Error(`${e.name}: ${sm.length} score() on the line`);
      newCode = newCode.replace(/\bscore\(\s*-?[\d.]+\s*\)/, `score(${N})`);
      was += ` score(${sm[0][1]})`;
    }
    const tail = line.slice(code.length);
    f.body[i] = newCode + tail + `\t; 2026-12-05 ${OWNER} - price from the calculator rule side_factor ${sf.id}: ${sf.factor} x ${sf.base}` +
      ` (the price every other side pays for this card kind in years ${sf.years.join(' ')}) = ${N}` + (e.score ? ', kill score = cost (owner rule BALANCE.md 0b)' : '') + `; was ${was}`;
    save(f);
    console.log(`${path.relative(MOD, e.abs).replace(/\\/g, '/')}:${i + 1} ${e.name}: ${was} -> cost(${N})${e.score ? ' score(' + N + ')' : ''} (base ${sf.base}, other prices ${sf.prices.join(' ')}, ${sf.others.length} cards)`);
  }
}

const cmd = process.argv[2];
if (cmd === 'model') phaseModel();
else if (cmd === 'prices' && process.argv[3]) phasePrices(process.argv[3]);
else { process.stderr.write('usage: node ostengineer_edit.js model | prices <calc.json>\n'); process.exit(2); }

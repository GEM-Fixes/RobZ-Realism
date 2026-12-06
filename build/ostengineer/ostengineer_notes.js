// ostengineer_notes.js - RobZ Realism, job ostengineer (2026-12-05): note entries for the Ostfront engineering change
// Owner, 2026-12-05: "Add missing shovels to ostfront engineering truck, its engineering truck and mine disposal experts
// should be 150% of other factions prices", then "ostfront is ger2. Add a rule to this".
// Usage: node ostengineer_notes.js <HH:MM>   (inserts once; stops when an anchor is not found exactly once or the entry is there)
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.resolve(__dirname, '..', '..');
const STAMP = process.argv[2];
if (!/^\d\d:\d\d$/.test(STAMP || '')) { process.stderr.write('usage: node ostengineer_notes.js <HH:MM>\n'); process.exit(2); }

const Q1 = '"Add missing shovels to ostfront engineering truck, its engineering truck and mine disposal experts';
const Q2 = 'should be 150% of other factions prices"';

function edit(rel, fn) {
  const abs = path.join(ROOT, rel);
  const text = fs.readFileSync(abs, 'latin1');
  const eol = /\r\n/.test(text) ? '\r\n' : '\n';
  const out = fn(text, eol);
  for (const l of out.split(/\r?\n/)) if (l.length > 120 || /[^\x00-\x7f]/.test(l)) { if (!text.includes(l)) throw new Error(rel + ': new line over 120 or not ASCII: ' + l); }
  if (process.env.DRY) { console.log('dry ok ' + rel); return; }
  fs.writeFileSync(abs, Buffer.from(out, 'latin1'));
  console.log('written ' + rel);
}
const once = (text, anchor, rel) => { const n = text.split(anchor).length - 1; if (n !== 1) throw new Error(rel + ': anchor found ' + n + ' times: ' + anchor.slice(0, 60)); return text.indexOf(anchor); };
const block = (lines, eol) => lines.join(eol) + eol;
const pad = (s, n) => { if (s.length > n) throw new Error('cell too long: ' + s); return s + ' '.repeat(n - s.length); };

// ---- CHANGES.md: before the first "## " heading
const changes = [
  '## Ostfront (ger2) engineering truck: shovels added; truck and mine disposal at 1.5 x other sides (2026-12-05, not run)',
  '',
  'Owner 2026-12-05: ' + Q1,
  Q2 + ', then "ostfront is ger2. Add a rule to this".',
  '- blitz3_6eng_ger2.def (the ger2 engineering truck, card blitz3_6eng_ger2): {item "trench_spade" 10 {cell 2 4}} added,',
  '  as every other engineering truck carries (blitz3_6eng, bedford_eng, gmc_eng, zis5eng, isuzutx40_eng). That was the',
  '  only item missing; its two extra barbed wire kits stay. Crew (vehicle_supporter) and ost_saper kits already match.',
  '- Prices from a new price model rule (price_model.inc and tools/pricecalc): side_factor "ger2_ostfront_engineers" =',
  '  1.5 x the price the other sides pay for the same card kind in the same years; new hand priced class engineer_truck.',
  '  ger2 sappers (mine disposal, 2 men) cost 100 -> 105 (all seven other sides pay 70 in 1944-45); ger2 engineering',
  '  truck cost 250 -> 375 and kill score 250 -> 375 (every other side pays 250). CP and cooldown unchanged.',
  '- Standing rule: Ostfront = side ger2. pricecheck --sync / --check OK (769 cards), scorecheck --check OK.',
  '- Notes N-270; BALANCE 0zzzzzy; notes/robz-price-rule.md; records E:/arsenal-tmp/wave23/ostengineer.records.md.',
  '',
];
edit('CHANGES.md', (t, eol) => {
  if (t.includes('ger2_ostfront_engineers')) throw new Error('CHANGES.md: entry already there');
  const i = t.search(/^## /m); if (i < 0) throw new Error('CHANGES.md: no ## heading');
  return t.slice(0, i) + block(changes, eol) + t.slice(i);
});

// ---- BALANCE.md: index line + section before the first "## 0zzzz" section
const W = [24, 30, 10, 10, 22];
const row = cs => '| ' + cs.map((c, k) => pad(c, W[k])).join(' | ') + ' |';
const sec = [
  '## 0zzzzzy. Ostfront (ger2): engineering truck shovels; truck and mine disposal experts at 1.5 x other sides',
  '',
  'Owner 2026-12-05: ' + Q1,
  Q2 + '. Clarified the same day: "ostfront is ger2. Add a rule to this".',
  'Standing rule: Ostfront = side ger2. The ger2 engineering truck and the ger2 mine disposal experts (2-man sappers)',
  'cost 1.5 x the price the other sides pay for the same card kind in the same years (the most common price), worked',
  'out by the price calculator: price_model.inc {side_factor "ger2_ostfront_engineers"} with the new hand priced class',
  'engineer_truck (vehicle cards). Nothing here has run in the game [T]. Open: notes/robz-open-items.md N-270.',
  'Records: E:\\arsenal-tmp\\wave23\\ostengineer.records.md. Undo: E:\\arsenal-tmp\\wave23\\ostengineer\\orig\\ or git.',
  '',
  row(['file (units/ or entity)', 'card / item', 'was', 'now', 'other sides pay']),
  row(W.map(n => '-'.repeat(n))),
  row(['ger2/squads.set', 'sappers (mine disposal)', 'cost 100', 'cost 105', '70 (7 sides, 1944-45)']),
  row(['ger2/vehicles_all.set', 'blitz3_6eng_ger2 (eng. truck)', 'cost 250', 'cost 375', '250 (all sides)']),
  row(['same line', 'kill score (= cost, 0b)', 'score 250', 'score 375', '-']),
  row(['blitz3_6eng_ger2.def', 'trench_spade 10, cell 2 4', 'none', 'added', 'all 5 other trucks']),
  '',
  'The other engineering trucks (blitz3_6eng, bedford_eng, gmc_eng, zis5eng, isuzutx40_eng) carry trench_spade 10 at',
  'cell 2 4; the ger2 truck had two more barbed wire kits instead (kept, they take no inventory cells). Crew and',
  'mine disposal kits already matched. 1940-43 sapper cards cost 50 and are not compared (ger2 is a 1944-45 army).',
  'CP (points) and cooldown unchanged. Game checks [T]: ger2 engineering truck buy panel 375 and its inventory shows',
  'the 10 spades with all other items; ger2 sappers buy panel 105; killing the truck scores 375.',
  '',
];
edit('BALANCE.md', (t, eol) => {
  if (t.includes('0zzzzzy.')) throw new Error('BALANCE.md: 0zzzzzy already there');
  const h = '## Topics (newest first)' + eol;
  let i = once(t, h, 'BALANCE.md') + h.length;
  t = t.slice(0, i) + '0zzzzzy. Ostfront (ger2): engineering truck shovels; truck and mine disposal at 1.5 x other sides (2026-12-05)' + eol + t.slice(i);
  const j = t.search(/^## 0zzzz/m); if (j < 0) throw new Error('BALANCE.md: no ## 0zzzz section');
  return t.slice(0, j) + block(sec, eol) + t.slice(j);
});

// ---- notes/robz-price-rule.md: table row + standing rule section at the end
edit('notes/robz-price-rule.md', (t, eol) => {
  if (t.includes('side_factor')) throw new Error('robz-price-rule.md: already has side_factor');
  const a = '| {crew_out ...}     | transport driver left out of the member sum (the add-on includes him)         |' + eol;
  const i = once(t, a, 'robz-price-rule.md') + a.length;
  const r = '| ' + pad('{side_factor} ...', 18) + ' | ' + pad('side factor rule: {base} = price other sides pay, {factor} 1.5 (ger2 only)', 77) + ' |' + eol;
  t = t.slice(0, i) + r + t.slice(i);
  const s = [
    '',
    '## Ostfront = ger2: engineering truck and mine disposal at 1.5 x other sides (2026-12-05, job ostengineer)',
    '',
    'Owner, 2026-12-05: ' + Q1,
    Q2 + ', then "ostfront is ger2. Add a rule to this".',
    '',
    'Standing rule: "Ostfront" (also "Ost front", "Osfront") is the side ger2. The ger2 engineering truck',
    '(blitz3_6eng_ger2) and the ger2 mine disposal experts (sappers, 2 men) cost 1.5 x what the other sides pay for the',
    'same card kind in the same years. The calculator works it out: price_model.inc',
    '{side_factor "ger2_ostfront_engineers" {sides "ger2"} {classes "engineer_truck" "mine_disposal"} {factor 1.5}}.',
    'Base = the most common live price of that class on the other sides in the card years (file name years, else the',
    'year tags); a hand priced class, so the base is itself a set specialist price. engineer_truck is a new hand priced',
    'class of vehicle cards ({vehicles 1}). The sappers comment line reads',
    '  ;{price {rule squad} {hand "mine_disposal"} {side_factor "ger2_ostfront_engineers"} {base 70} {factor 1.5} {cost 105}}',
    'The truck is a vehicle card: no comment line; its card line comment names the rule, and score = cost (BALANCE 0b).',
    'If another side changes its sapper or truck price, rerun the calculator and set the two ger2 cards again.',
  ];
  for (const l of s) if (l.length > 120) throw new Error('long: ' + l);
  return t.replace(/(\r?\n)*$/, '') + eol + block(s, eol);
});

// ---- notes/robz-price-model-current.md: section 9, after the kamikaze paragraph
edit('notes/robz-price-model-current.md', (t, eol) => {
  if (t.includes('side_factor')) throw new Error('robz-price-model-current.md: already has side_factor');
  const a = '## 10. Worked examples';
  const i = once(t, a, 'robz-price-model-current.md');
  const s = [
    'Owner, 2026-12-05 (job ostengineer):',
    Q1,
    Q2 + ', then "ostfront is ger2. Add a rule to this". Eighth class engineer_truck',
    '(vehicle cards: blitz3_6eng*, bedford_eng, zis5eng*, gmc_eng, isuzutx40_eng, all 250) and the rule',
    '{side_factor "ger2_ostfront_engineers"}: ger2 cards of the classes engineer_truck and mine_disposal cost 1.5 x the',
    'most common price the other sides pay in the same years. ger2 sappers 100 -> 105 (others 70), ger2 engineering truck',
    '250 -> 375 (others 250). Rule text: robz-price-rule.md. [T]',
    '',
  ];
  return t.slice(0, i) + block(s, eol) + t.slice(i);
});

// ---- notes/robz-open-items.md: block N-270 before the Results line
edit('notes/robz-open-items.md', (t, eol) => {
  if (/N-270 /.test(t)) throw new Error('robz-open-items.md: N-270 already used');
  const a = '                  Results: to be added here. Not started: armorview gap L-22';
  const i = once(t, a, 'robz-open-items.md');
  const I = '                  ';
  const s = [
    '            N-270 RESULT ' + STAMP + ' 2026-12-05 Ostfront engineering truck, mine disposal (job ostengineer).',
    I + 'Owner: "Add missing shovels to ostfront engineering truck, its engineering truck and mine',
    I + 'disposal experts should be 150% of other factions prices", then "ostfront is ger2. Add a rule',
    I + 'to this". DONE [T]: blitz3_6eng_ger2.def + trench_spade 10 at cell 2 4 (as all 5 other',
    I + 'engineering trucks; the only item missing). New price rule {side_factor "ger2_ostfront_engineers"}',
    I + '1.5 + class engineer_truck in price_model.inc and tools/pricecalc (rules, model, calc, test).',
    I + 'ger2 sappers 100 -> 105 (others 70), ger2 truck 250 -> 375, score 375. pricecheck OK 769,',
    I + 'scorecheck OK, pricecalc test PASS. Standing rule Ostfront = ger2 in BALANCE 0zzzzzy and',
    I + 'robz-price-rule.md. OPEN: (1) the spade shares cell 2 4 with a barbed wire kit that has no',
    I + 'inventory size [I]; my pick keep, check the truck inventory in game. (2) robz.rules.inc lacks',
    I + 'the kamikaze class the model has (older gap); my pick add it in a tools job. Game checks: ger2',
    I + 'buy panel truck 375, sappers 105; truck inventory shows 10 spades; truck kill scores 375.',
    I + 'Records: E:/arsenal-tmp/wave23/ostengineer.records.md.',
  ];
  return t.slice(0, i) + block(s, eol) + t.slice(i);
});

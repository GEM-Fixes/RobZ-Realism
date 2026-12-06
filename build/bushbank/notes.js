#!/usr/bin/env node
// =====================================================================================================================
// notes.js : notes for job bushbank (2026-12-05): CHANGES.md, BALANCE.md 0zzzzzzx, notes/robz-open-items.md
// Rerun safe: each insert is skipped when its marker is already in the file. Anchors must match exactly once.
// Usage: node notes.js <HH:MM>
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');
const ROOT = path.resolve(__dirname, '../..');
const T = process.argv[2] || die('give the clock HH:MM');
function die(m) { console.error('notes: FAIL ' + m); process.exit(1); }
function once(t, a, f) { const n = t.split(a).length - 1; if (n !== 1) die(f + ': anchor found ' + n + ' times: ' + a); }
function edit(rel, marker, fn) {
  const f = path.join(ROOT, rel);
  let t = fs.readFileSync(f, 'latin1');
  if (t.includes(marker)) { console.log('ok      ' + rel + ' (already has it)'); return; }
  t = fn(t, rel);
  for (const l of t.split('\n')) if (l.length > 120 && l.includes('bush_nor')) die(rel + ': long line ' + l);
  fs.writeFileSync(f, t, 'latin1');
  console.log('written ' + rel);
}
const OWN = '"Shall I rename the hedgerow pair to bush_nor_06_bank and bush_nor_07_bank so both exist?"';

// ---- CHANGES.md ------------------------------------------------------------------------------------------------------
const CH = [
  '## Earth-bank hedgerows get their own names: bush_nor_06_bank, bush_nor_07_bank (2026-12-05, not run)',
  '',
  'Script build/bushbank/bushbank.js (job bushbank, rerun safe, --check). No pack, nothing run in game.',
  '- Owner 2026-12-05, asked "Shall I rename the hedgerow pair to bush_nor_06_bank and bush_nor_07_bank so both',
  '  exist?", answered: "1 yes".',
  '- The names bush_nor_06 and bush_nor_07 each had two defs of different objects: the soft bush in',
  '  entity/flora/new (loads, unchanged) and the earth-bank hedgerow in entity/new_entity/flora/bush (construction,',
  '  the 12-03 ground armour; never loaded). The hedgerow defs are renamed (git mv) to bush_nor_06_bank.def and',
  '  bush_nor_07_bank.def in the same folders, so both objects now exist. Model files and the relative Extension',
  '  line stay; one dated comment line added to each def. Content otherwise unchanged.',
  '- bush_nor_06_a / 07_a (new_entity copies) are soft bush variants (bush.inc), not bank variants: left as they are.',
  '- No map, mission, set, script or other def names either object (text and binary map files searched): nothing',
  '  else had to follow. New maps place the bank as bush_nor_06_bank / bush_nor_07_bank.',
  '- build/dupcheck/allow.txt: the two bush_nor_06 / 07 rows removed. dupcheck: 77 names, 25 allowed, 0 FAIL -> OK.',
  '- All [T]. Open items N-295 (N-256, N-290 updated). BALANCE 0zzzzzzx. Records',
  '  E:/arsenal-tmp/wave23/bushbank.records.md.',
  '', ''].join('\n');
{ // fix of an earlier run that split the owner quote inside a word
  const f = path.join(ROOT, 'CHANGES.md'), t = fs.readFileSync(f, 'latin1');
  const bad = '- Owner 2026-12-05, asked ' + OWN.slice(0, 60) + '\n  ' + OWN.slice(60) + ', answered: "1 yes".\n';
  if (t.split(bad).length === 2) {
    const good = CH.split('\n').slice(3, 5).join('\n') + '\n';
    fs.writeFileSync(f, t.replace(bad, good), 'latin1');
    console.log('fixed CHANGES.md owner quote line');
  }
}
edit('CHANGES.md', 'bush_nor_06_bank, bush_nor_07_bank (2026-12-05', (t, f) => {
  const a = '\n## '; const i = t.indexOf(a); if (i < 0) die(f + ': no ## heading');
  return t.slice(0, i + 1) + CH + t.slice(i + 1);
});

// ---- BALANCE.md ------------------------------------------------------------------------------------------------------
const BIDX = '0zzzzzzx. Earth-bank hedgerows bush_nor_06_bank, bush_nor_07_bank exist with the 12-03 armour (2026-12-05)\n';
const BSEC = [
  '## 0zzzzzzx. Earth-bank hedgerows bush_nor_06_bank, bush_nor_07_bank exist with the 12-03 armour',
  '',
  'Job bushbank. Script build/bushbank/bushbank.js. Records: E:\\arsenal-tmp\\wave23\\bushbank.records.md. Undo: git.',
  '',
  '| object                       | value                    | was                        | now                        |',
  '| ---------------------------- | ------------------------ | -------------------------- | -------------------------- |',
  '| earth-bank hedgerow 06 / 07  | entity name              | bush_nor_06 / 07 (lost to  | bush_nor_06_bank /         |',
  '|                              |                          | the soft bush, never read) | bush_nor_07_bank (loads)   |',
  '| earth-bank hedgerow 06 / 07  | body armour (12-03)      | ground 0.02 = 39 mm [E],   | same values, now in play   |',
  '|                              |                          | not in play                | for maps that place it     |',
  '| soft bush bush_nor_06 / 07   | all                      | flora/new def              | unchanged                  |',
  '',
  'Owner 2026-12-05, asked ' + OWN + ',',
  'answered: "1 yes". No shipped map places either name, so play on shipped maps is unchanged. The bank (construction',
  'props, armor_light 0.5, 07 also armor_heavy 0.2, body volume material ground, visible and obstacle) is new to the',
  'editor list. Game checks [T]: place both in the editor; the bank blocks rifle and gun shots as the 12-03 work',
  'intends (39 mm earth over its 1.93 m path) and stops vehicles; the soft bush is unchanged (a vehicle flattens it).',
  '', ''].join('\n');
edit('BALANCE.md', '## 0zzzzzzx.', (t, f) => {
  const h = '## Topics (newest first)\n'; once(t, h, f);
  t = t.replace(h, h + BIDX);
  const i = t.indexOf('\n## 0zzzz'); if (i < 0) die(f + ': no ## 0zzzz section');
  return t.slice(0, i + 1) + BSEC + t.slice(i + 1);
});

// ---- notes/robz-open-items.md ------------------------------------------------------------------------------------
const P = '                  ';
const N256 = [
  P + T + ' 2026-12-05 (job bushbank), owner answered "1 yes" to the bush_nor_06/07 rename: the earth-bank',
  P + 'hedgerow defs are now bush_nor_06_bank / bush_nor_07_bank; both objects exist. See N-295.', ''].join('\n');
const N290 = [
  P + T + ' 2026-12-05 (job bushbank): OPEN (a) answered, owner "1 yes": rename DONE [T], allow.txt',
  P + 'rows dropped, dupcheck 77 names, 25 allowed, 0 FAIL -> OK. See N-295.', ''].join('\n');
const N295 = [
  '            N-295 RESULT ' + T + ' 2026-12-05 earth-bank hedgerows get their own names (job bushbank). Owner, asked',
  P + OWN + ',',
  P + 'answered: "1 yes". DONE [T]: build/bushbank/bushbank.js (rerun safe, --check). git mv',
  P + 'new_entity/flora/bush/bush_nor_06/bush_nor_06.def -> bush_nor_06_bank.def, the same for 07',
  P + '(folders, models and the relative Extension kept; one dated comment line per def). The soft bushes',
  P + 'flora/new/bush_nor_06, 07 still load as before. bush_nor_06_a / 07_a are soft bush variants',
  P + '(bush.inc), not bank ones: left. No map, mission, set, script or def places or names either object',
  P + '(text and binary map files searched), so nothing else followed. allow.txt rows dropped; dupcheck',
  P + '77 names, 25 allowed, 0 FAIL -> OK. BALANCE 0zzzzzzx. Game checks: place bush_nor_06_bank,',
  P + 'bush_nor_07_bank and the soft bush_nor_06, 07 in the editor; the bank shows its model, blocks rifle',
  P + 'and gun shots as the 12-03 armour intends (ground 0.02, 39 mm over 1.93 m) and stops vehicles; the',
  P + 'soft bush is unchanged (vehicles flatten it); game.log has no "Entity redefinition" for bush_nor_06',
  P + 'or 07. Records: E:/arsenal-tmp/wave23/bushbank.records.md.', ''].join('\n');
// reflow fix: an earlier run wrote the N-290 update and N-295 block with lines over 120; replace that region
{
  const f = path.join(ROOT, 'notes/robz-open-items.md');
  const t = fs.readFileSync(f, 'latin1');
  const re = /^ {18}\d\d:\d\d 2026-12-05 \(job bushbank\): OPEN \(a\)[\s\S]*?bushbank\.records\.md\.\n/m;
  const m = t.match(re);
  if (m && m[0].split('\n').some((l) => l.length > 120)) {
    const tm = m[0].match(/^ {18}(\d\d:\d\d)/)[1];
    const fresh = (N290 + N295).split(T).join(tm);
    fs.writeFileSync(f, t.replace(m[0], fresh), 'latin1');
    console.log('reflowed notes/robz-open-items.md N-290 update and N-295');
  }
}
edit('notes/robz-open-items.md', 'N-295 RESULT', (t, f) => {
  const a1 = P + 'answered in N-290 (3 done, 28 already right, 4 listed for the owner); guard build/dupcheck.\n';
  once(t, a1, f); t = t.replace(a1, a1 + N256);
  const a2 = P + 'Results: to be added here. Not started: armorview gap L-22';
  once(t, a2, f); t = t.replace(a2, N290 + N295 + a2);
  return t;
});

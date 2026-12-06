#!/usr/bin/env node
// =====================================================================================================================
// bushbank.js : give the earth-bank hedgerow pair its own entity names (job bushbank, 2026-12-05)
// Owner 2026-12-05, asked "Shall I rename the hedgerow pair to bush_nor_06_bank and bush_nor_07_bank so both
// exist?", answered: "1 yes".
//
// What it does (rerun safe; --check only reports):
//   1. git mv  new_entity/flora/bush/bush_nor_06/bush_nor_06.def -> bush_nor_06_bank.def   (and the same for _07)
//      The entity name is the def file base name, so the earth-bank hedgerow (construction, 12-03 armour) is now
//      bush_nor_06_bank / bush_nor_07_bank and no longer loses to the soft bush flora/new/bush_nor_06 (_07).
//      Folder, model (.mdl, .ply, .mtl) and the relative {Extension "bush_nor_0N.mdl"} stay: the engine reads the
//      model by the Extension path, not by the entity name.
//   2. One dated comment line after "{game_entity" in each renamed def (byte safe: latin1 in and out, CRLF kept).
//   3. build/dupcheck/allow.txt: the two OWNER CHOICE rows for bush_nor_06 / bush_nor_07 removed.
// Not touched: the soft bushes in flora/new, the bush_nor_06_a / 07_a defs (soft bush variants, bush.inc).
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');
const { execFileSync } = require('child_process');

const ROOT  = path.resolve(__dirname, '../..');
const MODR  = 'robz realism mod 1.31.0';
const BUSH  = MODR + '/resource/entity/new_entity/flora/bush';
const CHECK = process.argv.includes('--check');
const die = (m) => { console.error('bushbank: FAIL ' + m); process.exit(1); };
const git = (...a) => execFileSync('git', ['-C', ROOT, ...a], { encoding: 'utf8' });

const COMMENT = (n) => '\t; 2026-12-05 owner, asked "Shall I rename the hedgerow pair to bush_nor_06_bank and ' +
  'bush_nor_07_bank so both exist?", answered: "1 yes": def file was bush_nor_' + n + '.def (entity bush_nor_' + n +
  ', lost to the soft bush flora/new/bush_nor_' + n + ' and never loaded); now entity bush_nor_' + n + '_bank\r\n';
const MARK = (n) => 'now entity bush_nor_' + n + '_bank';

let changed = 0;
for (const n of ['06', '07']) {
  const oldRel = BUSH + '/bush_nor_' + n + '/bush_nor_' + n + '.def';
  const newRel = BUSH + '/bush_nor_' + n + '/bush_nor_' + n + '_bank.def';
  const oldAbs = path.join(ROOT, oldRel), newAbs = path.join(ROOT, newRel);
  // ---- 1. rename ----------------------------------------------------------------------------------------------------
  if (fs.existsSync(oldAbs) && fs.existsSync(newAbs)) die('both ' + oldRel + ' and ' + newRel + ' exist');
  if (fs.existsSync(oldAbs)) {
    const t = fs.readFileSync(oldAbs, 'latin1');
    if (!/include "\/properties\/construction\.inc"/.test(t) || !/material "ground"/.test(t))
      die(oldRel + ': not the earth-bank hedgerow (construction.inc + material ground expected)');
    if (CHECK) { console.log('TODO rename ' + oldRel + ' -> bush_nor_' + n + '_bank.def'); continue; }
    git('mv', oldRel, newRel);
    console.log('renamed ' + oldRel + ' -> bush_nor_' + n + '_bank.def');
    changed++;
  } else if (!fs.existsSync(newAbs)) die('neither ' + oldRel + ' nor ' + newRel + ' exists');
  else console.log('ok      ' + newRel + ' (already renamed)');
  // ---- 2. dated comment ---------------------------------------------------------------------------------------------
  if (!fs.existsSync(newAbs)) continue;
  let t = fs.readFileSync(newAbs, 'latin1');
  if (t.includes(MARK(n))) { console.log('ok      comment in ' + newRel); continue; }
  const anchor = '{game_entity\r\n';
  const hits = t.split(anchor).length - 1;
  if (hits !== 1) die(newRel + ': anchor "{game_entity" CRLF found ' + hits + ' times');
  if (CHECK) { console.log('TODO comment in ' + newRel); continue; }
  t = t.replace(anchor, anchor + COMMENT(n));
  fs.writeFileSync(newAbs, t, 'latin1');
  console.log('comment ' + newRel);
  changed++;
}

// ---- 3. allow.txt -----------------------------------------------------------------------------------------------------
const allowAbs = path.join(ROOT, 'build/dupcheck/allow.txt');
let a = fs.readFileSync(allowAbs, 'latin1');
for (const n of ['06', '07']) {
  const re = new RegExp('^bush_nor_' + n + ' +\\|[^\\n]*\\n', 'm');
  const m = a.match(new RegExp('^bush_nor_' + n + ' +\\|[^\\n]*\\n', 'gm')) || [];
  if (m.length === 0) { console.log('ok      allow.txt row bush_nor_' + n + ' gone'); continue; }
  if (m.length !== 1) die('allow.txt: bush_nor_' + n + ' row found ' + m.length + ' times');
  if (CHECK) { console.log('TODO drop allow.txt row bush_nor_' + n); continue; }
  a = a.replace(re, '');
  console.log('dropped allow.txt row bush_nor_' + n);
  changed++;
}
if (!CHECK) fs.writeFileSync(allowAbs, a, 'latin1');
console.log('bushbank: ' + (CHECK ? 'check done' : changed + ' change(s)'));

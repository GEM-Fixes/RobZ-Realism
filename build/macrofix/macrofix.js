// macrofix.js - RobZ Realism, job macrofix (wave23, 2026-12-06)
// =================================================================================================================
// Owner, 2026-12-06, on the macrodev audit report: "Fix all of them as you suggest for the above."
// Owner, 2026-12-06 (section J): "Increase rifle grenade weapon accuracy by 20%"
// Audit: E:/arsenal-tmp/wave23/macrodev.records.md. Records: E:/arsenal-tmp/wave23/macrofix.records.md.
//
// Sections (each edit has an id; the id is written into the game-file comment):
//   A  abm clear fixes: k61_fix zenite, k18 and 120mm_l50 howitzer, pg1 MG gets a local abm_mgun (as lcvp.def)
//   B  abm unclear rows: Black Prince abm_high; five car guns abm_low -> abm_low_v4 (define added to car.ext)
//   C  weapon outliers S1-S3, R1-R4, G1-G5 (G6 47mm_m47_40 inherits G5 from its parent)
//   D  tripod / stand MGs on accuracy_mgun_mount: maxim, maxim_inv, breda_safat88 (+ tripod burst table)
//   E  direct-fire howitzers on range_grazing_howitzer: {RelaxationTime 0.0001} on the 22 without it
//   F  AA guns still on the macro RelaxationTime 1: {RelaxationTime 0}
//   G  AimingTolerance far above the AA class value: breda_m35, fka_wz, bofors_36m back to the pattern 0.1
//   H  hand ZeroingAccuracy commented out on 128mm_l61, 128mm_pak44, 76mm_m43 (range_ macro value applies)
//   I  doublebazooka spreading 0.5 -> 4 (rpg_weapon.pattern value)
//   J  rifle grenade launchers: every spreading radius / 1.2 (20 % more accurate read as spread / 1.2)
//
// Usage: node build/macrofix/macrofix.js [--dry]
// Edit forms: rep = old line kept as a comment line, new line below it; ins = new line(s) after (or before) an
// anchor; com = old line commented out with a note. Byte safe: latin1 in and out, each line keeps its own line end,
// new lines take the anchor line end. Every anchor must match exactly once, else the script stops and the file is
// not written. Rerun safe: an edit whose id is already in the file is skipped.
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const MOD = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0', 'resource');
const DRY = process.argv.includes('--dry');
const D = '2026-12-06';
const QA = 'owner: "Fix all of them as you suggest for the above."';
const QJ = 'owner: "Increase rifle grenade weapon accuracy by 20%"';
const TAG = 'job macrofix';

const V = 'entity/-vehicle/', S = 'set/stuff/';
const lit = s => new RegExp('^\\s*' + s.replace(/[.*+?^${}()|[\]\\]/g, '\\$&') + '\\s*(;.*)?$');

const E = [];
// rep: replace the value line; old kept as comment line above the new one
function rep(id, file, anchor, nu, note, q = QA) { E.push({ id, file, kind: 'rep', anchor, nu, note, q }); }
// ins: insert lines after (pos 'after') or before (pos 'before') the anchor
function ins(id, file, anchor, lines, note, pos = 'after', q = QA) { E.push({ id, file, kind: 'ins', anchor, lines, note, pos, q }); }
// com: comment out n lines from the anchor (first line gets the note)
function com(id, file, anchor, note, n = 1, q = QA) { E.push({ id, file, kind: 'com', anchor, note, n, q }); }

// ---- A. abm clear fixes ----
rep('A1', V + 'cannon/61k/k61_fix.def', lit('("abm_field_gun")'), '("abm_zenite")',
  '61-K on abm_zenite like the donor k61.def (owner 48.9)');
rep('A2', V + 'cannon/k18/k18.def', lit('("abm_field_gun")'), '("abm_howitzer")',
  'heavy towed piece on abm_howitzer like the donor 17cm_kanone.def (owner 48.8)');
rep('A3', V + 'cannon/120mm_l50/120mm_l50.def', lit('("abm_field_gun")'), '("abm_howitzer")',
  'indirect place on abm_howitzer like the donor bl45.def');
ins('A4c', V + 'marine/pg1/pg1.def', lit('{game_entity'), ['(include "/properties/robz/armor.inc")'],
  'abm_mgun below calls accuracy_by_motion, defined there; marine.ext (base game) does not include it (as lcvp.def); was no include',
  'before');
ins('A4a', V + 'marine/pg1/pg1.def', lit('{Weaponry'), [
  '; abm_mgun: calls "accuracy_by_motion" (local, as lcvp.def: vanilla marine.ext has no abm define)',
  ';   e.g. ("abm_mgun")',
  '(define "abm_mgun"',
  '\t("accuracy_by_motion"',
  '\t\tmax_linear(16) accuracy_by_linear(0.5)',
  '\t\tmax_angular(4) accuracy_by_angular(0.8)',
  '\t\tdisorder_time(1.2) order_time(2.0)',
  '\t)',
  ')',
], 'local abm_mgun define, same numbers as lcvp.def / tank_unarmed.ext; the MG place had no block', 'before');
ins('A4b', V + 'marine/pg1/pg1.def', lit('{charger "gunner"}'), ['("abm_mgun")'],
  'MG place gets abm_mgun like lcvp.def; was no block');

// ---- B. abm unclear rows ----
rep('B1', V + 'tank_heavy/black_prince/black_prince.def', lit('("abm_medium")'), '("abm_high")',
  '76mm_mk4 on abm_high like Centurion and Challenger with the same gun');
ins('B0', 'properties/car.ext', /^\{hearingBias 4\.5\}/, [
  '; abm_low_v4: calls "accuracy_by_motion" (tank ladder rung for car guns, same numbers as tank_unarmed.ext and',
  ';   armoredcar.ext; car.ext had no ladder rung)',
  ';   e.g. ("abm_low_v4")',
  '(define "abm_low_v4"',
  '\t("accuracy_by_motion"',
  '\t\tmax_linear(7) accuracy_by_linear(0.3)',
  '\t\tmax_angular(4) accuracy_by_angular(0.4)',
  '\t\tdisorder_time(1.0) order_time(2.0)',
  '\t)',
  ')',
], 'abm_low_v4 define for the car guns (3ro, as423, dodgewc55, willysat, np_willysat)', 'before');
for (const [id, f] of [['B2', 'car/3ro/3ro.def'], ['B3', 'car/as423/as423.def'], ['B4', 'car/dodgewc55/dodgewc55.def'],
  ['B5', 'car/willysat/willysat.def'], ['B6', 'car/np_willysmb/np_willysat.def']]) {
  rep(id, V + f, lit('("abm_low")'), '("abm_low_v4")', 'car gun on the tank ladder rung low_v4 (owner 44.2)');
}

// ---- C. weapon outliers ----
com('S1', S + 'smg/orita', lit('{burst'), 'hand burst 7/15 replaced by burst_short below, like the parent ppsh', 4);
ins('S1b', S + 'smg/orita', lit(';{long 15 3}'), ['("burst_short")'], 'burst like the parent ppsh; was hand short 7 / long 15', 'after2');
com('S2', S + 'smg/suomi_m31r', lit('{recoveryTime 0.07}'),
  'hand recoveryTime 0.07 (857 rpm) dropped, the macro line recoveryTime r(700) above applies');
for (const [id, f] of [['S3a', 'smg/danuvia_39m'], ['S3b', 'smg/danuvia_43m'], ['S3c', 'smg/suomi_m31'], ['S3d', 'smg/suomi_m31r']]) {
  rep(id, S + f, lit('("distance_1" r1(0.385) r2(1.925) r3(4.40))'), '("accuracy_smg_low")',
    'same values by the macro (form only)');
}
rep('R1', S + 'rifle/johnson', lit('("accuracy_rifle")'), '("accuracy_automatic_rifle")', 'self-loading rifle class');
ins('R1b', S + 'rifle/johnson', lit('("accuracy_automatic_rifle")'), ['("sa_zeroing")'],
  'self-loading rifle zeroing like sks; was none', 'after-new');
rep('R2', S + 'rifle/sks', lit('("accuracy_rifle")'), '("accuracy_automatic_rifle")', 'self-loading rifle class');
com('R3', S + 'rifle/em3', lit('("sa_zeroing")'), 'sa_zeroing is the self-loading rifle macro, em3 is a bolt rifle');
com('R4', S + 'rifle/de_lisle', lit('("accuracy_boost")'), 'commented out like the other bolt rifles');
rep('G1', S + 'gun/75mm_41m_vet', lit('("accuracy_medium")'), '("accuracy_high_210m")',
  'vet tier like the other vet copies (base 75mm_41m is accuracy_high)');
rep('G2', S + 'gun/37mm_bofors', lit('("accuracy_zenite_medium")'), '("accuracy_minimum")', 'like the other 37 mm AT guns');
ins('G3', S + 'gun/25mm_1934', lit('{range 180 180}'), ['{SpreadTolerance 0.4}'],
  'range_minimum / range_short value; was none (pattern)');
ins('G4', S + 'gun/37mm_l40', lit(';("range_minimum")'), ['{ZeroingAccuracy 0.9 0.8 0.5 0.4}', '{RelaxationTime 0.4}'],
  'range_minimum values without its gravity; was no ZeroingAccuracy, RelaxationTime 0.5 (pattern)');
ins('G5', S + 'gun/47mm_m47_32', lit('{range 200 200}'), ['{ZeroingAccuracy 0.9 0.8 0.5 0.4}', '{RelaxationTime 0.4}'],
  'range_minimum / range_short values without the gravity, also for the child 47mm_m47_40; was no ZeroingAccuracy, RelaxationTime 0.5 (pattern)');

// ---- D. tripod / stand MGs ----
ins('D1', S + 'mgun/maxim', /^\}\s*$/, ['("accuracy_mgun_mount")'], 'tripod MG class (as maxim_mount); was accuracy_mgun (pattern)', 'before-in');
ins('D2', S + 'mgun/maxim_inv', /^\}\s*$/, ['("accuracy_mgun_mount")'],
  'stand weapon of cannon/maxim/maxim.def, tripod MG class; was accuracy_mgun (pattern)', 'before-in');
rep('D3', S + 'mgun/breda_safat88', lit('{BurstAccuracy 100 97 94 91 88 85 80}'),
  '{BurstAccuracy 100 97.5 95 92.5 90 85 80 70 60 40 20}', 'tripod burst table of mg34_stan / mg34_mount_optic');
ins('D4', S + 'mgun/breda_safat88', /^\}\s*$/, ['("accuracy_mgun_mount")'],
  'stand weapon of bredasafat77_stan only, tripod MG class; was accuracy_mgun (pattern)', 'before-in');

// ---- E. direct-fire howitzers ----
for (const f of ['105mm_l31_2', '105mm_type91_2', '114mm_bl45_2', '122mm_m30_2', '150mm_sfh18_2', '150mm_type38',
  '150mm_type96_2', '150mm_type_89_2', '152mm_bl6_2', '152mm_d1_2', '152mm_ml20_2', '155mm_longtom_2', '155mm_longtom_2_vet',
  '155mm_m114_2', '155mm_m114_2_vet', '170mm_kanone_18_2', '183mm_bl72_2', '203mm_gun_2', '203mm_m115_2',
  '203mm_m115_2_vet', '210mm_mrs18_2', '280mm_gun_2']) {
  ins('E-' + f, S + 'gun/' + f, lit('("range_grazing_howitzer")'), ['{RelaxationTime 0.0001}'],
    'as the 14 other direct-fire howitzers; was RelaxationTime 1 (range_grazing_howitzer)');
}

// ---- F. AA guns ----
for (const [f, m] of [['20mm_m35', 'range_zenite'], ['20mm_s18_100', 'range_zenite'], ['20mm_fka_wz', 'range_zenite'],
  ['37mm_flak43', 'range_zenite_long'], ['40mm_bofors_36m', 'range_zenite_long'], ['12mm_vickers50', 'range_zenite']]) {
  ins('F-' + f, S + 'gun/' + f, lit(`("${m}")`), ['{RelaxationTime 0}'],
    `as the other AA guns; was RelaxationTime 1 (${m})`);
}

// ---- G. AimingTolerance ----
for (const [f, v] of [['20mm_breda_m35', 20], ['20mm_fka_wz', 10], ['40mm_bofors_36m', 3]]) {
  com('G-' + f, S + 'gun/' + f, lit(`{AimingTolerance ${v}}`),
    `AA autocannon class value = pattern gun 0.1 (no AA autocannon but this and the aircraft guns raises it); was ${v}`);
}

// ---- H. ZeroingAccuracy by hand ----
com('H1', S + 'gun/128mm_l61', lit('{ZeroingAccuracy 0.7 0.4}'), 'range_maximum value 0.8 0.7 0.5 0.4 applies');
com('H2', S + 'gun/128mm_pak44', lit('{ZeroingAccuracy 0.7 0.4}'), 'range_maximum value 0.8 0.7 0.5 0.4 applies');
com('H3', S + 'gun/76mm_m43', lit('{ZeroingAccuracy 0.90 0.85}'), 'range_light_howitzer value applies');

// ---- I. doublebazooka ----
rep('I1', S + 'bazooka/doublebazooka.weapon', lit('{spreading 0.5}'), '{spreading 4}', 'rpg_weapon.pattern value 4 like the other bazookas');

// ---- J. rifle grenades: spreading / 1.2 (no radiusTable in their chain, the spreading value is the radius) ----
function jrep(id, f, old, nu, where, nth) {
  E.push({ id, file: S + 'rifle/' + f, kind: 'rep', nth,
    anchor: new RegExp('^\\s*\\{spreading ' + String(old).replace('.', '\\.') + '(\\}\\s*)?$'),
    nuFn: b => b.replace(`{spreading ${old}`, `{spreading ${nu}`),
    note: `${where}: ${old} / 1.2 = ${nu} (20 % more accurate read as spread / 1.2)`, q: QJ });
}
jrep('J1', 'k98_gewehrgranat', 10, 8.333, 'grenade fire');
jrep('J2', 'k98_gewehrgranat', 4, 3.333, 'ap round');
jrep('J3', 'k98_gewehrgranat', 5.5, 4.583, 'ap2 round', 0);
jrep('J4', 'k98_gewehrgranat', 5.5, 4.583, 'ap3 round', 1);
jrep('J5', 'garand_grenade', 9, 7.5, 'grenade fire');
jrep('J6', 'garand_grenade', 7, 5.833, 'ap round');
jrep('J7', 'em3_mark1', 7, 5.833, 'grenade fire');
jrep('J8', 'type99rifle_at', 5.5, 4.583, 'grenade fire');
jrep('J9', 'type99rifle_he', 9, 7.5, 'grenade fire');

// ---------------------------------------------------------------------------------------------------------------
function load(abs) {
  const text = fs.readFileSync(abs, 'latin1');
  const parts = text.split('\n');
  return { abs, body: parts.map(p => p.replace(/\r$/, '')), cr: parts.map(p => p.endsWith('\r')) };
}
function save(f) {
  fs.writeFileSync(f.abs, Buffer.from(f.body.map((b, i) => b + (f.cr[i] ? '\r' : '')).join('\n'), 'latin1'));
}
const cmt = e => `${D} ${e.q} ${TAG} ${e.id}: ${e.note}`;
const indentOf = b => (b.match(/^\s*/) || [''])[0];
function fail(msg) { console.error('STOP: ' + msg); process.exit(1); }

const byFile = new Map();
for (const e of E) { if (!byFile.has(e.file)) byFile.set(e.file, []); byFile.get(e.file).push(e); }
let changed = 0, skipped = 0;
for (const [rel, list] of byFile) {
  const f = load(path.join(MOD, rel));
  let dirty = false;
  for (const e of list) {
    const idRe = new RegExp(`${TAG} ${e.id.replace(/[.*+?^${}()|[\]\\-]/g, '\\$&')}:`);
    if (f.body.some(b => idRe.test(b))) { skipped++; console.log(`skip (done) ${rel} ${e.id}`); continue; }
    let hits = [];
    // commented lines are anchors only when the anchor itself starts with ";"
    const cmtAnchor = e.anchor.source.startsWith('^\\s*;');
    f.body.forEach((b, i) => { if (cmtAnchor || !/^\s*;/.test(b)) { if (e.anchor.test(b)) hits.push(i); } });
    if (e.nth !== undefined) hits = hits.length >= 2 ? [hits[e.nth]] : hits;
    if (e.pos === 'before-in') hits = hits.slice(-1);   // closing brace of the root block = last "}" line
    if (hits.length !== 1) fail(`${rel} ${e.id}: anchor ${e.anchor} matched ${hits.length} times (want 1), file not written`);
    const i = hits[0], old = f.body[i], ind = indentOf(old), cr = f.cr[i];
    const c = cmt(e);
    if (/'/.test(c)) fail(`${rel} ${e.id}: apostrophe in the comment`);
    if (e.kind === 'rep') {
      const nb = e.nuFn ? e.nuFn(old.replace(/\s*;.*$/, '')) : ind + e.nu;
      const lines = [ind + ';' + old.slice(ind.length), nb.replace(/\s+$/, '') + `\t; ${c}; was ${old.trim().replace(/\s*;.*$/, '')}`];
      f.body.splice(i, 1, ...lines); f.cr.splice(i, 1, cr, cr);
      console.log(`${rel}:${i + 1} ${e.id}\n  was: ${old.trim().slice(0, 150)}\n  now: ${lines[1].trim().slice(0, 150)}`);
    } else if (e.kind === 'com') {
      for (let k = 0; k < e.n; k++) {
        if (i + k >= f.body.length) fail(`${rel} ${e.id}: range past end`);
        const b = f.body[i + k], bi = indentOf(b);
        f.body[i + k] = bi + ';' + b.slice(bi.length) + (k === 0 ? `\t; ${c}` : '');
      }
      console.log(`${rel}:${i + 1} ${e.id} commented ${e.n} line(s): ${old.trim().slice(0, 120)}`);
    } else {
      // before: above the anchor, its indent; before-in: above the root closing brace, one tab;
      // after: below the anchor, its indent; after2: below the line after the anchor, one tab (end of a commented block)
      let at, li;
      if (e.pos === 'before') { at = i; li = ind; }
      else if (e.pos === 'before-in') { at = i; li = '\t'; }
      else if (e.pos === 'after2') { at = i + 2; li = '\t'; }
      else { at = i + 1; li = ind; }
      const nl = e.lines.map(l => li + l);
      // comment on the first line of a code insert, or as a leading comment line for a define block
      if (e.lines[0].startsWith(';')) nl.unshift(li + `; ${c}`);
      else nl[0] = nl[0] + `\t; ${c}`;
      f.body.splice(at, 0, ...nl); f.cr.splice(at, 0, ...nl.map(() => cr));
      console.log(`${rel}:${at + 1} ${e.id} inserted ${nl.length} line(s): ${nl[0].trim().slice(0, 120)}`);
    }
    dirty = true; changed++;
  }
  if (dirty) {
    // brace balance outside comments and strings, before and after must match
    const bal = arr => { let n = 0; for (const b of arr) { const s = b.replace(/"[^"]*"/g, '').replace(/;.*$/, ''); for (const ch of s) { if (ch === '{' || ch === '(') n++; else if (ch === '}' || ch === ')') n--; } } return n; };
    const before = bal(load(path.join(MOD, rel)).body), after = bal(f.body);
    if (before !== after) fail(`${rel}: bracket balance changed ${before} -> ${after}, file not written`);
    if (!DRY) save(f);
  }
}
console.log(`${DRY ? 'dry run: ' : ''}${changed} edit(s) applied, ${skipped} already done`);

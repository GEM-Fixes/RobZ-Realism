#!/usr/bin/env node
// =====================================================================================================================
// issuefix.js : small data fixes from the ARSENAL Check & Fix review (job issuefix, 2026-12-05)
// Owner 2026-12-05: "Apply fixes and update tools"
// Source of the fixes: E:/arsenal-tmp/wave23/issuecheck.records.md, sections 3a and 3b (fixes 1-6, 8, 9 there).
//
// Usage:   node issuefix.js            apply (writes the mod loose tree)
//          node issuefix.js --check    report only, writes nothing
//
// Rules:   byte safe (latin1 in and out), each line keeps its own line end, every anchor must match exactly once.
//          An edit already applied is skipped and reported (never applied twice). Any anchor not found exactly once
//          stops the run before any file is written (exit 2). New files are written only when missing; an existing
//          file with other content stops the run.
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');

const MOD   = 'E:/RobZ Realism/robz realism mod 1.31.0/resource';
const STAMP = '2026-12-05 owner: "Apply fixes and update tools"';
const CHECK = process.argv.includes('--check');

// ---- line helpers ---------------------------------------------------------------------------------------------------
function splitLines(text) {
  const out = [];
  const re = /([^\r\n]*)(\r\n|\n|\r|$)/g;
  let m;
  while ((m = re.exec(text)) !== null) {
    if (m[0] === '') break;
    out.push({ t: m[1], e: m[2] });
  }
  return out;
}
const join = (lines) => lines.map((l) => l.t + l.e).join('');
function eolCounts(text) {
  const crlf = (text.match(/\r\n/g) || []).length;
  const lf = (text.match(/\n/g) || []).length - crlf;
  return { crlf, lf };
}
function braceDelta(text, stripComments) {
  let d = 0;
  for (const line of text.split(/\r?\n/)) {
    const s = stripComments ? line.replace(/;.*$/, '') : line;
    for (const c of s) { if (c === '{') d++; else if (c === '}') d--; }
  }
  return d;
}
const count = (lines, pred) => lines.reduce((n, l, i) => n + (pred(l.t, i, lines) ? 1 : 0), 0);
const index = (lines, pred) => lines.findIndex((l, i) => pred(l.t, i, lines));

// ---- edits ----------------------------------------------------------------------------------------------------------
// Each edit: id, file, done(lines) -> already applied?, match(text, i, lines) -> anchor line, apply(lines, i) -> void.
const EDITS = [
  {
    id: 'F1 sound loudness engine', file: 'sound/sound.set',
    done: (L) => count(L, (t) => /\{loudness "engine"/.test(t)) > 0,
    match: (t) => t.includes('{loudness "turret" '),
    apply: (L, i) => L.splice(i + 1, 0, {
      t: '\t{loudness "engine" \t\t\t20 \t\t0\t\t\t}\t; ' + STAMP + ': loudness named by sound/vehicle/engine/' +
         'folder.set, same values as "default" (N-138 side find); was not defined (engine sounds fell back to a ' +
         'stale default pointer)',
      e: L[i].e }),
  },
  {
    id: 'F3 fiat35 ammo box', file: 'entity/-vehicle/car/fiat35/fiat35.def',
    done: (L) => count(L, (t) => t.includes('{item "ammo_box_small_axm" 2}') && t.includes(STAMP)) > 0,
    match: (t) => t.includes('{item "ammo_box_inf_axm" 2}'),
    apply: (L, i) => {
      L[i].t = L[i].t.replace('{item "ammo_box_inf_axm" 2}', '{item "ammo_box_small_axm" 2}') +
        '\t; ' + STAMP + ': stuff ammo_box_inf_axm does not exist (dummy item), ammo_box_small_axm is in ' +
        'set/stuff/capacity; was {item "ammo_box_inf_axm" 2}';
    },
  },
  {
    id: 'F4 health level 275', file: 'set/ability/health.set',
    done: (L) => count(L, (t) => t.includes('{level "275%"')) > 0,
    match: (t) => /^\t\{level "250%"\t1\.50\t\}/.test(t),
    apply: (L, i) => L.splice(i + 1, 0, {
      t: '\t{level "275%"\t1.625\t}\t; ' + STAMP + ': level used by breed mp/rus/elite4, elite5, elite6 ' +
         '(health "275%"), midway between 250% (1.50) and 300% (1.75); was no such level (perk ignored)',
      e: L[i].e }),
  },
];
for (const f of ['jagdtiger.def', 'jagdtiger_ger2.def']) {
  const file = 'entity/-vehicle/tank_heavy/jagdtiger/' + f;
  EDITS.push({
    id: 'F5 ' + f + ' open', file,
    done: (L) => count(L, (t) => t.includes('{base "open_driver"}') && t.includes(STAMP)) > 0,
    match: (t) => t.includes('{end "seat_gunner_stand"} {base "open2"}}'),
    apply: (L, i) => {
      L[i].t = L[i].t.replace('{base "open2"}', '{base "open_driver"}') + '\t; ' + STAMP +
        ': base game line back, jagdtiger.mdl has the sequence open_driver and no open2; was {base "open2"}';
    },
  });
  EDITS.push({
    id: 'F5 ' + f + ' close', file,
    done: (L) => count(L, (t) => t.includes('no sequence close2') && t.includes(STAMP)) > 0,
    match: (t) => t.includes('{end\t"emit_tank_2_hold"} {base "close2"}}'),
    apply: (L, i) => {
      L[i].t = L[i].t.replace(' {base "close2"}}', '}') + '\t; ' + STAMP +
        ': base game line back, jagdtiger.mdl has no sequence close2; was {end "emit_tank_2_hold"} {base "close2"}';
    },
  });
}
for (const [place, door] of [['gunner', 'emit1'], ['charger', 'emit2']]) {
  EDITS.push({
    id: 'F6 m15 ' + place, file: 'entity/-vehicle/tank_light/m15_contraereo/m15_contraereo.def',
    done: (L) => count(L, (t) => t.includes('("crew_human_vis" place(' + place + ')') && t.includes('door1(emit1) door2(emit2)')) > 0,
    match: (t) => /^\s*\("crew_human_vis"/.test(t) && t.includes('place(' + place + ')') && t.includes('door(' + door + ')'),
    apply: (L, i) => {
      L[i].t = L[i].t.replace('door(' + door + ')', 'door1(emit1) door2(emit2)') + '\t; ' + STAMP +
        ': the macro reads door1 and door2, door(' + door + ') made the doors ' + door + '1 and ' + door +
        '2 that the model lacks (no boarding link); was door(' + door + ')';
    },
  });
}
for (const n of ['cr2', 'cr3']) {
  EDITS.push({
    id: 'F7 town_wall_' + n, file: 'entity/construction/fence/town_wall_' + n + '/town_wall_' + n + '.def',
    done: (L) => count(L, (t) => t.includes('{Volume "town_wall_' + n + '_1vol"') && t.includes(STAMP)) > 0,
    match: (t) => /^\t\{Volume "town_wall_(cr2|cr3)_1"\s*$/.test(t) && t.includes('town_wall_' + n + '_1"'),
    apply: (L, i) => {
      L[i].t = L[i].t.replace('"town_wall_' + n + '_1"', '"town_wall_' + n + '_1vol"') + '\t; ' + STAMP +
        ': the model volume is town_wall_' + n + '_1vol (no _1), so the climb tags and touch were on no shape; ' +
        'the later {volume "town_wall_' + n + '_1vol" {thickness 20}} line adds to this block (same 20); ' +
        'was the name town_wall_' + n + '_1';
    },
  });
}
EDITS.push({
  id: 'F8 _macros info quote', file: 'set/multiplayer/units/_macros.inc',
  done: (L) => count(L, (t) => t.includes('{info "%vehicle1"}') && t.includes(STAMP)) > 0,
  match: (t, i, L) => t === '\t\t{info %vehicle1}' && i > 0 &&
    L[i - 1].t.includes('{content "%vehicle1 ( mp/rus_guard/vehicle_supporter:%crew )"}'),
  apply: (L, i) => {
    L[i].t = '\t\t{info "%vehicle1"}\t; ' + STAMP + ': quoted so a name with a dash (bm8-48) stays one word; ' +
      'was {info %vehicle1}';
  },
});

// ---- new file -------------------------------------------------------------------------------------------------------
const NEW_FILES = [{
  id: 'F2 panzershreck6.weapon', file: 'set/stuff/bazooka/panzershreck6.weapon',
  lines: [
    '; =====================================================================================================================',
    '; panzershreck6.weapon : six-tube Panzerschreck launcher for vehicles (Sd.Kfz. 301 Wanze)',
    '; ' + STAMP + '. New file.',
    ';   Why:   sdkfz301wanze.def names "weapon panzershreck6", which did not exist (No Stuff found, then a crash in',
    ';          eWeapon::SetItem when a Wanze spawns, PORT-121). The def line is kept as it is.',
    ';   How:   built like raketenwerfer43.weapon, the vehicle-mounted Panzerschreck launcher of the mod: pattern',
    ';          rpg_weapon_buildin (tag build_in, no {entity}, no hand states), not shown in the inventory.',
    ';          Ammunition, damage table, range, speed, arc and sound are those of panzershreck.weapon.',
    ';   Load:  six rounds of "ammo panzershreck" (six tubes; model bones shooter00-05; def {Barrels 6}).',
    ';   Tags:  all [T], not run in the game.',
    '; =====================================================================================================================',
    '{from "pattern rpg_weapon_buildin"',
    '',
    '\t; ---- load ----------------------------------------------------------------------------------------------',
    '\t{filling "ammo panzershreck" 6}\t\t\t\t\t; six tubes, one round each [H]',
    '\t{inventory {noView}}\t\t\t\t\t\t\t; build-in launcher, as raketenwerfer43.weapon',
    '\t{mass 66}\t\t\t\t\t\t\t\t\t\t; 6 x 11 kg, the mass of one panzershreck.weapon [E]',
    '',
    '\t; ---- sight and timing ----------------------------------------------------------------------------------',
    '\t{foresight "foresight3"}\t\t\t\t\t\t; sight bone of sdkfz301wanze.mdl',
    '\t{rechargeTime 6}\t\t\t\t\t\t\t\t; reload, s: the Panzerschreck value (rpg_weapon.pattern) [E]',
    '\t{recoveryTime 0.5}\t\t\t\t\t\t\t; between shots, s: as doublebazooka.weapon [E]',
    '',
    '\t; ---- values of panzershreck.weapon ---------------------------------------------------------------------',
    '\t{projectileDamageTable {0 160} {75 160} {80 0}}',
    '\t{range 75 75}\t\t\t\t\t\t\t\t\t; rpg_weapon.pattern, as panzershreck.weapon',
    '\t{spreading 4}\t\t\t\t\t\t\t\t\t; rpg_weapon.pattern, as panzershreck.weapon',
    '\t{fireSound "reactive/bazooka_launch/"}',
    '\t("speed" s(110))\t\t\t\t\t\t\t\t; real muzzle velocity, m/s',
    '\t{gravity 0.716}\t\t\t\t\t\t\t\t\t; keeps the arc of speed 130 gravity 1, as panzershreck.weapon',
    '}',
  ],
}];

// ---- run ------------------------------------------------------------------------------------------------------------
const byFile = new Map();
for (const e of EDITS) { if (!byFile.has(e.file)) byFile.set(e.file, []); byFile.get(e.file).push(e); }

const report = [];
const writes = [];
let failed = false;

for (const [file, edits] of byFile) {
  const abs = path.join(MOD, file);
  if (!fs.existsSync(abs)) { report.push('FAIL  ' + file + ': file missing'); failed = true; continue; }
  const before = fs.readFileSync(abs, 'latin1');
  const L = splitLines(before);
  let changed = 0;
  for (const e of edits) {
    if (e.done(L)) { report.push('SKIP  ' + e.id + ': already applied'); continue; }
    const n = count(L, e.match);
    if (n !== 1) { report.push('FAIL  ' + e.id + ': anchor matched ' + n + ' times (need 1)'); failed = true; continue; }
    const i = index(L, e.match);
    e.apply(L, i);
    changed++;
    report.push('OK    ' + e.id + ': ' + file + ':' + (i + 1));
  }
  if (!changed) continue;
  const after = join(L);
  // checks: braces and line ends
  const eb = eolCounts(before), ea = eolCounts(after);
  const mixed = (eb.crlf && eb.lf) ? ' (file had mixed line ends)' : '';
  const kindOk = (eb.crlf === 0 || ea.crlf >= eb.crlf) && (eb.lf === 0 || ea.lf >= eb.lf) &&
                 (eb.crlf > 0 || ea.crlf === 0) && (eb.lf > 0 || ea.lf === 0);
  const bOk = braceDelta(before, false) === braceDelta(after, false) &&
              braceDelta(before, true) === braceDelta(after, true);
  report.push('      check ' + file + ': braces ' + (bOk ? 'same' : 'CHANGED') + ' (net ' + braceDelta(after, true) +
    '), line ends crlf ' + eb.crlf + '->' + ea.crlf + ', lf ' + eb.lf + '->' + ea.lf + (kindOk ? ' ok' : ' CHANGED') + mixed);
  if (!bOk || !kindOk) failed = true;
  writes.push({ abs, data: after });
}

for (const nf of NEW_FILES) {
  const abs = path.join(MOD, nf.file);
  const data = nf.lines.join('\r\n') + '\r\n';
  if (fs.existsSync(abs)) {
    const cur = fs.readFileSync(abs, 'latin1');
    if (cur === data) report.push('SKIP  ' + nf.id + ': already applied');
    else { report.push('FAIL  ' + nf.id + ': file exists with other content'); failed = true; }
    continue;
  }
  if (/'/.test(data)) { report.push('FAIL  ' + nf.id + ': apostrophe in text'); failed = true; continue; }
  report.push('OK    ' + nf.id + ': new ' + nf.file + ' (CRLF, braces net ' + braceDelta(data, true) + ')');
  if (braceDelta(data, true) !== 0) failed = true;
  writes.push({ abs, data });
}

console.log(report.join('\n'));
if (failed) { console.log('STOPPED: nothing written'); process.exit(2); }
if (CHECK) { console.log('CHECK: ' + writes.length + ' file(s) would be written'); process.exit(0); }
for (const w of writes) fs.writeFileSync(w.abs, w.data, 'latin1');
console.log('WROTE ' + writes.length + ' file(s)');

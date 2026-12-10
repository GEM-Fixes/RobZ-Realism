#!/usr/bin/env node
// build-sheets.js
// ---------------------------------------------------------------------------------------------
// What it does : regenerates review-data/sheets.js, the list of every armour sheet picture that
//                review.html shows. It walks ../current/<folder>/*.png, reads ../current/INDEX.md
//                for the unit name, def path, volume count and notes, and picks which tick list
//                (kind) applies to each sheet.
// Run          : node "E:\RobZ Realism\armour-sheets\review-data\build-sheets.js"
//                Re-runnable: it only rewrites sheets.js. It never touches the pictures.
// Output       : window.REVIEW_SHEETS = [ { path, folder, name, kind, family, unit, def, volumes,
//                notes }, ... ]  path is relative to review.html, for example current/btr/m3.png
// Kinds        : ids must match the keys in checks.js (tank, armoured_car, halftrack, car,
//                towed_gun, aa_gun, mg_mount, mortar, aircraft, boat). The reviewer can change
//                the kind of one sheet in the page if the guess below is wrong.
// ---------------------------------------------------------------------------------------------
'use strict';
const fs = require('fs');
const path = require('path');

const HERE = __dirname;
const ROOT = path.resolve(HERE, '..');
const CURRENT = path.join(ROOT, 'current');
const OUT = path.join(HERE, 'sheets.js');

// ---- kind rules -----------------------------------------------------------------------------
// First matching rule wins. Folder first, then the sheet name.
const RE_HALFTRACK = /(sdkfz25[01]|halftrack|^m3(_|$)|^np_m5$|^np_m15|^np_t1[59]|^np_t48|^m16$|^ha-to|^ho-ha|^sdkfz4$|sdkfz7|sdkfz8|universal|^wasp|gun_carrier|^t20|^zgkw|^steyr|sdkfz301)/;
const RE_AIRCRAFT = /^(a6m|bf109|il-2|ju-52|p-51)/;
const RE_AA = /(flak|^bofors$|oerlikon|maxson|zenit|^type2_20mm|^qf2_40|^k61|52k|20mm_breda)/;
const RE_MG = /(_stan|^maxim|^vickers|^mg34|^mg42|^dshk|^browning|^degtyarev|^type1hmg|bredasafat|mgun)/;
const RE_MORTAR = /(mortar|^sgrw|^bm_?37)/;

function kindOf(folder, name) {
  const base = name.replace(/_single$/, '');
  switch (folder) {
    case 'tank_light': case 'tank_medium': case 'tank_heavy': return 'tank';
    case 'airborne': return 'aircraft';
    case 'marine': return 'boat';
    case 'mortars': return 'mortar';
    case 'mg_tripods': return 'mg_mount';
    case 'btr': return (base !== 'm3a1scout' && RE_HALFTRACK.test(base)) ? 'halftrack' : 'armoured_car';
    case 'car': return (/sdkfz25[01]|sdkfz8|^universal$/.test(base)) ? 'halftrack' : 'car';
    default: break; // cannon, single_only, any new folder
  }
  if (RE_AIRCRAFT.test(base)) return 'aircraft';
  if (/^pg1|^lcvp/.test(base)) return 'boat';
  if (RE_AA.test(base)) return 'aa_gun';
  if (RE_MG.test(base)) return 'mg_mount';
  if (RE_MORTAR.test(base)) return 'mortar';
  return 'towed_gun';
}

// ---- INDEX.md -------------------------------------------------------------------------------
// Table rows: | unit | kind | def | sheet | volumes | notes |
function readIndex() {
  const map = new Map();
  const file = path.join(CURRENT, 'INDEX.md');
  if (!fs.existsSync(file)) return map;
  for (const line of fs.readFileSync(file, 'utf8').split(/\r?\n/)) {
    if (!line.startsWith('|')) continue;
    const cells = line.split('|').slice(1, -1).map(s => s.trim());
    if (cells.length < 6 || !/\.png$/.test(cells[3])) continue;
    map.set(cells[3], { unit: cells[0], def: cells[2], volumes: Number(cells[4]) || 0, notes: cells[5] === '-' ? '' : cells[5] });
  }
  return map;
}

// Family hint: the folder that holds the def (resource/entity/-vehicle/btr/m3/m3_rus.def -> m3),
// with a _single ending dropped so single-player copies group with their base.
function familyOf(def, name) {
  if (def) {
    const parts = def.split('/');
    if (parts.length >= 2) return parts[parts.length - 2].replace(/_single$/, '').toLowerCase();
  }
  return name.replace(/_(single|vet|ss|ger2|guard|elite|fix|ace)$/, '').toLowerCase();
}

// ---- main -----------------------------------------------------------------------------------
function main() {
  if (!fs.existsSync(CURRENT)) { console.error('no folder: ' + CURRENT); process.exit(1); }
  const index = readIndex();
  const out = [];
  const folders = fs.readdirSync(CURRENT, { withFileTypes: true }).filter(d => d.isDirectory()).map(d => d.name).sort();
  for (const folder of folders) {
    const pngs = fs.readdirSync(path.join(CURRENT, folder)).filter(f => /\.png$/i.test(f)).sort((a, b) => a.localeCompare(b));
    for (const file of pngs) {
      const name = file.replace(/\.png$/i, '');
      const rel = folder + '/' + file;
      const row = index.get(rel) || {};
      out.push({
        path: 'current/' + rel,
        folder,
        name,
        kind: kindOf(folder, name),
        family: familyOf(row.def, name),
        unit: row.unit || name,
        def: row.def || '',
        volumes: row.volumes || 0,
        notes: row.notes || '',
      });
    }
  }
  const head = '// sheets.js: generated by build-sheets.js on ' + new Date().toISOString().slice(0, 10) +
    '. Do not edit by hand; run: node build-sheets.js\n// ' + out.length + ' sheets. path is relative to review.html.\n';
  const body = 'window.REVIEW_SHEETS = [\n' + out.map(s => '  ' + JSON.stringify(s)).join(',\n') + '\n];\n';
  fs.writeFileSync(OUT, head + body);
  const kinds = {};
  for (const s of out) kinds[s.kind] = (kinds[s.kind] || 0) + 1;
  const noIndex = out.filter(s => !s.def).length;
  console.log('wrote ' + OUT + ': ' + out.length + ' sheets, ' + noIndex + ' without an INDEX.md row');
  console.log('by kind: ' + Object.keys(kinds).sort().map(k => k + ' ' + kinds[k]).join(', '));
}

main();

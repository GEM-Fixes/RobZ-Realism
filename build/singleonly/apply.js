// apply.js - points the mod missions at the swapped / single-only breeds and fixes the left ammunition lines
// (RobZ Realism, 2026-12-05). Rules: notes/robz-single-only-guidelines.md parts 2, 4, 6.
//
//   1. {Human "<base breed>"} -> the roles.json target (by mission year), comment with the old breed
//   2. ammunition lines a unit cannot fire (AMMO table below), by the entity that owns the {Inventory}
//   3. the base tutorial units file: a fixed copy in the mod (a mod file at the same path wins over the pak)
//   4. sdkfz232.def: its own 20 mm and MG load (pattern of sdkfz222.def)
//   5. missing mission text reinf_arty_hint in the .lng of missions that use it
// Run: node apply.js [--check]   a second run changes nothing; --check writes nothing, exit 1 if work is left
'use strict';
const fs = require('fs');
const L = require('./lib');
// superseded 2026-12-05 (job spinplace): inplace.js undid these swaps and a rerun would redo them, so this script
// runs only with --legacy (notes/robz-single-only-guidelines.md part 10)
if (!process.argv.includes('--legacy')) {
  console.log('ROBZ-ALERT robz_legacy_script: apply.js is superseded by inplace.js; add --legacy to run it anyway');
  process.exit(1);
}

const roles = JSON.parse(fs.readFileSync(L.HERE + '/roles.json', 'utf8'));
const NOTE = '; ' + L.OWNER + ' - was ';
const stats = { breeds: 0, ammo: 0, ammoOut: 0, files: 0, lng: 0, def: 0, tutorial: 0 };
const changed = [];
let problems = 0;

// ---- ammunition rules: unit -> { old tags: new tags | null (line becomes a comment) } -------------------------
// new = an item the unit gun takes (weapon {filling} tags), checked by verify.js; counts are kept
const AMMO = {
  'a6m_m21_86':  { 'bullet20 eng zenite ap ammo': 'dshk_belt ammo', 'hmgun ammo': 'dshk_belt ammo' },   // gun dshk
  'bf109g':      { 'bullet20 eng zenite ap ammo': 'bullet20 airplane ammo' },                          // 20mm_mg151
  'p-51mustang': { 'bullet20 eng zenite ap ammo': 'bullet20 airplane ammo' },                          // 20mm_mg151
  'flak38':      { 'bullet20 eng zenite ap ammo': 'bullet20 ger zenite ap ammo' },                     // 20mm_flak38_x4
  'sdkfz232':    { 'bullet20 eng zenite ap ammo': 'bullet20 ger zenite ap ammo' },                     // 20mm_kwk30
  'humber':      { 'mg_mauser belt red ammo': null },                                                   // no gun takes it
  'm4a3m':       { 'mgun ammo': 'hmgun ammo' },                                                         // browning item
  'pg1':         { 'mgun ammo': 'rus_mg_belt ammo' },                                                   // ds
  // base tutorial units file
  'willysmb':    { 'mgun ammo': 'springfield_belt ammo' },
  'type97':      { 'mgun ammo': 'type99_mag ammo' },
  'chi-ha47':    { 'bullet47 ap ammo': 'bullet47 jap aphe ammo', 'bullet47 fg ammo': 'bullet47 jap fg ammo',
                   'bullet47 apcr ammo': null, 'mgun ammo': 'type97_mag ammo' },
  'lvt4':        { 'bullet75 fg ammo': 'bullet75 usm8 fg ammo', 'mgun ammo': 'springfield_belt ammo' },
};
const TUT_UNITS = new Set(['willysmb', 'type97', 'chi-ha47', 'lvt4']);   // only in the tutorial units file
const quoteTags = s => s.split(' ').map(w => '"' + w + '"').join(' ');

// ---- one mission text ----------------------------------------------------------------------------------------
function fixMission(text, year, tutorial) {
  const ls = L.splitLines(text);
  const ent = {};                                   // 0xid -> entity name
  for (const l of ls) { const m = /^\t\{Entity\s+"([^"]*)"\s+(0x[0-9a-f]+)/.exec(l.body); if (m) ent[m[2]] = m[1]; }
  let inv = null, depth = tutorial ? 1 : 0, n = 0;     // the tutorial units file is a fragment inside {mission
  for (const l of ls) {
    const code = l.body.replace(/;.*$/, '');
    let m;
    // 1. breeds
    if ((m = /^\t\{Human\s+"([^"]*)"/.exec(l.body))) {
      const r = roles.rows.find(x => x.base === m[1] && x.act !== 'keep');
      if (r) {
        const to = r.act === 'swap' ? (r.target[year] || Object.values(r.target)[0]) : r.target;
        l.body = l.body.replace('"' + m[1] + '"', '"' + to + '"') + '\t' + NOTE + m[1];
        stats.breeds++; n++;
      }
    }
    // 2. ammunition inside {Inventory 0xid} of an entity
    if (depth === 1 && (m = /^\t\{Inventory\s+(0x[0-9a-f]+)/.exec(l.body))) inv = ent[m[1]] || null;
    if (inv && AMMO[inv] && (tutorial || !TUT_UNITS.has(inv)) && (m = /\{item\s+((?:"[^"]*"\s*)+)(\d+)?/.exec(code))) {
      const tags = [...m[1].matchAll(/"([^"]*)"/g)].map(x => x[1]).join(' ');
      if (tags in AMMO[inv]) {
        const to = AMMO[inv][tags];
        if (to) { l.body = l.body.replace(m[1].trim(), quoteTags(to)) + '\t' + NOTE + tags; stats.ammo++; }
        else { l.body = l.body.replace(/^(\s*)\{item\s+.*$/, (s, ws) => ws + NOTE + tags + ' ' + (m[2] || '') + ', no gun of ' + inv + ' takes it'); stats.ammoOut++; }
        n++;
      }
    }
    for (const c of code) { if (c === '{') depth++; else if (c === '}') depth--; }
    if (depth <= 1) inv = null;                     // the block of this entity closed
  }
  return { text: L.joinLines(ls), n };
}

function put(file, text, before) {
  if (text === before) return;
  const b0 = L.braces(before || ''), b1 = L.braces(text);
  if (before != null && (b1.end !== b0.end || b1.min < b0.min)) { console.log('FAIL braces would change', file); problems++; return; }
  changed.push(file.slice(L.MOD.length + 1)); stats.files++;
  if (L.CHECK) { problems++; return; }
  L.writeL1(file, text);
}
const eolOf = t => (t.includes('\r\n') ? '\r\n' : '\n');

// ---- 1 + 2: missions -----------------------------------------------------------------------------------------
for (const m of L.missions()) {
  const t = L.readL1(m.file), tut = /skirmish_units\(tutorial\)/.test(m.key);
  const r = fixMission(t, L.YEAR[m.name] || 1944, tut);
  put(m.file, r.text, t);
}

// ---- 3: tutorial units file (base copy -> mod, then the same fixes) --------------------------------------------
const TUT = 'resource/map/single/06_bonus/00_tutorial/skirmish_units(tutorial).mi';
if (!L.isMod(TUT)) {
  const base = L.read(TUT);
  if (!base) { console.log('FAIL tutorial units file not found in the base game'); problems++; }
  else {
    const r = fixMission(base, 1944, true);
    const head = '; 2026-12-05 owner: "If there is a direct swap do it" - RobZ copy of the base game file with ' + r.n +
      ' ammunition lines fixed (build/singleonly/apply.js); a mod file at this path is read before the pak copy' + eolOf(base);
    put(L.MOD + '/' + TUT, head + r.text, null); stats.tutorial = r.n;
  }
}

// ---- 4: sdkfz232.def own load (pattern sdkfz222.def: 20mm_kwk30 + mg34) -------------------------------------------
// sdkfz232 is in no multiplayer unit set: single-player effect only. Anchors are whole lines, each found once.
const DEF = L.MOD + '/resource/entity/-vehicle/btr/sdkfz232/sdkfz232.def';
{
  const t = L.readL1(DEF), eol = eolOf(t), T3 = '\t\t\t';
  const C = '\t; ' + L.OWNER + ', load of sdkfz222.def [I] - was ';
  const rep = [
    [T3 + '{item "ammo bullet20 zenite" 1350}', [T3 + '{item "ammo bullet20 ger zenite ap" 80}' + C + 'ammo bullet20 zenite 1350, no gun took it',
      T3 + '{item "ammo bullet20 ger zenite apcr" 40}', T3 + '{item "ammo bullet20 ger zenite fg" 80}']],
    [T3 + '{item "ammo mgun" 700}', [T3 + '{item "ammo mg_mauser belt" 400}' + C + 'ammo mgun 700, mg34 takes mg_mauser',
      T3 + '{item "ammo mg_mauser belt ap" 300}']],
    [T3 + '{weapon "20mm_kwk30" filling "ammo bullet20 zenite" 10}',
      [T3 + '{weapon "20mm_kwk30" filling "ammo bullet20 ger zenite" 10}' + C + 'filling ammo bullet20 zenite']],
  ];
  let u = t, done = 0;
  for (const [a, b] of rep) {
    const n = u.split(a + eol).length - 1;
    if (n === 1) { u = u.replace(a + eol, b.join(eol) + eol); done++; }
    else if (!u.includes(b[0].split('\t;')[0] + '\t;')) { console.log('FAIL sdkfz232 anchor found ' + n + ' times: ' + a.trim()); problems++; }
  }
  if (done) { stats.def = done; put(DEF, u, t); }
}

// ---- 5: reinf_arty_hint text -----------------------------------------------------------------------------------
const HINT = '\t{"reinf_arty_hint" "Call in an artillery strike on the marked area."}';
for (const m of L.missions()) {
  if (!/\/0\.mi$/.test(m.key) || !L.readL1(m.file).includes('$/reinf_arty_hint')) continue;
  const parts = m.key.split('/'), lng = L.MOD + '/localization/mission/single/' + parts[3] + '/' + parts[4] + '.lng';
  if (!fs.existsSync(lng)) { console.log('NOTE no mod .lng for', m.name); continue; }
  const t = L.readL1(lng); if (/"reinf_arty_hint"/.test(t)) continue;
  const ls = L.splitLines(t); const i = ls.findIndex(l => /^\s*\{"reinf_arty"\s/.test(l.body));
  if (i < 0) { console.log('FAIL no reinf_arty anchor in', lng); problems++; continue; }
  ls.splice(i + 1, 0, { body: '\t; ' + L.OWNER + ' - key was missing (raw key shown)', end: ls[i].end }, { body: HINT, end: ls[i].end });
  put(lng, L.joinLines(ls), t); stats.lng++;
}

console.log(JSON.stringify(stats));
console.log('files ' + (L.CHECK ? 'to change' : 'changed') + ': ' + changed.length);
if (!L.CHECK) fs.writeFileSync(L.HERE + '/apply-last.txt', changed.join('\n') + '\n');
process.exit(problems ? 1 : 0);

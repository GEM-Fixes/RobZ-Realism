#!/usr/bin/env node
// =====================================================================================================================
// axisminorammo.js : Axis minor shell loads, audit table and fixes (job axisminorammo, wave 23, 2026-12-05)
//
// Owner, 2026-12-05: "Check that axis minor have accurate amount of shells in total and of each type in their
// inventory by historical cases. Cannon classes have fixed amount use Germany as a reference"
//
// Usage:   node axisminorammo.js            print the German reference scheme and the audit table (read only)
//          node axisminorammo.js --apply    write the FIX rows into the defs (byte safe, re-runnable: a row already
//                                           at its target is skipped), then print the table again
// Exit:    0 OK; 1 a check failed (anchor not found once, item does not resolve or does not fit the gun, box overflow,
//          brace balance or line ends changed).
//
// Method (notes/robz-axis-minor-ammo.md):
//   Vehicles      total = historical stowage of the variant [H] where a source gives it; split = the historical
//                 split where given, else the share of the comparable German vehicle in the mod (same role, year).
//   Towed guns    total and split = the German towed gun of the same class (role + calibre band) in the mod.
//   Both          types limited to the rounds the gun fired and that already exist as mod items; no special round
//                 (APCR / HVAP / HEAT / incendiary / WP) is added; a German special or smoke share that the gun has
//                 no item for goes to AP (anti-tank guns) or HE (howitzers, field guns), as pak36_41 did (0zi X7).
//   Year          the Axis minor buy list is one file tagged 44 (as423 42-45): every row is read as 1944.
// Tags:    [H] historical source named, [W] War Thunder wiki (last resort), [E] estimate, [I] inferred, [T] not run
//          in the game (every row).
// =====================================================================================================================
'use strict';
const fs = require('fs');
const path = require('path');

const MOD   = path.resolve(__dirname, '../../robz realism mod 1.31.0/resource');
const VEH   = MOD + '/entity/-vehicle/';
const BASEX = 'E:/arsenal-tmp/rounds/axis/base';           // base game set/stuff extract (read only)
const APPLY = process.argv.includes('--apply');
const OWNER = 'Check that axis minor have accurate amount of shells in total and of each type in their inventory by ' +
              'historical cases. Cannon classes have fixed amount use Germany as a reference';
const TAG   = '2026-12-05 owner: "' + OWNER + '"';

// ---- German reference scheme (towed guns): class -> German def (read live from the mod) ----------------------------
const GER = [
  ['AA 20 mm single',           'cannon/2cm_flak38/2cm_flak38.def'],
  ['AA 20 mm quad',             'cannon/2cm_flakvierling38/2cm_flakvierling38.def'],
  ['AA 37 mm',                  'cannon/37mm_flak_36/37mm_flak_36.def'],
  ['AT 37 mm (1942 on)',        'cannon/pak36/pak36.def'],
  ['AT 50 mm',                  'cannon/pak38/pak38.def'],
  ['AT 75 mm',                  'cannon/pak40/pak40.def'],
  ['AA/AT 88-90 mm dual role',  'cannon/flak36a/flak36a_body.inc'],
  ['AT 88-128 mm heavy',        'cannon/pak43/pak43.def'],
  ['Light infantry gun 75 mm',  'cannon/75mm_leig18/75mm_leig18.def'],
  ['Heavy infantry gun 150 mm', 'cannon/15_cm_sig33/15_cm_sig33.def'],
  ['Field howitzer 105 mm',     'cannon/lefh18/lefh18.def'],
  ['Heavy howitzer 150-155 mm', 'cannon/sfh18/sfh18.def'],
  ['Heavy gun 149-170 mm',      'cannon/k18/k18.def'],
  ['Super-heavy howitzer 210',  'cannon/morser18/morser18.def'],
  ['Mortar 81-120 mm',          'mortars/sgrw_34/sgrw_34.def'],
];

// ---- Audit rows -------------------------------------------------------------------------------------------------------
// t = target counts by item (exact item text of the def); omitted = no change. why = basis, one line.
const ROWS = [
  // ---------------- vehicles ----------------
  { u: 'as423', def: 'car/as423/as423.def', gun: '47 mm 47/32', yr: '42-45', v: 'UNSURE',
    why: 'no stowage figure for the AS.42 47/32: War Thunder 312 (game data), AS mod. 43 prototype 160 (forum)' },
  { u: 'fiataa35', def: 'car/fiataa35/fiataa35.def', gun: '20 mm Scotti (truck)', yr: '44', v: 'UNSURE',
    why: 'no stowage figure found for the Fiat truck with 20 mm Scotti' },
  { u: 'csaba39m', def: 'btr/csaba39m/csaba39m.def', gun: '20 mm 36M', yr: '44', v: 'FIX',
    t: { 'ammo bullet20_hun zenite': 120, 'ammo bullet20_hun zenite fg': 80 },
    why: '[H] Wikipedia 39M Csaba: 200 rounds in 40 five-round magazines; split [E] SdKfz 222 AP+APCR share 60 %' },
  { u: 'panhard_rom', def: 'btr/panhard_rom/panhard_rom.def', gun: '25 mm SA 35', yr: '44', v: 'FIX',
    t: { 'bullet25_fra ap': 90, 'bullet25_fra fg': 60 },
    why: '[H] Wikipedia Panhard 178: 150 rounds of 25 mm; split [E] SdKfz 222 AP+APCR share 60 %' },
  { u: 'ab41', def: 'btr/ab41/ab41.def', gun: '20 mm Breda 35', yr: '44', v: 'OK',
    why: '[H] Wikipedia, Comando Supremo: 456 rounds; split 1:1 kept (0zi, GoH Breda units)' },
  { u: 'm15_contraereo', def: 'tank_light/m15_contraereo/m15_contraereo.def', gun: '4 x 20 mm Scotti', yr: '44',
    v: 'UNSURE', why: 'prototype, no stowage figure found' },
  { u: 'nimrod', def: 'tank_light/nimrod/nimrod.def', gun: '40 mm 36M Bofors', yr: '44', v: 'FIX',
    t: { 'bullet40_hun zenite': 320, 'bullet40_hun zenite fg': 320 },
    why: '[H] Wikipedia 40M Nimrod: 640 rounds in 4 stowage areas of 160; split 1:1 [E] as Ostwind 37 mm' },
  { u: 'm1139', def: 'tank_medium/m1139/m1139.def', gun: '37 mm 37/40', yr: '44', v: 'OK',
    why: '[H] Wikipedia M11/39: 84 rounds (MG 2808 also matches)' },
  { u: 'm7518', def: 'tank_medium/m7518/m7518.def', gun: '75 mm 75/18', yr: '44', v: 'FIX',
    t: { 'bullet75_ita ap': 14, 'bullet75_ita cu': 5, 'bullet75_ita fg': 25 },
    why: '[H] Wikipedia Semovente 75/18: 44 rounds; split [E] StuG III E 14/20/4 sm/6 HEAT (smoke to HE, EP kept 5)' },
  { u: 'bt42', def: 'tank_light/bt42/bt42.def', gun: '114 mm H/18', yr: '44', v: 'FIX',
    t: { 'ammo bullet114_fin fg': 47, 'ammo bullet114_fin heat': 3 },
    why: '[H] BT-42 manual (Parola museum, via Wikipedia): 50 rounds; HEAT kept at 3 (not raised), rest HE' },
  { u: 'toldi1', def: 'tank_light/toldi1/toldi1.def', gun: '20 mm 36M', yr: '44', v: 'FIX',
    t: { 'bullet20_hun zenite': 120, 'bullet20_hun zenite fg': 88 },
    why: '[H] Quartermaster Section, Tank Archives: 208 (OnWar 52, WT 200); split [E] Pz II F AP+APCR share 58 %' },
  { u: 'toldi2', def: 'tank_light/toldi2/toldi2.def', gun: '40 mm 42M (Toldi IIa)', yr: '44', v: 'FIX',
    t: { 'bullet40_hun ap': 28, 'bullet40_hun fg': 27 },
    why: '[W] War Thunder wiki only: 55 rounds; split [E] Pz III M AP+APCR share 52 %' },
  { u: 'zrinyi2', def: 'tank_medium/zrinyi2/zrinyi2.def', gun: '105 mm 40/43M', yr: '44', v: 'FIX',
    t: { 'bullet105_hun fg': 46, 'bullet105_hun heat': 6 },
    why: '[H] Wikipedia 43M Zrinyi: 52 rounds; HEAT at the StuH 42 count 6 (was 10), rest HE (no AP or smoke item)' },
  { u: 'turan1', def: 'tank_medium/turan1/turan1.def', gun: '40 mm 41M', yr: '44', v: 'FIX',
    t: { 'bullet40_hun ap': 52, 'bullet40_hun fg': 49 },
    why: '[H] AFV table 1941, Warfare History Network, Wikipedia: 101 rounds; split [E] Pz III M AP+APCR 52 %' },
  { u: 'turan2', def: 'tank_medium/turan2/turan2.def', gun: '75 mm 41M short', yr: '44', v: 'FIX',
    t: { 'ammo bullet75_hun ap': 26, 'ammo bullet75_hun fg': 26 },
    why: '[H] Probst, AFV News 1977: 52 (QMS / OnWar 56); split [E] Pz IV E AP+HEAT 49 %, smoke to HE' },
  { u: 'turan3', def: 'tank_medium/turan3/turan3.def', gun: '75 mm 43M long', yr: '44', v: 'UNSURE',
    why: 'Turan III was a prototype: no stowage figure; now 82 (50 / 27 / 5 APCR)' },
  { u: 'turan3_vet', def: 'tank_medium/turan3/turan3_vet.def', gun: '75 mm 43M long', yr: '44', v: 'UNSURE',
    why: 'as turan3' },
  { u: 'zrinyi1', def: 'tank_medium/zrinyi1/zrinyi1.def', gun: '75 mm 43M long', yr: '44', v: 'UNSURE',
    why: 'Zrinyi I was a prototype: no stowage figure; now 82 (50 / 27 / 5 APCR)' },
  { u: 'pz6e_hungarian', def: 'tank_heavy/pz6e/pz6e_hungarian.def', gun: '88 mm KwK 36', yr: '44', v: 'FIX',
    t: { 'bullet88 ger apcbc': 43, 'bullet88 ger fg': 41, 'bullet88 ger apcr': 2, 'bullet88 ger heat': 5 },
    why: 'same tank as the German Tiger E: German pz6e load 43/41/2/5 (Tiger E [H] 92)' },
  { u: 'panther5g_hungarian', def: 'tank_medium/pz5g_veteran/panther5g_hungarian.def', gun: '75 mm KwK 42', yr: '44',
    v: 'FIX', t: { 'ammo bullet75 gerl apcbc': 37, 'ammo bullet75 gerl fg': 41, 'ammo bullet75 gerl apcr': 4 },
    why: 'same tank as the German Panther G: German pz5g load 37/41/4 = 82 [H]' },
  { u: 'tacam_t60', def: 'tank_light/tacam_t60/tacam_t60.def', gun: '76.2 mm F-22', yr: '44', v: 'FIX',
    t: { 'bullet76 rus br350b': 13, 'bullet76 rus fg': 31 },
    why: '[H] Wikipedia TACAM T-60: 44 rounds; split [I] the TACAM R-2 standard load 9 AP / 21 HE (30 %)' },
  { u: 'tacam_r2', def: 'tank_light/tacam_r2/tacam_r2.def', gun: '76.2 mm ZiS-3', yr: '44', v: 'FIX',
    t: { 'bullet76 rus br350b': 9, 'bullet76 rus fg': 21 },
    why: '[H] Wikipedia TACAM R-2: 30 rounds, 21 HE and 9 AP' },
  { u: '3ro', def: 'car/3ro/3ro.def', gun: '90 mm 90/53 (truck)', yr: '44', v: 'UNSURE',
    why: 'no stowage figure found for the Lancia 3Ro 90/53' },
  { u: 'm9053', def: 'tank_medium/m9053/m9053.def', gun: '90 mm 90/53', yr: '44', v: 'FIX',
    t: { 'bullet90_ita ap': 6, 'bullet90_ita fg': 2 },
    why: '[H] Wikipedia Semovente 90/53: 8 rounds on board (26 in the L6 carrier + 40 in its trailer); split [E] Marder III M 70 %' },
  { u: 'm9053_vet', def: 'tank_medium/m9053/m9053_vet.def', gun: '90 mm 90/53', yr: '44', v: 'FIX',
    t: { 'bullet90_ita ap': 6, 'bullet90_ita fg': 2 }, why: 'as m9053' },
  { u: 'm149', def: 'tank_medium/m149/m149.def', gun: '149 mm 149/40', yr: '44', v: 'UNSURE',
    why: 'no on-board stowage figure (rounds came with support vehicles); now 20 HE' },
  { u: 'm149_vet', def: 'tank_medium/m149/m149_vet.def', gun: '149 mm 149/40', yr: '44', v: 'UNSURE', why: 'as m149' },
  { u: 'pz6e_ace', def: 'tank_heavy/pz6e_ace/pz6e_ace.def', gun: '88 mm KwK 36', yr: '44', v: 'UNSURE',
    why: 'shared with the ger_ss 43-45 lists (German unit): 40/40/6/5 vs German pz6e 43/41/2/5, left, German list' },
  { u: 'karlthor', def: 'cannon/karlthor/karlthor.def', gun: '60 cm Karl', yr: '44', v: 'OK',
    why: 'German def shared with the German lists: reference, not subject' },
  // ---------------- towed guns ----------------
  { u: '22', def: 'cannon/Scotti_20mm/22.def', gun: '20 mm Scotti', yr: '44', v: 'FIX', cls: 'AA 20 mm single',
    t: { 'bullet20_ita zenite': 150, 'bullet20_ita zenite fg': 90 },
    why: 'class AA 20 mm single = 2cm Flak 38 240 (90 AP / 60 APCR / 90 HE); no APCR item: its share to AP' },
  { u: '37mm_bofors', def: 'cannon/37mm_bofors/37mm_bofors.def', gun: '37 mm Bofors (fin)', yr: '44', v: 'FIX',
    cls: 'AT 37 mm (1942 on)', t: { 'bullet37_fin ap': 16, 'bullet37_fin fg': 5 },
    why: 'class AT 37 mm = PaK 36 21 (6/5/5 APCR/5 HEAT); Bofors fired AP + HE only (0zi): specials to AP' },
  { u: 'resita', def: 'cannon/resita/resita.def', gun: '75 mm Resita M1943', yr: '44', v: 'FIX', cls: 'AT 75 mm',
    t: { 'bullet75 ger apcbc': 10, 'bullet75 ger fg': 5, 'bullet75 ger apcr': 4 },
    why: 'class AT 75 mm = PaK 40 19 (5/5/4 APCR/5 HEAT); no HEAT carried: its share to AP' },
  { u: 'elite_resita', def: 'cannon/resita/elite_resita.def', gun: '75 mm Resita M1943', yr: '44', v: 'FIX',
    cls: 'AT 75 mm', t: { 'bullet75 ger apcbc': 10, 'bullet75 ger fg': 5, 'bullet75 ger apcr': 4 },
    why: 'as resita (German elite PaK 38 carries the PaK 38 load)' },
  { u: 'cannone9053', def: 'cannon/cannone9053/cannone9053.def', gun: '90 mm 90/53', yr: '44', v: 'FIX',
    cls: 'AA/AT 88-90 mm dual role', t: { 'bullet90_ita ap': 14, 'bullet90_ita fg': 6 },
    why: 'class AA/AT 88-90 mm = Flak 36 20 (5/6/4 APCR/5 HEAT); AP + HE items only: specials to AP' },
  { u: 'flak36a_fin', def: 'cannon/flak36a/flak36a_body.inc', gun: '88 mm Flak 36', yr: '44', v: 'OK',
    cls: 'AA/AT 88-90 mm dual role', why: 'shares the German flak36a body include' },
  { u: 'pak43', def: 'cannon/pak43/pak43.def', gun: '88 mm PaK 43', yr: '44', v: 'OK', cls: 'AT 88-128 mm heavy',
    why: 'German def shared with the German lists' },
  { u: 'skoda_75mm_gebirgskanone', def: 'cannon/skoda_75mm_gebirgskanone/skoda_75mm_gebirgskanone.def',
    gun: '75 mm Skoda M.15', yr: '44', v: 'OK', cls: 'Light infantry gun 75 mm',
    why: 'equal to the leIG 18 (6 HE / 5 HEAT, German items); HEAT date for this gun [I]' },
  { u: '155mm_mle1917', def: 'cannon/155mm_mle1917/155mm_mle1917.def', gun: '155 mm C 17 S', yr: '44', v: 'FIX',
    cls: 'Heavy howitzer 150-155 mm', t: { 'ammo bullet155_fra fg': 12 },
    why: 'class heavy howitzer = sFH 18 12 (6 HE / 6 smoke); no 155 fra smoke item the gun loads: smoke to HE' },
  { u: 'obice14940', def: 'cannon/obice14940/obice14940.def', gun: '149 mm 149/40', yr: '44', v: 'FIX',
    cls: 'Heavy gun 149-170 mm', t: { 'ammo bullet149_ita fg': 3 },
    weapon: ['{weapon "210mm_gun" filling "bullet149_ita fg" 3}', '{weapon "149mm_obice" filling "bullet149_ita fg" 3}'],
    why: 'class heavy gun = 17 cm K 18 3 HE; defect: the 210mm_gun (filling bullet210_ita) could not load its 149 mm rounds' },
  { u: 'obice210', def: 'cannon/obice210/obice210.def', gun: '210 mm 210/22', yr: '44', v: 'FIX',
    cls: 'Super-heavy howitzer 210', t: { 'ammo bullet210_ita': 2 },
    why: 'class super-heavy howitzer = 21 cm Moerser 18 2 HE' },
  { u: 'sgrw_34', def: 'mortars/sgrw_34/sgrw_34.def', gun: '81 mm sGrW 34', yr: '44', v: 'OK', cls: 'Mortar 81-120 mm',
    why: 'German def shared with the German lists' },
  { u: 'sgrw_42', def: 'mortars/pm_38/sgrw_42.def', gun: '120 mm sGrW 42', yr: '44', v: 'OK', cls: 'Mortar 81-120 mm',
    why: 'German def shared with the German lists' },
  { u: 'brixia45', def: 'cannon/Brixia45/brixia45.def', gun: '45 mm Brixia mortar', yr: '44', v: 'UNSURE',
    why: 'no German light mortar emplacement to set the class; now 20 HE' },
];

// ---- stuff index (mod over base), item resolution and weapon filling ----------------------------------------------
const walk = (d, o = []) => { let e; try { e = fs.readdirSync(d, { withFileTypes: true }); } catch { return o; }
  for (const x of e) { const p = path.join(d, x.name); x.isDirectory() ? walk(p, o) : o.push(p); } return o; };
const strip = s => s.replace(/;[^\n]*/g, '');
const stuff = new Map();
for (const [root, src] of [[BASEX + '/set/stuff', 'base'], [MOD + '/set/stuff', 'mod']])
  for (const f of walk(root)) { const b = path.basename(f); if (b.startsWith('.') || /\.(pattern|inc|presets)$/i.test(b)) continue;
    const rel = path.relative(root, f).split(path.sep).join('/').toLowerCase(); stuff.set(rel, { rel, f, src, tags: b.toLowerCase().split('.') }); }
const items = [...stuff.values()].sort((a, b) => a.rel < b.rel ? -1 : 1);
const isW = it => /^(gun|reactive|bazooka|mortar|special|smokegun|flame|missile)\//.test(it.rel) && !it.tags.includes('ammo');
const match = s => { const w = s.toLowerCase().replace(/^ammo\s+/, '').split(/\s+/).filter(Boolean); return items.filter(it => w.every(x => it.tags.includes(x))); };
function fill(it, d = 0) { const t = strip(fs.readFileSync(it.f, 'latin1')); const fl = (t.match(/\{filling\s+"([^"]+)"/) || [])[1];
  if (fl) return fl; const fr = (t.match(/\{from\s+"([^"]+)"/) || [])[1]; if (fr && d < 6) { const p = match(fr).filter(x => x !== it && isW(x)); if (p[0]) return fill(p[0], d + 1); } return null; }
function invOf(it, d = 0) { const t = strip(fs.readFileSync(it.f, 'latin1')); const m = t.match(/\{inventory([\s\S]*?)\n\s*\}/);
  if (m) { const s = m[1].match(/\{size\s+(\d+)\s+(\d+)\}/i), w = m[1].match(/\{weight\s+([\d.]+)\}/i);
    if (s || w) return { w: s ? +s[1] : 1, h: s ? +s[2] : 1, wt: w ? +w[1] : 100 }; }	// weight 100 = shell pattern default
  return null; }

// ---- def parsing --------------------------------------------------------------------------------------------------
function readDef(rel) { return fs.readFileSync(VEH + rel, 'latin1'); }
function loadOf(text) { const t = strip(text); const o = {};
  for (const m of t.matchAll(/\{item\s+"([^"]+)"\s*(\d*)\s*\}/g)) {
    const pick = match(m[1]).filter(x => !isW(x))[0];
    if (!pick || !/^(shell|reactive)\//.test(pick.rel)) continue;
    o[m[1]] = (o[m[1]] || 0) + (+m[2] || 1); }
  return o; }
const sum = o => Object.values(o).reduce((a, b) => a + b, 0);
const short = k => k.replace(/^ammo\s+/, '').replace(/^\S+\s*/, '') || 'he';
const fmt = o => Object.keys(o).length ? sum(o) + ' (' + Object.entries(o).map(([k, v]) => short(k) + ' ' + v).join(' / ') + ')' : '-';
function braces(t) { const s = strip(t); return (s.match(/\{/g) || []).length - (s.match(/\}/g) || []).length; }
function eolSig(t) { return (t.match(/\r\n/g) || []).length + ':' + (t.match(/(^|[^\r])\n/g) || []).length; }

// ---- checks on a def text -------------------------------------------------------------------------------------------
function checkDef(rel, text) {
  const errs = []; const t = strip(text);
  const ws = [...new Set([...t.matchAll(/\{weapon\s+"([^"]+)"/g)].map(m => m[1].toLowerCase()))];
  const fills = ws.map(w => { const g = match(w).filter(isW)[0]; return g ? fill(g) : null; }).filter(Boolean);
  let cells = 0;
  const box = /tank\.ext/.test(text) ? 15000 : 10000;          // tank_unarmed.ext Weight 15000; car / armoredcar / cannon 10000
  for (const m of t.matchAll(/\{item\s+"([^"]+)"\s*(\d*)\s*\}/g)) {
    const all = match(m[1]).filter(x => !isW(x)); const pick = all[0];
    if (!pick) { if (/^(ammo |bullet|mortar|shell)/i.test(m[1])) errs.push('item does not resolve: "' + m[1] + '"'); continue; }
    if (!/^(shell|reactive)\//.test(pick.rel)) continue;
    const ok = fills.some(f => f.toLowerCase().replace(/^ammo\s+/, '').split(/\s+/).every(x => pick.tags.includes(x)));
    if (!ok) errs.push('gun cannot load "' + m[1] + '" (' + pick.rel + ')');
    const inv = invOf(pick);
    if (inv) { const per = Math.max(1, Math.floor(box / inv.wt)); cells += Math.ceil((+m[2] || 1) / per) * inv.w * inv.h; }
  }
  if (cells > 60) errs.push('shell stacks need ' + cells + ' cells, box has 60');
  return { errs, cells };
}

// ---- German reference table ----------------------------------------------------------------------------------------
const out = [];
out.push('German reference scheme (towed guns, read from the mod defs now)');
out.push(pad('class', 27) + pad('German def', 46) + 'rounds (types)');
for (const [cls, rel] of GER) out.push(pad(cls, 27) + pad(rel, 46) + fmt(loadOf(readDef(rel))));
out.push('');

// ---- apply -----------------------------------------------------------------------------------------------------------
let bad = 0; const changed = [];
function setCount(text, item, n) {
  const lines = text.split(/(?<=\n)/); let hit = -1, was = null;
  const re = new RegExp('\\{item\\s+"' + item.replace(/[.*+?^${}()|[\]\\]/g, '\\$&') + '"\\s*(\\d*)\\s*\\}');
  lines.forEach((l, i) => { const code = l.replace(/;.*$/, ''); const m = code.match(re); if (m) { if (hit >= 0) hit = -2; else if (hit === -1) { hit = i; was = +m[1] || 1; } } });
  if (hit < 0) throw new Error('item "' + item + '" found ' + (hit === -1 ? 0 : 'more than one') + ' times');
  if (was === n) return { text, was, same: true };
  const l = lines[hit]; const eol = (l.match(/\r?\n$/) || [''])[0]; const body = l.slice(0, l.length - eol.length);
  const ci = body.indexOf(';'); const code = ci >= 0 ? body.slice(0, ci) : body; const old = ci >= 0 ? body.slice(ci + 1).trim() : '';
  const code2 = code.replace(re, m => m.replace(/\s*\d*\s*\}$/, ' ' + n + '}'));
  lines[hit] = code2.replace(/\s+$/, '') + '\t; 2026-12-05 axisminorammo: was ' + was + (old ? '; earlier: ' + old : '') + eol;
  return { text: lines.join(''), was, same: false };
}
for (const r of ROWS) {
  const before = readDef(r.def); r.now = loadOf(before);
  if (r.v !== 'FIX' || !r.t) continue;
  let text = before; let any = false;
  for (const [it, n] of Object.entries(r.t)) { const s = setCount(text, it, n); text = s.text; if (!s.same) any = true; }
  if (r.weapon && text.includes(r.weapon[0])) {
    if (text.split(r.weapon[0]).length !== 2) throw new Error(r.def + ': weapon anchor not found once');
    const lines = text.split(/(?<=\n)/); const i = lines.findIndex(l => l.includes(r.weapon[0]));
    const eol = (lines[i].match(/\r?\n$/) || [''])[0]; const body = lines[i].slice(0, lines[i].length - eol.length);
    lines[i] = body.replace(r.weapon[0], r.weapon[1]) + '\t; ' + TAG + ': the 149/40 gun now fires its own 149 mm rounds (' +
      'filling bullet149_ita); was ' + r.weapon[0] + ', a 210 mm gun with filling bullet210_ita that could not load them' + eol;
    text = lines.join(''); any = true;
  }
  if (any) {
    // one dated header comment above the inventory extender, once per def
    const anchor = /^([ \t]*)\{extender "inventory"/m;
    if (!/axisminorammo header/.test(text)) {
      const n = (strip(text).match(/\{extender "inventory"/g) || []).length;
      if (n !== 1 && !/body\.inc$/.test(r.def)) throw new Error(r.def + ': inventory extender found ' + n + ' times');
      const eol = text.includes('\r\n') ? '\r\n' : '\n';
      text = text.replace(anchor, (m, ind) => ind + '; ' + TAG + ' (axisminorammo header): ' + r.why.replace(/'/g, '') + eol + m);
    }
    if (braces(text) !== braces(before)) throw new Error(r.def + ': brace balance changed');
    const nb = (before.match(/\r\n/g) || []).length, na = (text.match(/\r\n/g) || []).length;
    const lb = before.split('\n').length, la = text.split('\n').length;
    if ((nb === lb - 1) !== (na === la - 1)) throw new Error(r.def + ': line ends changed');
    if (APPLY) { fs.writeFileSync(VEH + r.def, text, 'latin1'); changed.push('robz realism mod 1.31.0/resource/entity/-vehicle/' + r.def); }
    r.after = loadOf(text); r.chk = checkDef(r.def, text);
  } else { r.after = r.now; r.chk = checkDef(r.def, before); r.done = true; }
}
for (const r of ROWS) if (!r.chk) r.chk = checkDef(r.def, readDef(r.def));

// ---- audit table -----------------------------------------------------------------------------------------------------
function pad(s, n) { s = String(s); return s.length >= n ? s + ' ' : s + ' '.repeat(n - s.length); }
out.push('Audit table (' + (APPLY ? 'after --apply' : 'read only') + '); every row [T], year = buy list tag');
out.push(pad('unit', 26) + pad('gun', 24) + pad('year', 6) + pad('current', 40) + pad('target', 40) + pad('verdict', 8) + 'basis');
const cnt = { OK: 0, FIX: 0, UNSURE: 0 };
for (const r of ROWS) {
  cnt[r.v]++;
  const cur = r.v === 'FIX' && (APPLY || r.done) ? '(was) ' + fmt(r.now) : fmt(r.now);
  const tgt = r.t ? fmt(r.t) : (r.v === 'OK' ? 'as now' : 'owner');
  out.push(pad(r.u, 26) + pad(r.gun, 24) + pad(r.yr, 6) + pad(cur, 40) + pad(tgt, 40) + pad(r.v + (r.done ? '*' : ''), 8) + r.why);
  for (const e of r.chk.errs) { out.push('    CHECK ' + r.u + ': ' + e); bad++; }
}
out.push('');
out.push('units audited ' + ROWS.length + ' | OK ' + cnt.OK + ' | FIX ' + cnt.FIX + ' | UNSURE ' + cnt.UNSURE +
  ' | * = def already at target | checks ' + (bad ? bad + ' FAIL' : 'OK'));
if (APPLY) out.push('written: ' + (changed.length ? '\n  ' + changed.join('\n  ') : 'nothing (all at target)'));
console.log(out.join('\n'));
process.exit(bad ? 1 : 0);

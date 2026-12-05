// roles.js - role / swap table for the base-game breeds the mod missions use (RobZ Realism, 2026-12-05)
//
// Rules: notes/robz-single-only-guidelines.md part 2. Reads the missions and the breeds (mod over base game),
// writes roles.json (machine table for gen.js / apply.js) and roles.md (readable table) next to this file.
// Run: node roles.js            (no game file is written; --check only prints)
'use strict';
const fs = require('fs');
const L = require('./lib');
const TF = require('./texfit');

// ---- 1. base breeds in the missions, by mission year -------------------------------------------------------
const use = {};                                   // breed -> { n, years: {y: n}, missions: {m: n} }
for (const m of L.missions()) {
  const t = L.readL1(m.file);
  for (const x of t.matchAll(/^\t\{Human\s+"([^"]*)"/gm)) {
    const b = x[1], key = 'resource/set/breed/' + b + '.set';
    if (!L.view().files.has(key) || L.isMod(key)) continue;          // missing breeds are the scan's job; mod breeds are fine
    if (/(^|\/)single_only\//.test(b)) continue;
    const u = use[b] || (use[b] = { n: 0, years: {}, missions: {} });
    const y = L.YEAR[m.name] || 1944;
    u.n++; u.years[y] = (u.years[y] || 0) + 1; u.missions[m.name] = (u.missions[m.name] || 0) + 1;
  }
}

// ---- 2. TexMod variants the missions put on each base breed -------------------------------------------------
const tf = TF.run();
const vars = {};                                  // breed -> [variant ...] (one per TexMod line)
for (const r of tf.rows) if (r.kind === 'Human' && use[r.name] && r.variant && !r.skin) (vars[r.name] = vars[r.name] || []).push(r.variant.toLowerCase());
const skinVars = new Map();
const varsOf = skin => { if (!skinVars.has(skin)) { const u = skin ? tf.look(skin) : null; skinVars.set(skin, u ? u.all : new Set()); } return skinVars.get(skin); };

// ---- 3. candidates: every mod breed per army ----------------------------------------------------------------
const cand = {};                                  // army -> [info]
for (const [k] of L.view().files) {
  if (!/^resource\/set\/breed\/mp\/[^/]+\/.*\.set$/.test(k) || !L.isMod(k)) continue;
  const b = k.slice(19, -4), army = b.split('/')[1];
  if (/\/single_only\//.test(b)) continue;
  const i = L.breedInfo(b);
  if (i.tier === 'crew' || !i.skin) continue;
  (cand[army] = cand[army] || []).push(i);
}

function score(base, c, year) {
  let s = 0;
  if (c.icon === base.icon) s += 30;
  if (c.at !== base.at) s -= 40;                                          // steps 2 and 3: keep the AT kit as it was
  if (c.tier !== base.tier) s -= 10;
  const word = base.breed.split('/').pop().replace(/\d+[a-z]?$/, '');     // rifle, smg, mgun, squadleader ...
  if (word.length > 2 && c.breed.split('/').pop().includes(word)) s += 5;
  const yt = L.yearTag(c.breed); if (yt) s -= 4 * Math.abs(yt - year);
  for (const w of L.SPECIAL) if (c.breed.includes(w) && !base.breed.includes(w)) { s -= 25; break; }
  const v = vars[base.breed] || [];
  if (v.length) { const have = varsOf(c.skin); s += 30 * v.filter(x => have.has(x)).length / v.length; }
  return s;
}
const best = (list, base, year) => list.map(c => ({ c, s: score(base, c, year) }))
  .sort((a, b) => b.s - a.s || a.c.breed.length - b.c.breed.length || (a.c.breed < b.c.breed ? -1 : 1))[0];

// ---- 4. pick per breed and year ----------------------------------------------------------------------------
const rows = [];
for (const [b, u] of Object.entries(use).sort((a, b) => b[1].n - a[1].n)) {
  const army = b.split('/')[1], base = L.breedInfo(b);
  if (!b.startsWith('mp/')) { rows.push({ base: b, army: '-', role: 'mission character', n: u.n, years: u.years, act: 'keep', note: 'special breed, left as it is' }); continue; }
  const all = (cand[army] || []).filter(c => c.tier !== 'sniper' || base.tier === 'sniper');
  const s1 = all.filter(c => c.cls === base.cls && c.tier === base.tier && c.at === base.at);
  const s2 = all.filter(c => c.cls === base.cls);
  const s3 = all.filter(c => c.tier === base.tier);
  const role = base.tier + ' ' + base.cls + (base.at ? '+AT' : '') + ' (' + base.icon + ')';
  if (s1.length) {
    const per = {};
    for (const y of Object.keys(u.years)) per[y] = best(s1, base, +y).c.breed;
    rows.push({ base: b, army, role, n: u.n, years: u.years, act: 'swap', target: per, skin: base.skin, weapons: base.weapons.slice(0, 3) });
  } else {
    const y = +Object.entries(u.years).sort((a, b) => b[1] - a[1])[0][0];
    const pick = best(s2.length ? s2 : s3.length ? s3 : all, base, y);
    const name = 'mp/' + army + '/single_only/' + b.split('/').pop();
    rows.push({ base: b, army, role, n: u.n, years: u.years, act: 'single', target: name, clone: pick.c.breed,
      step: s2.length ? 2 : 3, icon: base.icon, weapons: base.weapons.slice(0, 3), cloneWeapons: pick.c.weapons.slice(0, 3) });
  }
}

// ---- 5. output ---------------------------------------------------------------------------------------------
const pad = (s, n) => String(s).padEnd(n);
const md = ['# single-only role / swap table (roles.js, generated ' + new Date().toISOString().slice(0, 10) + ')', '',
  '| base breed               | n    | role                               | action  | target (year: breed) or single-only (clone source) |',
  '|--------------------------|------|------------------------------------|---------|----------------------------------------------------|'];
for (const r of rows) {
  let t = r.act === 'swap' ? Object.entries(r.target).map(([y, x]) => y + ': ' + x.replace(/^mp\/[^/]+\//, '')).join(', ')
    : r.act === 'single' ? 'single_only (clone ' + r.clone.replace(/^mp\/[^/]+\//, '') + ', step ' + r.step + ')' : r.note;
  md.push('| ' + pad(r.base, 24) + ' | ' + pad(r.n, 4) + ' | ' + pad(r.role.slice(0, 34), 34) + ' | ' + pad(r.act, 7) + ' | ' + t + ' |');
}
const sum = { breeds: rows.length, swap: rows.filter(r => r.act === 'swap').length, single: rows.filter(r => r.act === 'single').length,
  keep: rows.filter(r => r.act === 'keep').length, soldiers: rows.reduce((a, r) => a + r.n, 0),
  soldiersMoved: rows.filter(r => r.act !== 'keep').reduce((a, r) => a + r.n, 0) };
md.push('', 'Totals: ' + JSON.stringify(sum));
if (!L.CHECK && rows.length) {          // an empty run (all applied) keeps the last table
  fs.writeFileSync(L.HERE + '/roles.json', JSON.stringify({ sum, rows }, null, 1));
  fs.writeFileSync(L.HERE + '/roles.md', md.join('\n') + '\n');
}
console.log(md.join('\n'));

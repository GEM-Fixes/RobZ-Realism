// ammofit.js - which ammunition items a unit's guns take (RobZ Realism, 2026-12-05, job spvehicles)
//
// Rule (from the spmissions job wrongkind.js): an item fits a gun when the item's tags hold every tag of one of the
// gun's {filling} tag sets. Gun = {weapon "x"} of the def (and its includes, as the entity index reads them), its
// filling from the weapon stuff file, following {from}; a def-level 'filling "..."' counts too.
// Use: const AF = require('./ammofit').make(idx)  ->  AF.weapons(rec), AF.fills(rec), AF.fits(tags, fills), AF.key(tags)
'use strict';
const L = require('./lib');

function make(idx) {
  const sf = new Map();
  const key = tags => { const t = String(tags).toLowerCase(); if (!sf.has(t)) sf.set(t, idx.stuffFind(t)[0] || null); return sf.get(t); };
  const fc = new Map();
  function fillingOf(k, depth = 0) {
    if (fc.has(k)) return fc.get(k);
    fc.set(k, []);
    let out = [];
    const t = L.read(k).replace(/;.*$/gm, '');
    for (const m of t.matchAll(/\{filling\s+"([^"]*)"/g)) out.push(m[1].toLowerCase().split(/\s+/).filter(Boolean));
    const rec = idx.stuff[k];
    if (!out.length && rec && rec.from && depth < 8) { const f = idx.stuffFind(rec.from, true)[0]; if (f) out = fillingOf(f, depth + 1); }
    fc.set(k, out); return out;
  }
  // weapons of an entity record: [{ name, key, fills }]
  function weapons(rec) {
    const out = [];
    for (const r of rec.refs) {
      if (r[0] === 'weapon') { const k = key(r[1]); out.push({ name: r[1], key: k, fills: k ? fillingOf(k) : [] }); }
      if (r[0] === 'ammo') out.push({ name: 'filling', key: null, fills: [r[1].toLowerCase().split(/\s+/).filter(Boolean)] });
    }
    return out;
  }
  const fills = rec => weapons(rec).flatMap(w => w.fills);
  function fits(tags, fl) {
    const k = key(tags); if (!k) return false;
    const tg = idx.tagsOf(k);
    for (const w of String(tags).toLowerCase().split(/\s+/)) tg.add(w);
    return fl.some(f => f.length && f.every(w => tg.has(w)));
  }
  // an item is a gun load (shell, belt, magazine) and not supply or a tool
  const isAmmo = tags => { const k = key(tags); return !!k && /\/(shell|ammo|reactive)\//.test(k) && !/\.weapon$/.test(k) && !/\/(rifle|pistol|smg)/.test(k); };
  return { key, fillingOf, weapons, fills, fits, isAmmo };
}
module.exports = { make };

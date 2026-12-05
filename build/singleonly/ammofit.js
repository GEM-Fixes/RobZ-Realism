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
  // 2026-12-05 (job spremain, owner: "Fix the remaining mission issues"): fills + the guns the unit carries as
  // inventory items (the .50 browning on US tank roofs, mg42 / mg34 of hetzer and stuh42, type99_mg of the Japanese
  // tanks, crew rifles and smgs): the def {Weaponry} alone missed them, so 180 mission lines read as wrong kind.
  const isGun = k => !!k && /\/stuff\/(mgun|gun|rifle|smg|pistol|reactive|grenade|special)\//.test(k) && !/\.(ammo|weapon)$/.test(k);
  const fillsAll = rec => fills(rec).concat(rec.refs.filter(r => r[0] === 'item').flatMap(r => {
    const k = key(String(r[1]).split(/\s+/)[0]); return isGun(k) ? fillingOf(k) : []; }));
  function fits(tags, fl) {
    const k = key(tags); if (!k) return false;
    const tg = idx.tagsOf(k);
    for (const w of String(tags).toLowerCase().split(/\s+/)) tg.add(w);
    return fl.some(f => f.length && f.every(w => tg.has(w)));
  }
  // an item is a gun load (shell, belt, magazine) and not supply or a tool
  const isAmmo = tags => { const k = key(tags); return !!k && /\/(shell|ammo|reactive)\//.test(k) && !/\.weapon$/.test(k) && !/\/(rifle|pistol|smg)/.test(k); };
  // every ammunition item of a placed unit in a mission text: [{ i (0-based line), unit, tags, ok, supply }]. The guns of
  // the unit = fillsAll + guns placed into its inventory as entity ids ({item 0x.. {user "mgun"}}: the {Item "x"} of
  // that entity's stuff extender, e.g. browningm2 -> browning). supply = a rifle clip carried for passengers / crew.
  function mission(text, recOf) {
    const ent = {}, gunOf = {}, out = [], ls = text.split('\n');
    let cur = null;
    for (const s of ls) {
      const m = /^\t\{Entity\s+"([^"]*)"\s+(0x[0-9a-f]+)/.exec(s);
      if (m) { ent[m[2]] = m[1].toLowerCase(); cur = m[2]; continue; }
      if (/^\t\S/.test(s)) cur = null;
      const it = cur && /^\t\t\t\{Item\s+"([^"]+)"/i.exec(s); if (it && !gunOf[cur]) gunOf[cur] = it[1];
    }
    let inv = null, extra = [];
    ls.forEach((line, i) => {
      const code = line.replace(/\r$/, '').replace(/;.*$/, ''); let x;   // \r first: CRLF comments (job spremain)
      if ((x = /^\t\{Inventory\s+(0x[0-9a-f]+)/.exec(code))) {
        inv = ent[x[1]] || null; extra = [];
        // ids carried by this inventory (found ahead, up to the block end)
        for (let j = i + 1; j < ls.length && !/^\t\}/.test(ls[j]); j++) {
          const y = /\{item\s+(0x[0-9a-f]+)/.exec(ls[j].replace(/\r$/, '').replace(/;.*$/, '')); const g = y && gunOf[y[1]] && key(gunOf[y[1]]);
          if (g && isGun(g)) extra.push(...fillingOf(g));
        }
        return;
      }
      if (/^\t\S/.test(code)) inv = null;
      if (!inv || !(x = /\{item\s+((?:"[^"]*"\s*)+)/.exec(code))) return;
      const tags = [...x[1].matchAll(/"([^"]*)"/g)].map(y => y[1]).join(' '), r = recOf(inv);
      if (!r || !isAmmo(tags)) return;
      const fl = fillsAll(r).concat(extra); if (!fl.length) return;
      const ok = fits(tags, fl);
      out.push({ i, unit: inv, tags, ok, supply: !ok && /_clip/.test(key(tags) || '') });
    });
    return out;
  }
  return { key, fillingOf, weapons, fills, fillsAll, fits, isAmmo, mission };
}
module.exports = { make };

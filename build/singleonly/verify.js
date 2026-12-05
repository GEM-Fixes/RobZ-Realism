// verify.js - checks the single-player missions and the single-only units (RobZ Realism, 2026-12-05)
//
//   1. every {Human} breed, {Entity} name and inventory {item} tag set in the mod missions resolves (mod over base)
//   2. braces: every mission file ends at depth 0 and never goes below 0
//   3. single-only files: braces, absolute includes exist, the skin has a model def, icon set
//   4. isolation: no "single_only" in multiplayer sets, bot files or buy cards
//   5. TexMod fit: lines that fit / do not fit, those on base-game breeds; more than TEX_MAX not fitting = failure
//   6. vehicles (vehicles.js, job spvehicles 2026-12-05): single-only vehicle defs (braces, absolute paths that
//      exist); crew links to a swapped or single-only unit name a place of its def; every ammunition item in the
//      inventory of such a unit fits one of its guns
// Run: node verify.js            writes nothing; exit 1 when 1-6 find a problem. --json prints the numbers only.
'use strict';
const TEX_MAX = 141;                                  // TexMod lines that did not fit before job spvehicles
const L = require('./lib');
const TF = require('./texfit');
const ix = require(L.TOOLS + 'entityindex/index');

(async () => {
  const v = L.view(), F = v.files;
  const { idx } = await ix.buildAsync({ gameDir: L.GAME, modDirs: [L.MOD], exe: 'as64', cache: 'E:/arsenal-tmp/singleonly-eidx.json' });
  const res = { missions: 0, refs: 0, unresolved: 0, braceBad: 0, singleFiles: 0, singleBad: 0, isolationHits: 0 };
  const bad = [];
  const sf = new Map(); const stuff = t => { if (!sf.has(t)) sf.set(t, idx.stuffFind(t).length > 0); return sf.get(t); };

  // ---- 1 + 2: missions ----------------------------------------------------------------------------------------
  for (const m of L.missions()) {
    res.missions++;
    const t = L.readL1(m.file);
    for (const x of t.matchAll(/^\s*\{(Human|Entity)\s+"([^"]*)"/gm)) {
      res.refs++;
      const ok = x[1] === 'Human' ? F.has('resource/set/breed/' + x[2].toLowerCase() + '.set') : idx.byName(x[2]).length > 0;
      if (!ok) { res.unresolved++; bad.push(m.name + ': ' + x[1] + ' ' + x[2]); }
    }
    for (const line of t.split('\n')) {
      const code = line.replace(/;.*$/, '');
      for (const x of code.matchAll(/\{item\s+((?:"[^"]*"\s*)+)/g)) {
        const tags = [...x[1].matchAll(/"([^"]*)"/g)].map(y => y[1]).join(' ');
        res.refs++; if (!stuff(tags)) { res.unresolved++; bad.push(m.name + ': item ' + tags); }
      }
    }
    const b = L.braces(t);
    if (b.end !== 0 || b.min < 0) { res.braceBad++; bad.push(m.name + ': braces end ' + b.end + ' min ' + b.min); }
  }

  // ---- 3: single-only breeds ----------------------------------------------------------------------------------
  const tf = TF.run();
  for (const [k] of F) {
    if (!/^resource\/set\/breed\/mp\/[^/]+\/single_only\/.*\.(set|inc)$/.test(k)) continue;
    res.singleFiles++;
    const t = L.read(k), b = L.braces(t);
    const why = [];
    if (b.end !== 0 || b.min < 0) why.push('braces');
    for (const x of t.matchAll(/\(include\s+"\/([^"]+)"/g)) if (!F.has('resource/' + x[1].toLowerCase())) why.push('include ' + x[1]);
    if (k.endsWith('.set')) {
      const i = L.breedInfo(k.slice(19, -4));
      if (!i.icon) why.push('no icon');
      if (!i.skin || !tf.look(i.skin)) why.push('skin ' + i.skin);
    }
    if (why.length) { res.singleBad++; bad.push(k + ': ' + why.join(', ')); }
  }

  // ---- 4: isolation -------------------------------------------------------------------------------------------
  for (const [k, r] of F) {
    if (!r.layer.includes('robz')) continue;
    if (!/^resource\/(set\/multiplayer\/|script\/|set\/interface|interface\/)|bot[^/]*\.(lua|set|data)$/.test(k)) continue;
    if (/\.(dds|tga|png|wav|ogg|mdl|ply|anm)$/.test(k)) continue;
    if (L.read(k).includes('single_only')) { res.isolationHits++; bad.push('isolation: ' + k); }
  }

  // ---- 5: TexMod fit ------------------------------------------------------------------------------------------
  const tex = { lines: tf.rows.length, ok: 0, bad: 0, humanBad: 0, baseBreedBad: 0 };
  for (const r of tf.rows) {
    if (r.st === 'OK' || r.st === 'UNIT_UNRESOLVED') { if (r.st === 'OK') tex.ok++; continue; }
    tex.bad++;
    if (r.kind === 'Human') { tex.humanBad++; const k = 'resource/set/breed/' + r.name + '.set'; if (F.has(k) && !L.isMod(k)) tex.baseBreedBad++; }
  }
  res.texmod = tex;
  if (tex.bad > TEX_MAX) bad.push('TexMod lines that do not fit: ' + tex.bad + ', more than the ' + TEX_MAX + ' of 2026-12-05');

  // ---- 6: vehicles of vehicles.js (job spvehicles): defs, crew links, inventory shells ---------------------------
  const fs = require('fs'), AF = require('./ammofit').make(idx), P = require('./places');
  const vt = fs.existsSync(L.HERE + '/vehicles.json') ? JSON.parse(fs.readFileSync(L.HERE + '/vehicles.json', 'utf8')) : { rows: [] };
  const units = new Set(vt.rows.filter(r => r.cls === 'b' || r.cls === 'c').map(r => r.to.toLowerCase()));
  res.vehDefs = 0; res.vehBad = 0; res.links = 0; res.linkBad = 0; res.shells = 0; res.shellBad = 0;
  for (const [k] of F) {
    if (!/^resource\/entity\/-vehicle\/single_only\/.*\.def$/.test(k)) continue;
    res.vehDefs++;
    const t = L.read(k), b = L.braces(t), why = [];
    if (b.end !== 0 || b.min < 0) why.push('braces');
    for (const x of t.replace(/;.*$/gm, '').matchAll(/(?:\(\s*include|\{\s*extension)\s+"([^"]+)"/gi)) {
      if (x[1][0] !== '/') why.push('relative path ' + x[1]); else if (!F.has('resource' + x[1].toLowerCase())) why.push('missing ' + x[1]);
    }
    if (why.length) { res.vehBad++; bad.push(k + ': ' + why.join(', ')); }
  }
  const pc = new Map(), fc = new Map();
  const rec = n => idx.byName(n).find(r => /robz/.test(r.layer)) || idx.byName(n)[0];
  const placesOf = n => { if (!pc.has(n)) { const r = rec(n); pc.set(n, r ? new Set(P.places(r.key) || []) : null); } return pc.get(n); };
  const fillsOf = n => { if (!fc.has(n)) { const r = rec(n); fc.set(n, r ? AF.fills(r) : []); } return fc.get(n); };
  for (const m of L.missions()) {
    const t = L.readL1(m.file), ent = {};
    for (const x of t.matchAll(/^\t\{Entity\s+"([^"]*)"\s+(0x[0-9a-f]+)/gm)) ent[x[2]] = x[1].toLowerCase();
    let inv = null;
    t.split('\n').forEach((line, i) => {
      const code = line.replace(/;.*$/, ''); let x;
      for (const y of code.matchAll(/\{Link\s+0x[0-9a-f]+\s+\{(0x[0-9a-f]+)\s+"([^"]*)"\}\}/g)) {
        if (!units.has(ent[y[1]])) continue;
        res.links++; const pl = placesOf(ent[y[1]]);
        if (!pl || !pl.has(y[2].toLowerCase())) { res.linkBad++; bad.push(m.name + ':' + (i + 1) + ' link to ' + ent[y[1]] + ' place ' + y[2]); }
      }
      if ((x = /^\t\{Inventory\s+(0x[0-9a-f]+)/.exec(code))) { inv = units.has(ent[x[1]]) ? ent[x[1]] : null; return; }
      if (/^\t\S/.test(code)) inv = null;
      if (inv && (x = /\{item\s+((?:"[^"]*"\s*)+)/.exec(code))) {
        const tags = [...x[1].matchAll(/"([^"]*)"/g)].map(y => y[1]).join(' '), fl = fillsOf(inv);
        if (!AF.isAmmo(tags) || !fl.length) return;
        res.shells++; if (!AF.fits(tags, fl)) { res.shellBad++; bad.push(m.name + ':' + (i + 1) + ' ' + inv + ' cannot fire ' + tags); }
      }
    });
  }

  console.log(JSON.stringify(res));
  if (!process.argv.includes('--json')) for (const x of bad.slice(0, 60)) console.log('  ' + x);
  const fail = res.unresolved + res.braceBad + res.singleBad + res.isolationHits + res.vehBad + res.linkBad + res.shellBad
    + (tex.bad > TEX_MAX ? 1 : 0);
  console.log(fail ? 'VERIFY FAILED (' + fail + ')' : 'VERIFY OK');
  process.exit(fail ? 1 : 0);
})().catch(e => { console.error(e); process.exit(2); });

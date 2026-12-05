// verify.js - checks the single-player missions and the single-only units (RobZ Realism, 2026-12-05)
//
//   1. every {Human} breed, {Entity} name and inventory {item} tag set in the mod missions resolves (mod over base)
//   2. braces: every mission file ends at depth 0 and never goes below 0
//   3. single-only files: braces, absolute includes exist, the skin has a model def, icon set
//   4. isolation: no "single_only" in multiplayer sets, bot files or buy cards
//   5. TexMod fit (reported, not a failure): lines that fit / do not fit, those on base-game breeds
// Run: node verify.js            writes nothing; exit 1 when 1-4 find a problem. --json prints the numbers only.
'use strict';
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

  console.log(JSON.stringify(res));
  if (!process.argv.includes('--json')) for (const x of bad.slice(0, 60)) console.log('  ' + x);
  const fail = res.unresolved + res.braceBad + res.singleBad + res.isolationHits;
  console.log(fail ? 'VERIFY FAILED (' + fail + ')' : 'VERIFY OK');
  process.exit(fail ? 1 : 0);
})().catch(e => { console.error(e); process.exit(2); });

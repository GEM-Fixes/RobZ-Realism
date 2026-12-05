// verify.js - checks the single-player missions and the single-only units (RobZ Realism, 2026-12-05)
//
//   1. every {Human} breed, {Entity} name and inventory {item} tag set in the mod missions resolves (mod over base)
//   2. braces: every mission file ends at depth 0 and never goes below 0
//   3. single-only files: braces, absolute includes exist, the skin has a model def, icon set
//   4. isolation: no "single_only" in multiplayer sets, bot files or buy cards
//   5. TexMod fit: lines that fit / do not fit, those on base-game breeds; more than TEX_MAX not fitting = failure
//      (lines on in-place breeds counted apart as inPlaceBad, job spinplace)
//   6. vehicles (vehicles.js, job spvehicles 2026-12-05): single-only vehicle defs (braces, absolute paths that
//      exist); crew links to a swapped or single-only unit name a place of its def; every ammunition item in the
//      inventory of such a unit fits one of its guns; since job spinplace also the in-place units of inplace.json
//   7. in place (inplace.js, job spinplace 2026-12-05): each in-place breed equals its base file token for token
//      outside {inventory}; each in-place unit def: braces, its own ammunition items fit its guns
//   8. integrate.js (job spintegrate 2026-12-05): the 18 breeds of the merged mod, the new weapon / rocket / bomb
//      files, flak41 mass 11200 and robz_gun_g4; missions with the merge marker counted (intMerged)
//   9. remain.js (job spremain 2026-12-05): mission ammunition fits (ammofit.mission), 0 TexMod lines left that the
//      engine clears, remain.js files and line edits (23mm_vya, 3 bombs, il-2, bf109g, tank_unarmed, 2 text keys)
// Run: node verify.js           writes nothing; exit 1 when 1-9 find a problem. --json prints the numbers only.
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
  // job spinplace: lines on the in-place breeds (base skin kept, as in the missions before any swap) are counted
  // apart (inPlaceBad, an owner decision); the TEX_MAX bound holds for the other lines
  const ipSet = new Set((require('fs').existsSync(L.HERE + '/inplace.json') ? require('./inplace.json').breeds : []).map(b => b.base.toLowerCase()));
  const tex = { lines: tf.rows.length, ok: 0, bad: 0, humanBad: 0, baseBreedBad: 0, inPlaceBad: 0 };
  for (const r of tf.rows) {
    if (r.st === 'OK' || r.st === 'UNIT_UNRESOLVED') { if (r.st === 'OK') tex.ok++; continue; }
    tex.bad++;
    if (r.kind === 'Human') { tex.humanBad++; const k = 'resource/set/breed/' + r.name + '.set'; if (F.has(k) && !L.isMod(k)) tex.baseBreedBad++; }
    if (r.kind === 'Human' && ipSet.has(String(r.name).toLowerCase())) tex.inPlaceBad++;
  }
  res.texmod = tex;
  const texOther = tex.bad - tex.inPlaceBad;
  if (texOther > TEX_MAX) bad.push('TexMod lines that do not fit (not on in-place breeds): ' + texOther + ', more than the ' + TEX_MAX + ' of 2026-12-05');

  // ---- 6: vehicles of vehicles.js (job spvehicles): defs, crew links, inventory shells ---------------------------
  const fs = require('fs'), AF = require('./ammofit').make(idx), P = require('./places');
  const vt = fs.existsSync(L.HERE + '/vehicles.json') ? JSON.parse(fs.readFileSync(L.HERE + '/vehicles.json', 'utf8')) : { rows: [] };
  const ip = fs.existsSync(L.HERE + '/inplace.json') ? JSON.parse(fs.readFileSync(L.HERE + '/inplace.json', 'utf8')) : { units: [], breeds: [] };
  // checked units: the in-place units (job spinplace) and the swap / copy names of vehicles.js still in a mission
  const units = new Set([...vt.rows.filter(r => r.cls === 'b' || r.cls === 'c').map(r => r.to.toLowerCase()),
    ...ip.units.map(u => u.name.toLowerCase())]);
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

  // ---- 7: in place (inplace.js, job spinplace): breed token diff, unit defs ----------------------------------------
  // breeds: outside the {inventory} block the tokens of the mod file equal the base file (comments left out);
  // units: braces, and every ammunition item in the def fits one of its guns
  const vfs = L.vfs, bv = vfs.build({ gameDir: L.GAME, modDirs: [], exe: 'as64' });
  const readBase = k => { const r = bv.files.get(k); return r ? vfs.readRec(r).toString('latin1') : ''; };
  const noInv = t => {                                  // text without the {inventory ...} block, by brace depth
    const out = []; let d = -1;
    for (const line of t.replace(/\r/g, '').split('\n')) {
      const code = line.replace(/;.*$/, '');
      if (d < 0 && /^\s*\{inventory\b/i.test(code)) d = 0;
      if (d < 0) { out.push(code); continue; }
      for (const c of code) { if (c === '{') d++; else if (c === '}') d--; }
      if (d <= 0) d = -1;
    }
    return out.join('\n');
  };
  const toks = t => noInv(t).match(/"[^"]*"|[{}()]|[^\s{}()"]+/g) || [];
  res.ipBreeds = 0; res.ipBreedBad = 0; res.ipUnits = 0; res.ipUnitBad = 0;
  for (const b of ip.breeds) {
    res.ipBreeds++;
    const k = 'resource/set/breed/' + b.base.toLowerCase() + '.set', base = readBase(k), mod = L.isMod(k) ? L.read(k) : '';
    if (!base || !mod) { res.ipBreedBad++; bad.push(k + ': ' + (base ? 'no mod file' : 'no base file')); continue; }
    const a = toks(base), z = toks(mod);
    let i = 0; while (i < a.length && a[i] === z[i]) i++;
    if (i < a.length || a.length !== z.length) { res.ipBreedBad++; bad.push(k + ': token ' + i + ' differs outside {inventory}: base ' + a[i] + ', mod ' + z[i]); }
    const bb = L.braces(mod); if (bb.end !== 0 || bb.min < 0) { res.ipBreedBad++; bad.push(k + ': braces'); }
  }
  for (const u of ip.units) {
    res.ipUnits++;
    const t = L.isMod(u.key) ? L.read(u.key) : '', why = [];
    if (!t) why.push('no mod def'); else if (!readBase(u.key)) why.push('no base def at this path');
    const bb = L.braces(t); if (bb.end !== 0 || bb.min < 0) why.push('braces');
    const fl = fillsOf(u.name), baseItems = new Set([...readBase(u.key).replace(/;.*$/gm, '').matchAll(/\{item\s+"([^"]+)"/g)].map(x => x[1]));
    for (const x of t.replace(/;.*$/gm, '').matchAll(/\{item\s+"([^"]+)"/g)) {
      if (!AF.isAmmo(x[1]) || !fl.length) continue;
      res.shells++; if (AF.fits(x[1], fl)) continue;
      // a base line kept as it was (the base game itself carries it, e.g. ammo katusha on bf109g / il-2): listed, no fail
      if (baseItems.has(x[1])) { res.ipBaseMisfit = (res.ipBaseMisfit || 0) + 1; bad.push(u.key + ': base line kept, no gun fires ' + x[1] + ' (base data)'); }
      else why.push('cannot fire ' + x[1]);
    }
    if (why.length) { res.ipUnitBad++; bad.push(u.key + ': ' + why.join(', ')); }
  }

  // ---- 8: integration of the mod Vanilla Skirmish Missions for RobZ (integrate.js, job spintegrate 2026-12-05) -----
  // the 18 breeds it brought exist (braces), the new weapon / ammunition files exist (braces), flak41 weighs 11200 kg
  // and is robz_gun_g4, merged missions carry the marker; every miss is a failure
  res.intMerged = 0; res.intFiles = 0; res.intBad = 0;
  for (const m of L.missions()) if (L.readL1(m.file).includes('Integrate this mod that fixes them" - merged')) res.intMerged++;
  const intFiles = [
    ...['eng/rifle_grenadier', 'ger/grenadier_pzfst', 'ger2/ap_miner', 'ger2/at_miner', 'rus/elite_tankman', 'rus/elite_tankman2',
      'rus_guard/ap_miner', 'rus_guard/at_miner', 'usa/elite_101st_para_grenadier', 'usa/engineer_flamer', 'usa/oficer_armor',
      'usa/radioman_105', 'usa/radioman_155', 'usa/radioman_240', 'usa/rifle_grenadier', 'usa/sturmovik_sniper', 'usa/t', 'usa/t2']
      .map(b => 'resource/set/breed/mp/' + b + '.set'),
    'resource/set/stuff/gun/20mm_mg151', 'resource/set/stuff/reactive/arl_rs82.ammo', 'resource/set/stuff/reactive/arl_hvar.ammo',
    'resource/set/stuff/reactive/arl_il2', 'resource/set/stuff/reactive/arl_mustang', 'resource/set/stuff/bombing/air_bombju87.ammo',
    'resource/set/stuff/bombing/air_bomb_500lb.ammo', 'resource/set/stuff/bombing/air_new_bomb.ammo'];
  for (const k of intFiles) {
    res.intFiles++;
    const t = L.isMod(k) ? L.read(k) : '', bb = L.braces(t);
    if (!t || bb.end !== 0 || bb.min < 0) { res.intBad++; bad.push('integrate: ' + k + (t ? ': braces' : ': missing')); }
  }
  const f41 = L.read('resource/entity/-vehicle/cannon/flak41/flak41.def').replace(/;.*$/gm, '');
  if (!/\{mass 11200\}/.test(f41) || !/robz_gun_g4/.test(f41) || /robz_gun_g3/.test(f41)) { res.intBad++; bad.push('integrate: flak41.def mass 11200 / robz_gun_g4 not set'); }

  // ---- 9: remain.js (job spremain 2026-12-05, owner: "Fix the remaining mission issues") ------------------------------
  // every ammunition item of a placed unit fits its guns (guns carried as items and guns placed by entity id count;
  // rifle clips carried as supply counted apart), no TexMod line left that the engine clears, the remain.js files and
  // line edits in place; every miss is a failure
  res.wkLines = 0; res.wkBad = 0; res.wkSupply = 0; res.remBad = 0;
  const recOf = n => idx.byName(n).find(r => /robz/.test(r.layer)) || idx.byName(n)[0];
  for (const m of L.missions()) for (const r of AF.mission(L.readL1(m.file), recOf)) {
    res.wkLines++; if (r.ok) continue;
    if (r.supply) res.wkSupply++; else { res.wkBad++; bad.push(m.name + ':' + (r.i + 1) + ' ' + r.unit + ' cannot fire ' + r.tags); }
  }
  res.texLeft = tex.bad;
  if (tex.bad) { res.remBad++; bad.push('remain: ' + tex.bad + ' TexMod lines still cleared by the engine (run remain.js)'); }
  const remChecks = [
    ['resource/set/stuff/gun/23mm_vya', /\{from "pattern gun"/],
    ['resource/set/stuff/bombing/air_bombju87.ammo', /remain\.js[\s\S]*\{damage add blastwave/],
    ['resource/set/stuff/bombing/air_bomb_500lb.ammo', /remain\.js[\s\S]*\{damage add blastwave/],
    ['resource/set/stuff/bombing/air_new_bomb.ammo', /remain\.js[\s\S]*\{damage add blastwave/],
    ['resource/entity/-vehicle/airborne/il-2/il-2.def', /^\t\t\t\{weapon "23mm_vya" filled\}/m],
    ['resource/entity/-vehicle/airborne/bf109g/bf109g.def', /^(?![^;\n]*air_bomb_il2)[\s\S]*$/],
    ['resource/properties/tank_unarmed.ext', /^\{props "tank" "turret" "emit_on_sink"\}/m],
    ['localization/mission/single/02_ger-skirmish/05_ger-kharkov.lng', /\{"officer_capture1" "/],
    ['localization/mission/single/02_ger-skirmish/07_ger-crete.lng', /\{"officer_enemy_coastbattery" "/]];
  for (const [k, re] of remChecks) {
    const p = L.MOD + '/' + k, t = fs.existsSync(p) ? L.readL1(p) : '', bb = L.braces(t);
    if (!t || !re.test(t) || (!/\.lng$/.test(k) && (bb.end !== 0 || bb.min < 0))) { res.remBad++; bad.push('remain: ' + k + (t ? ' not as remain.js leaves it' : ' missing')); }
  }
  if (/\bemit_on_sink blast_check\b/.test(L.readL1(L.MOD + '/resource/properties/tank_unarmed.ext').replace(/;.*$/gm, ''))) { res.remBad++; bad.push('remain: tank_unarmed.ext still has emit_on_sink blast_check'); }
  if (/\{item "ammo air_bomb_il2"/.test(L.readL1(L.MOD + '/resource/entity/-vehicle/airborne/bf109g/bf109g.def').replace(/;.*$/gm, ''))) { res.remBad++; bad.push('remain: bf109g.def still carries ammo air_bomb_il2'); }

  console.log(JSON.stringify(res));
  if (!process.argv.includes('--json')) for (const x of bad.slice(0, 60)) console.log('  ' + x);
  const fail = res.unresolved + res.braceBad + res.singleBad + res.isolationHits + res.vehBad + res.linkBad + res.shellBad
    + res.ipBreedBad + res.ipUnitBad + res.intBad + (texOther > TEX_MAX ? 1 : 0) + res.wkBad + res.remBad;
  console.log(fail ? 'VERIFY FAILED (' + fail + ')' : 'VERIFY OK');
  process.exit(fail ? 1 : 0);
})().catch(e => { console.error(e); process.exit(2); });

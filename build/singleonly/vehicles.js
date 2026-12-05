// vehicles.js - mission vehicles, guns, planes, boats: RobZ twin swap or single-only copy (RobZ Realism, 2026-12-05)
//
// Rules: notes/robz-single-only-guidelines.md part 8. Owner 2026-12-05: "For fixing the single player missions I mean
// updating the vehicles to robz standards from what they were if a direct swap was not possible", then "And inventory".
//   1. classify every mission {Entity}: a (mod def wins), b (twin swap), c (single-only copy), n (never touched);
//      a base-only -vehicle/ def the VEH table does not name = FAIL unclassified
//   2. write resource/entity/-vehicle/single_only/<name>_single/ (def + wreck stages _x / _xx) for class c
//   3. missions: entity name, crew links (PLACE map), inventory ammunition, TexMod of the renamed units
// Run: node vehicles.js [--check]    --check writes nothing, exit 1 if work or a problem is left; a second run changes
// nothing. Writes vehicles.json / vehicles.md (table) and vehicles-last.txt (changed files) next to this file.
'use strict';
const fs = require('fs');
const L = require('./lib');
// superseded 2026-12-05 (job spinplace): inplace.js undid these swaps and a rerun would redo them, so this script
// runs only with --legacy (notes/robz-single-only-guidelines.md part 10)
if (!process.argv.includes('--legacy')) {
  console.log('ROBZ-ALERT robz_legacy_script: vehicles.js is superseded by inplace.js; add --legacy to run it anyway');
  process.exit(1);
}
const TF = require('./texfit');
const ix = require(L.TOOLS + 'entityindex/index');

const OWNER = '2026-12-05 owner: "updating the vehicles to robz standards from what they were if a direct swap was not possible"';
const NOTE = '; ' + OWNER + ' - was ';
const SO_DIR = 'resource/entity/-vehicle/single_only/';

// ---- the table ----------------------------------------------------------------------------------------------
// swap: to = RobZ twin, place = crew place map for places the twin lacks
// single: donor = closest RobZ unit (towed guns), weapon = base weapon -> RobZ weapon, items = def/mission item map
//         (null = dropped), load 'donor' = the donor ammunition lines replace the base ones, gun = crash class etc.
// leave: n class, why
const VEH = {
  'k61_fix':        { act: 'swap', to: 'k61', why: '37 mm 61-K AA gun, fixed mount -> RobZ 61-K' },
  'oerlikon_fix':   { act: 'swap', to: 'oerlikon', why: '20 mm Oerlikon, fixed mount -> RobZ Oerlikon' },
  'dshk_stan':      { act: 'swap', to: 'dshk_stank', why: '12.7 mm DShK on a wheeled mount -> RobZ DShK mount' },
  'm5':             { act: 'swap', to: 'np_m5cannon', why: '3 inch M5 AT gun -> RobZ M5' },
  'flak38':         { act: 'swap', to: '2cm_flakvierling38_fix', why: '2 cm Flakvierling 38 (weapon 20mm_flak38_x4) -> RobZ fixed Flakvierling' },
  'flak37':         { act: 'swap', to: 'flak18', why: '8.8 cm Flak 37 (Flak18.mdl) -> RobZ Flak 18/36 on the same model' },
  'k18':            { act: 'swap', to: '17cm_kanone', why: '17 cm Kanone 18 -> RobZ 17 cm K 18', place: { commander1: 'driver1', commander2: 'driver2' } },
  'sgrw42':         { act: 'swap', to: 'sgrw_42', why: '12 cm Granatwerfer 42 -> RobZ sGrW 42' },
  'bm37':           { act: 'swap', to: 'bm_37', why: '82 mm BM-37 -> RobZ BM-37' },
  'm1mortar':       { act: 'swap', to: '81mm_brandt_usa', why: '81 mm M1 (Brandt pattern) -> RobZ 81 mm M1' },
  'ml3':            { act: 'swap', to: 'ml_3_inch_mk_ii', why: 'ML 3 inch mortar -> RobZ ML 3 inch Mk II' },
  'type94':         { act: 'mod', why: 'the mod type94.def wins over the base one [V ENG-04]' },
  'flak41':         { act: 'single', donor: 'flak18', gun: true, load: 'donor', weapon: { '88mm_flak41': '88mm_flak36' },
                      why: '8.8 cm Flak 41: no RobZ Flak 41; donor Flak 18, nearest 88 mm RobZ AA weapon [E]' },
  'mk10':           { act: 'single', donor: 'oerlikon', gun: true, load: 'donor', weapon: { '20mm_mk10': '20mm_oerlikon' },
                      why: '20 mm Oerlikon on the naval Mk 10 mount: RobZ 20mm_oerlikon is the same gun [H]; donor RobZ Oerlikon' },
  '120mm_l50':      { act: 'single', donor: 'bl45', gun: true, load: 'donor', weapon: { '120mm_l50': '114mm_bl45' },
                      why: '120 mm L/50 naval gun (Narvik): no RobZ 120 mm gun; nearest British calibre BL 4.5 inch [E]' },
  'p-51mustang':    { act: 'single', items: { 'bullet20 zenite': 'bullet20 airplane' }, why: 'plane: own MG load fixed (20mm_mg151 takes bullet20 airplane)' },
  'bf109g':         { act: 'single', items: { 'bullet20 zenite': 'bullet20 airplane' }, why: 'plane: own cannon load fixed' },
  'il-2':           { act: 'single', items: { 'bullet20 zenite': 'bullet20 airplane' }, why: 'plane: own cannon load fixed' },
  'a6m_m21_86':     { act: 'single', items: { 'bullet20 zenite': 'ammo dshk_belt', 'ammo ptr': null }, why: 'plane: its gun is the RobZ dshk; load to dshk_belt, ptr out' },
  'ju-52':          { act: 'single', items: { 'ammo mgun': 'ammo mg_mauser belt' }, why: 'plane: two RobZ mg34 take mg_mauser belt' },
  'pg1':            { act: 'single', items: { 'ammo mgun': 'ammo rus_mg_belt' }, why: 'boat: its MG is the RobZ ds, takes rus_mg_belt' },
  'ju-87':          { act: 'leave', why: 'plane: bomb load fits, no RobZ plane class' },
  'a6m_m21_86_xx':  { act: 'leave', why: 'wreck placed as scenery' },
  'hamilcar':       { act: 'leave', why: 'glider, unarmed transport' },
  'lci(l)':         { act: 'leave', why: 'landing ship, unarmed transport' },
  'destroyer_k':    { act: 'leave', why: 'ship prop, no weapon' },
  'adn_destroyer':  { act: 'leave', why: 'ship prop, no weapon' },
  's100_k':         { act: 'leave', why: 'boat prop, no weapon' },
  'ya5_k':          { act: 'leave', why: 'boat prop, no weapon' },
  'armor_barge_cs1':{ act: 'leave', why: 'barge, unarmed transport' },
  'armor_barge_cs2':{ act: 'leave', why: 'barge, unarmed transport' },
  'air-bag':        { act: 'leave', why: 'inflatable boat, unarmed' },
  'steam_locomotive':{ act: 'leave', why: 'train, prop' },
  'tendor':         { act: 'leave', why: 'train, prop' },
  'cistern':        { act: 'leave', why: 'train, prop' },
  'platform':       { act: 'leave', why: 'train, prop' },
  'platform_can':   { act: 'leave', why: 'train, prop' },
  'searchlight2':   { act: 'leave', why: 'searchlight, no gun' },
};
const ROUND = ['apcbc', 'apcr', 'hvap', 'apds', 'aphe', 'heat', 'ap', 'fg', 'he', 'sm', 'wp', 'inc', 'belt', 'drum'];
const roundOf = tags => { const w = tags.toLowerCase().split(/\s+/); return ROUND.find(r => w.includes(r)) || null; };
const quoteTags = s => { const w = s.split(/\s+/).filter(Boolean); const a = w.filter(x => x !== 'ammo'); if (w.includes('ammo')) a.push('ammo'); return a.map(x => '"' + x + '"').join(' '); };
const CRLF = s => s.replace(/\r?\n/g, '\r\n');
const noComment = s => s.replace(/\s*;.*$/, '');

let problems = 0;
const fail = msg => { console.log('FAIL ' + msg); problems++; };
const alert = (name, msg) => { console.log('ROBZ-ALERT robz_' + name + ': ' + msg); problems++; };
const changed = [];
const stats = { a: 0, b: 0, c: 0, n: 0, entities: 0, links: 0, ammo: 0, ammoOut: 0, tex: 0, defs: 0, missionFiles: 0 };

(async () => {
  const { idx } = await ix.buildAsync({ gameDir: L.GAME, modDirs: [L.MOD], exe: 'as64', cache: 'E:/arsenal-tmp/singleonly-eidx.json' });
  const AF = require('./ammofit').make(idx);
  const P = require('./places');
  const baseRec = n => idx.byName(n).find(r => !/robz/.test(r.layer)) || null;
  const modRec = n => idx.byName(n).find(r => /robz/.test(r.layer)) || null;

  // ---- 1. classify ------------------------------------------------------------------------------------------
  const use = {};
  for (const m of L.missions()) {
    const t = L.readL1(m.file);
    for (const x of t.matchAll(/^\t\{Entity\s+"([^"]*)"/gm)) {
      const n = x[1].toLowerCase(); const u = use[n] || (use[n] = { n: 0, ms: new Set() }); u.n++; u.ms.add(m.name);
    }
  }
  const rows = [];
  for (const [n, u] of Object.entries(use).sort()) {
    const v = VEH[n];
    if (/_single(_xx?)?$/.test(n) || Object.values(VEH).some(r => r.to === n)) continue;   // already applied
    const mr = modRec(n), br = baseRec(n);
    let cls;
    if (v && v.act === 'swap') cls = 'b';
    else if (v && v.act === 'single') cls = 'c';
    else if (v && v.act === 'leave') cls = 'n';
    else if (mr) cls = 'a';
    else if (br && /^resource\/entity\/-vehicle\//.test(br.key)) { fail('unclassified base-only unit ' + n + ' (' + br.key + '): add a VEH row'); continue; }
    else cls = 'n';
    if (cls === 'a' && !(mr && /^resource\/entity\/-vehicle\//.test(mr.key))) continue;  // count vehicles only
    if (cls === 'n' && !v) continue;
    stats[cls]++;
    rows.push({ name: n, cls, n: u.n, missions: u.ms.size, def: (mr || br || {}).key || '', to: v && (v.to || (v.act === 'single' ? n + '_single' : '')) || '', why: v ? v.why : 'RobZ unit' });
  }
  // the applied ones still count in the table (read from the last table)
  const TABLE = L.HERE + '/vehicles.json';
  let last = fs.existsSync(TABLE) ? JSON.parse(fs.readFileSync(TABLE, 'utf8')) : { rows: [] };
  for (const r of last.rows) if (!rows.find(x => x.name === r.name) && (VEH[r.name] && VEH[r.name].act !== 'leave' && VEH[r.name].act !== 'mod')) rows.push(r);

  // ---- 2. single-only defs ----------------------------------------------------------------------------------
  const plan = [];                                     // [file, text]
  const absolutize = (text, key) => {
    const dir = '/' + key.replace(/^resource\//, '').replace(/[^/]+$/, '');
    return text.replace(/(\{\s*extension\s+")([^"/$][^"]*)"/gi, (s, a, b) => a + dir + b + '"')
               .replace(/(\(\s*include\s+")([^"/$][^"]*)"/gi, (s, a, b) => a + dir + b + '"');
  };
  const crash = kg => kg < 150 ? 'g0' : kg < 600 ? 'g1' : kg < 2000 ? 'g2' : kg <= 8000 ? 'g3' : 'g4';
  const blockAt = (lines, i) => { const out = []; let d = 0; for (let j = i; j < lines.length; j++) { out.push(lines[j]); for (const c of noComment(lines[j])) { if (c === '{') d++; else if (c === '}') d--; } if (d <= 0) break; } return out; };
  for (const [n, v] of Object.entries(VEH)) {
    if (v.act !== 'single') continue;
    const br = baseRec(n); if (!br) { fail('single ' + n + ': base def not found'); continue; }
    const name = n + '_single', dir = L.MOD + '/' + SO_DIR + name + '/';
    let t = absolutize(L.read(br.key).replace(/^\uFEFF/, ''), br.key);
    const ls = L.splitLines(t).map(l => ({ body: l.body }));
    const was = [];
    // weapons
    for (const l of ls) for (const [o, nw] of Object.entries(v.weapon || {})) {
      const a = '{weapon "' + o + '"';
      if (l.body.includes(a)) { l.body = l.body.replace(a, '{weapon "' + nw + '"') + '\t' + NOTE + o; was.push('weapon ' + o + ' -> ' + nw); }
    }
    // load
    const itemRe = /^(\s*)\{item\s+"([^"]+)"\s+(\d+)\s*\}/;
    if (v.load === 'donor') {
      const dr = modRec(v.donor); if (!dr) { fail('donor missing ' + v.donor); continue; }
      const dl = L.read(dr.key).split(/\r?\n/).map(noComment).filter(s => { const m = itemRe.exec(s); return m && AF.isAmmo(m[2]); });
      let first = -1;                                  // the donor load goes after the last old ammunition line
      for (let i = 0; i < ls.length; i++) { const m = itemRe.exec(noComment(ls[i].body)); if (m && (AF.isAmmo(m[2]) || /^(bullet|ammo)/.test(m[2]))) { first = i; was.push(m[2] + ' ' + m[3]); ls[i].body = m[1] + NOTE + 'item ' + m[2] + ' ' + m[3] + ' (donor ' + v.donor + ' load below)'; } }
      if (first < 0) { fail('single ' + n + ': no ammunition line to replace'); continue; }
      ls.splice(first + 1, 0, ...dl.map(s => ({ body: s })));
    }
    for (const l of ls) {
      const m = itemRe.exec(noComment(l.body)); if (!m || !v.items || !(m[2] in v.items)) continue;
      const to = v.items[m[2]];
      if (to) { l.body = m[1] + '{item "' + to + '" ' + m[3] + '}\t' + NOTE + m[2] + ' ' + m[3]; was.push(m[2] + ' -> ' + to); }
      else { l.body = m[1] + NOTE + 'item ' + m[2] + ' ' + m[3] + ', no gun of ' + n + ' takes it'; was.push(m[2] + ' out'); }
    }
    // RobZ block for towed guns: crash class, donor armour (areas with own-volume 0 left out), donor load tags
    if (v.gun) {
      const dr = modRec(v.donor), dt = L.read(dr.key).split(/\r?\n/);
      const kg = +((/\{mass\s+([\d.]+)/i.exec(t) || [])[1] || 0);
      const add = ['\t; ---- RobZ single-only block (build/singleonly/vehicles.js), values from the donor ' + v.donor + ' [E] ----',
        '\t{props "robz_gun_' + crash(kg) + '"}\t; crash class by the def mass ' + kg + ' kg, rules in robz_crash.inc'];
      const ai = dt.findIndex(s => /^\t\{armor\b/.test(s));
      if (ai >= 0) {
        const blk = blockAt(dt, ai).map(noComment);
        const out = []; for (let i = 0; i < blk.length; i++) {
          if (/^\t\t\{setting\s+"/.test(blk[i])) { const sb = blockAt(blk, i); if (sb.some(s => /\{thickness\s+0\}/.test(s))) { i += sb.length - 1; continue; } }
          out.push(blk[i]);
        }
        add.push('\t; armour areas of ' + v.donor + ' (an area the donor leaves at 0 for its own volumes is left out here)', ...out.filter(s => s.trim()));
      }
      for (const s of dt) if (/^\t\{tag\s+"robz_(he_load|nxt_|nxr_|noexplode)/.test(s)) add.push(noComment(s));
      let end = ls.length - 1; while (end >= 0 && noComment(ls[end].body).trim() !== '}') end--;
      if (end < 0) { fail('single ' + n + ': no closing brace'); continue; }
      ls.splice(end, 0, ...add.map(s => ({ body: s })));
      was.push('robz_gun_' + crash(kg) + ', armour and load tags of ' + v.donor);
    }
    const head = [
      '; ==============================================================================================================',
      '; ' + name + '.def - SINGLE-PLAYER ONLY unit (no buy card, no multiplayer unit set, no bot list)',
      '; ' + OWNER + ', then "And inventory"',
      '; Text of the base game def ' + br.key.replace(/^resource\//, '/') + ' with the RobZ changes marked on each line.',
      '; Model, meshes and textures: the base game files by path (nothing copied). Built by build/singleonly/vehicles.js.',
      '; ' + v.why + (v.donor ? '. Donor: ' + v.donor : '') + '. [T]',
      '; ==============================================================================================================', ''];
    const text = CRLF(head.join('\n') + ls.map(l => l.body).join('\n').replace(/\n*$/, '\n'));
    if (/'/.test(head.join('') + ls.filter(l => l.body.includes(OWNER) || /RobZ single-only|armour areas/.test(l.body)).map(l => l.body).join(''))) alert('so_apostrophe', name + ': apostrophe in a new comment');
    plan.push([dir + name + '.def', text]);
    const row = rows.find(r => r.name === n); if (row) row.changes = was;
    // wreck stages
    for (const sfx of ['_x', '_xx']) {
      const wr = idx.byName(n + sfx)[0]; if (!wr) continue;
      const wt = absolutize(L.read(wr.key).replace(/^\uFEFF/, ''), wr.key);
      plan.push([dir + name + sfx + '.def', CRLF('; ' + name + sfx + '.def - wreck stage of the single-only ' + name + ' (engine looks it up by name: <unit>' + sfx + ')\n' +
        '; ' + OWNER + '; text of ' + wr.key.replace(/^resource\//, '/') + ', paths made absolute. [T]\n' + wt)]);
    }
  }
  const dump = process.argv.indexOf('--dump');       // --dump <dir>: copy of each planned def for review (scratch)
  for (const [f, text] of plan) {
    if (dump > 0) fs.writeFileSync(process.argv[dump + 1] + '/' + f.replace(/.*\//, ''), text, 'latin1');
    const b = L.braces(text); if (b.end !== 0 || b.min < 0) { alert('so_braces', 'braces would not balance in ' + f); continue; }
    const now = fs.existsSync(f) ? L.readL1(f) : null;
    if (now === text) continue;
    changed.push(f.slice(L.MOD.length + 1)); stats.defs++;
    if (L.CHECK) { problems++; continue; }
    L.writeL1(f, text);
  }

  // ---- 3. missions ------------------------------------------------------------------------------------------
  const tf = TF.run();
  const placeCache = new Map();
  const placesOf = n => { if (!placeCache.has(n)) { const r = modRec(n) || baseRec(n); placeCache.set(n, r ? new Set(P.places(r.key) || []) : null); } return placeCache.get(n); };
  // target fills and replacement items per base name
  const tgt = {};
  for (const [n, v] of Object.entries(VEH)) {
    if (v.act === 'swap') { const r = modRec(v.to); if (!r) { fail('twin missing ' + v.to); continue; } tgt[n] = { name: v.to, fills: AF.fills(r), items: r.refs.filter(x => x[0] === 'item' && AF.isAmmo(x[1])).map(x => x[1]) }; }
    if (v.act === 'single') {
      const br = baseRec(n); if (!br) continue;
      const fills = AF.weapons(br).flatMap(w => { const nw = (v.weapon || {})[w.name]; if (!nw) return w.fills; const k = AF.key(nw); return k ? AF.fillingOf(k) : []; });
      const items = v.load === 'donor' ? modRec(v.donor).refs.filter(x => x[0] === 'item' && AF.isAmmo(x[1])).map(x => x[1]) : [];
      tgt[n] = { name: n + '_single', fills, items, map: v.items || {} };
    }
  }
  const texBad = new Set(); for (const r of tf.rows) if (r.kind === 'Entity' && VEH[r.name] && VEH[r.name].act === 'swap') {
    const u = tf.look(VEH[r.name].to); if (r.variant && u && !u.all.has(r.variant.toLowerCase())) texBad.add(r.file + ':' + r.ln);
  }
  for (const m of L.missions()) {
    const t = L.readL1(m.file), ls = L.splitLines(t);
    const ent = {};
    for (const l of ls) { const x = /^\t\{Entity\s+"([^"]*)"\s+(0x[0-9a-f]+)/.exec(l.body); if (x) ent[x[2]] = x[1].toLowerCase(); }
    let cur = null, inv = null, n = 0;
    for (let i = 0; i < ls.length; i++) {
      const l = ls[i]; let x;
      if ((x = /^\t\{Entity\s+"([^"]*)"\s+(0x[0-9a-f]+)/.exec(l.body))) {
        cur = tgt[x[1].toLowerCase()] ? x[1].toLowerCase() : null;
        if (cur) { l.body = l.body.replace('"' + x[1] + '"', '"' + tgt[cur].name + '"') + '\t' + NOTE + x[1]; stats.entities++; n++; }
        continue;
      }
      if (/^\t\S/.test(l.body)) cur = null;
      // TexMod of a renamed twin the twin model lacks
      if (cur && texBad.has(m.key + ':' + (i + 1)) && /^\t\t\{TexMod\s+"[^"]*"\}\s*$/.test(l.body)) {
        l.body = '\t\t' + NOTE + l.body.trim().replace(/[{}]/g, '') + ' (the ' + tgt[cur].name + ' model has no such variant)'; stats.tex++; n++;
      }
      // crew links
      if ((x = /\{Link\s+0x[0-9a-f]+\s+\{(0x[0-9a-f]+)\s+"([^"]*)"\}\}/.exec(l.body)) && ent[x[1]] && VEH[ent[x[1]]] && VEH[ent[x[1]]].act === 'swap') {
        const v = VEH[ent[x[1]]], pl = placesOf(v.to);
        if (pl && !pl.has(x[2].toLowerCase())) {
          const to = (v.place || {})[x[2].toLowerCase()];
          if (!to || !pl.has(to)) { alert('so_place', m.name + ':' + (i + 1) + ' ' + v.to + ' has no place ' + x[2] + ' and no PLACE map'); }
          else { l.body = l.body.replace('{' + x[1] + ' "' + x[2] + '"}', '{' + x[1] + ' "' + to + '"}') + '\t' + NOTE + 'place ' + x[2]; stats.links++; n++; }
        }
      }
      // inventory ammunition
      if ((x = /^\t\{Inventory\s+(0x[0-9a-f]+)/.exec(l.body))) { inv = tgt[ent[x[1]]] ? ent[x[1]] : null; continue; }
      if (/^\t\S/.test(l.body)) inv = null;
      if (inv && (x = /\{item\s+((?:"[^"]*"\s*)+)(\d+)?/.exec(noComment(l.body)))) {
        const tags = [...x[1].matchAll(/"([^"]*)"/g)].map(y => y[1]).join(' ');
        const T = tgt[inv];
        if (!AF.isAmmo(tags) || AF.fits(tags, T.fills)) continue;
        let to;
        const plain = tags.replace(/(^| )ammo( |$)/g, ' ').trim().replace(/\s+/g, ' ');
        // a unit whose gun the index cannot read (pg1: soldier MG on a user mount): only the mapped items change
        if (!T.fills.length && !(plain in (T.map || {}))) continue;
        if (plain in (T.map || {})) to = T.map[plain] === null ? null : T.map[plain];
        else { const r = roundOf(tags); to = r ? (T.items.find(it => roundOf(it) === r) || null) : null; }
        if (to && T.fills.length && !AF.fits(to, T.fills)) { alert('so_ammo', m.name + ':' + (i + 1) + ' replacement ' + to + ' does not fit ' + T.name); continue; }
        if (to) { l.body = l.body.replace(x[1].trim(), quoteTags(/(^| )ammo( |$)/.test(to) ? to : to + ' ammo')) + '\t' + NOTE + tags; stats.ammo++; }
        else { l.body = l.body.replace(/^(\s*)\{item\s+.*$/, (s, ws) => ws + NOTE + tags + ' ' + (x[2] || '') + ', no gun of ' + T.name + ' takes it'); stats.ammoOut++; }
        if (process.argv.includes('-v')) console.log('AMMO ' + m.name + ':' + (i + 1) + ' ' + T.name + ' ' + tags + ' -> ' + (to || 'out'));
        n++;
      }
    }
    if (!n) continue;
    const text = L.joinLines(ls), b0 = L.braces(t), b1 = L.braces(text);
    if (b1.end !== b0.end || b1.min < b0.min) { alert('so_braces', 'braces would change in ' + m.key); continue; }
    if (/'/.test(ls.filter(l => l.body.includes(OWNER)).map(l => l.body.slice(l.body.indexOf(OWNER))).join(''))) { alert('so_apostrophe', m.key); continue; }
    changed.push(m.key); stats.missionFiles++;
    if (L.CHECK) { problems++; continue; }
    L.writeL1(m.file, text);
  }

  // ---- 4. table -----------------------------------------------------------------------------------------------
  rows.sort((a, b) => a.cls < b.cls ? -1 : a.cls > b.cls ? 1 : a.name < b.name ? -1 : 1);
  const pad = (s, k) => String(s).padEnd(k);
  const md = ['# vehicles table (build/singleonly/vehicles.js; classes: notes/robz-single-only-guidelines.md part 8)', '',
    '| class | unit                   | n   | miss | now                       | why                                                      |',
    '|-------|------------------------|-----|------|---------------------------|----------------------------------------------------------|'];
  for (const r of rows) md.push('| ' + pad(r.cls, 5) + ' | ' + pad(r.name, 22) + ' | ' + pad(r.n, 3) + ' | ' + pad(r.missions, 4) + ' | ' + pad(r.to || '-', 25) + ' | ' + r.why + ' |');
  if (!L.CHECK) {
    fs.writeFileSync(TABLE, JSON.stringify({ stats, rows }, null, 1));
    fs.writeFileSync(L.HERE + '/vehicles.md', md.join('\n') + '\n');
    fs.writeFileSync(L.HERE + '/vehicles-last.txt', changed.join('\n') + '\n');
  }
  console.log(JSON.stringify(stats));
  console.log('files ' + (L.CHECK ? 'to change' : 'changed') + ': ' + changed.length);
  process.exit(problems ? 1 : 0);
})().catch(e => { console.log('ROBZ-ALERT robz_so_crash: ' + e.stack); process.exit(2); });

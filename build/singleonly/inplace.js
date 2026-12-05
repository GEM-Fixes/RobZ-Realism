// inplace.js - single-player missions back on the original breeds and units, these updated IN PLACE (RobZ Realism)
//
// Owner 2026-12-05: "Put all the breeds you swapped back in and update told breeds weapons and inventory in place.
// Same with tanks but update their relevant info" ("told" = the old). Rules: notes/robz-single-only-guidelines.md
// part 10 (replaces the swap rule of parts 2, 8 and the single-only breeds of part 3 for the missions).
//   1. missions: every breed line changed by apply.js (comment ' - was <old>') and every entity name and crew link
//      changed by vehicles.js go back to the old text; the ammunition lines of both jobs stay (they fit the in-place
//      units, which carry the same RobZ guns as the twins and single-only copies)
//   2. breeds: a mod file at the base breed path = the base text with only the {inventory} block brought to RobZ
//      standards (weapons as RobZ kit lines, macros written out; grenades, bandages, tools and squad ammunition of
//      the nearest RobZ breed of the same role and army = roles.json target / clone); old lines kept as comments
//   3. units: a mod def at the base def path = the base text with RobZ weapon, load, crash class, armour areas and
//      load tags from the donor (the RobZ twin, or the donor of the single-only copy)
// Run: node inplace.js [--check]   a second run changes nothing; --check writes nothing, exit 1 if work is left.
// Writes inplace.json (units, breeds, counts) and inplace-last.txt (changed files) next to this file.
'use strict';
const fs = require('fs');
const L = require('./lib');
const ix = require(L.TOOLS + 'entityindex/index');

const OWNER = '2026-12-05 owner: "Put all the breeds you swapped back in and update told breeds weapons and inventory in place. Same with tanks but update their relevant info"';
const NOTE = '; ' + OWNER + ' - was ';
const SWAP_NOTE = '\t; 2026-12-05 owner: "If there is a direct swap do it" - was ';
const VEH_NOTE = '\t; 2026-12-05 owner: "updating the vehicles to robz standards from what they were if a direct swap was not possible" - was ';
const CRLF = s => s.replace(/\r?\n/g, '\r\n');
// owner 2026-12-05 "Single only weapon performance you can look up": mission ammunition of a unit whose own gun is now a
// RobZ weapon (weapon.js) -> the rounds that gun takes; unit -> [[old text, new text]] (old kept in the comment)
const WP_NOTE = '; 2026-12-05 owner: "Single only weapon performance you can look up" - was ';
const MISSION_AMMO = {
  'flak41': [['{item "bullet88" "ger" ', '{item "bullet88" "gerl" ']],         // 88mm_flak41 fills bullet88 gerl
  '120mm_l50': [['{item "bullet120" ', '{item "bullet120" "l50" ']],           // 120mm_l50 fills bullet120 l50
};
const noComment = s => s.replace(/\s*;.*$/, '');

// ---- units: base name -> donor (b = RobZ twin; c = donor of the single-only copy, weapon / item maps) -----------
const UNITS = {
  'k61_fix': { donor: 'k61' }, 'oerlikon_fix': { donor: 'oerlikon' }, 'dshk_stan': { donor: 'dshk_stank' },
  'm5': { donor: 'np_m5cannon' }, 'flak38': { donor: '2cm_flakvierling38_fix' }, 'flak37': { donor: 'flak18' },
  'k18': { donor: '17cm_kanone', weapon: { '203mm_gun': '170mm_Kanone_18' } },
  'sgrw42': { donor: 'sgrw_42' }, 'bm37': { donor: 'bm_37' }, 'm1mortar': { donor: '81mm_brandt_usa' },
  'ml3': { donor: 'ml_3_inch_mk_ii' },
  // owner 2026-12-05 "Single only weapon performance you can look up": flak41 and 120mm_l50 keep their own gun, now a
  // RobZ weapon file built from real figures (weapon.js, guidelines part 11); load = own lines, donor = armour, crash, tags
  'flak41': { donor: 'flak18', weapon: {}, load: ['{item "bullet88 gerl apcbc" 50}', '{item "bullet88 gerl fg" 50}'] },
  'mk10': { donor: 'oerlikon', weapon: { '20mm_mk10': '20mm_oerlikon' } },   // base 20mm_mk10 = {from "20mm_oerlikon"}, same gun
  '120mm_l50': { donor: 'bl45', weapon: {}, load: ['{item "bullet120 l50 fg" 16}'] },
  'p-51mustang': { items: { 'bullet20 zenite': 'bullet20 airplane' } }, 'bf109g': { items: { 'bullet20 zenite': 'bullet20 airplane' } },
  'il-2': { items: { 'bullet20 zenite': 'bullet20 airplane' } },
  'a6m_m21_86': { items: { 'bullet20 zenite': 'ammo dshk_belt', 'ammo ptr': null } },
  'ju-52': { items: { 'ammo mgun': 'ammo mg_mauser belt' } }, 'pg1': { items: { 'ammo mgun': 'ammo rus_mg_belt' } },
};
// ---- breed weapons: base item -> RobZ kit line (macro of breed_kit.inc or the most used RobZ line) ------------------
const WMAP = {
  'mauzer': '("rifle_mauzer")', 'mosin': '("rifle_mosin")', 'em3': '("rifle_em3")', 'type99rifle': '("rifle_type99rifle")',
  'type2rifle': '("rifle_type2rifle")', 'g41': '("rifle_g41")', 'svt40': '("rifle_svt40")',
  'g43': '("kit_loaded" gun(g43) ammo(ammo g43_mag) loaded(10) spare(20))',
  'g43_scope': '("kit_loaded" gun(g43_scope) ammo(ammo g43_mag) loaded(10) spare(20))',
  'sks': '("kit_rifle" gun(sks) ammo(sks_clip) rounds(60))', 'johnson': '("kit_rifle" gun(johnson) ammo(springfield_clip) rounds(70))',
  'm1903': '("kit_rifle" gun(m1903) ammo(springfield_clip) rounds(80))', 'em3_mark1': '("kit_rifle" gun(em3_mark1) ammo(british303_clip) rounds(50))',
  'fg42': '("rifle_fg42_rifle")', 'type99rifle_at': '("kit_rifle" gun(type99rifle_at) ammo(rifle_grenade_at) rounds(6))',
  'mp40': '("smg_mp40")', 'sg44': '("smg_sg44")', 'ppsh': '("smg_ppsh")', 'ppsh41': '("smg_ppsh41")', 'pps43': '("smg_pps43")',
  'thompson': '("smg_thompson")', 'm3a': '("smg_m3a")', 'm50reising': '("smg_m50reising")', 'type100smg': '("smg_type100smg")',
  'sten': '("smg_sten_mk2")', 'sten_v_silencer': '("kit_smg" gun(sten_v_silencer) ammo(sten_mag) rounds(128))',
  'mp28': '("kit_smg" gun(mp28) ammo(mp28_mag) rounds(180))', 'mp3008': '("kit_smg" gun(mp3008) ammo(mp40_mag) rounds(192))',
  'owen_gun': '("kit_smg" gun(owen_gun) ammo(owen_mag) rounds(320))', 'nagan_pb': '("pistol_nagan")',
  'bren': '("mgun_bren")', 'mg34': '("mgun_mg34")', 'mg42': '("mgun_mg42_inf")',
  'dp': '("kit_loaded" gun(dp) ammo(ammo dp27_mag) loaded(47) spare(235))', 'dt': '("kit_loaded" gun(dt) ammo(ammo dt29_mag) loaded(60) spare(240))',
  'ptrd': '{item "ptrd" filled}\n{item "ammo ptr" 25}', 'panzerfaust weapon': '{item "panzerfaust weapon" filled}',
  'weapon bazooka': '{item "weapon bazooka" filled}\n{item "ammo bazooka" 7}', 'weapon panzershreck': '("at_panzershreck")',
  'weapon piatrocket': '("kit_at" gun(weapon piatrocket) ammo(piatrocket) rounds(5))', 'weapon weapon type_4at': '("at_type_4at")',
  'weapon m18recoilless': '("kit_at" gun(weapon m18recoilless) ammo(m18recoilless) rounds(8))',
};
// hdm and welrod are RobZ weapons (RobZ file, own magazine), no RobZ breed issues them: kit_pistol, 2 spare magazines [E];
// flaergun = the base strike-call flare (one fixed blast where it lands): the RobZ radioman line calls the RobZ mortar
// strike instead (mortar_flaergun, 5 flares, as the RobZ radiomen) [I] (guidelines part 11)
Object.assign(WMAP, {
  'hdm': '("kit_pistol" gun(hdm) ammo(hdm_mag) rounds(20))', 'welrod': '("kit_pistol" gun(welrod) ammo(welrod_mag) rounds(12))',
  'flaergun': '("kit_pistol" gun(mortar_flaergun) ammo(mortar_flaer) rounds(5))',
});
const KEEP_W = new Set([]);           // a base weapon with no RobZ item: base line and its own ammunition kept (none left)

let problems = 0;
const alert = (name, msg) => { console.log('ROBZ-ALERT robz_' + name + ': ' + msg); problems++; };
const changed = [];
const stats = { humanLines: 0, entityLines: 0, linkLines: 0, missionFiles: 0, breeds: 0, breedFiles: 0, units: 0, unitFiles: 0 };
const vfs = L.vfs; let _b = null;
const readBase = k => { if (!_b) _b = vfs.build({ gameDir: L.GAME, modDirs: [], exe: 'as64' }); const r = _b.files.get(k); return r ? vfs.readRec(r).toString('latin1') : ''; };
function put(f, text) {                                        // f = key under the mod tree
  const p = L.MOD + '/' + f, now = fs.existsSync(p) ? L.readL1(p) : null;
  const dump = process.argv.indexOf('--dump');                 // --dump <dir>: a copy of each planned def / breed
  if (dump > 0 && !/\.mi$/.test(f)) fs.writeFileSync(process.argv[dump + 1] + '/' + f.replace(/^resource\//, '').replace(/\//g, '__'), text, 'latin1');
  if (now === text) return false;
  changed.push(f); if (L.CHECK) { problems++; return true; }
  L.writeL1(p, text); return true;
}

// ---- macro expansion (breed_kit.inc, breed_macros.inc) ----------------------------------------------------------
const MAC = {};
for (const f of ['resource/set/breed/breed_kit.inc', 'resource/set/breed/breed_macros.inc']) {
  const t = L.read(f).replace(/\r/g, '');
  for (const m of t.matchAll(/^\(define "([^"]+)"\n([\s\S]*?)\n\)/gm)) MAC[m[1]] = m[2].split('\n').map(s => s.trim()).filter(s => s && !s.startsWith(';'));
}
function expand(line, depth = 0) {
  const s = noComment(line).trim(), m = /^\("([^"]+)"(.*)\)$/.exec(s);
  if (!m) return [s];
  const body = MAC[m[1]]; if (!body || depth > 5) { alert('ip_macro', 'no macro ' + m[1]); return []; }
  const args = {}; for (const a of m[2].matchAll(/(\w+)\(([^)]*)\)/g)) args[a[1]] = a[2];
  return body.flatMap(b => expand(b.replace(/%(\w+)/g, (x, k) => k in args ? args[k] : x), depth + 1));
}

(async () => {
  const { idx } = await ix.buildAsync({ gameDir: L.GAME, modDirs: [L.MOD], exe: 'as64', cache: 'E:/arsenal-tmp/singleonly-eidx.json' });
  const AF = require('./ammofit').make(idx);
  // base record: a base-layer def, or (on a rerun) the in-place mod def at a path the base game also has
  const baseRec = n => idx.byName(n).find(r => !/robz/.test(r.layer) || readBase(r.key)) || null;
  const modRec = n => idx.byName(n).find(r => /robz/.test(r.layer)) || null;

  // ---- 1. missions ------------------------------------------------------------------------------------------------
  for (const m of L.missions()) {
    const t = L.readL1(m.file), ls = L.splitLines(t); let n = 0, x;
    for (const l of ls) {
      let i = l.body.indexOf(SWAP_NOTE);
      if (i > 0 && (x = /^(\s*\{Human\s+)"([^"]*)"/.exec(l.body))) {
        const old = l.body.slice(i + SWAP_NOTE.length);
        l.body = l.body.slice(0, i).replace(x[0], x[1] + '"' + old + '"'); stats.humanLines++; n++; continue;
      }
      i = l.body.indexOf(VEH_NOTE);
      if (i > 0 && (x = /^(\t\{Entity\s+)"([^"]*)"/.exec(l.body))) {
        const old = l.body.slice(i + VEH_NOTE.length);
        l.body = l.body.slice(0, i).replace(x[0], x[1] + '"' + old + '"'); stats.entityLines++; n++; continue;
      }
      if (i > 0 && (x = /\{Link\s+0x[0-9a-f]+\s+\{0x[0-9a-f]+\s+"([^"]*)"\}\}/.exec(l.body)) && l.body.slice(i + VEH_NOTE.length).startsWith('place ')) {
        const old = l.body.slice(i + VEH_NOTE.length + 6);
        l.body = l.body.slice(0, i).replace('"' + x[1] + '"}}', '"' + old + '"}}'); stats.linkLines++; n++;
      }
    }
    // mission ammunition of units whose own gun is now a RobZ weapon of weapon.js (MISSION_AMMO): tag swap, old kept
    const ent = {}; for (const l of ls) if ((x = /^\t\{Entity\s+"([^"]*)"\s+(0x[0-9a-f]+)/.exec(l.body))) ent[x[2]] = x[1].toLowerCase();
    let inv = null;
    for (const l of ls) {
      const code = noComment(l.body);
      if ((x = /^\t\{Inventory\s+(0x[0-9a-f]+)/.exec(code))) { inv = MISSION_AMMO[ent[x[1]]] || null; continue; }
      if (/^\t\S/.test(code)) inv = null;
      if (!inv || l.body.includes(WP_NOTE)) continue;
      for (const [from, to] of inv) if (code.includes(from)) { l.body = l.body.replace(from, to) + '\t' + WP_NOTE + from.replace(/["{}]/g, '').trim(); stats.ammoLines = (stats.ammoLines || 0) + 1; n++; break; }
    }
    if (!n) continue;
    const text = L.joinLines(ls), b0 = L.braces(t), b1 = L.braces(text);
    if (b1.end !== b0.end || b1.min < b0.min) { alert('ip_braces', 'braces would change in ' + m.key); continue; }
    stats.missionFiles++;
    put(m.key, text);
  }

  // ---- 2. breeds in place -----------------------------------------------------------------------------------------
  const roles = require('./roles.json');
  const breedRows = [];
  for (const r of roles.rows) {
    if (r.act !== 'swap' && r.act !== 'single') continue;
    const key = 'resource/set/breed/' + r.base + '.set';
    if (L.isMod(key) && !L.readL1(L.MOD + '/' + key).includes(OWNER)) { alert('ip_breed_is_robz', key + ' is already a RobZ file: left'); continue; }
    const base = readBase(key); if (!base) { alert('ip_breed_no_base', key); continue; }
    let near = r.clone; if (r.act === 'swap') { const c = {}; for (const v of Object.values(r.target)) c[v] = (c[v] || 0) + 1; near = Object.entries(c).sort((a, b) => b[1] - a[1])[0][0]; }
    const nt = L.read('resource/set/breed/' + near + '.set');
    const ni = /\{inventory\b([\s\S]*?)\n\s*\}/.exec(nt.replace(/\r/g, ''));
    if (!ni) { alert('ip_breed_near', near + ' has no inventory block'); continue; }
    // nearest breed: expanded lines; its weapons and their ammunition are dropped, the rest kept
    const nl = ni[1].split('\n').map(s => s.trim()).filter(s => s && !s.startsWith(';')).flatMap(s => expand(s));
    const isWeap = s => /^\{item\s+"[^"]+"\s+(filled|filling)\b/.test(s);
    const own = new Set(); nl.forEach((s, i) => { if (isWeap(s)) { const a = nl[i + 1] && /^\{item\s+"([^"]+)"/.exec(nl[i + 1]); if (a && /ammo/.test(a[1])) own.add(a[1]); const f = /filling\s+"([^"]+)"/.exec(s); if (f) own.add(f[1]); } });
    const keepNear = nl.filter(s => !isWeap(s) && !(/^\{item\s+"([^"]+)"/.test(s) && own.has(/^\{item\s+"([^"]+)"/.exec(s)[1])) && !/^\{in_hands/.test(s));
    // base inventory block
    const bl = L.splitLines(base); let a = -1, z = -1, d = 0;
    for (let i = 0; i < bl.length; i++) { if (a < 0 && /^\t\{inventory\s*$/.test(bl[i].body)) { a = i; d = 0; } if (a >= 0) { for (const c of noComment(bl[i].body)) { if (c === '{') d++; else if (c === '}') d--; } if (d === 0) { z = i; break; } } }
    if (a < 0 || z < 0) { alert('ip_breed_block', key + ': no {inventory} block'); continue; }
    const old = bl.slice(a + 1, z), eol = bl[a].end || '\r\n';
    const items = old.map(l => noComment(l.body).trim()).filter(Boolean);
    const neu = [], noRobz = [];
    for (const s of items) {
      const m = /^\{item\s+"([^"]+)"\s+(filled|filling)/.exec(s); if (!m) continue;
      if (WMAP[m[1]]) neu.push(...WMAP[m[1]].split('\n').flatMap(q => expand(q)));
      else if (KEEP_W.has(m[1])) { neu.push(s); noRobz.push(m[1]); const wk = AF.key(m[1]), fl = wk ? AF.fillingOf(wk) : []; for (const q of items) { const y = /^\{item\s+"(ammo[^"]*)"/.exec(q); if (y && AF.fits(y[1], fl)) neu.push(q); } }
      else { alert('ip_breed_weapon', key + ': weapon ' + m[1] + ' has no WMAP row'); }
    }
    // an item of the nearest breed that only its dropped weapons fire (e.g. its strike flares) goes too; squad
    // ammunition for weapons nobody in this breed holds (MG drums, AT rounds) stays, as in the RobZ breed
    const fillsOfLines = ls => ls.flatMap(s => { const m = /^\{item\s+"([^"]+)"\s+(filled|filling)/.exec(s); const k = m && AF.key(m[1]); return k ? AF.fillingOf(k) : []; });
    const nearF = fillsOfLines(nl), newF = fillsOfLines(neu);
    const keepNear2 = keepNear.filter(s => { const m = /^\{item\s+"([^"]+)"/.exec(s); return !m || !AF.fits(m[1], nearF) || AF.fits(m[1], newF) && !neu.some(q => q.startsWith('{item "' + m[1] + '"')); });
    neu.push(...keepNear2, ...items.filter(s => /^\{in_hands/.test(s)));
    const ind = '\t\t';
    const block = [{ body: ind + NOTE + 'inventory below (weapons as RobZ kit lines, other items of ' + near + ')', end: eol },
      ...old.filter(l => noComment(l.body).trim()).map(l => ({ body: ind + '; was ' + noComment(l.body).trim(), end: eol })),
      ...neu.map(s => ({ body: ind + s, end: eol }))];
    const out = [...bl.slice(0, a + 1), ...block, ...bl.slice(z)];
    const head = ['; ==============================================================================================================',
      '; ' + r.base + '.set - base game breed updated IN PLACE: a mod file at the base path, read before the pak copy',
      '; ' + OWNER.slice(0, OWNER.lastIndexOf(' ', 104)), ';  ' + OWNER.slice(OWNER.lastIndexOf(' ', 104)),
      '; Base text kept (skin, name, perks, health, armour, veterancy); only the {inventory} block is RobZ: weapons as',
      '; RobZ kit lines (written out), grenades, bandages, tools, squad ammunition of ' + near + ' [I].',
      '; Built by build/singleonly/inplace.js. Not run in the game [T].',
      '; ==============================================================================================================', ''].join('\n');
    const text = CRLF(head) + L.joinLines(out);
    const b = L.braces(text); if (b.end !== 0 || b.min < 0) { alert('ip_braces', key); continue; }
    if (/'/.test(text.split('\n').filter(s => s.includes('2026-12-05') || /; was /.test(s)).join(''))) { alert('ip_apostrophe', key); continue; }
    breedRows.push({ base: r.base, near, weapons: r.weapons, noRobz, items: neu.length });
    stats.breeds++; if (put(key, text)) stats.breedFiles++;
  }

  // ---- 3. units in place ------------------------------------------------------------------------------------------
  const crash = kg => kg < 150 ? 'g0' : kg < 600 ? 'g1' : kg < 2000 ? 'g2' : kg <= 8000 ? 'g3' : 'g4';
  const blockAt = (lines, i) => { const out = []; let d = 0; for (let j = i; j < lines.length; j++) { out.push(lines[j]); for (const c of noComment(lines[j])) { if (c === '{') d++; else if (c === '}') d--; } if (d <= 0) break; } return out; };
  const itemRe = /^(\s*)\{item\s+"([^"]+)"\s+(\d+)\s*\}/;
  const unitRows = [];
  for (const [n, v] of Object.entries(UNITS)) {
    const br = baseRec(n); if (!br) { alert('ip_unit_no_base', n); continue; }
    if (L.isMod(br.key) && !L.readL1(L.MOD + '/' + br.key).includes(OWNER)) { alert('ip_unit_is_robz', br.key); continue; }
    let t = readBase(br.key).replace(/^\uFEFF/, '');
    // a relative include of a .inc in the same folder (the mortars: mortar.inc) is written out, so the gun can change
    t = t.replace(/^(\s*)\(include\s+"([^"/]+\.inc)"\)\s*$/gm, (s, ws, f) => {
      const k = br.key.replace(/[^/]+$/, '') + f.toLowerCase(), it = L.read(k);
      return it ? ws + '; 2026-12-05 inplace.js - was (include "' + f + '"), its text written out here so the gun can change\n' + it.replace(/\r/g, '').split('\n').map(q => q ? ws + q : q).join('\n') : s;
    });
    const ls = t.replace(/\r/g, '').split('\n').map(body => ({ body })), was = [];
    const dr = v.donor ? modRec(v.donor) : null; if (v.donor && !dr) { alert('ip_unit_donor', n + ' donor ' + v.donor); continue; }
    const dt = dr ? L.read(dr.key).split(/\r?\n/) : [];
    // weapons: name map, else the donor weapon lines in order (same count), else alert
    const bw = ls.map((l, i) => /^\s*\{weapon\s+"/.test(noComment(l.body)) ? i : -1).filter(i => i >= 0);
    const dw = dt.filter(s => /^\s*\{weapon\s+"/.test(noComment(s))).map(s => noComment(s).trim());
    if (v.weapon) for (const i of bw) for (const [o, nw] of Object.entries(v.weapon)) {
      if (ls[i].body.includes('"' + o + '"')) { ls[i].body = ls[i].body.replace('"' + o + '"', '"' + nw + '"') + '\t' + NOTE + o; was.push('weapon ' + o + ' -> ' + nw); }
    } else if (dr) {
      if (bw.length !== dw.length) alert('ip_unit_weapons', n + ': ' + bw.length + ' weapons, donor ' + v.donor + ' ' + dw.length);
      else bw.forEach((i, j) => { const o = noComment(ls[i].body).trim(); if (o === dw[j]) return; const ws = /^\s*/.exec(ls[i].body)[0]; ls[i].body = ws + dw[j] + '\t' + NOTE + o.replace(/[{}]/g, ''); was.push(o + ' -> ' + dw[j]); });
    }
    // load: donor ammunition (guns), or the item map (planes, boats)
    if (dr) {
      const dl = v.load ? v.load.map(s => '\t\t\t' + s) : dt.map(noComment).filter(s => { const m = itemRe.exec(s); return m && AF.isAmmo(m[2]); });
      let last = -1;
      for (let i = 0; i < ls.length; i++) { const m = itemRe.exec(noComment(ls[i].body)); if (m && (AF.isAmmo(m[2]) || /^(bullet|ammo)/.test(m[2]))) { last = i; was.push(m[2] + ' ' + m[3]); ls[i].body = m[1] + NOTE + 'item ' + m[2] + ' ' + m[3] + (v.load ? ' (RobZ load of the own gun below)' : ' (donor ' + v.donor + ' load below)'); } }
      if (last < 0) { alert('ip_unit_load', n + ': no ammunition line'); continue; }
      ls.splice(last + 1, 0, ...dl.map(s => ({ body: s })));
    }
    for (const l of ls) {
      const m = itemRe.exec(noComment(l.body)); if (!m || !v.items || !(m[2] in v.items)) continue;
      const to = v.items[m[2]];
      if (to) { l.body = m[1] + '{item "' + to + '" ' + m[3] + '}\t' + NOTE + m[2] + ' ' + m[3]; was.push(m[2] + ' -> ' + to); }
      else { l.body = m[1] + NOTE + 'item ' + m[2] + ' ' + m[3] + ', no gun of ' + n + ' takes it'; was.push(m[2] + ' out'); }
    }
    // towed guns and mortars: crash class, donor armour areas, donor load tags
    if (dr) {
      const kg = +((/\{mass\s+([\d.]+)/i.exec(t) || [])[1] || 0);
      const add = ['\t; ---- RobZ block (build/singleonly/inplace.js), values from the donor ' + v.donor + ' [E] ----',
        '\t{props "robz_gun_' + crash(kg) + '"}\t; crash class by the def mass ' + kg + ' kg, rules in robz_crash.inc'];
      const ai = dt.findIndex(s => /^\t\{armor\b/.test(s));
      if (ai >= 0) {
        const blk = blockAt(dt, ai).map(noComment), out = [];
        for (let i = 0; i < blk.length; i++) { if (/^\t\t\{setting\s+"/.test(blk[i])) { const sb = blockAt(blk, i); if (sb.some(s => /\{thickness\s+0\}/.test(s))) { i += sb.length - 1; continue; } } out.push(blk[i]); }
        add.push('\t; armour areas of ' + v.donor + ' (an area the donor leaves at 0 for its own volumes is left out)', ...out.filter(s => s.trim()));
      }
      for (const s of dt) if (/^\t\{tag\s+"robz_(he_load|nxt_|nxr_|noexplode)/.test(s)) add.push(noComment(s));
      let end = ls.length - 1; while (end >= 0 && noComment(ls[end].body).trim() !== '}') end--;
      if (end < 0) { alert('ip_unit_braces', n + ': no closing brace'); continue; }
      ls.splice(end, 0, ...add.map(s => ({ body: s })));
      was.push('robz_gun_' + crash(kg) + ', armour and load tags of ' + v.donor);
    }
    const head = ['; ==============================================================================================================',
      '; ' + br.key.replace(/.*\//, '') + ' - base game unit updated IN PLACE: a mod def at the base path, read before the pak copy',
      '; ' + OWNER.slice(0, OWNER.lastIndexOf(' ', 104)), ';  ' + OWNER.slice(OWNER.lastIndexOf(' ', 104)),
      '; Base text kept (model, placer, crew, volumes, mass, chassis); RobZ changes marked on each line' + (v.donor ? ', donor ' + v.donor : '') + '.',
      '; Built by build/singleonly/inplace.js. Not run in the game [T].',
      '; ==============================================================================================================', ''].join('\n');
    const text = CRLF(head + ls.map(l => l.body).join('\n').replace(/\n*$/, '\n'));
    const b = L.braces(text); if (b.end !== 0 || b.min < 0) { alert('ip_braces', br.key); continue; }
    if (/'/.test(text.split('\n').filter(s => s.includes('2026-12-05') || /RobZ block|armour areas/.test(s)).join(''))) { alert('ip_apostrophe', br.key); continue; }
    unitRows.push({ name: n, key: br.key, donor: v.donor || '', changes: was });
    stats.units++; if (put(br.key, text)) stats.unitFiles++;
  }

  // ---- 4. records -------------------------------------------------------------------------------------------------
  if (!L.CHECK) {
    fs.writeFileSync(L.HERE + '/inplace.json', JSON.stringify({ stats, units: unitRows, breeds: breedRows }, null, 1));
    fs.writeFileSync(L.HERE + '/inplace-last.txt', changed.join('\n') + '\n');
  }
  console.log(JSON.stringify(stats));
  console.log('files ' + (L.CHECK ? 'to change' : 'changed') + ': ' + changed.length);
  process.exit(problems ? 1 : 0);
})().catch(e => { console.log('ROBZ-ALERT robz_ip_crash: ' + e.stack); process.exit(2); });

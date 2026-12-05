// remain.js - fixes the issues still open in the RobZ single-player missions after integrate.js
// (RobZ Realism, 2026-12-05, job spremain)
//
// Owner 2026-12-05: "Fix the remaining mission issues". Rules: notes/robz-single-only-guidelines.md part 13, results
// notes/robz-singleplayer-missions.md part 16. The flak41 mass and class are not touched here (owner: "ignore the 41
// comment").
// Steps (each rerun safe; --check writes nothing and exits 1 when work is left or a problem is found):
//   1. wrong-kind ammunition: read again with ammofit.mission() (guns carried as items and guns placed into the
//      inventory by entity id count); nothing to change when every line fits or is a rifle clip carried as supply.
//   2. TexMod lines the engine clears (texfit.js): variant on no texture of the unit, entry for a texture the model
//      does not use, entry variant missing -> commented out (the look the engine shows stays the same). A variant
//      under another name on the same skin would be mapped (none found). Worn-equipment entries fit (texfit.js).
//   3. two mission text keys missing in the base game too: English texts [E] in the mission .lng.
//   4. bf109g: the base bomb line with no bomb dropper out.
//   5. bombs from real figures on the RobZ cubic blast rule; Il-2 cannon VYa-23 (new gun file, il-2 def line).
//   6. milint: zone "mission_inf" (defined nowhere) -> "mission_inf_act" where the mission defines that zone.
//   7. properties/tank_unarmed.ext: props "emit_on_sink blast_check" (one string, Unknown props) -> "emit_on_sink".
// Run after integrate.js: node roles.js && node weapon.js && node inplace.js && node integrate.js && node remain.js
//   && node verify.js
'use strict';
const fs = require('fs');
const L = require('./lib');
const ix = require(L.TOOLS + 'entityindex/index');

const O5 = '2026-12-05 owner: "Fix the remaining mission issues"';
const MARKF = 'build/singleonly/remain.js';
const CRLF = s => s.replace(/\r?\n/g, '\r\n');
const noComment = s => s.replace(/\s*;.*$/, '');

let problems = 0; const changed = [];
const alert = (n, m) => { console.log('ROBZ-ALERT robz_' + n + ': ' + m); problems++; };
const stats = { ammoLines: 0, wrongKind: 0, supplyClips: 0, texRows: 0, texMapped: 0, texVariantOut: 0, texEntryOut: 0,
  texBlockOut: 0, texSkipped: 0, texLeft: 0, lngKeys: 0, defLines: 0, files: 0, zoneLines: 0, propsLines: 0 };
const texBy = {};
function put(key, text) {
  const p = L.MOD + '/' + key, now = fs.existsSync(p) ? L.readL1(p) : null;
  if (now === text) return false;
  const b = L.braces(text); if (/\.(mi|def|ext|inc|set|ammo|lng)$|stuff\//.test(key) && (b.end !== 0 || b.min < 0)) { alert('rem_braces', key); return false; }
  changed.push(key); if (!L.CHECK) L.writeL1(p, text); return true;
}

// ---- 5. files: header, real figures -----------------------------------------------------------------------------
const head = (name, what, src) => ['; ==============================================================================================================',
  '; ' + name + ' - ' + what, '; ' + O5 + '.', ...src.map(s => '; ' + s),
  '; Built by build/singleonly/remain.js (job spremain). Not run in the game [T].',
  '; ==============================================================================================================', ''];
// RobZ cubic blast rule (BALANCE.md, owner "adjust to fit cubic then"): from the 28 cm block (50 kg: 40 @3-8, 18 @8-15,
// 1.2 @25-35, 0.1 @40) the two inner energies x f, every radius x f, f = (kg/50)^(1/3); energies 0.1, radii 0.5 m
const r1 = x => +(Math.round(x * 10) / 10).toFixed(1), r5 = x => Math.round(x * 2) / 2;
function bomb(name, kg, mass, src) {
  const f = Math.cbrt(kg / 50);
  return [...head(name + '.ammo', 'stuff item of entity/inventory/-ammo/' + name + ' (the bomb the RobZ entity names)', [...src,
    'RobZ cubic rule (BALANCE.md, from the 28 cm block 50 kg): f = (' + kg + '/50)^(1/3) = ' + f.toFixed(3) + '; filler group shell_maximum.',
    'Was {from "air_bomb"} with the base blast (job spintegrate).']),
  '{from "air_bomb"', '\t{inventory', '\t\t{noView}', '\t}',
  '\t{tag "shell_maximum"}\t; filler group, ' + kg + ' kg', '\t{mass ' + mass + '}',
  '\t{damage blastwave\t; anti-tank', '\t\t{energy ' + r1(40 * f) + '}', '\t\t{area ' + r5(3 * f) + ' ' + r5(8 * f) + '}', '\t}',
  '\t{damage add blastwave\t; anti-building', '\t\t{energy ' + r1(18 * f) + '}', '\t\t{area ' + r5(8 * f) + ' ' + r5(15 * f) + '}', '\t}',
  '\t{damage add blastwave\t; anti-infantry', '\t\t{energy 1.2}', '\t\t{area ' + r5(25 * f) + ' ' + r5(35 * f) + '}', '\t}',
  '\t{damage add blastwave\t; outer ring', '\t\t{energy 0.1}', '\t\t{area ' + r5(40 * f) + ' ' + r5(40 * f) + '}', '\t}',
  '\t{entity "' + name + '"}', '}', ''];
}
const FILES = {
  'resource/set/stuff/bombing/air_bombju87.ammo': bomb('air_bombju87', 130, 250,
    ['Ju 87 centre bomb = SC 250 [H] (Wikipedia "SC 250 bomb"): about 250 kg, filling about 130 kg cast TNT / amatol.']),
  'resource/set/stuff/bombing/air_bomb_500lb.ammo': bomb('air_bomb_500lb', 120, 227,
    ['US 500 lb GP = AN-M64 [K] (recalled service figure, check a manual): 500 lb nominal (227 kg), about 120 kg TNT.']),
  'resource/set/stuff/bombing/air_new_bomb.ammo': bomb('air_new_bomb', 130, 250,
    ['No mission places it; the RobZ entity (model air_bomb.mdl, hit plate) is a generic 250 kg class bomb [E]:',
      'SC 250 figures [H] (Wikipedia "SC 250 bomb"): about 250 kg, filling about 130 kg.']),
  'resource/set/stuff/gun/23mm_vya': [...head('23mm_vya', 'VYa-23 aircraft cannon of the il-2, new mod file', [
    'Real [H] (Wikipedia "Volkov-Yartsev VYa-23"): 600-650 rounds per minute, 905 m/s, BZ AP-I 25 mm RHA at 400 m at',
    '  normal. The Il-2 of the mission years (1943-45) carried two VYa-23. RobZ [E]: 32 mm at 100 m (25 mm at 400 m on',
    '  the 20mm_mg151 / 20mm_flak38 falloff ratios), game 20/100/170/215/250 = real 100/500/1000/1500/2000 m.',
    'Was the MG 151/20 stand-in (job spintegrate).']),
  '{from "pattern gun"\t\t; VYa-23', '\t{filling "bullet20 airplane" 1000}', '\t{fireSound "gun/zenite/20mm"}', '\t{reloadSound "flak38"}',
  '\t{RechargeTime 0.01}', '\t("range_zenite")', '', '\t("speed" s(905))', '\t("caliber_zenite")', '\t("recoveryTime" r(600))',
  '\t{projectileDamage 32}', '\t("damage_100" at20(32) at100(23) at170(16) at215(11) at250(8) max(160))', '',
  '\t{AimingTolerance 40}', '\t{Automatic}', '\t{burst', '\t\t{min 1}', '\t\t{short 2.5 1}', '\t\t{long 7 2}', '\t}',
  '\t{RelaxationTime 0}', '', '\t("accuracy_zenite_medium")', '}', ''],
};
// def / props line edits: [key, anchor (exact code text of one line), new body ('' = comment only), why]
const DEFS = [
  ['resource/entity/-vehicle/airborne/bf109g/bf109g.def', '\t\t\t{item "ammo air_bomb_il2" 2}', '',
    O5 + ' - dropped item ammo air_bomb_il2 2 (base line; bf109g has no bomb dropper and no mission gives it a bomb run)'],
  ['resource/entity/-vehicle/airborne/il-2/il-2.def', '\t\t\t{weapon "20mm_mg151" filled}', '\t\t\t{weapon "23mm_vya" filled}',
    O5 + ' - was 20mm_mg151 (stand-in); the Il-2 of 1943-45 carried two VYa-23 [H]'],
  ['resource/properties/tank_unarmed.ext', '{props "tank" "turret" "emit_on_sink blast_check"}', '{props "tank" "turret" "emit_on_sink"}',
    O5 + ' - was "emit_on_sink blast_check" (one string: log Unknown props, the base sink script emit_on_sink never ran; no script reads blast_check)'],
];
// mission text keys missing in the base game as well (raw key shown): [lng key, anchor key (insert before), key, text]
const LNG = [
  ['localization/mission/single/02_ger-skirmish/05_ger-kharkov.lng', 'officer_capture3', 'officer_capture1',
    'Good work, the first position is ours! The Russians are bringing up reinforcements, dig in and keep pushing!'],
  ['localization/mission/single/02_ger-skirmish/07_ger-crete.lng', 'officer_enemy_cb_killnote', 'officer_enemy_coastbattery',
    'Herr Oberstleutnant, British coastal batteries cover the shore. Destroy them so our fleet can support the landing!'],
];

(async () => {
  const { idx } = await ix.buildAsync({ gameDir: L.GAME, modDirs: [L.MOD], exe: 'as64', cache: 'E:/arsenal-tmp/singleonly-eidx.json' });
  const AF = require('./ammofit').make(idx);
  const rec = n => idx.byName(n).find(r => /robz/.test(r.layer)) || idx.byName(n)[0];

  // ---- 1. wrong-kind ammunition (count only) -----------------------------------------------------------------------
  for (const m of L.missions()) for (const r of AF.mission(L.readL1(m.file), rec)) {
    stats.ammoLines++; if (r.ok) continue;
    if (r.supply) stats.supplyClips++; else { stats.wrongKind++; alert('rem_wrong_kind', m.name + ':' + (r.i + 1) + ' ' + r.unit + ' cannot fire ' + r.tags); }
  }

  // ---- 2. TexMod lines the engine clears -----------------------------------------------------------------------------
  {
    const TF = require('./texfit').run(), byFile = {};
    for (const x of TF.rows) if (x.st !== 'OK' && x.st !== 'UNIT_UNRESOLVED') (byFile[x.file] = byFile[x.file] || []).push(x);
    const entRe = /^\s*\{\s*"[^"]+"\s+"[^"]+"\s*\}\s*$/;
    for (const [k, rows] of Object.entries(byFile)) {
      const ls = L.splitLines(L.readL1(L.MOD + '/' + k));
      const cm = (i, why) => { const b = ls[i].body, ind = b.match(/^\s*/)[0]; ls[i].body = ind + '; ' + b.trim() + (why ? '\t; ' + why : ''); };
      for (const x of rows) {
        stats.texRows++;
        const a = x.ln - 1, z = x.endLn - 1, vBad = /VARIANT_UNDEFINED/.test(x.st);
        const badE = x.entries.filter(e => e.st !== 'OK' && e.st !== 'OK_EQUIP'), goodE = x.entries.length - badE.length;
        const tag = (x.unit || '?') + (x.variant ? ', variant ' + x.variant : '');
        if (a === z) {
          if (!/^\s*\{TexMod\s+"[^"]*"\s*\}\s*$/.test(noComment(ls[a].body)) || x.entries.length) { alert('rem_texmod_shape', k + ':' + x.ln); stats.texSkipped++; continue; }
          cm(a, O5 + ' - TexMod variant ' + x.variant + ' is on no texture of ' + x.unit + ' (the engine shows the default skin)');
          stats.texVariantOut++; texBy['variant not on the skin'] = (texBy['variant not on the skin'] || 0) + 1; continue;
        }
        if (!/^\s*\{TexMod\b/.test(ls[a].body) || !/^\s*\}\s*$/.test(noComment(ls[z].body))) { alert('rem_texmod_shape', k + ':' + x.ln); stats.texSkipped++; continue; }
        const first = noComment(ls[a].body).trim(), firstHasVar = /^\{TexMod\s+"/.test(first);
        if ((!x.variant || vBad) && goodE === 0) {           // nothing in the block applies: the whole block out
          for (let i = a; i <= z; i++) cm(i, i === a ? O5 + ' - TexMod block of ' + tag + ': ' + badE.map(e => e.tex.split('/').pop() + '#' + e.var + ' ' + e.st.toLowerCase()).join(', ') + (vBad ? ', variant not on the skin' : '') : '');
          stats.texBlockOut++; texBy['block: nothing applies'] = (texBy['block: nothing applies'] || 0) + 1; continue;
        }
        if (vBad) { alert('rem_texmod_shape', k + ':' + x.ln + ' variant bad but entries fit (left)'); stats.texSkipped++; continue; }
        for (const e of badE) {                              // only the bad entry lines out
          let hit = -1;
          for (let i = a + (firstHasVar ? 0 : 1); i < z; i++) if (entRe.test(noComment(ls[i].body)) && ls[i].body.includes('"' + e.tex + '"') && ls[i].body.includes('"' + e.var + '"')) { hit = i; break; }
          if (hit < 0) { alert('rem_texmod_shape', k + ':' + x.ln + ' entry ' + e.tex + ' not on a line of its own'); stats.texSkipped++; continue; }
          cm(hit, O5 + ' - TexMod entry of ' + tag + ': ' + e.tex.split('/').pop() + '#' + e.var + ' ' + e.st.toLowerCase());
          stats.texEntryOut++; texBy['entry ' + e.st.toLowerCase()] = (texBy['entry ' + e.st.toLowerCase()] || 0) + 1;
        }
      }
      put(k, L.joinLines(ls));
    }
  }

  // ---- 3. text keys ------------------------------------------------------------------------------------------------
  for (const [k, anchor, key, text] of LNG) {
    const p = L.MOD + '/' + k; if (!fs.existsSync(p)) { alert('rem_no_file', k); continue; }
    const t = L.readL1(p); if (t.includes('{"' + key + '"')) continue;
    if (/'/.test(text)) { alert('rem_apostrophe', k); continue; }
    const ls = L.splitLines(t), i = ls.findIndex(l => l.body.startsWith('\t{"' + anchor + '"'));
    if (i < 0) { alert('rem_lng_anchor', k + ': ' + anchor); continue; }
    const end = ls[i].end;
    ls.splice(i, 0, { body: '\t; ' + O5 + ' - key was missing (raw key shown; the base game lacks it too); text [E]', end }, { body: '\t{"' + key + '" "' + text + '"}', end });
    if (put(k, L.joinLines(ls))) stats.lngKeys++;
  }

  // ---- 4 + 5 + 7. def / props lines and files ----------------------------------------------------------------------
  for (const [k, anchor, body, why] of DEFS) {
    const p = L.MOD + '/' + k; if (!fs.existsSync(p)) { alert('rem_no_file', k); continue; }
    if (/'/.test(why)) { alert('rem_apostrophe', k); continue; }
    const ls = L.splitLines(L.readL1(p));
    if (ls.some(l => l.body.includes(why))) continue;      // done before
    const hits = ls.filter(l => noComment(l.body) === anchor);
    if (hits.length !== 1) { alert('rem_anchor', k + ': ' + anchor.trim() + ' found ' + hits.length + ' times'); continue; }
    const ind = anchor.match(/^\s*/)[0];
    hits[0].body = body ? body + '\t; ' + why : ind + '; ' + why;
    if (put(k, L.joinLines(ls))) stats.defLines++;
  }
  for (const [k, lines] of Object.entries(FILES)) {
    const p = L.MOD + '/' + k, text = CRLF(lines.join('\n'));
    if (/'/.test(text)) { alert('rem_apostrophe', k); continue; }
    if (text.split('\r\n').some(s => /[^\x09\x20-\x7e]/.test(s))) { alert('rem_ascii', k); continue; }
    if (fs.existsSync(p)) { const old = L.readL1(p); if (old === text) continue; if (!old.includes(MARKF) && !old.includes('build/singleonly/integrate.js')) { alert('rem_is_robz', k + ': a RobZ file without the remain.js / integrate.js mark: left'); continue; } }
    if (put(k, text)) stats.files++;
  }

  // ---- 6. milint: zone mission_inf ----------------------------------------------------------------------------------
  for (const m of L.missions()) {
    const t = L.readL1(m.file);
    if (!t.includes('{zone "mission_inf"}') || !t.includes('{Name "mission_inf_act"}') || t.includes('{Name "mission_inf"}')) continue;
    const ls = L.splitLines(t); let n = 0;
    for (const l of ls) if (/^\s*\{zone "mission_inf"\}$/.test(noComment(l.body))) {
      l.body = l.body.replace('{zone "mission_inf"}', '{zone "mission_inf_act"}').replace(/\s*;.*$/, '') + '\t; ' + O5 + ' - was zone mission_inf (defined nowhere; the same trigger selects the pursuers in mission_inf_act) [I]'; n++;
    }
    if (n && put(m.key, L.joinLines(ls))) stats.zoneLines += n;
  }

  // ---- after: what the engine would still clear --------------------------------------------------------------------
  if (!L.CHECK) { L.reset(); const TF = require('./texfit').run(); stats.texLeft = TF.rows.filter(x => x.st !== 'OK' && x.st !== 'UNIT_UNRESOLVED').length; }
  stats.texBy = texBy;
  console.log(JSON.stringify(stats));
  console.log((L.CHECK ? 'files to change: ' : 'files changed: ') + changed.length);
  if (!L.CHECK) {
    fs.writeFileSync(L.HERE + '/remain.json', JSON.stringify({ stats, changed }, null, 1));
    fs.writeFileSync(L.HERE + '/remain-last.txt', new Date().toISOString() + ' ' + JSON.stringify(stats) + '\n' + changed.join('\n') + '\n');
  }
  process.exit(problems || (L.CHECK && changed.length) ? 1 : 0);
})().catch(e => { console.log('ROBZ-ALERT robz_rem_crash: ' + (e && e.stack || e)); process.exit(2); });

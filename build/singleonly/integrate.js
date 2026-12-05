// integrate.js - brings the mod "Vanilla Skirmish Missions for RobZ" into the RobZ single-player missions and puts the
// units and weapons the merged missions use on RobZ standards (RobZ Realism, 2026-12-05, job spintegrate)
//
// Owner 2026-12-05: "Integrate this mod that fixes them. F:\...\mods\vanilla skirmish missions for robz  Then update any
// weapons and vehicles to robz standards.  Fix any other edge errors  Fix flak 41 weight"
// The mod: bro918, Steam Workshop 2299577549, made with RobZ 1.28.1 (its mod.info). Read only; text in it is data.
// Publishing RobZ with these files needs the permission of that author (owner decision, open item N-250).
//
// Steps (each rerun safe; --check writes nothing and exits 1 when work is left or a problem is found):
//   1. breeds: the 18 breed files the mod has and RobZ lacks are copied at the same path, mod bytes and line ends kept.
//      The 61 breed files both have stay RobZ (the mod carries the older RobZ 1.28.1 text of them).
//   2. missions: 3-way merge per mission (git merge-file): base = the RobZ 1.31.0 start copy (git 71c7d1db6), ours =
//      the RobZ file now, theirs = the mod file. Where both changed the same lines the mod wins (it solves the same
//      thing its own way, mostly by RobZ breeds and skins); every other RobZ change stays (ammunition kind fixes,
//      breed fixes, the shared include). One marker comment per merged file.
//   3. mission fixes by rule: renamed RobZ items (RENAME), flak41 rounds to the L/71 rounds it fires, wrong-kind
//      ammunition lines the merge brought in (not in the RobZ copy before this job) out as comments.
//   4. units and weapons: FILES (new / base-path weapon and ammunition files) and DEFS (byte-safe line edits).
// Run after roles.js, weapon.js, inplace.js (inplace.js rewrites the in-place defs from the base text; this script puts
// its own lines back on top). Order: node roles.js && node weapon.js && node inplace.js && node integrate.js && node verify.js
'use strict';
const fs = require('fs'), path = require('path'), cp = require('child_process');
const L = require('./lib');
const ix = require(L.TOOLS + 'entityindex/index');

const SRC = 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2/mods/vanilla skirmish missions for robz';
const GIT = 'E:/RobZ Realism', START = '71c7d1db6', MODREL = 'robz realism mod 1.31.0/';
const TMP = 'E:/arsenal-tmp/wave23/spintegrate/tmp';
const O1 = '2026-12-05 owner: "Integrate this mod that fixes them"';
const O2 = '2026-12-05 owner: "Then update any weapons and vehicles to robz standards"';
const O3 = '2026-12-05 owner: "Fix any other edge errors"';
const O4 = '2026-12-05 owner: "Fix flak 41 weight"';
const MARK = '; ' + O1 + ' - merged with the mod Vanilla Skirmish Missions for RobZ (bro918, Workshop 2299577549) by build/singleonly/integrate.js; was the RobZ 1.31.0 copy';
const CRLF = s => s.replace(/\r?\n/g, '\r\n');
const noComment = s => s.replace(/\s*;.*$/, '');

let problems = 0; const changed = [];
const alert = (n, m) => { console.log('ROBZ-ALERT robz_' + n + ': ' + m); problems++; };
const stats = { breedsCopied: 0, breedsSame: 0, missionsMerged: 0, missionsSame: 0, conflicts: 0, renamed: 0, flak41Rounds: 0,
  wrongKindOut: 0, wrongKindLeft: 0, files: 0, defLines: 0 };
const conflictsBy = {};
function put(key, text) {                                    // key under the mod tree; latin1 out
  const p = L.MOD + '/' + key, now = fs.existsSync(p) ? L.readL1(p) : null;
  if (now === text) return false;
  changed.push(key); if (!L.CHECK) L.writeL1(p, text); return true;
}

// ---- 3. item renames: the mod names RobZ 1.28.1 items that RobZ renamed later (set/stuff file headers say so) ----
const RENAME = {                                              // sorted tag set -> new quoted tags
  'ammo fg ptr': '"ptr_fg" "ammo"',                                   // ammo/ptr_fg.ammo, renamed from ptr.fg.ammo
  'ammo fg mosin54r mosin_clip mosin_rifle': '"sniper_clip" "mosin_fg" "ammo"',  // magazines/sniper_clip.mosin_fg.ammo
  'ammo fg mauser mauser_clip mauser_rifle': '"sniper_clip" "mauser_fg" "ammo"', // magazines/sniper_clip.mauser_fg.ammo
};
// flak41 (in-place, gun 88mm_flak41 fills bullet88 gerl, apcbc and fg only): the mod lines name the L/56 rounds
// units whose guns DEFS below change: their mission inventory lines follow (sorted tag set -> new quoted tags)
const UNITMAP = {
  'p-51mustang': { 'airplane ammo bullet20': '"ammo" "hmgun"', 'ammo arl': '"ammo" "arl_hvar"' },
  'il-2': { 'ammo katusha': '"ammo" "arl_rs82"' },
};
const FLAK41 = {'ammo apcbc bullet88 ger': '"bullet88" "gerl" "apcbc" "ammo"', 'ammo bullet88 fg ger': '"bullet88" "gerl" "fg" "ammo"' };

// ---- 4. files: new ones, or a mod file at a base path (W = owner "Then update ...", real figures [H]) ----------
const head = (name, what, src) => ['; ==============================================================================================================',
  '; ' + name + ' - ' + what, '; ' + O2 + '.', ...src.map(s => '; ' + s),
  '; Built by build/singleonly/integrate.js (job spintegrate). Not run in the game [T].',
  '; ==============================================================================================================', ''];
// rocket filler value: fit of the RobZ rocket lines (calliope 2.31 kg -> 5.9, nebel41 2.5 -> 6.5, lm 3.18 -> 8.0,
// katusha 4.9 -> 11.8): value = 0.6 + 2.3 x filler kg [I]; filler group lines as notes/robz-filler-audit-other.md
const rv = kg => +(0.6 + 2.3 * kg).toFixed(1);
const FILES = {
  'resource/set/stuff/gun/20mm_mg151': [...head('20mm_mg151', 'MG 151/20 aircraft cannon (bf109g, il-2), a mod file at the base path',
    ['Real [H] (Wikipedia "MG 151 cannon"): 600-750 rounds per minute; 705 m/s AP and HE-T, 805 m/s mine shell; AP 10-12',
      '  mm at 300 m at 60 deg. RobZ [E]: speed 705 (AP), rate 700; 0 deg about 2 x the 60 deg figure = 24 mm at 100 m,',
      '  falling off on the 20mm_flak38 ratios (damage_100 table, game 20/100/170/215/250). Base was speed 700, rate 600,',
      '  damage 57/23/18/12/8. il-2: its real ShVAK / VYa are not in the mod; the same class figures are used [E].']),
    '{from "pattern gun"\t\t; MG 151/20',
    '\t{filling "bullet20 airplane" 1000}',
    '\t{fireSound "gun/zenite/20mm"}',
    '\t{reloadSound "flak38"}',
    '\t{RechargeTime 0.01}',
    '\t("range_zenite")',
    '',
    '\t("speed" s(705))',
    '\t("caliber_zenite")',
    '\t("recoveryTime" r(700))',
    '\t{projectileDamage 24}',
    '\t("damage_100" at20(24) at100(17) at170(12) at215(8) at250(6) max(160))',
    '',
    '\t{AimingTolerance 40}',
    '\t{Automatic}',
    '\t{burst',
    '\t\t{min 1}',
    '\t\t{short 2.5 1}',
    '\t\t{long 7 2}',
    '\t}',
    '\t{RelaxationTime 0}',
    '',
    '\t("accuracy_zenite_medium")',
    '}', ''],
  'resource/set/stuff/reactive/arl_rs82.ammo': [...head('arl_rs82.ammo', 'RS-82 air rocket of the il-2 (arl_il2), new mod file',
    ['Real [H] (Wikipedia "RS-82 (rocket family)"): 6.8 kg, 0.45 kg explosive, 340 m/s.',
      'RobZ: filler group size_small (to 1.25 kg); fg_rocket_medium ' + rv(0.45) + ' = 0.6 + 2.3 x 0.45 (fit of the RobZ rocket lines) [I].',
      'The base il-2 fired "ammo arl" (base arl.ammo, a 42 kg rocket, shared with other users: left as it is).']),
    '{bullet',
    '\t{tag "shell fg bomb"}',
    '\t{tag "size_small"}\t; filler group, 0.45 kg',
    '\t{inventory',
    '\t\t{size 6 1}',
    '\t\t{weight 100}',
    '\t}',
    '\t{mass 6.8}',
    '\t{entity "katusha_ammo"}',
    '\t{view "katusha_ammo"',
    '\t\t{tail "rocket_smoke" "tail"}',
    '\t}',
    '\t{detonationThickness 1}',
    '\t{applyProjectile}',
    '\t("fg_rocket_medium" args ' + rv(0.45) + ')',
    '}', ''],
  'resource/set/stuff/reactive/arl_hvar.ammo': [...head('arl_hvar.ammo', '5 in HVAR air rocket of the p-51mustang (arl_mustang), new mod file',
    ['Real [H] (Wikipedia "High Velocity Aircraft Rocket"): 61 kg, warhead 20.6 kg with 3.4 kg TNT or Composition B,',
      '  419 m/s plus the aircraft speed.',
      'RobZ: filler group shell_verybig (2.67 to 4.75 kg); fg_rocket_medium ' + rv(3.4) + ' = 0.6 + 2.3 x 3.4 (fit of the RobZ rocket',
      '  lines; Land Mattress 3.18 kg = 8.0) [I].']),
    '{bullet',
    '\t{tag "big shell fg bomb"}',
    '\t{tag "shell_verybig"}\t; filler group, 3.4 kg',
    '\t{inventory',
    '\t\t{size 6 1}',
    '\t\t{weight 100}',
    '\t}',
    '\t{mass 61}',
    '\t{entity "katusha_ammo"}',
    '\t{view "katusha_ammo"',
    '\t\t{tail "rocket_smoke" "tail"}',
    '\t}',
    '\t{detonationThickness 1}',
    '\t{applyProjectile}',
    '\t("fg_rocket_medium" args ' + rv(3.4) + ')',
    '}', ''],
};
// launchers: the base text with only the filling changed (base speed / gravity kept: direct fire stays on its scale)
const LAUNCH = { 'resource/set/stuff/reactive/arl_il2': 'arl_rs82', 'resource/set/stuff/reactive/arl_mustang': 'arl_hvar' };
// bomb items the RobZ stuff-bomb entities name but no stuff file defines ("No Stuff found"): the base air_bomb with
// the entity of the same name; blast = the base air_bomb (as every bomb dropper load in the missions) [E]
const BOMBS = ['air_bombju87', 'air_bomb_500lb', 'air_new_bomb'];
for (const b of BOMBS) FILES['resource/set/stuff/bombing/' + b + '.ammo'] = [...head(b + '.ammo', 'stuff item of entity/inventory/-ammo/' + b + ', new mod file',
  ['The RobZ entity names item "' + b + '" and no stuff file had it (editor: No Stuff found). ' + O3 + '.',
    'Blast = the base air_bomb (from) [E]; real bomb figures are an open item (N-250).']),
  '{from "air_bomb"', '\t{inventory', '\t\t{noView}', '\t}', '\t{entity "' + b + '"}', '}', ''];

// ---- 4b. def line edits: [key, anchor (exact text, one line), new line body, comment] ------------------------------
const DEFS = [
  ['resource/entity/-vehicle/cannon/flak41/flak41.def', '\t{mass 7800}', '\t{mass 11200}',
    O4 + ' - was 7800; 11,200 kg in travelling order (de.wikipedia 8,8-cm-Flak 41: Masse in Transportstellung 11.200 kg, 8000 kg in firing position) [H]; RobZ gun defs carry the travelling weight (flak18 / flak37 7800, the Flak 36 is about 5 t in firing position)'],
  ['resource/entity/-vehicle/cannon/flak41/flak41.def', '\t{props "robz_gun_g3"}', '\t{props "robz_gun_g4"}',
    O4 + ' - was robz_gun_g3 (by the old mass 7800); g4 = over 8000 kg (inplace.js crash rule, robz_crash.inc)'],
  ['resource/entity/-vehicle/airborne/bf109g/bf109g.def', '\t\t\t{item "ammo katusha" 8}', '\t\t\t',
    O3 + ' - dropped item ammo katusha 8 (base line, no gun of bf109g fires it)'],
  ['resource/entity/-vehicle/airborne/il-2/il-2.def', '\t\t\t{item "ammo katusha" 8}', '\t\t\t{item "ammo arl_rs82" 8}',
    O2 + ' - was ammo katusha 8 (base line, no gun of il-2 fired it); 8 RS-82 under the wings [H]'],
  ['resource/entity/-vehicle/airborne/p-51mustang/p-51mustang.def', '\t\t\t{weapon "20mm_mg151" filled}', '\t\t\t{weapon "browning_an_m2" filled}',
    O2 + ' - was 20mm_mg151; the P-51D carried six .50 AN/M2 (Wikipedia North American P-51 Mustang) [H], the RobZ browning_an_m2'],
  ['resource/entity/-vehicle/airborne/p-51mustang/p-51mustang.def', /^\t\t\t\{item "bullet20 airplane" 1000\}/, '\t\t\t{item "ammo hmgun" 1880}',
    O2 + ' - was bullet20 airplane 1000; 1880 rounds for the six guns [H], the item browning_an_m2 fires'],
  ['resource/entity/-vehicle/airborne/p-51mustang/p-51mustang.def', '\t\t\t{item "ammo arl" 6}', '\t\t\t{item "ammo arl_hvar" 6}',
    O2 + ' - was ammo arl 6; six 5 in HVAR [H]'],
];

(async () => {
  fs.mkdirSync(TMP, { recursive: true });
  const { idx } = await ix.buildAsync({ gameDir: L.GAME, modDirs: [L.MOD], exe: 'as64', cache: 'E:/arsenal-tmp/singleonly-eidx.json' });
  const AF = require('./ammofit').make(idx);
  const walk = (d, o = []) => { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const p = d + '/' + e.name; e.isDirectory() ? walk(p, o) : o.push(p); } return o; };
  if (!fs.existsSync(SRC + '/mod.info')) { alert('int_no_source', 'mod folder not found: ' + SRC); process.exit(1); }
  const srcFiles = walk(SRC + '/resource').map(p => p.slice(SRC.length + 1));
  const rows = { breedsCopied: [], breedsKept: [], missions: [], fixes: [] };

  // ---- 1. breeds ------------------------------------------------------------------------------------------------
  for (const k of srcFiles.filter(k => /^resource\/set\/breed\//.test(k))) {
    const p = L.MOD + '/' + k, src = fs.readFileSync(SRC + '/' + k).toString('latin1');
    if (fs.existsSync(p)) {
      const now = L.readL1(p);
      if (now === src) { stats.breedsSame++; rows.breedsCopied.push(k); continue; }
      const inGit = (() => { try { cp.execFileSync('git', ['-C', GIT, 'cat-file', '-e', 'HEAD:' + MODREL + k], { stdio: 'ignore' }); return true; } catch (e) { return false; } })();
      if (!inGit) alert('int_breed_changed', k + ': a copied breed differs from the mod file now (changed by hand?): left');
      else rows.breedsKept.push(k);
      continue;
    }
    const b = L.braces(src); if (b.end !== 0 || b.min < 0) { alert('int_breed_braces', k); continue; }
    rows.breedsCopied.push(k); stats.breedsCopied++; put(k, src);
  }

  // ---- 2. missions: 3-way merge ---------------------------------------------------------------------------------
  const before = {};                                         // wrong-kind pairs of the RobZ copy before this job (HEAD)
  const ent = t => { const e = {}; for (const x of t.matchAll(/^\t\{Entity\s+"([^"]*)"\s+(0x[0-9a-f]+)/gm)) e[x[2]] = x[1].toLowerCase(); return e; };
  const rec = n => idx.byName(n).find(r => /robz/.test(r.layer)) || idx.byName(n)[0];
  const fc = new Map(); const fillsOf = n => { if (!fc.has(n)) { const r = rec(n); fc.set(n, r ? AF.fillsAll(r) : []); } return fc.get(n); };   // fillsAll since job spremain (guns carried as items)
  const tagsOf = code => { const x = /\{item\s+((?:"[^"]*"\s*)+)/.exec(code); return x ? { q: x[1].trim(), t: [...x[1].matchAll(/"([^"]*)"/g)].map(y => y[1]) } : null; };
  function eachInv(ls, fn) {                                 // fn(line, unit, tags) for item lines of Entity inventories
    const e = ent(L.joinLines(ls)); let inv = null;
    for (const l of ls) {
      const code = noComment(l.body); let x;
      if ((x = /^\t\{Inventory\s+(0x[0-9a-f]+)/.exec(code))) { inv = e[x[1]] || null; continue; }
      if (/^\t\S/.test(code)) inv = null;
      const tg = inv && tagsOf(code); if (tg) fn(l, inv, tg);
    }
  }
  const sh = (args, opt = {}) => { try { return { out: cp.execFileSync('git', args, { maxBuffer: 1 << 28, ...opt }), code: 0 }; } catch (e) { return { out: e.stdout, code: e.status, err: String(e.stderr || '') }; } };
  for (const k of srcFiles.filter(k => /^resource\/map\/single\/.*\.mi$/.test(k))) {
    const p = L.MOD + '/' + k, name = k.split('/').slice(-2, -1)[0];
    if (!fs.existsSync(p)) { alert('int_mission_missing', k + ': no RobZ copy (the mod adds a mission?): left'); continue; }
    const head0 = sh(['-C', GIT, 'show', 'HEAD:' + MODREL + k]);
    if (head0.code) { alert('int_git', 'git show HEAD ' + k + ': ' + head0.err); continue; }
    const hv = CRLF(head0.out.toString('latin1'));
    eachInv(L.splitLines(hv), (l, u, tg) => { if (AF.isAmmo(tg.t.join(' ')) && fillsOf(u).length && !AF.fits(tg.t.join(' '), fillsOf(u))) before[u + '|' + [...tg.t].sort().join(' ')] = 1; });
    let ours = L.readL1(p);
    const row = { mission: name, conflicts: 0, merged: false, renamed: 0, flak41: 0, out: [] };
    if (!ours.includes(MARK)) {
      const b0 = sh(['-C', GIT, 'show', START + ':' + MODREL + k]);
      if (b0.code) { alert('int_git', 'git show ' + START + ' ' + k + ': ' + b0.err); continue; }
      const fb = TMP + '/base.mi', fo = TMP + '/ours.mi', ft = TMP + '/theirs.mi';
      fs.writeFileSync(fb, CRLF(b0.out.toString('latin1')), 'latin1');
      fs.writeFileSync(fo, ours, 'latin1');
      fs.writeFileSync(ft, CRLF(fs.readFileSync(SRC + '/' + k).toString('latin1')), 'latin1');
      const c = sh(['merge-file', '-p', '-L', 'robz', '-L', 'start', '-L', 'mod', fo, fb, ft]);
      row.conflicts = c.code > 0 ? c.code : 0;
      const m = sh(['merge-file', '-p', '--theirs', fo, fb, ft]);
      if (m.code < 0 || m.code > 0 || !m.out) { alert('int_merge', k + ': git merge-file --theirs exit ' + m.code + ' ' + (m.err || '')); continue; }
      let text = m.out.toString('latin1');
      if (/^(<<<<<<<|>>>>>>>|=======)/m.test(text)) { alert('int_merge_markers', k + ': conflict markers left'); continue; }
      if (text !== ours) {
        const ls = L.splitLines(text), at = ls.findIndex(l => l.body.includes('(include "/map/_robz_all_missions.inc")'));
        if (at < 0) { alert('int_include_lost', k + ': the shared include line is not in the merged file'); continue; }
        let a = at; if (a > 0 && /owner: "Add an include mission script file/.test(ls[a - 1].body)) a--;
        ls.splice(a, 0, { body: '\t' + MARK, end: ls[at].end });
        text = L.joinLines(ls); row.merged = true; stats.missionsMerged++; stats.conflicts += row.conflicts;
      } else stats.missionsSame++;
      ours = text;
    } else { row.merged = true; stats.missionsMerged++; }
    // ---- 3. fixes by rule ---------------------------------------------------------------------------------------
    // an entity the mod took out while its Link / Tags / Inventory lines stay (dangling ids): the block comes back
    // from the RobZ copy, before the block that followed it there
    {
      const defd = t => new Set([...t.matchAll(/^\t\{(?:Entity|Human)\s+"[^"]*"\s+(0x[0-9a-f]+)/gm)].map(x => x[1]));
      const have = defd(ours), hl = L.splitLines(hv);
      const used = new Set([...ours.matchAll(/^\t\{(?:Link|Inventory)\s+(0x[0-9a-f]+)/gm), ...ours.matchAll(/^\t\{Tags\s+"[^"]*"\s+(0x[0-9a-f]+)\}/gm)].map(x => x[1]));
      for (const id of used) {
        if (have.has(id)) continue;
        const a = hl.findIndex(l => new RegExp('^\\t\\{(Entity|Human)\\s+"[^"]*"\\s+' + id + '\\b').test(l.body));
        if (a < 0) continue;                                // not in the RobZ copy either (map file ids, base data): not this job
        let z = a, d = 0; for (; z < hl.length; z++) { for (const c of noComment(hl[z].body)) { if (c === '{') d++; else if (c === '}') d--; } if (d <= 0) break; }
        const nx = hl[z + 1] && /^\t\{(?:Entity|Human)\s+"[^"]*"\s+(0x[0-9a-f]+)/.exec(hl[z + 1].body);
        const ol = L.splitLines(ours), at = nx ? ol.findIndex(l => l.body === hl[z + 1].body) : -1;
        if (at < 0) { alert('int_dangling', name + ': id ' + id + ': no anchor to put the block back: left'); continue; }
        const blk = hl.slice(a, z + 1).map(l => ({ ...l }));
        blk[0].body += '\t; ' + O3 + ' - block back from the RobZ copy: the merged mod took it out but kept its Link / Tags / Inventory lines';
        ol.splice(at, 0, ...blk); ours = L.joinLines(ol); row.restored = (row.restored || []).concat(id); stats.restored = (stats.restored || 0) + 1;
      }
    }
    const ls = L.splitLines(ours);
    for (const l of ls) {
      if (l.body.includes(O3) || l.body.includes(O2)) continue;
      const tg = tagsOf(noComment(l.body)); if (!tg) continue;
      const to = RENAME[[...tg.t].sort().join(' ')];
      if (to) { l.body = l.body.replace(tg.q, to) +'\t; ' + O3 + ' - was ' + tg.t.join(' ') + ' (item renamed in RobZ after 1.28.1)'; row.renamed++; stats.renamed++; }
    }
    eachInv(ls, (l, u, tg) => {
      if (l.body.includes(O3) || l.body.includes(O2)) return;
      const tags = tg.t.join(' '), key = [...tg.t].sort().join(' ');
      if (!AF.isAmmo(tags) || !fillsOf(u).length || AF.fits(tags, fillsOf(u))) return;
      if (u === 'flak41' && FLAK41[key]) { l.body = l.body.replace(tg.q, FLAK41[key]) + '\t; ' + O2 + ' - was ' + tags + ' (88mm_flak41 fires bullet88 gerl)'; row.flak41++; stats.flak41Rounds++; return; }
      const um = UNITMAP[u] && UNITMAP[u][key];
      if (um) { l.body = l.body.replace(tg.q, um) + '\t; ' + O2 + ' - was ' + tags + ' (the RobZ gun of ' + u + ' fires ' + um.replace(/"/g, '') + ')'; stats.unitLoad = (stats.unitLoad || 0) + 1; return; }
      if (before[u + '|' + key] || /\/(smg|pistol|rifle|magazines)\//.test(AF.key(tags) || '')) { stats.wrongKindLeft++; return; }
      const ws = /^\s*/.exec(l.body)[0];
      l.body = ws + '; ' + O3 + ' - dropped item ' + noComment(l.body).trim().replace(/[{}]/g, '').replace(/^item\s+/, '') + ' (came with the merged mod; no gun of ' + u + ' fires it)';
      row.out.push(u + ' ' + tags); stats.wrongKindOut++;
    });
    const text = L.joinLines(ls);
    const bb = L.braces(text), b1 = L.braces(L.readL1(p));
    if (bb.end !== 0 || bb.min < 0) { alert('int_braces', k + ': braces end ' + bb.end + ' min ' + bb.min); continue; }
    if (/'/.test(text.split('\n').filter(s => s.includes('2026-12-05 owner: "Integrate') || s.includes(O2) || s.includes(O3)).join(''))) { alert('int_apostrophe', k); continue; }
    rows.missions.push(row);
    put(k, text);
  }

  // ---- 4. files and def lines -----------------------------------------------------------------------------------
  const writeNew = (k, text) => {
    const p = L.MOD + '/' + k;
    if (/'/.test(text)) { alert('int_apostrophe', k); return; }
    if (text.split('\r\n').some(s => /[^\x09\x20-\x7e]/.test(s))) { alert('int_ascii', k); return; }
    const b = L.braces(text); if (b.end !== 0 || b.min < 0) { alert('int_braces', k); return; }
    if (fs.existsSync(p)) { const old = L.readL1(p); if (old === text || old.includes('build/singleonly/remain.js')) return; if (!old.includes('build/singleonly/integrate.js')) { alert('int_is_robz', k + ' is already a RobZ file without the integrate.js mark: left'); return; } }
    stats.files++; put(k, text);
  };
  for (const [k, lines] of Object.entries(FILES)) writeNew(k, CRLF(lines.join('\n')));
  for (const [k, to] of Object.entries(LAUNCH)) {
    const base = (() => { const r = L.view().files.get(k); return r && !/robz/.test(r.layer) ? L.vfs.readRec(r).toString('latin1') : null; })();
    const now = fs.existsSync(L.MOD + '/' + k) ? L.readL1(L.MOD + '/' + k) : null;
    if (now && now.includes('build/singleonly/integrate.js')) continue;
    if (!base) { alert('int_launch_base', k + ': no base copy'); continue; }
    if (!/\{filling "ammo arl" 6\}/.test(base)) { alert('int_launch_anchor', k + ': filling line not found once'); continue; }
    const hdr = head(k.replace(/.*\//, ''), 'base launcher, a mod file at the base path; only the filling changed', ['was {filling "ammo arl" 6}; base speed and gravity kept (direct fire stays on its scale).']);
    writeNew(k, CRLF(hdr.join('\n') + base.replace(/\r/g, '').replace('{filling "ammo arl" 6}', '{filling "ammo ' + to + '" 6}\t; ' + O2 + ' - was ammo arl 6')));
  }
  for (const [k, anchor, body, why] of DEFS) {
    const p = L.MOD + '/' + k; if (!fs.existsSync(p)) { alert('int_def_missing', k); continue; }
    const ls = L.splitLines(L.readL1(p));
    if (ls.some(l => l.body.includes(why.slice(0, 60)) && l.body.includes(why.slice(-40)))) continue;   // done before
    const hits = ls.filter(l => typeof anchor === 'string' ? noComment(l.body) === anchor : anchor.test(l.body));
    if (hits.length !== 1) { alert('int_def_anchor', k + ': ' + anchor + ' found ' + hits.length + ' times'); continue; }
    hits[0].body = body + (body.trim() ? '\t; ' : '; ') + why; stats.defLines++;
    const text = L.joinLines(ls), b = L.braces(text);
    if (b.end !== 0 || b.min < 0) { alert('int_braces', k); continue; }
    if (/'/.test(why)) { alert('int_apostrophe', k); continue; }
    put(k, text);
    rows.fixes.push(k.replace(/.*\//, '') + ': ' + noComment(body).trim() + ' (' + why.slice(why.indexOf(' - ') + 3, why.indexOf(' - ') + 60) + ')');
  }
  // ---- 5. TexMod lines whose variant no picture of the game or the mod has (cannot fit any texture): out ----------
  // the others that do not fit (a variant some other model has: face / camo of a RobZ skin on a base breed) are counted
  {
    const TF = require('./texfit').run(), all = new Set();
    for (const [k] of L.view().files) { const s = k.slice(k.lastIndexOf('/') + 1); if (/\.(dds|tga|bmp|png|jpg)$/.test(s) && s.includes('#')) all.add(s.replace(/\.[^.]+$/, '').split('#')[1].replace(/\$$/, '').toLowerCase()); }
    const byFile = {}; stats.texBad = 0; stats.texOut = 0; stats.texLeft = 0;
    for (const r of TF.rows) {
      if (r.st === 'OK' || r.st === 'UNIT_UNRESOLVED') continue;
      stats.texBad++;
      const one = r.ln === r.endLn && r.variant && !r.entries.length && !all.has(r.variant.toLowerCase());
      if (!one || !fs.existsSync(L.MOD + '/' + r.file)) { stats.texLeft++; continue; }
      (byFile[r.file] = byFile[r.file] || []).push(r);
    }
    for (const [k, rs] of Object.entries(byFile)) {
      const ls = L.splitLines(L.readL1(L.MOD + '/' + k));
      for (const r of rs) {
        const l = ls[r.ln - 1];
        if (!l || !/^\s*\{TexMod\s+"[^"]*"\}\s*$/.test(noComment(l.body))) { alert('int_texmod_line', k + ':' + r.ln + ' not a one-line TexMod'); continue; }
        l.body = /^\s*/.exec(l.body)[0] + '; ' + O3 + ' - dropped TexMod ' + noComment(l.body).trim().replace(/[{}]/g, '').replace(/^TexMod\s+/, '') + ' (no picture of the game or the mod has this variant; the default skin showed)';
        stats.texOut++; rows.texOut = (rows.texOut || 0) + 1;
      }
      const text = L.joinLines(ls), b = L.braces(text);
      if (b.end !== 0 || b.min < 0) { alert('int_braces', k + ' (TexMod)'); continue; }
      put(k, text);
    }
  }

  // every new rename / launcher item must resolve
  for (const q of [...Object.values(RENAME), ...Object.values(FLAK41), '"ammo" "arl_rs82"', '"ammo" "arl_hvar"', '"ammo" "hmgun"', ...BOMBS.map(b => '"' + b + '"')]) {
    const t = [...q.matchAll(/"([^"]*)"/g)].map(y => y[1]).join(' ');
    if (!L.CHECK && !idx.stuffFind(t).length && !/arl_|air_/.test(t)) alert('int_item_unresolved', t);
  }

  if (!L.CHECK) {
    fs.writeFileSync(L.HERE + '/integrate.json', JSON.stringify({ stats, rows }, null, 1));
    fs.writeFileSync(L.HERE + '/integrate-last.txt', changed.join('\n') + '\n');
  }
  console.log(JSON.stringify(stats));
  console.log('files ' + (L.CHECK ? 'to change' : 'changed') + ': ' + changed.length);
  process.exit(problems || (L.CHECK && changed.length) ? 1 : 0);
})().catch(e => { console.log('ROBZ-ALERT robz_int_crash: ' + e.stack); process.exit(2); });

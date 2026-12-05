// lib.js - shared parts of the single-only scripts (RobZ Realism, 2026-12-05)
//
// Paths, the mission year table, the weapon class / tier rules of notes/robz-single-only-guidelines.md,
// and byte-safe file helpers. Needs the ARSENAL tools repo (vfs layer reader) at TOOLS.
'use strict';
const fs = require('fs'), path = require('path');

// ---- paths -------------------------------------------------------------------------------------------------
const TOOLS = 'C:/dev/as64/src/tools/';
const GAME = 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2';
const MOD = 'E:/RobZ Realism/robz realism mod 1.31.0';
const HERE = __dirname.replace(/\\/g, '/');
const vfs = require(TOOLS + 'lib/vfs');

let _v = null;
function view() { if (!_v) _v = vfs.build({ gameDir: GAME, modDirs: [MOD], exe: 'as64' }); return _v; }
function reset() { _v = null; }
const read = k => { const r = view().files.get(k); return r ? vfs.readRec(r).toString('latin1') : ''; };
const isMod = k => { const r = view().files.get(k); return !!(r && r.layer && r.layer.includes('robz')); };

// ---- mission years (lng "date"; undated ones by history [I]) ------------------------------------------------
const YEAR = {
  '00b_usa-hurtgen': 1944, '01_usa-overlord': 1944, '01b_usa-bocage': 1944, '02_usa-carentan': 1944,
  '02b_usa-bastogne': 1944, '03_usa-ardennes': 1945, '04_usa-philippines': 1945, '05_usa-avalanche': 1943,
  '06_usa-dison': 1944, '07_usa-normandy': 1944, '00b_ger-gazala': 1942, '01_ger-caen': 1944,
  '01b_ger-pomerania': 1945, '02_ger-sthilaire': 1944, '02b_ger-namur': 1945, '03_ger-marketgarden': 1944,
  '04_ger-seelowheights': 1945, '05_ger-kharkov': 1943, '06_ger-battleforcaen': 1944, '07_ger-crete': 1941,
  '00b_eng-falaise': 1944, '01_eng-battleaxe': 1941, '01b_eng-elalamein': 1942, '02_eng-torch': 1942,
  '02b_eng-husky': 1943, '03_eng-arnhem': 1944, '04_eng-tobruk': 1941, '05_eng-scheldt': 1944,
  '06_eng-wadiakarit': 1943, '07_eng-narvik': 1940, '00b_rus-iskra': 1943, '01_rus-smolensk': 1943,
  '01b_rus-leningrad': 1943, '02_rus-koenigsberg': 1945, '02b_rus-sevastopol': 1944, '03_rus-manchuria': 1945,
  '04_rus-kursk': 1943, '05_rus-debrecen': 1944, '06_rus-tarnopol': 1944, '07_rus-balaton': 1945,
  '00b_jap-marianaislands': 1944, '01_jap-khalkhingol': 1945, '01b_jap-burma': 1942, '02_jap-singapore': 1942,
  '02b_jap-guinea': 1942, '03_jap-iwojima': 1945, '04_jap-okinawa': 1945, '05_jap-peleliu': 1944,
  '06_jap-huon': 1943, '07_jap-carolineislands': 1944, '00_tutorial': 1944,
};

// ---- missions ----------------------------------------------------------------------------------------------
// every .mi under the mod's map/single (mod copies only; the tutorial units file once the mod ships it)
function missions() {
  const out = [];
  for (const [k, r] of view().files) {
    if (!/^resource\/map\/single\/.*\.mi$/.test(k) || !r.layer.includes('robz')) continue;
    out.push({ key: k, name: k.split('/').slice(-2, -1)[0], file: MOD + '/' + k });
  }
  return out.sort((a, b) => a.key < b.key ? -1 : 1);
}

// ---- weapon class, AT flag, tier ---------------------------------------------------------------------------
const CLASS = [
  ['flame', /flame/],
  ['sniper', /_scope|_s_vet|m1903a4|sniper|svtscope|em2_vet/],
  ['mg', /mg42|mg34|bren|(^|_)dp($|_)|(^|_)dt($|_)|type99_mg|type96|browning_m19|zb30|zb_vz26|lewis|vickers|breda_30|lsm26/],
  ['assault', /sg44|stg|fg42|mp43|mkb/],
  ['smg', /mp40|mp28|mp3008|mp41|sten|ppsh|pps43|thompson|m3a|type100smg|owen|reising|suomi|orita|mab_38|type2smg/],
  ['semi', /g43|g41|svt|garand|johnson|carbine|sks|avt|bar_rifle/],
  ['bolt', /mauzer|mauser|em3|em2|enfield|mosin|m1903|springfield|type99rifle|type38|type44|type2rifle|mark1|mannlicher|carcano|kar98/],
  ['pistol', /hdm|colt|valter|walther|webley|nagan|nambu|luger|welrod|tt33/],
];
const AT = /piat|panzershreck|bazooka|type_4at|ptrd|ptrs|boyes|pzb|panzerfaust|faustpatrone|_at$|at_rifle|lunge_mine/;
function weaponClass(list) {
  for (const w of list) { if (AT.test(w) && !/rifle_|smg_/.test(w)) continue; for (const [c, re] of CLASS) if (re.test(w)) return c; }
  return 'none';
}
const hasAT = list => list.some(w => AT.test(w) && !/^(rifle|smg)_/.test(w));
function tier(icon) {
  const i = (icon || '').toLowerCase();
  if (/^(squadleader|officer)/.test(i)) return 'leader';
  if (/^(elite|stormtrooper|devil|smgs2)/.test(i)) return 'elite';
  if (/^home_guard/.test(i)) return 'militia';
  if (/^(sniper|scout)/.test(i)) return 'sniper';
  if (/tankman|supporter|pilot/.test(i)) return 'crew';
  if (/^(rifleman|smg|smg3|mg)/.test(i)) return 'line';
  return 'spec:' + i;                      // flamer, sapper, miners, radioman, bazooker, medics ...: same icon only
}
const SPECIAL = ['fallschirm', 'gebirgs', 'para', 'marine', 'ranger', 'devil', 'guard', 'volks', 'pzgren', 'gd_', 'jager',
  'fusilier', 'sas', 'commando', 'scot', '_can', 'anzac', 'takasago', '101st', '82nd', 'nightfighter', 'raider', 'single', 'vet'];
function yearTag(name) {
  const m = /_(39|40|41|42|43|44|45)(_|$)/.exec(name) || /\/(4[0-5])\//.exec(name);
  return m ? 1900 + +m[1] : null;
}

// ---- breed reading -----------------------------------------------------------------------------------------
// text of a breed with its mp/ includes expanded once (the _body files of the year folders)
function breedText(b) {
  let t = read('resource/set/breed/' + b + '.set');
  for (const m of t.matchAll(/\(include\s+"\/?set\/breed\/(mp\/[^"]+\.inc)"/g)) t += '\n' + read('resource/set/breed/' + m[1]);
  return t;
}
function breedInfo(b) {
  const t = breedText(b);
  const icon = (/icon\(([^)\s]+)\)/.exec(t) || /\{icon\s+"([^"]*)"/.exec(t) || [])[1] || '';
  const skin = (/skin\(([^)\s]+)\)/.exec(t) || /\{skin\s+"([^"]*)"/i.exec(t) || [])[1] || '';
  const inv = t.split(/\{inventory/)[1] || '';
  const w = [];
  for (const m of inv.matchAll(/\("([a-z0-9_]+)"((?:\s+\w+\([^)]*\))*)\s*\)|\{item\s+"([^"]*)"/g)) {
    if (m[3]) w.push(m[3]);
    else { const g = /gun\(([^)\s]+)\)/.exec(m[2] || ''); w.push(g ? g[1] : m[1]); if (/item\(([^)]*)\)/.test(m[2] || '')) w.push(/item\(([^)]*)\)/.exec(m[2])[1]); }
  }
  const weapons = w.filter(x => !/^(give|give_chance|give_1_or_2)$|^ammo|bandage|grenade|kit$|shovel|barrel_case|binocular|morphine|medkit|in_hands|knife|plant|matchbox|dynamite|helmet|^gun /.test(x));
  return { breed: b, icon, skin, weapons, cls: weaponClass(weapons), at: hasAT(weapons), tier: tier(icon) };
}

// ---- byte-safe edits ---------------------------------------------------------------------------------------
function guard(file) {
  const f = path.resolve(file).replace(/\\/g, '/').toLowerCase();
  if (!f.startsWith(MOD.toLowerCase() + '/')) throw new Error('refused: write outside the mod tree: ' + file);
}
const readL1 = f => fs.readFileSync(f).toString('latin1');
function writeL1(f, text) { guard(f); fs.mkdirSync(path.dirname(f), { recursive: true }); fs.writeFileSync(f, Buffer.from(text, 'latin1')); }
// lines with their own ends: [{ body, end }]
function splitLines(t) {
  const out = []; let i = 0;
  while (i < t.length) {
    const j = t.indexOf('\n', i);
    if (j < 0) { out.push({ body: t.slice(i), end: '' }); break; }
    let body = t.slice(i, j), end = '\n';
    if (body.endsWith('\r')) { body = body.slice(0, -1); end = '\r\n'; }
    out.push({ body, end }); i = j + 1;
  }
  return out;
}
const joinLines = ls => ls.map(l => l.body + l.end).join('');
function braces(t) { let d = 0, min = 0; for (const L of t.split('\n')) for (const c of L.replace(/;.*$/, '')) { if (c === '{') d++; else if (c === '}') { d--; if (d < min) min = d; } } return { end: d, min }; }

const OWNER = '2026-12-05 owner: "If there is a direct swap do it"';
const CHECK = process.argv.includes('--check');

module.exports = { TOOLS, GAME, MOD, HERE, vfs, view, reset, read, isMod, YEAR, missions, weaponClass, hasAT, tier,
  SPECIAL, yearTag, breedText, breedInfo, guard, readL1, writeL1, splitLines, joinLines, braces, OWNER, CHECK };

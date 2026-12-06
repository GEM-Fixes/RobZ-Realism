// standmount.js - RobZ Realism, job standmount (wave23, 2026-12-06)
// =================================================================================================================
// Owner, 2026-12-06, on the question "DS, M1919 and ZB 53 stands onto their own mount versions (mount accuracy,
// 9 s reload)? and fix the second PG-1 boat in the same batch": "Yes, mount versions".
// Open items N-462 (stand MGs on shared weapon files) and N-463 (pg1_single.def). Records:
// E:/arsenal-tmp/wave23/standmount.records.md.
//
// Sections (each edit has an id; the id is written into the game-file comment):
//   S  the stand MG entities point at the mount version of their weapon (vehicles keep the base weapon):
//        degtyarev_stan(+_fix) ds -> ds_mount, browning_stan(+_fix) browning_m19 -> browning_m19_mount,
//        zb53_stan zb53 -> zb53_mount (new file, written by this script: section N)
//   M  mission files that saved a stand weapon by name in its {Weaponry {State {Weapon ...}}} (the saved name
//      replaces the def weapon on load, eWeaponPlace.cpp:486-494): same rename on those stands only
//   N  new weapon set/stuff/mgun/zb53_mount (from zb53, overrides only reload, burst table, accuracy macro)
//   R  everything that lists weapons by name and must know zb53_mount: jam model script (5 handlers + the
//      tag reset), the weapon name text, the range scale rules members list
//   P  pg1_single.def: the pg1.def fix of job macrofix A4 (armor.inc include, local abm_mgun, abm on the MG)
//
// Usage: node build/standmount/standmount.js [--dry]
// Edit forms: rep = old line kept as a comment line, new line below it; ins = new line(s) after (or before) an
// anchor; ctx = in a mission file, the weapon line inside a named entity block. Byte safe: latin1 in and out, each
// line keeps its own line end, new lines take the anchor line end. Every anchor must match exactly once (ctx: the
// stated count), else the script stops and the file is not written. Rerun safe: an edit whose id is already in the
// file is skipped; the new weapon file is written only when absent and must equal the text below when present.
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const ROOT = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0');
const RES = 'resource/';
const DRY = process.argv.includes('--dry');
const D = '2026-12-06';
const Q = 'owner (on "DS, M1919 and ZB 53 stands onto their own mount versions (mount accuracy, 9 s reload)? and fix' +
  ' the second PG-1 boat in the same batch"): "Yes, mount versions"';
const TAG = 'job standmount';

const V = RES + 'entity/-vehicle/';
const esc = s => s.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
const lit = s => new RegExp('^\\s*' + esc(s) + '\\s*(;.*)?$');

const E = [];
function rep(id, file, anchor, nu, note) { E.push({ id, file, kind: 'rep', anchor, nu, note }); }
function ins(id, file, anchor, lines, note, pos = 'after') { E.push({ id, file, kind: 'ins', anchor, lines, note, pos }); }
// ctx: every line matching anchor whose enclosing {Entity "<name>" ...} is one of ents gets old -> nu; count = want
function ctx(id, file, ents, oldW, nuW, want, note) { E.push({ id, file, kind: 'ctx', ents, oldW, nuW, want, note }); }

// ---- S. stand entities ----
const MS = 'mount version: accuracy_mgun -> accuracy_mgun_mount, reload 12 -> 9 s, burst table tail ';
const NOTE_DS = MS + '70 50 30 10 -> 70 60 40 20, range 130 -> 150 (mounted MG class of the range rules); ammo item, ' +
  'belt 250, damage, rate of fire, model and sounds come from ds unchanged; vehicles keep ds';
const NOTE_BR = MS + '70 50 30 10 -> 70 60 40 20, range 130 -> 150 (mounted MG class of the range rules); ammo item, ' +
  'belt 250, damage, rate of fire, model and sounds come from browning_m19 unchanged; vehicles keep browning_m19';
const NOTE_ZB = 'mount version: accuracy_mgun -> accuracy_mgun_mount, reload 8 -> 9 s, tripod burst table; ammo item, ' +
  'belt 100, damage, range 150, rate of fire, model and sounds come from zb53 unchanged; vehicles keep zb53';
rep('S1', V + 'cannon/degtyarev_stan/degtyarev_stan.def', lit('{weapon "ds" filled}'), '{weapon "ds_mount" filled}', NOTE_DS);
rep('S2', V + 'cannon/degtyarev_stan/degtyarev_stan_fix.def', lit('{weapon "ds" filled}'), '{weapon "ds_mount" filled}', NOTE_DS);
rep('S3', V + 'cannon/browning_stan/browning_stan.def', lit('{weapon "browning_m19" filled}'),
  '{weapon "browning_m19_mount" filled}', NOTE_BR);
rep('S4', V + 'cannon/browning_stan/browning_stan_fix.def', lit('{weapon "browning_m19" filled}'),
  '{weapon "browning_m19_mount" filled}', NOTE_BR);
rep('S5', V + 'mg_tripods/zb53_stan/zb53_stan.def', lit('{weapon "zb53" filled}'), '{weapon "zb53_mount" filled}', NOTE_ZB);

// ---- M. mission saved weapon states of stand entities ----
ctx('M1', RES + 'map/multi/3v3_malmedy/01.mi', ['browning_stan', 'browning_stan_fix'], 'browning_m19', 'browning_m19_mount', 1,
  'saved weapon of this browning_stan, the saved name replaces the def weapon on load; same rename as the def (S3)');
ctx('M2', RES + 'map/multi/8v8_mogilev/0.mi', ['degtyarev_stan', 'degtyarev_stan_fix'], 'ds', 'ds_mount', 3,
  'saved weapon of this degtyarev_stan_fix, the saved name replaces the def weapon on load; same rename as the def (S2)');

// ---- R. names that must know zb53_mount ----
const JAM = RES + 'set/interaction_entity/human_jam_models.inc';
const JN = 'zb53_mount added by hand in the place jam-models-gen.js gives it (after zb53); the generator output' +
  ' was already out of date before this job (type99rifle_he, uber_browning), so no full rerun here';
ins('R1', JAM, lit('{tags remove "cur_zb_30lmg cur_zb_vz26 cur_other"}'), ['{tags remove "cur_zb53_mount"}'], JN);
ins('R2', JAM, lit('{tags add "cur_zb53"}'), ['else stuff "zb53_mount"', '{tags add "cur_zb53_mount"}'], JN);
ins('R3', JAM, lit('else tagged "cur_zb53" {if tagged "jam_zb53" {tags add "jam_held"}}'),
  ['else tagged "cur_zb53_mount" {if tagged "jam_zb53_mount" {tags add "jam_held"}}'], JN);
ins('R4', JAM, lit('else tagged "cur_zb53" {tags add "jam_zb53"}'),
  ['else tagged "cur_zb53_mount" {tags add "jam_zb53_mount"}'], JN);
ins('R5', JAM, lit('else tagged "cur_zb53" {tags remove "jam_zb53"}'),
  ['else tagged "cur_zb53_mount" {tags remove "jam_zb53_mount"}'], JN);
ins('R6', JAM, lit('else tagged "jam_zb53" {tags add "jam_some"}'),
  ['else tagged "jam_zb53_mount" {tags add "jam_some"}'], JN);
ins('R7', 'localization/desc/mod/weapon/common/mgun.inc', lit('{"zb53" "TK vz. 37 mounted"}'), [
  '; [new] stuff mgun/zb53_mount | takes mg_mauser.belt, mg_mauser.belt.ap, mg_mauser.belt.red',
  '{"zb53_mount" "TK vz. 37 mounted"}',
], 'name of the new stand weapon zb53_mount, same text as zb53 (the only language file of the mod)');
rep('R8', RES + 'properties/robz/range_scale.rules.inc', lit('"zb53" "zb_24rifle" "zb_30lmg" "zb_vz26"}'),
  '"zb53" "zb53_mount" "zb_24rifle" "zb_30lmg" "zb_vz26"}',
  'zb53_mount in the small_arms members (mounted MG 150, as ds_mount and browning_m19_mount)');

// ---- P. pg1_single.def: the pg1.def fix (job macrofix A4) ----
const PG = V + 'single_only/pg1_single/pg1_single.def';
ins('P1', PG, lit('{game_entity'), ['(include "/properties/robz/armor.inc")'],
  'same fix as pg1.def (job macrofix A4c): abm_mgun below calls accuracy_by_motion, defined there; marine.ext (base' +
  ' game) does not include it; was no include', 'before');
ins('P2', PG, lit('{Weaponry'), [
  '; abm_mgun: calls "accuracy_by_motion" (local, as pg1.def and lcvp.def: vanilla marine.ext has no abm define)',
  ';   e.g. ("abm_mgun")',
  '(define "abm_mgun"',
  '\t("accuracy_by_motion"',
  '\t\tmax_linear(16) accuracy_by_linear(0.5)',
  '\t\tmax_angular(4) accuracy_by_angular(0.8)',
  '\t\tdisorder_time(1.2) order_time(2.0)',
  '\t)',
  ')',
], 'same fix as pg1.def (job macrofix A4a): local abm_mgun define, same numbers as pg1.def / lcvp.def /' +
  ' tank_unarmed.ext; the MG place had no block', 'before');
ins('P3', PG, lit('{charger "gunner"}'), ['("abm_mgun")'],
  'same fix as pg1.def (job macrofix A4b): MG place gets abm_mgun; was no block');

// ---- N. the new weapon file ----
const NEW_REL = RES + 'set/stuff/mgun/zb53_mount';
const NEW_TEXT = [
  '; =============================================================================================================',
  '; zb53_mount - ZB-53 (TK vz. 37) on its tripod: the stand version of zb53 (unit zb53_stan)',
  `; ${D} ${Q}`,
  `;   ${TAG} N1. Same pattern as ds_mount, browning_m19_mount and maxim_mount: from the base weapon, overriding`,
  ';   only the reload, the burst table and the accuracy macro (plus the range line every _mount file carries,',
  ';   150 = the value zb53 already has). Ammo item, belt 100, calibre, damage, rate of fire, model and sounds come',
  ';   from zb53. Vehicles (pzkpfw38t_b, marder_3h, tacam_r2) keep zb53. Not run in the game [T].',
  '; =============================================================================================================',
  '{from "zb53"',
  '\t{rechargeTime 9}\t; owner: 9 s mount reload, as the other _mount files; was 8 (zb53)',
  '\t{Spreading 1',
  '\t\t{SpreadPower\t1}',
  '\t\t; tripod table [E]: the zb53 head (steps of 3.5) carried on as dt_mount does, tail 70 60 40 20 as every',
  '\t\t; _mount file; was 100 96.5 93 89.5 86 80 70 55 40 25 (zb53)',
  '\t\t{BurstAccuracy 100 96.5 93 89.5 86 82.5 79 70 60 40 20}',
  '\t}',
  '\t{range 150 150}\t; as zb53 (mounted MG class of the range rules)',
  '\t("accuracy_mgun_mount")\t; was accuracy_mgun (mgun.pattern)',
  '}',
  '',
].join('\r\n');

// ---------------------------------------------------------------------------------------------------------------
function load(abs) {
  const text = fs.readFileSync(abs, 'latin1');
  const parts = text.split('\n');
  return { abs, body: parts.map(p => p.replace(/\r$/, '')), cr: parts.map(p => p.endsWith('\r')) };
}
function save(f) {
  fs.writeFileSync(f.abs, Buffer.from(f.body.map((b, i) => b + (f.cr[i] ? '\r' : '')).join('\n'), 'latin1'));
}
const cmt = e => `${D} ${Q} ${TAG} ${e.id}: ${e.note}`;
const indentOf = b => (b.match(/^\s*/) || [''])[0];
function fail(msg) { console.error('STOP: ' + msg); process.exit(1); }
const bal = arr => { let n = 0; for (const b of arr) { const s = b.replace(/"[^"]*"/g, '').replace(/;.*$/, ''); for (const ch of s) { if (ch === '{' || ch === '(') n++; else if (ch === '}' || ch === ')') n--; } } return n; };

let changed = 0, skipped = 0;

// N: new file
{
  const abs = path.join(ROOT, NEW_REL);
  if (/'/.test(NEW_TEXT)) fail('apostrophe in the new weapon file');
  if (fs.existsSync(abs)) {
    if (fs.readFileSync(abs, 'latin1') !== NEW_TEXT) fail(`${NEW_REL} exists and differs from the text of this script`);
    skipped++; console.log(`skip (done) ${NEW_REL} N1`);
  } else {
    if (bal(NEW_TEXT.split('\r\n')) !== 0) fail('new weapon file brackets do not balance');
    if (!DRY) fs.writeFileSync(abs, Buffer.from(NEW_TEXT, 'latin1'));
    changed++; console.log(`${NEW_REL} N1 written (${NEW_TEXT.length} bytes, CRLF)`);
  }
}

const byFile = new Map();
for (const e of E) { if (!byFile.has(e.file)) byFile.set(e.file, []); byFile.get(e.file).push(e); }
for (const [rel, list] of byFile) {
  const f = load(path.join(ROOT, rel));
  let dirty = false;
  for (const e of list) {
    const idRe = new RegExp(`${TAG} ${esc(e.id)}:`);
    if (f.body.some(b => idRe.test(b))) { skipped++; console.log(`skip (done) ${rel} ${e.id}`); continue; }
    const c = cmt(e);
    if (/'/.test(c)) fail(`${rel} ${e.id}: apostrophe in the comment`);
    if (e.kind === 'ctx') {
      const wRe = new RegExp('^(\\s*)\\{Weapon "' + esc(e.oldW) + '"( .*)$');
      const hits = [];
      let ent = null;
      f.body.forEach((b, i) => {
        const m = /^\t\{Entity "([^"]+)"/.exec(b);
        if (m) ent = m[1];
        if (wRe.test(b) && e.ents.includes(ent)) hits.push(i);
      });
      if (hits.length !== e.want) fail(`${rel} ${e.id}: ${hits.length} stand weapon line(s), want ${e.want}; file not written`);
      for (const i of hits) {
        const old = f.body[i];
        f.body[i] = old.replace(wRe, (s, ind, rest) => `${ind}{Weapon "${e.nuW}"${rest}`) + `\t; ${c}; was ${old.trim()}`;
        console.log(`${rel}:${i + 1} ${e.id}\n  was: ${old.trim()}\n  now: ${f.body[i].trim().slice(0, 110)}`);
      }
      dirty = true; changed++;
      continue;
    }
    const hits = [];
    f.body.forEach((b, i) => { if (!/^\s*;/.test(b) && e.anchor.test(b)) hits.push(i); });
    if (hits.length !== 1) fail(`${rel} ${e.id}: anchor ${e.anchor} matched ${hits.length} times (want 1), file not written`);
    const i = hits[0], old = f.body[i], ind = indentOf(old), cr = f.cr[i];
    if (e.kind === 'rep') {
      const nb = ind + e.nu;
      const lines = [ind + ';' + old.slice(ind.length), nb.replace(/\s+$/, '') + `\t; ${c}; was ${old.trim().replace(/\s*;.*$/, '')}`];
      f.body.splice(i, 1, ...lines); f.cr.splice(i, 1, cr, cr);
      console.log(`${rel}:${i + 1} ${e.id}\n  was: ${old.trim().slice(0, 150)}\n  now: ${lines[1].trim().slice(0, 150)}`);
    } else {
      const at = e.pos === 'before' ? i : i + 1, li = ind;
      const nl = e.lines.map(l => li + l);
      if (e.lines[0].startsWith(';')) nl.unshift(li + `; ${c}`);
      else nl[0] = nl[0] + `\t; ${c}`;
      f.body.splice(at, 0, ...nl); f.cr.splice(at, 0, ...nl.map(() => cr));
      console.log(`${rel}:${at + 1} ${e.id} inserted ${nl.length} line(s): ${nl[0].trim().slice(0, 120)}`);
    }
    dirty = true; changed++;
  }
  if (dirty) {
    const before = bal(load(path.join(ROOT, rel)).body), after = bal(f.body);
    if (before !== after) fail(`${rel}: bracket balance changed ${before} -> ${after}, file not written`);
    if (!DRY) save(f);
  }
}
console.log(`${DRY ? 'dry run: ' : ''}${changed} edit(s) applied, ${skipped} already done`);

// pricefill.js - RobZ Realism: price rows for the two unpriced base game breeds, the Johnson MG item in the model
// =================================================================================================================
// Owner, 2026-12-06: "make sure the bazooka man and squad leaders have the relavant prices. Johnson is an auto rifle
// as already said. We are not doing the elite squad rules" (job pricefill, open items N-480 up, BALANCE topic)
//
// What it does (each step byte safe: latin1 in and out, every line keeps its own line end, file re-read right before
// its write, every anchor matched exactly once, else an alert and nothing more is written)
//   1 price_model.inc: "johnson_m1941" (stuff mgun item, the Johnson LMG) added to auto_rifle medium, on the line
//     after "johnson_m1941_rifle". Was in no group (no breed carries it today).
//   2 soldiers.set: one block appended at the end with a price row each for mp/jap/bazooker3 and mp/eng/squadleader2
//     (base game breeds updated in place; was no row, the game priced them 0 / default). Two passes: the rows go in
//     first on a level that exists (level_16_v2), the ARSENAL price calculator (tools/pricecalc, rules robz.rules.inc)
//     prices them, then the block is rewritten with the level define the model gives: an existing level_N define with
//     the same cp / score / cw is reused, else a new level_N (next free number); score = soldier MP, cw = cp (the
//     --set-prices rule of the calculator), and the ;{price ...} line the calculator writes for the row.
//   1b price_model.inc: helmet1_jap and cap_eng (head armour of the two breeds) into the helmet group (price 0).
//   3 cards: the calculator is run before step 1 and after step 2; every card whose member sum or price changed is
//     listed (expected: none, the two breeds sit on no card and no breed carries johnson_m1941). A changed card is
//     an alert: this script does not rewrite card costs.
// Alerts (console, exit code 1): ROBZ-ALERT robz_pricefill_anchor (an anchor not found once), robz_pricefill_calc
//   (calculator failed or a new row not priced), robz_pricefill_cards (a card price changed), robz_pricefill_crash.
//   Listed in notes/robz-script-alerts.md.
// Rerun: a step already done is skipped (johnson_m1941 line present, both rows present with the final level).
// Use: node build/pricefill/pricefill.js [--dry] [--tools <dir>] [--game <dir>]
//   --dry: step 1 and 2 are not written; prints what would be written (pass 2 values need pass 1, so --dry stops
//   after showing the step 1 line and the pass 1 block).
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), cp = require('child_process');
const argv = process.argv.slice(2);
const opt = (f, d) => { const i = argv.indexOf(f); return i >= 0 && argv[i + 1] ? argv[i + 1] : d; };
const DRY = argv.includes('--dry');
const MOD = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0');
const TOOLS = opt('--tools', 'C:/dev/as64/src/tools');
const GAME = opt('--game', 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2');
const MODEL = 'resource/set/multiplayer/units/price_model.inc';
const ROWS = 'resource/set/multiplayer/units/soldiers.set';
const OWNER = '"make sure the bazooka man and squad leaders have the relavant prices. Johnson is an auto rifle as already ' +
  'said. We are not doing the elite squad rules"';
const NEW = [
  { key: 'jap/bazooker3', side: 'jap', what: 'Japanese bazooka man (icon bazooker3), carries the Type 2 cup launcher type99rifle_at' },
  { key: 'eng/squadleader2', side: 'eng', what: 'British squad leader 2, carries the Lee-Enfield cup discharger em3_mark1' },
];
const BEGIN = '; ==== 2026-12-06 job pricefill: price rows of two base game breeds';
const END = '; ==== end of job pricefill block';
let failed = false;
const alert = (name, msg) => { console.log('ROBZ-ALERT robz_' + name + ': ' + msg); process.exitCode = 1; failed = true; };

function readLines(rel) { return fs.readFileSync(path.join(MOD, rel), 'latin1').split('\n'); }
function writeLines(rel, L) { if (!DRY) fs.writeFileSync(path.join(MOD, rel), Buffer.from(L.join('\n'), 'latin1')); }

function calc(tag) {
  const pc = TOOLS + '/pricecalc/pricecalc.js';
  const tmp = process.env.TEMP && fs.existsSync(process.env.TEMP) ? process.env.TEMP : os.tmpdir();
  const out = path.join(tmp, 'pricefill-' + tag + '-' + process.pid + '.json');
  const args = [pc, 'calc', MOD, '--rules', TOOLS + '/pricecalc/rules/robz.rules.inc', '--json', '-o', out, '-q'];
  if (fs.existsSync(GAME)) args.splice(3, 0, '--game', GAME);
  cp.execFileSync(process.execPath, args, { stdio: ['ignore', 'ignore', 'inherit'], maxBuffer: 1 << 26 });
  const j = JSON.parse(fs.readFileSync(out, 'utf8')); fs.unlinkSync(out);
  return j;
}

// step 1: johnson_m1941 into auto_rifle medium
function stepModel() {
  const L = readLines(MODEL);
  if (L.some(l => /^\s*"johnson_m1941"\s/.test(l))) { console.log('step 1: johnson_m1941 already in the model, skipped'); return; }
  const hits = [];
  L.forEach((l, i) => { if (/^\s*"johnson_m1941_rifle"\t; 2026-12-05 job rifleclass/.test(l)) hits.push(i); });
  if (hits.length !== 1) { alert('pricefill_anchor', MODEL + ': "johnson_m1941_rifle" rifleclass line found ' + hits.length + ' times'); return; }
  const a = L[hits[0]], eol = a.endsWith('\r') ? '\r' : '', ind = /^\s*/.exec(a)[0];
  const line = ind + '"johnson_m1941"\t; 2026-12-06 job pricefill, owner 2026-12-06: ' + OWNER + '. The Johnson M1941 LMG as ' +
    'an MG-folder item (stuff mgun/johnson_m1941, 20 rounds, r(900)), the same gun as johnson_m1941_rifle: auto_rifle medium. ' +
    'Its skill perk follows the stuff folder (skill_from_item): mgun. No breed carries it today. Was in no group' + eol;
  L.splice(hits[0] + 1, 0, line);
  console.log('step 1: ' + MODEL + ':' + (hits[0] + 2) + ' + ' + line.trim().slice(0, 100) + ' ...');
  writeLines(MODEL, L);
}

// step 1b: the head armour of the two breeds (base game form {armors {head X}}) into the helmet group (price 0), so the
// calculator does not report them as items in no group. Rerun: skipped when present.
function stepHelmets() {
  const L = readLines(MODEL);
  const want = ['helmet1_jap', 'cap_eng'].filter(n => !L.some(l => new RegExp('^\\s*"' + n + '"\\s').test(l)));
  if (!want.length) { console.log('step 1b: head armour already in the helmet group, skipped'); return; }
  const hits = [];
  L.forEach((l, i) => { if (/^\s*"helmet1_hun"\t; \[I\] armour slot head\r?$/.test(l)) hits.push(i); });
  if (hits.length !== 1) { alert('pricefill_anchor', MODEL + ': "helmet1_hun" helmet line found ' + hits.length + ' times'); return; }
  const a = L[hits[0]], eol = a.endsWith('\r') ? '\r' : '', ind = /^\s*/.exec(a)[0];
  const add = want.map(n => ind + '"' + n + '"\t; 2026-12-06 job pricefill, owner 2026-12-06: "make sure the bazooka man and squad ' +
    'leaders have the relavant prices": armour slot head of ' + (n === 'cap_eng' ? 'mp/eng/squadleader2' : 'mp/jap/bazooker3') +
    ' (base game {armors {head ...}} form). Was in no group (priced 0 all the same)' + eol);
  L.splice(hits[0] + 1, 0, ...add);
  console.log('step 1b: ' + MODEL + ': + ' + want.join(', ') + ' in the helmet group');
  writeLines(MODEL, L);
}

// parse the level defines of soldiers.set: name -> {cp, score, cw}
function defines(L) {
  const m = new Map();
  for (let i = 0; i < L.length; i++) {
    const d = /^\(define "(level_[0-9a-z_]+)"/.exec(L[i]); if (!d) continue;
    const v = {};
    for (let k = i + 1; k < L.length && !/^\)/.test(L[k]); k++) {
      const f = /^\s*\{(cp|score|cw)\s+(-?[0-9.]+)\}/.exec(L[k]); if (f) v[f[1]] = +f[2];
    }
    m.set(d[1], v);
  }
  return m;
}

function blockRange(L) {
  const b = L.findIndex(l => l.startsWith(BEGIN)), e = L.findIndex(l => l.startsWith(END));
  return { b, e };
}

function writeBlock(lines) {
  const L = readLines(ROWS);                                   // re-read right before the write
  const eol = (L[0] || '').endsWith('\r') ? '\r' : '';
  const { b, e } = blockRange(L);
  const body = lines.map(x => x + eol);
  if (b >= 0 && e > b) L.splice(b, e - b + 1, ...body);
  else if (b < 0 && e < 0) {
    // append before the final empty element (file ends with a line end)
    let at = L.length; if (L[at - 1] === '') at--;
    L.splice(at, 0, '' + eol, ...body);
  } else { alert('pricefill_anchor', ROWS + ': job block markers broken (begin ' + b + ', end ' + e + ')'); return false; }
  writeLines(ROWS, L);
  return true;
}

function head() {
  return [BEGIN + ' (build/pricefill/pricefill.js)',
    '; owner 2026-12-06: ' + OWNER,
    '; Was: no price row for these breeds (the game priced them 0 / default). Price model: rifle_grenades medium at the',
    '; effective level (skill perk rifle); level define cp and cw from the model table, score = the soldier MP.'];
}

function stepRows() {
  const L0 = readLines(ROWS), Y = readLines('resource/set/multiplayer/units/years_soldiers.set');
  for (const n of NEW) {
    const re = '"mp/' + n.key + '"';
    const inY = Y.filter(l => l.includes(re)).length, inS = L0.filter(l => l.includes(re)).length;
    const { b } = blockRange(L0);
    if (inY) { alert('pricefill_anchor', 'years_soldiers.set already has a row for ' + n.key); return null; }
    if (inS && b < 0) { alert('pricefill_anchor', ROWS + ' already has a row for ' + n.key + ' outside the job block'); return null; }
  }
  // pass 1: rows on an existing level, so the calculator sees them
  const p1 = head();
  for (const n of NEW) p1.push('; ' + n.what, '{"mp/' + n.key + '" ("level_16_v2" side(' + n.side + '))}');
  p1.push(END);
  if (DRY) { console.log('(dry) pass 1 block:\n' + p1.join('\n')); return null; }
  const { b } = blockRange(L0);
  if (b < 0) { if (!writeBlock(p1)) return null; }
  const j = calc('pass1');
  const bc = require(TOOLS + '/pricecalc/pricecalc.js').breedComment;
  const L = readLines(ROWS), br = blockRange(L);
  const defs = defines(br.b >= 0 ? L.slice(0, br.b).concat(L.slice(br.e + 1)) : L);   // the job block's own define left out (rerun)
  let next = 0; for (const k of defs.keys()) { const m = /^level_(\d+)$/.exec(k); if (m) next = Math.max(next, +m[1]); }
  const out = head(), made = new Map(), got = [];
  for (const n of NEW) {
    const r = j.breeds.find(x => x.side + '/' + x.breed === n.key && x.file.replace(/\\/g, '/') === ROWS);
    if (!r || !r.calc || !(r.calc.mp > 0)) { alert('pricefill_calc', n.key + ': the calculator did not price the new row'); return null; }
    const want = { cp: r.calc.cp, score: r.calc.mp, cw: r.calc.cw };
    const same = (v) => v && Math.abs(v.cp - want.cp) < 1e-6 && Math.abs(v.score - want.score) < 1e-6 && Math.abs((v.cw ?? v.cp) - want.cw) < 1e-6;
    let lv = null;
    for (const [k, v] of defs) if (same(v)) { lv = k; break; }
    const mk = want.cp + '|' + want.score + '|' + want.cw;
    if (!lv && made.has(mk)) lv = made.get(mk);
    if (!lv) {
      lv = 'level_' + (++next); made.set(mk, lv);
      out.push('; ' + lv + ': new define for ' + n.key + ' (no level_N define held cp ' + want.cp + ', score ' + want.score + ', cw ' + want.cw + ')',
        '(define "' + lv + '"', '\t{tags   "' + lv.replace(/^level_/, 'level_') + ' %side soldier"}', '\t{cp     ' + want.cp + '}',
        '\t{score  ' + want.score + '}', '\t{basic}', '\t{breed}', '\t{cw ' + want.cw + '}', ')');
    }
    out.push('; ' + n.what, bc(r).trim(), '{"mp/' + n.key + '" ("' + lv + '" side(' + n.side + '))}');
    got.push({ key: n.key, level: lv, newDefine: made.has(mk) && made.get(mk) === lv, cls: r.cls, tier: r.tier, item: r.item, skill: r.skill,
      perk: r.skillPerk, vet: r.vetStart, eff: r.skillEff, mp: r.calc.mp, cp: r.calc.cp, cw: r.calc.cw });
  }
  out.push(END);
  if (!writeBlock(out)) return null;
  for (const g of got) console.log('step 2: ' + g.key + ' ' + g.cls + ' ' + g.tier + ' ' + g.item + ' skill ' + g.perk + ' ' + g.skill + ' vet ' + g.vet +
    ' eff L' + g.eff + ' -> mp ' + g.mp + ' cp ' + g.cp + ' cw ' + g.cw + ' (' + g.level + (g.newDefine ? ', new define' : ', existing define') + ')');
  return got;
}

function cardKey(c) { return c.file + ':' + c.name; }

function main() {
  const before = DRY ? null : calc('before');
  stepModel(); if (failed) return;
  stepHelmets(); if (failed) return;
  const got = stepRows(); if (failed || DRY) return;
  const after = calc('after');
  const B = new Map(before.cards.map(c => [cardKey(c), c]));
  let n = 0;
  for (const c of after.cards) {
    const o = B.get(cardKey(c)); if (!o) continue;
    if (o.members !== c.members || o.calc !== c.calc) { n++; alert('pricefill_cards', c.file + ':' + c.line + ' ' + c.name + ' members ' + o.members + ' -> ' + c.members + ', calc ' + o.calc + ' -> ' + c.calc); }
  }
  const jm = after.breeds.filter(b => (b.items || []).some(i => i.item === 'johnson_m1941'));
  console.log('step 3: cards changed ' + n + '; breeds carrying johnson_m1941: ' + jm.length);
  fs.writeFileSync(path.join(__dirname, 'pricefill.run.json'), JSON.stringify({ date: '2026-12-06', rows: got, cardsChanged: n }, null, 1) + '\n');
}
try { main(); } catch (e) { alert('pricefill_crash', String(e && e.stack || e)); }

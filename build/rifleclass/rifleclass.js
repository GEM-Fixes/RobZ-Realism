// rifleclass.js - card prices after the rifle classing of job rifleclass (RobZ Realism, 2026-12-05)
//
// Owner, 2026-12-05: "okay implement the rifle pricings. grenadier is a grenader launcher"
// Owner, 2026-12-05 (correction): "johnson light machine gun is an auto rifle"
// Run after build/rifleclass/rifleclass_model.js (the model change). This script runs the ARSENAL price calculator
// (tools/pricecalc, rules robz.rules.inc) and, ONLY for the buy cards that hold one of the breeds below, writes:
//   - MP cards: cost(N) := calculator price, with "; 2026-12-05 was cost(old) (rifleclass, owner: ...)" at the line end,
//     and the ;{price ...} comment line above the card := the calculator line (what pricecheck --sync would write)
//   - hero cards (paid in hero points): the cost stays; only the ;{price ...} comment line is refreshed
// No other card is touched (other jobs edit the same files: no pricecheck --sync). No score(): infantry cards have none.
// Byte safe: latin1 in and out, each line keeps its own line end, file re-read right before its write, card found by
// name on its line, one cost() per line, comment line must be a ;{price line. Rerun: cards already at the
// calculator price are skipped.
// Alerts (console, exit 1, that file left unwritten): ROBZ-ALERT robz_rc_card_anchor, robz_rc_card_cost,
//   robz_rc_card_score, robz_rc_apostrophe, robz_rc_crash. Listed in notes/robz-script-alerts.md.
// --part3 (2026-12-06): the breeds are the Japanese snipers (0.8 MP rule, owner 2026-12-06) and jap/ki_at_stick (lunge mine
// at kamikaze values, owner 2026-12-05); same card rules, comment dated 2026-12-06, rows in rifleclass.part3.rows.json.
// Use: node build/rifleclass/rifleclass.js [--part3] [--dry] [--tools <dir>] [--game <dir>]
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), cp = require('child_process');
const argv = process.argv.slice(2);
const opt = (f, d) => { const i = argv.indexOf(f); return i >= 0 && argv[i + 1] ? argv[i + 1] : d; };
const DRY = argv.includes('--dry');
const MOD = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0');
const TOOLS = opt('--tools', 'C:/dev/as64/src/tools');
const GAME = opt('--game', 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2');
// --part3 (2026-12-06): Japanese sniper cards after the 0.8 MP rule, and the lunge mine hero card comment line
const PART3 = argv.includes('--part3');
const DATE = PART3 ? '2026-12-06' : '2026-12-05', TAG = PART3 ? 'rifleclass part 3' : 'rifleclass';
const OWN = PART3 ? '"Add that japan gets a 20% flat mp discount on snipers. Give their snipers 1 of the tree buildables."; "lunge mine gets kamikaze values. Snipers to their own cp"'
  : '"okay implement the rifle pricings. grenadier is a grenader launcher"; "johnson light machine gun is an auto rifle"';
// the breeds whose class changed (side/breed as the calculator names card members)
const BREEDS = new Set(PART3 ? ['jap/sniper', 'jap/sniper2', 'jap/jap_sniper_type97', 'jap/jap_sniper_type99', 'jap/ki_at_stick'] : ['eng/eng_rifle_grenadier', 'eng/eng_anzac_rifle_grenadier', 'eng/squadleader2_40',
  'jap/jap_rifle_grenadier', 'jap/rifle_grenadier_he', 'usa/devil_brigade_mg', 'usa/usa_devil_brigade_mg',
  'usa/paramarine3', 'usa/usa_paramarine3']);
// cards another job (mgcap) owns right now: never touched here
const NOT_MINE = /breda|safat|type92|t_?70/i;
const alert = (name, msg) => { console.log('ROBZ-ALERT robz_' + name + ': ' + msg); process.exitCode = 1; };

function runCalc() {
  const pc = TOOLS + '/pricecalc/pricecalc.js';
  const out = path.join(process.env.TEMP || os.tmpdir(), 'rifleclass-' + process.pid + '.json');
  const args = [pc, 'calc', MOD, '--rules', TOOLS + '/pricecalc/rules/robz.rules.inc', '--json', '-o', out, '-q'];
  if (fs.existsSync(GAME)) args.splice(3, 0, '--game', GAME);
  cp.execFileSync(process.execPath, args, { stdio: ['ignore', 'ignore', 'inherit'], maxBuffer: 1 << 26 });
  const j = JSON.parse(fs.readFileSync(out, 'utf8')); fs.unlinkSync(out);
  return { j, cardComment: require(pc).cardComment };
}

function main() {
  if (/'/.test(OWN)) { alert('rc_apostrophe', 'owner quote holds an apostrophe'); return; }
  const { j, cardComment } = runCalc();
  const byFile = new Map(), rows = [];
  for (const c of j.cards) {
    if (!(c.list || []).some(m => BREEDS.has(m.who))) continue;
    if (NOT_MINE.test(c.name)) { console.log('left (other job):', c.name); continue; }
    const text = cardComment(c);
    if (typeof text !== 'string') { console.log('no calculator line, left:', c.name); continue; }
    const hero = c.unit !== 'mp' || !!c.hero;
    if (!hero && (c.calc === null || typeof c.cost !== 'number')) continue;
    const f = c.file.replace(/\\/g, '/');
    if (!byFile.has(f)) byFile.set(f, []);
    byFile.get(f).push({ c, text, hero });
  }
  let nCost = 0, nComment = 0;
  for (const [f, list] of byFile) {
    const abs = path.join(MOD, f);
    const raw = fs.readFileSync(abs, 'latin1');              // re-read right before this file is written
    const L = raw.split('\n');
    let bad = false, changed = false;
    for (const { c, text, hero } of list) {
      let card = L[c.line - 1]; const crC = card.endsWith('\r'); if (crC) card = card.slice(0, -1);
      let k = c.line - 2;                                    // the ;{price} line may sit above other ; comment lines
      while (k > 0 && /^\s*;/.test(L[k]) && !/^\s*;\{price /.test(L[k])) k--;
      let com = L[k]; const crK = com !== undefined && com.endsWith('\r'); if (crK) com = com.slice(0, -1);
      const bare = c.name.replace(/[(].*$/, '');
      if (!card.includes('name(' + bare + ')') || com === undefined || !/^\s*;\{price /.test(com)) {
        alert('rc_card_anchor', f + ':' + c.line + ' ' + c.name + ' card or its ;{price} line not where the calculator says'); bad = true; break;
      }
      const code = card.replace(/\)\s*;.*$/, ')'), tail = card.slice(code.length);
      if (/\bscore\(|\bsc\(/.test(code)) { alert('rc_card_score', f + ':' + c.line + ' infantry card with a score'); bad = true; break; }
      const m = code.match(/\bcost\(\s*-?[\d.]+\s*\)/g);
      if (!m || m.length !== 1) { alert('rc_card_cost', f + ':' + c.line + ' ' + c.name + ' cost() found ' + (m ? m.length : 0) + ' times'); bad = true; break; }
      const live = +/-?[\d.]+/.exec(m[0])[0];
      if (live !== c.cost) { alert('rc_card_cost', f + ':' + c.line + ' ' + c.name + ' live ' + live + ' but calculator read ' + c.cost); bad = true; break; }
      const ind = /^\s*/.exec(com)[0], want = ind + text.trim();
      if (want !== com) { L[k] = want + (crK ? '\r' : ''); nComment++; changed = true; }
      if (!hero && c.calc !== live) {
        const nc = code.replace(/\bcost\(\s*-?[\d.]+\s*\)/, 'cost(' + c.calc + ')');
        L[c.line - 1] = nc + tail + ' ; ' + DATE + ' was cost(' + live + ') (' + TAG + ', owner: ' + OWN + ')' + (crC ? '\r' : '');
        nCost++; changed = true;
        rows.push({ file: f.replace('resource/set/multiplayer/units/', ''), line: c.line, name: c.name, side: c.side, was: live, now: c.calc, rule: c.rule });
      } else if (hero) rows.push({ file: f.replace('resource/set/multiplayer/units/', ''), line: c.line, name: c.name, side: c.side, was: live, now: live, rule: 'hero (comment only)' });
    }
    if (bad) { console.log('file left unwritten:', f); continue; }
    if (changed && !DRY) fs.writeFileSync(abs, Buffer.from(L.join('\n'), 'latin1'));
  }
  const outRows = path.join(__dirname, PART3 ? 'rifleclass.part3.rows.json' : 'rifleclass.rows.json');
  if (!DRY) fs.writeFileSync(outRows, JSON.stringify(rows, null, 1) + '\n');
  rows.forEach(r => console.log(r.side.padEnd(5), (r.file + ':' + r.line).padEnd(28), r.name.padEnd(34), String(r.was).padStart(4), '->', String(r.now).padStart(4), r.rule));
  console.log((DRY ? '(dry) ' : '') + 'cost lines ' + nCost + ', comment lines ' + nComment + ', files ' + byFile.size);
}
try { main(); } catch (e) { alert('rc_crash', String(e && e.stack || e)); }

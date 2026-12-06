// rifleclass_rows.js - refresh the ;{price ...} comment lines of soldiers.set rows after job rifleclass part 3 (RobZ Realism,
// 2026-12-06)
//
// Owner, 2026-12-06: "Add that japan gets a 20% flat mp discount on snipers. Give their snipers 1 of the tree buildables."
// Owner, 2026-12-06: "for cp suggestions. Do 1, 2, 3. Adjust at prices charts by the change to rifleman pricing."
// Runs the ARSENAL price calculator (rules robz.rules.inc) and, ONLY for the soldiers.set rows of the breeds below, sets the
// ;{price ...} line right above the row to the calculator line (what pricecheck --sync would write for that row). The game
// values (the shared level_N defines: cp, score, cw) are NOT touched: the rifle grenade defines already hold the new CP, and
// level_45 (Japanese snipers) is shared with other breeds.
// Byte safe: latin1 in and out, each line keeps its own line end, file re-read right before the write, row found by breed on the
// line the calculator names, the line above must be a ;{price line. Rerun: lines already equal are skipped.
// Alerts (console, exit 1, nothing written): ROBZ-ALERT robz_rc4_anchor, robz_rc4_crash. Listed in notes/robz-script-alerts.md.
// Use: node build/rifleclass/rifleclass_rows.js [--dry] [--tools <dir>] [--game <dir>]
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), cp = require('child_process');
const argv = process.argv.slice(2);
const opt = (f, d) => { const i = argv.indexOf(f); return i >= 0 && argv[i + 1] ? argv[i + 1] : d; };
const DRY = argv.includes('--dry');
const MOD = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0');
const TOOLS = opt('--tools', 'C:/dev/as64/src/tools');
const GAME = opt('--game', 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2');
const FILE = 'resource/set/multiplayer/units/soldiers.set';
const BREEDS = new Set(['jap/jap_sniper_type97', 'jap/jap_sniper_type99', 'usa/usa_devil_brigade_grenadier', 'usa/usa_paramarine_grenadier',
  'usa/usa_ranger_grenadier', 'ger/ger_fallschirm_grenadier', 'ger_ss/ss_fallschirm_grenadier', 'usa/usa_elite_101st_para_grenadier',
  'ger2/ost_fallschirm_grenadier']);
const alert = (name, msg) => { console.log('ROBZ-ALERT robz_' + name + ': ' + msg); process.exitCode = 1; };

function main() {
  const pc = TOOLS + '/pricecalc/pricecalc.js';
  const out = path.join(process.env.TEMP || os.tmpdir(), 'rifleclass-rows-' + process.pid + '.json');
  const args = [pc, 'calc', MOD, '--rules', TOOLS + '/pricecalc/rules/robz.rules.inc', '--json', '-o', out, '-q'];
  if (fs.existsSync(GAME)) args.splice(3, 0, '--game', GAME);
  cp.execFileSync(process.execPath, args, { stdio: ['ignore', 'ignore', 'inherit'], maxBuffer: 1 << 26 });
  const j = JSON.parse(fs.readFileSync(out, 'utf8')); fs.unlinkSync(out);
  const breedComment = require(pc).breedComment;
  const abs = path.join(MOD, FILE);
  const L = fs.readFileSync(abs, 'latin1').split('\n');           // re-read right before the write
  let n = 0;
  for (const b of j.breeds) {
    if (!BREEDS.has(b.side + '/' + b.breed) || b.file.replace(/\\/g, '/') !== FILE) continue;
    const row = L[b.line - 1] || '', k = b.line - 2, com = L[k];
    if (!row.includes('"mp/' + b.side + '/' + b.breed + '"') || com === undefined || !/^;\{price /.test(com)) { alert('rc4_anchor', FILE + ':' + b.line + ' ' + b.breed + ' row or its ;{price} line not found'); return; }
    const cr = com.endsWith('\r') ? '\r' : '', want = breedComment(b).trim();
    if (com.replace(/\r$/, '') === want) continue;
    console.log(b.side + '/' + b.breed + ' (' + b.line + ')\n  was ' + com.replace(/\r$/, '') + '\n  now ' + want);
    L[k] = want + cr; n++;
  }
  if (n && !DRY) fs.writeFileSync(abs, Buffer.from(L.join('\n'), 'latin1'));
  console.log((DRY ? '(dry) ' : '') + 'price lines ' + n);
}
try { main(); } catch (e) { alert('rc4_crash', String(e && e.stack || e)); }

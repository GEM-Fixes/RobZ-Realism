// rifleclass_part3.js - Japanese sniper MP rule, tree for Japanese snipers, rifle grenade CP rows (RobZ Realism, 2026-12-06,
// job rifleclass, part 3)
//
// Owner, 2026-12-06: "Add that japan gets a 20% flat mp discount on snipers. Give their snipers 1 of the tree buildables."
// Owner, 2026-12-06: "for cp suggestions. Do 1, 2, 3. Adjust at prices charts by the change to rifleman pricing."
//   (the AT price part was withdrawn the same day: "no ignore the at pricing changes"; suggestion 1, the Panzerfaust add-on
//   CP, changes nothing: the calculator never adds add-on CP, see the job records)
// price_model.inc:
//   - {class_mp_factor "jap_snipers" {sides "jap"} {classes "snipers"} {factor 0.8}} after {cw_factor 1}
//   - weapon_group "rifle_grenades": tiers medium and high {cp} L6-L10 2.77 3.34 3.93 4.55 5.19 -> 1.93 2.44 2.97 3.52 4.09
//     (the row both tiers follow up to L5); tier low_jap {cp} L3 10 -> 0.58 (typing slip)
// breed/mp/jap: sniper, sniper2, jap_sniper_type97, jap_sniper_type99 get {item "tree"} after {item "plant" 3} (the line
//   form of breed/mp/jap/otsu_rifle.set; model group camouflage, price 0)
// Byte safe: latin1 in and out, each line keeps its own line end, anchors exactly once, rerun skips (mark).
// Alerts (console, exit 1, that file left unwritten): ROBZ-ALERT robz_rc3_anchor, robz_rc3_apostrophe, robz_rc3_braces,
//   robz_rc3_crash. Listed in notes/robz-script-alerts.md.
// Use: node build/rifleclass/rifleclass_part3.js [--dry]
'use strict';
const fs = require('fs'), path = require('path');
const RES = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0', 'resource', 'set');
const MODEL = path.join(RES, 'multiplayer', 'units', 'price_model.inc');
const DRY = process.argv.includes('--dry');
const MARK = 'job rifleclass part 3';
const QC = '"Add that japan gets a 20% flat mp discount on snipers. Give their snipers 1 of the tree buildables."';
const QF = '"for cp suggestions. Do 1, 2, 3. Adjust at prices charts by the change to rifleman pricing."';
const HC = '; 2026-12-06 ' + MARK + ', owner 2026-12-06: ' + QC;
const HF = '; 2026-12-06 ' + MARK + ', owner 2026-12-06: ' + QF;
const SNIPER_BREEDS = ['sniper', 'sniper2', 'jap_sniper_type97', 'jap_sniper_type99'];
const alert = (name, msg) => { console.log('ROBZ-ALERT robz_' + name + ': ' + msg); process.exitCode = 1; };
const esc = s => s.replace(/[.*+?^${}()|[\]\\]/g, '\\$&');
const bal = t => t.split('\n').map(l => l.replace(/\r$/, '').replace(/;.*$/, '')).join('\n').split('').reduce((a, c) => a + (c === '{') - (c === '}'), 0);

// replace one exact line found once inside text[from, to) by lines (same line end); returns text or null
function swap(text, line, lines, what, from, to) {
  from = from || 0; to = to === undefined ? text.length : to;
  const re = new RegExp('(^|\\n)(' + esc(line) + ')(\\r?\\n)', 'g');
  const hits = [...text.matchAll(re)].filter(m => m.index >= from - 1 && m.index < to);
  if (hits.length !== 1) { alert('rc3_anchor', what + ': line matched ' + hits.length + ' times: ' + line.trim().slice(0, 90)); return null; }
  const m = hits[0], eol = m[3], start = m.index + m[1].length, end = start + m[2].length + eol.length;
  return text.slice(0, start) + lines.map(l => l + eol).join('') + text.slice(end);
}

function model() {
  let t = fs.readFileSync(MODEL, 'latin1');                    // re-read right before the write
  if (t.includes(MARK)) { console.log('skip model: already carries', MARK); return; }
  const b0 = bal(t);
  t = swap(t, '\t{cw_factor 1}', ['\t{cw_factor 1}', '\t' + HC,
    '\t;   Japanese sniper men pay 0.8 x the snipers table MP, flat at every level, before card rules (squads too). CP / CW unchanged.',
    '\t;   Was: no such rule (Japanese snipers paid the full table).',
    '\t{class_mp_factor "jap_snipers" {sides "jap"} {classes "snipers"} {factor 0.8} {why "owner 2026-12-06: japan gets a 20% flat mp discount on snipers"}}'],
    'cw_factor'); if (t === null) return;
  // the rifle_grenades block: from its weapon_group line to the next weapon_group line
  const a = t.indexOf('\t{weapon_group "rifle_grenades"'), z = t.indexOf('\t{weapon_group ', a + 10);
  if (a < 0 || z < 0) { alert('rc3_anchor', 'weapon_group rifle_grenades block not found'); return; }
  const OLD = '\t\t\t{cp 0.4 0.4 0.58 0.97 1.44 2.77 3.34 3.93 4.55 5.19}';
  const NEW = '\t\t\t{cp 0.4 0.4 0.58 0.97 1.44 1.93 2.44 2.97 3.52 4.09}';
  const rep = tier => ['\t\t\t' + HF + '. Suggestion 2: L6-L10 CP on the row the tier follows up to L5. Was:', '\t\t\t;' + OLD.trim(), NEW];
  const blk0 = t.slice(a, z);
  const n = blk0.split(OLD).length - 1;
  if (n !== 2) { alert('rc3_anchor', 'rifle_grenades medium / high cp line found ' + n + ' times (want 2)'); return; }
  let blk = blk0.replace(new RegExp('(^|\\n)' + esc(OLD) + '(\\r?\\n)', 'g'), (m, p, eol) => p + rep().join(eol) + eol);
  const LJ = '\t\t\t{cp -1 -1 10 0.97 1.44 1.93 2.44 2.97 3.52 4.09}';
  const blk2 = swap(blk, LJ, ['\t\t\t' + HF + '. Suggestion 3: L3 typing slip. Was:', '\t\t\t;' + LJ.trim(),
    '\t\t\t{cp -1 -1 0.58 0.97 1.44 1.93 2.44 2.97 3.52 4.09}'], 'rifle_grenades low_jap cp'); if (blk2 === null) return;
  t = t.slice(0, a) + blk2 + t.slice(z);
  if (bal(t) !== b0) { alert('rc3_braces', 'model brace balance would change ' + b0 + ' -> ' + bal(t)); return; }
  if (!DRY) fs.writeFileSync(MODEL, t, 'latin1');
  console.log((DRY ? 'would write ' : 'wrote ') + MODEL);
}

function breeds() {
  for (const b of SNIPER_BREEDS) {
    const f = path.join(RES, 'breed', 'mp', 'jap', b + '.set');
    let t = fs.readFileSync(f, 'latin1');                      // re-read right before the write
    if (t.includes(MARK)) { console.log('skip', b, ': already carries', MARK); continue; }
    if (/\{item "tree"/.test(t)) { console.log('left', b, ': already carries a tree'); continue; }
    const b0 = bal(t);
    const t2 = swap(t, '\t\t{item "plant" 3}', ['\t\t{item "plant" 3}', '\t\t' + HC + ' Was: no tree', '\t\t{item "tree"}'], 'breed ' + b);
    if (t2 === null) continue;
    if (bal(t2) !== b0) { alert('rc3_braces', 'breed ' + b + ' brace balance would change'); continue; }
    if (!DRY) fs.writeFileSync(f, t2, 'latin1');
    console.log((DRY ? 'would write ' : 'wrote ') + f);
  }
}

try {
  if (/'/.test(HC + HF)) alert('rc3_apostrophe', 'apostrophe in a dated comment');
  else { model(); breeds(); }
} catch (e) { alert('rc3_crash', String(e && e.stack || e)); }

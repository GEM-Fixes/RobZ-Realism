// rifleclass_model.js - rifle family classing in the price model (RobZ Realism, 2026-12-05, job rifleclass)
//
// Owner, 2026-12-05: "okay implement the rifle pricings. grenadier is a grenader launcher"
// Owner, 2026-12-05 (correction): "johnson light machine gun is an auto rifle"
// What it changes in resource/set/multiplayer/units/price_model.inc (anchored edits, each anchor exactly once):
//   - em3_mark1 (Lee-Enfield with cup discharger), type99rifle_at (Type 99 with Type 2 cup launcher) and
//     type99rifle_he (Type 99 with Type 100 discharger, was in no tier) -> rifle_grenades medium, the tier the
//     existing members follow (owner rule: rifle grenade launcher = medium unless {when_carried})
//   - johnson_m1941_rifle (Johnson LMG) rifles high -> auto_rifle medium (BAR tier; index 3.19 vs BAR 3.05)
//   - sks (no tier) -> new rifles tier "high_fast": rule B factor sqrt(3.16 / 1.052) = 1.7331, no rifle tier
//     within 10 % (high 1.4553 is 16 % lower)
//   - g41b (G43 copy, same timings) -> rifles high; m91_carcano (Carcano M91 long rifle) -> rifles low
// Byte safe: latin1 in and out, each line keeps its own line end, rerun skips (mark "job rifleclass").
// Alerts (console, exit 1, nothing written): ROBZ-ALERT robz_rc_model_anchor, robz_rc_apostrophe, robz_rc_braces,
//   robz_rc_crash. Listed in notes/robz-script-alerts.md.
// Use: node build/rifleclass/rifleclass_model.js [--dry]
'use strict';
const fs = require('fs'), path = require('path');
const FILE = path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0', 'resource', 'set', 'multiplayer', 'units',
  'price_model.inc');
const DRY = process.argv.includes('--dry');
const MARK = 'job rifleclass';
const Q1 = '"okay implement the rifle pricings. grenadier is a grenader launcher"';
const Q2 = '"johnson light machine gun is an auto rifle"';
const HEAD = '; 2026-12-05 ' + MARK + ', owner 2026-12-05: ';
const alert = (name, msg) => { console.log('ROBZ-ALERT robz_' + name + ': ' + msg); process.exitCode = 1; };

function main() {
  let text = fs.readFileSync(FILE, 'latin1');
  if (text.includes(MARK)) { console.log('skip: model already carries', MARK); return; }
  const braces0 = (text.match(/\{/g) || []).length - (text.match(/\}/g) || []).length;
  // one edit = find the exact line (without its end), give back the lines that replace it (same indent, same end)
  const edits = [
    { line: '\t\t\t\t"k98_gewehrgranat"\t; owner rule: rifle grenade launcher = medium unless {when_carried} (stuff rifle/k98_gewehrgranat)',
      keep: 'before', add: [
        '\t\t\t\t' + HEAD + Q1 + '. Rifle grenade launchers that were priced as plain rifles (or not at all) move here.',
        '\t\t\t\t"em3_mark1"\t; job rifleclass: Lee-Enfield No.1 Mk III with cup discharger (stuff rifle/em3_mark1, ammo rifle_grenade). Was rifles medium',
        '\t\t\t\t"type99rifle_at"\t; job rifleclass: Type 99 rifle with Type 2 cup launcher (stuff rifle/type99rifle_at, ammo rifle_grenade_at). Was rifles low',
        '\t\t\t\t"type99rifle_he"\t; job rifleclass: Type 99 rifle with Type 100 discharger (stuff rifle/type99rifle_he, ammo type99_grenade fg). Was in no tier (unpriced)',
      ] },
    { line: '\t\t\t\t"type99rifle_at"\t; [I] sheet rifles low "type 99"', keep: 'drop', add: [
        '\t\t\t\t' + HEAD + Q1 + '. type99rifle_at moved to rifle_grenades medium. Was:',
        '\t\t\t\t;"type99rifle_at"\t; [I] sheet rifles low "type 99"',
      ] },
    { line: '\t\t\t\t"m38_carcano"\t; [I] sheet rifles low "carcanno"', keep: 'before', add: [
        '\t\t\t\t"m91_carcano"\t; 2026-12-05 job rifleclass, owner 2026-12-05: ' + Q1 + '. Carcano M91 long rifle (stuff rifle/m91_carcano, bolt 1.4 s like carcano_m91). Was in no tier',
      ] },
    { line: '\t\t\t\t"em3_mark1"\t; [I] sheet rifles medium "lee enfield"', keep: 'drop', add: [
        '\t\t\t\t' + HEAD + Q1 + '. em3_mark1 (rifle grenade Lee-Enfield) moved to rifle_grenades medium. Was:',
        '\t\t\t\t;"em3_mark1"\t; [I] sheet rifles medium "lee enfield"',
      ] },
    { line: '\t\t\t\t"g41"\t; [I] sheet rifles high "g41"', keep: 'before', add: [
        '\t\t\t\t"g41b"\t; 2026-12-05 job rifleclass, owner 2026-12-05: ' + Q1 + '. G43 copy (stuff rifle/g41b: entity g43, 0.4 s, 10 rounds, same as g43). Was in no tier',
      ] },
    { line: '\t\t\t\t"johnson_m1941_rifle"\t; [I] sheet rifles high "johnson"', keep: 'drop', add: [
        '\t\t\t\t' + HEAD + Q2 + '. The Johnson LMG moved to auto_rifle medium. Was:',
        '\t\t\t\t;"johnson_m1941_rifle"\t; [I] sheet rifles high "johnson"',
      ] },
    { line: '\t\t\t\t"bar_rifle"\t; [I] stuff rifle/bar_rifle (automatic rifle (BAR / FG42 / Johnson LMG)); the only tier of the sheet class',
      keep: 'before', add: [
        '\t\t\t\t"johnson_m1941_rifle"\t; 2026-12-05 job rifleclass, owner 2026-12-05: ' + Q2 + '. Johnson M1941 LMG (stuff rifle/johnson_m1941_rifle, 20 rounds, r(900)): firepower index 3.19 at L4 vs BAR 3.05 (medium) and FG42 5.61 (high) -> medium. Was rifles high',
      ] },
    { line: '\t\t{tier "vet" {label "vet rifles"}', keep: 'after', add: [
        '\t\t{tier "high_fast" {label "high fast semi auto (SKS 0.4 s)"}',
        '\t\t\t' + HEAD + Q1,
        '\t\t\t;   Rule B (priceadvice, as job boltprice): rifles low x factor 1.7331 = sqrt(3.16 / 1.052), rounded to 0.5. sks index 3.16 at L4',
        '\t\t\t;   (0.4 s, 10 rounds, reload 4.5 s). No rifle tier within 10 %: high 1.4553 is 16 % lower, so a new tier. CP = rifles high.',
        '\t\t\t;   Was: sks in no tier (calculator fell back to undetermined = medium). No priced breed carries sks today.',
        '\t\t\t{mp 12 14 15.5 15.5 17.5 19 21 22.5 24.5 26}',
        '\t\t\t{cp 0.4 0.4 0.68 1.09 1.54 2 2.49 2.99 3.51 4.04}',
        '\t\t\t{items',
        '\t\t\t\t"sks"\t; job rifleclass: SKS (stuff rifle/sks, 0.4 s since job boltprice)',
        '\t\t\t}',
        '\t\t}',
      ] },
  ];
  for (const e of edits) for (const a of e.add) if (/'/.test(a)) { alert('rc_apostrophe', 'apostrophe in a new line: ' + a.slice(0, 80)); return; }
  for (const e of edits) {
    const re = new RegExp('(^|\\n)(' + e.line.replace(/[.*+?^${}()|[\]\\]/g, '\\$&') + ')(\\r?\\n)', 'g');
    const hits = [...text.matchAll(re)];
    if (hits.length !== 1) { alert('rc_model_anchor', 'line matched ' + hits.length + ' times: ' + e.line.trim().slice(0, 90)); return; }
    const m = hits[0], eol = m[3], start = m.index + m[1].length, end = start + m[2].length + eol.length;
    const added = e.add.map(a => a + eol).join('');
    let rep;
    if (e.keep === 'drop') rep = added;
    else if (e.keep === 'before') rep = m[2] + eol + added;
    else rep = added + m[2] + eol;               // 'after': new lines go above the anchor line
    text = text.slice(0, start) + rep + text.slice(end);
  }
  const braces1 = (text.match(/\{/g) || []).length - (text.match(/\}/g) || []).length;
  if (braces1 !== braces0) { alert('rc_braces', 'brace balance would change ' + braces0 + ' -> ' + braces1); return; }
  if (!DRY) fs.writeFileSync(FILE, text, 'latin1');
  console.log(DRY ? 'would write' : 'wrote', FILE, edits.length, 'edits');
}
try { main(); } catch (e) { alert('rc_crash', String(e && e.stack || e)); }

// mgcap2_notes.js - RobZ Realism, job mgcap correction round (2026-12-05): note updates
// Owner, 2026-12-05: "no the safat and type 92 keep the same total ammo as the laffetes have but their magazine size
// was to go to 250"
// Usage: node build/mgcap/mgcap2_notes.js <HH:MM> <YYYY-MM-DD>   (reads each file fresh; every anchor must match once;
// stops when the update is already there)
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.resolve(__dirname, '..', '..');
const [STAMP, DAY] = process.argv.slice(2);
if (!/^\d\d:\d\d$/.test(STAMP || '') || !/^\d{4}-\d\d-\d\d$/.test(DAY || '')) {
  process.stderr.write('usage: node mgcap2_notes.js <HH:MM> <YYYY-MM-DD>\n'); process.exit(2);
}
const MARK = 'mgcap2';
const OWNER = '"no the safat and type 92 keep the same total ammo as the laffetes have but their magazine size was to go to 250"';

function edit(rel, pairs) {
  const abs = path.join(ROOT, rel);
  let text = fs.readFileSync(abs, 'latin1');
  if (text.includes(MARK)) { console.log('skip (already there) ' + rel); return; }
  const before = text;
  for (const [from, to] of pairs) {
    const n = text.split(from).length - 1;
    if (n !== 1) throw new Error(rel + ': anchor found ' + n + ' times: ' + from.slice(0, 70));
    text = text.replace(from, () => to);
  }
  for (const l of text.split('\n')) {
    if (before.includes(l)) continue;
    if (l.length > 120 || /[^\x00-\x7f]/.test(l) || /\r/.test(l)) throw new Error(rel + ': new line over 120 / not ASCII / CR: ' + l);
  }
  fs.writeFileSync(abs, Buffer.from(text, 'latin1'));
  console.log('written ' + rel);
}
const wrap = (first, rest, body) => {
  const out = []; let cur = first;
  for (const w of body.split(' ')) {
    if ((cur + ' ' + w).length > 118) { out.push(cur); cur = rest + w; } else cur += (cur === '' || /\s$/.test(cur) ? '' : ' ') + w;
  }
  out.push(cur); return out.join('\n');
};

// ---- CHANGES.md ----------------------------------------------------------------------------------------------------
edit('CHANGES.md', [
  ['## Breda-SAFAT and Type 92 ammunition 250, Breda-SAFAT card price, T-70 prices (2026-12-05, not run)',
   '## Breda-SAFAT and Type 92 magazine 250, Breda-SAFAT card price, T-70 prices (2026-12-05, not run)'],
  ['- Breda-SAFAT 7.7 mm on stand: belt in the gun 1000 -> 50, box 1000 -> 200 (2000 -> 250 rounds). Type 92 HMG\n' +
   '  (type92_stan, type92_stan_mohpa) box 480 -> 220, Type 1 HMG type1_stan 480 -> 220 and type1hmg_stan 1000 -> 220,\n' +
   '  each + a 30-round strip in the gun = 250. Resupply refills gun + box up to the box stock (200 / 220).\n',
   wrap('- ', '  ', 'Correction (' + MARK + ', build/mgcap/mgcap2.js), owner 2026-12-05: ' + OWNER + '. The 250 is the' +
     ' magazine. Breda-SAFAT on stand: belt in the gun 1000 -> 250, box 1000 -> 500, belt change 9 s (was the' +
     ' pattern 5 s). Type 92 HMG (type92_stan, type92_stan_mohpa): magazine 30 -> 250, reload 1.5 -> 9 s, box 480 ->' +
     ' 500. Total 750 each = the MG 34 Lafette (gun 250 + box 400 + 100 AP). Type 1 HMG stands unchanged (30 + 480,' +
     ' 30 + 1000; their weapon keeps 30 and 1.5 s by its own lines). Italian supply cap for the Breda belt 200 -> 250' +
     ' (German MG belt cap); a refill brings gun + box back to 250, as on the Lafettes.') + '\n'],
]);

// ---- BALANCE.md ----------------------------------------------------------------------------------------------------
const T = 'Breda-SAFAT and Type 92 ammunition 250; Breda-SAFAT card 130; T-70 cards + 20 MP';
const T2 = 'Breda-SAFAT and Type 92 magazine 250; Breda-SAFAT card 130; T-70 cards + 20 MP';
edit('BALANCE.md', [
  ['0zzzzzzzC. ' + T + ' (2026-12-05)', '0zzzzzzzC. ' + T2 + ' (2026-12-05)'],
  ['## 0zzzzzzzC. ' + T + '\n', '## 0zzzzzzzC. ' + T2 + '\n'],
  ['Script build/mgcap/mgcap.js (job mgcap). Paths under resource/.\n',
   'Script build/mgcap/mgcap.js (job mgcap). Paths under resource/.\n' +
   wrap('', '', 'Correction the same day (' + MARK + ', build/mgcap/mgcap2.js), owner: ' + OWNER + '. The table shows' +
     ' the state after both; "before" = before job mgcap.') + '\n'],
  ['| bredasafat77_stan (axis_minor)      | belt in the gun + box         | 1000 + 1000 | 50 + 200    |\n' +
   '| type92_stan, type92_stan_mohpa      | strip in the gun + box        | 30 + 480    | 30 + 220    |\n' +
   '| type1_stan (Type 1 on Type 92 legs) | strip in the gun + box        | 30 + 480    | 30 + 220    |\n' +
   '| type1hmg_stan (Type 1 on stand)     | strip in the gun + box        | 30 + 1000   | 30 + 220    |\n',
   '| bredasafat77_stan (axis_minor)      | belt in the gun + box         | 1000 + 1000 | 250 + 500   |\n' +
   '| bredasafat77_stan                   | belt change (s)               | 5 (pattern) | 9           |\n' +
   '| type92_stan, type92_stan_mohpa      | magazine in the gun + box     | 30 + 480    | 250 + 500   |\n' +
   '| type92_stan, type92_stan_mohpa      | reload (s)                    | 1.5         | 9           |\n' +
   '| type1_stan, type1hmg_stan (Type 1)  | strip in the gun + box        | 30 + 480 / 1000 | unchanged |\n' +
   '| Italian ammo boxes (axm inf, art)   | bredasafat_belt {max}         | 200         | 250         |\n'],
  ['- Resupply refills a gun to min(box {max}, box stock of the def) counting gun + box (eSupplyZoneExtender.cpp\n' +
   '  394-401): after a refill the Breda holds 200, the Type 92 / Type 1 220; never more than 250.\n',
   wrap('- ', '  ', 'Total on board 750 = the MG 34 Lafette (mg34_lafette_body.inc:8 gun mg34_mount_optic 250, :20-21' +
     ' box 400 + 100 AP; MG 42 Lafette the same). Resupply refills a gun to min(box {max}, box stock of the def)' +
     ' counting gun + box (eSupplyZoneExtender.cpp 394-401): with the MG belt cap 250 a refill brings the Breda,' +
     ' the Type 92 and the Lafettes back to 250 (one belt), not to 750.') + '\n'],
]);

// ---- notes/robz-open-items.md: answers after the N-425 block ----------------------------------------------------------
{
  const rel = 'notes/robz-open-items.md';
  const abs = path.join(ROOT, rel);
  const text = fs.readFileSync(abs, 'latin1');
  if (text.includes(MARK)) { console.log('skip (already there) ' + rel); }
  else {
    const P = '            ', C = '                  ', t = STAMP + ' ' + DAY;
    const anchor = 'clean. Records: E:/arsenal-tmp/wave23/mgcap.records.md.\n';
    const n = text.split(anchor).length - 1;
    if (n !== 1) throw new Error(rel + ': N-425 end anchor found ' + n + ' times');
    const add = [
      wrap(P + 'N-420 CORRECTED ' + t, C, 'owner 2026-12-05: ' + OWNER + '. Done (' + MARK + ',' +
        ' build/mgcap/mgcap2.js) [T]: Breda-SAFAT stand belt 250 + box 500, belt change 9 s; Type 92 stand' +
        ' magazine 250 + box 500, reload 9 s; total 750 = MG 34 Lafette (gun 250 + 400 + 100 AP). Type 1 HMG' +
        ' stands back to 30 + 480 / 30 + 1000, weapon type1hmg keeps 30 and 1.5 s by explicit lines. Italian' +
        ' bredasafat_belt supply cap 200 -> 250. Prices and T-70 as before. dupcheck, scorecheck --check,' +
        ' pricecheck --check OK. CHANGES and BALANCE 0zzzzzzzC updated.'),
      wrap(P + 'N-421 ANSWERED ' + t, C, 'by the N-420 correction: start is 750, not 250. Left from it as N-426.'),
      wrap(P + 'N-423 ANSWERED ' + t, C, 'by the N-420 correction: the Type 1 HMG stands were not named;' +
        ' type1_stan, type1hmg_stan and type1hmg_stan_fix keep their loads.'),
      wrap(P + 'N-426 OWNER ' + t, C, MARK + ' question [T]: a supply box refills gun + box only to min(box {max},' +
        ' box stock of the def) = 250 with the MG belt cap of 250 (owner "Adjust mg ammo resupplies to 250 max"),' +
        ' so the Breda, the Type 92 and the MG 34 / MG 42 Lafettes all refill to 250, not to 750; even without the' +
        ' cap the box stock 500 is the limit. Pick: keep (same rule as the Lafettes).'),
      wrap(P + 'N-427 TEST ' + t, C, MARK + ' game checks: Breda-SAFAT stand shows 250 loaded + 500 in the box,' +
        ' fires a full 250 belt, belt change about 9 s, refills at an Italian box to 250; Type 92 stand 250 + 500,' +
        ' reload about 9 s; Type 1 HMG stand still 30-round strips, 1.5 s; game.log clean. Records:' +
        ' E:/arsenal-tmp/wave23/mgcap2.records.md.'),
    ].join('\n') + '\n';
    for (const l of add.split('\n')) if (l.length > 120 || /[^\x00-\x7f]/.test(l)) throw new Error('bad line: ' + l);
    const at = text.indexOf(anchor) + anchor.length;
    fs.writeFileSync(abs, Buffer.from(text.slice(0, at) + add + text.slice(at), 'latin1'));
    console.log('written ' + rel);
  }
}

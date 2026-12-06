// mgcap_notes.js - RobZ Realism, job mgcap (2026-12-05): note entries (CHANGES.md, BALANCE.md, robz-open-items.md)
// Owner, 2026-12-05: "Adjust breda safat and type 92 heavy mg to max ammo of 250. Increase breda safat price to
// mg34 stan/laffette price. Check breda saffat abm. Increase t70 prices by 20mp."
// Usage: node build/mgcap/mgcap_notes.js <HH:MM> <topic id>   (reads each file fresh; inserts once; stops when an
// anchor is not found exactly once or the entry is already there)
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.resolve(__dirname, '..', '..');
const [STAMP, TOPIC] = process.argv.slice(2);
if (!/^\d\d:\d\d$/.test(STAMP || '') || !/^0z+[0-9A-Za-z]$/.test(TOPIC || '')) {
  process.stderr.write('usage: node mgcap_notes.js <HH:MM> <topic id>\n'); process.exit(2);
}
const MARK = 'job mgcap';
const OWNER = ['"Adjust breda safat and type 92 heavy mg to max ammo of 250. Increase breda safat price to',
  'mg34 stan/laffette price. Check breda saffat abm. Increase t70 prices by 20mp."'];

function edit(rel, fn) {
  const abs = path.join(ROOT, rel);
  const text = fs.readFileSync(abs, 'latin1');
  if (text.includes(MARK)) { console.log('skip (already there) ' + rel); return; }
  const out = fn(text);
  for (const l of out.split('\n')) {
    if (text.includes(l)) continue;
    if (l.length > 120 || /[^\x00-\x7f]/.test(l) || /\r/.test(l)) throw new Error(rel + ': new line over 120, not ASCII or CR: ' + l);
  }
  fs.writeFileSync(abs, Buffer.from(out, 'latin1'));
  console.log('written ' + rel);
}
const once = (text, anchor, rel) => {
  const n = text.split(anchor).length - 1;
  if (n !== 1) throw new Error(rel + ': anchor found ' + n + ' times: ' + anchor.slice(0, 60));
  return text.indexOf(anchor);
};

// ---- CHANGES.md: new entry before the first "## " heading ---------------------------------------------------------
edit('CHANGES.md', text => {
  const m = /^## /m.exec(text); if (!m) throw new Error('CHANGES.md: no ## heading');
  const block = [
    '## Breda-SAFAT and Type 92 ammunition 250, Breda-SAFAT card price, T-70 prices (2026-12-05, not run)',
    '',
    'Owner 2026-12-05: ' + OWNER[0],
    OWNER[1],
    'Records: E:/arsenal-tmp/wave23/mgcap.records.md. Script build/mgcap/mgcap.js (' + MARK + ', 10 lines in 10 files).',
    'Every figure [T].',
    '- Breda-SAFAT 7.7 mm on stand: belt in the gun 1000 -> 50, box 1000 -> 200 (2000 -> 250 rounds). Type 92 HMG',
    '  (type92_stan, type92_stan_mohpa) box 480 -> 220, Type 1 HMG type1_stan 480 -> 220 and type1hmg_stan 1000 -> 220,',
    '  each + a 30-round strip in the gun = 250. Resupply refills gun + box up to the box stock (200 / 220).',
    '- Breda-SAFAT card (axis_minor, 1944 list) cost and score 75 -> 130 = the ger 1944 MG 34 Lafette card (buy 1).',
    '- T-70 cards + 20 MP, score = cost: rus 1942 280 -> 300, 1943 280 -> 300, 1944-45 230 -> 250, rus_guard',
    '  t70_guard 330 -> 350. Hero cards (stalins_gamble_hero) unchanged.',
    '- "abm" (accuracy_by_motion macros): no tripod or stand machine gun of the mod has one, the Breda-SAFAT neither;',
    '  nothing changed. BALANCE ' + TOPIC + '.',
    '', ''].join('\n');
  return text.slice(0, m.index) + block + text.slice(m.index);
});

// ---- BALANCE.md: index line + section before the first "## 0zzzz" section ----------------------------------------
edit('BALANCE.md', text => {
  const title = 'Breda-SAFAT and Type 92 ammunition 250; Breda-SAFAT card 130; T-70 cards + 20 MP';
  const head = '## Topics (newest first)\n';
  const h = once(text, head, 'BALANCE.md') + head.length;
  text = text.slice(0, h) + TOPIC + '. ' + title + ' (2026-12-05)\n' + text.slice(h);
  const s = /^## 0zzzz/m.exec(text); if (!s) throw new Error('BALANCE.md: no ## 0zzzz section');
  const sec = [
    '## ' + TOPIC + '. ' + title,
    '',
    'Owner 2026-12-05: ' + OWNER[0],
    OWNER[1] + ' Not run in the game [T].',
    'Script build/mgcap/mgcap.js (' + MARK + '). Paths under resource/.',
    '',
    '| unit / card                         | value                         | before      | after       |',
    '|-------------------------------------|-------------------------------|-------------|-------------|',
    '| bredasafat77_stan (axis_minor)      | belt in the gun + box         | 1000 + 1000 | 50 + 200    |',
    '| type92_stan, type92_stan_mohpa      | strip in the gun + box        | 30 + 480    | 30 + 220    |',
    '| type1_stan (Type 1 on Type 92 legs) | strip in the gun + box        | 30 + 480    | 30 + 220    |',
    '| type1hmg_stan (Type 1 on stand)     | strip in the gun + box        | 30 + 1000   | 30 + 220    |',
    '| axis_minor bredasafat77_stan card   | cost = score                  | 75          | 130         |',
    '| rus t70 1942 / 1943                 | cost = score                  | 280         | 300         |',
    '| rus t70 1944-45                     | cost = score                  | 230         | 250         |',
    '| rus_guard t70_guard 1943-45         | cost = score                  | 330         | 350         |',
    '',
    '- MG 34 Lafette card prices (reference): ger 150 (1940-43, 1945), ger 1944 130 (buy 1, x2 195), ger2 140,',
    '  ger_ss 165. The Breda card is on the 1944 list: 130. The MG 34 on stand (mg34_stan) has no card.',
    '- Resupply refills a gun to min(box {max}, box stock of the def) counting gun + box (eSupplyZoneExtender.cpp',
    '  394-401): after a refill the Breda holds 200, the Type 92 / Type 1 220; never more than 250.',
    '- abm: no stand or tripod MG has an accuracy_by_motion macro (MG 34 / MG 42 Lafette, Type 92, Maxim, Vickers,',
    '  M1917, ZB 53, Breda-SAFAT); the Breda already matches them.',
    '', ''].join('\n');
  return text.slice(0, s.index) + sec + text.slice(s.index);
});

// ---- notes/robz-open-items.md: block N-420 .. N-425 before the "Results: to be added here" line --------------------
edit('notes/robz-open-items.md', text => {
  const anchor = '                  Results: to be added here. Not started: armorview gap L-22';
  const at = once(text, anchor, 'robz-open-items.md');
  const t = STAMP + ' 2026-12-05';
  const P = '            ', C = '                  ';
  const wrap = (head, body) => {
    const out = []; let cur = P + head;
    for (const w of body.split(" ")) {
      if ((cur + " " + w).length > 118) { out.push(cur); cur = C + w; } else cur += (cur.endsWith(" ") ? "" : " ") + w;
    }
    out.push(cur); return out;
  };
  const lines = [].concat(
    wrap("N-420 RESULT " + t, "MG ammunition 250, Breda-SAFAT price, T-70 prices (" + MARK + ") [T]. Owner: " +
      OWNER.join(" ") + " build/mgcap/mgcap.js: Breda-SAFAT stand 2000 -> 250 rounds (belt 50 + box 200), Type 92 /" +
      " Type 1 HMG stands 510 / 1030 -> 250 (strip 30 + box 220); Breda card 75 -> 130 (ger 1944 MG 34 Lafette); T-70" +
      " cards 280 / 280 / 230 / 330 -> 300 / 300 / 250 / 350, score = cost. abm: no stand MG has one, nothing changed." +
      " dupcheck, scorecheck --check, pricecheck --check OK. Notes: CHANGES, BALANCE " + TOPIC + "."),
    wrap("N-421 OWNER " + t, "mgcap question [T]: resupply fills gun + box only up to the box stock of the def (engine" +
      " rule), so a refilled Breda holds 200 and a refilled Type 92 220, not 250. Exact 250 both ways needs the gun to" +
      " start empty or the box at 250 (start 300 / 280). Pick: keep (start 250, refill 200 / 220)."),
    wrap("N-422 OWNER " + t, "mgcap question [T]: the Breda-SAFAT weapon (set/stuff/mgun/breda_safat88) has the bipod" +
      " accuracy macro accuracy_mgun (tripods: accuracy_mgun_mount), a short burst table 100 .. 80 (tripods 100 .. 20)" +
      " and the pattern reload 5 s (tripods 9 s). Not changed (owner: abm = the abm macros). Pick: move it to" +
      " accuracy_mgun_mount and the tripod burst table."),
    wrap("N-423 OWNER " + t, "mgcap question [T]: type1hmg_stan_fix (fixed Type 1 HMG on map bunkers, no card) keeps" +
      " 6000 rounds in the box. Pick: keep (map emplacement)."),
    wrap("N-424 OPEN " + t, "mgcap seen, not changed [T]: rus_guard/vehicles_43.set (old format, not included by any" +
      " units_*.set) has t70 280; hero cards stalins_gamble_hero (rus, 4 hero points, T-60 + T-70) and" +
      " static_defence_hero (axis_minor, 10 hero points, with the Breda) unchanged. The Breda model has its close" +
      " sequence commented out (close.anm is in the folder): the stand does not fold when moved. Pick: leave."),
    wrap("N-425 TEST " + t, "mgcap game checks: Breda-SAFAT stand (axis_minor) shows 50 loaded + 200 in the box, fires" +
      " and reloads 50-round belts, refills at an Italian box to 200; Type 92 stand (jap) 30 + 220, refills at a" +
      " Japanese box to 220; buy panel: Breda 130, rus T-70 300 (42, 43) / 250 (44-45), guard T-70 350; game.log" +
      " clean. Records: E:/arsenal-tmp/wave23/mgcap.records.md."));
  return text.slice(0, at) + lines.join('\n') + '\n' + text.slice(at);
});

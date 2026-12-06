// kitsound_notes.js - job kitsound, 2026-12-05: CHANGES.md, BALANCE.md, notes/robz-open-items.md.
// Reads each file fresh, every anchor must match exactly once, LF kept. Re-runnable (skips when done).
'use strict';
const fs = require('fs');
const ROOT = 'E:/RobZ Realism/';
const T = process.argv[2] || '20:00';
function count(s, sub) { let n = 0, i = 0; while ((i = s.indexOf(sub, i)) !== -1) { n++; i += sub.length; } return n; }
function die(m) { console.error('FAIL: ' + m); process.exit(1); }
function edit(rel, mark, edits) {
  const f = ROOT + rel;
  const src = fs.readFileSync(f, 'latin1');
  if (src.includes(mark)) { console.log(rel + ': already done'); return; }
  let out = src;
  for (const [anchor, text, where] of edits) {
    if (count(out, anchor) !== 1) die(rel + ': anchor count ' + count(out, anchor) + ': ' + anchor.slice(0, 60));
    out = out.replace(anchor, () => (where === 'before' ? text + anchor : anchor + text));
  }
  for (const l of out.split('\n')) if (l.length > 120 && !src.includes(l)) die(rel + ': new line > 120: ' + l);
  if (/[^\x00-\x7f]/.test(out.replace(/[^\x00-\x7f]/g, (c) => (src.includes(c) ? '' : c)))) die(rel + ': non-ASCII');
  fs.writeFileSync(f, out, 'latin1');
  console.log(rel + ': written');
}

// ---------------------------------------------------------------- CHANGES.md
const CH = [
  '## Airborne spawner sound corrected; kit items with no entity; Sd.Kfz. 251/10 macros (2026-12-05, not run)',
  '',
  'Script build/kitsound/kitsound.js (job kitsound, rerun safe, --check). No pack, nothing run in game.',
  '- Owner 2026-12-05: "We moved the airborne sound remember?". tank.inc, blocks airborne_spawner,',
  '  airborne_spawner_m1_57mm, airborne_spawner_m8_howitzer: the paradrop loop (flying_sound environment/paradrop,',
  '  untouched) is again the only sound of a drop. Links move, engine, engine_end, exhaust, idle -> new silent',
  '  folder sound/vehicle/silent (folder.set + silent.wav, 0.5 s of zero samples, volume 0, no movement signal).',
  '  Corrects the snowpath entry below, which pointed them at the plain tank engine and track sounds. Not',
  '  commented out: the tank block links move and idle again at spawn, and play_sound takes the first link of a',
  '  name, so removing the lines would bring back the tank idle loop and track clank.',
  '- Owner 2026-12-05: "Replace the kit items with no entity". 12 stuff files named an entity with no def',
  '  (refcheck REF_STUFF_ENTITY_MISSING, now 0): body/bandoliers armor_folgore_mg -> bandoliers (the def that',
  '  shows that model); head/jap_army_helmetN_hatimaki (N = 1, 3 to 11) -> jap_army_helmetN (no helmet with',
  '  headband model exists; the plain helmet of the same number); mortar81.d832.ammo ammo_mortar81_d832 ->',
  '  ammo_mortar81_sm (the 81/82 mm smoke round entity). Worn by: mp jap charger_rifle (helmet1),',
  '  charger_smg (helmet6); the rest and the D-832 round have no user.',
  '- Owner 2026-12-05: "fix issues and build tools as needed". np_sdkfz251_10 has two defs; the btr copy loads.',
  '  Added there the two lines only the car copy had: ("turret_speed_medium35") (turret speed 0.0035) and',
  '  ("ger_1x11_sight_visor1") (main visor vision tank_main_ger_1x11). Car copy kept.',
  '- All [T]. Open items N-285 (N-255, N-256 updated). BALANCE 0zzzzzzk. Records',
  '  E:/arsenal-tmp/wave23/kitsound.records.md.',
  '',
  '',
].join('\n');
const SNOW_LAST = '- All [T]. Open items N-255. BALANCE 0zzzzzz. Records E:/arsenal-tmp/wave23/snowpath.records.md.\n';
const SNOW_FIX = '- Corrected 2026-12-05 (job kitsound, owner: "We moved the airborne sound remember?"): the five airborne\n' +
  '  spawner links now go to the silent folder vehicle/silent, not the tank sounds; see the entry above.\n';
edit('CHANGES.md', '## Airborne spawner sound corrected; kit items', [
  ['## Snow path removed from pather.set; airborne spawner sound paths (2026-12-05, not run)\n', CH, 'before'],
  [SNOW_LAST, SNOW_FIX, 'after'],
]);

// ---------------------------------------------------------------- BALANCE.md
const BIDX = '0zzzzzzk. Airborne drop silent but for the paradrop loop; Sd.Kfz. 251/10 turret speed and sight (2026-12-05)\n';
const BSEC = [
  '## 0zzzzzzk. Airborne drop silent but for the paradrop loop; Sd.Kfz. 251/10 turret speed and sight',
  '',
  'Job kitsound. Script build/kitsound/kitsound.js. Records: E:\\arsenal-tmp\\wave23\\kitsound.records.md. Undo: git.',
  '',
  '| unit / item            | value                      | was                        | now                      |',
  '| ---------------------- | -------------------------- | -------------------------- | ------------------------ |',
  '| airborne spawners (3)  | engine, track, idle sound  | tank sounds (12-05 a.m.)   | silent (vehicle/silent)  |',
  '| airborne spawners (3)  | movement signal of sound   | engine 25, tracks 20       | none (as before 12-05)   |',
  '| Sd.Kfz. 251/10         | turret bone speed          | engine default (no line)   | 0.0035                   |',
  '| Sd.Kfz. 251/10         | main visor vision          | armoredcar.ext default     | tank_main_ger_1x11       |',
  '',
  'Owner 2026-12-05: "We moved the airborne sound remember?" (spawners) and "fix issues and build tools as needed"',
  '(251/10: the loaded btr copy lacked the two macro lines of the ignored car copy, added 2026-11-18). The kit item',
  'fixes ("Replace the kit items with no entity") change only the model shown; protection comes from the stuff',
  'files and is unchanged. Game checks [T]: drop sound; 251/10 turret traverse time and gunsight range.',
  '',
  '',
].join('\n');
edit('BALANCE.md', '0zzzzzzk.', [
  ['## Topics (newest first)\n', BIDX, 'after'],
  ['## 0zzzzzz. Snow path removed', BSEC, 'before'],
]);

// ---------------------------------------------------------------- notes/robz-open-items.md
const I = '                  ';
const N255 = I + 'CORRECTED ' + T + ' 2026-12-05 (job kitsound), owner: "We moved the airborne sound remember?":\n' +
  I + 'part (2) reversed in intent. The five links now go to the new silent folder vehicle/silent; the\n' +
  I + 'paradrop loop is again the only drop sound. See N-285.\n';
const N256 = I + T + ' 2026-12-05 (job kitsound), owner: "fix issues and build tools as needed": 251/10 merged\n' +
  I + '[T]: ("turret_speed_medium35") and ("ger_1x11_sight_visor1") added to the copy that loads\n' +
  I + '(-vehicle/btr/np_sdkfz251_1/np_sdkfz251_10.def); car copy kept. Game check: turret traverse speed\n' +
  I + 'and gunsight of the Sd.Kfz. 251/10.\n';
const N285 = [
  '            N-285 RESULT ' + T + ' 2026-12-05 airborne drop sound + kit items with no entity (job kitsound).',
  I + 'Owner: "We moved the airborne sound remember?", "Replace the kit items with no entity". DONE [T]:',
  I + 'build/kitsound/kitsound.js (rerun safe, --check). (1) tank.inc airborne_spawner, _m1_57mm,',
  I + '_m8_howitzer: move, engine, engine_end, exhaust, idle -> sound/vehicle/silent (new folder.set +',
  I + 'silent.wav, 0.5 s zeros, volume 0, no signal). Engine: play_sound takes the first link of a name',
  I + '(eIA_Generic.cpp:485-503) and is silent for a name with no link; a missing file logs "unknown sound',
  I + 'file" (eDeviceSoundManager.cpp:433-441). The vehicle block calls add_movement_sound (overload here)',
  I + 'before the tank block links move and idle at spawn, so a silent link was needed, commenting out',
  I + 'would let the tank idle loop and track clank play. (2) 12 stuff files: bandoliers -> entity',
  I + 'bandoliers; jap_army_helmetN_hatimaki (1, 3-11) -> jap_army_helmetN; mortar81.d832 ->',
  I + 'ammo_mortar81_sm. refcheck REF_STUFF_ENTITY_MISSING now 0. OPEN: no helmet with headband model',
  I + 'exists (hachimaki_1/_2 are headbands only); my pick keep the plain helmet. Game checks: each drop',
  I + '(plain, M1 57 mm, M8) plays only the paradrop loop to the end; no "unknown sound file" lines;',
  I + 'jap charger rifle and charger smg wear a helmet. Records: E:/arsenal-tmp/wave23/kitsound.records.md.',
  '',
].join('\n');
edit('notes/robz-open-items.md', 'N-285 RESULT', [
  ['"vehicle/engine/1". Records: E:/arsenal-tmp/wave23/snowpath.records.md.\n', N255, 'after'],
  ['and keeps the meant one; pick: yes, one pair at a time. List: logclean.records.md.\n', N256 + N285, 'after'],
]);

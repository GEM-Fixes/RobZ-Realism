// macrofix_notes.js - RobZ Realism, job macrofix (wave23, 2026-12-06): notes for BALANCE.md, CHANGES.md and
// notes/robz-open-items.md. Each file is read fresh right before its write; each anchor must match once.
// Rerun safe: a file that already holds the macrofix marker is skipped. Notes are ASCII, LF, lines <= 120.
// Usage: node build/macrofix/macrofix_notes.js <HH:MM>
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.resolve(__dirname, '..', '..');
const T = process.argv[2] || '00:00';
const ID = '0zzzzzzzE';
const QA = '"Fix all of them as you suggest for the above."';
const QJ = '"Increase rifle grenade weapon accuracy by 20%"';

const BAL_INDEX = `${ID}. Weapon macro outliers: abm rungs, accuracy macros, AA and howitzer aim waits; rifle grenades (2026-12-06)`;
const BAL = `## ${ID}. Weapon macro outliers fixed: abm rungs, accuracy macros, AA and howitzer aim waits; rifle grenades

Owner 2026-12-06 on the macrodev audit: ${QA}
Owner 2026-12-06: ${QJ}.
Script build/macrofix/macrofix.js (job macrofix), 78 edits in 66 files, old lines kept as comments. Records:
E:/arsenal-tmp/wave23/macrofix.records.md. Audit: E:/arsenal-tmp/wave23/macrodev.records.md. Not run in the game [T].

abm (accuracy by motion; lin km/h / by lin / ang deg/s / by ang / disorder s / order s):

| unit / place                         | was                          | now                                  |
|--------------------------------------|------------------------------|--------------------------------------|
| k61_fix 37 mm 61-K                   | abm_field_gun 3/0.2/2/0.4    | abm_zenite 15/0.3/4/0.8/1.2/1.4      |
| k18 17 cm Kanone 18                  | abm_field_gun                | abm_howitzer (cannon.ext 12/0.9)     |
| 120mm_l50 indirect place             | abm_field_gun                | abm_howitzer (cannon.ext 12/0.9)     |
| pg1 boat MG place                    | no block                     | abm_mgun 16/0.5/4/0.8/1.2/2.0 local  |
| Black Prince 76mm_mk4                | abm_medium 8/0.35            | abm_high 9/0.4 (Centurion, A30)      |
| 3ro 90mm, as423 47mm, dodgewc55 37mm,| abm_low 14/0.2/4/0.6/1.2/2   | abm_low_v4 7/0.3/4/0.4/1.0/2.0       |
| willysat, np_willysat doublebazooka  |                              | (define added to properties/car.ext) |

- pg1 also gets (include "/properties/robz/armor.inc") for accuracy_by_motion, as lcvp.def.

Weapons (set/stuff):

| weapon                          | key                  | was                       | now                            |
|---------------------------------|----------------------|---------------------------|--------------------------------|
| smg/orita                       | burst                | short 7 / long 15         | burst_short (as ppsh)          |
| smg/suomi_m31r                  | recoveryTime         | 0.07 (857 rpm)            | r(700) macro line (700 rpm)    |
| smg/danuvia_39m, danuvia_43m,   | accuracy             | distance_1 by hand        | accuracy_smg_low (same values) |
|   suomi_m31, suomi_m31r         |                      |                           |                                |
| rifle/johnson                   | accuracy, zeroing    | accuracy_rifle, none      | accuracy_automatic_rifle,      |
|                                 |                      |                           | sa_zeroing                     |
| rifle/sks                       | accuracy             | accuracy_rifle            | accuracy_automatic_rifle       |
| rifle/em3 (bolt)                | sa_zeroing           | on                        | off                            |
| rifle/de_lisle (bolt)           | accuracy_boost       | on                        | off                            |
| gun/75mm_41m_vet                | accuracy             | accuracy_medium           | accuracy_high_210m             |
| gun/37mm_bofors                 | accuracy             | accuracy_zenite_medium    | accuracy_minimum               |
| gun/25mm_1934                   | SpreadTolerance      | none                      | 0.4                            |
| gun/37mm_l40, 47mm_m47_32       | ZeroingAccuracy,     | none, 0.5                 | 0.9 0.8 0.5 0.4, 0.4           |
|   (and child 47mm_m47_40)       | RelaxationTime       |                           |                                |
| mgun/maxim, maxim_inv           | accuracy             | accuracy_mgun             | accuracy_mgun_mount            |
| mgun/breda_safat88              | accuracy, burst      | accuracy_mgun,            | accuracy_mgun_mount,           |
|                                 |                      | 100 97 94 91 88 85 80     | 100 97.5 95 92.5 90 85 80 70   |
|                                 |                      |                           | 60 40 20 (MG 34 tripod table)  |
| 22 direct-fire howitzers (*_2,  | RelaxationTime       | 1 (range_grazing_howitzer)| 0.0001 (as the other 14)       |
|   150mm_type38, vet copies)     |                      |                           |                                |
| gun/20mm_m35, 20mm_s18_100,     | RelaxationTime       | 1 (range_zenite / _long)  | 0 (as the other AA guns)       |
|   20mm_fka_wz, 37mm_flak43      |                      |                           |                                |
|   (and 37mm_flak_36),           |                      |                           |                                |
|   40mm_bofors_36m,              |                      |                           |                                |
|   12mm_vickers50                |                      |                           |                                |
| gun/20mm_breda_m35,             | AimingTolerance      | 20, 10, 3                 | 0.1 (pattern gun, AA class)    |
|   20mm_fka_wz, 40mm_bofors_36m  |                      |                           |                                |
| gun/128mm_l61, 128mm_pak44      | ZeroingAccuracy      | 0.7 0.4 by hand           | 0.8 0.7 0.5 0.4 (range_maximum)|
| gun/76mm_m43                    | ZeroingAccuracy      | 0.90 0.85 by hand         | 0.85 0.7 0.6 0.5 (range_light_ |
|                                 |                      |                           | howitzer)                      |
| bazooka/doublebazooka.weapon    | spreading            | 0.5                       | 4 (rpg_weapon.pattern)         |

Rifle grenades: "20 % more accurate" is read as spread radius / 1.2 (the owner can correct the reading). No
radiusTable in their chain, so the {spreading N} value is the radius (base radius = distance / reach x N).

| weapon (stuff/rifle)  | fire              | spreading was     | now                   |
|-----------------------|-------------------|-------------------|-----------------------|
| k98_gewehrgranat      | HE (base)         | 10                | 8.333                 |
| k98_gewehrgranat      | ap / ap2 / ap3    | 4 / 5.5 / 5.5     | 3.333 / 4.583 / 4.583 |
| garand_grenade        | HE (base) / ap    | 9 / 7             | 7.5 / 5.833           |
| em3_mark1             | HE                | 7                 | 5.833                 |
| type99rifle_at        | AT                | 5.5               | 4.583                 |
| type99rifle_he        | HE                | 9                 | 7.5                   |

Left as they were (open items N-462, N-463): ds, browning_m19, zb53 (stand and vehicle or carried use), sg_43,
breda_37, hotchkiss1914, fiat_65 / fiat_14 (carried form or vehicle use), mg151 and 23mm_vya AimingTolerance 40
(aircraft guns), buzogany, and the audit rows outside this job.

`;

const CH = `## Weapon macro outliers fixed; rifle grenades 20 % tighter (2026-12-06, not run)

Owner 2026-12-06 on the macrodev audit: ${QA}
Owner 2026-12-06: ${QJ}.
Script build/macrofix/macrofix.js (job macrofix), 66 files. Records: E:/arsenal-tmp/wave23/macrofix.records.md.
- abm: k61_fix zenite, k18 and 120mm_l50 howitzer, pg1 MG abm_mgun (+ armor.inc include), Black Prince abm_high,
  five car guns abm_low_v4 (define added to car.ext).
- Weapon outliers: orita burst_short, suomi_m31r 700 rpm, 4 SMGs accuracy_smg_low (form only), johnson and sks
  automatic rifle accuracy, em3 and de_lisle zeroing off, 75mm_41m_vet, 37mm_bofors, 25mm_1934, 37mm_l40, 47mm_m47_32.
- maxim, maxim_inv, breda_safat88 on accuracy_mgun_mount (Breda also the tripod burst table).
- 22 direct-fire howitzers RelaxationTime 0.0001; 6 AA guns RelaxationTime 0; breda_m35, fka_wz, bofors_36m
  AimingTolerance 0.1; 128 mm pair and 76mm_m43 zeroing by the range_ macro; doublebazooka spreading 4.
- Rifle grenades (5 launchers): every spreading / 1.2. BALANCE ${ID}.

`;

const OI = [
  `            N-460 RESULT ${T} 2026-12-06 macrofix done [T], owner 2026-12-06 on the macrodev audit:`,
  `                  ${QA}`,
  `                  build/macrofix/macrofix.js, 78 edits in 66 files, old lines kept as comments: abm k61_fix zenite,`,
  `                  k18 and 120mm_l50 howitzer, pg1 abm_mgun (+ armor.inc include), Black Prince abm_high, five car`,
  `                  guns abm_low_v4 (define added to car.ext); 15 weapon outliers S1-S3 R1-R4 G1-G6; maxim, maxim_inv,`,
  `                  breda_safat88 on accuracy_mgun_mount (Breda MG 34 tripod burst table); 22 direct-fire howitzers`,
  `                  RelaxationTime 0.0001; AA 20mm_m35, 20mm_s18_100, 20mm_fka_wz, 37mm_flak43, 40mm_bofors_36m,`,
  `                  12mm_vickers50 RelaxationTime 0 (37mm_m1a2 already had 0); breda_m35, fka_wz, bofors_36m`,
  `                  AimingTolerance 0.1; 128mm_l61, 128mm_pak44, 76mm_m43 hand zeroing off; doublebazooka spreading`,
  `                  4. Checks: dupcheck OK, sdllint 0 new findings, refcheck 0 new findings, rerun changes nothing.`,
  `                  BALANCE ${ID}. Records: E:/arsenal-tmp/wave23/macrofix.records.md.`,
  `            N-461 RESULT ${T} 2026-12-06 macrofix J [T], owner 2026-12-06:`,
  `                  ${QJ}. Read as spread radius / 1.2,`,
  `                  in every fire mode of the 5 launchers (k98_gewehrgranat 10 / 4 / 5.5 / 5.5,`,
  `                  garand_grenade 9 / 7, em3_mark1 7, type99rifle_at 5.5, type99rifle_he 9). Pick: keep the reading.`,
  `            N-462 OWNER ${T} 2026-12-06 macrofix question [V data]: stand MGs whose weapon file is shared with`,
  `                  vehicles stay on accuracy_mgun: degtyarev_stan(+_fix) use ds (gaz67b, m72, pg1 too), browning_stan`,
  `                  (+_fix) use browning_m19 (40+ tanks, cars), zb53_stan uses zb53 (marder_3h, pzkpfw38t_b,`,
  `                  tacam_r2). ds_mount and browning_m19_mount exist (mount accuracy, reload 9 not 12, own burst`,
  `                  table); zb53 has no _mount. Pick: point the stands at the _mount files and add a zb53_mount.`,
  `            N-463 FOUND ${T} 2026-12-06 macrofix seen, not changed: sg_43, breda_37, hotchkiss1914 (+t, t_pol) and`,
  `                  fiat_65 are the carried form (inventory item, no stand unit uses them; sg_43_mount exists);`,
  `                  fiat_14 is the Lancia 1ZM vehicle MG; mg151 and 23mm_vya keep AimingTolerance 40 (aircraft guns,`,
  `                  strafing); pg1_single has the same missing MG abm block as pg1; buzogany spreading 3.7. Audit rows`,
  `                  outside this job: suomi burst, mkb42, boyes, type44_carbine, vsg, fg42_sc; guns without`,
  `                  range_zenite (20mm_solothurn, 30mm_mk103x2); two-macro files (75mm_m75_18, _27); no-pattern guns`,
  `                  (37mm_hori, 37mm_m5); dead keys (spreading beside a table, PrepareTime on guns, boost before`,
  `                  sa_zeroing). Pick: leave for a cleanup pass.`,
  `            N-464 TEST ${T} 2026-12-06 macrofix game checks: k61_fix fires at a plane while the gun turns (zenite`,
  `                  penalty), k18 and 120mm_l50 load and fire indirect, pg1 boat MG fires while moving (no log error on`,
  `                  accuracy_by_motion), a maxim stand and the Breda-SAFAT stand fire tight bursts, a direct-fire`,
  `                  howitzer (105mm_l31_2 Wespe) fires at once after aiming, a rifle grenade lands tighter; game.log`,
  `                  clean. Records: E:/arsenal-tmp/wave23/macrofix.records.md.`,
];

function rw(rel, fn) {
  const abs = path.join(ROOT, rel);
  const t = fs.readFileSync(abs, 'latin1');
  if (t.includes('macrofix')) { console.log(`skip (done) ${rel}`); return; }
  const n = fn(t);
  for (const l of n.split('\n')) if (l.length > 120 && !t.includes(l)) console.log(`WARN long line ${rel}: ${l.slice(0, 60)}`);
  if (/[^\x00-\x7f]/.test(n.replace(t, ''))) throw new Error(`${rel}: non-ASCII`);
  if (process.argv.includes('--dry')) { console.log(`dry ${rel}`); return; }
  fs.writeFileSync(abs, n, 'latin1'); console.log(`wrote ${rel}`);
}
function once(t, re, rel) { const m = t.match(new RegExp(re.source, 'gm')); if (!m || m.length !== 1) throw new Error(`${rel}: anchor ${re} x${m ? m.length : 0}`); }

rw('BALANCE.md', t => {
  once(t, /^## Topics \(newest first\)$/, 'BALANCE.md'); once(t, /^## 0zzzzzzzD\. /, 'BALANCE.md');
  if (/^(## )?0zzzzzzzE\./m.test(t)) throw new Error('BALANCE.md: id 0zzzzzzzE already used');
  return t.replace(/^## Topics \(newest first\)\n/m, m => m + BAL_INDEX + '\n')
    .replace(/^## 0zzzzzzzD\. /m, m => BAL + m)
    .replace(/^Last updated: .*$/m, 'Last updated: 2026-12-06');
});
rw('CHANGES.md', t => {
  const i = t.search(/^## /m); if (i < 0) throw new Error('CHANGES.md: no ## heading');
  return (t.slice(0, i) + CH + t.slice(i)).replace(/^Last updated: .*$/m, 'Last updated: 2026-12-06');
});
rw('notes/robz-open-items.md', t => {
  const re = /^ {18}Results: to be added here\. Not started: armorview gap L-22/m;
  once(t, re, 'robz-open-items.md');
  return t.replace(re, m => OI.join('\n') + '\n' + m);
});

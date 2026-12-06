// standmount_notes.js - RobZ Realism, job standmount (wave23, 2026-12-06): notes for BALANCE.md, CHANGES.md and
// notes/robz-open-items.md. Each file is read fresh right before its write; each anchor must match once.
// Rerun safe: a file that already holds the standmount marker is skipped. Notes are ASCII, LF, lines <= 120.
// Usage: node build/standmount/standmount_notes.js <HH:MM> [--dry]
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = path.resolve(__dirname, '..', '..');
const T = process.argv[2] || '00:00';
const ID = '0zzzzzzzF';
const Q = '"Yes, mount versions"';
const ASK = '"DS, M1919 and ZB 53 stands onto their own mount versions\n' +
  '(mount accuracy, 9 s reload)? and fix the second PG-1 boat in the same batch"';

const BAL_INDEX = `${ID}. Stand MGs on their mount weapons: DS-39, M1919, ZB 53; second PG-1 boat MG abm (2026-12-06)`;
const BAL = `## ${ID}. Stand MGs on their mount weapons: DS-39, M1919, ZB 53; second PG-1 boat MG abm

Owner 2026-12-06, on the question ${ASK}: ${Q}.
Script build/standmount/standmount.js (job standmount), 19 edits in 11 files and one new weapon file, old lines kept
as comments. Records: E:/arsenal-tmp/wave23/standmount.records.md. Not run in the game [T].

The stand units now fire the mount version of their MG; the vehicles keep the base weapon file.

| stand unit (entity/-vehicle/)       | weapon was     | now                 | reload s | accuracy macro            |
|-------------------------------------|----------------|---------------------|----------|---------------------------|
| cannon/degtyarev_stan (+ _fix)      | ds             | ds_mount            | 12 -> 9  | mgun -> mgun_mount        |
| cannon/browning_stan (+ _fix)       | browning_m19   | browning_m19_mount  | 12 -> 9  | mgun -> mgun_mount        |
| mg_tripods/zb53_stan                | zb53           | zb53_mount (new)    | 8 -> 9   | mgun -> mgun_mount        |

| weapon             | burst table was                              | now                                     |
|--------------------|----------------------------------------------|-----------------------------------------|
| ds_mount           | 100 97.5 95 92.5 90 85 80 70 50 30 10        | 100 97.5 95 92.5 90 85 80 70 60 40 20   |
| browning_m19_mount | 100 97 94 91 88 85 82 75 70 50 30 10         | 100 97 94 91 88 85 82 75 70 60 40 20    |
| zb53_mount         | 100 96.5 93 89.5 86 80 70 55 40 25           | 100 96.5 93 89.5 86 82.5 79 70 60 40 20 |

- Range: the DS and M1919 stands go from 130 (LMG class of mgun.pattern) to 150, the mounted MG class that
  ds_mount and browning_m19_mount already set (as the maxim, sg_43_mount and zb53 stands). zb53 was 150 already.
- Unchanged: ammo item, belt (ds 250, browning_m19 250, zb53 100), damage, rate of fire, model, sounds, the box
  ammunition of each stand (total ammo the same).
- Mission files that saved the old weapon by name on a placed stand (the saved name wins on load): 3v3_malmedy
  01.mi (one browning_stan) and 8v8_mogilev 0.mi (three degtyarev_stan_fix) renamed the same way.
- zb53_mount also added to the jam model script (human_jam_models.inc), the weapon name text ("TK vz. 37
  mounted") and the range scale rules members list.
- pg1_single (single-player copy of the PG-1 boat): the pg1.def fix of ${'0zzzzzzzE'}: (include
  "/properties/robz/armor.inc"), local abm_mgun 16/0.5/4/0.8/1.2/2.0, ("abm_mgun") on the MG place.

`;

const CH = `## Stand MGs on their mount weapons; second PG-1 boat MG abm (2026-12-06, not run)

Owner 2026-12-06, on the question ${ASK}: ${Q}.
Script build/standmount/standmount.js (job standmount). Records: E:/arsenal-tmp/wave23/standmount.records.md.
- degtyarev_stan (+_fix) on ds_mount, browning_stan (+_fix) on browning_m19_mount, zb53_stan on the new
  zb53_mount: mount accuracy, 9 s reload, tripod burst table; DS and M1919 stands range 130 -> 150.
  Vehicles keep ds, browning_m19, zb53. Placed stands in 3v3_malmedy and 8v8_mogilev renamed too.
- zb53_mount in the jam model script, the weapon text and the range scale rules.
- pg1_single gets the pg1 MG abm fix (armor.inc include, local abm_mgun). BALANCE ${ID}.

`;

const OI = [
  `            N-462 CLOSED ${T} 2026-12-06 standmount, owner 2026-12-06: ${Q}. degtyarev_stan (+_fix) ->`,
  `                  ds_mount, browning_stan (+_fix) -> browning_m19_mount, zb53_stan -> zb53_mount (new, from zb53).`,
  `                  Vehicles keep ds / browning_m19 / zb53. Result N-470.`,
  `            N-463 UPDATE ${T} 2026-12-06 standmount: pg1_single done as pg1 (armor.inc include, local abm_mgun`,
  `                  16/0.5/4/0.8/1.2/2.0, ("abm_mgun") on the MG place). The file came from build/singleonly/`,
  `                  vehicles.js (now --legacy only); a legacy rerun would drop the fix. The rest of N-463 stays open.`,
  `            N-470 RESULT ${T} 2026-12-06 standmount done [T]: build/standmount/standmount.js, 19 edits in 11 files`,
  `                  + new set/stuff/mgun/zb53_mount (from zb53: reload 8 -> 9, tripod burst table, accuracy_mgun_mount).`,
  `                  Stands: ds -> ds_mount, browning_m19 -> browning_m19_mount (reload 12 -> 9, burst tail 50 30 10`,
  `                  -> 60 40 20, accuracy_mgun_mount). Ammo, belts, damage, rate of fire, box loads unchanged. Saved`,
  `                  stand weapons renamed in 3v3_malmedy 01.mi (1) and 8v8_mogilev 0.mi (3). zb53_mount added to`,
  `                  human_jam_models.inc, desc mgun.inc text, range_scale.rules.inc. No price row needed (the price`,
  `                  model lists no mgun items). Checks: dupcheck OK, sdllint 3 findings (all old), refcheck --scope mod`,
  `                  188 (none new), pricecheck and scorecheck OK, rangescale check 0, rerun changes nothing.`,
  `                  BALANCE ${ID}. Records: E:/arsenal-tmp/wave23/standmount.records.md.`,
  `            N-471 OWNER ${T} 2026-12-06 standmount question [V data]: the DS and M1919 stands now reach 150, not`,
  `                  130: ds_mount and browning_m19_mount set {range 150 150}, the mounted MG class of the range`,
  `                  rules (maxim, sg_43_mount, zb53 stands are 150 too). Pick: keep 150.`,
  `            N-472 FOUND ${T} 2026-12-06 standmount [V]: human_jam_models.inc was out of date before this job`,
  `                  (jam-models-gen.js --check: type99rifle_he and uber_browning missing). zb53_mount was added by`,
  `                  hand where the generator puts it. Pick: rerun the generator in a later job (its output also`,
  `                  drops the hand comments).`,
  `            N-473 TEST ${T} 2026-12-06 standmount game checks: a degtyarev_stan, a browning_stan and a zb53_stan`,
  `                  fire tight bursts and reload in 9 s; the weapon name shows (zb53_stan: "TK vz. 37 mounted");`,
  `                  the placed stands on 3v3_malmedy and 8v8_mogilev carry the mount weapon; a tank with`,
  `                  browning_m19 and a Pz 38(t) with zb53 still reload in 12 / 8 s; pg1_single boat MG fires while`,
  `                  moving with no log error on accuracy_by_motion; game.log clean.`,
];

function rw(rel, fn) {
  const abs = path.join(ROOT, rel);
  const t = fs.readFileSync(abs, 'latin1');
  if (t.includes('standmount')) { console.log(`skip (done) ${rel}`); return; }
  const n = fn(t);
  for (const l of n.split('\n')) if (l.length > 120 && !t.includes(l)) throw new Error(`long line ${rel}: ${l.slice(0, 60)}`);
  if (/[^\x00-\x7f]/.test(n.replace(t, ''))) throw new Error(`${rel}: non-ASCII`);
  if (process.argv.includes('--dry')) { console.log(`dry ${rel}`); return; }
  fs.writeFileSync(abs, n, 'latin1'); console.log(`wrote ${rel}`);
}
function once(t, re, rel) { const m = t.match(new RegExp(re.source, 'gm')); if (!m || m.length !== 1) throw new Error(`${rel}: anchor ${re} x${m ? m.length : 0}`); }

rw('BALANCE.md', t => {
  once(t, /^## Topics \(newest first\)$/, 'BALANCE.md'); once(t, /^## 0zzzzzzzE\. /, 'BALANCE.md');
  if (/^(## )?0zzzzzzzF\./m.test(t)) throw new Error('BALANCE.md: id 0zzzzzzzF already used');
  const first = t.search(/^## 0zzzz/m);
  const t2 = t.slice(0, first) + BAL + t.slice(first);
  return t2.replace(/^## Topics \(newest first\)\n/m, m => m + BAL_INDEX + '\n')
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

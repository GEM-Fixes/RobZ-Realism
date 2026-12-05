// weapon.js - RobZ weapon / ammunition files for the weapons that exist only in the single-player missions and had
// no RobZ weapon (RobZ Realism, 2026-12-05, job spinplace). Rules: notes/robz-single-only-guidelines.md part 11.
//
// Owner 2026-12-05: "Single only weapon performance you can look up". Real figures [H] from the sources named in
// each file, put on the RobZ scales the same-class RobZ weapons use (no raw numbers from another game):
//   88mm_flak41   direct AT / AA gun: penetration table = real 0 deg mm at 100 / 500 / 1000 / 1500 / 2000 m set at
//                 game 20 / 100 / 170 / 215 / 250 (the KwK 36 and KwK 43 files read that way), range 250 as the
//                 other 1000 m/s 8.8 cm guns, rate of fire scaled by the flak37 ratio
//   120mm_l50     twin naval mount, howitzer group made direct (as 114mm_bl45): range = real max / 30, held at the
//                 114mm_bl45 sky-box cap 600; speed 0.33 x real MV; gravity fitted to reach the range at 45 deg
//   bullet120.l50.fg.ammo  its HE shell: fg_medium value = 4.64 + 0.79 x filler kg (notes/robz-filler-audit-guns-large.md)
// Files are mod files: the two guns at their base paths (read before the pak copy), the shell a new file.
// Run: node weapon.js [--check]   a second run changes nothing; --check writes nothing, exit 1 if work is left
'use strict';
const fs = require('fs'), path = require('path');
const L = require('./lib');

const OWNER = '2026-12-05 owner: "Single only weapon performance you can look up"';
const CRLF = s => s.replace(/\r?\n/g, '\r\n');
let problems = 0; const changed = [];
const alert = (n, m) => { console.log('ROBZ-ALERT robz_' + n + ': ' + m); problems++; };

const fit45 = (v, r) => +(v * v / (9.82 * r)).toFixed(5);

// ---- the figures ------------------------------------------------------------------------------------------------
// Flak 41, Pzgr Patr 39/1 Flak 41: 9.4 kg, 980 m/s; 0 deg mm 100 m 212, 400 m 200, 800 m 185, 1200 m 171,
// 1600 m 158, 2000 m 146 [H wwiitanks.co.uk FORM-Gun_Data I=155]; 20-25 rounds per minute, MV 1000 m/s [H Wikipedia
// "8.8 cm Flak 18/36/37/41"]. 500 / 1000 / 1500 m read on straight lines between those points [I].
const pen = (a, b, x0, x1, x) => Math.round(a + (b - a) * (x - x0) / (x1 - x0));
const F41 = { at20: 212, at100: pen(200, 185, 400, 800, 500), at170: pen(185, 171, 800, 1200, 1000),
  at215: pen(171, 158, 1200, 1600, 1500), at250: 146 };
const F41_RELOAD = +(9.5 * (60 / 22.5) / (60 / 17.5)).toFixed(1);   // flak37 9.5 s at 15-20 rpm -> 20-25 rpm
// 12 cm L/50 (Bofors M1924 class): HE 24 kg, 3.83 kg TNT, 900 m/s, 10 rpm, 19,500 m at 30 deg [H navweaps.com
// WNSweden_47-50_m1924]; the 45 deg range is not given, 19.5 km is used [E].
const L50 = { mv: 900, rangeReal: 19500, rpm: 10, filler: 3.83, proj: 24, charge: 8.8 };
const L50_RANGE = 600;                                   // 19500 / 30 = 650, held at the 114mm_bl45 sky-box cap [E]
const L50_SPEED = +(0.33 * L50.mv).toFixed(2);
const L50_RELOAD = +((60 / L50.rpm) * (14 / 15)).toFixed(1); // 114mm_bl45: 14 s for the real 15 s (4 rpm) of the BL 4.5 in
const L50_FG = +(4.64 + 0.79 * L50.filler).toFixed(1);

const head = (name, what) => [
  '; ==============================================================================================================',
  '; ' + name + ' - ' + what,
  '; ' + OWNER + ': real figures [H], RobZ scales of the same-class RobZ weapons.',
  '; Built by build/singleonly/weapon.js (rules: notes/robz-single-only-guidelines.md part 11). Not run in the game [T].',
  '; ==============================================================================================================', ''];

const FILES = {
  'resource/set/stuff/gun/88mm_flak41': [...head('88mm_flak41', '8.8 cm Flak 41 (L/74), a mod file at the base path; was {from "88mm_flak18"}'),
    '; Real [H]: Pzgr Patr 39/1 Flak 41 9.4 kg at 980 m/s, 0 deg 212 mm at 100 m, 200 at 400, 185 at 800, 171 at 1200,',
    ';   158 at 1600, 146 at 2000 m (wwiitanks.co.uk gun data I=155); Sprgr Flak 41 9.4 kg, 0.87 kg filler, 980 m/s',
    ';   (same); 20-25 rounds per minute (Wikipedia 8.8 cm Flak 18/36/37/41).',
    '; RobZ: table at game 20/100/170/215/250 = real 100/500/1000/1500/2000 m (as 88mm_kwk36 and 88mm_kwk43) [I];',
    ';   range 250 as the 1000 m/s 8.8 cm guns; reload ' + F41_RELOAD + ' s = flak37 9.5 s x (its 17.5 / 22.5 rpm) [E].',
    ';   No own Flak 41 cartridge in the mod: it fires the nearest mod rounds, the L/71 ones (bullet88 gerl) [E].',
    '{from "pattern gun"\t\t; "flak41"',
    '\t{filling "bullet88 gerl"}',
    '\t{fireSound "gun/85to100_cal/88mm_flak41"}',
    '\t{reloadSound "gun_r04"}',
    '\t{rechargeTime ' + F41_RELOAD + '}',
    '\t("range_maximum")',
    '',
    '\t{range 250 250}',
    '\t("speed_all" speed(980) apcr(980) fg(980) heat(600))',
    '\t("caliber_large")',
    '\t{projectileDamage ' + F41.at20 + '}',
    '\t("damage_215" at20(' + F41.at20 + ') at100(' + F41.at100 + ') at170(' + F41.at170 + ') at215(' + F41.at215 + ') at250(' + F41.at250 + ') max(250))',
    '\t{parameters "apcbc"',
    '\t\t("damage_215" at20(' + F41.at20 + ') at100(' + F41.at100 + ') at170(' + F41.at170 + ') at215(' + F41.at215 + ') at250(' + F41.at250 + ') max(250))',
    '\t}',
    '\t{parameters "fg"',
    '\t\t{range 230 230}',
    '\t}',
    '\t("accuracy_maximum_230m_vet")',
    '}', ''],
  'resource/set/stuff/gun/120mm_l50': [...head('120mm_l50', 'twin 12 cm L/50 naval mount, a mod file at the base path; was speed 550, range 300 450, gravity 4'),
    '; Real [H]: 12 cm L/50 Bofors M1924 class, HE 24 kg with 3.83 kg TNT at 900 m/s, 10 rounds per minute, 19,500 m at',
    ';   30 deg (navweaps.com WNSweden_47-50_m1924). The base files do not name the gun [I].',
    '; RobZ: howitzer group made direct (as 114mm_bl45): range 19500 / 30 = 650 held at the 114mm_bl45 sky-box cap ' + L50_RANGE + ' [E];',
    ';   speed 0.33 x 900 = ' + L50_SPEED + '; gravity fitted: range reached at 45 deg (9.82); reload ' + L50_RELOAD + ' s = 6 s real x 14/15',
    ';   (114mm_bl45 ratio) [E]. 2 rounds per fill: twin mount, as the base file.',
    '{from "pattern gun_art"\t\t; twin 12 cm L/50',
    '\t{filling "bullet120 l50" 2}',
    '\t{fireSound "gun/howitzer/203mm"}',
    '\t{reloadSound "tankgun_r04"}',
    '\t("range_medium_howitzer")',
    '\t("caliber_maximum")',
    '\t{recoveryTime ' + L50_RELOAD + '}',
    '\t{rechargeTime ' + L50_RELOAD + '}',
    '\t{aimtype direct}',
    '\t{range ' + L50_RANGE + ' ' + L50_RANGE + '}',
    '\t{speed ' + L50_SPEED + '}\t; speed 0.33 x real MV ' + L50.mv + ' m/s',
    '\t{gravity ' + fit45(L50_SPEED, L50_RANGE) + '}\t; fitted: range ' + L50_RANGE + ' m reached at 45 deg (9.82)',
    '}', ''],
  'resource/set/stuff/shell/bullet120.l50.fg.ammo': [...head('bullet120.l50.fg.ammo', 'HE shell of the 12 cm L/50 (120mm_l50), new mod file'),
    '; Real [H]: 24 kg projectile, 3.83 kg TNT, 8.8 kg charge (navweaps.com WNSweden_47-50_m1924).',
    '; RobZ: fg_medium ' + L50_FG + ' = 4.64 + 0.79 x 3.83 (notes/robz-filler-audit-guns-large.md); mass = projectile + charge',
    ';   + case about 8 kg [E]; tags, size, trace and entity as bullet120.jap.fg.ammo.',
    '{from "pattern fg"',
    '\t{tag "big" "size_big" "shell_verybig"}',
    '\t{inventory',
    '\t\t{size 5 1}',
    '\t}',
    '\t{mass ' + (L50.proj + L50.charge + 8).toFixed(1) + '}',
    '\t("fg_medium" args ' + L50_FG + ')',
    '\t{entity "shell_fg_120"}',
    '\t{trace',
    '\t\t{view "/texture/fx/trace"',
    '\t\t\t{Light 0}',
    '\t\t\t{ScaleY 0}',
    '\t\t}',
    '\t\t{length 0}',
    '\t}',
    '}', ''],
};

for (const [k, lines] of Object.entries(FILES)) {
  const text = CRLF(lines.join('\n'));
  if (/'/.test(text)) { alert('wp_apostrophe', k); continue; }
  if (text.split('\r\n').some(s => /[^\x09\x20-\x7e]/.test(s))) { alert('wp_ascii', k); continue; }
  const b = L.braces(text); if (b.end !== 0 || b.min < 0) { alert('wp_braces', k); continue; }
  const f = L.MOD + '/' + k;
  if (fs.existsSync(f)) {
    const old = fs.readFileSync(f, 'latin1');
    if (old === text) continue;
    if (!old.includes(OWNER)) { alert('wp_is_robz', k + ' is already a RobZ file without the weapon.js mark: left'); continue; }
  }
  changed.push(k);
  if (!L.CHECK) { fs.mkdirSync(path.dirname(f), { recursive: true }); fs.writeFileSync(f, text, 'latin1'); }
}
console.log(JSON.stringify({ flak41: F41, flak41Reload: F41_RELOAD, l50: { range: L50_RANGE, speed: L50_SPEED, gravity: fit45(L50_SPEED, L50_RANGE), reload: L50_RELOAD, fg: L50_FG } }));
console.log('files ' + (L.CHECK ? 'to change' : 'changed') + ': ' + changed.length + (changed.length ? '\n  ' + changed.join('\n  ') : ''));
process.exit(problems || (L.CHECK && changed.length) ? 1 : 0);

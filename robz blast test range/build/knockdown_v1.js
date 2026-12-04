// ============================================================================================================
// knockdown_v1.js: knock down from blast for soldiers, RobZ blast test range only (2026-12-03)
//   Owner (2026-12-03): "Integrate the knock down chance from blast we factored in. It can become a universal knock
//   down, specific or both. Also see if percentage of variable health current health vs max can be used to cause
//   knock down."
//   node knockdown_v1.js          -> dry run: checks the anchors, prints what it would change, writes nothing
//   node knockdown_v1.js --write  -> patches resource/set/interaction_entity/human.inc of this sub-mod
//   latin1 in and out, CRLF kept, every anchor must match exactly once or the script refuses; a second run finds its
//   marker and changes nothing.
// Build order: post.js, canister_test.js, fuze_test.js, gridgen.js --write, fbuild.js, canister_v2.js, lane76.js,
//   shrapnel_v2.js, shrapnel_v3.js, then this script (it only adds to the F-long handler fbuild.js wrote).
// Design (figures: notes/robz-open-items.md Q-86, 2026-11-30, knock-down range by filler):
//   universal  a man spared by an F ladder roll (blast_f_spared, once per burst) rolls a knock down by the ladder
//              energy E, x = 1 - E / 0.006 = share of the way from the core edge to the ladder end:
//              x 0-0.05 0.80 | 0.05-0.10 0.60 | 0.10-0.15 0.45 | 0.15-0.20 0.30 | 0.20-0.25 0.20 | 0.25-0.30 0.10
//              past x 0.30 nothing. Lying men: half the chance (Q-86: prone about half).
//   specific 1 hand grenades (stuff throwable): no knock down; Q-86 0.8 m (egg) to 1.5 m (stick) lies inside the F
//              core (1.9-3.4 m) where the man is killed outright.
//   specific 2 heavy shells: a man spared past x 0.30 is tagged robz_kd_far for 0.05 s; a strong layer of the same
//              burst that still reaches him with E above 0.5 (only 150 mm and up reach that far) rolls 0.50 (E above
//              1.0) or 0.30 (E 0.5-1.0): 152 mm to about 18 m, 203 mm to about 26 m (Q-86 17 m and 28 m).
//   health     probe (define robz_kd_health): health_damage_count 40 then -40; the "killed" slot fires when current
//              health is 40 or less (eIA_Actor.cpp:191, 238-239). 40 HP = 40 % of a base man (properties/human.ext
//              Health max 100), 30 % of a veteran 5. Low health: a failed roll is rolled once more.
//   knock down the existing handler knock_down ({knockdown 12 3}: 9-15 s senseless, weapon kept).
// Not run in the game [T].
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = 'E:/RobZ Realism/robz blast test range';
const INC = path.join(ROOT, 'resource/set/interaction_entity/human.inc');
const WRITE = process.argv.includes('--write');
const MARK = 'KNOCK DOWN v1 2026-12-03 (knockdown_v1.js)';
const Q = 'owner: "Integrate the knock down chance from blast we factored in"';
const QFULL = 'owner: "Integrate the knock down chance from blast we factored in. It can become a universal knock down, specific or both. Also see if percentage of variable health current health vs max can be used to cause knock down."';
const C = '\t; 2026-12-03 ' + Q + ' (knockdown_v1.js)';

function once(t, find, repl, what) {
  const n = t.split(find).length - 1;
  if (n !== 1) throw new Error(`${what}: anchor occurs ${n} times, refusing`);
  return t.replace(find, () => repl);
}

// ---- part 1: W2 define gets the heavy branch; the health probe define after it ---------------------------------
const A1 = '\t{if not tagged "blast_f_lock" {call "blast_hit_main"}}\n)\n{"human"\n';
const R1 = [
  '\t{if not tagged "blast_f_lock" {call "blast_hit_main"} else tagged "robz_kd_far" {call "robz_kd_heavy"}}' + C + ': a strong layer on a man spared past the universal band rolls the heavy knock down (robz_kd_heavy); was {if not tagged "blast_f_lock" {call "blast_hit_main"}}',
  ')',
  '; ---- ' + MARK + ' ----------------------------------------------------------------------',
  '; ' + QFULL,
  '; Health probe [V code eIA_Actor.cpp:189-245, eInteractionInfo.cpp:87-88]: no condition reads health; a health_damage_count',
  '; of 40 runs its killed slot when current health is 40 or less, the -40 at once gives the 40 back (the SDL reader takes a',
  '; sign, eSDLParser.cpp:62). Side effect [V code eSceneStats.cpp:569-580, eHumanBrain.cpp:867-892]: morale of the man',
  '; falls to his health % less 40 points and is held 10 s; the firer gains morale. To switch the health rule OFF: make',
  '; the body below empty (then the low health second roll never fires).',
  '(define "robz_kd_health"',
  '\t{if tagged "robz_kd_lowhp" {tags remove "robz_kd_lowhp"} {con "ROBZ-ALERT robz_kd_low_stale: the low health tag robz_kd_lowhp was still set when a new health probe began, in human.inc define robz_kd_health"}}' + C + ': ALERT robz_kd_low_stale',
  '\t{health_damage_count 40 {effects "" "" "" "robz_kd_low" ""}}' + C + ': probe, killed slot = current health 40 or less',
  '\t{health_damage_count -40 {effects "" "" "" "" ""}}' + C + ': gives the 40 of the probe back at once',
  ')',
  '{"human"',
  ''].join('\n');

// ---- part 2: blast_f_spared calls the roll; the knock down handlers after it ------------------------------------
const A2 = '\t\t\t{call "bleeding"}\n\t\t}\n\t}\n\t; 32 rungs, E0 0.006, from flib.js';
const BANDS = [ // [min_energy, text of E, text of x, chance]
  ['0.0057', '0.0057-0.00599', '0-0.05', '0.80'],
  ['0.0054', '0.0054-0.0057', '0.05-0.10', '0.60'],
  ['0.0051', '0.0051-0.0054', '0.10-0.15', '0.45'],
  ['0.0048', '0.0048-0.0051', '0.15-0.20', '0.30'],
  ['0.0045', '0.0045-0.0048', '0.20-0.25', '0.20'],
  ['0.0042', '0.0042-0.0045', '0.25-0.30', '0.10'],
];
const roll = (p, what) =>
  `{if rand ${p} {con "ROBZ-TEST robz_knockdown: ${what}, chance ${p}, first roll"} {call "robz_kd_do"} else tagged "robz_kd_lowhp" {if rand ${p} {con "ROBZ-TEST robz_knockdown: ${what}, chance ${p}, low health second roll"} {call "robz_kd_do"}}}`;
const band = BANDS.map(([e, et, xt, p], i) =>
  `\t\t\t${i ? 'else ' : '{if '}min_energy ${e}\t${roll(p, `universal, ladder E ${et} (x ${xt})`)}` + C + `: x ${xt} chance ${p}`);
const H = [
  ['1.0', 'above 1.0', '0.50'],
  ['0.5', '0.5-1.0', '0.30'],
];
const heavy = H.map(([e, et, p]) =>
  `\t\t\telse min_energy ${e}\t{tags remove "robz_kd_far"} ("robz_kd_health") {if lying {if rand 0.5 {call "robz_kd_heavy_${p.slice(2)}"}} else {call "robz_kd_heavy_${p.slice(2)}"}} {tags remove "robz_kd_lowhp"}` + C + `: strong layer E ${et}, chance ${p}, lying half`);
const heavyRoll = H.map(([e, et, p]) => [
  `\t{on "robz_kd_heavy_${p.slice(2)}"` + C + ': heavy roll, strong layer E ' + et,
  `\t\t${roll(p, `heavy, strong layer E ${et} after a ladder spare past x 0.30`)}` + C,
  '\t}' + C].join('\n'));
const R2 = [
  '\t\t\t{call "bleeding"}',
  '\t\t}',
  '\t\t{call "robz_kd_roll"}' + C + ': the knock down roll of a spared man, once per burst (the lock of blast_f_core and blast_f_ladder)',
  '\t}',
  '\t; ==== ' + MARK + ' =====================================================================',
  '\t; ' + QFULL,
  '\t; Figures: notes/robz-open-items.md Q-86 (2026-11-30): a standing man is thrown off his feet out to 5 x W^(2/3) m',
  '\t; (W kg TNT, up to 10 kg): 81 mm 3 m, 75/76 mm 4 m, 105 mm 8.5 m, 122 mm 12 m, 150-155 mm 17 m, 203 mm 28 m; prone',
  '\t; about half. Ladder energy is linear from 0.006 at the core edge c to 0 at the ladder end rz (flib.js), so the',
  '\t; handler reads x = 1 - E / 0.006, the same share of c-rz for every round. The band x 0-0.30 puts the 50 % point at',
  '\t; x 0.085: 76 mm 4.2 m, 105 mm 7.1 m, 122 mm 7.8 m; men within x 0.10 of a base 100 HP man die of the spared damage',
  '\t; anyway (101-147 HP), so survivors are knocked down from about x 0.10 out: 76 mm 4.4-7.2 m, 105 mm 7.5-11.8 m.',
  '\t; Small rounds are overstated (37 mm 2.2-3.4 m, Q-86 0.6 m): the round cannot be read here (stuff = launcher).',
  '\t; Knock down = knock_down: {knockdown 12 3}, 9-15 s senseless (brain off, cannot be ordered), weapon and grenades',
  '\t; kept, a rocket launcher or any other held item dropped, unseated (eIA_Actor.cpp:650-665, eHuman.cpp:186-209,',
  '\t; 351-372) [V code]. Not run in the game [T].',
  '\t{on "robz_kd_roll"' + C + ': universal roll, specific 1 (hand grenades) and the far mark for specific 2',
  '\t\t{if dead' + C + ': killed by the spared damage, no roll',
  '\t\t\telse senseless' + C + ': already down',
  '\t\t\telse stuff "throwable"' + C + ': specific 1, hand grenades: Q-86 range lies inside the F core',
  '\t\t\telse min_energy 0.0042\t("robz_kd_health") {if lying {if rand 0.5 {call "robz_kd_band"}} else {call "robz_kd_band"}} {tags remove "robz_kd_lowhp"}' + C + ': universal band x 0-0.30, lying half',
  '\t\t\telse\t{tags add "robz_kd_far"} {delay 0.05 {tags remove "robz_kd_far"}}' + C + ': past x 0.30, mark for a heavy strong layer of this burst (specific 2)',
  '\t\t}' + C,
  '\t}' + C,
  '\t{on "robz_kd_band"' + C + ': universal band, chance falls with x',
  ...band,
  '\t\t\telse\t{con "ROBZ-ALERT robz_kd_no_band: a spared man in the knock down band matched no band (ladder E 0.0042 or less), in human.inc robz_kd_band"}' + C + ': ALERT robz_kd_no_band',
  '\t\t}' + C,
  '\t}' + C,
  '\t{on "robz_kd_heavy"' + C + ': specific 2, a strong layer reached a man spared past x 0.30 in this burst (W2 define)',
  '\t\t{if dead\t{tags remove "robz_kd_far"} {con "ROBZ-ALERT robz_kd_heavy_down: a heavy knock down roll found the man dead or already down 0.05 s after his ladder spare, in human.inc robz_kd_heavy"}' + C + ': ALERT robz_kd_heavy_down',
  '\t\t\telse senseless\t{tags remove "robz_kd_far"} {con "ROBZ-ALERT robz_kd_heavy_down: a heavy knock down roll found the man dead or already down 0.05 s after his ladder spare, in human.inc robz_kd_heavy"}' + C + ': ALERT robz_kd_heavy_down',
  ...heavy,
  '\t\t}' + C + ': E 0.5 or less: no roll, the tag waits for a stronger layer of this burst or runs out',
  '\t}' + C,
  ...heavyRoll,
  '\t{on "robz_kd_low"' + C + ': killed slot of the health probe: current health 40 or less',
  '\t\t{tags add "robz_kd_lowhp"}' + C,
  '\t\t{con "ROBZ-TEST robz_kd_lowhp: health probe found 40 HP or less on a man in the knock down band"}' + C,
  '\t}' + C,
  '\t{on "robz_kd_do"' + C + ': the knock down, through the existing handler',
  '\t\t{if not dead {if not senseless {call "knock_down"} {delay 0.1 {if not dead {if not senseless {if not water_level -0.1 {con "ROBZ-ALERT robz_kd_not_down: a man was not down 0.1 s after a knock down from blast (not dead, not senseless, not in water), in human.inc robz_kd_do"}}}}}}}' + C + ': ALERT robz_kd_not_down',
  '\t}' + C,
  '\t; 32 rungs, E0 0.006, from flib.js'].join('\n');

// ---- run ---------------------------------------------------------------------------------------------------------
const raw = fs.readFileSync(INC, 'latin1');
if (/\r(?!\n)|[^\r]\n/.test(raw)) throw new Error('human.inc: not pure CRLF, refusing');
if (raw.includes(MARK)) {
  const n = raw.split(MARK).length - 1;
  if (n !== 2) throw new Error(`human.inc: marker found ${n} times (want 2), refusing`);
  console.log('nothing to change: human.inc already has ' + MARK);
  process.exit(0);
}
let t = raw.replace(/\r\n/g, '\n');
t = once(t, A1, R1, 'human.inc W2 define');
t = once(t, A2, R2, 'human.inc blast_f_spared end');

// checks on the added text
const added = (R1 + R2).replace(A1, '').replace(A2, '');
const code = s => s.split('\n').map(l => { let q = false, o = ''; for (const ch of l) { if (ch === '"') q = !q; if (ch === ';' && !q) break; o += ch; } return o; }).join('\n');
const cnt = (s, ch) => s.split(ch).length - 1;
const bal = s => [cnt(code(s), '{') - cnt(code(s), '}'), cnt(code(s), '(') - cnt(code(s), ')')];
const [b0, p0] = bal(raw.replace(/\r\n/g, '\n')), [b1, p1] = bal(t);
if (b0 !== b1 || p0 !== p1) throw new Error(`brace or bracket balance changed: {} ${b0} -> ${b1}, () ${p0} -> ${p1}`);
for (const l of (R1 + '\n' + R2).split('\n')) {
  const i = l.indexOf(';');
  if (/[^\x09\x0a\x20-\x7e]/.test(l)) throw new Error('non-ASCII in added line: ' + l);
  if (l.includes("'")) throw new Error('apostrophe in added line: ' + l);
}
const out = t.replace(/\n/g, '\r\n');
console.log(`human.inc: ${raw.length} -> ${out.length} bytes, lines ${cnt(raw, '\n')} -> ${cnt(out, '\n')}, braces ${b1} open-close, brackets ${p1}`);
if (!WRITE) { console.log('dry run: nothing written (use --write)'); process.exit(0); }
fs.writeFileSync(INC, Buffer.from(out, 'latin1'));
console.log('written: ' + INC);

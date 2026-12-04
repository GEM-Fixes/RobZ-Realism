// ============================================================================================================
// knockdown_v3.js: knock down from blast by the 1-2 psi rule, range scaled by posture, RobZ blast test range only
//   (2026-12-03)
//   Owner (2026-12-03): "Integrate the knock down chance from blast we factored in. It can become a universal knock
//   down, specific or both. Also see if percentage of variable health current health vs max can be used to cause
//   knock down."
//   Owner decision v3 (2026-12-03): "I would use the 1-2 psi rule and make an equivalent to the energy. It should
//   only apply to those running or injured. Those standing take it at 3/4. Those in cover, crouching, laying, or
//   otherwise take it at 1/3 range."
//   node knockdown_v3.js          -> dry run: builds the new block, says whether it differs, writes nothing
//   node knockdown_v3.js --write  -> patches resource/set/interaction_entity/human.inc of this sub-mod
//   latin1 in and out, CRLF kept; the block from the v1 section line to {on "robz_kd_low"} is rebuilt from the
//   constants below, so a second run with the same constants changes nothing and a changed switch rebuilds it.
// Build order: after knockdown_v1.js and knockdown_v2.js (it rebuilds the roll block; v2 now removes its own markers),
//   then posture_v1.js (the engine posture factors of the test range).
// Owner 2026-12-03: "one scale". The engine already shrinks the blast distance for posture (GetShieldFactor,
//   edamageblastwave.cpp:368-389; power = GetDamageAt(factor x distance), :177; factors blast_squat, blast_crawl,
//   blast_cover and the prepared pair from set/difficulty, see posture_v1.js). The v3 lying class (1/3 range) counted
//   lying twice and is removed: classes go by movement and health only. Swimming men get no roll (guard only).
// Rule [I]: Kinney-Graham free air TNT, surface burst (W x 1.8): 2 psi (13.8 kPa) at 9.7 x W^(1/3) m, 1 psi
//   (6.9 kPa) at 16.4 x W^(1/3) m (scratch psi.js). Posture scales that RANGE: running or injured 1, standing 3/4,
//   (lying 1/3 removed 2026-12-03, "one scale"). Each edge r becomes the ladder share x = (r - c) / (rz - c) of each round (core edge
//   c, ladder end rz, fbuild-out.tsv); the handler cannot tell the round, so the shared table takes the median x of
//   the rounds of 0.5 kg filler and up (75 mm to 203 mm, 81 and 120 mm mortars; spread about +-0.05 in x).
//   E = 0.006 x (1 - x), so the roll stays an energy test.
// Chance: inside the 2 psi edge 0.80 (the old top step); from 2 psi to 1 psi five equal steps 0.60 0.45 0.30 0.20
//   0.10 (the old steps); past 1 psi nothing. Lying used to halve the chance; now posture only scales the range.
// Classes (what the conditions can read, eIA_If.cpp): swimming -> no roll (the lying class was removed 2026-12-03,
//   "one scale"; the engine factor handles lying, kneeling and cover); velocity above RUN_KMH km/h (entity speed, :566-581) -> running; tag human_bleeding or the health probe (40 HP or
//   less, define robz_kd_health) -> injured, full; velocity above WALK_KMH -> walking 7/8 (owner 2026-12-03 "Add a
//   halfway point"); else standing 3/4. Crouching and cover have no condition (none
//   registered, eIA_If.cpp:114-1161): a crouching or covered man counts as standing (cover still cuts the blast
//   energy the ladder reads, edamageblastwave.cpp:174-194).
// Dropped from v1: the low health second roll (injured now means full range) and the heavy far band robz_kd_heavy
//   (the 1 psi edge lies inside the ladder of every round, x 0.69-0.88), which is left as a stub with an alert.
// Not run in the game [T].
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const ROOT = 'E:/RobZ Realism/robz blast test range';
const INC = path.join(ROOT, 'resource/set/interaction_entity/human.inc');
const WRITE = process.argv.includes('--write');

// ---- switches and figures -------------------------------------------------------------------------------------------
// owner 2026-12-03: "remove the small block", then of the v2 marker files: "remove them" (knockdown_v2.js now removes
//   them): 20-57 mm rounds roll on the shared table like every round.
// owner 2026-12-03: "adjust to the running speed actual. Add a halfway point. For those walking between running and
//   walking". Main mod properties/human.ext Run block: Sneak 5.5 (:83), Spot 6.5, Walk 7 (:85), Slow 7, Normal 11.5
//   (:87), Fast 18.5 (:88), Bow 14.5 (:89); Strafe runs 10.5-13.2 (:96-100, slowest Left/Back 10.5 :98); Injured 0.75
//   (:102). Crawl 3-5 km/h is caught by lying first. No human.ext in this sub-mod.
const RUN_KMH = 10;                     // running: above 10 km/h, 0.5 under the slowest run 10.5 (strafe, :98)
const WALK_KMH = 5;                     // walking: above 5 km/h, 0.5 under the slowest walk 5.5 (Sneak, :83)
const E0 = 0.006;
const CLASS = {                         // [x of the 2 psi edge, x of the 1 psi edge], medians from psi.js / psi2.js
  run:     { x2: 0.37, x1: 0.79, what: 'running (full range)' },
  injured: { x2: 0.37, x1: 0.79, what: 'injured (full range)' },
  walk:    { x2: 0.27, x1: 0.66, what: 'walking (7/8 range)' },
  stand:   { x2: 0.20, x1: 0.53, what: 'standing (3/4 range)' },
};                                      // owner 2026-12-03 "one scale": the lying or other class (x 0 / 0.09) is removed
const STEPS = ['0.60', '0.45', '0.30', '0.20', '0.10'];

const MARK1 = 'KNOCK DOWN v1 2026-12-03 (knockdown_v1.js)';
const MARK = 'KNOCK DOWN v3 2026-12-03 (knockdown_v3.js)';
const Q = 'owner: "I would use the 1-2 psi rule and make an equivalent to the energy"';
const QV3 = 'owner: "I would use the 1-2 psi rule and make an equivalent to the energy. It should only apply to those running or injured. Those standing take it at 3/4. Those in cover, crouching, laying, or otherwise take it at 1/3 range."';
const QV1 = 'owner: "Integrate the knock down chance from blast we factored in. It can become a universal knock down, specific or both. Also see if percentage of variable health current health vs max can be used to cause knock down."';
const C = '\t; 2026-12-03 ' + Q + ' (knockdown_v3.js)';

const eAt = x => +(E0 * (1 - x)).toFixed(6);
const fx = x => x.toFixed(2);
function bandLines(name, k) {
  const { x2, x1, what } = CLASS[k];
  const bands = [];
  if (x2 > 0) bands.push([0, x2, '0.80', 'inside 2 psi']);
  const lo = Math.max(0, x2), d = (x1 - lo) / STEPS.length;
  STEPS.forEach((p, i) => bands.push([lo + d * i, lo + d * (i + 1), p, i ? '2-1 psi step ' + (i + 1) : '2-1 psi step 1']));
  const out = [`\t{on "${name}"` + C + `: class ${what}, band x 0-${fx(x1)}`];
  bands.forEach(([a, b, p, where], i) => {
    const e = eAt(b), et = `${eAt(b)}-${a ? eAt(a) : '0.00599'}`;
    out.push(`\t\t${i ? '\telse ' : '{if '}min_energy ${e}\t{if rand ${p} {con "ROBZ-TEST robz_knockdown: class ${what}, ${where}, ladder E ${et} (x ${fx(a)}-${fx(b)}), chance ${p}"} {call "robz_kd_do"}}` + C + `: x ${fx(a)}-${fx(b)} chance ${p}`);
  });
  out.push('\t\t}' + C + `: past x ${fx(x1)} (1 psi edge of the class) no knock down`);
  out.push('\t}' + C);
  return out;
}

const block = [
  '\t; ==== ' + MARK1 + ' =====================================================================',
  '\t; ' + QV1,
  '\t; ==== ' + MARK + ' (rebuilt by knockdown_v3.js; edit the script, not this block) ==========',
  '\t; ' + QV3,
  '\t; Rule [I]: Kinney-Graham, surface burst: 2 psi at 9.7 x W^(1/3) m, 1 psi at 16.4 x W^(1/3) m (W kg TNT). Range',
  '\t; by class: running or injured 1, standing 3/4, lying or other 1/3. Each edge is turned into the ladder share',
  '\t; x = (r - c) / (rz - c) (ladder energy E = 0.006 x (1 - x), linear from the core edge c to the ladder end rz,',
  '\t; flib.js), median over the rounds of 0.5 kg filler and up (spread about +-0.05 in x); the handler cannot read the',
  '\t; round because stuff reads the launcher (edamageblastwave.cpp:317-319), so one table serves all rounds.',
  '\t; Chance: 0.80 inside 2 psi, then 0.60 0.45 0.30 0.20 0.10 in five equal steps to the 1 psi edge, none past it.',
  '\t; Running: x 0.37 / 0.79 (76 mm 8.2 / 14.2 m, 105 mm 13.5 / 22.6 m); walking x 0.27 / 0.66 (76 mm 6.8 / 12.3 m);',
  '\t; standing x 0.20 / 0.53 (76 mm 5.8 / 10.5 m). These are for a standing upright man; posture is left to the engine.',
  '\t; Owner 2026-12-03: "one scale". The engine shrinks the blast for kneeling, lying and cover men by the factor of',
  '\t; set/difficulty (GetShieldFactor, edamageblastwave.cpp:368-389, used at :177 as GetDamageAt(factor x distance)),',
  '\t; so the lying or other class (1/3 range) is removed: it counted lying twice. Factors: posture_v1.js.',
  '\t; Owner 2026-12-03: "adjust to the running speed actual. Add a halfway point. For those walking between running and',
  '\t; walking": running above ' + RUN_KMH + ' km/h, walking above ' + WALK_KMH + ' km/h (human.ext Run block);',
  '\t; crouching and cover "keep them as standing" (the engine factor still applies to them).',
  '\t; Small rounds 20-57 mm roll on the same table; the v2 marker files were removed again (owner 2026-12-03: "remove them").',
  '\t; Classes: swimming -> no roll; velocity above ' + RUN_KMH + ' km/h -> running; tag human_bleeding or the health probe',
  '\t; (40 HP or less) -> injured; velocity above ' + WALK_KMH + ' km/h -> walking; else standing. Crouching and cover cannot be read (no condition): they count as',
  '\t; standing. Knock down = knock_down: {knockdown 12 3}, 9-15 s senseless, weapon and grenades kept, a rocket',
  '\t; launcher or other held item dropped, unseated (eIA_Actor.cpp:650-665, eHuman.cpp:186-209, 351-372) [V code].',
  '\t; Not run in the game [T].',
  '\t{on "robz_kd_roll"' + C + ': picks the class of a spared man, once per burst',
  '\t\t{if dead' + C + ': killed by the spared damage, no roll',
  '\t\t\telse senseless' + C + ': already down',
  '\t\t\telse stuff "throwable"' + C + ': hand grenades: 1-2 psi of a hand grenade lies at or inside the F core, no roll',
  '\t\t\telse swimming' + C + ': swimming, no roll (owner 2026-12-03 "one scale": no range class; knock_down in water is not wanted)',
  '\t\t\telse velocity ' + RUN_KMH + '\t{call "robz_kd_b_run"}' + C + ': running, full range',
  '\t\t\telse tagged "human_bleeding"\t{call "robz_kd_b_injured"}' + C + ': injured (bleeding), full range',
  '\t\t\telse\t("robz_kd_health") {if tagged "robz_kd_lowhp" {tags remove "robz_kd_lowhp"} {call "robz_kd_b_injured"} else velocity ' + WALK_KMH + ' {call "robz_kd_b_walk"} else {call "robz_kd_b_stand"}}' + C + ': injured (40 HP or less) full range, else walking 7/8, else standing 3/4 range',
  '\t\t}' + C,
  '\t}' + C,
  ...bandLines('robz_kd_b_run', 'run'),
  ...bandLines('robz_kd_b_injured', 'injured'),
  ...bandLines('robz_kd_b_walk', 'walk'),
  ...bandLines('robz_kd_b_stand', 'stand'),
  '\t{on "robz_kd_heavy"' + C + ': stub, the v1 heavy far band is dropped (1 psi lies inside every ladder); the W2 define still calls it on tag robz_kd_far',
  '\t\t{tags remove "robz_kd_far"} {con "ROBZ-ALERT robz_kd_heavy_stale: the dropped heavy far band was called (tag robz_kd_far set by something), no roll, in human.inc robz_kd_heavy"}' + C + ': ALERT robz_kd_heavy_stale',
  '\t}' + C,
  ''].join('\n');

// ---- run -----------------------------------------------------------------------------------------------------------
const START = '\t; ==== ' + MARK1 + ' ====';
const END = '\t{on "robz_kd_low"';
const HP_OLD = '(then the low health second roll never fires).';
const HP_NEW = '(then only bleeding counts as injured, knockdown_v3.js).';
const raw = fs.readFileSync(INC, 'latin1');
if (/\r(?!\n)|[^\r]\n/.test(raw)) throw new Error('human.inc: not pure CRLF, refusing');
let t = raw.replace(/\r\n/g, '\n');
const cnt = (s, x) => s.split(x).length - 1;
if (cnt(t, START) !== 1) throw new Error(`start anchor occurs ${cnt(t, START)} times, refusing`);
if (cnt(t, END) !== 1) throw new Error(`end anchor occurs ${cnt(t, END)} times, refusing`);
const a = t.indexOf(START), b = t.indexOf(END);
if (b < a) throw new Error('end anchor before start anchor, refusing');
const oldBlock = t.slice(a, b);
t = t.slice(0, a) + block + t.slice(b);
if (t.includes(HP_OLD)) { if (cnt(t, HP_OLD) !== 1) throw new Error('health comment anchor not once, refusing'); t = t.replace(HP_OLD, HP_NEW); }
else if (cnt(t, HP_NEW) !== 1) throw new Error('health comment: neither old nor new text found once, refusing');
const out = t.replace(/\n/g, '\r\n');
if (out === raw) { console.log('nothing to change: human.inc already has the ' + MARK + ' block for these constants'); process.exit(0); }

// checks
const code = s => s.split('\n').map(l => { let q = false, o = ''; for (const ch of l) { if (ch === '"') q = !q; if (ch === ';' && !q) break; o += ch; } return o; }).join('\n');
const bal = s => [cnt(code(s), '{') - cnt(code(s), '}'), cnt(code(s), '(') - cnt(code(s), ')')];
const [b0, p0] = bal(raw.replace(/\r\n/g, '\n')), [b1, p1] = bal(t), [bb, pb] = bal(block);
if (b0 !== b1 || p0 !== p1 || bb || pb) throw new Error(`balance: file {} ${b0}->${b1} () ${p0}->${p1}, block {} ${bb} () ${pb}`);
for (const l of block.split('\n').concat(HP_NEW)) {
  if (/[^\x09\x20-\x7e]/.test(l)) throw new Error('non-ASCII in added line: ' + l);
  if (l.includes("'")) throw new Error('apostrophe in added line: ' + l);
}
for (const h of ['robz_kd_b_run', 'robz_kd_b_injured', 'robz_kd_b_walk', 'robz_kd_b_stand', 'robz_kd_do', 'robz_kd_heavy', 'robz_kd_low'])
  if (cnt(t, `{on "${h}"`) !== 1) throw new Error('handler not defined once: ' + h);
if (cnt(t, MARK1) !== 2) throw new Error('v1 marker count changed, refusing');
if (t.includes('robz_kd_b_other')) throw new Error('robz_kd_b_other still called in human.inc, refusing');
if (/robz_kd_mark|robz_kd_small/.test(t)) throw new Error('v2 marker handler still in human.inc: run knockdown_v2.js first, refusing');
console.log(`human.inc: block ${cnt(oldBlock, '\n')} -> ${cnt(block, '\n')} lines, file ${cnt(raw, '\n')} -> ${cnt(out, '\n')} lines`);
for (const k of Object.keys(CLASS)) console.log(`  ${k}: x2 ${CLASS[k].x2} E ${eAt(CLASS[k].x2)}, x1 ${CLASS[k].x1} E ${eAt(CLASS[k].x1)}`);
if (!WRITE) { console.log('dry run: nothing written (use --write)'); process.exit(0); }
fs.writeFileSync(INC, Buffer.from(out, 'latin1'));
console.log('written: ' + INC);

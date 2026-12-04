// ============================================================================================================
// lane76.js: the 76 mm canister / shrapnel lane of the RobZ blast test range (2026-11-30)
//   Owner: "Setup the 76 cannisters and shrapnel in the test. With a big group of enemy infantry to target"
//   node lane76.js   -> patches resource/map/single/robz_blast_test/blast_range/0.mi of this sub-mod (latin1 in/out,
//                       CRLF kept, every anchor must match once; one marker per part makes each part idempotent)
// Build order: post.js, canister_test.js, fuze_test.js, gridgen.js --write, fbuild.js, then this script.
//   post.js rewrites the unit block of 0.mi and drops this lane: run this script again after it.
// Part A (marker MARK_A):
//   - one T-34/76 1943 (entity t34_2, gun 76mm_f34 with {parameters "canister"} and {parameters "shrapnel"}), player 2
//     like the test guns, crewed like them: 4 x mp/ger/rifle beside it, boarded by the start trigger
//   - start trigger: + 40 "ammo bullet76 rus canister", + 40 "ammo bullet76 rus shrapnel", + 10 "ammo bullet76 rus fg"
//     (item names as in the t34_2 box; default load kept: shell stacks merge, stuff weight 1 vs box cell weight 15000)
//   - 115 enemy men (AI plain, as the canister lanes), 5 across 4 m apart, rows every 7.5 m from 20 m to 185 m from
//     the muzzle, standing, facing the tank; Brain: fire_mode hold, move_mode hold, no_retreat, no_advance
// Part B (marker MARK_B), 2026-11-30, owner: "sharpnel needs an artillery piece to test":
//   - one ZiS-3 76 mm field gun (entity zis3, gun 76mm_zis3: {parameters "shrapnel"}, no canister block, owner Set 32.2)
//     12 m south of the T-34 (x -205, y 181 m), facing east, player 2, 3 x mp/ger/rifle crew boarded by the start trigger
//   - start trigger: + 40 "bullet76 rus shrapnel", + 10 "bullet76 rus fg" (ZiS-3 box form, no "ammo"), no canister;
//     default load kept (box Size 6 10, weight 10000, properties/cannon.ext)
//   A run on a 0.mi that has part A adds only part B; a fresh run writes both.
// Place: north strip of the map, clear of every lane (spirals end at y 167 m; map pather edge 215 m).
// Not run in the game [T]. Facing zl 0 = east is the convention of the canister lanes [I]; muzzle 4.5 m ahead of the
// tank origin is an estimate [I].
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const MI = path.join('E:/RobZ Realism/robz blast test range', 'resource/map/single/robz_blast_test/blast_range/0.mi');
const MARK_A = 'lane 76 canister shrapnel (lane76.js';
const MARK_B = 'lane 76 field gun ZiS-3 (lane76.js';
const OWNER = '2026-11-30 (owner: "Setup the 76 cannisters and shrapnel in the test. With a big group of enemy infantry to target")';
const OWNER_B = '2026-11-30 (owner: "sharpnel needs an artillery piece to test")';
const U = 20, r2 = v => Math.round(v * 100) / 100, P = m => r2(m * U);
const CREW = 'mp/ger/rifle', MAN = 'mp/ger/ger_volkssturm_rifle_faustpatrone';
const TANK = { def: 't34_2', x: -205, y: 193, zl: 0 }, MUZZLE = 4.5;
const ROUNDS = [['ammo bullet76 rus canister', 40], ['ammo bullet76 rus shrapnel', 40], ['ammo bullet76 rus fg', 10]];
const GUN_B = { def: 'zis3', x: -205, y: 181, zl: 0 };
const ROUNDS_B = [['bullet76 rus shrapnel', 40], ['bullet76 rus fg', 10]];
const ACROSS = [-8, -4, 0, 4, 8], ROWS = [];
for (let d = 20; d <= 185 + 1e-9; d += 7.5) ROWS.push(d);
if (ROWS.length !== 23) throw new Error('rows ' + ROWS.length);

function once(t, find, repl, what) {
  const n = t.split(find).length - 1;
  if (n !== 1) throw new Error(`${what}: anchor occurs ${n} times`);
  return t.replace(find, () => repl);
}
const inv = (tag, item, n) => `\t\t\t\t\t{"inventory"\n\t\t\t\t\t\t{selector\n\t\t\t\t\t\t\t{tag ${tag}}\n\t\t\t\t\t\t}\n\t\t\t\t\t\t{action add}\n\t\t\t\t\t\t{item "${item}"}\n\t\t\t\t\t\t{amount ${n}}\n\t\t\t\t\t}\n`;
const board = tag => `\t\t\t\t\t{"board"\n\t\t\t\t\t\t{selector\n\t\t\t\t\t\t\t{tag ${tag}_crew}\n\t\t\t\t\t\t\t{type human}\n\t\t\t\t\t\t}\n\t\t\t\t\t\t{vehicle\n\t\t\t\t\t\t\t{tag ${tag}}\n\t\t\t\t\t\t}\n\t\t\t\t\t}\n`;

// insert entities (with tags and brains) before the Environment line; MIDs after the highest, uids after the highest
// of the 0xe100 range (0xe100 when none)
function addUnits(t, ents, head) {
  const mids = [...t.matchAll(/\{MID (\d+)\}/g)].map(m => +m[1]);
  const used = new Set([...t.matchAll(/^\t\{(?:Entity|Human) "[^"]*" 0x([0-9a-f]+)/gm)].map(m => parseInt(m[1], 16)));
  const mine = [...used].filter(u => u >= 0xe100 && u < 0xe200);
  let mid = Math.max(...mids) + 1, uid = mine.length ? Math.max(...mine) + 1 : 0xe100;
  const first = { mid, uid };
  const E1 = [head], E2 = [], E3 = [];
  for (const e of ents) {
    if (used.has(uid)) throw new Error('uid taken 0x' + uid.toString(16));
    e.uid = '0x' + (uid++).toString(16); e.mid = mid++;
    E1.push(`\t{${e.kind} "${e.def}" ${e.uid}`, `\t\t{Position ${P(e.x)} ${P(e.y)}}`, `\t\t{xform zl ${e.zl}}`, `\t\t{Player ${e.side === 'player' ? 2 : 1}}`, `\t\t{MID ${e.mid}}`, '\t}');
    E2.push(`\t{Tags ${e.tags.map(s => '"' + s + '"').join(' ')} ${e.uid}}`);
    if (e.kind === 'Human') {
      E3.push(`\t{Brain ${e.uid}`, '\t\t{Properties');
      if (e.side === 'player') E3.push('\t\t\t{control user}');
      E3.push('\t\t\t{fire_mode hold}', '\t\t\t{move_mode hold}');
      if (e.side === 'enemy') E3.push('\t\t\t{no_retreat}', '\t\t\t{no_advance}');   // keys: eHumanBrain.cpp:227-228; {no_retreat} in RobZ map/multi/2v2_sidi_el-barrani/mission.mi
      E3.push('\t\t}', '\t}');
    }
  }
  const envAt = t.indexOf('\t{Environment ');
  if (envAt < 0 || t.split('\t{Environment ').length !== 2) throw new Error('0.mi: Environment line not found once');
  t = t.slice(0, envAt) + E1.join('\n') + '\n' + E2.join('\n') + '\n' + E3.join('\n') + '\n' + t.slice(envAt);
  return { t, text: `MID ${first.mid}-${mid - 1}, uid 0x${first.uid.toString(16)}-0x${(uid - 1).toString(16)}` };
}

const raw = fs.readFileSync(MI, 'latin1');
if (/\r(?!\n)|[^\r]\n/.test(raw)) throw new Error('0.mi: not pure CRLF');
let t = raw.replace(/\r\n/g, '\n');
const hasA = raw.includes(MARK_A), hasB = raw.includes(MARK_B);
if (hasA && hasB) { console.log('skip (already done): 0.mi'); process.exit(0); }
if (!hasA && hasB) throw new Error('0.mi: ZiS-3 part without the T-34 part');

// ---------------------------------------------- part A: T-34 and the infantry field ---------------------------------
if (!hasA) {
  const ents = [];
  ents.push({ kind: 'Entity', def: TANK.def, x: TANK.x, y: TANK.y, zl: TANK.zl, side: 'player', tags: ['player', 'player_start', 'rb_g_l76'] });
  for (let c = 0; c < 4; c++) ents.push({ kind: 'Human', def: CREW, x: TANK.x - 7, y: TANK.y - 2.25 + 1.5 * c, zl: 0, side: 'player', tags: ['player', 'player_start', 'rb_g_l76_crew'] });
  ROWS.forEach((d, i) => ACROSS.forEach(o => ents.push({ kind: 'Human', def: MAN, x: TANK.x + MUZZLE + d, y: TANK.y + o, zl: 180, side: 'enemy',
    tags: ['enemy', 'rb_l76_men', 'rb_l76_r' + String(i + 1).padStart(2, '0')] })));
  const r = addUnits(t, ents, '\t; ' + MARK_A + ', ' + OWNER + '): T-34/76 t34_2 at x -205 y 193 m facing east, 4 crew, 115 enemy men in 23 rows 20-185 m from the muzzle; not run in the game');
  t = r.t;
  const anchor = inv('rb_pioneer', 'dynamite_ladung', 2);
  t = once(t, anchor, anchor + '\t\t\t\t\t; ' + OWNER + ': lane 76, board the T-34 crew, add canister 40, shrapnel 40, HE 10 (lane76.js)\n'
    + board('rb_g_l76') + ROUNDS.map(([it, n]) => inv('rb_g_l76', it, n)).join(''), '0.mi pioneer dynamite');
  console.log(`0.mi part A: + ${ents.length} units, ${r.text}; tank at ${P(TANK.x)} ${P(TANK.y)} units; men rows x ${ROWS.map(d => r2(TANK.x + MUZZLE + d)).join(' ')} m`);
}

// ---------------------------------------------- part B: ZiS-3 field gun beside the T-34 -----------------------------
{
  const eb = [{ kind: 'Entity', def: GUN_B.def, x: GUN_B.x, y: GUN_B.y, zl: GUN_B.zl, side: 'player', tags: ['player', 'player_start', 'rb_g_l76b'] }];
  for (let c = 0; c < 3; c++) eb.push({ kind: 'Human', def: CREW, x: GUN_B.x - 6, y: GUN_B.y - 1.5 + 1.5 * c, zl: 0, side: 'player', tags: ['player', 'player_start', 'rb_g_l76b_crew'] });
  const r = addUnits(t, eb, '\t; ' + MARK_B + ', ' + OWNER_B + '): ZiS-3 zis3 at x -205 y 181 m facing east, 3 crew, shrapnel 40 and HE 10 (no canister block on this gun); not run in the game');
  t = r.t;
  const anchorB = inv('rb_g_l76', 'ammo bullet76 rus fg', 10);
  t = once(t, anchorB, anchorB + '\t\t\t\t\t; ' + OWNER_B + ': lane 76 ZiS-3, board the crew, add shrapnel 40, HE 10 (lane76.js)\n'
    + board('rb_g_l76b') + ROUNDS_B.map(([it, n]) => inv('rb_g_l76b', it, n)).join(''), '0.mi T-34 fg inventory');
  console.log(`0.mi part B: + ${eb.length} units, ${r.text}; gun at ${P(GUN_B.x)} ${P(GUN_B.y)} units`);
}
fs.writeFileSync(MI, Buffer.from(t.replace(/\n/g, '\r\n'), 'latin1'));

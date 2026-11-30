// ============================================================================================================
// post.js: lay out the RobZ blast test range on the spmis scaffold (2026-11-29)
//   node post.js            -> rewrites 0.mi (units, tags, brains, start trigger, fog) and the mission `map` file (props)
//                              of <sub-mod>/resource/map/single/robz_blast_test/blast_range, writes layout.tsv beside this file
// Order: 1. tools/testmap (flat map, tool made)  2. tools/spmis --spec spec.json (scaffold: triggers, texts, files)
//        3. this script. Run step 2 again with --force before this script to start clean (this script reads the spmis 0.mi).
// Why a post step: spmis reads only the base game plus the out mod, so RobZ-only breeds (volkssturm, SS fallschirm, pio1)
//   and RobZ-only defs (sgrw_42, eg2) give SPMIS_DEF there; spmis also puts units on a 5 m grid, and the lanes need exact spots.
// Units: map units, 20 per metre (modweb maps). Angle {xform zl d}: d = facing in degrees [I convention, T in game].
// Basis for every target and distance: E:\RobZ Realism\notes\robz-blast-units.md (sections 5, 6), robz-blast-world.md
//   (section 8). Not run in the game.
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const SUB = 'E:/RobZ Realism/robz blast test range';
const MIS = path.join(SUB, 'resource/map/single/robz_blast_test/blast_range');
const U = 20;                                   // map units per metre
const r2 = v => Math.round(v * 100) / 100;
const P = (m) => r2(m * U);                    // metres -> map units

// ---------------------------------------------- the lanes (metres; x east, y north; guns in the south) ----------
const LADDER = [0, 0.25, 0.5, 0.75, 1, 1.5, 2, 2.5, 3, 3.5, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 17.5, 20];
const FLAG_AT = new Set([5, 10, 15, 20]);      // these ladder steps get a flag instead of a post

// bay: target at (x, y), its west face at x - hw; hw = half width toward the ladder [I, from the model size class]
//   side: 'enemy' (AI side, empty vehicle or crewed gun) or 'world' (static prop in the map file)
const ROW_V = -90, ROW_W = -20, ROW_X = 50, ROW_S = 140, ROW_G = -190;
const bays = [
  // row V: vehicles, empty, side toward the ladder (facing north)
  { id: 'v_truck',     def: 'blitz3_6',            hw: 1.20, side: 'enemy', note: 'truck (car cabin/body)' },
  { id: 'v_halftrack', def: 'sdkfz251_1',          hw: 1.10, side: 'enemy', note: 'Sd.Kfz. 251/1 (btr body)' },
  { id: 'v_carrier',   def: 'universal_carrier',   hw: 1.00, side: 'enemy', note: 'Universal Carrier (btr)' },
  { id: 'v_armcar',    def: 'sdkfz222',            hw: 1.00, side: 'enemy', note: 'Sd.Kfz. 222 armoured car' },
  { id: 'v_light',     def: 'pz2f',                hw: 1.10, side: 'enemy', note: 'Pz II F light tank (side 15)' },
  { id: 'v_medium',    def: 'pz4h',                hw: 1.45, side: 'enemy', note: 'Pz IV H medium tank (side 30)' },
  { id: 'v_heavy',     def: 'pz6e',                hw: 1.85, side: 'enemy', note: 'Tiger E heavy tank (side 80)' },
  // row W: world objects (static props, long side toward the ladder)
  { id: 'w_fence',     def: 'fence-wood4',         hw: 0.10, side: 'world', note: 'wooden fence (fence_wood 5/8)' },
  { id: 'w_sandbag',   def: 'sandbag',             hw: 0.50, side: 'world', note: 'sandbag wall (4/15)' },
  { id: 'w_brick',     def: 'fence_wall',          hw: 0.25, side: 'world', note: 'brick wall (2.5/15 volume)' },
  { id: 'w_concrete',  def: 'armored_fence_h1',    hw: 0.50, side: 'world', note: 'concrete wall (armor_heavy 6/20)' },
  { id: 'w_default',   def: 'fence_concrete_wall', hw: 0.20, side: 'world', note: 'default-class concrete part (2.5/15)' },
  { id: 'w_house',     def: 'house_wood_4',        hw: 4.00, side: 'world', note: 'house (house_* 6/15 parts)' },
  { id: 'w_trees',     def: 'new_birch',           hw: 0.30, side: 'world', note: 'tree row, 5 birches 3 m apart (E>2)', row: 5 },
  // row X: more world objects and the towed target guns with crews
  { id: 'x_trench',    def: 'dot_trench',          hw: 1.00, side: 'world', note: 'trench piece (6/20)' },
  { id: 'x_hedgehog',  def: 'eg2',                 hw: 0.80, side: 'world', note: 'hedgehog eg2 (20/30, RobZ def)' },
  { id: 'x_barrel',    def: 'barrel',              hw: 0.35, side: 'world', note: 'explosive barrel (0.67/1)' },
  { id: 'x_fuel',      def: 'barrel_fuel',         hw: 0.35, side: 'world', note: 'fuel barrel (2.5/15; bursts 15 @6-20 m)' },
  { id: 'x_mine',      def: 'mine_antipersonnel',  hw: 0.10, side: 'mine',  note: 'AP mine (E>1.5) [T as placed entity]' },
  { id: 'x_gun_l',     def: 'pak36',               hw: 0.90, side: 'enemy', note: 'light gun Pak 36 (armor_light)', crew: 3 },
  { id: 'x_gun_m',     def: 'lefh18',              hw: 1.00, side: 'enemy', note: 'medium gun leFH 18 (armor_medium)', crew: 3 },
  { id: 'x_gun_h',     def: 'pak43',               hw: 1.20, side: 'enemy', note: 'heavy gun Pak 43 (armor_heavy)', crew: 3 },
];
bays.forEach(b => {
  const row = b.id[0];
  if (row === 'v') { const i = bays.filter(c => c.id[0] === 'v').indexOf(b); b.x = -180 + 60 * i; b.y = ROW_V; }
  if (row === 'w') { const i = bays.filter(c => c.id[0] === 'w').indexOf(b); b.x = -180 + 60 * i; b.y = ROW_W; }
  if (row === 'x') { const i = bays.filter(c => c.id[0] === 'x').indexOf(b); b.x = -182 + 52 * i; b.y = ROW_X; }
});

// soldier spirals: 15 soldiers at 2, 4 .. 30 m from the impact post, wedge toward the guns left open
const SPIRALS = [
  { id: 's_pl_plain', x: -150, breed: 'mp/ger/ger_volkssturm_rifle_faustpatrone', side: 'player', note: 'player control, plain 100 HP (line)' },
  { id: 's_pl_elite', x: -50,  breed: 'mp/ger_ss/ss_fallschirm_grenadier',        side: 'player', note: 'player control, elite 450 HP (hardy)' },
  { id: 's_ai_plain', x: 50,   breed: 'mp/ger/ger_volkssturm_rifle_faustpatrone', side: 'enemy',  note: 'AI control, plain 100 HP' },
  { id: 's_ai_elite', x: 150,  breed: 'mp/ger_ss/ss_fallschirm_grenadier',        side: 'enemy',  note: 'AI control, elite 450 HP' },
];

// gun line: one gun per tier, 18 m apart, facing north; crews 3 m behind; HE added by the start trigger [T]
const GUNS = [
  { id: 'g037', def: 'pak36',         crew: 3, he: 'bullet37 ger fg',        n: 30, note: '37 mm Pak 36' },
  { id: 'g075', def: 'pak40',         crew: 3, he: 'bullet75 gerp fg',       n: 30, note: '75 mm Pak 40' },
  { id: 'g088', def: 'pak43',         crew: 4, he: 'ammo bullet88 gerl fg',  n: 20, note: '88 mm Pak 43' },
  { id: 'g105', def: 'lefh18',        crew: 4, he: 'ammo bullet105 ger fg',  n: 20, note: '105 mm leFH 18' },
  { id: 'g150', def: 'sfh18',         crew: 4, he: 'bullet150 ger fg',       n: 20, note: '150 mm sFH 18 (v12 shell)' },
  { id: 'g203', def: '203b4',         crew: 4, he: 'ammo bullet203',         n: 10, note: '203 mm B-4 (tracked)' },
  { id: 'g120', def: 'sgrw_42',       crew: 3, he: 'ammo mortar120 ger fg',  n: 20, note: '120 mm sGrW 42 mortar' },
  { id: 'g280', def: 'nebelwerfer42', crew: 3, he: 'ammo nebel',             n: 12, note: '28 cm rocket (NbW 41, id nebelwerfer42)' },
];
GUNS.forEach((g, i) => { g.x = -63 + 18 * i; g.y = ROW_G; });
const PIONEERS = { breed: 'mp/ger/ger_pzgren_pio1', count: 2, x: 85, y: ROW_G,
  items: [['grenade m24', 4], ['dynamite_ladung', 2]] };
const CREW = 'mp/ger/rifle';

// canister lanes (canister build 2026-11-29): one US 37 mm M3 per lane at the west edge, facing east, firing along
//   the lane at a row of AI plain soldiers standing across the bore line at the game range that matches real
//   25 / 50 / 100 m (game m = real m x 0.3917, range_scale group canister: 78.3 game m = real 200 m).
//   Offsets across the line: c = 0 (centre), e = +0.8 w (edge, north), o = -1.5 w (outside the real pattern, south),
//   w = 0.0875 x game d (ringcalc.js, the pattern half-width). Expected deaths: README "Canister lanes".
//   Lane W: the same gun behind a brick wall (fence_wall) 10 m ahead; soldiers 14, 18 and 25 m from the gun.
//   Rounds added by the start trigger: 10 "bullet37 us canister" (design C) and 10 "bullet37 us g1test" (G1, sub-mod only).
const CAN_KW = 0.0875, CAN_K = 0.3917, CAN_X = -200;
const CAN_LANES = [
  { id: 'c25',  y: -170, real: 25 },
  { id: 'c50',  y: -150, real: 50 },
  { id: 'c100', y: -130, real: 100 },
];
CAN_LANES.forEach(l => { l.d = r2(l.real * CAN_K); const w = CAN_KW * l.d; l.men = [['c', 0], ['e', r2(0.8 * w)], ['o', r2(-1.5 * w)]]; });
const CAN_WALL = { id: 'cwall', y: 85, wallAt: 10, men: [14, 18, 25] };
const CAN_MAN = 'mp/ger/ger_volkssturm_rifle_faustpatrone';   // AI plain, 100 HP (as S3)
const CAN_ROUNDS = [['bullet37 us canister', 10], ['bullet37 us g1test', 10],
  ['bullet37 us robz_test_air', 5], ['bullet37 us robz_test_trace', 5], ['bullet37 us robz_test_steep', 5], ['bullet37 us robz_test_dud', 5]];   // fuze test set (fuze_test.js, owner 30.3 "build the test set", 2026-11-29)

// ---------------------------------------------- build entity lists ----------------------------------------------
const props = [];   // map file: {def, x, y, zl}
const ents = [];    // 0.mi: {kind Entity|Human, def, x, y, zl, side, tags[]}
const layout = [];  // layout.tsv rows

for (const b of bays) {
  const face = b.x - b.hw;
  const zl = 90; // long side / vehicle side toward the west ladder [I]
  if (b.side === 'world') {
    const n = b.row || 1;
    for (let k = 0; k < n; k++) props.push({ def: b.def, x: b.x, y: b.y + (k - (n - 1) / 2) * 3, zl });
  } else if (b.side === 'mine') {
    // 2026-11-30: plain = not an actor. Only actors (men, vehicles, guns) may carry Player and MID in a mission
    // file; with them on the mine the game stopped on load with "unexpected token" (eActorSerialize.cpp:42-46).
    ents.push({ kind: 'Entity', def: b.def, x: b.x, y: b.y, zl: 0, side: 'enemy', plain: true, tags: ['enemy', 'rb_' + b.id] });
  } else {
    ents.push({ kind: 'Entity', def: b.def, x: b.x, y: b.y, zl, side: 'enemy', tags: ['enemy', 'rb_' + b.id] });
    for (let c = 0; c < (b.crew || 0); c++)
      ents.push({ kind: 'Human', def: CREW, x: b.x + 4 + 1.5 * c, y: b.y + 4, zl: 0, side: 'enemy', tags: ['enemy', 'rb_' + b.id + '_crew'] });
  }
  LADDER.forEach((d, k) => {
    const lat = d < 1 ? 0 : (k % 2 ? 0.4 : -0.4);
    props.push({ def: FLAG_AT.has(d) ? 'flag_ger' : 'post-wood3', x: face - d, y: b.y + lat, zl: 0 });
  });
  layout.push([b.id, b.def, b.note, r2(b.x), r2(b.y), r2(face)]);
}

// spiral spots: greedy, each next soldier at the allowed angle farthest from those already placed
function spiral(cx, cy) {
  const flags = [5, 10, 15, 20, 25, 30].map(r => ({ x: cx + r, y: cy }));
  const allowed = a => !(a > 240 && a < 300) && !(a < 12 || a > 348); // math angle deg; 270 = south (guns), 0 = flag ray
  const spots = [];
  for (let k = 1; k <= 15; k++) {
    const r = 2 * k; let best = null;
    for (let a = 0; a < 360; a += 1) {
      if (!allowed(a)) continue;
      const p = { x: cx + r * Math.cos(a * Math.PI / 180), y: cy + r * Math.sin(a * Math.PI / 180), a };
      const dmin = Math.min(...spots.map(s => Math.hypot(s.x - p.x, s.y - p.y)), ...flags.map(f => Math.hypot(f.x - p.x, f.y - p.y) + 1));
      if (!best || dmin > best.d + 1e-9) best = { ...p, d: dmin };
    }
    spots.push(best);
  }
  const worst = Math.min(...spots.flatMap((s, i) => spots.slice(i + 1).map(t => Math.hypot(s.x - t.x, s.y - t.y))));
  if (worst < 2.5) throw new Error('spiral spots closer than 2.5 m: ' + worst);
  return { spots, flags };
}
for (const s of SPIRALS) {
  const { spots, flags } = spiral(s.x, ROW_S);
  props.push({ def: 'post-wood3', x: s.x, y: ROW_S, zl: 0 });
  flags.forEach(f => props.push({ def: 'flag_ger', x: f.x, y: f.y, zl: 0 }));
  spots.forEach((p, i) => {
    const tags = s.side === 'player' ? ['player', 'player_start', 'rb_' + s.id] : ['enemy', 'rb_' + s.id];
    ents.push({ kind: 'Human', def: s.breed, x: p.x, y: p.y, zl: 0, side: s.side, tags });
    layout.push([s.id + '_' + String(i + 1).padStart(2, '0'), s.breed, s.note + ', ' + (2 * (i + 1)) + ' m at ' + p.a + ' deg', r2(p.x), r2(p.y), '']);
  });
}

for (const g of GUNS) {
  ents.push({ kind: 'Entity', def: g.def, x: g.x, y: g.y, zl: 90, side: 'player', tags: ['player', 'player_start', 'rb_' + g.id] });
  for (let c = 0; c < g.crew; c++)
    ents.push({ kind: 'Human', def: CREW, x: g.x - 2.25 + 1.5 * c, y: g.y - 6, zl: 90, side: 'player', tags: ['player', 'player_start', 'rb_' + g.id + '_crew'] });
  layout.push([g.id, g.def, g.note + ', HE ' + g.he, g.x, g.y, '']);
}
for (let c = 0; c < PIONEERS.count; c++)
  ents.push({ kind: 'Human', def: PIONEERS.breed, x: PIONEERS.x + 3 * c, y: PIONEERS.y, zl: 90, side: 'player', tags: ['player', 'player_start', 'rb_pioneer'] });
layout.push(['pioneer', PIONEERS.breed, 'grenades M24 and satchels (dynamite_ladung)', PIONEERS.x, PIONEERS.y, '']);

// canister lanes (2026-11-29): gun + crew facing east (zl 0 [I convention]), soldiers across the bore line
const CAN_GUNS = [];
for (const l of [...CAN_LANES, CAN_WALL]) {
  const gid = 'g_' + l.id;
  CAN_GUNS.push(gid);
  ents.push({ kind: 'Entity', def: 'm3cannon', x: CAN_X, y: l.y, zl: 0, side: 'player', tags: ['player', 'player_start', 'rb_' + gid] });
  for (let c = 0; c < 3; c++)
    ents.push({ kind: 'Human', def: CREW, x: CAN_X - 6, y: l.y - 1.5 + 1.5 * c, zl: 0, side: 'player', tags: ['player', 'player_start', 'rb_' + gid + '_crew'] });
  layout.push([gid, 'm3cannon', 'US 37 mm M3, canister lane ' + l.id + ', facing east', CAN_X, l.y, '']);
}
for (const l of CAN_LANES) {
  props.push({ def: 'post-wood3', x: CAN_X + l.d, y: r2(l.y + 3 * CAN_KW * l.d + 1), zl: 0 });   // marker north of the row
  l.men.forEach(([k, off]) => {
    ents.push({ kind: 'Human', def: CAN_MAN, x: CAN_X + l.d, y: l.y + off, zl: 0, side: 'enemy', tags: ['enemy', 'rb_' + l.id + '_' + k] });
    layout.push([l.id + '_' + k, CAN_MAN, `canister lane: real ${l.real} m = game ${l.d} m, offset ${off} m (${k})`, r2(CAN_X + l.d), r2(l.y + off), '']);
  });
}
props.push({ def: 'fence_wall', x: CAN_X + CAN_WALL.wallAt, y: CAN_WALL.y, zl: 90 });   // brick wall across the line
layout.push(['cwall_wall', 'fence_wall', 'brick wall 10 m ahead of the wall-lane gun', CAN_X + CAN_WALL.wallAt, CAN_WALL.y, '']);
CAN_WALL.men.forEach(d => {
  ents.push({ kind: 'Human', def: CAN_MAN, x: CAN_X + d, y: CAN_WALL.y, zl: 0, side: 'enemy', tags: ['enemy', 'rb_cwall_' + d] });
  layout.push(['cwall_' + d, CAN_MAN, `behind the brick wall, ${d} m from the gun`, CAN_X + d, CAN_WALL.y, '']);
});

// ---------------------------------------------- write 0.mi ----------------------------------------------
const miFile = path.join(MIS, '0.mi');
let mi = fs.readFileSync(miFile, 'latin1').replace(/\r\n/g, '\n');
const T = n => '\t'.repeat(n);
const lines = [];
lines.push('\t; RobZ blast test range: units laid out by post.js (2026-11-29, basis robz-blast-units/world notes); not run in the game');
let uid = 0xd000, mid = 1;
ents.forEach(e => {
  e.uid = '0x' + (uid++).toString(16);
  lines.push(`\t{${e.kind} "${e.def}" ${e.uid}`, `\t\t{Position ${P(e.x)} ${P(e.y)}}`, `\t\t{xform zl ${e.zl}}`);
  const m = mid++; // the number is used up for a plain entity too, so the others keep theirs
  if (!e.plain) lines.push(`\t\t{Player ${e.side === 'player' ? 2 : 1}}`, `\t\t{MID ${m}}`);
  lines.push('\t}');
});
ents.forEach(e => lines.push(`\t{Tags ${e.tags.map(t => '"' + t + '"').join(' ')} ${e.uid}}`));
ents.filter(e => e.kind === 'Human').forEach(e => {
  lines.push(`\t{Brain ${e.uid}`, '\t\t{Properties');
  if (e.side === 'player') lines.push('\t\t\t{control user}');
  lines.push('\t\t\t{fire_mode hold}', '\t\t\t{move_mode hold}', '\t\t}', '\t}');
});
const unitStart = mi.indexOf('\t{Entity '), envAt = mi.indexOf('\t{Environment ');
if (unitStart < 0 || envAt < unitStart) throw new Error('0.mi: unit block not found (run spmis --force first)');
mi = mi.slice(0, unitStart) + lines.join('\n') + '\n' + mi.slice(envAt);

// start trigger: board the crews, hand units to the player, hold fire everywhere, add HE [T]
const act = [];
const cmd = (name, body) => { act.push(`${T(5)}{"${name}"`); body.forEach(l => act.push(T(6) + l)); act.push(`${T(5)}}`); };
cmd('delay', ['{time 2}']);
const boards = [...GUNS.map(g => g.id), ...bays.filter(b => b.crew).map(b => b.id), ...CAN_GUNS];   // + canister lanes 2026-11-29
boards.forEach(id => cmd('board', ['{selector', `\t{tag rb_${id}_crew}`, '\t{type human}', '}', '{vehicle', `\t{tag rb_${id}}`, '}']));
cmd('delay', ['{time 1}']);
cmd('autoassign', ['{selector', '\t{tag player_start}', '}']);
cmd('actor_state', ['{selector', '\t{tag player_start}', '}', '{control user}', '{move_mode hold}', '{weapon_prepare on}']);
cmd('actor_state', ['{selector', '\t{tag enemy}', '}', '{move_mode hold}', '{fire_mode hold}']);
GUNS.forEach(g => cmd('inventory', ['{selector', `\t{tag rb_${g.id}}`, '}', '{action add}', `{item "${g.he}"}`, `{amount ${g.n}}`]));
CAN_GUNS.forEach(id => CAN_ROUNDS.forEach(([it, n]) => cmd('inventory', ['{selector', `\t{tag rb_${id}}`, '}', '{action add}', `{item "${it}"}`, `{amount ${n}}`])));   // canister lanes 2026-11-29
PIONEERS.items.forEach(([it, n]) => cmd('inventory',['{selector', '\t{tag rb_pioneer}', '}', '{action add}', `{item "${it}"}`, `{amount ${n}}`]));
const trName = '{"reinforcements:player/start"';
const tr = mi.indexOf(trName);
if (tr < 0) throw new Error('0.mi: start trigger not found');
const aStart = mi.indexOf('\t\t\t\t{actions\n', tr), aEnd = mi.indexOf('\n\t\t\t\t}\n', aStart);
mi = mi.slice(0, aStart) + '\t\t\t\t{actions\n' + act.join('\n') + mi.slice(aEnd);
mi = mi.replace('\t{Fog 1}', '\t{Fog 0}'); // fog off so every target stays in view [I key, T effect]
fs.writeFileSync(miFile, mi.replace(/\n/g, '\r\n'), 'ascii');

// ---------------------------------------------- write the mission map file (static props) ----------------------
const mapFile = path.join(MIS, 'map');
let mp = fs.readFileSync(mapFile, 'latin1').replace(/\r\n/g, '\n');
mp = mp.replace(/\n\t; RobZ blast test range props[\s\S]*$/, '\n}\n'); // idempotent: drop an earlier run's props
const pl = ['\t; RobZ blast test range props: targets and marker posts, by post.js (2026-11-29); not run in the game'];
let puid = 0x1000;
props.forEach(p => { pl.push(`\t{Entity "${p.def}" 0x${(puid++).toString(16)}`, `\t\t{Position ${P(p.x)} ${P(p.y)}}`); if (p.zl) pl.push(`\t\t{xform zl ${p.zl}}`); pl.push('\t}'); });
const last = mp.lastIndexOf('}');
mp = mp.slice(0, last).replace(/\n*$/, '\n') + pl.join('\n') + '\n}\n';
fs.writeFileSync(mapFile, mp.replace(/\n/g, '\r\n'), 'ascii');

// ---------------------------------------------- layout.tsv + summary ----------------------------------------------
const head = ['id', 'def or breed', 'what', 'x m', 'y m', 'west face x m'];
fs.writeFileSync(path.join(__dirname, 'layout.tsv'), [head, ...layout].map(r => r.join('\t')).join('\n') + '\n');
const names = new Set([...ents.map(e => e.def), ...props.map(p => p.def), ...GUNS.map(g => g.he), ...PIONEERS.items.map(i => i[0])]);
fs.writeFileSync(path.join(__dirname, 'names.txt'), [...names].sort().join('\n') + '\n');
console.log(`0.mi: ${ents.length} units (${ents.filter(e => e.kind === 'Human').length} humans), map: ${props.length} props, names ${names.size}`);

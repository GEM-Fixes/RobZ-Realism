// ============================================================================================================
// canister_v2.js: 37 mm canister, second test build of the RobZ blast test range (2026-11-30)
//   node canister_v2.js [--dry]      run it AFTER canister_test.js and fuze_test.js (it patches their output)
//
//   Owner after the first working test, 2026-11-30:
//     "seems to work. a bit inconsistent even into a group and long range. Also needs to keep going passed max range
//      The actual bullet should not be killing stuff. You can drop the smoke trail. All the subzones need to look
//      like an array of bullets fx"
//
//   What it writes, inside this sub-mod only (the main mod is not touched):
//     resource/set/interaction_entity/dummy.inc          TEST COPY of the RobZ file, 37 mm carrier block replaced
//     resource/entity/service/slicer/canister_near_37.def  the second, slow carrier for the first metres
//     resource/entity/fx/weapon/canister_tail_37.def     TEST COPY: emits both carriers, no smoke trail
//     resource/entity/fx/weapon/canister_balls_<n>.def   the look of one ring: dirt kicks scattered over the ring
//   What it patches in place (each anchor must be found once, or the marker of this script must already be there):
//     resource/set/stuff/gun/37mm_m3                     canister block: shell harmless, shell speed 150
//     resource/set/interaction_entity/human.inc          on bullet_hit: a canister shell does nothing to a man
//
//   Why the rings were inconsistent (engine code, game/entity):
//     1. air drag: a flying body loses speed with a time constant of 2 s (eRigidBody.cpp:25, CRigidBody.cpp:920-941),
//        so the carrier is at v0 x 2 x (1 - exp(-t / 2)) and not at v0 x t: 17 % short at the old last ring.
//        Ring times are now t = -2 x ln(1 - d / (2 x v0)).
//     2. time step: in multiplayer the game steps every 50 ms (mp_quantjob.cpp:175). A ring fires on the first step
//        after its time, so ring points can only sit one step of flight apart (5 m at 100 m/s). Rings thinner than
//        that left holes near the gun. Now: one ring per step where the pattern is narrow, radius at least 0.6 of
//        a step of flight, and a slow second carrier (60 m/s) for the first metres so that floor stays small.
//     3. the first ring was at 8 m and the shell did the killing before it. The shell is harmless now, so the
//        rings start at 3.5 m.
//   Past the range end: the same real pattern is carried on to 1.5 x the range end (see the third build below).
//
//   Third build, same day. Owner after the 76 mm test: "cannister is good", "need the skeletons to go back to only
//   have a chance to kill at 150% of max range", "the fx of the shell is there for caniser, which it needs to not be,
//   the actual skeleton of the dummy canister boxes need to look like a giant array of bullets":
//     - the pattern ends at 1.5 x the range end (was: where the real centre chance fell under 0.05, about 1.9 x);
//     - the flying shell has no model (new entity canister_shot, a skeleton without a mesh);
//     - each carrier has a model of its own: an array of ball meshes (the game's own shell mesh, scaled down, named
//       by path, no file copied), narrow on the near carrier and wide on the far one. A model cannot grow in flight,
//       so the width is fixed per carrier [limit]. The dirt kicks of the rings are off (RING_LOOK).
//     - test copy of set/stuff/gun/76mm_zis3 (shrapnel only; the packed main mod lacks the tail bone fix), owner:
//       "sharpnel needs an artillery piece to test".
//   Fourth build, same day. Owner after seeing the third build: "the bullets in the skeletons are spinning, way to
//   large, and not numerous enough. Cannister is also still killing way passed its max range":
//     - spin: the generator pushed the carrier at a random point 0.01 m off its centre (eParticleGeneratorEntity.cpp
//       :84-127, ImpulsiveForce at the emission point), and the carrier body is a tiny sphere, so it spun fast. The
//       emission radius is 0 now: the push goes through the centre (the 0 / 0 case is guarded there, :116-121).
//     - the generator never turns the carrier along the shot (SetPosition only, :90), so a flat cross-section only
//       looked right when firing along the map's x axis. The array is now a round, level cloud: the same from
//       every firing direction.
//     - balls 6 cm (were 0.61 m long, 4 cm thick), 122 per model on the 37 mm, 200 on the 76 mm (were 36 / 60).
//     - past the range end the chance is tapered: real chance x ((END - d) / (END - range end))^2, one narrow
//       layer (0.7 of the half-width, was 1.6), so kills past the range end are rare and stop before 1.5 x.
//     - test print ROBZ-TEST robz_ring_kill_row in the test copy of human.inc: each ring kill on the 76 mm lane
//       prints its row and distance, so the log shows where men die.
//   Fifth build, same day. Owner, asked what the canister should do past the range end (Set 73.3: as built,
//   nothing, or a rarer chance out to 1.5 x): "73.3 rarer":
//     - with chance steps of 0.05 the tapered chance fell to nothing at about 1.2 x the range end. Past the range
//       end the chance is now kept in steps of 0.01 below 0.05 (P_FINE), so a small chance lives on to nearly
//       1.5 x: every ring past the range end keeps at least 0.01, up to the last ring that touches 1.5 x; beyond
//       that there is nothing. Four new ring codes 0.000101-0.000104 (p 0.01-0.04) get their bands in the test copy of human.inc
//       (section 8). The bands of these codes are 0.000001 apart (the others 0.000005) [T].
//   Sixth build, same day. Owner: "Keep canister as it is. Drop the balls but keep the dust fx.":
//     - the carriers carry no ball meshes any more (SHOW_BALLS false): bare bone basis, as in the second build. The
//       four .mdl files of the third to fifth build stay in the sub-mod, unused.
//     - the dirt kicks at every ring are on again (RING_LOOK true; they had been off since the third build).
//     - ring times, radii, codes and chances are untouched.
//   Seventh build, same day. Owner: "Okay do the sprites. Would there be a way to precalculate where they would hit
//   cheaply to spawn fx?":
//     - the shell tail also throws the REAL ball count (122 / 549) as sprite particles (plain generator, no entity,
//       no script, no damage). Five lobes side by side make the flat pattern (2 w wide, 0.8 w high). Each ball is a
//       short streak along its flight (stage flag trace) and falls with real gravity.
//     - no precalculation: each sprite looks up the ground under it every step (eParticleMover.cpp:67-108) and, on
//       contact, stops and turns into its own dust puff there (stage collided, flag killparticle,
//       eParticleVisualizer.cpp:73-86). Balls that are still in the air at the end of their life just end.
//     - the ring dirt kicks were 20 times too tight: the emit radius is in engine units, 20 per metre
//       (eParticleGenerator.cpp:118-133, read raw at :226), and was written in metres. Now in units.
//     - the ring dirt kicks are off on the 37 mm (RING_DUST) so the sprite puffs are seen alone there; on on the 76.
//     - ring times, radii, codes and chances are untouched.
//   Nothing here ran in the game [T]. The start speed of a carrier (generator speed taken as m/s) is [I]: the
//   stock white phosphorus pieces (speed 12.5, reach about 10-15 m) fit m/s.
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const DRY = process.argv.includes('--dry');
const ROBZ = 'E:/RobZ Realism/robz realism mod 1.31.0/resource/';
const SUB = 'E:/RobZ Realism/robz blast test range/resource/';
const D = '2026-11-30';
const MARK = 'canister_v2 ' + D;
const Q1 = 'owner: "a bit inconsistent even into a group and long range. Also needs to keep going passed max range"';
const Q2 = 'owner: "The actual bullet should not be killing stuff"';
const Q3 = 'owner: "You can drop the smoke trail. All the subzones need to look like an array of bullets fx"';

const rdRaw = f => fs.readFileSync(f, 'latin1');
function rd(f) {                                   // CRLF file -> \n text; refuses mixed line ends
  const t = rdRaw(f);
  if (/[^\r]\n/.test(t)) throw new Error('lone LF in ' + f);
  return t.replace(/\r\n/g, '\n');
}
function wr(f, text) {
  if (text.includes('\r')) throw new Error('CR in text for ' + f);
  if (DRY) { console.log('dry  ' + f + ' (' + text.split('\n').length + ' lines)'); return; }
  fs.mkdirSync(path.dirname(SUB + f), { recursive: true });
  fs.writeFileSync(SUB + f, Buffer.from(text.replace(/\n/g, '\r\n'), 'latin1'));
  console.log('wrote ' + f);
}
function once(t, find, repl, what) {
  const n = t.split(find).length - 1;
  if (n !== 1) throw new Error(`${what}: anchor occurs ${n} times`);
  return t.replace(find, () => repl);
}

// ---------------------------------------------------------------- constants (each with its basis)
const TAU = 2.0;              // s: air drag time constant of a flying body (eRigidBody.cpp:25) [V code]
const STEP = 0.05;            // s: multiplayer time step (mp_quantjob.cpp:175) [V code]
const V_NEAR = 60;            // m/s: slow carrier canister_near_NN, 3 m per step, for the first metres
const V_FAR = 150;            // m/s: fast carrier canister_carrier_NN for the rest; reach 2 x 150 = 300 m
const FIRST = 3.5;            // m: first ring point; its ball (about 1.8 m) stays ahead of the muzzle and the crew
const RANGE_OFFSET = 45, RANGE_SCALE = 1 / 6;            // rangescale group canister (as ringcalc.js)
// guns (as ringcalc.js): N balls, kw = half-width of the pattern per metre, real effective range [I];
// gun = the gun file whose canister block the test copy patches; next = the line that follows the old carrier block
// in dummy.inc. 76 mm added 2026-11-30 (owner: "Setup the 76 cannisters and shrapnel in the test").
const GUNS = {
  37: { N: 122, kw: 0.0875, real_eff: 200, gun: '37mm_m3', next: '; canister_carrier_45: 45 mm canister carrier' },   // US Canister M2
  76: { N: 549, kw: 0.116, real_eff: 300, gun: '76mm_f34', next: '; shrapnel_carrier_76: Soviet Sh-354' },            // Soviet Shch-350
};
const IN_NEAR = 0.9, IN_FAR = 0.7, OUT = 1.6, SPACING = 0.5;   // layer radii in w, ring spacing (ringcalc.js)
const P_MAX_IN = 0.95, P_MAX_OUT = 0.90, P_STEP = 0.05, E_BASE = 0.0001, R1_PAD = 0.01, LIFE_PAD = 0.05;
const END_FACTOR = 1.5;       // owner 2026-11-30: "only have a chance to kill at 150% of max range": the last ring's
                              // inner layer ends at END_FACTOR x the range end (was: real centre chance under 0.05)
const Q4 = 'owner: "need the skeletons to go back to only have a chance to kill at 150% of max range"';
const Q5 = 'owner: "the fx of the shell is there for caniser, which it needs to not be, the actual skeleton of the dummy canister boxes need to look like a giant array of bullets"';
// sixth build (Q9): the ball meshes are gone (SHOW_BALLS), the dirt kicks of the rings are back on (RING_LOOK; they
// were off since the third build). The carriers are bare again: bone basis only, /properties/piece.ext.
const Q9 = 'owner: "Keep canister as it is. Drop the balls but keep the dust fx."';
const RING_LOOK = true;       // dirt kicks at every ring (second build); off in the third to fifth build, on again (Q9)
const SHOW_BALLS = false;     // ball meshes on the carriers (third to fifth build); off (Q9)
// seventh build (Q10): the real ball count as sprite particles from the shell tail; each turns into its own dust puff
// where it meets the ground. Units [V code]: generator speed x 2.5 = m/s (eParticleGenerator.cpp:279-284, 50 units/s
// per data unit, 20 units per m); mover gravity value x 125 = m/s2 downward (eParticleMover.cpp ReadKeyword);
// mover damping = the share of speed kept per 20 ms, so damping = exp(-0.02 / time constant) (:60-63).
const Q10 = 'owner: "Okay do the sprites. Would there be a way to precalculate where they would hit cheaply to spawn fx?"';
const MARK7 = 'canister_v7 ' + D;
const SPRITES = true;         // ball sprites from the tail (Q10)
const RING_DUST = { 37: false, 76: true };   // ring dirt kicks per calibre: off on the 37 mm, so the sprite puffs show alone
const SPR = {
  lobes: [[-0.8, 0.14], [-0.4, 0.22], [0, 0.28], [0.4, 0.22], [0.8, 0.14]],   // [offset to the side in pattern half-widths w, share of the balls]
  cone: 0.4,                  // half-angle of one lobe in w: the half-height of the pattern (lam: 2 w wide x 0.8 w high)
  v: 150, dv: 15,             // m/s: start speed and its spread; the far carrier flies at 150
  g: 9.81,                    // m/s2
  life: [0.75, 0.25],         // lifetime mean and spread, as shares of the time the fastest ball needs to END
  ball: '$/particle/rock', len: [0.5, 0.1], thick: [0.05, 0.01],   // the streak: sprite, length and thickness (sprite scale) [T]
  puff: '$/_bmp/smoke/pil2.ebm', puffScale: [0.25, 0.1], puffTime: 0.8,   // the dust puff a landed ball turns into [T]
};
// the look of a carrier: ball meshes scattered over the pattern cross-section at LOOK_AT of the carrier's stretch.
// Mesh: the game's own shell mesh (0.9 m long, 0.3 m thick), scaled; named by path, not copied.
const BALL_PLY = '/entity/inventory/-ammo/howitzer_shell/howitzer_shell_lod1.ply';
const UNITS = 20;             // engine units per metre
// fourth build (Q6): the mesh is 12.16 units long and 2.70 across (its BNDS box); scaled to a ball of BALL_SIZE m
const Q6 = 'owner: "the bullets in the skeletons are spinning, way to large, and not numerous enough"';
const Q7 = 'owner: "Cannister is also still killing way passed its max range"';
// fifth build (Q8): past the range end a chance under P_STEP is kept in steps of P_FINE instead of being rounded away
const Q8 = 'owner: "73.3 rarer"';
const P_FINE = 0.01;
const MARK5 = 'canister_v5 ' + D;
const MESH_LEN = 12.16, MESH_THICK = 2.70, BALL_SIZE = 0.06;
const BALL_LEN = +(BALL_SIZE * UNITS / MESH_LEN).toFixed(4), BALL_THICK = +(BALL_SIZE * UNITS / MESH_THICK).toFixed(4);
// the cloud is round and level (the carrier is never turned along the shot): radius = the pattern half-width at
// LOOK_AT of the carrier's stretch; height = LOOK_FLAT x that, at most LOOK_DOWN m below the line.
const LOOK_AT = { near: 0.6, far: 0.25 }, LOOK_FLAT = 0.4, LOOK_DOWN = 0.8;
const LOOK_BALLS = { 37: 122, 76: 200 };                 // per model: the real ball count, held under the 255 bone mark
const IN_PAST = 0.7, PAST_SPACING = 0.7;                 // past the range end: one layer of 0.7 w, rings 0.7 diameters apart
const FLOOR_OUT = 0.6, FLOOR_IN = 0.45;                  // least radius in steps of flight (outer, inner layer)
const STEP_FILL = 0.8;        // ring spacing in steps of flight where the pattern is narrower than a step
const FIT_PASSES = 40, W_OUTSIDE = 0.5;
const CLASSES = [2, 3, 4.5, 6.5, 9, 13, 18, 24, 32, 40]; // m: radius classes of the ring look
const cls = R => CLASSES.find(c => c >= R * 0.9) || CLASSES[CLASSES.length - 1];
const clsName = c => 'canister_balls_' + String(c).replace('.', '_');
let DUMMY = rd(ROBZ + 'set/interaction_entity/dummy.inc');   // both calibres and the shrapnel fix work on this text

function build(cal) {
const GUN = GUNS[cal];
const NEAR = { name: 'canister_near_' + cal, v0: V_NEAR }, FAR = { name: 'canister_carrier_' + cal, v0: V_FAR };
// ---------------------------------------------------------------- model
const Rg = RANGE_OFFSET + RANGE_SCALE * GUN.real_eff;    // 78.33 m game
const K = Rg / GUN.real_eff;                             // game m per real m
const P = l => 1 - Math.exp(-l);
const lam = D_ => GUN.N * 0.5 / ((2 * GUN.kw * D_) * (0.8 * GUN.kw * D_));
const q = p => Math.round(p / P_STEP) * P_STEP;
const qPast = p => p < P_STEP - 1e-9 ? +(Math.round(p / P_FINE) * P_FINE).toFixed(2) : q(p);   // fifth build (Q8)
const onGrid = (p, past) => { const s = past && p < P_STEP - 1e-9 ? P_FINE : P_STEP; return Math.abs(p / s - Math.round(p / s)) < 1e-6; };
const speedAt = (c, d) => c.v0 * (1 - d / (c.v0 * TAU));
const stepLen = (c, d) => STEP * speedAt(c, d);          // flight per multiplayer step at distance d
const timeAt = (c, d) => -TAU * Math.log(1 - d / (c.v0 * TAU));
// the far carrier takes over where the outer layer of the real pattern is as wide as its floor
let SWITCH = FIRST; while (OUT * GUN.kw * SWITCH < FLOOR_OUT * stepLen(FAR, SWITCH)) SWITCH += 0.1;
const END = END_FACTOR * Rg;                             // the chance to kill ends here
const carrierAt = d => d < SWITCH ? NEAR : FAR;
// fourth build (Q7): past the range end the real chance is cut down, to nothing at END
const fade = d => d <= Rg ? 1 : Math.max(0, (END - d) / (END - Rg)) ** 2;

const rings = [];
let lastRing = false;
for (let d = FIRST; d <= END + 1e-9;) {
  const c = carrierAt(d), tt = stepLen(c, d), sm = 2 * OUT * GUN.kw * SPACING * d;
  const w = GUN.kw * d, f = Math.min(1, (d - FIRST) / (Rg - FIRST));
  const inW = IN_NEAR - (IN_NEAR - IN_FAR) * f;
  const past = d > Rg;                                   // fourth build: past the range end one narrow layer only
  const rout = past ? Math.max(IN_PAST * w, FLOOR_OUT * tt) : Math.max(OUT * w, FLOOR_OUT * tt), rin = Math.max(inW * w, FLOOR_IN * tt);
  if (!lastRing && past && d + rout > END) {             // no layer may reach beyond END: one last ring that just touches it
    const dF = END / (1 + IN_PAST * GUN.kw);
    if (dF <= rings[rings.length - 1].d + 1) break;
    d = dF; lastRing = true; continue;
  }
  const l = lam(d / K), fd = fade(d);
  const single = past || rin > rout - 0.05;              // both layers at the floor: one layer is enough
  const pe = single ? 0 : Math.min(P_MAX_OUT, q(P(0.5 * l)));
  const pc = Math.min(P_MAX_IN, Math.max(past ? P_FINE : 0, past ? qPast(fd * P(1.5 * l)) : q(single ? fd * P(1.5 * l) : 1 - (1 - P(1.5 * l)) / (1 - pe))));
  rings.push({ c, d, D: d / K, t: timeAt(c, d), rin: single ? rout : rin, rout, pin: pc, pout: pe, single, past });
  if (lastRing) break;
  d += past ? Math.max(STEP_FILL * tt, 2 * rout * PAST_SPACING) : sm < tt ? STEP_FILL * tt : sm;
}
// fit the chances to the real pattern: centre, edge (0.8 w) and outside (1.5 w, target 0; left out where the floor
// is wider than that), every 0.25 m from the first ring to the end
const layersOf = () => {
  const L = [];
  for (const r of rings) {
    if (r.pin > 0) L.push({ cx: r.d, R: r.rin, p: r.pin });
    if (r.pout > 0) L.push({ cx: r.d, R: r.rout, p: r.pout });
  }
  return L;
};
const roll = (L, x, y) => 1 - L.reduce((s, a) => Math.hypot(x - a.cx, y) <= a.R ? s * (1 - a.p) : s, 1);
const samples = [];
for (let x = FIRST; x <= END + 1e-9; x += 0.25) {
  const l = lam(x / K), w = GUN.kw * x, floor = FLOOR_OUT * stepLen(carrierAt(x), x);
  const fd = fade(x);                                    // fourth build: the targets fall off past the range end
  samples.push({ x, y: 0, t: fd * Math.min(P_MAX_IN, P(1.5 * l)), wt: 1 }, { x, y: 0.8 * w, t: fd * Math.min(P_MAX_IN, P(0.5 * l)), wt: 1 });
  if (1.5 * w > floor + 0.2) samples.push({ x, y: 1.5 * w, t: 0, wt: W_OUTSIDE });
}
const err = () => { const L = layersOf(); let s = 0; for (const p of samples) { const e = roll(L, p.x, p.y) - p.t; s += p.wt * e * e; } return s; };
let best = err();
for (let pass = 0; pass < FIT_PASSES; pass++) {
  let moved = false;
  for (const r of rings) for (const key of r.single ? ['pin'] : ['pin', 'pout']) {
    const cap = key === 'pin' ? P_MAX_IN : P_MAX_OUT;
    for (const dlt of r.past ? [P_FINE, -P_FINE, P_STEP, -P_STEP] : [P_STEP, -P_STEP]) {   // fifth build: fine steps past the range end
      const old = r[key], nv = +(old + dlt).toFixed(2);
      if (nv < (r.past ? P_FINE - 1e-9 : 0) || nv > cap + 1e-9 || !onGrid(nv, r.past)) continue;   // past rings keep at least P_FINE
      r[key] = nv; const e = err();
      if (e < best - 1e-12) { best = e; moved = true; } else r[key] = old;
    }
  }
  if (!moved) break;
}
const LAYERS = layersOf();
const E = p => +(E_BASE * (1 + p)).toFixed(7);
const num = x => (+x).toFixed(7).replace(/0+$/, '').replace(/\.$/, '');
const f1 = v => v.toFixed(1), f2 = v => v.toFixed(2), f3 = v => v.toFixed(3);

// ---------------------------------------------------------------- report
console.log(`\n${cal} mm canister v2: range end ${f1(Rg)} m, carriers switch at ${f1(SWITCH)} m, pattern ends at ${f1(END)} m (real ${f1(END / K)} m)`);
console.log(' ring | carrier | game m | real m |  t s  | inner R  p   | outer R  p   | look');
rings.forEach((r, i) => console.log(` ${String(i + 1).padStart(4)} | ${r.c === NEAR ? 'near   ' : 'far    '} | ${f1(r.d).padStart(6)} | ${f1(r.D).padStart(6)} | ${f3(r.t)} | ${f2(r.rin).padStart(5)} ${f2(r.pin)} | ${r.single ? '   -      ' : f2(r.rout).padStart(5) + ' ' + f2(r.pout)} | ${cls(r.rout)}`));
console.log(' game m | real m | real chance centre / edge | game chance centre / edge');
for (const x of [5, 10, 20, 30, 40, 50, 60, 70, 78, 85, 90, 95, 100, 105, 110, 115, 120, 125, 130, 135, 140, 145]) {
  if (x > END) continue;
  const l = lam(x / K), w = GUN.kw * x;
  console.log(` ${String(x).padStart(6)} | ${f1(x / K).padStart(6)} | ${f2(P(1.5 * l))} / ${f2(P(0.5 * l))}               | ${f2(roll(LAYERS, x, 0))} / ${f2(roll(LAYERS, x, 0.8 * w))}${x > Rg ? '   past the range end, taper ' + f2(fade(x)) : ''}`);
}
{ // expected ring kills per shot on the 76 mm lane (5 men across 4 m apart, rows every 7.5 m from 20 to 185 m)
  let inR = 0, out = 0, far = 0;
  for (let x = 20; x <= 185 + 1e-9; x += 7.5) for (const y of [-8, -4, 0, 4, 8]) {
    const p = roll(LAYERS, x, y);
    if (x <= Rg) inR += p; else out += p;
    if (p > 0 && x > far) far = x;
  }
  console.log(` lane (5 across, rows every 7.5 m): expected kills per shot ${f1(inR)} inside the range end, ${f1(out)} past it; farthest row with a chance ${f1(far)} m`);
}
console.log(` blasts per shot: ${LAYERS.length}; fit error ${(best / samples.length).toFixed(4)}`);

// ---------------------------------------------------------------- 1. carrier scripts -> test copy of dummy.inc
function block(c) {
  const mine = rings.filter(r => r.c === c);
  const life = mine[mine.length - 1].t + LIFE_PAD, alertT = +(life + 0.7).toFixed(1);
  const L = [];
  L.push(`; ${c.name}: ${cal} mm canister carrier, ${c === NEAR ? 'near part' : 'far part'} (design C, second test build ${D}; ${Q1}).`);
  L.push(`; Starts at ${c.v0} m/s, slowed by air drag (time constant ${TAU} s), no gravity. Ring at d game m fires at`);
  L.push(`; t = -${TAU} x ln(1 - d / ${c.v0 * TAU}). Rings ${f1(mine[0].d)} to ${f1(mine[mine.length - 1].d)} m; the range end is ${f1(Rg)} m, the pattern is carried on`);
  L.push(`; to ${END_FACTOR} x the range end = ${f1(END)} m (${Q4}). Layer = blastwave of constant energy 0.0001 x (1 + p) inside r0;`);
  L.push(`; human.inc blast_hit reads p back and rolls a kill. ` + (SHOW_BALLS ? `The look is the carrier's own model, an array of balls (${c.name}.mdl).` : `The carrier is not seen` + (RING_DUST[cal] ? `; each ring shows dirt kicks (${Q9}).` : `. No ring dirt kicks on this calibre: the ball sprites of the shell tail make their own dust (${MARK7}, ${Q10}).`)));
  L.push(`; Source: build/canister_v2.js of the blast test range. Not run in the game [T].`);
  L.push(`{"${c.name}"`);
  L.push('\t{on spawn');
  L.push('\t\t{gravity 0}\t\t\t; flies level (eIA_GameEntity.cpp:281-294) [T]');
  L.push(`\t\t{delay ${alertT}\t; ALERT robz_canister_carrier_not_deleted (notes/robz-script-alerts.md): the carrier deletes itself at ${f3(life)} s; this timer dies with it, so it runs only if the carrier still lives. Alert only`);
  L.push(`\t\t\t{con "ROBZ-ALERT robz_canister_carrier_not_deleted: ${c.name} still alive ${alertT} s after its spawn, past its ${f3(life)} s end, in dummy.inc ${c.name} on spawn"}`);
  L.push('\t\t}');
  for (const r of mine) {
    const i = rings.indexOf(r) + 1;
    if (r.pin <= 0 && r.pout <= 0) continue;               // fourth build: the taper left this ring no chance; the carrier flies on, harmless
    L.push(`\t\t{delay ${f3(r.t)}\t\t; ring ${i}: ${f1(r.d)} m game = real ${f1(r.D)} m${r.d > Rg ? ' (past the range end: one narrow layer, chance tapered, ' + Q7 + '; steps of 0.01 under 0.05, ' + Q8 + ')' : ''}`);
    if (r.pin > 0) L.push(`\t\t\t{blastwave c4 ${num(E(r.pin))} r0 ${f2(r.rin)} r1 ${f2(r.rin + R1_PAD)}}\t; ${r.single ? 'one layer' : 'inner'}, p ${f2(r.pin)}`);
    if (r.pout > 0) L.push(`\t\t\t{blastwave c4 ${num(E(r.pout))} r0 ${f2(r.rout)} r1 ${f2(r.rout + R1_PAD)}}\t; outer, p ${f2(r.pout)}`);
    if (RING_LOOK && RING_DUST[cal]) L.push(`\t\t\t{spawn "${clsName(cls(r.rout))}"}\t; the look of this ring (${Q3}) ${D}`);
    L.push('\t\t}');
  }
  L.push(`\t\t{delay ${f3(life)}\t\t; after the last ring + ${LIFE_PAD} s`);
  L.push('\t\t\t{delete}');
  L.push('\t\t}');
  L.push('\t}');
  L.push('\t{on contact\t\t\t; a wall, sandbag, vehicle, gun or tree (collider "stuff"): the rest of the pattern is stopped');
  L.push('\t\t{delete}');
  L.push('\t}');
  L.push('\t{on ground_hit');
  L.push('\t\t{delete}');
  L.push('\t}');
  L.push('}');
  L.push('');
  return L.join('\n');
}
{
  const a = `; canister_carrier_${cal}: ${cal} mm canister carrier (design C, 2026-11-29).`, b = GUN.next;
  if (DUMMY.split(a).length !== 2 || DUMMY.split(b).length !== 2) throw new Error('dummy.inc anchors ' + cal);
  const i = DUMMY.indexOf(a), j = DUMMY.indexOf(b);
  DUMMY = DUMMY.slice(0, i) + block(NEAR) + '\n' + block(FAR) + '\n' + DUMMY.slice(j);
}

// ---------------------------------------------------------------- 2. the near carrier entity
//    and the look of both carriers: a model with an array of ball meshes under the bone "basis" (third build)
{
  const src = rd(ROBZ + `entity/service/slicer/${FAR.name}.def`);
  if (!src.includes(FAR.name)) throw new Error('carrier def');
  let seed = cal * 7919;                                 // fixed scatter: the same model on every build
  const rnd = () => { seed = (seed * 1103515245 + 12345) % 2147483648; return seed / 2147483648; };
  for (const [key, c] of [['near', NEAR], ['far', FAR]]) {
    const mine = rings.filter(r => r.c === c), d0 = mine[0].d, d1 = mine[mine.length - 1].d;
    const at = d0 + LOOK_AT[key] * (d1 - d0), w = GUN.kw * at, h = LOOK_FLAT * w, n = LOOK_BALLS[cal];
    if (!SHOW_BALLS) {                                     // sixth build (Q9): bare carrier, no model of its own
      const keep = '{extension "/properties/piece.ext"}\t; basis bone only, as the other slicer pieces';
      let t = once(src, keep, keep + ` | TEST ${MARK} (${Q9}): no ball meshes any more (third to fifth build: ${c.name}.mdl, now unused)`, 'carrier def extension');
      t = `; TEST COPY (${MARK}) of the RobZ ${FAR.name}.def` + (c === NEAR ? ` under the name ${NEAR.name}, the slow carrier of the first metres` : '') + `: no model of its own, it is not seen.\n` +
        `; Its script is {"${c.name}"} in the test copy of set/interaction_entity/dummy.inc.\n` + t;
      wr(`entity/service/slicer/${c.name}.def`, t);
      continue;
    }
    const bones = [];
    while (bones.length < n) {
      const x = (2 * rnd() - 1) * w, y = (2 * rnd() - 1) * w, z = (2 * rnd() - 1) * h;
      if ((x * x + y * y) / (w * w) + (z / h) ** 2 > 1 || z < -LOOK_DOWN) continue;   // inside the round cloud, not under the ground
      const u = v => (v * UNITS).toFixed(1);
      bones.push(`\t\t{bone "ball${String(bones.length + 1).padStart(3, '0')}"
\t\t\t{Matrix34
\t\t\t\t${BALL_LEN}\t0\t0
\t\t\t\t0\t${BALL_THICK}\t0
\t\t\t\t0\t0\t${BALL_THICK}
\t\t\t\t${u(x)}\t${u(y)}\t${u(z)}
\t\t\t}
\t\t\t{VolumeView "${BALL_PLY}"}
\t\t}`);
    }
    wr(`entity/service/slicer/${c.name}.mdl`,
`; ${c.name}.mdl: TEST ONLY (${MARK}, build/canister_v2.js). The look of the ${cal} mm canister carrier ${c.name}
; (${Q5}):
; Fourth build (${Q6}):
; ${n} balls of ${BALL_SIZE * 100} cm in a round, level cloud ${f1(2 * w)} m across and up to ${f1(2 * h)} m high (the pattern width at ${f1(at)} m; this
; carrier flies ${f1(d0)} to ${f1(d1)} m). Round because the engine does not turn the carrier along the shot: it looks the
; same from every firing direction. The mesh is the game's own shell mesh, scaled, named by path. The width is
; fixed: a model cannot grow in flight. Units of 1/20 m. Not run in the game [T].
{Skeleton
\t{bone "basis"
\t\t{Matrix34
\t\t\t1\t0\t0
\t\t\t0\t-1\t0
\t\t\t0\t0\t1
\t\t\t0\t0\t0
\t\t}
${bones.join('\n')}
\t}
}
`);
    let t = once(src, '{extension "/properties/piece.ext"}\t; basis bone only, as the other slicer pieces',
      `{extension "${c.name}.mdl"}\t; TEST ${MARK} (${Q5}): the bone basis with an array of ball meshes; was /properties/piece.ext (basis bone only)`, 'carrier def extension');
    t = `; TEST COPY (${MARK}) of the RobZ ${FAR.name}.def` + (c === NEAR ? ` under the name ${NEAR.name}, the slow carrier of the first metres` : '') + `: its model is ${c.name}.mdl, an array of balls.\n` +
      `; Its script is {"${c.name}"} in the test copy of set/interaction_entity/dummy.inc.\n` + t;
    wr(`entity/service/slicer/${c.name}.def`, t);
  }
}

// ---------------------------------------------------------------- 3. the tail: both carriers, no smoke trail
{
  const gen = (view, c) => {
    const mine = rings.filter(r => r.c === c), life = mine[mine.length - 1].t + LIFE_PAD;
    return `	{particleview "${view}"
		{entitygenerator
			{emissionarea
				{alpha0 0}	; along the shell's line
				{alpha1 0}
				{radius 0}	; ${D} (${Q6}): the push goes through the carrier's centre, so it cannot spin; was 0.01 (a random point 0.01 m off the centre) |
			}
			{particleinit
				{speed ${c.v0}}	; m/s at the start; air drag slows it (time constant ${TAU} s), ring times allow for that
				{lifetime ${f3(life)}}	; s
			}
			{entity "${c.name}"}	; ${D} (${Q3}): no smoke trail any more
			{totalparticles 1}	; one carrier per shot
			{particlesinblock 1}
			{timetolive 0.05}	; emits at the muzzle only
		}
	}`;
  };
  // seventh build (Q10): the real ball count as sprites, five lobes side by side
  const DEG = 180 / Math.PI, wDeg = Math.atan(GUN.kw) * DEG, A = SPR.cone * wDeg;
  const counts = SPR.lobes.map(l => Math.round(GUN.N * l[1]));
  counts[2] += GUN.N - counts.reduce((a, b) => a + b, 0);                    // the centre lobe takes the rounding rest
  const tMax = -TAU * Math.log(1 - END / ((SPR.v + SPR.dv) * TAU));          // the fastest ball reaches END at this time
  const damp = Math.exp(-0.02 / TAU);
  const n4 = v => String(+v.toFixed(4));
  const spr = (i) => {
    const side = SPR.lobes[i][0] * wDeg, n = counts[i];
    return `	{particleview "balls_${i + 1}"	; TEST ${MARK7} (${Q10}): ${n} of the ${GUN.N} balls, lobe ${i + 1} of ${SPR.lobes.length}
		{generator
			{emissionarea
				{radius 0}	; all from the point of the shell
				{alpha0 0}
				{alpha1 ${n4(A / 2)} ${n4(A / 2)}}	; degrees off the line of the lobe: 0 to ${f2(A)} (${SPR.cone} of the pattern half-width angle ${f2(wDeg)})
				{psi ${n4(side)} 0}	; degrees to the side of the line of the shell
			}
			{particleinit
				{speed ${n4(SPR.v / 2.5)} ${n4(SPR.dv / 2.5)}}	; x 2.5 = m/s: ${SPR.v} +- ${SPR.dv}
				{lifetime ${f3(SPR.life[0] * tMax)} ${f3(SPR.life[1] * tMax)}}	; s: the fastest ball ends at ${f1(END)} m at the latest
			}
			{totalparticles ${n}}
			{particlesinblock ${n}}	; all in the first step
			{timetolive 0.05}
		}
		{mover
			{gravity
				{value ${n4(SPR.g / 125)}}	; x 125 = m/s2: ${SPR.g}
			}
			{damping ${n4(damp)}}	; air drag, time constant ${TAU} s as the carriers
			{collisions
				{terrain}	; one ground height lookup per ball and step
				{once}
				{restitution 0}
			}
			{nodependonwind}
		}
		{visualizer
			{stage initial
				{flags trace }	; drawn as a streak along its flight
				{sprite "${SPR.ball}"
					{timer
						{mode play }
						{duration -1}
					}
					{scalex ${SPR.len[0]} ${SPR.len[1]}}
					{scaley ${SPR.thick[0]} ${SPR.thick[1]}}
					{visibility 1}
				}
			}
			{stage collided
				{flags killparticle }	; on the ground: the ball stops and becomes this puff
				{sprite "${SPR.puff}"
					{timer
						{mode play }
						{duration ${SPR.puffTime}}
					}
					{visibility 1
						{linear
							{min 1 0.5}
							{max 0}
						}
					}
					{scale ${SPR.puffScale[0]} ${SPR.puffScale[1]}}
					{preturn -90}
				}
			}
		}
	}`;
  };
  const sprViews = SPRITES ? '\n' + SPR.lobes.map((l, i) => spr(i)).join('\n') : '';
  if (SPRITES) console.log(`${cal} mm ball sprites: ${counts.join(' + ')} = ${GUN.N}, lobe half-angle ${f2(A)} deg at ${SPR.lobes.map(l => f2(l[0] * wDeg)).join(' ')} deg, life ${f3((SPR.life[0] - SPR.life[1]) * tMax)}-${f3((SPR.life[0] + SPR.life[1]) * tMax)} s`);
  wr(`entity/fx/weapon/canister_tail_${cal}.def`,
`; TEST COPY of RobZ entity/fx/weapon/canister_tail_${cal}.def (${MARK}, build/canister_v2.js).
; Tail fx of the ${cal} mm canister shell. Emits two carriers along the line of the shell: ${NEAR.name} (${V_NEAR} m/s, rings
; ${f1(FIRST)} to ${f1(SWITCH)} m) and ${FAR.name} (${V_FAR} m/s, rings from there to ${f1(END)} m). No smoke trail.
` + (SPRITES ? `; TEST ${MARK7} (${Q10}): views balls_1 to balls_${SPR.lobes.length} throw the real ball count, ${GUN.N}, as sprite particles: no entity,
; no script, no damage (the rings of the carriers do the killing). Each ball is a short streak; where it meets the ground it
; stops and turns into a dust puff. Balls still in the air at the end of their life just end. Not run in the game.
` : '') + `{fx
${gen('near', NEAR)}
${gen('carrier', FAR)}${sprViews}
}
`);
}
}   // build(cal)
for (const cal of Object.keys(GUNS)) build(+cal);

// ---------------------------------------------------------------- 3b. shrapnel_carrier_76: the same air drag in its times
// 2026-11-30 (owner: "Setup the 76 cannisters and shrapnel in the test"). The stage 1 shrapnel carrier was timed as
// d = 100 x t without drag, so its burst (89.2 m) and every ring fired short. Test copy: the tail starts it at
// 200 m/s (reach 400 m; at 100 m/s the last ring at 140 m would come 2.4 s after the shot) and every delay of the
// block becomes t = -2 x ln(1 - d / 400) with d = 100 x the old delay. Gravity is set so the drop at the burst is
// the old one (0.127 m): drop = g x 2 x (t - 2 x (1 - exp(-t / 2))). Rings, radii and chances are not changed: the
// rings near the burst are still narrower than a step of flight (holes possible, as the first canister) [T].
{
  const V = 200, a = '{"shrapnel_carrier_76"\n', b = '; shrapnel_carrier_76l11: Soviet Sh-354';
  if (DUMMY.split(a).length !== 2 || DUMMY.split(b).length !== 2) throw new Error('shrapnel anchors');
  const i = DUMMY.indexOf(a), j = DUMMY.indexOf(b);
  const tNew = old => -TAU * Math.log(1 - 100 * old / (V * TAU));
  const tb = tNew(0.892), drop = 0.5 * 0.3182 * 0.892 * 0.892, g = drop / (TAU * (tb - TAU * (1 - Math.exp(-tb / TAU))));
  let blk = DUMMY.slice(i, j), n = 0;
  blk = once(blk, '{gravity 0.3182}', `{gravity ${g.toFixed(4)}}\t; TEST ${MARK}: the same drop at the burst with the start speed ${V} and the air drag; was 0.3182 |`, 'shrapnel gravity');
  const end = tNew(1.450), alertT = +(end + 0.7).toFixed(1);
  blk = blk.replace(/\{delay ([0-9.]+)/g, (m, x) => { n++; return '{delay ' + (x === '1.95' ? String(alertT) : tNew(+x).toFixed(3)); });
  if (n !== 22) throw new Error('shrapnel delays: ' + n);
  blk = blk.split('1.95 s').join(alertT + ' s').split('1.450 s').join(end.toFixed(3) + ' s').split('0.892 s').join(tb.toFixed(3) + ' s');
  DUMMY = DUMMY.slice(0, i) + `; TEST ${MARK} (owner: "Setup the 76 cannisters and shrapnel in the test"): the delays of this block are remapped for the air drag,\n` +
    `; t = -2 x ln(1 - d / ${V * TAU}) with the tail speed ${V} (test copy of shrapnel_tail_76.def); the burst is at ${tb.toFixed(3)} s. Distances in the comments hold.\n` + blk + DUMMY.slice(j);
  let t = rd(ROBZ + 'entity/fx/weapon/shrapnel_tail_76.def');
  t = once(t, '{speed 100}', `{speed ${V}}`, 'shrapnel tail speed');
  t = once(t, '{lifetime 1.45}', `{lifetime ${end.toFixed(3)}}`, 'shrapnel tail lifetime');
  wr('entity/fx/weapon/shrapnel_tail_76.def', `; TEST COPY of RobZ entity/fx/weapon/shrapnel_tail_76.def (${MARK}): start speed ${V} (was 100), lifetime ${end.toFixed(3)} (was 1.45); the old comments on those two lines are out of date here.\n` + t);
  console.log(`\nshrapnel_carrier_76: start ${V} m/s, burst at ${tb.toFixed(3)} s, last ring ${tNew(1.398).toFixed(3)} s, end ${end.toFixed(3)} s, gravity ${g.toFixed(4)}`);
}
wr('set/interaction_entity/dummy.inc', `; TEST COPY of RobZ set/interaction_entity/dummy.inc: the 37 and 76 mm canister carrier blocks are replaced by two blocks each and the delays of shrapnel_carrier_76 are remapped (${MARK}, build/canister_v2.js)\n` + DUMMY);

// ---------------------------------------------------------------- 4. the look of a ring: dirt kicks over the ring
//    (second build; off in the third build, RING_LOOK: the files written earlier stay in the sub-mod, unused)
if (RING_LOOK) {
  const src = rd(ROBZ + 'entity/fx/detonation/ex_bul_sm.def');
  const cut = (start) => {                           // one {...} block from its opening brace, braces counted
    const i = src.indexOf(start);
    if (i < 0 || src.indexOf(start, i + 1) >= 0) throw new Error('ex_bul_sm block ' + JSON.stringify(start));
    let n = 0;
    for (let k = i; k < src.length; k++) {
      if (src[k] === '{') n++;
      else if (src[k] === '}' && --n === 0) return src.slice(i, k + 1);
    }
    throw new Error('unclosed block');
  };
  const puff0 = cut('{#+ particleview\n'), dirt0 = cut('{#+ particleview dirt\n');
  for (const R of CLASSES) {
    const h = +(R / 2).toFixed(2), nPuff = Math.max(4, Math.min(12, Math.round(3 + R / 2))), nDirt = Math.max(14, Math.min(60, Math.round(10 + 2.5 * R)));
    // seventh build: the emit radius is in engine units (20 per m); h was written in metres, so the dust of a ring
    // sat within a twentieth of the ring. hu = the same half radius in units.
    const hu = +(h * UNITS).toFixed(1);
    let puff = once(puff0, '{radius 0.1 0.1}', `{radius ${hu} ${hu}}`, 'puff radius');
    puff = once(puff, '{totalparticles 2}', `{totalparticles ${nPuff}}`, 'puff count');
    let dirt = once(dirt0, '{radius 0}', `{radius ${hu} ${hu}}`, 'dirt radius');
    dirt = once(dirt, '{totalparticles 10}', `{totalparticles ${nDirt}}`, 'dirt count');
    dirt = once(dirt, '{particlesinblock 10}', `{particlesinblock ${nDirt}}`, 'dirt block');
    wr(`entity/fx/weapon/${clsName(R)}.def`,
`; ${clsName(R)}.def: TEST ONLY (${MARK}, build/canister_v2.js). The look of one canister ring of up to ${R} m radius
; (${Q3}): ${nDirt} dirt kicks and ${nPuff} small puffs scattered over a level disk of ${R} m radius around the ring point.
; The two views are the small bullet strike of RobZ (entity/fx/detonation/ex_bul_sm.def), spread over the ring;
; no sound and no ground mark. Spawned by the carrier scripts in the test copy of dummy.inc at each ring.
; TEST ${MARK7}: the emit radius is in engine units, 20 per metre: ${hu} +- ${hu} = 0 to ${R} m. It was written as ${h} ${h} before,
; which kept all the dust of a ring within ${(R / UNITS).toFixed(2)} m of its centre.
{fx
	${puff}
	${dirt}
}
`);
  }
}

// ---------------------------------------------------------------- 5. the gun copy: harmless, slower shell
for (const cal of Object.keys(GUNS)) {
  const f = 'set/stuff/gun/' + GUNS[cal].gun;
  // the 37 mm copy exists (canister_test.js, fuze_test.js); other guns are copied from RobZ here (the loose tree has
  // the tail bone "root", the packed copy in the game does not)
  let t = fs.existsSync(SUB + f) ? rd(SUB + f) : `; TEST COPY of RobZ ${f} (blast test range, ${MARK}, build/canister_v2.js)\n` + rd(ROBZ + f);
  if (t.split(MARK).length > 2) { console.log('kept  ' + f + ' (already patched)'); continue; }
  t = once(t, '\t\t{healthDamage 500}\t; the man the shell itself strikes dies 2026-11-29',
    `\t\t{healthDamage 0}\t; ${MARK} (${Q2}): the shell itself harms nobody, the rings do all the killing. Was 500 (the man the shell itself strikes dies 2026-11-29)`, 'gun healthDamage');
  const at = t.indexOf('{parameters "canister"'), m = /\t\t\{speed (\d+)\}\t; ([^\n]*)/.exec(t.slice(at));
  if (at < 0 || !m) throw new Error('gun speed ' + f);
  t = t.slice(0, at) + t.slice(at).replace(m[0], () => `\t\t{speed 150}\t; TEST ${MARK} (${Q1}): the carriers start where the shell is on the first step of its tail, up to one step of shell flight past the muzzle (${(m[1] * 0.05).toFixed(0)} m at ${m[1]} m/s in multiplayer, 7.5 m at 150) [I]. Was ${m[1]} | ${m[2]}`);
  wr(f, t);
}

// ---------------------------------------------------------------- 5b. third build: the flying shell has no model
{
  wr('entity/inventory/-ammo/canister_shot/canister_shot.def',
`; canister_shot.def: TEST ONLY (${MARK}, build/canister_v2.js). The flying canister shell without a model
; (${Q5}). Named as the bullet_view of the canister blocks
; of the test gun copies; the tail that starts the carriers hangs on the engine's bone "root". Not run in the game [T].
{game_entity
\t{lodclass "stuff_small"}
\t{Extension "canister_shot.mdl"}
\t{constrain none}
\t{fogable never}
}
`);
  wr('entity/inventory/-ammo/canister_shot/canister_shot.mdl',
`; canister_shot.mdl: TEST ONLY (${MARK}). One bone, no mesh: the flying canister shell is not shown.
{Skeleton
\t{bone "canister_shot"
\t\t{Orientation
\t\t\t1\t0\t0
\t\t\t0\t-1\t0
\t\t\t0\t0\t1
\t\t}
\t}
}
`);
  for (const cal of Object.keys(GUNS)) {
    const f = 'set/stuff/gun/' + GUNS[cal].gun, a = `{bullet_view "howitzer_shell" {tail "canister_tail_${cal}" "root"}}`;
    const b = `{bullet_view "canister_shot" {tail "canister_tail_${cal}" "root"}}`;
    let t = DRY && !fs.existsSync(SUB + f) ? '' : rd(SUB + f);
    if (t.includes(b)) { console.log('kept  ' + f + ' (shell view already canister_shot)'); continue; }
    if (DRY && !t) continue;
    t = once(t, a, b + `\t; TEST ${MARK} (${Q5}): the flying shell has no model (entity canister_shot); was howitzer_shell |`, 'gun bullet_view ' + f);
    wr(f, t);
  }
  // 76 mm field gun for the shrapnel test (owner: "sharpnel needs an artillery piece to test"): the loose RobZ file as
  // it is (it has the tail bone "root"; the packed main mod in the game still has "basis", so no carrier there)
  for (const g of ['76mm_zis3']) {
    const t = rd(ROBZ + 'set/stuff/gun/' + g);
    if (!t.includes('{tail "shrapnel_tail_76" "root"}')) throw new Error(g + ': no shrapnel tail on the bone root');
    wr('set/stuff/gun/' + g, `; TEST COPY of RobZ set/stuff/gun/${g}, unchanged (blast test range, ${MARK}, build/canister_v2.js): owner "sharpnel needs an artillery piece to test"\n` + t);
  }
}

// ---------------------------------------------------------------- 5c. ninth build: the shell crawls
// Owner 2026-11-30: "hard stop them at 1.5x range." The pattern is made to end at 1.5 x range (last ring 142.5 m on the
// 76 mm), but game.log showed it BEGINNING anywhere from 0 to 165 m out, so it ended far past that. The carriers are born
// where the shell is when its tail first runs, and that moment came up to about 1.1 s late (cause not found; an emitter
// that stands still, as in every stock effect, never shows such a wait). The shell flew 150 m/s. Here it gets 5 m/s, so
// the same wait puts the carriers at most about 5 m out. Its gravity is scaled by (5 / 150) squared, which keeps the
// same flight line, so the gun aims as before. The shell is harmless and has no model (5, 5b); it now takes about 20 s
// to cross the range. Not run in the game [T]: aim at moving men (the lead grows with the flight time) is the open risk.
{
  const V_SHELL = 5, G_GUN = 1.5, MARK9 = 'canister_v9 ' + D, Q12 = 'owner: "hard stop them at 1.5x range."';
  const g = +(G_GUN * (V_SHELL / 150) ** 2).toFixed(6);
  for (const cal of Object.keys(GUNS)) {
    const f = 'set/stuff/gun/' + GUNS[cal].gun;
    let t = DRY && !fs.existsSync(SUB + f) ? '' : rd(SUB + f);
    if (!t) continue;
    if (t.includes(MARK9)) { console.log('kept  ' + f + ' (shell speed already ' + V_SHELL + ')'); continue; }
    const at = t.indexOf('{parameters "canister"');
    if (at < 0) throw new Error('5c: no canister block in ' + f);
    const end = t.indexOf('\n\t}', at), block = t.slice(at, end);
    const m = /\t\t\{speed 150\}\t; ([^\n]*)/.exec(block);
    if (end < 0 || !m || block.split('{speed ').length !== 2) throw new Error('5c: shell speed line in ' + f);
    if (block.includes('{gravity ')) throw new Error('5c: the canister block of ' + f + ' has a gravity already');
    if (!/\("range_(short|minimum)"\)/.test(t.slice(0, at))) throw new Error('5c: range macro (gravity ' + G_GUN + ') not found in ' + f);
    const repl = '\t\t{speed ' + V_SHELL + '}\t; TEST ' + MARK9 + ' (' + Q12 + '): the shell crawls. The carriers are born where the shell is when its tail first runs; in the game that was up to 165 m out with the shell at 150 m/s, so the pattern, made to end at 1.5 x range, ended far past it. At ' + V_SHELL + ' m/s the same wait puts them at most about 5 m out. Was 150 | ' + m[1] +
      '\n\t\t{gravity ' + g + '}\t; TEST ' + MARK9 + ' (' + Q12 + '): ' + G_GUN + ' x (' + V_SHELL + ' / 150) squared, the same flight line at the lower speed. Was ' + G_GUN + ' from the range macro of the gun';
    t = t.slice(0, at) + block.replace(m[0], () => repl) + t.slice(end);
    wr(f, t);
  }
}

// ---------------------------------------------------------------- 6. human.inc copy: a canister shell does nothing to a man
{
  const f = 'set/interaction_entity/human.inc';
  let t = rd(SUB + f);
  if (t.includes(MARK)) console.log('kept  ' + f + ' (already patched)');
  else {
    t = once(t, '\t\t{if stuff "shell fg"\n\t\t\t{bullet_detonate}\n\t\t\telse stuff "bazooka"',
      `\t\t{if stuff "canister"\t; TEST ${MARK} (${Q2}): the canister shell does nothing to the man it strikes; the rings of its carriers do the killing\n` +
      '\t\t\t{kill_flags reset}\n\t\t\telse stuff "shell fg"\n\t\t\t{bullet_detonate}\n\t\t\telse stuff "bazooka"', 'human.inc bullet_hit');
    wr(f, t);
  }
}
// ---------------------------------------------------------------- 7. human.inc copy: ring kills print their lane row
// Fourth build (${Q7}). TEST print, not an alert: ROBZ-TEST robz_ring_kill_row (notes/robz-script-alerts.md). A ring
// kill (canister or shrapnel carrier) on a living man of the 76 mm lane prints the row and its distance from the T-34
// muzzle. Tags rb_l76_rNN come from build/lane76.js (23 rows, 20 to 185 m, every 7.5 m). One or two tag tests per kill.
{
  const f = 'set/interaction_entity/human.inc', MARK4 = 'canister_v4 ' + D;
  let t = rd(SUB + f);
  if (t.includes(MARK4)) console.log('kept  ' + f + ' (row prints already there)');
  else {
    const rows = [];
    for (let i = 0; i < 23; i++) {
      const n = String(i + 1).padStart(2, '0'), d = (20 + 7.5 * i).toFixed(1);
      rows.push(`\t\t\t${i ? 'else ' : '{if '}tagged "rb_l76_r${n}" {con "ROBZ-TEST robz_ring_kill_row: ring kill on the 76 mm lane, row ${n}, ${d} m from the muzzle"}`);
    }
    t = once(t, '\t{on "canister_kill"\n\t\t{health_damage_count 500\n',
      `\t{on "canister_kill"\n\t\t{if tagged "rb_l76_men"\t; TEST ${MARK4} (owner: "Cannister is also still killing way passed its max range"): print where a ring kill lands on the 76 mm lane. Test print robz_ring_kill_row, notes/robz-script-alerts.md. Changes nothing\n` +
      '\t\t\t{if not dead\n\t' + rows.join('\n\t') + '\n\t\t\t\t}\n\t\t\t}\n\t\t}\n\t\t{health_damage_count 500\n', 'human.inc canister_kill');
    wr(f, t);
  }
}
// ---------------------------------------------------------------- 8. human.inc copy: fine ring bands under p 0.05
// Fifth build (Q8). The carriers past the range end now carry codes 0.000101-0.000104 (p 0.01-0.04). The lowest band
// of canister_ring (p 0.05, from 0.0001025) is split into five; thresholds sit halfway between two codes. The alert
// robz_canister_ring_no_band keeps its name; its range is now 0.0001-0.0001005 (notes/robz-script-alerts.md).
{
  const f = 'set/interaction_entity/human.inc';
  let t = rd(SUB + f);
  if (t.includes(MARK5)) console.log('kept  ' + f + ' (fine ring bands already there)');
  else {
    const note = `TEST ${MARK5} (${Q8}): fine ring codes past the range end`;
    t = once(t, '\t\t\telse min_energy 0.0001025 {if rand 0.05 {call "canister_kill"}}\t; code 0.000105 = p 0.05\n',
      `\t\t\telse min_energy 0.0001045 {if rand 0.05 {call "canister_kill"}}\t; code 0.000105 = p 0.05. ${note}: this band began at 0.0001025\n` +
      `\t\t\telse min_energy 0.0001035 {if rand 0.04 {call "canister_kill"}}\t; code 0.000104 = p 0.04. ${note}\n` +
      `\t\t\telse min_energy 0.0001025 {if rand 0.03 {call "canister_kill"}}\t; code 0.000103 = p 0.03. ${note}\n` +
      `\t\t\telse min_energy 0.0001015 {if rand 0.02 {call "canister_kill"}}\t; code 0.000102 = p 0.02. ${note}\n` +
      `\t\t\telse min_energy 0.0001005 {if rand 0.01 {call "canister_kill"}}\t; code 0.000101 = p 0.01. ${note}\n`, 'human.inc lowest ring band');
    t = once(t, 'energy 0.0001-0.0001025, below the lowest ring code', 'energy 0.0001-0.0001005 (was 0.0001-0.0001025 before the fine codes of ' + MARK5 + '), below the lowest ring code', 'human.inc no_band comment');
    t = once(t, 'sourceless blast of 0.0001-0.0001025 on a man matches no ring band', 'sourceless blast of 0.0001-0.0001005 on a man matches no ring band', 'human.inc no_band alert text');
    wr(f, t);
  }
}
console.log(DRY ? 'dry run: nothing written' : 'done');

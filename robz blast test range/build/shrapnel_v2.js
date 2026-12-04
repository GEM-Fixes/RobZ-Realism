// ============================================================================================================
// shrapnel_v2.js: shrapnel plan 2 on the RobZ blast test range (2026-11-30)
//   node shrapnel_v2.js [--dry]      run it AFTER canister_v2.js (it patches that script's human.inc and
//                                    76mm_zis3 copies) and after fuze_test.js (entity.set) and lane76.js (0.mi).
//                                    Every part is safe to run twice (marker "shrapnel_v2 2026-11-30").
//
//   Owner 2026-11-30: "The shrapnel is not setup properly for both artillery and indirect. Plan this."
//   then: "build the shrapnel plan". Plan: notes/robz-shrapnel-design.md section 11. Steps 1 and 2 of 11.6 are
//   built here, in this sub-mod only. The main mod is not touched (step 3 waits for the owner).
//
//   How it works in the game:
//     1. The shell flies its own arc. Its tail (shrapnel2_tail_<round>.def) drops one small invisible probe every
//        50 ms, where the shell is, along the shell's flight at that moment (the tail rides the shell's tracer,
//        which the engine turns along the true velocity every step: eBullet.cpp:521-531; the generator emits along
//        that axis: eParticleGenerator.cpp:319-340).
//     2. A probe flies on along the shell's arc and meets the ground where the shell lands (or the wall, tank,
//        gun the shell hits). The probes that fall behind are deleted by their life timer.
//     3. The landing probe spawns a pointer turned along its own velocity: the fall line. From the pointer, node
//        entities are placed along that line and each fires one blast sphere of constant energy. The spheres are
//        the ball cone: from the burst point B, D_BACK metres back up the fall line, on through the landing point.
//        Sphere radius = distance from B x tan(8 degrees). Where the spheres cut the ground, men roll for a ball.
//     4. A man rolls once per burst (tag robz_shr_rolled for 1 s), with the chance coded in the blast energy:
//        E = 0.00005 x (1 + p). Handler "shrapnel_ring" in the test copy of human.inc; the kill itself is the
//        canister one ("canister_kill"), so the lane row prints of the canister build show shrapnel kills too.
//
//   What it writes (new files, this sub-mod only):
//     resource/entity/fx/weapon/shrapnel2_tail_76.def, shrapnel2_tail_lob.def      the probe stream
//     resource/entity/service/robz_test/shrapnel2_probe_76.def, shrapnel2_probe_lob.def, shrapnel2_pointer.def,
//       shrapnel2_node.def
//     resource/set/interaction_entity/robz_shrapnel2.inc                           probe, pointer, node scripts
//     resource/set/stuff/shell/bullet76.rus.robz_shr_lob.ammo                      TEST lob round (slow, high arc)
//   What it patches in place (each anchor must be found once, or the marker must already be there):
//     resource/set/interaction_entity/entity.set     include line for robz_shrapnel2.inc
//     resource/set/interaction_entity/human.inc      blast_hit dispatcher line + handler "shrapnel_ring"
//     resource/set/stuff/gun/76mm_zis3               shrapnel block: new tail; new block "robz_shr_lob"
//     resource/map/single/robz_blast_test/blast_range/0.mi    20 lob rounds for the lane ZiS-3
//
//   Engine facts used (read in the code by Claude, 2026-11-30) [V code]:
//     - emissionarea {speed X}: read x 0.05 (eParticleGenerator.cpp:251-256), then one entity per 1 / rate ms
//       (eParticleGeneratorEntity.cpp:128-131): X = 0.4 gives one probe per 50 ms in single player and multiplayer.
//       No {speed} = one entity and stop; {speed 0} = endless loop, never use.
//     - particleinit {speed}: m/s. {lifetime}: s, a timer that calls the probe script effect "delete" (:106-112).
//     - a flying body has air drag, time constant 2 s (eRigidBody.cpp:25); a shell has none.
//     - a shell falls with 9.81 x {gravity} m/s2 (eBullet.cpp:304-311, 492, 523); script {gravity X} is m/s2
//       (eIA_GameEntity.cpp:281-296).
//     - ground contact of a body is found after the move (eBodySimulator.cpp:95-150): a fast probe is up to
//       speed x step past the true landing point when it is found. So the probe is slower than a fast shell
//       (at most VP_MAX) with its gravity scaled by (probe speed / shell speed)^2: the same arc, flown slower.
//     - spawn ... dir_velocity turns the new entity's X axis along the velocity of the entity running the script
//       (eIA_Generic.cpp:302-307); nested spawns with no_position local_offset x y z sit in that frame, in engine
//       units (20 per metre), and keep their height, also below the ground (eEntitySpawn.cpp:51, 151).
//     - blastwave without options sits at the entity the script runs on (eIA_GameEntity.cpp:300-345).
//   Nothing here ran in the game [T]. Unknowns are listed in the design note 11.5 and in the open items.
//
//   Changed by shrapnel_v3 2026-11-30 (owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"),
//   after the owner fired this build (two probes spawned, none landed, none deleted by its life timer):
//     - helpers, constants, the probe arithmetic and the probe, tail and script texts moved to shrapnel_lib.js;
//     - the probe script now has {on "delete" {delete}} (the {lifetime} timer calls that effect) and bursts on
//       {on grounded on} instead of {on ground_hit} (raised only over 2.5 m/s into the ground). Causes and code
//       lines: the header of shrapnel_lib.js. Every other output of this script is as before.
// ============================================================================================================
'use strict';
const fs = require('fs');
const lib = require('./shrapnel_lib.js');           // shared with shrapnel_v3.js (probe script fixes: see that file)
const { rd, braces, count, clean, L, num, C } = lib;
const DRY = process.argv.includes('--dry');
const ROBZ = 'E:/RobZ Realism/robz realism mod 1.31.0/resource/';
const SUB = 'E:/RobZ Realism/robz blast test range/resource/';
const D = '2026-11-30';
const MARK = 'shrapnel_v2 ' + D;
const Q = 'owner: "build the shrapnel plan"';
const FIX = { fixMark: 'shrapnel_v3 ' + D, fixQ: 'owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"' };
const { wr, written } = lib.writer(SUB, DRY);

// ---------------------------------------------------------------- constants (each with its basis; shared ones in shrapnel_lib.js C)
const { STEP, UNITS, ARM, COVER, P_MAX, P_STEP, E_BASE, MAN } = C;
const HALF_ANGLE = 8;         // degrees: ball cone half-angle (design 11.4) [I]
const D_BACK = 16.5;          // game m: burst point B short of the landing point = 50 real m (design 11.4) [I]
const ZONE = 90.8;            // game m: end of the ball zone from B = 275 real m (stage 1)
const BALLS = 260;            // Sh-354: about 260 lead balls
const CONE = { balls: BALLS, half: HALF_ANGLE, zone: ZONE, dBack: D_BACK };

// rounds: v, g = the gun block's {speed} and {gravity}
const ROUNDS = [
  { id: '76', v: 680, g: 1.5, what: 'ZiS-3 shrapnel round Sh-354 (block "shrapnel" of 76mm_zis3)' },
  { id: 'lob', v: 100, g: 10, what: 'TEST lob round (block "robz_shr_lob" of 76mm_zis3): slow, high arc' },
];
for (const r of ROUNDS) lib.probeNumbers(r);

// ---------------------------------------------------------------- the sphere list (one list for every round)
const SPHERES = lib.sphereList(CONE);
const K = CONE.K;
const P_LIST = [];
for (let p = P_MAX; p > P_STEP / 2; p -= P_STEP) P_LIST.push(+p.toFixed(2));

// ---------------------------------------------------------------- new files: tails, probes, pointer, node
const out = new Map();
for (const r of ROUNDS) {
  out.set(`entity/fx/weapon/${r.tail}.def`, lib.tailDef(r, MARK, Q));
  out.set(`entity/service/robz_test/${r.probe}.def`, lib.probeDef(r, MARK, Q, 'robz_shrapnel2.inc'));
}
for (const [name, what] of [
  ['shrapnel2_pointer', 'pointer at the landing point, X axis along the fall line; the nodes are placed in its frame'],
  ['shrapnel2_node', 'node: one blast sphere of the ball cone is fired at it'],
]) {
  out.set(`entity/service/robz_test/${name}.def`, L([
    `; ${name}.def: TEST ONLY ${what}. Shrapnel plan 2 (${MARK}, ${Q}).`,
    `; Not simulated, no volume, no mesh. Its script {"${name}"} in robz_shrapnel2.inc deletes it after 2 s.`,
    `; Form: robz_test_pointer.def.`,
    `{game_entity`,
    `	{extension "/properties/piece.ext"}	; basis bone only`,
    `	{obstacleID "nothing"}`,
    `}`,
  ]));
}

// ---------------------------------------------------------------- the script include
const inc = [
  `; robz_shrapnel2.inc: TEST ONLY scripts of shrapnel plan 2 (${MARK}, ${Q}).`,
  `; Written by build/shrapnel_v2.js of the blast test range; do not edit by hand. Included by the test copy of entity.set.`,
  `; Plan: notes/robz-shrapnel-design.md section 11. Alerts and test prints: notes/robz-script-alerts.md.`,
  `;`,
  `; A probe is dropped by the shell tail every 50 ms and flies on along the shell arc. Younger than ${ARM} s it is not`,
  `; armed and fires nothing (muzzle safety). Armed, where it meets the ground or a solid thing, it spawns a pointer`,
  `; along its velocity and ${SPHERES.length} blast spheres along that line: the ball cone, from the burst point B (${D_BACK} m back up`,
  `; the line) outward. Sphere radius = distance from B x tan(${HALF_ANGLE} degrees). Energy code E = ${num(E_BASE, 8)} x (1 + p): the`,
  `; chance p that a man inside the sphere is struck by a ball (${BALLS} balls over the cone cross-section, man ${MAN} m2).`,
  `; A man rolls once per burst (human.inc "shrapnel_ring"). Spheres past the landing point sit under the ground:`,
  `; on a flat shot they still reach the surface, on a steep shot they reach nobody.`,
  `;`,
  `; Alerts (named, notes/robz-script-alerts.md): robz_shrapnel2_probe_not_deleted, robz_shrapnel2_probe_second_burst.`,
  `; Test prints (ROBZ-TEST): robz_shrapnel2_probe_spawn, _probe_landed, _probe_contact, _probe_unarmed, _probe_expired,`,
  `; _pointer_spawn.`,
  ``,
];
for (const r of ROUNDS) inc.push(...lib.probeScript(r, SPHERES, CONE, { ...FIX, date: D, q: Q, inc: 'robz_shrapnel2.inc' }));
inc.push(
  `; pointer and node: nothing but their own end. If on spawn does not run on an entity that is not simulated,`,
  `; they stay on the map (invisible, no volume): the pointer print below tells [T].`,
  `{"shrapnel2_pointer"`,
  `\t{on spawn`,
  `\t\t{con "ROBZ-TEST robz_shrapnel2_pointer_spawn: pointer spawned at the landing point; it is deleted in 2 s"}`,
  `\t\t{delay 2`,
  `\t\t\t{delete}`,
  `\t\t}`,
  `\t}`,
  `}`,
  `{"shrapnel2_node"`,
  `\t{on spawn`,
  `\t\t{delay 2`,
  `\t\t\t{delete}`,
  `\t\t}`,
  `\t}`,
  `}`,
);
out.set('set/interaction_entity/robz_shrapnel2.inc', L(inc));

// ---------------------------------------------------------------- new file: the lob test round
out.set('set/stuff/shell/bullet76.rus.robz_shr_lob.ammo', L([
  `; bullet76.rus.robz_shr_lob.ammo: TEST ONLY lob round for shrapnel plan 2 (${MARK}, ${Q}).`,
  `; Item "bullet76 rus robz_shr_lob"; the filling "bullet76 rus" of the ZiS-3 takes it. Its flight is the block`,
  `; {parameters "robz_shr_lob"} in the test copy of set/stuff/gun/76mm_zis3: 100 m/s on a high arc, so the cone`,
  `; can be seen coming down steeply at 50 to 90 m. Values as bullet76.rus.shrapnel.ammo of the main mod.`,
  `{bullet`,
  `\t{tag "ammo small stackable shell_minimum"}`,
  `\t{inventory`,
  `\t\t{size 5 1}`,
  `\t}`,
  `\t{mass 8.2}`,
  `\t{entity "shell_fg_76_zis3"}`,
  `\t{detonationThickness 1}`,
  `}`,
]));

for (const [f, t] of out) wr(f, clean(t, f));

// ---------------------------------------------------------------- patch: entity.set
{
  const f = 'set/interaction_entity/entity.set';
  const t = rd(SUB + f);
  if (t.includes('robz_shrapnel2.inc')) console.log('kept  ' + f + ' (include already there)');
  else {
    const A = '\t(include "robz_test_fuze.inc")\t; TEST ONLY fuze and pierce test set\n';
    count(t, A, 'entity.set include', 1);
    wr(f, t.replace(A, () => A + clean(`\t(include "robz_shrapnel2.inc")\t; TEST ONLY shrapnel plan 2 (${MARK}, ${Q})\n`, f)), t);
  }
}

// ---------------------------------------------------------------- patch: human.inc
{
  const f = 'set/interaction_entity/human.inc';
  const t = rd(SUB + f);
  if (t.includes(MARK)) console.log('kept  ' + f + ' (marker already there)');
  else {
    const A1 = '\t\t\telse min_energy 0.0001\t{call "canister_ring"}\t; ring codes 0.000105-0.000195 2026-11-29\n';
    const A2 = '\t; one ring kill (2026-11-29)';
    count(t, A1, 'human.inc dispatcher line', 1);
    count(t, A2, 'human.inc canister_kill comment', 1);
    const lo = P_LIST[P_LIST.length - 1], hi = P_LIST[0];
    const T = p => num(E_BASE * (1 + p - P_STEP / 2), 8);              // threshold under the code of p
    const top = num(E_BASE * (1 + hi + P_STEP / 2), 8);
    const line = `\t\t\telse min_energy ${num(E_BASE, 8)}\t{call "shrapnel_ring"}\t; TEST ${MARK} (${Q}): sphere codes `
      + `${num(E_BASE * (1 + lo), 8)}-${num(E_BASE * (1 + hi), 8)} of shrapnel plan 2\n`;
    const h = [
      `\t; TEST ${MARK} (${Q}): ball cone of shrapnel plan 2 (robz_shrapnel2.inc). A sourceless blast of`,
      `\t; ${num(E_BASE, 8)}-0.0001 is one sphere of the cone: code E = ${num(E_BASE, 8)} x (1 + p), p = ${lo.toFixed(2)}-${hi.toFixed(2)} in steps of ${P_STEP}; each`,
      `\t; threshold sits halfway between two codes. One roll per man per burst: the first sphere that holds him`,
      `\t; rolls, the tag robz_shr_rolled shuts out the other spheres and a second landed probe for 1 s. Limit: a`,
      `\t; second shrapnel shell on the same man within 1 s does nothing. The kill is the canister one.`,
      `\t{on "shrapnel_ring"`,
      `\t\t{if not tagged "robz_shr_rolled"`,
      `\t\t\t{tags add "robz_shr_rolled"}`,
      `\t\t\t{delay 1 {tags remove "robz_shr_rolled"}}`,
    ];
    P_LIST.forEach((p, i) => {
      const roll = `{if rand ${p.toFixed(2)} {con "ROBZ-TEST robz_shrapnel2_ball_kill: a shrapnel ball roll was won at p ${p.toFixed(2)}"} {call "canister_kill"}}`;
      const note = `\t; code ${num(E_BASE * (1 + p), 8)} = p ${p.toFixed(2)}`;
      if (i === 0) {
        h.push(`\t\t\t{if min_energy ${T(p)} {if min_energy ${top} {con "ROBZ-ALERT robz_shrapnel_ring_code_above_band: sourceless blast of `
          + `${top}-0.0001 on a man, above the top sphere code ${num(E_BASE * (1 + hi), 8)}, taken as p ${hi.toFixed(2)}, in human.inc shrapnel_ring"}} `
          + roll + note + `. ALERT robz_shrapnel_ring_code_above_band (${D}, notes/robz-script-alerts.md)`);
      } else h.push(`\t\t\t\telse min_energy ${T(p)} ${roll}${note}`);
    });
    h.push(
      `\t\t\t\telse\t; ALERT robz_shrapnel_ring_no_band (${D}, notes/robz-script-alerts.md): energy ${num(E_BASE, 8)}-${T(lo)}, below the lowest sphere code`,
      `\t\t\t\t{con "ROBZ-ALERT robz_shrapnel_ring_no_band: sourceless blast of ${num(E_BASE, 8)}-${T(lo)} on a man matches no sphere band, in human.inc shrapnel_ring"}`,
      `\t\t\t}`,
      `\t\t}`,
      `\t}`,
    );
    let n = t.replace(A1, () => A1 + clean(line, f));
    n = n.replace(A2, () => clean(L(h), f) + A2);
    wr(f, n, t);
  }
}

// ---------------------------------------------------------------- patch: the ZiS-3 gun copy
{
  const f = 'set/stuff/gun/76mm_zis3';
  const t = rd(SUB + f);
  if (t.includes(MARK)) console.log('kept  ' + f + ' (marker already there)');
  else {
    const A = '{bullet_view "howitzer_shell" {tail "shrapnel_tail_76" "root"}}';
    count(t, A, '76mm_zis3 shrapnel tail', 1);
    if (!t.endsWith('\t}\n}\n')) throw new Error('76mm_zis3: unexpected file end');
    const i = t.indexOf(A), eol = t.indexOf('\n', i);
    const lob = ROUNDS.find(r => r.id === 'lob');
    let n = t.slice(0, i) + '{bullet_view "howitzer_shell" {tail "shrapnel2_tail_76" "root"}}' + t.slice(i + A.length, eol)
      + clean(` | TEST ${MARK} (${Q}): tail shrapnel2_tail_76, the probe stream of shrapnel plan 2; was shrapnel_tail_76 (stage 1 carrier, fixed burst at 89 m)`, f)
      + t.slice(eol);
    const block = L([
      `\t{parameters "robz_shr_lob"\t; TEST ${MARK} (${Q}): lob round of shrapnel plan 2, item "bullet76 rus robz_shr_lob". Slow and on a high arc, to see the cone come down steeply. Not a real round`,
      `\t\t{range 90 90}\t; reach at the elevation limit of this gun is about 98 m`,
      `\t\t{speed ${lob.v}}`,
      `\t\t{gravity ${lob.g}}\t; about 15 degrees at 50 m, 31 degrees at 90 m`,
      `\t\t{healthDamage 500}\t; as the shrapnel block`,
      `\t\t{projectileDamage 3}`,
      `\t\t{projectileDamageTable {0 3} {16 2} {32 1}}`,
      `\t\t{bullet_view "howitzer_shell" {tail "${lob.tail}" "root"}}`,
      `\t}`,
    ]);
    n = n.slice(0, -2) + clean(block, f) + '}\n';
    wr(f, n, t);
  }
}

// ---------------------------------------------------------------- patch: the mission (lob rounds for the lane ZiS-3)
{
  const f = 'map/single/robz_blast_test/blast_range/0.mi';
  const raw = fs.readFileSync(SUB + f, 'latin1');
  const crlf = raw.includes('\r\n');
  if (crlf && /[^\r]\n/.test(raw)) throw new Error('mixed line ends in ' + f);
  const t = crlf ? raw.replace(/\r\n/g, '\n') : raw;
  if (t.includes('bullet76 rus robz_shr_lob')) console.log('kept  ' + f + ' (lob rounds already there)');
  else {
    const blk = item => L([
      '\t\t\t\t\t{"inventory"', '\t\t\t\t\t\t{selector', '\t\t\t\t\t\t\t{tag rb_g_l76b}', '\t\t\t\t\t\t}',
      '\t\t\t\t\t\t{action add}', `\t\t\t\t\t\t{item "${item[0]}"}`, `\t\t\t\t\t\t{amount ${item[1]}}`, '\t\t\t\t\t}',
    ]);
    const A = blk(['bullet76 rus shrapnel', 40]);
    count(t, A, '0.mi shrapnel inventory block of the lane ZiS-3', 1);
    const n = t.replace(A, () => A + `\t\t\t\t\t; TEST ${MARK} (${Q}): lob rounds of shrapnel plan 2\n` + blk(['bullet76 rus robz_shr_lob', 20]));
    if (braces(n) !== braces(t)) throw new Error('brace balance changed in ' + f);
    written.push(f);
    if (DRY) console.log('dry   ' + f);
    else { fs.writeFileSync(SUB + f, Buffer.from(crlf ? n.replace(/\n/g, '\r\n') : n, 'latin1')); console.log('wrote ' + f + (crlf ? ' (CRLF)' : ' (LF, as it was)')); }
  }
}

// ---------------------------------------------------------------- report
console.log('');
for (const r of ROUNDS) {
  console.log(`round ${r.id}: shell ${r.v} m/s g ${r.g} | probe ${r.vp} m/s, gravity ${r.grav} m/s2, life ${r.life} s, armed after `
    + `${r.armDist.toFixed(1)} m, up to ${r.over.toFixed(1)} m past the landing point`);
}
console.log(`cone: half-angle ${HALF_ANGLE} deg (k ${K.toFixed(5)}), B ${D_BACK} m back, ${SPHERES.length} spheres, zone end ${ZONE} m from B`);
console.log(' no   from B   from L   radius   p      code        local x');
for (const [i, o] of SPHERES.entries()) {
  console.log(` ${String(i + 1).padStart(2)}  ${o.s.toFixed(2).padStart(7)}  ${(o.s - D_BACK).toFixed(2).padStart(7)}  ${o.r.toFixed(2).padStart(6)}   `
    + `${o.p.toFixed(2)}   ${o.e.padEnd(10)}  ${o.x}`);
}
console.log(`\n${written.length} file(s) ${DRY ? 'would be written' : 'written'}.`);

// ============================================================================================================
// shrapnel_lib.js: shared parts of the shrapnel plan 2 builds (shrapnel_v2.js, shrapnel_v3.js), 2026-11-30
//   Not run by itself. Holds the file helpers (latin1 in and out, CRLF), the probe arithmetic, the sphere list
//   of a ball cone, and the text of a tail def, a probe def and a probe script.
//
//   Owner 2026-11-30: "Deploy the sharpnel test with the 122 and 76 indirect and direct". Split out of
//   shrapnel_v2.js by shrapnel_v3 so both builds write the same probe script, with the two fixes below.
//
//   Fixes of shrapnel_v3 (owner fired plan 2 at 17:11: two probes spawned, none landed, none deleted on time):
//     1. Life timer. The tail {lifetime} becomes an effect timer named "delete" on the probe
//        (eParticleGeneratorEntity.cpp:108-112 -> eInteractionEntity.cpp:81-93). When due it calls the probe
//        script effect {on "delete"} (eInteractionEntity.cpp:145-147, eInteractionInfo.cpp:87-88; the effect
//        table is built from {on "name"} blocks, eInteractionEntityInfo.cpp:168-169). The probe script had no
//        {on "delete"}, so the timer did nothing. Now each probe script has {on "delete" {delete}}. [V code]
//     2. Landing event. {on ground_hit} is raised only when the speed into the ground is over 2.5 m/s
//        (eBodySimulator.cpp:470-476). A flat shot comes down at 1 to 3 degrees: a 170 m/s probe meets the
//        ground at about 3 to 9 m/s along the normal at best, under 2.5 m/s at grazing angles, and the grenade
//        simulator cuts it to 15 per cent at the first touch (eBodySimulator.cpp:219-231), so no second chance.
//        {on grounded on} is raised the first time the body touches the ground at any speed (side flag:
//        eBodySimulator.cpp:477-480, eGameEntity.cpp:117-124). The probe now bursts on {on grounded on}. [V code]
//        That no ground_hit came in the owner's shot is read from the code; the angle of that shot is not known [I].
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

// ---------------------------------------------------------------- file helpers (latin1 in and out, CRLF kept)
function rd(f) {                                    // CRLF file -> \n text; refuses mixed line ends
  const t = fs.readFileSync(f, 'latin1');
  if (/[^\r]\n/.test(t) || /\r(?!\n)/.test(t)) throw new Error('mixed line ends in ' + f);
  return t.replace(/\r\n/g, '\n');
}
const braces = t => (t.match(/\{/g) || []).length - (t.match(/\}/g) || []).length;
function writer(SUB, DRY) {                         // wr(f, text, before): before = old text of a patched file
  const written = [], same = [];
  function wr(f, text, before) {
    if (text.includes('\r')) throw new Error('CR in text for ' + f);
    if (before === undefined && braces(text) !== 0) throw new Error('braces not balanced in new file ' + f);
    if (before !== undefined && braces(text) !== braces(before)) throw new Error('brace balance changed in ' + f);
    const bytes = Buffer.from(text.replace(/\n/g, '\r\n'), 'latin1');
    if (fs.existsSync(SUB + f) && fs.readFileSync(SUB + f).equals(bytes)) { same.push(f); console.log('same  ' + f); return; }
    written.push(f);
    if (DRY) { console.log('dry   ' + f + ' (' + text.split('\n').length + ' lines)'); return; }
    fs.mkdirSync(path.dirname(SUB + f), { recursive: true });
    fs.writeFileSync(SUB + f, bytes);
    console.log('wrote ' + f);
  }
  return { wr, written, same };
}
function count(t, find, what, want) {
  const n = t.split(find).length - 1;
  if (n !== want) throw new Error(`${what}: anchor occurs ${n} times, wanted ${want}`);
}
function clean(text, what) {                        // new text: ASCII only, no apostrophes (game-file rule)
  if (/[^\t\n\x20-\x7e]/.test(text)) throw new Error('non ASCII in new text: ' + what);
  if (text.includes("'")) throw new Error('apostrophe in new text: ' + what);
  return text;
}
const L = a => a.join('\n') + '\n';
const num = (x, n) => (+x).toFixed(n).replace(/0+$/, '').replace(/\.$/, '');

// ---------------------------------------------------------------- constants (each with its basis)
const C = {
  STEP: 0.05,          // s: multiplayer time step, and the probe spacing set by the tail
  TAU: 2.0,            // s: air drag time constant of a flying body [V code]
  UNITS: 20,           // engine units per metre
  G0: 9.81,            // m/s2 at {gravity 1}
  VP_MAX: 170,         // m/s: fastest probe: at most 8.5 m past the true landing point per 50 ms step
  ARM: 0.10,           // s: a probe younger than this fires nothing (muzzle safety)
  COVER: 2,            // steps of shell flight a probe life covers past the arming stretch
  LIFE_PAD: 0.03,      // s
  SCALE: 0.33,         // game m per real m, the shrapnel range scale (stage 1)
  MAN: 0.5,            // m2: the area a standing man shows
  S0: 2.0,             // game m: first sphere centre from B
  P_MAX: 0.90, P_STEP: 0.05,
  E_BASE: 0.00005,     // code E = E_BASE x (1 + p): 0.0000525 to 0.000095, under the canister band
  R1_PAD: 0.01,
  PUFF: 'spheredust_norm',
  TOTAL: 400,          // probes per shot at most: 20 s of flight
};

// a round: { id, v (shell m/s), g (gravity key) } -> probe speed, gravity, life, arming distance, overshoot
function probeNumbers(r) {
  r.vp = Math.min(r.v, C.VP_MAX);
  r.grav = +(C.G0 * r.g * (r.vp / r.v) ** 2).toFixed(4);
  const reach = t => C.TAU * r.vp * (1 - Math.exp(-t / C.TAU));
  const age = dist => -C.TAU * Math.log(1 - dist / (C.TAU * r.vp));
  r.armDist = reach(C.ARM);
  r.life = Math.ceil((age(r.armDist + C.COVER * r.v * C.STEP) + C.LIFE_PAD) * 100) / 100;
  r.over = r.vp * C.STEP;
  r.probe = r.probe || 'shrapnel2_probe_' + r.id;
  r.tail = r.tail || 'shrapnel2_tail_' + r.id;
  return r;
}

// the sphere list of a ball cone: balls, half-angle (deg), zone end from B (game m), d back (game m)
function sphereList(cone) {
  const K = Math.tan(cone.half * Math.PI / 180);
  const out = [];
  for (let s = C.S0; s * (1 + K) <= cone.zone; s *= 1 + K) {
    const r = K * s;
    const xReal = s * (1 + K / 2) / C.SCALE;
    const lam = cone.balls * C.MAN / (Math.PI * (K * xReal) ** 2);
    let p = Math.min(C.P_MAX, 1 - Math.exp(-lam));
    p = Math.max(C.P_STEP, Math.round(p / C.P_STEP) * C.P_STEP);
    out.push({ s, r, p: +p.toFixed(2), e: num(C.E_BASE * (1 + p), 8), x: num((s - cone.dBack) * C.UNITS, 1) });
  }
  cone.K = K;
  return out;
}

// ---------------------------------------------------------------- texts
function tailDef(r, mark, q) {
  return L([
    `; ${r.tail}.def: TEST ONLY tail of the ${r.what}. Shrapnel plan 2 (${mark}, ${q}).`,
    `; Emits one ${r.probe} every 50 ms where the shell is, along the flight of the shell at that moment.`,
    `; Engine: eParticleGeneratorEntity.cpp:60-134, eParticleGenerator.cpp:251-256, 319-340 [V code]. Not run [T].`,
    `{fx`,
    `\t{particleview "probe"`,
    `\t\t{entitygenerator`,
    `\t\t\t{emissionarea`,
    `\t\t\t\t{alpha0 0}\t; along the flight line of the shell`,
    `\t\t\t\t{alpha1 0}`,
    `\t\t\t\t{radius 0.01}\t; start on the line; 0 is guarded in AS64 only`,
    `\t\t\t\t{speed 0.4}\t; emission rate: 0.4 x 0.05 = 0.02 per ms = one probe per 50 ms. Never 0 (endless loop)`,
    `\t\t\t}`,
    `\t\t\t{particleinit`,
    `\t\t\t\t{speed ${r.vp}}\t; m/s; the shell flies ${num(r.v, 2)}. The probe script scales gravity to keep the arc`,
    `\t\t\t\t{lifetime ${num(r.life, 2)}}\t; s: the engine calls the probe effect "delete" then; arming ${C.ARM} s + ${C.COVER} steps of shell flight`,
    `\t\t\t}`,
    `\t\t\t{entity "${r.probe}"}`,
    `\t\t\t{totalparticles ${C.TOTAL}}\t; ${C.TOTAL * C.STEP} s of flight at most`,
    `\t\t\t{particlesinblock 1}`,
    `\t\t}`,
    `\t}`,
    `}`,
  ]);
}
function probeDef(r, mark, q, inc) {
  return L([
    `; ${r.probe}.def: TEST ONLY probe of the ${r.what}. Shrapnel plan 2 (${mark}, ${q}).`,
    `; Invisible, small, simulated. Emitted by ${r.tail}; its script {"${r.probe}"} in`,
    `; set/interaction_entity/${inc} fires the ball cone where it lands. Form: canister_carrier_76.def.`,
    `{game_entity`,
    `\t{extension "/properties/piece.ext"}\t; basis bone only, no mesh`,
    `\t{simulation {able 1} {state 1}}`,
    `\t{constrain none}`,
    `\t{obstacleID "nothing"}`,
    `\t{collider "stuff"}\t; meets walls, sandbags, trees, guns, vehicles; passes men`,
    `\t{simulatorId "grenade"}\t; swept contacts`,
    `\t{volume "body"`,
    `\t\t{sphere 0.1}`,
    `\t\t{able clear {contact 1} {contact_ground 1}}`,
    `\t\t{bone "basis"}`,
    `\t\t{material "dummy"}`,
    `\t}`,
    `\t{body`,
    `\t\t{proper body}`,
    `\t\t{permit body}`,
    `\t}`,
    `}`,
  ]);
}

// the pointer and its cone, as spawn actions of the probe
function burst(ind, spheres, dBack) {
  const a = [];
  a.push(`${ind}{spawn "shrapnel2_pointer" dir_velocity no_position\t; at the probe, X axis along its velocity = the fall line`);
  a.push(`${ind}\t{spawn "${C.PUFF}" no_position local_offset ${num(-dBack * C.UNITS, 1)} 0 0}\t; the look: a puff at the burst point B, ${dBack} m back up the line`);
  for (const [i, o] of spheres.entries()) {
    a.push(`${ind}\t{spawn "shrapnel2_node" no_position local_offset ${o.x} 0 0 {blastwave c4 ${o.e} r0 ${num(o.r, 2)} r1 ${num(o.r + C.R1_PAD, 2)}}}`
      + `\t; ${String(i + 1).padStart(2, '0')}: ${num(o.s, 1)} m from B, p ${o.p.toFixed(2)}`);
  }
  a.push(`${ind}}`);
  return a;
}

// the script block of one probe. fixMark/fixQ: the build and owner quote of the two fixes (see the header)
function probeScript(r, spheres, cone, o) {
  const late = num(r.life + 0.3, 2);
  const fx = `${o.fixMark} (${o.fixQ})`;
  return [
    `; ${r.probe}: probe of the ${r.what}.`,
    `; Shell ${num(r.v, 2)} m/s, gravity ${r.g}; probe ${r.vp} m/s, gravity 9.81 x ${r.g} x (${r.vp} / ${num(r.v, 2)})^2 = ${r.grav} m/s2; life ${num(r.life, 2)} s (tail def);`,
    `; armed after ${C.ARM} s = ${num(r.armDist, 1)} m of its own flight; found up to ${num(r.over, 1)} m past the true landing point (50 ms step).`,
    `; Cone: ${cone.balls} balls, half-angle ${cone.half} degrees, B ${cone.dBack} m back up the fall line, ${spheres.length} spheres to ${num(cone.zone, 1)} m from B.`,
    `{"${r.probe}"`,
    `\t{on spawn`,
    `\t\t{gravity ${r.grav}}`,
    `\t\t{con "ROBZ-TEST robz_shrapnel2_probe_spawn: probe ${r.id} dropped by the shell tail"}`,
    `\t\t{delay ${C.ARM}`,
    `\t\t\t{tags add "robz_shr2_armed"}`,
    `\t\t}`,
    `\t\t{delay ${late}\t; ALERT robz_shrapnel2_probe_not_deleted (${o.date}, ${o.q}): the life timer of the tail def (${num(r.life, 2)} s) did not delete the probe`,
    `\t\t\t{con "ROBZ-ALERT robz_shrapnel2_probe_not_deleted: probe ${r.id} still alive ${late} s after its spawn, past its life of ${num(r.life, 2)} s; deleted now, in ${o.inc}"}`,
    `\t\t\t{delete}`,
    `\t\t}`,
    `\t}`,
    `\t{on "delete"\t; TEST ${fx}: the tail {lifetime} timer calls this effect (eParticleGeneratorEntity.cpp:108-112); without it the probe lived on`,
    `\t\t{con "ROBZ-TEST robz_shrapnel2_probe_expired: probe ${r.id} reached its life of ${num(r.life, 2)} s without landing; deleted"}`,
    `\t\t{delete}`,
    `\t}`,
    `\t{on grounded on\t; TEST ${fx}: first ground touch at any speed (eBodySimulator.cpp:477-480); was on ground_hit, raised only over 2.5 m/s into the ground (:470-476), never on a flat shot`,
    `\t\t{if tagged "robz_shr2_done"\t; ALERT robz_shrapnel2_probe_second_burst (${o.date}, ${o.fixQ}): the probe already burst once and was not deleted`,
    `\t\t\t{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe ${r.id} met the ground after it had already burst; no second burst, deleted now, in ${o.inc}"}`,
    `\t\telse tagged "robz_shr2_armed"`,
    `\t\t\t{tags add "robz_shr2_done"}`,
    `\t\t\t{con "ROBZ-TEST robz_shrapnel2_probe_landed: probe ${r.id} met the ground armed; pointer, puff at B and ${spheres.length} spheres follow"}`,
    ...burst('\t\t\t', spheres, cone.dBack),
    `\t\telse`,
    `\t\t\t{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe ${r.id} met the ground younger than ${C.ARM} s; no burst"}`,
    `\t\t}`,
    `\t\t{delete}`,
    `\t}`,
    `\t{on contact`,
    `\t\t{if tagged "robz_shr2_done"\t; ALERT robz_shrapnel2_probe_second_burst (${o.date}, ${o.fixQ}): the probe already burst once and was not deleted`,
    `\t\t\t{con "ROBZ-ALERT robz_shrapnel2_probe_second_burst: probe ${r.id} met a wall, vehicle, gun or tree after it had already burst; no second burst, deleted now, in ${o.inc}"}`,
    `\t\telse tagged "robz_shr2_armed"`,
    `\t\t\t{tags add "robz_shr2_done"}`,
    `\t\t\t{con "ROBZ-TEST robz_shrapnel2_probe_contact: probe ${r.id} met a wall, vehicle, gun or tree armed; pointer, puff at B and ${spheres.length} spheres follow"}`,
    ...burst('\t\t\t', spheres, cone.dBack),
    `\t\telse`,
    `\t\t\t{con "ROBZ-TEST robz_shrapnel2_probe_unarmed: probe ${r.id} met a solid thing younger than ${C.ARM} s; no burst"}`,
    `\t\t}`,
    `\t\t{delete}`,
    `\t}`,
    `}`,
    ``,
  ];
}

module.exports = { rd, braces, writer, count, clean, L, num, C, probeNumbers, sphereList, tailDef, probeDef, burst, probeScript };

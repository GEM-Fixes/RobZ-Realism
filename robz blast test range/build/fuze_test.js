// ============================================================================================================
// fuze_test.js: in-game test set for the shrapnel time fuze by traced-back flight vector (owner 23.1) and the
// pierce entity at the burst point (owner 23.3), owner 30.3 "build the test set" (2026-11-29).
// Writes ONLY inside this sub-mod (RobZ blast test range). Nothing in RobZ itself changes. Not run in the game [T].
//   node fuze_test.js           -> plan only
//   node fuze_test.js --write   -> writes (undo copies of the 3 edited files go to E:\arsenal-tmp\wave7\af\undo)
// Run it AFTER canister_test.js (that script rewrites the 37mm_m3 copy; this one adds its blocks again).
// Rounds (US 37 mm M3 guns of the canister lanes, 5 of each per gun, added by the start trigger):
//   bullet37 us robz_test_air    T1, stage-1 form: the flying carrier detonates along its own velocity at 30 m
//   bullet37 us robz_test_trace  T2, flat: at ground hit, pointer along the flight vector, burst point 3 m back,
//                                pierce entity flies back to it and detonates along the line
//   bullet37 us robz_test_steep  T2, plunging (60 m/s, gravity 9): the same as robz_test_trace on a steep arc
//   bullet37 us robz_test_dud    control: the same shell as robz_test_air with no tail (does the shell alone harm?)
// Engine lines relied on: see the record (E:\arsenal-tmp\wave7\shrapnel.records.md "Test set 30.3").
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const SUB = 'E:/RobZ Realism/robz blast test range/';
const ROBZ = 'E:/RobZ Realism/robz realism mod 1.31.0/resource/';
const UNDO = 'E:/arsenal-tmp/wave7/af/undo/';
const D = '2026-11-29', OW = 'owner 30.3 "build the test set"';
const W = process.argv.includes('--write');
const CR = '\r\n';
const L = a => a.join(CR) + CR;
const out = new Map();   // relative path -> text (CRLF)
const errs = [];
const say = (id, text) => `{con "ROBZ-ALERT robz_test_${id}: ${text}"}`;

// ---------------------------------------------- numbers
const U = 20;                 // engine units per metre (gem/core/eModule.cpp:17); spawn offsets are raw units
const D_BACK = 3;             // trace-back distance, game m
const V_BACK = 10;            // flight speed of the pierce entity back up the line, m/s
const IMP = V_BACK * U;       // impulse "forward" is mass x units/s (eIA_GameEntity.cpp:224-227 and the generator's
                              // m/s -> units/s, eParticleGeneratorEntity.cpp:123 with eParticleGenerator.cpp:344-346) [I]
const T_BACK = +(D_BACK / V_BACK).toFixed(2);
const FLAT = { v: 500, g: 1 }, STEEP = { v: 60, g: 9 };
const G = (s, tail) => +(9.81 * s.g * Math.pow(tail / s.v, 2)).toFixed(4);   // carrier script gravity, m/s^2

// ---------------------------------------------- 1. the two stuffs the cumulative effect needs + the pierce item
// eDamageCumulative.cpp:37-39 takes the stuff tagged "cumulative_launcher" as an eStuffWeaponBullet and reads
// m_params->Get(EMPTY); :44 the stuff tagged "cumulative_charge" as an eStuffBullet. A missing one: GetStuff makes a
// dummy and warns "No Stuff found for tags ... (may lead to crash)" (eStuffs.cpp:27-38), then :39 or :46 crashes.
out.set('resource/set/stuff/special/cumulative_launcher', L([
  `; cumulative_launcher: TEST ONLY (blast test range, ${OW}, ${D}). The launcher the "cumulative" damage effect`,
  '; fires its jet with (eDamageCumulative.cpp:37-46). The name is fixed by the engine. Fields and why:',
  ';   weapon_bullet  the type eDamageCumulative.cpp:37 casts to (AsStuffWeaponBullet)',
  ';   curve          GetDamage reads curve->table when there is no damage table (eStuffWeaponBullet.cpp:166-175)',
  ';   gravity 0      Launch takes params gravity as the jet\'s gravity factor (eBullet.cpp:305-310): a straight jet',
  ';   table          the jet pierce by distance from the burst point: 3 mm, 2 at 16 m, 1 at 32 m (owner 23.1);',
  ';                  GetDamage uses the table when it is set (eStuffWeaponBullet.cpp:166-175)',
  ';   aimRange, projectileDamage, healthDamage are set on every jet by the effect (eDamageCumulative.cpp:40-43)',
  '{weapon_bullet',
  '\t{tag "robz_test"}',
  '\t{curve "gun_std"}\t; a curve of set/ballistics.set',
  '\t{calibre 10}\t; mm, the shot calibre for overmatch (eBullet.cpp:863)',
  '\t{gravity 0}',
  '\t{range 15 15}',
  '\t{speed 50}',
  '\t{projectileDamage 3}',
  '\t{projectileDamageThreshold 1.10}\t; as ("caliber_minimum") (eBullet.cpp:868)',
  '\t{projectileDamageTable {0 3} {16 2} {32 1}}',
  '}']));
out.set('resource/set/stuff/special/cumulative_charge', L([
  `; cumulative_charge: TEST ONLY (blast test range, ${OW}, ${D}). The bullet the "cumulative" effect flies as its`,
  '; jet (eDamageCumulative.cpp:44-53, as an eStuffBullet). The name is fixed by the engine.',
  '; Tag "bullet": Launch then ends the jet at 2.2 to 3.2 x its distance (eBullet.cpp:324-326); without it the jet',
  '; flies on until it hits something.',
  '{bullet',
  '\t{tag "robz_test bullet"}',
  '\t{mass 0.01}',
  '}']));
out.set('resource/set/stuff/special/robz_test_pierce', L([
  `; robz_test_pierce: TEST ONLY (blast test range, ${OW}, ${D}). The stuff of the pierce entity and of the T1`,
  '; carrier. {stuff_detonate} -> eStuffExtender::Detonate fires each {damage} effect at the entity, along its velocity',
  '; when it is simulated (eIA_Actor.cpp:1150-1158, eEntityStuff.cpp:106-120). One cumulative effect = one jet bullet',
  '; of distance 15 m (eDamageCumulative.cpp:69-83 reads {distance} m and {damage}).',
  '{item',
  '\t{tag "robz_test"}',
  '\t{mass 0.1}',
  '\t{damage cumulative',
  '\t\t{distance 15}',
  '\t\t{damage 3}',
  '\t}',
  '}']));

// ---------------------------------------------- 2. test shells
const shell = (id, what) => L([
  `; bullet37.us.robz_test_${id}.ammo: TEST ONLY (blast test range, ${OW}, ${D}). ${what}`,
  `; Item "bullet37 us robz_test_${id}"; the filling "bullet37 us" of the sub-mod 37mm_m3 takes it; the block`,
  `; {parameters "robz_test_${id}"} of that file sets its flight and its tail.`,
  '{bullet',
  '\t{tag "ammo small stackable shell_minimum"}\t; as the canister rounds',
  '\t{inventory',
  '\t\t{size 3 1}',
  '\t}',
  '\t{mass 1.6}',
  '\t{entity "shell_canister_37"}',
  '\t{detonationThickness 1}',
  '}']);
out.set('resource/set/stuff/shell/bullet37.us.robz_test_air.ammo', shell('air', 'T1: its tail carrier bursts in flight at 30 m.'));
out.set('resource/set/stuff/shell/bullet37.us.robz_test_trace.ammo', shell('trace', 'T2 flat: traced-back burst at ground hit.'));
out.set('resource/set/stuff/shell/bullet37.us.robz_test_steep.ammo', shell('steep', 'T2 plunging: as robz_test_trace on a steep arc.'));
out.set('resource/set/stuff/shell/bullet37.us.robz_test_dud.ammo', shell('dud', 'Control: the robz_test_air shell with no tail.'));

// ---------------------------------------------- 3. tails, carriers, pointer, pierce entity
const tail = (id, speed, life) => L([
  `; robz_test_tail_${id}.def: TEST ONLY (blast test range, ${OW}, ${D}). Emits one robz_test_carrier_${id} along`,
  `; the launch line at ${speed} m/s, with a smoke trail so its flight can be seen. Form of the stage-1 shrapnel tails.`,
  '{fx',
  '\t{particleview "carrier"',
  '\t\t{entitygenerator',
  '\t\t\t{emissionarea',
  '\t\t\t\t{alpha0 0}',
  '\t\t\t\t{alpha1 0}',
  '\t\t\t\t{speed 0}',
  '\t\t\t}',
  '\t\t\t{particleinit',
  `\t\t\t\t{speed ${speed}}\t; m/s`,
  `\t\t\t\t{lifetime ${life}}\t; s`,
  '\t\t\t}',
  `\t\t\t{entity "robz_test_carrier_${id}"`,
  '\t\t\t\t{fx "rocket_smoke_rp3"}\t; visible trail (as canister_tail_37 of this sub-mod)',
  '\t\t\t}',
  '\t\t\t{totalparticles 1}',
  '\t\t\t{particlesinblock 1}',
  '\t\t\t{timetolive 0.05}',
  '\t\t}',
  '\t}',
  '}']);
out.set('resource/entity/fx/weapon/robz_test_tail_air.def', tail('air', 100, 1.0));
out.set('resource/entity/fx/weapon/robz_test_tail_trace.def', tail('trace', 100, 2.5));
out.set('resource/entity/fx/weapon/robz_test_tail_steep.def', tail('steep', STEEP.v, 2.5));
const body = (head, ground, stuff) => L([...head,
  '{game_entity',
  '\t{extension "/properties/piece.ext"}\t; basis bone only, as the slicer pieces',
  '\t{simulation {able 1} {state 1}}',
  '\t{constrain none}',
  '\t{obstacleID "nothing"}',
  '\t{collider "stuff"}\t; reused, no new collider name',
  '\t{simulatorId "grenade"}',
  '\t{volume "body"',
  '\t\t{sphere 0.1}',
  `\t\t{able clear {contact 1}${ground ? ' {contact_ground 1}' : ''}}`,
  '\t\t{bone "basis"}',
  '\t\t{material "dummy"}',
  '\t}',
  '\t{body',
  '\t\t{proper body}',
  '\t\t{permit body}',
  '\t}',
  ...(stuff ? ['\t{extender "stuff"\t; as chicken.def / air_bomb_stuff.def: {item "<stuff tags>"}', '\t\t{item "robz_test_pierce"}', '\t}'] : []),
  '}']);
const E = 'resource/entity/service/robz_test/';
out.set(E + 'robz_test_carrier_air.def', body([
  `; robz_test_carrier_air.def: TEST ONLY T1 carrier (${OW}, ${D}). Carries the stuff robz_test_pierce; its script`,
  '; {"robz_test_carrier_air"} (robz_test_fuze.inc) detonates it at 30 m along its own velocity.'], true, true));
for (const id of ['trace', 'steep']) out.set(E + `robz_test_carrier_${id}.def`, body([
  `; robz_test_carrier_${id}.def: TEST ONLY T2 carrier (${OW}, ${D}). No stuff; its ground_hit spawns the pointer.`], true, false));
out.set(E + 'robz_test_pierce_ent.def', body([
  `; robz_test_pierce_ent.def: TEST ONLY pierce entity (${OW}, ${D}). Carries the stuff robz_test_pierce. No ground`,
  '; contact, so it can be spawned on the ground at the landing point and fly back up the line.'], false, true));
out.set(E + 'robz_test_pointer.def', L([
  `; robz_test_pointer.def: TEST ONLY pointer (${OW}, ${D}). Spawned at the landing point with dir_velocity, so its X`,
  '; axis lies along the flight line (eIA_Generic.cpp:302-307, eEntity.cpp:436-439). Not simulated, no volume.',
  '{game_entity',
  '\t{extension "/properties/piece.ext"}\t; basis bone: the nested spawns use it',
  '\t{obstacleID "nothing"}',
  '}']));

// ---------------------------------------------- 4. scripts
const carrierT1 = () => L([
  `; robz_test_carrier_air: T1, stage-1 form (${OW}, ${D}). Flies the shell's arc at 100 m/s (gravity ${G(FLAT, 100)} =`,
  `; 9.81 x ${FLAT.g} x (100 / ${FLAT.v})^2). At 0.30 s (30 m) it marks the point with red smoke and detonates its stuff along`,
  '; its own velocity: one cumulative jet, 3 / 2 / 1 mm by distance from the point.',
  '{"robz_test_carrier_air"',
  '\t{on spawn',
  `\t\t{gravity ${G(FLAT, 100)}}`,
  '\t\t' + say('air_spawn', 'T1 carrier spawned by the shell tail; burst due at 0.30 s = 30 m from the gun'),
  '\t\t{delay 0.30',
  '\t\t\t{tags add "rt_burst"}\t; a tag, not a flag',
  '\t\t\t{spawn "smoke_red_norm" no_position}\t; red smoke at the burst point',
  '\t\t\t' + say('air_detonate', 'T1 at its burst point (30 m, red smoke); calling stuff_detonate along its own velocity'),
  '\t\t\t{stuff_detonate}',
  '\t\t\t' + say('air_detonate_done', 'T1 stuff_detonate returned; the jet flies on along the flight line'),
  '\t\t}',
  '\t\t{delay 1.0',
  '\t\t\t{delete}',
  '\t\t}',
  '\t\t{delay 1.5',
  '\t\t\t' + say('air_not_deleted', 'T1 carrier still alive 1.5 s after its spawn, past its 1.0 s end'),
  '\t\t}',
  '\t}',
  '\t{on contact',
  '\t\t{if not tagged "rt_burst" ' + say('air_contact_before_burst', 'T1 carrier met a wall, vehicle, gun or tree before 30 m: no burst') + '}',
  '\t\t{delete}',
  '\t}',
  '\t{on ground_hit',
  '\t\t{if not tagged "rt_burst" ' + say('air_ground_before_burst', 'T1 carrier met the ground before 30 m: aim further, no burst') + '}',
  '\t\t{delete}',
  '\t}',
  '}']);
const carrierT2 = (id, s, tailSpeed) => L([
  `; robz_test_carrier_${id}: T2 (${OW}, ${D}). Flies the shell's arc (${s.v} m/s, gravity ${s.g}) at ${tailSpeed} m/s with`,
  `; gravity ${G(s, tailSpeed)}. At ground hit (velocity still the one before the impact, eBodySimulator.cpp:125 before`,
  '; :126-141): pointer along that velocity at the landing point L; from it red smoke at B = 3 m back up the line',
  `; (local_offset -${D_BACK * U} units) and the pierce entity, which flies back to B at ${V_BACK} m/s, turns, and detonates along the line.`,
  `{"robz_test_carrier_${id}"`,
  '\t{on spawn',
  `\t\t{gravity ${G(s, tailSpeed)}}`,
  '\t\t' + say(`${id}_spawn`, `T2 ${id} carrier spawned by the shell tail; it waits for the ground`),
  '\t\t{delay 2.5',
  '\t\t\t{delete}',
  '\t\t}',
  '\t\t{delay 3.0',
  '\t\t\t' + say(`${id}_not_deleted`, `T2 ${id} carrier still alive 3 s after its spawn, past its 2.5 s end`),
  '\t\t}',
  '\t}',
  '\t{on contact',
  '\t\t' + say(`${id}_contact`, `T2 ${id} carrier met a wall, vehicle, gun or tree before the ground: no burst`),
  '\t\t{delete}',
  '\t}',
  '\t{on ground_hit',
  '\t\t' + say(`${id}_ground_hit`, `T2 ${id} carrier hit the ground at L; spawning the pointer along its flight velocity`),
  '\t\t{spawn "robz_test_pointer" dir_velocity no_position',
  '\t\t\t' + say(`${id}_pointer`, `T2 ${id} pointer spawned at L along the flight line; next the burst point 3 m back`),
  `\t\t\t{spawn "smoke_red_norm" no_position local_offset -${D_BACK * U} 0 0`,
  '\t\t\t\t' + say(`${id}_burst_point`, `T2 ${id} red smoke spawned at B, 3 m back up the flight line from L`),
  '\t\t\t}',
  '\t\t\t{spawn "robz_test_pierce_ent" "basis" x',
  '\t\t\t\t' + say(`${id}_pierce_spawn`, `T2 ${id} pierce entity spawned at L along the line; it flies back to B`),
  '\t\t\t\t{gravity 0}',
  `\t\t\t\t{impulse forward -${IMP} com}\t; ${V_BACK} m/s back up the line [I units]`,
  `\t\t\t\t{delay ${T_BACK}\t; ${D_BACK} m / ${V_BACK} m/s`,
  `\t\t\t\t\t{impulse forward ${2 * IMP} com}\t; now ${V_BACK} m/s down the line`,
  '\t\t\t\t\t{delay 0.05',
  '\t\t\t\t\t\t{spawn "dust_shot_norm" no_position}\t; dust puff where the pierce entity really is',
  '\t\t\t\t\t\t' + say(`${id}_detonate`, `T2 ${id} pierce entity at about B (dust puff), moving down the line; calling stuff_detonate`),
  '\t\t\t\t\t\t{stuff_detonate}',
  '\t\t\t\t\t\t' + say(`${id}_detonate_done`, `T2 ${id} stuff_detonate returned; the jet flies down the line to L`),
  '\t\t\t\t\t\t{delete}',
  '\t\t\t\t\t}',
  '\t\t\t\t}',
  '\t\t\t\t{delay 1.5',
  '\t\t\t\t\t{delete}',
  '\t\t\t\t}',
  '\t\t\t}',
  '\t\t\t{delay 3',
  '\t\t\t\t{delete}',
  '\t\t\t}',
  '\t\t}',
  '\t\t{delete}',
  '\t}',
  '}']);
out.set('resource/set/interaction_entity/robz_test_fuze.inc', L([
  `; robz_test_fuze.inc: TEST ONLY scripts of the fuze and pierce test set (blast test range, ${OW}, ${D}).`,
  '; Included by this sub-mod\'s copy of entity.set. Every step prints a named ROBZ-ALERT line to the console and',
  '; game.log. Tags only, no flag; handler names used: spawn, contact, ground_hit (all exist already).',
  '']) + carrierT1() + CR + carrierT2('trace', FLAT, 100) + CR + carrierT2('steep', STEEP, STEEP.v));
{
  const set = fs.readFileSync(ROBZ + 'set/interaction_entity/entity.set', 'latin1');
  const a = '\t(include "dummy.inc")\r\n';
  if (set.split(a).length !== 2) errs.push('entity.set: dummy.inc include not found once');
  out.set('resource/set/interaction_entity/entity.set',
    `; TEST COPY of RobZ set/interaction_entity/entity.set + robz_test_fuze.inc (blast test range, ${OW}, ${D}).\r\n` +
    '; Goes stale when RobZ changes entity.set: run build/fuze_test.js again then.\r\n' +
    set.replace(a, a + '\t(include "robz_test_fuze.inc")\t; TEST ONLY fuze and pierce test set\r\n'));
}

// ---------------------------------------------- 5. edits: gun copy, mission start trigger, post.js
const edits = new Map();
const ed = (rel, fn) => { const f = SUB + rel; const t = fs.readFileSync(f, 'latin1'); const n = fn(t); if (n !== t) edits.set(rel, { t0: t, t: n }); };
const BLOCK = (id, s, tl, what) => [
  `\t{parameters "robz_test_${id}"\t; TEST ONLY ${what} (${OW}, ${D})`,
  `\t\t{range ${s.v === STEEP.v ? 40 : 160} ${s.v === STEEP.v ? 40 : 160}}`,
  `\t\t{speed ${s.v}}`,
  `\t\t{gravity ${s.g}}`,
  '\t\t{healthDamage 0}\t; the shell itself should harm nobody (the dud round checks it) [I]',
  '\t\t{projectileDamage 0}',
  `\t\t{bullet_view "howitzer_shell"${tl ? ` {tail "robz_test_tail_${tl}" "basis"}` : ''}}`,
  '\t}'].join(CR) + CR;
ed('resource/set/stuff/gun/37mm_m3', t => {
  t = t.replace(/\t\{parameters "robz_test_[\s\S]*?\r\n\t\}\r\n/g, '');   // idempotent: drop an earlier copy
  const a = '\t("accuracy_low")\r\n}';
  if (t.split(a).length !== 2) { errs.push('37mm_m3: end anchor not found once'); return t; }
  return t.replace(a, BLOCK('air', FLAT, 'air', 'T1 in-flight burst') + BLOCK('trace', FLAT, 'trace', 'T2 flat trace-back') +
    BLOCK('steep', STEEP, 'steep', 'T2 plunging trace-back') + BLOCK('dud', FLAT, null, 'control, no tail') + a);
});
const ROUNDS = ['robz_test_air', 'robz_test_trace', 'robz_test_steep', 'robz_test_dud'];
ed('resource/map/single/robz_blast_test/blast_range/0.mi', t => {
  if (t.includes('robz_test_air')) return t;
  const re = /(\t+)\{"inventory"\r\n\t+\{selector\r\n\t+\{tag (rb_g_c\w+)\}\r\n\t+\}\r\n\t+\{action add\}\r\n\t+\{item "bullet37 us g1test"\}\r\n\t+\{amount 10\}\r\n\t+\}\r\n/g;
  const m = [...t.matchAll(re)];
  if (m.length !== 4) { errs.push(`0.mi: ${m.length} g1test blocks, want 4`); return t; }
  return t.replace(re, (all, ind, tag) => all + ROUNDS.map(r => all.replace('bullet37 us g1test', `bullet37 us ${r}`).replace('{amount 10}', '{amount 5}')).join(''));
});
ed('build/post.js', t => {
  if (t.includes('robz_test_air')) return t;
  const a = "const CAN_ROUNDS = [['bullet37 us canister', 10], ['bullet37 us g1test', 10]];";
  if (t.split(a).length !== 2) { errs.push('post.js: CAN_ROUNDS line not found once'); return t; }
  return t.replace(a, "const CAN_ROUNDS = [['bullet37 us canister', 10], ['bullet37 us g1test', 10],\n" +
    `  ${ROUNDS.map(r => `['bullet37 us ${r}', 5]`).join(', ')}];   // fuze test set (fuze_test.js, ${OW}, ${D})`);
});

// ---------------------------------------------- report / write
for (const [rel, t] of out) {
  if (/(^|[^\r])\n/.test(t)) errs.push(rel + ': lone LF');
  if ((t.match(/\{/g) || []).length !== (t.match(/\}/g) || []).length) errs.push(rel + ': braces do not balance');
  if (/[^\x09\x0a\x0d\x20-\x7e]/.test(t)) errs.push(rel + ': non-ASCII');
}
for (const [rel, o] of edits) if (rel !== 'build/post.js' && /(^|[^\r])\n/.test(o.t)) errs.push(rel + ': lone LF');
for (const [rel] of out) console.log(`${W && !errs.length ? 'write' : 'plan '} ${rel}${fs.existsSync(SUB + rel) ? ' (replace)' : ' (new)'}`);
for (const [rel, o] of edits) console.log(`${W && !errs.length ? 'edit ' : 'plan '} ${rel}  lines ${o.t0.split('\n').length} -> ${o.t.split('\n').length}`);
console.log(`carrier gravity: T1/trace ${G(FLAT, 100)}, steep ${G(STEEP, STEEP.v)}; trace back ${D_BACK} m = ${D_BACK * U} units; impulse ${IMP}, ${T_BACK} s`);
for (const e of errs) console.log('ERROR ' + e);
if (errs.length) { process.exitCode = 1; console.log('nothing written'); }
else if (W) {
  fs.mkdirSync(UNDO, { recursive: true });
  for (const [rel, o] of edits) { const u = UNDO + 'blastrange__' + rel.replace(/\//g, '__'); if (!fs.existsSync(u)) fs.writeFileSync(u, o.t0, 'latin1'); fs.writeFileSync(SUB + rel, o.t, 'latin1'); }
  for (const [rel, t] of out) { fs.mkdirSync(path.dirname(SUB + rel), { recursive: true }); fs.writeFileSync(SUB + rel, t, 'latin1'); }
}

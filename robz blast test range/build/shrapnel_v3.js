// ============================================================================================================
// shrapnel_v3.js: shrapnel plan 2, third build: 76 mm and 122 mm, direct and indirect (2026-11-30)
//   node shrapnel_v3.js [--dry]      run it AFTER shrapnel_v2.js. Every part is safe to run twice (marker
//                                    "shrapnel_v3 2026-11-30", or a file it generates that comes out the same).
//
//   Full build order of the blast test range (each step after the one before):
//     post.js, canister_test.js, fuze_test.js, canister_v2.js, lane76.js, shrapnel_v2.js, shrapnel_v3.js
//     (canister_v2.js rewrites the 76mm_zis3 gun copy from the main mod; shrapnel_v2.js and this script patch it).
//
//   Owner 2026-11-30: "Deploy the sharpnel test with the 122 and 76 indirect and direct"
//   and on the rounds: "use whatever the historical large shrapnel rounds were that we added and or discussed prior".
//   So the 122 mm round is the Soviet Sh-460 of design 4.3 (478 balls, 8.75 kg of balls [R ww2data]), named as the
//   historical round and marked as test range only, and the Japanese 105 mm shrapnel round added at stage 1
//   (bullet105.jap.shrapnel.ammo) is a fifth case, direct fire from 105mm_type91_2.
//
//   Cases (gun, mode, item, rows): plan 2 as built by shrapnel_v2.js (probe stream, pointer, sphere cone,
//   human.inc "shrapnel_ring"), with the probe script fixes of shrapnel_lib.js (on "delete", on grounded on).
//     76d   lane ZiS-3 (rb_g_l76b), gun mode, "bullet76 rus shrapnel", T-34 lane rows: as built by v2, unchanged
//     76i   ZiS-3 #2 (rb_g_s3_76i), arty mode 76mm_zis3_2, "bullet76 rus robz_sh354 art"   (new block robz_sh354)
//     122i  M-30 #1 (rb_g_s3_122i), howitzer mode 122mm_m30, "bullet122 rus robz_sh460"      (new block robz_sh460)
//     122d  M-30 #2 (rb_g_s3_122d), direct mode 122mm_m30_2, "bullet122 rus robz_sh460"      (new block robz_sh460)
//     105d  Type 91 (rb_g_s3_105d), direct mode 105mm_type91_2, "bullet105 jap shrapnel"     (its block, new tail)
//
//   What it writes (new files, this sub-mod only; rewritten each run, "same" when unchanged):
//     resource/entity/fx/weapon/shrapnel2_tail_<76i|122i|122d|105>.def                  the probe streams
//     resource/entity/service/robz_test/shrapnel2_probe_<76i|122i|122d|105>.def         the probes
//     resource/set/interaction_entity/robz_shrapnel3.inc                               probe scripts of these rounds
//     resource/set/stuff/shell/bullet76.rus.robz_sh354.art.ammo                        Sh-354 for the arty mode
//     resource/set/stuff/shell/bullet122.rus.robz_sh460.ammo                           Sh-460, test range only
//     resource/set/stuff/gun/76mm_zis3_2, 122mm_m30, 122mm_m30_2, 105mm_type91_2      main-mod copy + test block
//   What it patches in place (marker "shrapnel_v3 2026-11-30"; each anchor found once):
//     resource/set/stuff/gun/76mm_zis3              block robz_sh354 (the arty item fired in gun mode = Sh-354 flat)
//     resource/set/interaction_entity/entity.set    include line for robz_shrapnel3.inc
//     resource/set/interaction_entity/human.inc     row prints of the new lanes in "canister_kill" (prints only)
//     resource/map/single/robz_blast_test/blast_range/0.mi    4 guns, crews, 220 men in 4 lanes, rounds
//
//   Engine facts: shrapnel_v2.js header and shrapnel_lib.js header [V code]. Added here:
//     - a gun picks the first {parameters} block whose name is one of the item name words (file name split on
//       dots); block values not given are copied from the top level (KEY-09, AI-29, DMG-01). The new blocks give
//       range, speed and gravity themselves, equal to the mode they sit in, so the shell flies that mode's arc.
//     - aimtype is direct in every one of these guns (range_medium_howitzer, gun2 patterns): low solution.
//   Nothing here ran in the game [T].
// ============================================================================================================
'use strict';
const fs = require('fs');
const lib = require('./shrapnel_lib.js');
const { rd, braces, count, clean, L, num, C } = lib;
const DRY = process.argv.includes('--dry');
const ROBZ = 'E:/RobZ Realism/robz realism mod 1.31.0/resource/';
const SUB = 'E:/RobZ Realism/robz blast test range/resource/';
const D = '2026-11-30';
const MARK = 'shrapnel_v3 ' + D;
const Q = 'owner: "Deploy the sharpnel test with the 122 and 76 indirect and direct"';
const Q2 = 'owner: "use whatever the historical large shrapnel rounds were that we added and or discussed prior"';
const T = `TEST ${MARK} (${Q})`;
const FIX = { fixMark: MARK, fixQ: Q };
const INC = 'robz_shrapnel3.inc';
const { wr, written } = lib.writer(SUB, DRY);

// ---------------------------------------------------------------- cones (design 11.4, 11.9)
const CONE76 = { balls: 260, half: 8, zone: 90.8, dBack: 16.5 };                // as shrapnel_v2.js (Sh-354)
const CONE122 = { balls: 478, half: 9, zone: +(365 * C.SCALE).toFixed(2), dBack: 16.5 };
//   Sh-460: 478 balls [H1 ww2data, design 4.3]; half-angle 9 degrees [K: a slower, heavier shell opens wider,
//   owner to decide]; zone 365 real m x 0.33 [I: scaled from the 76 mm 275 m by burst height and ball weight];
//   d 16.5 m as the 76 mm [I].
const SP76 = lib.sphereList(CONE76), SP122 = lib.sphereList(CONE122);

// ---------------------------------------------------------------- rounds: v, g = the speed and gravity of the mode
const ROUNDS = [
  { id: '76i', v: 224.4, g: 11.66, range: 440, cone: CONE76, sp: SP76, gun: '76mm_zis3_2', block: 'robz_sh354',
    what: 'ZiS-3 Sh-354 shrapnel in arty mode (block "robz_sh354" of 76mm_zis3_2)',
    basis: 'speed_lowarc mps(680) = 0.33 x 680; gravity 11.66 = the GRAVFIT line of 76mm_zis3_2' },
  { id: '122i', v: 169.95, g: 7.54165, range: 390, cone: CONE122, sp: SP122, gun: '122mm_m30', block: 'robz_sh460',
    what: 'M-30 Sh-460 shrapnel in howitzer mode (block "robz_sh460" of 122mm_m30)',
    basis: '= the top-level speed and gravity of 122mm_m30' },
  { id: '122d', v: 515, g: 4, range: 200, cone: CONE122, sp: SP122, gun: '122mm_m30_2', block: 'robz_sh460',
    what: 'M-30 Sh-460 shrapnel in direct mode (block "robz_sh460" of 122mm_m30_2)',
    basis: 'speed 515 of 122mm_m30_2; gravity 4.0 of range_grazing_howitzer' },
  { id: '105', v: 546, g: 4, range: 190, cone: CONE76, sp: SP76, gun: '105mm_type91_2', block: 'shrapnel',
    what: 'Type 91 105 mm shrapnel in direct mode (block "shrapnel" of 105mm_type91_2)',
    basis: '= the block "shrapnel" of 105mm_type91_2 (speed 546, gravity 4)' },
];
for (const r of ROUNDS) lib.probeNumbers(r);

// ---------------------------------------------------------------- new files: tails, probes, scripts
const out = new Map();
for (const r of ROUNDS) {
  out.set(`entity/fx/weapon/${r.tail}.def`, lib.tailDef(r, MARK, Q));
  out.set(`entity/service/robz_test/${r.probe}.def`, lib.probeDef(r, MARK, Q, INC));
}
const inc = [
  `; ${INC}: TEST ONLY probe scripts of shrapnel plan 2, third build (${MARK}, ${Q}).`,
  `; Written by build/shrapnel_v3.js of the blast test range; do not edit by hand. Included by the test copy of entity.set.`,
  `; The pointer and node scripts are in robz_shrapnel2.inc. Plan: notes/robz-shrapnel-design.md 11 (this build: 11.9).`,
  `; Alerts (named, notes/robz-script-alerts.md): robz_shrapnel2_probe_not_deleted, robz_shrapnel2_probe_second_burst.`,
  `; Test prints (ROBZ-TEST): robz_shrapnel2_probe_spawn, _probe_landed, _probe_contact, _probe_unarmed, _probe_expired.`,
  `; Energy codes as robz_shrapnel2.inc: E = ${num(C.E_BASE, 8)} x (1 + p), read by human.inc "shrapnel_ring".`,
  ``,
];
for (const r of ROUNDS) inc.push(...lib.probeScript(r, r.sp, r.cone, { ...FIX, date: D, q: Q, inc: INC }));
out.set('set/interaction_entity/' + INC, L(inc));

out.set('set/stuff/shell/bullet76.rus.robz_sh354.art.ammo', L([
  `; bullet76.rus.robz_sh354.art.ammo: TEST ONLY Soviet Sh-354 shrapnel for the ZiS-3 arty mode (${MARK}, ${Q}).`,
  `; Item "bullet76 rus robz_sh354 art": the filling "bullet76 rus art" of 76mm_zis3_2 takes it (the main-mod round`,
  `; "bullet76 rus shrapnel" has no word "art", so the arty mode cannot load it). Flight: block {parameters "robz_sh354"}`,
  `; of the test copies of 76mm_zis3_2 (arty arc) and 76mm_zis3 (gun mode: the flat Sh-354 arc). Values as`,
  `; bullet76.rus.shrapnel.ammo of the main mod. Test range only.`,
  `{bullet`,
  `\t{tag "ammo small stackable shell_minimum"}\t; as bullet76.rus.shrapnel.ammo`,
  `\t{inventory`,
  `\t\t{size 5 1}\t; ${T}: as bullet76.rus.shrapnel.ammo`,
  `\t}`,
  `\t{mass 8.2}\t; ${T}: as bullet76.rus.shrapnel.ammo`,
  `\t{entity "shell_fg_76_zis3"}`,
  `\t{detonationThickness 1}\t; ${T}: as bullet76.rus.shrapnel.ammo`,
  `}`,
]));
out.set('set/stuff/shell/bullet122.rus.robz_sh460.ammo', L([
  `; bullet122.rus.robz_sh460.ammo: Soviet Sh-460 shrapnel, 122 mm: 478 lead balls, 8.75 kg of balls (design 4.3,`,
  `; [H1 ww2data]). TEST RANGE ONLY: the main mod has no 122 mm shrapnel round (${MARK}, ${Q};`,
  `; ${Q2}).`,
  `; Item "bullet122 rus robz_sh460": the fillings "bullet122 rus" of 122mm_m30 and 122mm_m30_2 take it. Flight: block`,
  `; {parameters "robz_sh460"} of the test copies of both. No word "fg", "canister" or "art" (design 4.1).`,
  `{bullet`,
  `\t{tag "ammo big size_big shell_minimum"}\t; "big size_big" as the 122 mm HE round (inventory), shell_minimum as the shrapnel heads [I]`,
  `\t{inventory`,
  `\t\t{size 6 1}\t; ${T}: as bullet122.rus.fg.ammo`,
  `\t}`,
  `\t{mass 25.58}\t; ${T}: complete round as bullet122.rus.fg.ammo [I]`,
  `\t{entity "shell_fg_122"}\t; inventory look: the HE round of this filling`,
  `\t{detonationThickness 1}\t; ${T}: the head stops at the first sheet or wall, as the shrapnel heads`,
  `}`,
]));

// the test block of one round in one gun
const block = r => L([
  `\t{parameters "${r.block}"\t; ${T}: ${r.what}; plan 2 probe stream ${r.tail}`,
  `\t\t{range ${r.range} ${r.range}}\t; ${T}: = the range of this mode`,
  `\t\t{speed ${r.v}}\t; ${T}: ${r.basis}`,
  `\t\t{gravity ${r.g}}\t; ${T}: as the speed line`,
  `\t\t{healthDamage 500}\t; ${T}: the man the head itself strikes dies, as the stage-1 rounds`,
  `\t\t{projectileDamage 3}\t; ${T}: head pierce as the stage-1 rounds`,
  `\t\t{projectileDamageTable {0 3} {16 2} {32 1}}\t; ${T}: as the stage-1 rounds`,
  `\t\t{bullet_view "howitzer_shell" {tail "${r.tail}" "root"}}\t; ${T}: tail bone root (the shell model has no basis)`,
  `\t}`,
]);
const append = (t, b, what) => {
  if (!t.endsWith('\n}\n')) throw new Error(what + ': unexpected file end');
  return t.slice(0, -2) + b + '}\n';
};

// gun copies: rebuilt from the main mod every run
for (const r of ROUNDS.filter(r => r.id !== '105')) {
  const f = 'set/stuff/gun/' + r.gun;
  out.set(f, append(rd(ROBZ + f), clean(block(r), f), f));
}
{
  const r = ROUNDS.find(r => r.id === '105'), f = 'set/stuff/gun/' + r.gun;
  const t = rd(ROBZ + f);
  const A = '{tail "shrapnel_tail_105jap" "root"}}';
  count(t, A, f + ' shrapnel tail', 1);
  const i = t.indexOf(A), eol = t.indexOf('\n', i);
  out.set(f, t.slice(0, i) + `{tail "${r.tail}" "root"}}` + t.slice(i + A.length, eol)
    + clean(` | ${T}: tail ${r.tail}, the probe stream of shrapnel plan 2; was shrapnel_tail_105jap (stage 1 carrier)`, f)
    + t.slice(eol));
}
for (const [f, t] of out) wr(f, f.startsWith('set/stuff/gun/') ? t : clean(t, f));   // gun copies keep the main-mod bytes

// ---------------------------------------------------------------- patch: 76mm_zis3 (gun mode) block robz_sh354
{
  const f = 'set/stuff/gun/76mm_zis3';
  const t = rd(SUB + f);
  if (t.includes(MARK)) console.log('kept  ' + f + ' (marker already there)');
  else {
    count(t, '{tail "shrapnel2_tail_76" "root"}', f + ' v2 tail', 1);
    const r = { block: 'robz_sh354', range: 180, v: 680, g: 1.5, tail: 'shrapnel2_tail_76',
      what: 'the arty-mode Sh-354 item fired in gun mode flies as the gun-mode Sh-354 (block "shrapnel")',
      basis: '= block "shrapnel" of this gun (HE speed 680, gravity 1.5)' };
    wr(f, append(t, clean(block(r), f), f), t);
  }
}

// ---------------------------------------------------------------- patch: entity.set
{
  const f = 'set/interaction_entity/entity.set';
  const t = rd(SUB + f);
  if (t.includes(INC)) console.log('kept  ' + f + ' (include already there)');
  else {
    const m = t.match(/^\t\(include "robz_shrapnel2\.inc"\)[^\n]*\n/m);
    if (!m) throw new Error(f + ': robz_shrapnel2.inc include line not found (run shrapnel_v2.js first)');
    count(t, m[0], f + ' include', 1);
    wr(f, t.replace(m[0], () => m[0] + clean(`\t(include "${INC}")\t; ${T}: probes of the 76 mm arty, 122 mm and 105 mm shrapnel\n`, f)), t);
  }
}

// ---------------------------------------------------------------- the lanes
const U = C.UNITS, P = m => Math.round(m * U * 100) / 100;
const CREW = 'mp/ger/rifle', MAN = 'mp/ger/ger_volkssturm_rifle_faustpatrone';
const ACROSS = [-6, -3, 0, 3, 6];
const span = (a, b, s) => { const o = []; for (let d = a; d <= b + 1e-9; d += s) o.push(d); return o; };
const LANES = [
  { id: '76i', def: 'zis3', x: -165, y: -155, crew: 3, rows: span(120, 345, 25), item: 'bullet76 rus robz_sh354 art', n: 30,
    mode: 'arty mode (switch from gun mode)' },
  { id: '122i', def: 'm30_1938', x: -200, y: 70, crew: 4, rows: span(150, 375, 25), item: 'bullet122 rus robz_sh460', n: 20,
    mode: 'howitzer mode (its first mode)' },
  { id: '122d', def: 'm30_1938', x: -200, y: 20, crew: 4, rows: span(20, 185, 15), item: 'bullet122 rus robz_sh460', n: 20,
    mode: 'direct mode (switch)' },
  { id: '105d', def: 't91_105m', x: -150, y: -70, crew: 4, rows: span(20, 185, 15), item: 'bullet105 jap shrapnel', n: 20,
    mode: 'direct mode (switch)' },
];
for (const l of LANES) { l.tag = 'rb_g_s3_' + l.id; l.men = 'rb_s3_' + l.id + '_men'; }
const rowTag = (l, i) => `rb_s3_${l.id}_r${String(i + 1).padStart(2, '0')}`;

// ---------------------------------------------------------------- patch: human.inc row prints (prints only)
{
  const f = 'set/interaction_entity/human.inc';
  const t = rd(SUB + f);
  if (t.includes(MARK)) console.log('kept  ' + f + ' (marker already there)');
  else {
    const A = '\t\t{health_damage_count 500\n\t\t\t{effects "" "hit" "hit" "die" "die"}';
    count(t, A, f + ' canister_kill damage line', 1);
    const h = [`\t\t{if tagged "rb_s3_men"\t; ${T}: print where a ball kill lands on the lanes of shrapnel_v3. Test print robz_ring_kill_row. Changes nothing`, `\t\t\t{if not dead`];
    LANES.forEach((l, k) => {
      h.push(`\t\t\t\t${k ? 'else ' : '{if '}tagged "${l.men}"`);
      l.rows.forEach((d, i) => h.push(`\t\t\t\t\t${i ? 'else ' : '{if '}tagged "${rowTag(l, i)}" {con "ROBZ-TEST robz_ring_kill_row: ball kill on the ${l.id} shrapnel lane, row ${String(i + 1).padStart(2, '0')}, ${num(d, 1)} m from the gun"}`));
      h.push('\t\t\t\t\t}');
    });
    h.push('\t\t\t\t}', '\t\t\t}', '\t\t}');
    wr(f, t.replace(A, () => clean(L(h), f) + A), t);
  }
}

// ---------------------------------------------------------------- patch: the mission (guns, crews, men, rounds)
{
  const f = 'map/single/robz_blast_test/blast_range/0.mi';
  const t = rd(SUB + f);
  if (t.includes(MARK)) console.log('kept  ' + f + ' (marker already there)');
  else {
    const ents = [];
    for (const l of LANES) {
      ents.push({ kind: 'Entity', def: l.def, x: l.x, y: l.y, zl: 0, side: 'player', tags: ['player', 'player_start', l.tag] });
      for (let c = 0; c < l.crew; c++) ents.push({ kind: 'Human', def: CREW, x: l.x - 6, y: l.y - 2.25 + 1.5 * c, zl: 0, side: 'player', tags: ['player', 'player_start', l.tag + '_crew'] });
      l.rows.forEach((d, i) => ACROSS.forEach(o => ents.push({ kind: 'Human', def: MAN, x: l.x + d, y: l.y + o, zl: 180, side: 'enemy',
        tags: ['enemy', 'rb_s3_men', l.men, rowTag(l, i)] })));
    }
    // ids: MIDs after the highest; uids from 0xe300 (lane76.js uses 0xe100-0xe1ff)
    const mids = [...t.matchAll(/\{MID (\d+)\}/g)].map(m => +m[1]);
    const used = new Set([...t.matchAll(/^\t\{(?:Entity|Human) "[^"]*" 0x([0-9a-f]+)/gm)].map(m => parseInt(m[1], 16)));
    let mid = Math.max(...mids) + 1, uid = 0xe300;
    if (ents.length > 0x100) throw new Error('too many units');
    const E1 = [`\t; ${T}: shrapnel lanes 76i, 122i, 122d, 105d (shrapnel_v3.js); not run in the game`], E2 = [], E3 = [];
    for (const e of ents) {
      if (used.has(uid)) throw new Error('uid taken 0x' + uid.toString(16));
      e.uid = '0x' + (uid++).toString(16); e.mid = mid++;
      E1.push(`\t{${e.kind} "${e.def}" ${e.uid}`, `\t\t{Position ${P(e.x)} ${P(e.y)}}`, `\t\t{xform zl ${e.zl}}`, `\t\t{Player ${e.side === 'player' ? 2 : 1}}`, `\t\t{MID ${e.mid}}`, '\t}');
      E2.push(`\t{Tags ${e.tags.map(s => '"' + s + '"').join(' ')} ${e.uid}}`);
      if (e.kind === 'Human') {
        E3.push(`\t{Brain ${e.uid}`, '\t\t{Properties');
        if (e.side === 'player') E3.push('\t\t\t{control user}');
        E3.push('\t\t\t{fire_mode hold}', '\t\t\t{move_mode hold}');
        if (e.side === 'enemy') E3.push('\t\t\t{no_retreat}', '\t\t\t{no_advance}');
        E3.push('\t\t}', '\t}');
      }
    }
    const ENV = '\t{Environment ';
    count(t, ENV, f + ' Environment line', 1);
    let n = t.replace(ENV, () => clean(L([...E1, ...E2, ...E3]), f) + ENV);
    const inv = (tag, item, k) => L(['\t\t\t\t\t{"inventory"', '\t\t\t\t\t\t{selector', `\t\t\t\t\t\t\t{tag ${tag}}`, '\t\t\t\t\t\t}',
      '\t\t\t\t\t\t{action add}', `\t\t\t\t\t\t{item "${item}"}`, `\t\t\t\t\t\t{amount ${k}}`, '\t\t\t\t\t}']);
    const board = tag => L(['\t\t\t\t\t{"board"', '\t\t\t\t\t\t{selector', `\t\t\t\t\t\t\t{tag ${tag}_crew}`, '\t\t\t\t\t\t\t{type human}', '\t\t\t\t\t\t}',
      '\t\t\t\t\t\t{vehicle', `\t\t\t\t\t\t\t{tag ${tag}}`, '\t\t\t\t\t\t}', '\t\t\t\t\t}']);
    const A = inv('rb_g_l76b', 'bullet76 rus robz_shr_lob', 20);
    count(n, A, f + ' lob rounds block of shrapnel_v2', 1);
    const add = LANES.map(l => `\t\t\t\t\t; ${T}: lane ${l.id}, board the crew, add ${l.n} x ${l.item}\n` + board(l.tag) + inv(l.tag, l.item, l.n)).join('');
    n = n.replace(A, () => A + clean(add, f));
    wr(f, n, t);
    console.log(`0.mi: + ${ents.length} units, MID ${mids.length ? Math.max(...mids) + 1 : 0}-${mid - 1}, uid 0xe300-0x${(uid - 1).toString(16)}`);
  }
}

// ---------------------------------------------------------------- report
console.log('');
for (const r of ROUNDS) {
  console.log(`round ${r.id}: shell ${r.v} m/s g ${r.g} | probe ${r.vp} m/s, gravity ${r.grav} m/s2, life ${r.life} s, armed after `
    + `${r.armDist.toFixed(1)} m, up to ${r.over.toFixed(1)} m past the landing point; cone ${r.cone.balls} balls ${r.cone.half} deg, `
    + `${r.sp.length} spheres to ${r.cone.zone} m, p ${r.sp[r.sp.length - 1].p}-${r.sp[0].p}`);
}
for (const [nm, cone, sp] of [['76/105', CONE76, SP76], ['122', CONE122, SP122]]) {
  console.log(`cone ${nm}: k ${cone.K.toFixed(5)}`);
  for (const [i, o] of sp.entries()) console.log(`  ${String(i + 1).padStart(2)} from B ${o.s.toFixed(2).padStart(7)} from L ${(o.s - cone.dBack).toFixed(2).padStart(7)} r ${o.r.toFixed(2).padStart(6)} p ${o.p.toFixed(2)} code ${o.e}`);
}
for (const l of LANES) console.log(`lane ${l.id}: ${l.def} at x ${l.x} y ${l.y} m, ${l.mode}; rows ${l.rows.join(' ')} m east of the gun, y ${l.y - 6} to ${l.y + 6}; ${l.n} x "${l.item}"`);
console.log(`\n${written.length} file(s) ${DRY ? 'would be written' : 'written'}.`);

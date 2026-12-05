// loadgate_gen.js - RobZ Realism: explode / burn-out threshold and blast size of every vehicle from its own load
// =================================================================================================================
// Owner, 2026-12-04: "set blast loads thresholds and sizes based on individual vehicles and their base loads"
// (job loadgate C, design (c) of the survey E:\arsenal-tmp\wave23\loadgate\survey.md).
//
// What it does
//   For every fielded vehicle and gun def of the main mod it works out B = the kg of explosive that can detonate
//   in its base load (HE filler, HEAT charges, AP bursters, mortar bombs, rockets; kg per round from the data core
//   loadcalc.js, the same figures as notes/robz-ammo-load-counts.md) and writes two tags into the def:
//     robz_nxt_<n>   the vehicle may explode while explosive_amount (the engine count) is over n.
//                    n = max(2 kg, 0.15 x B) in counts (x the counts per kg of its own load) + the count of what is
//                    aboard but is not part of B (the dynamite of every tank, frag grenades, 20-25 mm rounds, kit),
//                    rounded to the nearest bucket of the E12 series. robz_nxt_never: B is 2 kg or less, so the
//                    vehicle never explodes (it burns out; guns get the quiet wreck). Every mortar def of the gun
//                    class (folder mortars/, prop mortar or truck_mortar) gets robz_nxt_never whatever its B
//                    (owner, standing: "small guns and mortars neither explode nor burn out"): quiet wreck.
//     robz_nxr_<r>   counts per kg of its own load (count of the B rounds / B), nearest bucket of RATIO_BUCKETS.
//   It writes the include set/interaction_entity/robz_loadgate.inc (the gate rows, the blast step ladder per
//   ratio bucket, the blast of each step; read by vehicle.inc robz_nx_check, explosion, _explosion) and the table
//   notes/robz-vehicle-load-gates.md.
//   Blast: 0.65 x the kg still aboard when the step is picked, step ladder 2 5 10 20 40 80 160 kg on the cube-root
//   curve of BALANCE.md 0zf (50 kg = c4 40 r 3-8 + c4 18 r 8-15; energies and radii x (kg / 50)^(1/3)).
//   Not tagged, kept as they are: robz_he_stock, robz_ammo_box, robz_nx_free, flag train, boats (always explode).
//
// When to rerun
//   After ANY change to a unit load (inventory lines of a def or of an included .ext) or to an ammunition file
//   (shell, reactive, bazooka, explosive, grenade, mine), and after a def is added to or removed from the
//   multiplayer unit lists. Then run --check; it fails until --apply has been run again.
//   If a def it changes is one of the whole copies of the sub-mod "robz shrapnel canister", run
//   node build/gen_copies.js in that sub-mod folder afterwards (the --apply output names them).
//
// Usage (node only; from any folder)
//   node loadgate_gen.js --plan                    table on screen, writes nothing (default)
//   node loadgate_gen.js --apply [--backup <dir>]  writes the def tags, the include and the notes table;
//                                                  --backup copies each file before its first change to
//                                                  <dir>/<path under E:\RobZ Realism>
//   node loadgate_gen.js --check                   recomputes from the files and compares with the tags in the
//                                                  defs, the include and the table; exit 1 on any difference
//   --box-explosives=skip|count   skip (default): mines, demolition charges and launcher rounds in the own box
//                                 count only on a vehicle with a gun; frag and AT grenades never. count: the box
//                                 kit counts on every vehicle, AT grenades included (owner question open).
//   --mod <dir> --game <dir> --tools <dir>   passed to loadcalc.js (defaults: the main mod beside this folder,
//                                 the AS2 install on F:, C:\dev\as64\src\tools).
// Byte-safe: game files are read and written as latin1, the line end of each file is kept, cp1251 bytes untouched.
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const argv = process.argv.slice(2);
const MODE = argv.includes('--apply') ? 'apply' : argv.includes('--check') ? 'check' : 'plan';
const BOX = ((argv.find(a => a.startsWith('--box-explosives=')) || '').split('=')[1]) || 'skip';
if (!/^(skip|count)$/.test(BOX)) { console.error('FAIL: --box-explosives=skip|count'); process.exit(2); }
const bi = argv.indexOf('--backup');
const BACKUP = bi >= 0 ? argv[bi + 1] : null;

const ROOT = path.resolve(__dirname, '..', '..');                    // E:\RobZ Realism (git root)
const C = require('./loadcalc.js');                                   // the data core (reads, writes nothing)
const MODDIR = path.resolve(C.MOD);
const INC_REL = 'resource/set/interaction_entity/robz_loadgate.inc';
const NOTES_REL = 'notes/robz-vehicle-load-gates.md';
const SUBMOD = path.join(ROOT, 'robz shrapnel canister');

// ------------------------------------------------------------------ rules (seed)
const DATE = '2026-12-04';
const OWNER = 'set blast loads thresholds and sizes based on individual vehicles and their base loads';
const FLOOR_KG = 2.0;          // nothing under 2 kg sinks a hull [E] (survey 5)
const SHARE = 0.15;            // share of the own base load (the fb_a / fb_b edge of safety_fire.inc)
const BLAST_SHARE = 0.65;      // share of the load aboard that detonates [E]
const STEPS = [2, 5, 10, 20, 40, 80, 160];   // kg after the 0.65 share; a step is taken when the load is over it
const OVER_BASE = 1.5;         // alert robz_nx_load_over_base over 1.5 x the base count
const MIN_CAL = 37;            // owner Set 154: 20-25 mm rounds do not count
const OFFSET_Z = 60;           // blast height, cm (light tank 60, medium / heavy 75) [E]
const E12 = [1.0, 1.2, 1.5, 1.8, 2.2, 2.7, 3.3, 3.9, 4.7, 5.6, 6.8, 8.2];
const T_BUCKETS = (() => { const o = []; for (let i = 1; i < 10; i++) o.push(i); for (let d = 10; d <= 10000; d *= 10) for (const e of E12) o.push(Math.round(e * d)); return o; })();
const RATIO_BUCKETS = [1, 2, 3, 4, 5, 6, 7, 8, 10, 12, 15, 18, 22, 27, 33, 39, 47, 56, 68, 82, 100, 120, 150, 180];
const nearest = (x, list) => list.reduce((b, v) => Math.abs(Math.log(v / x)) < Math.abs(Math.log(b / x)) ? v : b, list[0]);
const r2 = x => Math.round(x * 100) / 100, r1 = x => Math.round(x * 10) / 10, h = x => Math.max(0.5, Math.round(x * 2) / 2);

// blast of one step on the cube-root curve (0zf: 50 kg = c4 40 r 3-8 + c4 18 r 8-15)
function stepBlast(kg) {
  const f = Math.cbrt(kg / 50);
  return [{ c4: r1(40 * f), r0: h(3 * f), r1: h(8 * f) }, { c4: r1(18 * f), r0: h(8 * f), r1: h(15 * f) }];
}
const stepCounts = R => STEPS.map(s => r2(s / BLAST_SHARE * R));          // count over which step k is taken
function stepOf(count, R) { const S = stepCounts(R); let k = 1; S.forEach((s, i) => { if (count > s) k = i + 1; }); return k; }

// ------------------------------------------------------------------ kg per round: the B1 table wins (notes/robz-ammo-load-counts.md)
const STUFF = C.STUFF;
const B1KG = new Map();
try {
  for (const l of fs.readFileSync(path.join(ROOT, 'notes', 'robz-ammo-load-counts.md'), 'latin1').split(/\r?\n/)) {
    const m = /^\|\s*([a-z0-9_]+\/[^|]+?)\s*\|\s*[a-z_]+\s*\|\s*([0-9.]+)\s*\|/i.exec(l);
    if (m) B1KG.set(m[1].toLowerCase(), +m[2]);
  }
} catch (e) { console.error('WARN: notes/robz-ammo-load-counts.md not read: ' + e.message); }
// rounds with a count but no kg anywhere (no seed row, not in the B1 table): kg from the HE line backwards,
// kg = (count / a)^(1 / b) [E]; listed by --plan under "kg estimated"
const ESTIMATED = new Map();
for (const v of C.vehicles) for (const r of v.items) {
  const k = r.key.slice(STUFF.length).toLowerCase();
  if (B1KG.has(k)) r.kg = B1KG.get(k);
  else if (r.kg == null && r.per > 0 && /^(he|mortar|rocket|heat|aphe)$/.test(r.type) && !/^(grenade|explosive)\//.test(k)) {
    r.kg = Math.round(Math.pow(r.per / C.fit.a, 1 / C.fit.b) * 1000) / 1000; r.kgEst = true;
    ESTIMATED.set(k, { kg: r.kg, count: r.per, type: r.type });
  }
}

// ------------------------------------------------------------------ item kinds
function kindOf(row, gunKeys, isGun) {
  const k = row.key.slice(STUFF.length), lk = k.toLowerCase();
  if (/^explosive\/dynamite$/.test(lk)) return 'dyn';
  if (row.type === 'small_arms') return 'other';
  if (/^grenade\//.test(lk) || row.type === 'grenade') return /grenade_at/.test(lk) || row.kg >= 0.5 ? 'atgren' : 'frag';
  if (row.type === 'mine_charge') return 'kit_mine';
  const cal = C.calOf(lk);
  if (/^shell\//.test(lk) && cal && cal < MIN_CAL) return 'small_cal';
  if (/^(bazooka|missile)\//.test(lk)) return gunKeys.has(row.key) || isGun ? 'gun' : 'kit_launcher';
  if (row.kg == null) return row.per > 0 ? 'unknown' : 'other';
  return 'gun';
}
const GUNLIKE = key => { const lk = key.slice(STUFF.length).toLowerCase(), cal = C.calOf(lk); return (/^shell\//.test(lk) && (!cal || cal >= MIN_CAL)) || /^(reactive|bazooka|missile)\//.test(lk); };
const ROUND_TYPES = /^(he|aphe|ap_solid|apcr|heat|smoke|wp|canister|shrapnel|mortar|rocket)$/;

// ------------------------------------------------------------------ per def
const rows = [];
for (const v of C.vehicles) {
  if (!v.fielded || !v.local) continue;
  const tags = new Set(v.tags);
  const pass = tags.has('robz_nx_free') ? 'robz_nx_free' : tags.has('robz_ammo_box') ? 'robz_ammo_box' : tags.has('robz_he_stock') ? 'robz_he_stock'
    : v.cls === 'train' ? 'train' : v.cls === 'boat' ? 'boat' : null;
  const gunKeys = new Set(v.fillings.map(f => C.stuffKey(f)).filter(Boolean));
  let B = 0, Bc = 0, rounds = 0, gunKg = 0, unknown = 0;
  const kinds = v.items.map(r => ({ r, kind: kindOf(r, gunKeys, v.cls === 'gun') }));
  for (const { r, kind } of kinds) if (kind === 'gun') gunKg += (r.kg || 0) * r.n;
  const hasGun = [...gunKeys].some(GUNLIKE) || gunKg > 0;
  for (const { r, kind } of kinds) {
    const inB = kind === 'gun' || ((kind === 'kit_mine' || kind === 'kit_launcher') && (hasGun || BOX === 'count')) || (kind === 'atgren' && BOX === 'count');
    if (kind === 'unknown') unknown += r.n;
    if (!inB) continue;
    B += (r.kg || 0) * r.n; Bc += r.per * r.n;
    if (kind === 'gun' && ROUND_TYPES.test(r.type)) rounds += r.n;
  }
  const full = v.explosive_amount, offset = r2(full - Bc);
  const o = { def: v.def, name: v.name, cls: v.cls, pass, hasGun, B: r2(B), Bc: r2(Bc), full, offset, rounds, unknown,
    before: v.result.startsWith('pass') ? 'explodes' : 'burns out', gateBefore: v.gate, tags: null };
  if (pass) { o.now = 'explodes'; o.note = 'tag pass ' + pass + ', unchanged'; rows.push(o); continue; }
  const thrKg = Math.max(FLOOR_KG, SHARE * B);
  o.thrKg = r2(thrKg);
  // mortar rule (owner, standing: "small guns and mortars neither explode nor burn out"): every mortar def of the
  // gun class (folder mortars/ or prop mortar / truck_mortar) gets robz_nxt_never whatever its B; never on a gun
  // = no nx_ok = the quiet wreck of cannon.inc robz_nx_burnout, as before the load gate.
  o.mortar = v.cls === 'gun' && (/(^|\/)mortars\//.test(v.def) || (v.props || []).some(p => p === 'mortar' || p === 'truck_mortar'));
  if (o.mortar) {
    o.tags = ['robz_nxt_never']; o.now = 'quiet wreck';
  } else if (B > FLOOR_KG && Bc > 0) {
    const r = Bc / B, Tc = thrKg * r + offset;
    o.ratio = r2(r); o.R = nearest(r, RATIO_BUCKETS); o.Tc = r2(Tc); o.T = nearest(Tc, T_BUCKETS);
    o.tags = ['robz_nxt_' + o.T, 'robz_nxr_' + o.R];
    o.now = full > o.T ? 'explodes' : 'burns out';
    o.step = full > o.T ? stepOf(full, o.R) : null;
    // rounds of the B mix that must be gone (fired in the mix of the load) before the count is not over T
    o.gone = full > o.T && Bc > 0 ? Math.max(0, Math.ceil(rounds * (1 - (o.T - offset) / Bc))) : null;
  } else if (v.threshold != null) {
    o.tags = ['robz_nxt_never']; o.now = 'burns out';
  } else { o.now = 'burns out'; o.note = 'no tag: B ' + r2(B) + ' kg, no class gate'; }
  if (o.tags && v.cls === 'gun' && o.now === 'burns out') o.now = 'quiet wreck';
  if (!o.tags && v.cls === 'gun') o.now = 'quiet wreck';
  if (v.cls === 'gun' && o.before === 'burns out') o.before = 'quiet wreck';
  rows.push(o);
}

// per threshold bucket: over-base limit (largest 1.5 x base count in the bucket) and the cap step (largest full step + 1)
const bucket = new Map();
for (const o of rows) if (o.T) {
  const b = bucket.get(o.T) || { T: o.T, over: 0, cap: 1, n: 0 };
  b.over = Math.max(b.over, r2(OVER_BASE * o.full)); b.cap = Math.min(7, Math.max(b.cap, (o.step || 1) + 1)); b.n++;
  bucket.set(o.T, b);
}
const Tused = [...bucket.values()].sort((a, b) => a.T - b.T);
const Rused = [...new Set(rows.filter(o => o.R).map(o => o.R))].sort((a, b) => a - b);

// ------------------------------------------------------------------ the generated include
function includeText() {
  const L = [];
  const q = `owner: "${OWNER}"`;
  L.push(`; robz_loadgate.inc - GENERATED by build/loadgate/loadgate_gen.js (${DATE}); do not edit, rerun the generator.`);
  L.push(`; ${DATE} ${q} (job loadgate C).`);
  L.push(';   Each fielded vehicle and gun def carries robz_nxt_<n> (explode while explosive_amount is over n) and robz_nxr_<r>');
  L.push(';   (counts per kg of its own load). n = max(2 kg, 0.15 x the kg of explosive of its base load) in counts plus the');
  L.push(';   count of what is aboard but not part of it (the dynamite of every tank, frag grenades, 20-25 mm rounds, kit).');
  L.push(';   robz_nxt_never: 2 kg or less, or a mortar (owner, standing: "small guns and mortars neither explode nor burn');
  L.push(';   out"): never explodes; on a gun this is the quiet wreck. Defs without the tags keep the class lines of robz_nx_check.');
  L.push(`;   Blast: ${BLAST_SHARE} x the kg aboard when the step is picked, steps ${STEPS.join(' ')} kg, cube-root curve of BALANCE 0zf`);
  L.push(';   (50 kg = c4 40 r 3-8 + c4 18 r 8-15, energies and radii x (kg / 50)^(1/3)). Values [E]; not run in the game [T].');
  L.push(';   Runtime tags: nx_gen (a generated row decided), nx_step1..7 (blast step), nx_cap (load over base, step capped).');
  L.push(`;   Included by entity.set before vehicle.inc. Buckets used: ${Tused.length} threshold, ${Rused.length} ratio.`);
  L.push(';');
  L.push('; ALERT robz_nx_load_over_base: the live load is over 1.5 x the largest base count of its threshold bucket (rounds');
  L.push(';   picked up); the blast is capped at the largest full-load step of the bucket + 1.');
  L.push('; ALERT robz_nx_ratio_tag_missing: a def passed a generated threshold row but carries no robz_nxr_ tag with a row');
  L.push(';   here; no blast step, so no load blast (only the vehicle blast c4 3).');
  L.push('; ALERT robz_nx_blast_step_none: the load blast was asked but no step tag is set (the step was never picked).');
  L.push('; ALERT robz_nx_step_missing: a def carries a robz_nxr_ tag but no robz_nxt_ row matched (tag missing or its value');
  L.push(';   has no row here: generator drift); it falls to the class lines of robz_nx_check.');
  L.push('');
  // gate rows: written last, after every define they call
  const G = [];
  G.push('; robz_nx_gate_gen: the generated threshold rows; called by robz_nx_check before its class lines.');
  G.push(';   per row: the threshold count (tag value), the over-base count, the cap step; at the end the defs in the bucket.');
  G.push('(define "robz_nx_gate_gen"');
  G.push('\t{if tagged "robz_nxt_never"\t{tags add "nx_gen"}');
  for (const b of Tused) {
    G.push(`\t\telse tagged "robz_nxt_${b.T}"\t{tags add "nx_gen"} {if explosive_amount ${b.over} {tags add "nx_ok"} ("robz_nx_step_clear") {tags add "nx_step${b.cap}"} {tags add "nx_cap"} {con "ROBZ-ALERT robz_nx_load_over_base: live load over ${b.over} (1.5 x base, bucket ${b.T}), blast capped at step ${b.cap}, in robz_loadgate.inc robz_nx_gate_gen"} else explosive_amount ${b.T} {tags add "nx_ok"} ("robz_nx_step_pick")}\t; ${b.n} defs`);
  }
  G.push('\t}');
  G.push(')');
  L.push('; robz_nx_step_clear: removes every blast step tag.');
  L.push('(define "robz_nx_step_clear"');
  L.push('\t' + STEPS.map((s, i) => `{tags remove "nx_step${i + 1}"}`).join(''));
  L.push(')');
  // step ladder
  L.push(`; robz_nx_step_pick: blast step from the live load, one row per ratio bucket; step k is taken over count`);
  L.push(`;   (step kg / ${BLAST_SHARE}) x r; under step 2 every exploding vehicle takes step 1.`);
  L.push(';   steps kg:       ' + STEPS.map((s, i) => `s${i + 1} ${s}`).join(' | '));
  L.push('(define "robz_nx_step_pick"');
  L.push('\t("robz_nx_step_clear")');
  Rused.forEach((R, i) => {
    const S = stepCounts(R);
    let s = `{if explosive_amount ${S[6]} {tags add "nx_step7"}`;
    for (let k = 5; k >= 1; k--) s += ` else explosive_amount ${S[k]} {tags add "nx_step${k + 1}"}`;
    s += ' else {tags add "nx_step1"}}';
    L.push(`\t${i ? '\telse ' : '{if '}tagged "robz_nxr_${R}"\t${s}`);
  });
  L.push('\t\telse');
  L.push('\t\t{con "ROBZ-ALERT robz_nx_ratio_tag_missing: threshold row passed but no robz_nxr_ row, no load blast, in robz_loadgate.inc robz_nx_step_pick"}');
  L.push('\t}');
  L.push(')');
  L.push('; robz_nx_step_repick: at the explosion, picks the step again while the load is still over step 1 of its row;');
  L.push(';   a cook-off clears the box first, then the step picked at the gate stays.');
  L.push('(define "robz_nx_step_repick"');
  Rused.forEach((R, i) => L.push(`\t${i ? '\telse ' : '{if '}tagged "robz_nxr_${R}"\t{if explosive_amount ${stepCounts(R)[0]} ("robz_nx_step_pick")}`));
  L.push('\t}');
  L.push(')');
  // blasts
  L.push(`; robz_nx_blast_gen: the load blast of the picked step (offset 0 0 ${OFFSET_Z}); the vehicle blast c4 3 r 3-8 stays.`);
  L.push('(define "robz_nx_blast_gen"');
  for (let k = 7; k >= 1; k--) {
    const b = stepBlast(STEPS[k - 1]);
    const w = b.map(x => `{blastwave c4 ${x.c4} r0 ${x.r0} r1 ${x.r1} offset 0 0 ${OFFSET_Z}}`).join('');
    L.push(`\t${k === 7 ? '{if ' : '\telse '}tagged "nx_step${k}"\t${w}\t; ${STEPS[k - 1]} kg`);
  }
  L.push('\t\telse');
  L.push('\t\t{con "ROBZ-ALERT robz_nx_blast_step_none: load blast asked but no step picked, no load blast, in robz_loadgate.inc robz_nx_blast_gen"}');
  L.push('\t}');
  L.push(')');
  L.push('; robz_nx_drift_check: called when no generated threshold row matched.');
  L.push('(define "robz_nx_drift_check"');
  Rused.forEach((R, i) => L.push(`\t${i ? '\telse ' : '{if '}tagged "robz_nxr_${R}"\t{con "ROBZ-ALERT robz_nx_step_missing: def has robz_nxr_${R} but no robz_nxt_ row matched, class lines used, in robz_loadgate.inc"}`));
  L.push('\t}');
  L.push(')');
  L.push(...G);
  return L.join('\r\n') + '\r\n';
}

// ------------------------------------------------------------------ def tag lines
const MARK = 'LOADGATE';
const MARK_RE = new RegExp('^\\s*\\{tag\\s+"([^"]*)"\\s*\\}\\s*;\\s*' + MARK + '\\b');
function tagLine(o, indent) {
  const was = o.gateBefore.replace(/[()]/g, '').replace(/>/g, 'over');
  const what = o.mortar
    ? `base ${o.B} kg, mortar: never explodes, quiet wreck (owner, standing: "small guns and mortars neither explode nor burn out")`
    : o.tags[0] === 'robz_nxt_never'
    ? `base ${o.B} kg, not over the 2 kg floor: never explodes`
    : `base ${o.B} kg (count ${o.Bc}, other ${o.offset}), explodes over ${o.thrKg} kg = count ${o.Tc} (bucket ${o.T}), ${o.ratio} counts per kg (bucket ${o.R})`;
  return `${indent}{tag "${o.tags.join(' ')}"}\t; ${MARK} ${DATE} owner: "${OWNER}": ${what}; was the gate ${was}. build/loadgate/loadgate_gen.js, regenerated, do not edit`;
}
// line index of the closing brace of the top-level block (own line), skipping ; comments and strings
function closeAt(lines) {
  let depth = 0, opened = false;
  for (let i = 0; i < lines.length; i++) {
    const l = lines[i]; let inStr = false;
    for (let j = 0; j < l.length; j++) {
      const ch = l[j];
      if (inStr) { if (ch === '"') inStr = false; continue; }
      if (ch === '"') { inStr = true; continue; }
      if (ch === ';') break;
      if (ch === '{') { depth++; opened = true; }
      else if (ch === '}') { depth--; if (opened && depth === 0) return l.slice(0, j).trim() === '' ? i : -1; }
    }
  }
  return -1;
}
// real-case path of a mod-relative key
function realPath(base, rel) {
  let p = base;
  for (const part of rel.split('/')) {
    const hit = fs.readdirSync(p).find(n => n.toLowerCase() === part.toLowerCase());
    if (!hit) return null; p = path.join(p, hit);
  }
  return p;
}
const relRoot = abs => path.relative(ROOT, abs).split(path.sep).join('/');

// every def of the main mod that holds a LOADGATE line now (to remove lines of defs that no longer get tags)
function defsWithMark() {
  const out = [], walk = d => { for (const e of fs.readdirSync(d, { withFileTypes: true })) { const p = path.join(d, e.name); if (e.isDirectory()) walk(p); else if (/\.def$/i.test(e.name)) { const t = fs.readFileSync(p, 'latin1'); if (t.includes(MARK)) out.push(p); } } };
  walk(path.join(MODDIR, 'resource', 'entity', '-vehicle'));
  return out;
}

const files = [];   // {abs, old, new}
const problems = [];
const tagged = rows.filter(o => o.tags);
const want = new Map();
for (const o of tagged) {
  const abs = realPath(MODDIR, 'resource/entity/-vehicle/' + o.def);
  if (!abs) { problems.push('def not found: ' + o.def); continue; }
  want.set(abs.toLowerCase(), { abs, o });
}
for (const p of defsWithMark()) if (!want.has(p.toLowerCase())) want.set(p.toLowerCase(), { abs: p, o: null });
for (const { abs, o } of want.values()) {
  const old = fs.readFileSync(abs, 'latin1');
  const ls = old.split('\n');
  const mk = []; ls.forEach((l, i) => { if (MARK_RE.test(l.replace(/\r$/, ''))) mk.push(i); });
  const eolCr = old.includes('\r\n') ? '\r' : '';
  if (!o) { for (const i of mk.reverse()) ls.splice(i, 1); }
  else if (mk.length) {
    const ind = (/^\s*/.exec(ls[mk[0]]) || [''])[0], cr = /\r$/.test(ls[mk[0]]) ? '\r' : '';
    ls[mk[0]] = tagLine(o, ind) + cr;
    for (const i of mk.slice(1).reverse()) ls.splice(i, 1);
  } else {
    const at = closeAt(ls.map(l => l.replace(/\r$/, '')));
    if (at < 0) { problems.push('no place for the tag line (top block does not close on its own line): ' + relRoot(abs)); continue; }
    ls.splice(at, 0, tagLine(o, '\t') + eolCr);
  }
  const neu = ls.join('\n');
  if (neu !== old) files.push({ abs, old, new: neu, o });
}

// include and notes table
const incAbs = path.join(MODDIR, ...INC_REL.split('/'));
const incNew = includeText();
const incOld = fs.existsSync(incAbs) ? fs.readFileSync(incAbs, 'latin1') : null;
if (incOld !== incNew) files.push({ abs: incAbs, old: incOld, new: incNew });

function pad(s, n) { s = String(s == null ? '-' : s); return s.length >= n ? s : s + ' '.repeat(n - s.length); }
function notesText() {
  const L = [];
  L.push('# RobZ vehicle load gates (explode or burn out, and blast size, per vehicle)');
  L.push('');
  L.push(`Generated by build/loadgate/loadgate_gen.js (${DATE}); do not edit, rerun the generator (--apply, then --check).`);
  L.push(`Owner ${DATE}: "${OWNER}". Box kit option: --box-explosives=${BOX}. Nothing here has run in the game [T].`);
  L.push('');
  L.push('## Rule');
  L.push('');
  L.push('- B = kg of explosive that can detonate in the base load: HE filler, HEAT charges, AP bursters, mortar bombs,');
  L.push('  rockets (kg per round: notes/robz-ammo-load-counts.md and the blastscale seed). Not in B: the dynamite of every');
  L.push('  tank, frag grenades, 20-25 mm rounds, small arms, passengers and their kit; mines, charges and launcher rounds');
  L.push('  in the own box count only on a vehicle with a gun (skip mode); AT grenades never (skip mode).');
  L.push('- Threshold: the vehicle may explode while its load is over max(2 kg, 0.15 x B). In engine counts: that kg x the');
  L.push('  counts per kg of its own load + the count of what is aboard but not in B ("other"), so the dynamite cancels.');
  L.push('  Rounded to the nearest E12 bucket (tag robz_nxt_<bucket>). B of 2 kg or less: robz_nxt_never.');
  L.push(`- Blast: ${BLAST_SHARE} x the kg aboard when the step is picked; steps ${STEPS.join(', ')} kg; per step two blastwaves on the`);
  L.push('  cube-root curve (BALANCE 0zf). Step 1 is the least any exploding vehicle gets.');
  L.push('- "gone" = rounds of the load (fired in the mix of the load) that must be gone before it burns out instead.');
  L.push('- Guns that do not explode get the quiet wreck (cannon.inc); vehicles burn out (vehicle.inc robz_nx_burnout).');
  L.push('- Mortars (gun class, folder mortars/ or prop mortar / truck_mortar): robz_nxt_never whatever their B, so the');
  L.push('  quiet wreck (owner, standing: "small guns and mortars neither explode nor burn out").');
  L.push('');
  L.push('## Blast steps');
  L.push('');
  L.push('| step | kg after 0.65 | near blast           | far blast            |');
  L.push('|------|---------------|----------------------|----------------------|');
  STEPS.forEach((s, i) => { const b = stepBlast(s); L.push(`| ${pad(i + 1, 4)} | ${pad(s, 13)} | ${pad(`c4 ${b[0].c4} r ${b[0].r0}-${b[0].r1}`, 20)} | ${pad(`c4 ${b[1].c4} r ${b[1].r0}-${b[1].r1}`, 20)} |`); });
  L.push('');
  const n = rows.length, nt = rows.filter(o => o.tags && o.tags[0] !== 'robz_nxt_never').length, nn = rows.filter(o => o.tags && o.tags[0] === 'robz_nxt_never').length;
  const changed = rows.filter(o => o.before !== o.now);
  L.push('## Counts');
  L.push('');
  L.push(`- Fielded vehicle and gun defs: ${n}. Tagged with a threshold: ${nt}; robz_nxt_never: ${nn}; tag pass (unchanged):`);
  L.push(`  ${rows.filter(o => o.pass).length}; no tag (no class gate, B not over 2 kg): ${rows.filter(o => !o.tags && !o.pass).length}.`);
  L.push(`- Answer at full load changed: ${changed.length} (to explode: ${changed.filter(o => o.now === 'explodes').length}, to burn out or quiet wreck: ${changed.filter(o => o.now !== 'explodes').length}).`);
  L.push('');
  L.push('## Table (fielded defs, path under resource/entity/-vehicle/)');
  L.push('');
  const H = ['def', 'class', 'B kg', 'base count', 'other', 'thr kg', 'thr count', 'tag', 'ratio', 'step', 'gone', 'before', 'now'];
  const W = [44, 12, 7, 10, 6, 6, 9, 15, 5, 4, 5, 11, 11];
  L.push('| ' + H.map((x, i) => pad(x, W[i])).join(' | ') + ' |');
  L.push('|' + W.map(w => '-'.repeat(w + 2)).join('|') + '|');
  for (const o of rows.slice().sort((a, b) => a.def < b.def ? -1 : 1)) {
    const tag = o.pass ? o.pass : !o.tags ? '-' : o.tags[0] === 'robz_nxt_never' ? 'never' : 'nxt_' + o.T;
    L.push('| ' + [o.def, o.cls, o.B, o.full, o.offset, o.thrKg, o.T ? o.T : '-', tag, o.R || '-', o.step || '-', o.gone == null ? '-' : o.gone, o.before, o.now].map((x, i) => pad(x, W[i])).join(' | ') + ' |');
  }
  L.push('');
  return L.join('\n');
}
const notesAbs = path.join(ROOT, ...NOTES_REL.split('/'));
const notesNew = notesText();
const notesOld = fs.existsSync(notesAbs) ? fs.readFileSync(notesAbs, 'latin1') : null;
if (notesOld !== notesNew) files.push({ abs: notesAbs, old: notesOld, new: notesNew });

// sub-mod copies among the defs
let copyFiles = new Set();
try { copyFiles = new Set(JSON.parse(fs.readFileSync(path.join(SUBMOD, 'build', 'round_lines.json'), 'latin1')).rows.map(r => r.file.toLowerCase())); } catch (e) { /* no sub-mod */ }
const relMod = abs => path.relative(MODDIR, abs).split(path.sep).join('/');

// ------------------------------------------------------------------ report
const changed = rows.filter(o => o.before !== o.now);
console.log(`loadgate_gen ${MODE}: fielded defs ${rows.length}, tagged ${tagged.length} (never ${tagged.filter(o => o.tags[0] === 'robz_nxt_never').length}), threshold buckets ${Tused.length}, ratio buckets ${Rused.length}, box ${BOX}`);
console.log(`answer at full load changed: ${changed.length}`);
for (const o of changed) console.log(`  ${pad(o.def, 50)} ${pad(o.cls, 12)} B ${pad(o.B, 7)} ${o.before} -> ${o.now}`);
console.log(`files to write: ${files.length} (${files.filter(f => /\.def$/i.test(f.abs)).length} defs)`);
for (const p of problems) console.log('PROBLEM: ' + p);
const di = argv.indexOf('--dump');            // --dump <file>: every row as JSON (outside the mod), any mode
if (di >= 0) fs.writeFileSync(argv[di + 1], JSON.stringify({ T: Tused, R: Rused, rows }, null, 1));
if (MODE === 'plan') {
  console.log(`kg estimated from the HE line (${ESTIMATED.size} rounds):`);
  for (const [k, e] of [...ESTIMATED].sort()) console.log(`  ${pad(k, 52)} ${pad(e.type, 7)} count ${pad(e.count, 6)} kg ${e.kg}`);
  const unk = rows.filter(o => o.unknown > 0);
  if (unk.length) console.log('defs with rounds of unknown kg left out of B: ' + unk.map(o => o.name + ' ' + o.unknown).join(', '));
}

if (MODE === 'check') {
  // static drift: every robz_nxt_ / robz_nxr_ value on any def has a row in the include on disk
  const inc = incOld || '';
  for (const p of defsWithMark()) {
    const t = fs.readFileSync(p, 'latin1'), m = MARK_RE.exec((t.split('\n').find(l => MARK_RE.test(l.replace(/\r$/, ''))) || '').replace(/\r$/, ''));
    if (m) for (const tg of m[1].split(/\s+/)) if (!inc.includes(`tagged "${tg}"`)) problems.push('robz_nx_step_missing: ' + relRoot(p) + ' tag ' + tg + ' has no row in the include');
  }
  for (const f of files) problems.push('differs from a fresh run: ' + relRoot(f.abs));
  if (problems.length) { for (const p of problems) console.log('FAIL: ' + p); C.close(); process.exit(1); }
  console.log('check ok: tags, include and table match the loads'); C.close(); process.exit(0);
}
if (MODE === 'apply') {
  if (problems.length) { console.log('FAIL: problems above, nothing written'); C.close(); process.exit(1); }
  for (const f of files) {
    if (BACKUP && f.old != null) {
      const b = path.join(BACKUP, ...relRoot(f.abs).split('/'));
      if (!fs.existsSync(b)) { fs.mkdirSync(path.dirname(b), { recursive: true }); fs.writeFileSync(b, f.old, 'latin1'); }
    }
    fs.mkdirSync(path.dirname(f.abs), { recursive: true });
    fs.writeFileSync(f.abs, f.new, 'latin1');
    console.log('wrote ' + relRoot(f.abs));
  }
  const copies = files.filter(f => copyFiles.has(relMod(f.abs).toLowerCase()));
  if (copies.length) console.log(`sub-mod copies to regenerate (${copies.length}): run node build/gen_copies.js in "robz shrapnel canister"\n  ` + copies.map(f => relMod(f.abs)).join('\n  '));
}
C.close();

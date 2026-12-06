#!/usr/bin/env node
// ============================================================================
// mantletplate.js - a thin turret plate behind every mantlet that has no
//                   turret (or casemate) volume behind it; mantlets count as gun
// ============================================================================
//
// Owner 2026-12-06: "Add a thin plate behind the mantlet if there is not anything there. That is the turret hit box.
//   Just piercing the mantlet should only damage the gun. It has to go inside what would be the actual turret to damage
//   the turret. Some models already have a turret piece behind it"
// Owner 2026-12-06 (plate armour): "No the plate should be 0.1mm as you should have already added correct thickneses
//   in that location before"
//
// What it does (dry run by default, --write to write)
//   1. Survey. Every vehicle def (resource/entity/-vehicle/**.def) with a mantlet volume in its model (tag mantlet or
//      mantlet_gun, or "mant" in the name). Volume tags follow the engine rule (armordata_engine.js). For each mantlet:
//      7 x 7 rays over its frontal outline, fired from the front along the forward axis (gun at rest; every model here
//      rests the gun forward). For each ray that enters the mantlet, the first volume entered after it (not gun, track,
//      shield, detail, inner, hole, crew, other mantlet) is "behind": turret-tagged, body-tagged (casemate) or other.
//      Verdict: has   = turret or body behind on >= 90 % of the rays (the turret piece is already there);
//               needs = less than that.
//   2. Plate (needs only, per model and mantlet volume). A Box volume "plate_<mantlet>" on the turret bone (the bone
//      named "turret", else the bone of the first turret-tagged volume, else the mantlet's own bone, said in the table).
//      Axes = the bone axes; the bone axis closest to forward must be within 11 deg of it, else the unit is skipped.
//      Footprint = the rays through the mantlet with nothing behind (cell-exact rectangle, clipped to the mantlet
//      outline); front face 0.1 unit (5 mm) behind the rear-most point of the mantlet; depth 0.6 unit (3 cm).
//      Checks: leak (front rays that hit the plate without passing the mantlet), sticks out (outside the turret
//      volumes' box and the model mesh box), crew boxes hit. A plate with leak > 15 % or outside the model is skipped.
//   3. Def block per def (or shared .inc) of that model, after the line that last sets the mantlet's tags:
//        {volume "plate_<m>" {tags "turret" "mantlet_plate"} [{component "turret"}] {thickness 0.1}}
//      0.1 mm on every side (owner), turret tag so the turret pierce / hit / counter rows run on it, tag mantlet_plate
//      so tank.inc can keep it out of the shatter roll. No armour area covers the name "plate_*" (checked per def).
//   4. Mantlet macros armor_mantlet / armor_spa_mantlet (properties/tank_unarmed.ext): {tags "mantlet turret"} ->
//      {tags "mantlet" "mantlet_gun"}: every mantlet counts as gun (decision 3.1 superseded).
//   5. tank.inc damage_process_pierce: the plate gets no shatter roll (else volume "mantlet_plate", before turret) and
//      the alert robz_mantlet_plate_no_turret.
//   Every changed game file gets a dated ";" comment quoting the owner. Rerun safe: a second run changes 0 files.
//
// Byte safety: read and write latin1 (cp1251 kept); each line keeps its own line ending; every anchor matched exactly
//   once, else the file is skipped with an ALERT line.
//
// Usage
//   node mantletplate.js [--write] [--root <mod tree>] [--json <out.json>] [--only <def name>[,..]]
// ============================================================================
'use strict';
const fs = require('fs');
const path = require('path');
const A = require('./armordata_engine.js');
const sceneload = require('C:/dev/as64/src/tools/lib/model/sceneload.js');
const trace = require('C:/dev/as64/src/tools/lib/model/trace.js');
const stage = require('C:/dev/as64/src/tools/soedit/stage.js');
const game = require('C:/dev/as64/src/tools/lib/gamedir').resolve({}).dir;

const args = process.argv.slice(2);
const WRITE = args.includes('--write');
const argv = (k, d) => { const i = args.indexOf(k); return i >= 0 ? args[i + 1] : d; };
const ROOT = path.resolve(argv('--root', 'E:/RobZ Realism/robz realism mod 1.31.0'));
const JSON_OUT = argv('--json', null);
const ONLY = argv('--only', null) ? new Set(argv('--only').split(',').map((s) => s.toLowerCase())) : null;

const DATE = '2026-12-06';
const OWNER = 'Add a thin plate behind the mantlet if there is not anything there. That is the turret hit box. Just' +
  ' piercing the mantlet should only damage the gun. It has to go inside what would be the actual turret to damage' +
  ' the turret. Some models already have a turret piece behind it';
const OWNER_SHORT = 'Add a thin plate behind the mantlet if there is not anything there. That is the turret hit box';
const OWNER_MM = 'No the plate should be 0.1mm as you should have already added correct thickneses in that location before';
const HAS_SHARE = 0.9;            // turret / body behind on at least this share of the rays = has a piece
const GRID = 7;                   // rays per axis over the mantlet outline
const GAP = 0.1;                  // units (1 unit = 5 cm) between the mantlet rear and the plate front
const DEPTH = 0.6;                // units, plate depth (3 cm)
const MAX_LEAK = 0.15;            // share of front rays on the plate that miss the mantlet
const ALIGN = Math.cos(11 * Math.PI / 180);
const SKIP = /^(gun|gun_breech|gun\d.*|gun_.*|mgun.*|track.*|shield.*|wheel.*|roller.*|inbody.*|inturret.*|incasemate|inventory.*|crew.*|highlights.*|internal_components|vertical_drive|transmission|hole_.*|turret_drive|ram|detail.*|zip.*|cupola.*)$/i;
const lc = (s) => String(s).toLowerCase();
const fmt = (x) => { const r = Math.round(x * 10000) / 10000; return String(Object.is(r, -0) ? 0 : r); };

// ---------------------------------------------------------------- geometry helpers
const sub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]];
const dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
function rot(m) { return [m.slice(0, 3), m.slice(3, 6), m.slice(6, 9)]; }            // rows = local axes in world
function toLocal(m, p) {                                                                // world point -> bone local
  const inv = trace.invert(m);
  return trace.transformPoint(inv, p);
}
function shapePoints(s) {
  const pts = [];
  if (s.triangles) for (let i = 0; i < s.triangles.length; i += 3) pts.push(trace.transformPoint(s.matrix, [s.triangles[i], s.triangles[i + 1], s.triangles[i + 2]]));
  else if (s.size) { for (const a of [-0.5, 0.5]) for (const b of [-0.5, 0.5]) for (const c of [-0.5, 0.5]) pts.push(trace.transformPoint(s.matrix, [a * s.size[0], b * s.size[1], c * s.size[2]])); }
  else { const c = [s.matrix[9], s.matrix[10], s.matrix[11]]; const r = s.radius || 4; const h = (s.length || 0) / 2 + r; for (const d of [-h, h]) for (const e of [-h, h]) for (const f of [-h, h]) pts.push([c[0] + d, c[1] + e, c[2] + f]); }
  return pts;
}
function box(pts) {
  return { mn: [0, 1, 2].map((i) => Math.min(...pts.map((p) => p[i]))), mx: [0, 1, 2].map((i) => Math.max(...pts.map((p) => p[i]))) };
}

// ---------------------------------------------------------------- byte-safe text
function readLines(file) {
  const text = fs.readFileSync(file, 'latin1');
  const parts = text.split(/(\r\n|\n|\r)/);
  const lines = [];
  for (let i = 0; i < parts.length; i += 2) lines.push({ body: parts[i], eol: parts[i + 1] || '' });
  return { text, lines };
}
function esc(s) { return String(s).replace(/[.*+?^${}()|[\]\\]/g, '\\$&'); }
function depthsOf(lines) {                              // brace depth before each line (strings and ; comments left out)
  const d = []; let n = 0;
  for (const l of lines) { d.push(n); const b = l.body.replace(/"[^"]*"/g, '""').replace(/;.*$/, ''); for (const ch of b) { if (ch === '{') n++; else if (ch === '}') n--; } }
  return d;
}
function joinLines(lines) { return lines.map((l) => l.body + l.eol).join(''); }
function eolOf(lines) { const l = lines.find((x) => x.eol); return l ? l.eol : '\r\n'; }

// ---------------------------------------------------------------- survey
const opts = { game, folder: ROOT, mods: [] };
const src = A.openSource(opts); opts.src = src;
const keys = A.keys(src).filter((k) => k.startsWith('resource/entity/-vehicle/') && k.endsWith('.def')).sort();
const alerts = [];
const rows = [];                       // one per def and mantlet volume
const models = new Map();              // model key -> { scene info, mantlets: Map(name -> plate plan) }
let sceneKey = null, sceneL = null, sharedSrc = null;

function loadScene(model) {
  if (sceneKey === model) return sceneL;
  sceneKey = model;
  if (!sharedSrc) sharedSrc = stage.openSource({ game, mods: [], overlay: { root: path.join(ROOT, 'resource'), prefix: 'resource/' } });
  sceneL = sceneload.load(model, { game, source: sharedSrc });   // one game view for all models (a view per load costs seconds)
  try { sceneL.files.close(); } catch (e) { /* closed */ }
  return sceneL;
}

let nDone = 0;
for (const key of keys) {
  const unit = path.basename(key, '.def');
  if (ONLY && !ONLY.has(lc(unit))) continue;
  if (++nDone % 200 === 0) process.stderr.write('defs ' + nDone + ' of ' + keys.length + '\n');
  let r;
  try { r = A.vehicleArmor(key, opts); } catch (e) { continue; }
  if (!r || !r.model) continue;
  const vols = Object.values(r.volumes);
  const isM = (v) => v.tags.map(lc).some((t) => t === 'mantlet' || t === 'mantlet_gun') || /mant/i.test(v.name);
  const isPlate = (v) => /^plate_/i.test(v.name) || v.tags.map(lc).includes('mantlet_plate');
  const mants = vols.filter((v) => isM(v) && v.inModel && !isPlate(v));
  if (!mants.length) continue;
  if (/\/x\//i.test(key) || /_xx\.def$/i.test(key)) { for (const m of mants) rows.push({ key, unit, model: r.model, vol: m.name, verdict: 'skip', why: 'wreck entity (x folder), left out' }); continue; }
  const L = loadScene(r.model);
  if (!L || !L.scene) { for (const m of mants) rows.push({ key, unit, model: r.model, vol: m.name, verdict: 'skip', why: 'model not loaded: ' + (L && L.error) }); continue; }
  const sc = L.scene;
  const shapes = sc.volumes.filter((v) => v.shape).map((v) => Object.assign({}, v.shape, { id: v.id }));
  const byId = new Map(sc.volumes.map((v) => [v.id, v]));
  const av = (name) => r.volumes[name] || vols.find((x) => lc(x.name) === lc(name));
  const F = trace.unit(sc.bones[0].world.slice(0, 3));
  const ax = [0, 1, 2].sort((a, b) => Math.abs(F[a]) - Math.abs(F[b])).slice(0, 2);
  let M = models.get(r.model);
  if (!M) { M = { model: r.model, defs: new Set(), plans: new Map(), sceneBounds: sc.meshBounds || sc.bounds || null }; models.set(r.model, M); }
  M.defs.add(key);
  for (const m of mants) {
    const sv = sc.volumes.find((v) => lc(v.name) === lc(m.name) && v.shape);
    const row = { key, unit, model: r.model, vol: m.name, tags: m.tags.join('|'), bone: sv ? sv.bone : null };
    rows.push(row);
    if (!sv) { row.verdict = 'skip'; row.why = 'no shape in the model'; continue; }
    const pts = shapePoints(sv.shape); const B = box(pts);
    let on = 0; const cnt = { turret: 0, body: 0, other: 0, none: 0, plate: 0 }; const what = new Map(); const gaps = [];
    for (let i = 0; i < GRID; i++) for (let j = 0; j < GRID; j++) {
      const aim = [(B.mn[0] + B.mx[0]) / 2, (B.mn[1] + B.mx[1]) / 2, (B.mn[2] + B.mx[2]) / 2];
      aim[ax[0]] = B.mn[ax[0]] + (B.mx[ax[0]] - B.mn[ax[0]]) * (i + 0.5) / GRID;
      aim[ax[1]] = B.mn[ax[1]] + (B.mx[ax[1]] - B.mn[ax[1]]) * (j + 0.5) / GRID;
      const ray = { origin: [aim[0] + F[0] * 400, aim[1] + F[1] * 400, aim[2] + F[2] * 400], dir: [-F[0], -F[1], -F[2]] };
      const ev = trace.traceEvents(ray, shapes);
      const k = ev.findIndex((h) => h.enter && h.id === sv.id);
      if (k < 0) continue;
      on++;
      const nx = ev.slice(k + 1).find((h) => {
        if (!h.enter) return false;
        const v = byId.get(h.id); if (!v) return false;
        const a = av(v.name);
        if (a && isPlate(a)) return true;
        if (SKIP.test(v.name)) return false;
        if (a ? isM(a) : /mant/i.test(v.name)) return false;
        return true;
      });
      if (!nx) { cnt.none++; gaps.push([i, j]); continue; }
      const v = byId.get(nx.id), a = av(v.name), tg = a ? a.tags.map(lc) : [lc(v.name)];
      const cls = a && isPlate(a) ? 'plate' : (tg.includes('turret') || /^turret/i.test(v.name)) ? 'turret' : (tg.includes('body') || /^(body|casemate|superstructure|hull)/i.test(v.name)) ? 'body' : 'other';
      cnt[cls]++;
      if (cls === 'other') gaps.push([i, j]);
      const kk = v.name + ' ' + cls; what.set(kk, (what.get(kk) || 0) + 1);
    }
    row.rays = on; row.cnt = cnt;
    row.behind = [...what].sort((x, y) => y[1] - x[1]).map(([a, b]) => a + ' ' + b).join('; ') || 'nothing';
    const good = cnt.turret + cnt.body + cnt.plate;
    row.share = on ? good / on : 0;
    if (!on) { row.verdict = 'skip'; row.why = 'no front ray meets the mantlet'; continue; }
    if (cnt.plate) {
      // the box is in the model; the def block may still be missing (a run that stopped between the two, or a new def)
      const pn = 'plate_' + lc(m.name), pv = av(pn);
      if (pv && pv.tags.map(lc).includes('mantlet_plate')) { row.verdict = 'has plate'; continue; }
      let plan = M.plans.get(lc(m.name));
      if (!plan) { const ps = sc.volumes.find((v) => lc(v.name) === pn); plan = { mantlet: m.name, defsNeed: new Set(), name: pn, bone: ps ? ps.bone : '?', boneWhy: 'box already in the model', defOnly: true }; M.plans.set(lc(m.name), plan); }
      plan.defsNeed.add(key); row.plate = pn; row.verdict = 'has plate, def block missing'; continue;
    }
    if (row.share >= HAS_SHARE) { row.verdict = cnt.turret >= cnt.body ? 'has turret' : 'has casemate'; continue; }
    row.verdict = 'needs';
    // ---- plate plan, per model + mantlet (first def that needs it decides; later defs must agree)
    let plan = M.plans.get(lc(m.name));
    if (!plan) {
      plan = { mantlet: m.name, defsNeed: new Set(), name: 'plate_' + lc(m.name) };
      M.plans.set(lc(m.name), plan);
      // bone
      const bones = sc.bones;
      let bi = bones.findIndex((b) => lc(b.name) === 'turret');
      let boneWhy = 'turret bone';
      if (bi < 0) {
        const tv = sc.volumes.find((v) => { const a = av(v.name); return a && a.tags.map(lc).includes('turret') && v.boneIndex >= 0; });
        if (tv) { bi = tv.boneIndex; boneWhy = 'bone of turret volume ' + tv.name; }
      }
      if (bi < 0) { bi = sv.boneIndex; boneWhy = 'mantlet bone (no turret bone or turret volume): elevates with the gun'; }
      const bone = bones[bi]; plan.bone = bone.name; plan.boneWhy = boneWhy;
      const BW = bone.world; const R = rot(BW);
      // forward in bone axes
      const fl = R.map((axis) => dot(trace.unit(axis), F));
      const fa = [0, 1, 2].sort((a, b) => Math.abs(fl[b]) - Math.abs(fl[a]))[0];
      if (Math.abs(fl[fa]) < ALIGN) { plan.skip = 'bone axes not aligned with forward (' + fl.map(fmt).join(' ') + ')'; }
      else {
        const s = Math.sign(fl[fa]);                           // +1: local axis fa points forward
        const la = [0, 1, 2].filter((x) => x !== fa);
        const qs = pts.map((p) => toLocal(BW, p));
        const rear = s > 0 ? Math.min(...qs.map((q) => q[fa])) : Math.max(...qs.map((q) => q[fa]));
        // gap cells -> local rectangle: cell centres in world -> local, half cell margin
        const cellW = [0, 1].map((n) => (B.mx[ax[n]] - B.mn[ax[n]]) / GRID);
        const corners = [];
        for (const [i, j] of gaps) for (const di of [-0.5, 0.5]) for (const dj of [-0.5, 0.5]) {
          const p = [(B.mn[0] + B.mx[0]) / 2, (B.mn[1] + B.mx[1]) / 2, (B.mn[2] + B.mx[2]) / 2];
          p[ax[0]] = B.mn[ax[0]] + cellW[0] * (i + 0.5 + di);
          p[ax[1]] = B.mn[ax[1]] + cellW[1] * (j + 0.5 + dj);
          corners.push(toLocal(BW, p));
        }
        const mlo = la.map((a) => Math.min(...qs.map((q) => q[a]))), mhi = la.map((a) => Math.max(...qs.map((q) => q[a])));
        const lo = la.map((a, n) => Math.max(mlo[n], Math.min(...corners.map((q) => q[a]))));
        const hi = la.map((a, n) => Math.min(mhi[n], Math.max(...corners.map((q) => q[a]))));
        const size = [0, 0, 0], pos = [0, 0, 0];
        size[fa] = DEPTH; pos[fa] = rear - s * (GAP + DEPTH / 2);
        la.forEach((a, n) => { size[a] = hi[n] - lo[n]; pos[a] = (lo[n] + hi[n]) / 2; });
        plan.size = size; plan.pos = pos; plan.fa = fa; plan.sign = s;
        // world box of the plate for checks
        const pm = [...BW.slice(0, 9)];
        const wc = trace.transformPoint(BW, pos);
        const plateShape = { id: '__plate', kind: 'box', size, matrix: [...pm, wc[0], wc[1], wc[2]] };
        // leak: front rays over the plate footprint
        let onPlate = 0, leak = 0, crew = 0, turretOverlap = 0;
        const pb = box(shapePoints(plateShape));
        for (let i = 0; i < 9; i++) for (let j = 0; j < 9; j++) {
          const aim = [(pb.mn[0] + pb.mx[0]) / 2, (pb.mn[1] + pb.mx[1]) / 2, (pb.mn[2] + pb.mx[2]) / 2];
          aim[ax[0]] = pb.mn[ax[0]] + (pb.mx[ax[0]] - pb.mn[ax[0]]) * (i + 0.5) / 9;
          aim[ax[1]] = pb.mn[ax[1]] + (pb.mx[ax[1]] - pb.mn[ax[1]]) * (j + 0.5) / 9;
          const ray = { origin: [aim[0] + F[0] * 400, aim[1] + F[1] * 400, aim[2] + F[2] * 400], dir: [-F[0], -F[1], -F[2]] };
          const ev = trace.traceEvents(ray, shapes.concat([plateShape]));
          const kp = ev.findIndex((h) => h.enter && h.id === '__plate');
          if (kp < 0) continue;
          onPlate++;
          if (!ev.slice(0, kp).some((h) => h.enter && h.id === sv.id)) leak++;
          const after = ev.slice(kp + 1).find((h) => h.enter && byId.get(h.id) && !SKIP.test(byId.get(h.id).name));
          if (after) { const a = av(byId.get(after.id).name); if (a && a.tags.map(lc).includes('turret') && after.t - ev[kp].t < DEPTH * 2) turretOverlap++; }
        }
        for (const v of sc.volumes) if (v.shape && /^crew|^inventory/i.test(v.name)) {
          const vb = box(shapePoints(v.shape));
          if ([0, 1, 2].every((i) => vb.mn[i] < pb.mx[i] && vb.mx[i] > pb.mn[i])) crew++;
        }
        const tvs = sc.volumes.filter((v) => { const a = av(v.name); return v.shape && a && a.tags.map(lc).includes('turret'); });
        const meshB = sc.meshBounds ? { mn: [sc.meshBounds.min.x ?? sc.meshBounds.min[0], sc.meshBounds.min.y ?? sc.meshBounds.min[1], sc.meshBounds.min.z ?? sc.meshBounds.min[2]], mx: [sc.meshBounds.max.x ?? sc.meshBounds.max[0], sc.meshBounds.max.y ?? sc.meshBounds.max[1], sc.meshBounds.max.z ?? sc.meshBounds.max[2]] } : null;
        const inBox = (b) => b && [0, 1, 2].every((i) => pb.mn[i] >= b.mn[i] - 0.5 && pb.mx[i] <= b.mx[i] + 0.5);
        plan.inMesh = meshB ? inBox(meshB) : null;
        plan.inTurretBox = tvs.length ? inBox(box([].concat(...tvs.map((v) => shapePoints(v.shape))))) : null;
        plan.leak = onPlate ? leak / onPlate : 1; plan.onPlate = onPlate; plan.crew = crew; plan.turretOverlap = turretOverlap;
        plan.gapRays = gaps.length; plan.rays = on;
        plan.sizeM = size.map((x) => Math.round(x * 5 * 10) / 10);   // cm
        if (!(size[la[0]] > 0.2 && size[la[1]] > 0.2)) plan.skip = 'footprint too small';
        else if (plan.leak > MAX_LEAK) plan.skip = 'leak ' + Math.round(plan.leak * 100) + ' % of front rays on the plate miss the mantlet';
        else if (plan.inMesh === false) plan.skip = 'plate outside the model mesh box';
        // a clean first round (owner 2026-12-06: the next deploy is posted publicly): plates only inside a real turret
        else if (lc(plan.bone) !== 'turret') plan.skip = 'no turret bone under the mantlet (casemate or open mount): owner pick, plate on ' + plan.bone + ' left out';
        else if (plan.inTurretBox !== true) plan.skip = 'plate not inside the turret volumes (' + plan.inTurretBox + '): casemate, hull gun or no turret volume; left out';
      }
    }
    plan.defsNeed.add(key);
    row.plate = plan.name;
    if (plan.skip) { row.verdict = 'skip'; row.why = plan.skip; }
  }
}

// ---------------------------------------------------------------- write plan
const changes = [];              // { file, what }
const shifted = new Map();       // file key -> [[line, n]] lines this run inserted (the source cache keeps old numbers)
function shiftOf(k, line) { return (shifted.get(k) || []).filter(([l]) => l < line).reduce((a, [, n]) => a + n, 0); }
function relFile(k) { return path.join(ROOT, k); }

function mdlInsert(model, plan) {
  const file = relFile(model);
  if (!fs.existsSync(file)) { alerts.push('SKIP mantletplate: ' + model + ': model only in the game or another mod, not in the loose tree (no copy made)'); return 'alert'; }
  const { text, lines } = readLines(file);
  if (new RegExp('^\\{Volume\\s+"' + plan.name + '"', 'im').test(text)) return 'present';
  const idx = lines.findIndex((l) => new RegExp('^\\s*\\{Volume\\s+"' + plan.mantlet.replace(/[.*+?^${}()|[\]\\]/g, '\\$&') + '"\\s*$', 'i').test(l.body));
  const all = lines.filter((l) => new RegExp('^\\s*\\{Volume\\s+"' + plan.mantlet + '"\\s*$', 'i').test(l.body)).length;
  if (idx < 0 || all !== 1) { alerts.push('ALERT mantletplate: ' + model + ': Volume "' + plan.mantlet + '" found ' + all + ' times, skipped'); return 'alert'; }
  let depth = 0, end = -1;
  for (let i = idx; i < lines.length; i++) {
    const b = lines[i].body.replace(/;.*$/, '');
    for (const ch of b) { if (ch === '{') depth++; else if (ch === '}') depth--; }
    if (depth === 0) { end = i; break; }
  }
  if (end < 0) { alerts.push('ALERT mantletplate: ' + model + ': no end of Volume "' + plan.mantlet + '"'); return 'alert'; }
  const eol = eolOf(lines);
  const sz = plan.size.map(fmt), ps = plan.pos.map(fmt);
  const add = [
    '; ' + DATE + ' (owner: "' + OWNER + '"; plate armour, owner: "' + OWNER_MM + '"): new box ' + plan.name +
      ' on bone ' + plan.bone + ' (' + plan.boneWhy + '), the turret hit box behind ' + plan.mantlet + ': ' + sz.join(' x ') +
      ' units (' + plan.sizeM.join(' x ') + ' cm), front face ' + GAP + ' unit behind the rear of the mantlet, over the part of the mantlet' +
      ' with no turret volume behind it (rays ' + plan.gapRays + ' of ' + plan.rays + '); made by build/mantletplate/mantletplate.js; was: no volume',
    '{Volume "' + plan.name + '"',
    '\t{Box ' + sz.join(' ') + '}',
    '\t{Bone "' + plan.bone + '"}',
    '\t{Position ' + ps.join('\t') + '}',
    '}'];
  lines.splice(end + 1, 0, ...add.map((b) => ({ body: b, eol })));
  if (WRITE) fs.writeFileSync(file, joinLines(lines), 'latin1');
  changes.push({ file: model, what: 'mdl volume ' + plan.name });
  return 'added';
}

function defInsert(defKey, plan, hasComponentTurret) {
  // where: the last tag block of the mantlet volume inside a vehicle file, else its macro call site
  const r = A.vehicleArmor(defKey, opts);
  const mv = r.volumes[plan.mantlet] || Object.values(r.volumes).find((v) => lc(v.name) === lc(plan.mantlet));
  if (Object.values(r.volumes).some((v) => lc(v.name) === plan.name && v.tags.map(lc).includes('mantlet_plate'))) return 'present';   // the model box alone does not count
  const log = (mv && mv.tagLog) || [];
  let at = null;   // let: the fallback below sets it
  for (const t of log) {
    if (t.file.startsWith('resource/entity/')) at = { file: t.file, line: t.line };
    else if (t.via) { const m = /^(.*):(\d+)$/.exec(t.via); if (m && m[1].startsWith('resource/entity/')) at = { file: m[1], line: +m[2] }; }
  }
  // no def line sets its tags (a model-only mantlet): the def file's own top-level {volume "<m>" ...} block, else skip
  const own = defKey;
  if (!at) {
    const L0 = readLines(relFile(own)).lines; const d0 = depthsOf(L0);
    const re = new RegExp('^\\s*\\{volume\\s+"' + esc(plan.mantlet) + '"(\\s|\\}|;|$)', 'i');
    let best = null;
    L0.forEach((l, i) => { if (re.test(l.body) && (best === null || d0[i] < d0[best] || (d0[i] === d0[best] && i > best))) best = i; });
    if (best === null) { alerts.push('ALERT mantletplate: ' + defKey + ': no def line names ' + plan.mantlet + ', skipped'); return 'alert'; }
    at = { file: own, line: best + 1 };
  }
  const file = relFile(at.file);
  const { text, lines } = readLines(file);
  if (new RegExp('\\{volume\\s+"' + plan.name + '"', 'i').test(text)) return 'present';
  const atLine0 = at.line + shiftOf(at.file, at.line);
  if (!lines[atLine0 - 1]) { alerts.push('ALERT mantletplate: ' + at.file + ':' + at.line + ' out of range'); return 'alert'; }
  // statement that holds the line: the {volume "<m>" block (or the macro call) it sits in, to its closing brace
  const dep = depthsOf(lines);
  let s = atLine0 - 1;
  const vre = new RegExp('\\{volume\\s+"' + esc(plan.mantlet) + '"', 'i');
  if (!vre.test(lines[s].body) && !/^\s*\(/.test(lines[s].body)) {
    let j = s - 1; while (j >= 0 && !(vre.test(lines[j].body) && dep[j] < dep[s])) j--;
    if (j < 0) { alerts.push('ALERT mantletplate: ' + at.file + ':' + at.line + ' not inside a ' + plan.mantlet + ' block, skipped'); return 'alert'; }
    s = j;
  }
  let k = s; while (k < lines.length - 1 && dep[k + 1] > dep[s]) k++;
  const atLine = k + 1;                                   // insert after line index k
  const ln = lines[s];
  const indent = (ln.body.match(/^\s*/) || [''])[0];
  const eol = ln.eol || eolOf(lines);
  const needGun = mv && !mv.tags.map(lc).includes('mantlet_gun') && !log.some((x) => /properties\//.test(x.file));
  const add = [
    indent + '; ' + DATE + ' (owner: "' + OWNER_SHORT + '"; "Just piercing the mantlet should only damage the gun"; plate armour, owner: "' +
      OWNER_MM + '"): ' + plan.name + ' is the turret hit box behind ' + plan.mantlet + ' (box in the model, bone ' + plan.bone +
      '): tag turret, so a shell that goes through the mantlet and on into the turret runs the turret rows; 0.1 mm on every side' +
      ' (the mantlet figure is the armour there); tag mantlet_plate keeps it out of the shatter roll (tank.inc); no armour area' +
      ' covers the name plate_*; was: no volume' + (needGun ? '. The mantlet itself joins the gun group (tag mantlet_gun: gun rows only, no spall); was: tags ' + mv.tags.join(' ') : ''),
    ...(needGun ? [indent + '{volume "' + plan.mantlet + '" {tags "mantlet_gun"}}'] : []),
    indent + '{volume "' + plan.name + '" {tags "turret" "mantlet_plate"}' + (hasComponentTurret ? ' {component "turret"}' : '') + ' {thickness 0.1}}'];
  lines.splice(atLine, 0, ...add.map((b) => ({ body: b, eol })));
  if (!shifted.has(at.file)) shifted.set(at.file, []);
  shifted.get(at.file).push([k + 1 - shiftOf(at.file, k + 1) + 0.5, add.length]);   // source lines after this one move down
  if (WRITE) fs.writeFileSync(file, joinLines(lines), 'latin1');
  changes.push({ file: at.file, what: 'def volume ' + plan.name + (needGun ? ' + mantlet_gun tag' : '') + ' at line ' + (k + 2) + ' (for ' + path.basename(defKey) + ')' });
  return 'added';
}

function macroFix() {
  const k = 'resource/properties/tank_unarmed.ext';
  const file = relFile(k);
  const { lines } = readLines(file);
  const hits = [];
  lines.forEach((l, i) => { if (/^\s*\{tags "mantlet turret"\}\s*$/.test(l.body)) hits.push(i); });
  if (!hits.length) return 0;
  if (hits.length !== 2) { alerts.push('ALERT mantletplate: tank_unarmed.ext: {tags "mantlet turret"} found ' + hits.length + ' times (want 2), skipped'); return 0; }
  for (const i of hits.reverse()) {
    const indent = lines[i].body.match(/^\s*/)[0];
    lines[i].body = indent + '{tags "mantlet" "mantlet_gun"}';
    lines.splice(i, 0, { body: indent + '; ' + DATE + ' (owner: "' + OWNER_SHORT + '. Just piercing the mantlet should only damage the gun.' +
      ' It has to go inside what would be the actual turret to damage the turret"): every mantlet counts as gun (mantlet_gun: gun rows only,' +
      ' no spall, no turret rows); the turret rows run when the shell goes on into the turret volume or the 0.1 mm plate behind the mantlet' +
      ' (build/mantletplate); decision 3.1 above superseded; was {tags "mantlet turret"}', eol: lines[i].eol });
  }
  if (WRITE) fs.writeFileSync(file, joinLines(lines), 'latin1');
  changes.push({ file: k, what: 'armor_mantlet / armor_spa_mantlet tags mantlet mantlet_gun' });
  return 2;
}

function tankIncFix() {
  const k = 'resource/set/interaction_entity/tank.inc';
  const file = relFile(k);
  const { text, lines } = readLines(file);
  if (text.indexOf('volume "mantlet_plate"') >= 0) return 0;
  // anchor 1: the cupola pair in the shatter chain (the only one)
  const a1 = []; lines.forEach((l, i) => { if (/^\t+else volume "cupola"\s*$/.test(l.body) && lines[i + 1] && /^\t+\("robz_shatter_none"\)\s*$/.test(lines[i + 1].body)) a1.push(i); });
  // anchor 2: the gun_hit line of damage_process_pierce (the only one)
  const a2 = []; lines.forEach((l, i) => { if (/^\t+\("gun_hit" rand\(%pierce_gun_main\)\)\s*$/.test(l.body)) a2.push(i); });
  if (a1.length !== 1 || a2.length !== 1) { alerts.push('ALERT mantletplate: tank.inc anchors cupola-shatter ' + a1.length + ', gun_hit ' + a2.length + ' (want 1, 1), skipped'); return 0; }
  const eol = lines[a1[0]].eol;
  const t1 = lines[a1[0]].body.match(/^\t*/)[0], t1b = lines[a1[0] + 1].body.match(/^\t*/)[0];
  const t2 = lines[a2[0]].body.match(/^\t*/)[0];
  // insert the later anchor first so the earlier index stays right
  const ins2 = [
    t2 + '; ' + DATE + ' (owner: "' + OWNER_SHORT + '"): ALERT robz_mantlet_plate_no_turret: a pierced plate_mantlet volume (the turret hit box behind' +
      ' the mantlet, build/mantletplate) without the turret tag runs no turret rows: its def block {volume "plate_mantlet" {tags "turret"' +
      ' "mantlet_plate"} ...} is missing, for example in a stale whole-file copy of a sub-mod. Costs one tag test per pierce.',
    t2 + '{if volume "plate_mantlet" {if not volume "turret" {con "ROBZ-ALERT robz_mantlet_plate_no_turret: a plate_mantlet volume has no turret' +
      ' tag, so a shell through the mantlet does no turret damage; add the def block from build/mantletplate (or rerun gen_copies.js of the' +
      ' sub-mod), in tank.inc damage_process_pierce"}}}'];
  const ins1 = [
    t1 + '; ' + DATE + ' (owner: "' + OWNER_SHORT + '"): the 0.1 mm turret plate behind a mantlet (tag mantlet_plate, build/mantletplate) is not a main' +
      ' plate: no second shatter roll after the one on the mantlet; before turret, which it also carries; was: none (no such volume)',
    t1 + 'else volume "mantlet_plate"',
    t1b + '("robz_shatter_none")'];
  if (a2[0] > a1[0]) { lines.splice(a2[0], 0, ...ins2.map((b) => ({ body: b, eol }))); lines.splice(a1[0] + 2, 0, ...ins1.map((b) => ({ body: b, eol }))); }
  else { lines.splice(a1[0] + 2, 0, ...ins1.map((b) => ({ body: b, eol }))); lines.splice(a2[0], 0, ...ins2.map((b) => ({ body: b, eol }))); }
  if (WRITE) fs.writeFileSync(file, joinLines(lines), 'latin1');
  changes.push({ file: k, what: 'shatter: mantlet_plate no roll; alert robz_mantlet_plate_no_turret' });
  return 1;
}

// models with a plan that is not skipped
const results = [];
for (const M of models.values()) {
  for (const plan of M.plans.values()) {
    if (plan.skip) continue;
    const res = { model: M.model, plate: plan.name, mdl: mdlInsert(M.model, plan), defs: [] };
    if (res.mdl === 'alert') continue;
    // every def of that model gets the block (the volume exists in the model for all of them)
    for (const d of M.defs) {
      const r = A.vehicleArmor(d, opts);
      const comp = Object.values(r.volumes).some((v) => v.tags.map(lc).includes('turret') && lc(v.component || '') === 'turret');
      res.defs.push(path.basename(d) + ' ' + defInsert(d, plan, comp));
    }
    results.push(res);
  }
}
const nMacro = macroFix();
const nTank = tankIncFix();

// ---------------------------------------------------------------- report
const pad = (s, n) => String(s).padEnd(n);
console.log((WRITE ? 'WRITE' : 'DRY RUN') + ' root ' + ROOT);
console.log('');
console.log(pad('unit', 26) + pad('mantlet', 10) + pad('rays', 5) + pad('behind (first volume after the mantlet, rays)', 62) + 'verdict');
for (const r of rows) {
  console.log(pad(r.unit, 26) + pad(r.vol, 10) + pad(r.rays == null ? '-' : r.rays, 5) + pad((r.behind || '-').slice(0, 60), 62) +
    r.verdict + (r.why ? ' (' + r.why + ')' : '') + (r.plate && r.verdict === 'needs' ? ' -> ' + r.plate : ''));
}
const count = (v) => rows.filter((r) => r.verdict === v).length;
console.log('');
console.log('mantlet rows ' + rows.length + ': has turret ' + count('has turret') + ', has casemate ' + count('has casemate') +
  ', has plate ' + count('has plate') + ', needs ' + count('needs') + ', skip ' + count('skip'));
console.log('models with a plate plan:');
for (const M of models.values()) for (const p of M.plans.values()) {
  console.log('  ' + M.model + ' ' + p.name + ' bone ' + p.bone + (p.skip ? ' SKIP ' + p.skip : ' size ' + (p.size || []).map(fmt).join('x') +
    ' pos ' + (p.pos || []).map(fmt).join(' ') + ' leak ' + Math.round((p.leak || 0) * 100) + '% crew/inv boxes ' + p.crew +
    ' turret overlap rays ' + p.turretOverlap + ' inMesh ' + p.inMesh + ' inTurretBox ' + p.inTurretBox + ' (' + p.boneWhy + ')'));
}
console.log('');
console.log('files ' + (WRITE ? 'written' : 'to write') + ': ' + new Set(changes.map((c) => c.file)).size + ' (changes ' + changes.length + ')');
for (const c of changes) console.log('  ' + c.file + '  ' + c.what);
for (const a of alerts) console.log(a);
if (JSON_OUT) fs.writeFileSync(JSON_OUT, JSON.stringify({ rows, results, changes, alerts,
  plans: [...models.values()].flatMap((M) => [...M.plans.values()].map((p) => Object.assign({ model: M.model }, p, { defsNeed: [...p.defsNeed] }))) }, null, 1));

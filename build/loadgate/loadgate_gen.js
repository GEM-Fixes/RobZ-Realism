// loadgate_gen.js - RobZ Realism: explode / burn-out threshold and blast size of every vehicle from its own load
// =================================================================================================================
// Owner, 2026-12-04: "set blast loads thresholds and sizes based on individual vehicles and their base loads"
// (job loadgate C, design (c) of the survey E:\arsenal-tmp\wave23\loadgate\survey.md).
//
// What it does
//   For every vehicle and gun def of the main mod (all local defs since 2026-12-04, review fixes B17) it works out B = the kg of explosive that can detonate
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
//   (--box-explosives was removed 2026-12-04: owner decided box explosives never open the gate; see job cookoff)
//
// Slow cook-off and propellant (job cookoff build 1, 2026-12-04)
//   Owner 2026-12-04 on mines, grenades and charges in a vehicle's own box: "they should have a slow cook off mode
//   based on actual historical sources. Old robz system had something like this but in general."; then: "Handle
//   propellants as well". Design: E:\arsenal-tmp\wave23\cookoff\survey.md section 3 (Build 1 + propellant).
//   For every def that is not a gun or mortar the same tag line also carries (gun class: none):
//     robz_ckv            the def was tagged by this generator (cook-off and propellant)
//     robz_pm_<id>        per-def key of the generated rows (propellant min_mass bands, explosive share bands)
//     robz_prk_<kg>       base propellant kg (E12 bucket), robz_prk_0 = no gun rounds with propellant
//     robz_cksa           small-arms rounds aboard
//     robz_ck<k>_<n>      n events of kind k (c 20-25 mm, g frag grenades, t AT grenades, r launcher rounds,
//                         b mortar bombs, s gun-load HE / HEAT / APHE rounds, a AP mines, m AT mines, d demolition)
//     robz_cki_<k>_<item> the item file whose blastwave layers one event of kind k copies (or _burn: no blast)
//     robz_ckk_<kg>       box explosive kg (E12 bucket) for the mass blast step
//     robz_ckq_big|mid|small  mass event class (chance over the whole fire, robz_cookoff.inc robz_ck_mass_roll)
//   and writes set/interaction_entity/robz_cookoff_gen.inc (item blast rows, share rows, mass step rows,
//   propellant min_mass rows, base propellant band rows). Rules: section "cook-off rules" below.
//   --mod <dir> --game <dir> --tools <dir>   passed to loadcalc.js (defaults: the main mod beside this folder,
//                                 the AS2 install on F:, C:\dev\as64\src\tools).
// Byte-safe: game files are read and written as latin1, the line end of each file is kept, cp1251 bytes untouched.
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const argv = process.argv.slice(2);
const MODE = argv.includes('--apply') ? 'apply' : argv.includes('--check') ? 'check' : 'plan';
// 2026-12-04 job cookoff build 1: the option --box-explosives=skip|count is gone. Owner decision: mines, grenades,
//   charges and launcher rounds in a vehicle's own box never open the instant explosion gate (not in B, on any
//   vehicle); they feed the slow cook-off (robz_cookoff.inc). Was: skip (default, box kit in B on a vehicle with a
//   gun) or count (box kit in B everywhere).
if (argv.some(a => a.startsWith('--box-explosives'))) { console.error('FAIL: --box-explosives was removed 2026-12-04: box explosives never open the gate, they feed the slow cook-off'); process.exit(2); }
const BOX = 'cookoff';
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
// 2026-12-04 review fixes B19 (owner: "Launch a couple of negatively biased fable agents to see if there are any errors in
//   our systems from a high level."): real filler kg of rockets, mortar bombs, launcher rounds and charges that have no
//   seed row and no B1 row. After the B1 table, before the seed. Tags: H historical figure, I inferred from a close
//   type, E estimate (0.15 x round mass for a bomb, the type it copies for a rocket). Was: the HE-line estimate
//   (kg from the engine count), which gave the Goliath 138 kg and the 32 cm incendiary rocket a full HE head.
const FILLER = new Map([
  // [file under set/stuff/, kg, tag, source]
  ['reactive/nebel.incendiary.ammo',              1.0,   'I', '32 cm Wurfkoerper Flamm: about 50 l of oil and a burster of about 1 kg; the oil is not explosive'],
  ['reactive/goliath.ammo',                      75,     'H', 'Goliath Sd.Kfz. 303a charge 75 kg (303b 100 kg, 302 60 kg)'],
  ['reactive/swg41.ammo',                        50,     'H', '28 cm Wurfkoerper Spreng of the s.W.G. 41, 50 kg (as nebel.fg, round mass 82 kg)'],
  ['reactive/8cm_wurfgranate.fg.ammo',            0.64,  'I', '8 cm Raketen-Vielfachwerfer round, a copy of the Soviet M-8 (0.64 kg)'],
  ['reactive/5cm_grenade_brixia.fg.ammo',         0.07,  'H', 'Brixia M35 45 mm bomb, 465 g with about 70 g of TNT'],
  ['reactive/arl.ammo',                           4.9,   'I', 'rocket of the M-13 size (round mass 42 kg as katusha.ammo, 4.9 kg)'],
  ['reactive/mortar.fg.ammo',                     0.3,   'E', 'generic bomb, 0.15 x round mass 2 kg'],
  ['reactive/mortar50/mortar50.fg.ammo',          0.1,   'E', 'generic 50 mm bomb, as the German 5 cm (0.1 kg)'],
  ['reactive/mortar60/mortar60.fg.ammo',          0.15,  'E', 'generic 60 mm bomb, as the US M49A2 (0.15 kg)'],
  ['reactive/mortar76/mortar76.fg.ammo',          0.48,  'E', 'generic 76 mm bomb, 0.15 x round mass 3.2 kg'],
  ['reactive/mortar81/mortar81.fg.ammo',          0.5,   'E', 'generic 81 mm bomb, as the German Wgr 34 (0.5 kg)'],
  ['reactive/mortar81/mortar81.wgr38deut.ammo',   0.5,   'E', 'Wgr 38 (Deut) target bomb, as Wgr 34'],
  ['reactive/mortar120/mortar120.fg.ammo',        2.789, 'H', '12 cm Wgr 42 / OF-843, as the seed rows of mortar120.ger.fg and .rus.fg'],
  ['reactive/mortar120/mortar120.wgr42.ammo',     2.789, 'H', '12 cm Wgr 42, as mortar120.ger.fg'],
  ['reactive/mortar120/mortar120.rus.inc.ammo',   0.3,   'E', 'incendiary bomb, burster only; the incendiary filling is not explosive'],
  ['bazooka/panzerfaust.ammo',                    0.8,   'H', 'Panzerfaust 30 / 60 head, 0.8 kg TNT-RDX'],
  ['bazooka/panzerfaust60.ammo',                  0.8,   'H', 'Panzerfaust 60 head, 0.8 kg'],
  ['bazooka/piatrocket.ammo',                     0.34,  'H', 'PIAT bomb, about 0.34 kg (0.75 lb)'],
  ['bazooka/type_4.ammo',                         0.6,   'E', 'Japanese Type 4 70 mm launcher rocket, estimate'],
  ['bazooka/m18recoilless.ammo',                  0.2,   'I', '57 mm M307 HEAT, about 0.2 kg'],
  ['bazooka/m18recoilless.fg.ammo',               0.3,   'I', '57 mm M306 HE, about 0.3 kg'],
  ['bazooka/uber_bazooka.ammo',                   0.23,  'E', 'as bazooka.ammo (M6A1, 0.23 kg)'],
].map(([k, kg, tag, src]) => [k, [kg, tag, src]]));   // value = [kg, tag, source]
// rounds with a count but no kg anywhere (no seed row, not in the B1 table): kg from the HE line backwards,
// kg = (count / a)^(1 / b) [E]; listed by --plan under "kg estimated"
const ESTIMATED = new Map();
for (const v of C.vehicles) for (const r of v.items) {
  const k = r.key.slice(STUFF.length).toLowerCase();
  if (B1KG.has(k)) r.kg = B1KG.get(k);
  else if (FILLER.has(k)) { r.kg = FILLER.get(k)[0]; r.kgFillerTag = FILLER.get(k)[1]; }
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
const VOF = new Map();
for (const v of C.vehicles) {
  // 2026-12-04 review fixes B17: every local def of the mod, fielded or not (a def outside the unit lists can still be
  //   spawned by a mission, a sub-mod or the editor). Was: fielded local defs only, so 109 local defs kept the class lines.
  if (!v.local) continue;
  const tags = new Set(v.tags);
  const pass = tags.has('robz_nx_free') ? 'robz_nx_free' : tags.has('robz_ammo_box') ? 'robz_ammo_box' : tags.has('robz_he_stock') ? 'robz_he_stock'
    : v.cls === 'train' ? 'train' : v.cls === 'boat' ? 'boat' : null;
  const gunKeys = new Set(v.fillings.map(f => C.stuffKey(f)).filter(Boolean));
  let B = 0, Bc = 0, rounds = 0, gunKg = 0, unknown = 0;
  const kinds = v.items.map(r => ({ r, kind: kindOf(r, gunKeys, v.cls === 'gun') }));
  for (const { r, kind } of kinds) if (kind === 'gun') gunKg += (r.kg || 0) * r.n;
  const hasGun = [...gunKeys].some(GUNLIKE) || gunKg > 0;
  for (const { r, kind } of kinds) {
    // 2026-12-04 job cookoff build 1 (owner: box explosives feed the slow cook-off): only the gun load is in B.
    //   Was: kit_mine and kit_launcher in B on a vehicle with a gun (skip mode).
    // 2026-12-04 review fixes B20: a round the engine counts as 0 (smoke, WP, bursters under 10 g) is not in B or Bc:
    //   it adds nothing to explosive_amount, so its kg would only lower the counts per kg. Was: in B by its kg.
    const inB = kind === 'gun' && r.per > 0;
    if (kind === 'unknown') unknown += r.n;
    if (!inB) continue;
    B += (r.kg || 0) * r.n; Bc += r.per * r.n;
    if (kind === 'gun' && ROUND_TYPES.test(r.type)) rounds += r.n;
  }
  const full = v.explosive_amount, offset = r2(full - Bc);
  const o = { def: v.def, name: v.name, cls: v.cls, pass, hasGun, B: r2(B), Bc: r2(Bc), full, offset, rounds, unknown,
    before: v.result.startsWith('pass') ? 'explodes' : 'burns out', gateBefore: v.gate, tags: null,
    unresolvedItems: v.unresolved_items || [], ambiguousItems: v.ambiguous_items || [] };   // review fixes B18
  VOF.set(o, { v, kinds });   // job cookoff build 1: the def behind each row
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

// ================================================================== slow cook-off and propellant (job cookoff build 1)
// Owner 2026-12-04: "they should have a slow cook off mode based on actual historical sources. Old robz system had
// something like this but in general."; then: "Handle propellants as well". Design: survey.md section 3 of
// E:\arsenal-tmp\wave23\cookoff (Build 1 + propellant). Every value below is an estimate [E] unless a source id
// (survey sources.md: R = munitions in fire, P = propellant) is given.
const CK_OWNER = 'they should have a slow cook off mode based on actual historical sources. Old robz system had something like this but in general.';
const CK_OWNER2 = 'Handle propellants as well';
const CK_OWNER3 = 'Yes, tanks too';   // 2026-12-04, Build 2: tanks above the gate get the slow tail after the fast cook-off
const CK_INC_REL = 'resource/set/interaction_entity/robz_cookoff_gen.inc';
// ---- cook-off rules (seed)
const CK_CAP = { c: 4, g: 6, t: 6, r: 4, b: 6, s: 8, a: 4, m: 6, d: 3 };   // events per kind at most (survey 3.5)
const CK_BUCKETS = [1, 2, 3, 4, 6, 8];       // event counts a tag can carry (robz_cookoff.inc robz_ck_init rows)
const CK_LEFT = 0.5;                         // share of the box still aboard at the late mass event [E]
const CK_BIG_KG = 20, CK_FLOOR_KG = 2;       // owner decision: AT mine + demolition kg over 20 big, over 2 mid;
                                             // grenade, rocket, bomb, AP mine kg over 2 small; else no mass event
const PROP_REF = { light_tank: 60, medium_tank: 190, heavy_tank: 275, super_heavy: 275, armored_car: 40 }; // kg [E] survey 3.9
const PROP_REF_NONE = 60;
const PROP_ROCKET = 0.17, PROP_MORTAR = 0.03;   // propellant share of the round mass, rockets and mortar bombs [E]                    // no class (cars, trucks, tank_noclass)
const PROP_EDGES = [0.15, 0.5, 1.0, 1.5];    // band edges pb_b..pb_e in x class reference (pb_a: over 0)
const SHARE_EDGES = [[100, 0.875], [75, 0.625], [50, 0.375], [25, 0.175], [10, 0.05]];   // live share bands
const CK_KINDS = ['c', 'g', 't', 'r', 'b', 's', 'a', 'm', 'd'];
const CK_BLAST_KINDS = ['c', 'g', 't', 'r', 'b', 's', 'a'];   // m and d burn; their blast is only the mass event
const CK_KIND_NAME = { c: '20-25 mm rounds', g: 'frag grenades', t: 'AT grenades', r: 'launcher rounds', b: 'mortar bombs',
  s: 'gun-load HE, HEAT, APHE', a: 'AP mines', m: 'AT mines', d: 'demolition charges' };
const KIT_KINDS = ['g', 't', 'r', 'b', 'a', 'm', 'd'];   // the own box (box kg, kit share)
const fmt2 = x => (Math.round(x * 100) / 100).toFixed(2).replace(/\.?0+$/, '');
const bucketDown = n => CK_BUCKETS.filter(b => b <= n).pop() || 0;
const e12 = x => nearest(x, T_BUCKETS);
const kgOfRow = a => { const k0 = a.key.slice(STUFF.length).toLowerCase(); return B1KG.has(k0) ? B1KG.get(k0) : FILLER.has(k0) ? FILLER.get(k0)[0] : ESTIMATED.has(k0) ? ESTIMATED.get(k0).kg : a.kg; };   // FILLER: review fixes B19
const sane = s => s.toLowerCase().replace(/[^a-z0-9]+/g, '_').replace(/^_+|_+$/g, '');

// cook-off kind of one inventory row (null = not an event kind)
function ckKind(a, gunKeys, isGun) {
  const lk = a.key.slice(STUFF.length).toLowerCase();
  if (a.type === 'small_arms') return null;
  if (/\.weapon$/.test(lk) && !/faust/.test(lk)) return null;            // reusable launchers: not a round
  if (/^grenade\//.test(lk)) { if (/smoke/.test(lk) || a.type === 'smoke') return null; return (/grenade_at/.test(lk) || (a.kg || 0) >= 0.5) ? 't' : 'g'; }
  if (/^explosive\//.test(lk) || a.type === 'mine_charge') { if (/antitank/.test(lk)) return 'm'; if (/antipersonnel|s_mine/.test(lk)) return 'a'; return 'd'; }
  const cal = C.calOf(lk);
  if (/^shell\//.test(lk) && cal && cal < MIN_CAL) return /^(smoke|wp)$/.test(a.type) ? null : 'c';
  if (a.type === 'mortar' && !gunKeys.has(a.key)) return 'b';                 // bombs for a crew mortar: own box
  const k = kindOf(a, gunKeys, isGun);
  if (k === 'kit_launcher') return 'r';
  if (k === 'gun') return /^(he|heat|mortar|rocket|shrapnel)$/.test(a.type) || (a.type === 'aphe' && (a.kg || 0) > 0) ? 's' : null;
  if (a.type === 'mortar') return 'b';
  if (a.type === 'rocket' || a.type === 'heat') return 'r';
  return null;
}
// live blastwave layers of an item (energy over 0 and an area), as the engine counts them
function liveLayers(key) { const c = C.charges.get(key) || C.charge(key); return (c && c.layers || []).filter(l => l[0] > 0 && l[2] > 0); }

const ITEMS = new Map();     // kind -> Map(tag -> {key, layers})
const itemTagOf = (k, key) => {
  const base = key.slice(key.lastIndexOf('/') + 1).replace(/\.(ammo|grenade|mine|weapon)$/i, '');
  const m = ITEMS.get(k) || new Map(); ITEMS.set(k, m);
  let t = 'robz_cki_' + k + '_' + sane(base), i = 2;
  while (m.has(t) && m.get(t).key !== key) t = 'robz_cki_' + k + '_' + sane(base) + '_' + (i++);
  if (!m.has(t)) m.set(t, { key, layers: liveLayers(key) });
  return t;
};

// per-def ids (robz_pm_<id>): the def name; on a clash the path under -vehicle/
const baseCount = new Map();
for (const o of rows) { const b = sane(o.name); baseCount.set(b, (baseCount.get(b) || 0) + 1); }
const idOf = o => baseCount.get(sane(o.name)) > 1 ? sane(o.def.replace(/\.def$/i, '')) : sane(o.name);

for (const o of rows) {
  const { v } = VOF.get(o);
  if (v.cls === 'gun') { o.ckClass = 'gun: none'; continue; }      // guns and mortars: quiet wreck, out of the mode
  const gunKeys = new Set(v.fillings.map(f => C.stuffKey(f)).filter(Boolean));
  const ck = { n: {}, kg: {}, items: {}, sa: false, P: 0, ammoMass: 0, kitMass: 0, minShell: Infinity };
  for (const a0 of v.all) {
    const a = Object.assign({}, a0, { kg: kgOfRow(a0) });
    const m = ((a.mass || 0) + (a.fillMass || 0)) * a.n;          // engine eItemDesc::GetMass: (mass + filling) x count
    // rocket motors and mortar bomb charges are propellant too (loadcalc counts shells only): share of the round
    // mass [E] (M-13 rocket 42.5 kg with 7.1 kg motor; 81 mm bomb 3.3 kg with about 0.1 kg of charges)
    if (!(a.prop > 0) && a.mass > 0 && !/^(grenade|explosive)\//i.test(a.key.slice(STUFF.length)))
      a.prop = a.type === 'rocket' ? r2(PROP_ROCKET * a.mass) : a.type === 'mortar' ? r2(PROP_MORTAR * a.mass) : 0;
    if (a.prop > 0 && a.n > 0) { ck.P += a.prop * a.n; ck.ammoMass += m; ck.minShell = Math.min(ck.minShell, a.mass || 0); }
    else ck.kitMass += m;
    if (a.type === 'small_arms' && a.n > 0 && (/\/ammo\//.test(a.key) || (a.fill && a.fillCount > 0))) ck.sa = true;
    if (o.pass) continue;                                          // tag pass: always explodes, never burns out
    const k = ckKind(a, gunKeys, false);
    if (!k || !(a.n > 0)) continue;
    ck.n[k] = (ck.n[k] || 0) + a.n; ck.kg[k] = (ck.kg[k] || 0) + (a.kg || 0) * a.n;
    (ck.items[k] = ck.items[k] || []).push(a);
  }
  if (o.pass) ck.sa = false;
  ck.P = r2(ck.P); ck.ammoMass = r2(ck.ammoMass); ck.kitMass = r2(ck.kitMass);
  if (!isFinite(ck.minShell)) ck.minShell = 0;
  o.id = idOf(o); o.ck = ck; o.mass = v.mass; o.unresolvedN = v.unresolved_n || 0;
  const t = ['robz_ckv', 'robz_pm_' + o.id, ck.P > 0 ? 'robz_prk_' + e12(ck.P) : 'robz_prk_0'];
  if (ck.sa) t.push('robz_cksa');
  // Build 2 (owner 2026-12-04: "Yes, tanks too"): a def whose gate can open (robz_nxt_<count>) gets the slow tail after
  // the fast cook-off; robz_cktail marks it (robz_cookoff.inc robz_ck_tail refuses others with an alert)
  if (o.tags && /^robz_nxt_[0-9]/.test(o.tags[0])) t.push('robz_cktail');
  ck.ev = {};
  for (const k of CK_KINDS) if (ck.n[k] > 0) {
    ck.ev[k] = bucketDown(Math.min(ck.n[k], CK_CAP[k]));
    t.push('robz_ck' + k + '_' + ck.ev[k]);
    if (CK_BLAST_KINDS.includes(k)) {
      // the most carried item of the kind that has a live blast; none: _burn (the event burns, no blast)
      const by = new Map(); for (const a of ck.items[k]) by.set(a.key, (by.get(a.key) || 0) + a.n);
      const best = [...by].filter(([key]) => liveLayers(key).length).sort((x, y) => y[1] - x[1] || (x[0] < y[0] ? -1 : 1))[0];
      t.push(best ? itemTagOf(k, best[0]) : 'robz_cki_' + k + '_burn');
    }
  }
  const atdemo = (ck.kg.m || 0) + (ck.kg.d || 0), small = (ck.kg.g || 0) + (ck.kg.t || 0) + (ck.kg.r || 0) + (ck.kg.b || 0) + (ck.kg.a || 0);
  ck.boxKg = r2(atdemo + small); ck.atdemo = r2(atdemo); ck.small = r2(small);
  ck.mass = atdemo > CK_BIG_KG ? 'big' : atdemo > CK_FLOOR_KG ? 'mid' : small > CK_FLOOR_KG ? 'small' : null;
  if (ck.mass) { ck.K = e12(ck.boxKg); t.push('robz_ckk_' + ck.K, 'robz_ckq_' + ck.mass); }
  // explosive share rows: gun-load defs (Bc over 0) read their shells, the box counts as full; others read the box
  ck.share = o.Bc > 0 ? { fam: 'gun', base: o.Bc, off: o.offset } : o.full > 0 ? { fam: 'kit', base: o.full, off: 0 } : null;
  o.ckTags = t;
  o.ckClass = o.pass ? 'pass (prop only)' : ck.mass || (Object.keys(ck.ev).length || ck.sa || ck.P > 0 ? 'no mass' : 'nothing');
  const kinds = Object.keys(ck.ev).map(k => k + ck.ev[k]).join(' ');
  o.ckWhat = o.pass ? `propellant ${ck.P} kg only (tag pass)`
    : `propellant ${ck.P} kg, events ${kinds || 'none'}${ck.sa ? ' + small arms' : ''}, box ${ck.boxKg} kg, mass ${ck.mass || 'none'}${t.includes('robz_cktail') ? `, slow tail after the fast cook-off ("${CK_OWNER3}")` : ''}`;
}

// propellant rows of one def: min_mass edges (engine: def mass + inventory mass, eIA_If.cpp min_mass) [T]
function propRow(o) {
  const ck = o.ck, ref = PROP_REF[o.cls] || PROP_REF_NONE, M = o.mass, kit = ck.kitMass, am = ck.ammoMass;
  const eps = 0.5 * ck.minShell;
  const X = PROP_EDGES.map(e => M + kit + Math.min(e * ref / ck.P, 3) * am);   // live propellant over e x ref
  return { ref, X0: M + kit + eps, X, Xo: M + kit + 1.5 * am + eps, Xu: M * 0.99 };
}
const propBand = (P, ref) => { const f = P / ref; return f > 1.5 ? 'pb_e' : f > 1.0 ? 'pb_d' : f > 0.5 ? 'pb_c' : f > 0.15 ? 'pb_b' : f > 0 ? 'pb_a' : null; };
const stepFor = kgLeft => Math.max(1, STEPS.filter(s => BLAST_SHARE * kgLeft > s).length);

function ckIncludeText() {
  const L = [], ckRows = rows.filter(o => o.ckTags).sort((a, b) => a.id < b.id ? -1 : 1);
  L.push(`; robz_cookoff_gen.inc - GENERATED by build/loadgate/loadgate_gen.js (${DATE}); do not edit, rerun the generator.`);
  L.push(`; ${DATE} owner: "${CK_OWNER}"`);
  L.push(`;   then: "${CK_OWNER2}" (job cookoff build 1). Rows read by robz_cookoff.inc (hand-written) and through it by`);
  L.push(';   tank/safeties/safety_fire.inc. Included by entity.set before robz_cookoff.inc and vehicle.inc, defines only.');
  L.push(`;   Build 2, owner ${DATE}: "${CK_OWNER3}": defs whose gate can open carry robz_cktail (slow tail after the fast cook-off).`);
  L.push(';   Values [E] unless marked; nothing here has run in the game [T].');
  L.push(';   robz_ck_blast_<k>     one event of kind k: the blastwave layers of the item named by the def tag');
  L.push(';                         robz_cki_<k>_<item>, copied unchanged from the item file (energy, area); _burn: no blast');
  L.push(';   robz_ck_share_gen     at the start: explosive share bands ck_kit100..ck_kit0 (own box) and ck_gun100..');
  L.push(';                         ck_gun0 (gun load, defs with one) from explosive_amount against the base load');
  L.push(';   robz_ck_live_gen      at each box event: ck_now100..ck_now0, the own box share now (items taken)');
  L.push(`;   robz_ck_mass_step_gen the mass blast step: box kg (robz_ckk_) x share band x ${CK_LEFT} left at the late point,`);
  L.push(`;                         x ${BLAST_SHARE} detonating, on the steps ${STEPS.join(' ')} kg of robz_loadgate.inc (least step 1)`);
  L.push(';   robz_prop_band_gen    live propellant band pb_a..pb_e from min_mass (def mass + kit + rounds aboard); also');
  L.push(';                         pb_over (over 1.5 x base), pb_none (no rounds left), pb_under (under the def mass: engine mass differs), pb_norow');
  L.push(`;   robz_prop_base_band   base propellant band from robz_prk_<kg> and the class (${Object.entries(PROP_REF).map(([k, x]) => k + ' ' + x).join(', ')}, else ${PROP_REF_NONE} kg)`);
  L.push(`;   Propellant bands: over 0 / ${PROP_EDGES.join(' / ')} x the class reference = pb_a / pb_b / pb_c / pb_d / pb_e.`);
  L.push(';   Item rows, by kind: ' + CK_BLAST_KINDS.map(k => k + ' ' + (ITEMS.get(k) ? ITEMS.get(k).size : 0)).join(', ') + `; defs: ${ckRows.length}.`);
  L.push('');
  // item blast rows
  for (const k of CK_BLAST_KINDS) {
    L.push(`; robz_ck_blast_${k}: one ${CK_KIND_NAME[k]} event, blast of the item (file: layers energy r0-r1)`);
    L.push(`(define "robz_ck_blast_${k}"`);
    const m = [...(ITEMS.get(k) || new Map())].sort((x, y) => x[0] < y[0] ? -1 : 1);
    L.push(`\t{if tagged "robz_cki_${k}_burn"\t{spawn "fire_cooking_explosion" "basis"}\t; no item with a live blast: the event burns`);
    for (const [tag, it] of m) {
      const w = it.layers.map(l => `{blastwave c4 ${fmt2(l[0])} r0 ${fmt2(l[1])} r1 ${fmt2(l[2])} offset 0 0 ${OFFSET_Z}}`).join('');
      L.push(`\t\telse tagged "${tag}"\t${w}\t; ${it.key.slice(STUFF.length)}`);
    }
    L.push('\t\telse');
    L.push(`\t\t{con "ROBZ-ALERT robz_ck_item_row_missing: a ${CK_KIND_NAME[k]} event found no robz_cki_${k}_ item row, no blast, rerun build/loadgate/loadgate_gen.js, in robz_cookoff_gen.inc robz_ck_blast_${k}"}`);
    L.push('\t}');
    L.push(')');
  }
  // share rows
  const shareRow = (o, fam) => {
    const s = o.ck.share;
    if (!s) return `{tags add "ck_${fam === 'now' ? 'now' : 'kit'}100${fam === 'now' ? '' : ' ck_gun100'}"}`;
    const cnt = e => fmt2(s.off + e * s.base);
    const fam2 = fam === 'now' ? 'now' : s.fam;
    if (fam === 'now' && s.fam === 'gun') return '{tags add "ck_now100"}';   // box of a gun-load def: not separable, taken as full
    let x = '{if ' + SHARE_EDGES.map(([b, e], i) => `${i ? 'else ' : ''}explosive_amount ${cnt(e)} {tags add "ck_${fam2}${b}"}`).join(' ') + ` else {tags add "ck_${fam2}0"}}`;
    if (fam !== 'now') x += s.fam === 'gun' ? ' {tags add "ck_kit100"}' : ' {tags add "ck_gun100"}';
    return x;
  };
  for (const [name, fam, what] of [['robz_ck_share_gen', 'start', 'at the start'], ['robz_ck_live_gen', 'now', 'at a box event']]) {
    L.push(`; ${name}: explosive share bands ${what}; per def: base count (the B rounds of a gun-load def, else the whole`);
    L.push(';   count), bands over 87.5 / 62.5 / 37.5 / 17.5 / 5 per cent of it = 100 / 75 / 50 / 25 / 10, else 0.');
    L.push(`(define "${name}"`);
    ckRows.forEach((o, i) => L.push(`\t${i ? '\telse ' : '{if '}tagged "robz_pm_${o.id}"\t${shareRow(o, fam)}`));
    L.push('\t\telse tagged "robz_ckv"');
    L.push(`\t\t{con "ROBZ-ALERT robz_ck_share_band_none: a tagged def found no share row, full share used, rerun build/loadgate/loadgate_gen.js, in robz_cookoff_gen.inc ${name}"}`);
    L.push(`\t\t{tags add "${fam === 'now' ? 'ck_now100' : 'ck_kit100 ck_gun100'}"}`);
    L.push('\t\telse');
    L.push(`\t\t{tags add "${fam === 'now' ? 'ck_now100' : 'ck_kit100 ck_gun100'}"}`);
    L.push('\t}');
    L.push(')');
  }
  // mass step rows
  const Kused = [...new Set(ckRows.filter(o => o.ck.K).map(o => o.ck.K))].sort((a, b) => a - b);
  L.push(`; robz_ck_mass_step_gen: blast step of the mass event per box kg bucket and own-box share band (kg left = bucket x`);
  L.push(`;   band x ${CK_LEFT}, detonating ${BLAST_SHARE}; steps ${STEPS.join(' ')} kg; least step 1).`);
  L.push('(define "robz_ck_mass_step_gen"');
  Kused.forEach((K, i) => {
    const s = SHARE_EDGES.map(([b], j) => `${j ? 'else ' : ''}tagged "ck_kit${b}" {tags add "nx_step${stepFor(K * b / 100 * CK_LEFT)}"}`).join(' ');
    L.push(`\t${i ? '\telse ' : '{if '}tagged "robz_ckk_${K}"\t{if ${s} else {tags add "nx_step1"}}`);
  });
  L.push('\t\telse');
  L.push('\t\t{con "ROBZ-ALERT robz_ck_mass_step_none: the mass event found no box kg row, smallest step used, rerun build/loadgate/loadgate_gen.js, in robz_cookoff_gen.inc robz_ck_mass_step_gen"}');
  L.push('\t\t{tags add "nx_step1"}');
  L.push('\t}');
  L.push(')');
  // propellant rows
  const pr = ckRows.filter(o => o.ck.P > 0);
  L.push('; robz_prop_band_gen: live propellant band. Per def: over-base edge (1.5 x base load, alert tag pb_over), then the');
  L.push(';   band edges pb_e..pb_a (def mass + kit + share of the rounds), then the def mass x 0.99 (no rounds left), else');
  L.push(';   pb_under (min_mass under the def mass: the engine mass differs, [T]). The rounds are assumed to leave in the');
  L.push(';   mix of the load [E]. Defs without rounds have no row (robz_prk_0).');
  L.push('(define "robz_prop_band_gen"');
  pr.forEach((o, i) => {
    const p = propRow(o);
    const ladder = ['pb_e', 'pb_d', 'pb_c', 'pb_b'].map((b, j) => `${j ? 'else ' : ''}min_mass ${fmt2(p.X[3 - j])} {tags add "${b}"}`).join(' ');
    L.push(`\t${i ? '\telse ' : '{if '}tagged "robz_pm_${o.id}"\t{if min_mass ${fmt2(p.Xo)} {tags add "pb_over"}} {if ${ladder} else min_mass ${fmt2(p.X0)} {tags add "pb_a"} else min_mass ${fmt2(p.Xu)} {tags add "pb_none"} else {tags add "pb_under"}}\t; ${o.ck.P} kg, ref ${p.ref}`);
  });
  L.push('\t\telse');
  L.push('\t\t{tags add "pb_norow"}');
  L.push('\t}');
  L.push(')');
  const Pused = [...new Set(ckRows.map(o => o.ck.P > 0 ? e12(o.ck.P) : 0))].sort((a, b) => a - b);
  L.push('; robz_prop_base_band: base propellant band by robz_prk_<kg> and class (armored_car tag, light_tank, medium_tank,');
  L.push(';   heavy_tank flags, else none); robz_prk_0: no propellant, no band. Sets pb_base when a row matched.');
  L.push('(define "robz_prop_base_band"');
  Pused.forEach((P, i) => {
    const b = ref => propBand(P, ref);
    const body = P === 0 ? '{tags add "pb_base"}' : `{tags add "pb_base"} {if tagged "armored_car" {tags add "${b(PROP_REF.armored_car)}"} else "light_tank" {tags add "${b(PROP_REF.light_tank)}"} else "medium_tank" {tags add "${b(PROP_REF.medium_tank)}"} else "heavy_tank" {tags add "${b(PROP_REF.heavy_tank)}"} else {tags add "${b(PROP_REF_NONE)}"}}`;
    L.push(`\t${i ? '\telse ' : '{if '}tagged "robz_prk_${P}"\t${body}`);
  });
  L.push('\t}');
  L.push(')');
  return L.join('\r\n') + '\r\n';
}

// ------------------------------------------------------------------ the generated include
function includeText() {
  const L = [];
  const q = `owner: "${OWNER}"`;
  L.push(`; robz_loadgate.inc - GENERATED by build/loadgate/loadgate_gen.js (${DATE}); do not edit, rerun the generator.`);
  L.push(`; ${DATE} ${q} (job loadgate C).`);
  L.push(';   Each vehicle and gun def of the mod carries robz_nxt_<n> (explode while explosive_amount is over n) and robz_nxr_<r>');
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
  const ck = o.ckTags ? `; cook-off and propellant (owner ${DATE}: "${CK_OWNER2}"): ${o.ckWhat}` : '';
  const all = [...(o.tags || []), ...(o.ckTags || [])];
  if (!o.tags) return `${indent}{tag "${all.join(' ')}"}\t; ${MARK} ${DATE} owner: "${CK_OWNER}": no load gate tag (${o.note || 'tag pass'})${ck}. build/loadgate/loadgate_gen.js, regenerated, do not edit`;
  const what = o.mortar
    ? `base ${o.B} kg, mortar: never explodes, quiet wreck (owner, standing: "small guns and mortars neither explode nor burn out")`
    : o.tags[0] === 'robz_nxt_never'
    ? `base ${o.B} kg, not over the 2 kg floor: never explodes`
    : `base ${o.B} kg (count ${o.Bc}, other ${o.offset}), explodes over ${o.thrKg} kg = count ${o.Tc} (bucket ${o.T}), ${o.ratio} counts per kg (bucket ${o.R})`;
  return `${indent}{tag "${all.join(' ')}"}\t; ${MARK} ${DATE} owner: "${OWNER}": ${what}; was the gate ${was}${ck}. build/loadgate/loadgate_gen.js, regenerated, do not edit`;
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
for (const o of rows.filter(r => r.tags || r.ckTags)) {   // job cookoff build 1: cook-off tags share the LOADGATE line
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
const ckAbs = path.join(MODDIR, ...CK_INC_REL.split('/'));
const ckNew = ckIncludeText();
const ckOld = fs.existsSync(ckAbs) ? fs.readFileSync(ckAbs, 'latin1') : null;
if (ckOld !== ckNew) files.push({ abs: ckAbs, old: ckOld, new: ckNew });

function pad(s, n) { s = String(s == null ? '-' : s); return s.length >= n ? s : s + ' '.repeat(n - s.length); }
// 2026-12-05 job ammorework, owner: "do the ammunition reload rework if it still needs done" (plan of the answer to
//   "Plan a rework of the ammo load system then based on what you stated in 162 - 1. Extrapolate based on loads of
//   various tanks causing more risk."): chance that an ammunition fire detonates, by the blast step of the load aboard
//   when the fire starts. The same figures are in safety_fire.inc robz_af_roll (keep both in step). Values [E].
//   afChance: the chance at full load for the notes table; guns have no ammunition fire roll; tag pass rows: trucks
//   and crates 1 (always explode), others no roll. Was: none (every ammunition fire over the gate detonated).
const AF_CHANCE = [0.10, 0.15, 0.20, 0.25, 0.30, 0.35, 0.40];
const AF_OWNER = 'do the ammunition reload rework if it still needs done';
const AF_OWNER0 = 'Plan a rework of the ammo load system then based on what you stated in 162 - 1. Extrapolate based on loads of various tanks causing more risk.';
function afChance(o) {
  if (o.pass) return (o.pass === 'robz_he_stock' || o.pass === 'robz_ammo_box') ? 1 : '-';
  if (o.cls === 'gun' || o.now !== 'explodes' || !o.step) return '-';
  return AF_CHANCE[o.step - 1];
}
// 2026-12-05 job ammorework2, owner: "Yes double it" (asked: should a direct hit on the ammunition rack by a burster
//   shell or HEAT double the detonation chance, capped at 0.8): afRack = the chance on a direct rack hit, 2 x det p,
//   cap 0.8 (safety_fire.inc robz_af_roll_rack); trucks and crates stay 1. Was: none (plain chance for every cause).
const AF_RACK_FACTOR = 2, AF_RACK_CAP = 0.8;
const AF_OWNER2 = 'Yes double it';
function afRack(o) {
  const p = afChance(o);
  if (typeof p !== 'number') return p;
  if (p >= 1) return 1;
  return Math.min(AF_RACK_CAP, Math.round(p * AF_RACK_FACTOR * 100) / 100);
}
function notesText() {
  const L = [];
  L.push('# RobZ vehicle load gates (explode or burn out, and blast size, per vehicle)');
  L.push('');
  L.push(`Generated by build/loadgate/loadgate_gen.js (${DATE}); do not edit, rerun the generator (--apply, then --check).`);
  L.push(`Owner ${DATE}: "${OWNER}". Box explosives: they never open the gate, they feed the slow cook-off (robz_cookoff_gen.inc). Nothing here has run in the game [T].`);
  L.push('');
  L.push('## Rule');
  L.push('');
  L.push('- B = kg of explosive that can detonate in the base load: HE filler, HEAT charges, AP bursters, mortar bombs,');
  L.push('  rockets (kg per round: notes/robz-ammo-load-counts.md and the blastscale seed). Not in B: the dynamite of every');
  L.push('  tank, frag grenades, AT grenades, 20-25 mm rounds, small arms, passengers and their kit, mines, charges and');
  L.push('  launcher rounds of the own box (owner ' + DATE + ': box explosives never open the gate, they feed the slow cook-off).');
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
  L.push('## Slow cook-off and propellant (job cookoff build 1, ' + DATE + ')');
  L.push('');
  L.push('- Owner ' + DATE + ': "' + CK_OWNER + '"; then "' + CK_OWNER2 + '".');
  L.push('- prop kg = propellant of the rounds aboard (0.016 x (cal cm)^3 x 0.35 per fixed round [E]); it sets the fill band of');
  L.push('  the ammunition fire chance (safety_fire.inc) against the class reference (' + Object.entries(PROP_REF).map(([k, x]) => k + ' ' + x).join(', ') + ', else ' + PROP_REF_NONE + ' kg).');
  L.push('- box kg by kind = explosive kg of the own box: g frag, t AT grenades, r launcher rounds, b mortar bombs, a AP mines,');
  L.push('  m AT mines, d demolition. Cook-off class = the late mass event: big (AT mine + demolition over ' + CK_BIG_KG + ' kg, chance 0.25),');
  L.push('  mid (over ' + CK_FLOOR_KG + ' kg, 0.10), small (grenades, rockets, bombs, AP mines over ' + CK_FLOOR_KG + ' kg, 0.05), no mass, nothing;');
  L.push('  guns and mortars: none (out of the mode). Events per kind: robz_cookoff.inc. Nothing has run in the game [T].');
  L.push('- Build 2 (owner ' + DATE + ': "' + CK_OWNER3 + '"): a vehicle whose gate can open (tag robz_cktail) keeps the fast');
  L.push('  cook-off and then gets the slow tail of single events (no mass event), unless it exploded.');
  L.push('');
  L.push('## Ammunition fire outcome (job ammorework, 2026-12-05)');
  L.push('');
  L.push('- Owner 2026-12-05: "' + AF_OWNER + '".');
  L.push('  Plan answer to: "' + AF_OWNER0 + '"');
  L.push('- An ammunition fire in a vehicle whose gate is open no longer always detonates: one roll when the fire starts');
  L.push('  (safety_fire.inc robz_af_start) by the blast step of the load aboard at that moment. Burn-out: fast cook-off,');
  L.push('  then the slow tail, turret stays on. Detonation: after 10 to 90 s, blast of the step aboard then, turret thrown.');
  L.push('- Chance by step [E]: ' + AF_CHANCE.map((p, i) => 's' + (i + 1) + ' ' + p).join(', ') + '. Ammunition trucks and crates: 1.');
  L.push('  Column "det p" = the chance at full load (step column); "-" = no ammunition fire roll (gate shut, gun, or pass).');
  L.push('- Direct rack hit (owner 2026-12-05: "' + AF_OWNER2 + '"): a burster shell or HEAT jet that pierces into an');
  L.push('  ammunition zone doubles the chance, cap ' + AF_RACK_CAP + ' (safety_fire.inc robz_af_rack_mark, robz_af_roll_rack). Column');
  L.push('  "rack p" = that chance at full load. Solid shot, APCR, a spall, the old small-round line or an engine fire: det p.');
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
  L.push(`- Vehicle and gun defs of the mod (fielded or not): ${n}. Tagged with a threshold: ${nt}; robz_nxt_never: ${nn}; tag pass (unchanged):`);
  L.push(`  ${rows.filter(o => o.pass).length}; no tag (no class gate, B not over 2 kg): ${rows.filter(o => !o.tags && !o.pass).length}.`);
  L.push(`- Answer at full load changed: ${changed.length} (to explode: ${changed.filter(o => o.now === 'explodes').length}, to burn out or quiet wreck: ${changed.filter(o => o.now !== 'explodes').length}).`);
  L.push('');
  L.push('## Table (every def of the mod, path under resource/entity/-vehicle/)');
  L.push('');
  const H = ['def', 'class', 'B kg', 'base count', 'other', 'thr kg', 'thr count', 'tag', 'ratio', 'step', 'gone', 'before', 'now', 'prop kg', 'box kg by kind', 'cook-off', 'det p', 'rack p'];
  const W = [44, 12, 7, 10, 6, 6, 9, 15, 5, 4, 5, 11, 11, 7, 24, 16, 5, 6];
  const boxKinds = o => !o.ck ? '-' : KIT_KINDS.filter(k => o.ck.kg[k] > 0).map(k => k + ' ' + r2(o.ck.kg[k])).join(', ') || '-';
  L.push('| ' + H.map((x, i) => pad(x, W[i])).join(' | ') + ' |');
  L.push('|' + W.map(w => '-'.repeat(w + 2)).join('|') + '|');
  for (const o of rows.slice().sort((a, b) => a.def < b.def ? -1 : 1)) {
    const tag = o.pass ? o.pass : !o.tags ? '-' : o.tags[0] === 'robz_nxt_never' ? 'never' : 'nxt_' + o.T;
    L.push('| ' + [o.def, o.cls, o.B, o.full, o.offset, o.thrKg, o.T ? o.T : '-', tag, o.R || '-', o.step || '-', o.gone == null ? '-' : o.gone, o.before, o.now, o.ck ? o.ck.P : '-', boxKinds(o), o.ckClass || '-', afChance(o), afRack(o)].map((x, i) => pad(x, W[i])).join(' | ') + ' |');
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
console.log(`loadgate_gen ${MODE}: local defs ${rows.length} (fielded ${rows.filter(o => VOF.get(o).v.fielded).length}), tagged ${tagged.length} (never ${tagged.filter(o => o.tags[0] === 'robz_nxt_never').length}), threshold buckets ${Tused.length}, ratio buckets ${Rused.length}, box ${BOX}`);
console.log(`answer at full load changed: ${changed.length}`);
const ckR = rows.filter(o => o.ckTags), byCls = {}; for (const o of rows) byCls[o.ckClass] = (byCls[o.ckClass] || 0) + 1;
console.log(`cook-off: defs with cook-off tags ${ckR.length}, with propellant ${ckR.filter(o => o.ck.P > 0).length}; by class: ${Object.entries(byCls).map(([k, n]) => k + ' ' + n).join(', ')}; item rows ${[...ITEMS.values()].reduce((s, m) => s + m.size, 0)}`);
for (const o of changed) console.log(`  ${pad(o.def, 50)} ${pad(o.cls, 12)} B ${pad(o.B, 7)} ${o.before} -> ${o.now}`);
console.log(`files to write: ${files.length} (${files.filter(f => /\.def$/i.test(f.abs)).length} defs)`);
for (const p of problems) console.log('PROBLEM: ' + p);
// 2026-12-04 review fixes B18: every unresolved or ambiguous item name, per def, in every mode; --check fails on an
//   unresolved name that is not in KNOWN_UNRESOLVED (names with no stuff file anywhere and no obvious right file; they
//   carry no explosive). Was: one global list of the first 30 names in loadcalc only, and --check never failed on them.
const KNOWN_UNRESOLVED = new Map([
  ['ammo_box_inf_axm', 'car/fiat35/fiat35.def: no stuff file in the mod or the base game (ammo_box_small_axm exists, not the same thing); a capacity item, no explosive'],
]);
const unresRows = rows.filter(o => o.unresolvedItems.length), ambRows = rows.filter(o => o.ambiguousItems.length);
console.log(`item names: unresolved in ${unresRows.length} defs, ambiguous in ${ambRows.length} defs`);
for (const o of unresRows) console.log(`  unresolved  ${pad(o.def, 50)} ${o.unresolvedItems.map(n => '"' + n + '"' + (KNOWN_UNRESOLVED.has(n.toLowerCase()) ? ' (known)' : '')).join(', ')}`);
for (const o of ambRows) console.log(`  ambiguous   ${pad(o.def, 50)} ${o.ambiguousItems.join(', ')}`);
const unresBad = unresRows.flatMap(o => o.unresolvedItems.filter(n => !KNOWN_UNRESOLVED.has(n.toLowerCase())).map(n => o.def + ' "' + n + '"'));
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
    if (m) for (const tg of m[1].split(/\s+/)) {
      // job cookoff build 1: cook-off tags are checked against robz_cookoff_gen.inc or their fixed patterns
      if (/^robz_nx[tr]_/.test(tg)) { if (!inc.includes(`tagged "${tg}"`)) problems.push('robz_nx_step_missing: ' + relRoot(p) + ' tag ' + tg + ' has no row in the include'); }
      else if (/^robz_(pm|prk|cki|ckk)_/.test(tg)) { if (!(ckOld || '').includes(`tagged "${tg}"`) && !/^robz_cki_[a-z]_burn$/.test(tg)) problems.push('robz_ck_item_row_missing: ' + relRoot(p) + ' tag ' + tg + ' has no row in robz_cookoff_gen.inc'); }
      else if (!/^robz_(ckv|cksa|cktail|ckq_(big|mid|small)|ck[cgtrbsamd]_[123468])$/.test(tg)) problems.push('robz_ck_box_tags_missing: ' + relRoot(p) + ' tag ' + tg + ' is not a known load gate or cook-off tag');
    }
  }
  for (const f of files) problems.push('differs from a fresh run: ' + relRoot(f.abs));
  for (const u of unresBad) problems.push('unresolved item name (fix the def or add it to KNOWN_UNRESOLVED with a reason): ' + u);   // review fixes B18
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

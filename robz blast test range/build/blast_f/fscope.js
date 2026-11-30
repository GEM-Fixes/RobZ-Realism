// ============================================================================================================
// fscope.js: which RobZ stuff files get the F ladder, which stay on today's blast, and each round's family
//   (blast build 2026-11-30). Walks set/stuff of RobZ 1.31.0 only (read only).
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const P = require('./fparse.js'), F = require('./flib.js'), C = require('./fcore.js');

const ROBZ = (process.env.BLASTF_ROBZ || 'E:/RobZ Realism/robz realism mod 1.31.0/resource').replace(/\\/g, '/');
const STUFF = ROBZ + '/set/stuff';

function listStuff() {
  const out = [];
  (function walk(d) {
    for (const n of fs.readdirSync(d).sort()) {
      const p = path.join(d, n);
      if (fs.statSync(p).isDirectory()) walk(p);
      else if (!/\.(pattern|presets)$/.test(n) && n !== '.presets') out.push(p);
    }
  })(STUFF);
  return out;
}
const rel = p => path.relative(ROBZ, p).split(path.sep).join('/');

// files left on today's blast on purpose: [regex on rel path, reason]
const LEFT = [
  [/\.(heat|heata|heatb|heatc|cu)\.ammo$/, 'HEAT / hollow charge: the blast is the jet and its splash, not fragments'],
  [/\.wp(\.art)?\.ammo$|bazooka\.wp|m18recoilless\.wp|m1garand_grenade\.wp/, 'white phosphorus: burn and smoke, no fragment ladder'],
  [/^(?!.*_grenade\.).*\.(ap|apc|apcbc|apbc|apcr|apds|aphe\d?|aphebc|hvap)\.ammo$|zenite\.ammo$|br350/, 'AP family: the small blast is the burst inside armour'],
  [/dummy_grenade/, 'dummy grenade: not a combat round'],
  [/shrapnel|canister/, 'shrapnel / canister: own ring system (canister build 2026-11-29)'],
  [/incendiary|\.inc\.ammo$/, 'incendiary: fire round'],
  [/grenade\/02 grenade_at\//, 'anti-tank grenade: charge against armour'],
  [/satchel|dynamite|kasapanos|hohlladung|antitank\.mine|goliath/, 'demolition charge or AT mine: blast charge, no fragment design'],
  [/stuff\/missile\//, 'missile: own design, not on the presets'],
  [/stuff\/bazooka\/(?!m18recoilless\.fg)/, 'rocket launcher HEAT round'],
  [/rifle_grenade(_at)?\.ammo$|dshk_belt/, 'HEAT rifle grenade or tracer belt'],
  [/stuff\/bombing\/(artillery_explosion_mega|mortar_explosion)\.ammo$/, 'scripted barrage blast without the flat 0.1 ring, not on the presets'],
];
// family rows by caliber or name; exact = the row is this round
function family(r, layers) {
  const base = path.basename(r), cal = (() => {
    let m = /bullet(\d+)/.exec(base) || /mortar(\d+)/.exec(base) || /(\d+)cm_/.exec(base);
    if (!m) return null; let v = +m[1]; if (/(\d+)cm_/.test(base) && !/bullet|mortar/.test(base)) v *= 10; return v;
  })();
  const id = x => F.ROWS.find(q => q.id === x);
  const g = (x, exact) => ({ row: id(x), exact });
  if (/01 grenade_ap\//.test(r) || /grenade_ap\.pattern/.test(r)) {
    if (/\/f1\./.test(r)) return g('f1', true);
    if (/\/m24\./.test(r)) return g('m24', true);
    if (/\/m39\./.test(r)) return g('m39', true);
    if (/oto_mod35|breda35/.test(r)) return g('oto', true);
    return null; // by T
  }
  if (/reactive\/mortar\d+\/|mortar_explosion_60|8cm_wurfgranate|mortar150/.test(r)) {
    if (/mortar_explosion_60/.test(r)) return g('mo60', false);
    if (cal === 50) return g('mo50', true);
    if (cal === 60) return g('mo60', true);
    if (cal === 81 || cal === 82) return g('mo81', true);
    if (cal === 80 || cal === 76 || cal === 90) return g('mo81', false);
    if (cal === 120) return g('mo120', true);
    if (cal === 107) return g('mo120', false);
    return null;
  }
  if (/stuff\/shell\//.test(r) && cal) {
    if (cal <= 30) return g('g20', cal === 20);
    if (cal <= 40) return g('g37', cal === 37);
    if (cal <= 47) return g('g45', cal === 45);
    if (cal <= 50) return g('g50', true);
    if (cal <= 57) return g('g57', true);
    if (cal <= 75) return g('g75', cal === 75);
    if (cal <= 77) return g('g76', cal === 76);
    if (cal <= 95) return g('g88', cal === 88);
    if (cal <= 114) return g('g105', cal === 105);
    if (cal <= 128) return g('g122', cal === 122);
    if (cal >= 149 && cal <= 155) return g('g152', cal === 152 || cal === 155);
    if (cal >= 183) return g('g203', cal === 203);
    return null;
  }
  if (/ptr[._]fg/.test(r)) return g('g20', false);	// ptr.fg is renamed ptr_fg in the main mod (plan 50, 2026-11-30)
  return null;
}
// nearest row by today's sure-kill radius T; R scaled by the row's R / T
function byT(T, r) {
  const gren = /grenade|brixia45|s_mine|m18recoilless\.fg/.test(r || ''), ids = gren ? ['f1', 'm24', 'm39', 'oto'] : null;
  let best = null; for (const q of F.ROWS) if (!q.noCore && (!ids || ids.includes(q.id)) && (!best || Math.abs(q.t.rk - T) < Math.abs(best.t.rk - T))) best = q;
  return best;
}

function scope() {
  const defCache = new Map(), conv = [], left = [], quiet = [];
  for (const f of listStuff()) {
    const r = rel(f);
    let e; try { e = P.effective(f, STUFF, ROBZ, defCache); } catch (err) { left.push({ rel: r, reason: 'parse error: ' + err.message }); continue; }
    if (!e.layers.length) continue;
    const hasFlat = e.layers.some(x => P.isFlat01(x.l));
    const usesFg = e.calls.some(c => /^fg/.test(c.name));
    const lf = LEFT.find(([re]) => re.test(r));
    const ownAny = e.own.length || e.calls.length;
    if (lf && !usesFg) { left.push({ rel: r, reason: lf[1], hasFlat, layers: e.layers.map(x => x.l) }); continue; }
    const frag = usesFg || hasFlat || /01 grenade_ap\/|grenade.*\.fg|brixia45\.fg|s_mine|\.fg(\.[a-z]+)?\.ammo$|ptr_fg\.ammo$|zenite\.fg|mortar\d+.*\.ammo$|nebel|tulip|panzerwerfer|katusha|calliope|bm8|lm_ammo|m31|rocket|sturmtiger|_grenade\.ap|bullet210_ita|bullet290|explosion_240/.test(r);
    if (!frag) { left.push({ rel: r, reason: 'not HE / fragmentation (no fg preset, no flat 0.1 ring)', hasFlat, layers: e.layers.map(x => x.l) }); continue; }
    if (!ownAny && !e.pattern) { quiet.push(r); continue; }
    const strong = e.layers.filter(x => !P.isFlat01(x.l));
    const t = F.today(strong.map(x => x.l).concat(e.layers.filter(x => P.isFlat01(x.l)).map(x => x.l)));
    let fam = family(r, e.layers), R, note = '';
    if (fam && fam.row) { R = fam.row.R; note = fam.exact ? 'row' : 'nearest family by calibre [I]'; }
    else { const q = byT(t.rk, r); fam = { row: q, exact: false }; R = t.rk * q.R / q.t.rk; note = 'nearest family by today T [I]'; }
    conv.push({ rel: r, file: f, e, fam, R, note, noCore: !!fam.row.noCore });
  }
  const core = C.fitCores(conv);	// 20-30 mm core (owner 2026-11-30: "Give 20mm itd own sure kill zone based on those around it")
  return { conv, left, quiet, core };
}
module.exports = { ROBZ, STUFF, scope, rel, LEFT, family, byT };

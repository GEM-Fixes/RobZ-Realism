// ============================================================================================================
// fparse.js: read blast layers out of RobZ stuff files, .presets and patterns (blast build 2026-11-30)
//   Text in: latin1 with LF (callers convert CRLF). Comments are masked to spaces so offsets stay true.
//   Rules [I]: a folder sees only its own .presets (with its includes in place), the last define of a name
//   wins, a {damage blastwave} without "add" clears what the pattern gave, "pattern X" is looked up as
//   X.pattern in the file's folder and then its parents up to set/stuff.
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

const rdLF = p => fs.readFileSync(p, 'latin1').replace(/\r\n/g, '\n');

// comments (; to end of line, outside strings) -> spaces
function mask(t) {
  let out = '', inStr = false, inCom = false;
  for (const ch of t) {
    if (inCom) { if (ch === '\n') { inCom = false; out += ch; } else out += ' '; continue; }
    if (ch === '"') inStr = !inStr;
    if (!inStr && ch === ';') { inCom = true; out += ' '; continue; }
    out += ch;
  }
  return out;
}
function matchClose(m, i, open, close) {
  let d = 0, inStr = false;
  for (let j = i; j < m.length; j++) {
    const ch = m[j];
    if (ch === '"') inStr = !inStr;
    if (inStr) continue;
    if (ch === open) d++;
    else if (ch === close) { d--; if (d === 0) return j; }
  }
  return -1;
}
// s-expression evaluator: numbers, %0..%9, (* a b ..), (+ ..), (- a b), (/ a b)
function evalExpr(src, args) {
  const toks = src.replace(/\(/g, ' ( ').replace(/\)/g, ' ) ').trim().split(/\s+/);
  let i = 0;
  function ex() {
    const t = toks[i++];
    if (t === '(') {
      const op = toks[i++], v = [];
      while (toks[i] !== ')') v.push(ex());
      i++;
      if (op === '*') return v.reduce((a, b) => a * b, 1);
      if (op === '+') return v.reduce((a, b) => a + b, 0);
      if (op === '-') return v.length === 1 ? -v[0] : v[0] - v[1];
      if (op === '/') return v[0] / v[1];
      throw new Error('op ' + op);
    }
    if (/^%\d$/.test(t)) { const a = args[+t[1]]; if (a === undefined) throw new Error('arg ' + t); return a; }
    const n = Number(t); if (!Number.isFinite(n)) throw new Error('token ' + t); return n;
  }
  const v = ex(); return v;
}
// one value expression at position p of masked text: a number or a balanced (...)
function readExpr(m, p) {
  while (/\s/.test(m[p])) p++;
  if (m[p] === '(') { const e = matchClose(m, p, '(', ')'); return { s: m.slice(p, e + 1), end: e + 1 }; }
  const r = /^[^\s{}()]+/.exec(m.slice(p)); return { s: r[0], end: p + r[0].length };
}
// blastwave blocks in text t (LF): [{start, end, add, eS, aS, bS}] with start/end offsets of the {damage ...} block
function blocks(t) {
  const m = mask(t), out = [], re = /\{\s*damage\s+(add\s+)?blastwave\b/g; let x;
  while ((x = re.exec(m))) {
    const end = matchClose(m, x.index, '{', '}'), body = m.slice(x.index, end + 1);
    const eM = /\{\s*energy\s+/.exec(body), aM = /\{\s*area\s+/.exec(body);
    if (!eM || !aM) throw new Error('blastwave block without energy or area at ' + x.index);
    const e = readExpr(body, eM.index + eM[0].length), a = readExpr(body, aM.index + aM[0].length), b = readExpr(body, a.end);
    out.push({ start: x.index, end: end + 1, add: !!x[1], eS: e.s, aS: a.s, bS: b.s });
  }
  return out;
}
const layerOf = (b, args) => [evalExpr(b.eS, args), evalExpr(b.aS, args), evalExpr(b.bS, args)];
const isFlat01 = l => Math.abs(l[0] - 0.1) < 1e-9 && Math.abs(l[1] - l[2]) < 1e-9;

// ---- defines ------------------------------------------------------------------------------------------------
// defines of one .presets file with its includes expanded in place: Map name -> {name, body (LF text), src}
function definesOf(presetsPath, resRoot, seen = new Set()) {
  const map = new Map();
  if (!fs.existsSync(presetsPath) || seen.has(presetsPath)) return map;
  seen.add(presetsPath);
  const t = rdLF(presetsPath), m = mask(t);
  const re = /\((include|define)\s+"([^"]+)"/g; let x;
  while ((x = re.exec(m))) {
    const end = matchClose(m, x.index, '(', ')');
    if (x[1] === 'include') {
      for (const [k, v] of definesOf(path.join(resRoot, x[2]), resRoot, seen)) map.set(k, v);
    } else {
      map.set(x[2], { name: x[2], text: t.slice(x.index, end + 1), src: presetsPath, at: x.index });
    }
    re.lastIndex = end + 1;
  }
  return map;
}
// preset calls in text: [{start, end, name, args[], argS}]
function calls(t) {
  const m = mask(t), out = [], re = /\(\s*"([^"]+)"\s+args\s+([^()]*?)\)/g; let x;
  while ((x = re.exec(m))) out.push({ start: x.index, end: x.index + x[0].length, name: x[1], argS: x[2].trim(), args: x[2].trim().split(/\s+/).map(Number) });
  return out;
}
function patternOf(t) { const r = /\{\s*from\s+"pattern\s+([^"]+)"/.exec(mask(t)); return r ? r[1] : null; }
function findPattern(dir, name, stuffRoot) {
  for (let d = dir; ; d = path.dirname(d)) {
    const p = path.join(d, name + '.pattern'); if (fs.existsSync(p)) return p;
    if (path.resolve(d) === path.resolve(stuffRoot) || path.dirname(d) === d) return null;
  }
}

// ---- the effective layers of one stuff file --------------------------------------------------------------------
// returns {layers:[{l, from, blk?, call?}], own:{blocks, calls}, pattern, notes[]}
function effective(file, stuffRoot, resRoot, defCache) {
  const dir = path.dirname(file), t = rdLF(file);
  const presets = path.join(dir, '.presets');
  if (!defCache.has(presets)) defCache.set(presets, definesOf(presets, resRoot));
  const defs = defCache.get(presets);
  const own = blocks(t), cs = calls(t).filter(c => defs.has(c.name) && blocks(defs.get(c.name).text).length);
  let layers = [];
  const pat = patternOf(t), notes = [];
  if (pat) {
    const pp = findPattern(dir, pat, stuffRoot);
    if (pp) { const e = effective(pp, stuffRoot, resRoot, defCache); layers = e.layers.map(x => ({ ...x, inherited: pp })); }
  }
  // own items in text order
  const items = [...own.map(b => ({ kind: 'blk', at: b.start, b })), ...cs.map(c => ({ kind: 'call', at: c.start, c }))].sort((p, q) => p.at - q.at);
  for (const it of items) {
    if (it.kind === 'blk') {
      if (!it.b.add) layers = [];
      layers.push({ l: layerOf(it.b, []), from: 'own', blk: it.b });
    } else {
      const d = defs.get(it.c.name), bs = blocks(d.text);
      bs.forEach((b, i) => { if (!b.add) layers = []; layers.push({ l: layerOf(b, it.c.args), from: 'call', call: it.c, def: d, blk: b, idx: i }); });
    }
  }
  return { file, text: t, layers, own, calls: cs, pattern: pat, defs };
}

module.exports = { rdLF, mask, matchClose, evalExpr, blocks, layerOf, isFlat01, definesOf, calls, patternOf, findPattern, effective };

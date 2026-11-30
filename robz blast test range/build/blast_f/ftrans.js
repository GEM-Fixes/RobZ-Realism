// ============================================================================================================
// ftrans.js: the F-long text changes, shared by fbuild.js (sub-mod) and patch-mod.js (main mod copy)
//   (blast build 2026-11-30). Text in and out is latin1 with LF; the callers write CRLF.
//   Game-file comments carry the date and the owner words; no apostrophes in them.
// ============================================================================================================
'use strict';
const path = require('path');
const P = require('./fparse.js'), F = require('./flib.js'), C = require('./fcore.js');

const D = '2026-11-30';
const OWN_BEGIN = 'owner: "Begin implementing the now current version of the blast rework"';
const fx = v => (Math.round(v * 100) / 100).toFixed(2);

// suffix of the strong-only define copy, by the file that holds the original define
function defSuffix(src) {
  const s = src.split(path.sep).join('/');
  if (/properties\/robz\/weapon\.inc$/.test(s) || /stuff\/shell\/\.presets$/.test(s)) return '_f';
  const m = /stuff\/reactive\/(mortar\d+)\/\.presets$/.exec(s); if (m) return '_f_' + m[1];
  if (/stuff\/reactive\/\.presets$/.test(s)) return '_f_r';
  if (/stuff\/bazooka\/\.presets$/.test(s)) return '_f_b';
  throw new Error('no suffix for ' + src);
}
const lineStart = (t, i) => t.lastIndexOf('\n', i - 1) + 1;
const lineEnd = (t, i) => { const j = t.indexOf('\n', i); return j < 0 ? t.length : j + 1; };
const indentAt = (t, i) => /^[ \t]*/.exec(t.slice(lineStart(t, i)))[0];

// remove whole lines of [start, end) blocks (plus a comment-only line right above that names the ring)
function cutBlock(t, b, note, ind) {
  const a = lineStart(t, b.start), z = lineEnd(t, b.end - 1);
  return t.slice(0, a) + ind + '; ' + note + '\n' + t.slice(z);
}
// make the first block header "damage add blastwave"
function addHeader(t, b) {
  const seg = t.slice(b.start, b.end).replace(/\{(\s*)damage(\s+)blastwave/, '{$1damage$2add blastwave');
  return t.slice(0, b.start) + seg + t.slice(b.end);
}

// the ladder block, written with indent ind
function ladderBlock(L, ind, round) {
  const core = L.noCore && !L.core20 ? 'no core (20-30 mm, skirt only): E starts just under the core band' : 'flat ' + F.E0 + ' to the core edge c ' + fx(L.c) + ' m';
  const c20 = L.core20 ? [
    `${ind}; 20-30 mm core ${D} (${C.OWN20}):`,
    `${ind}; c fitted on the rounds around it and capped at ${fx(L.capFrac)} x R (fcore.js); rz kept as without a core.`,
  ] : [];
  return [
    `${ind}; F ladder, blast rework ${D} (${OWN_BEGIN};`,
    `${ind}; F-long chosen, owner "A"): ${core}, linear to 0 at ${fx(L.rz)} m.`,
    ...c20,
    `${ind}; human.inc reads the kill chance from the energy (one shared table). Round ${round}.`,
    `${ind}; Listed first so its blast_hit comes before the strong layers of the same burst [I].`,
    `${ind}{damage blastwave`,
    `${ind}\t{energy ${L.eTop === F.E0 ? F.E0 : L.eTop.toFixed(5)}}`,
    `${ind}\t{area ${fx(L.c)} ${fx(L.rz)}}`,
    `${ind}}`,
  ].join('\n') + '\n';
}

// strong-only copy of one define: first block "add", flat 0.1 ring cut; returns {name, text}
function defineCopy(def) {
  const suf = defSuffix(def.src), name = def.name + suf;
  let t = def.text;
  const bs = P.blocks(t);
  // flat 0.1 ring: energy text 0.1 and the two area expressions equal
  for (const b of [...bs].reverse()) {
    if (b.eS.trim() === '0.1' && b.aS.replace(/\s+/g, ' ') === b.bS.replace(/\s+/g, ' ')) {
      t = cutBlock(t, b, `flat 0.1 ring cut (blast rework ${D}): the F ladder in the round replaces it`, indentAt(t, b.start));
    }
  }
  const b0 = P.blocks(t)[0];
  if (!b0.add) t = addHeader(t, b0);
  t = t.replace(/^\(define\s+"[^"]+"/, `(define "${name}"`);
  const hdr = `; ${name}: copy of "${def.name}" (${path.basename(path.dirname(def.src))}/${path.basename(def.src)}) for the F ladder, blast rework ${D}\n` +
    `;   (${OWN_BEGIN}).\n` +
    `;   The same strong layers, byte for byte, but the first is "damage add" (the round lists the ladder first)\n` +
    `;   and the flat 0.1 ring is gone (the ladder replaces it). e.g. ("${name}" args 3.5)\n`;
  return { name, text: hdr + t + '\n' };
}

// one converted round: returns {text, kind, ladder, strongBefore, strongAfter, defs:[def]} or throws
function convert(item) {
  const { e } = item;
  let t = e.text;
  const today = e.layers.map(x => x.l), strong = e.layers.filter(x => !P.isFlat01(x.l));
  const L = F.ladderFor(today, item.R, item.noCore, item.core20 ? item.core20.c : 0);
  if (item.core20) L.capFrac = item.core20.cap / item.R;
  const round = item.fam.row.name + (item.note === 'row' ? '' : ' family, ' + item.note);
  const defs = [];
  let kind;
  if (e.calls.length) {
    if (e.calls.length > 1) throw new Error('more than one blast preset call');
    const c = e.calls[0];
    if (e.own.some(b => b.start < c.start)) throw new Error('own blast block before the preset call');
    if (e.own.some(b => !b.add)) throw new Error('own block without add after the preset call');
    const def = e.defs.get(c.name), cp = defineCopy(def); defs.push({ def, cp });
    const ind = indentAt(t, c.start), a = lineStart(t, c.start);
    const callText = t.slice(c.start, c.end);
    const newCall = `("${cp.name}" args ${c.argS})`;
    // flat 0.1 own blocks after the call
    for (const b of [...e.own].reverse()) if (P.isFlat01(P.layerOf(b, []))) t = cutBlock(t, b, `flat 0.1 ring cut (blast rework ${D}): the F ladder replaces it`, indentAt(t, b.start));
    t = t.slice(0, a) + ladderBlock(L, ind, round) + t.slice(a, c.start) + newCall + t.slice(c.end);
    // dated note on the call line
    const ce = lineEnd(t, t.indexOf(newCall));
    t = t.slice(0, ce - 1) + `\t; was ${callText} (blast rework ${D})` + t.slice(ce - 1);
    kind = 'preset';
  } else if (e.own.length && !e.own[0].add) {
    const first = e.own[0];
    const ind = indentAt(t, first.start), a = lineStart(t, first.start);
    for (const b of [...e.own].reverse()) if (P.isFlat01(P.layerOf(b, []))) t = cutBlock(t, b, `flat 0.1 ring cut (blast rework ${D}): the F ladder replaces it`, indentAt(t, b.start));
    const b0 = P.blocks(t)[0];
    if (b0 && b0.start === first.start) t = addHeader(t, b0);
    else if (b0) t = addHeader(t, b0);
    t = t.slice(0, a) + ladderBlock(L, ind, round) + t.slice(a);
    kind = 'literal';
  } else {
    // layers only or partly from the pattern: write them out after the ladder
    const ins = e.own.length ? lineStart(t, e.own[0].start) : (() => { const m = P.mask(t); return lineStart(t, m.lastIndexOf('}')); })();
    const ind = e.own.length ? indentAt(t, e.own[0].start) : '\t';
    for (const b of [...e.own].reverse()) if (P.isFlat01(P.layerOf(b, []))) t = cutBlock(t, b, `flat 0.1 ring cut (blast rework ${D}): the F ladder replaces it`, indentAt(t, b.start));
    const inh = e.layers.filter(x => x.inherited && !P.isFlat01(x.l));
    const txt = inh.map(x => `${ind}{damage add blastwave\t; from ${path.basename(x.inherited)} (blast rework ${D}: written out so the ladder can come first)\n${ind}\t{energy ${x.blk.eS}}\n${ind}\t{area ${x.blk.aS} ${x.blk.bS}}\n${ind}}\n`).join('');
    t = t.slice(0, ins) + ladderBlock(L, ind, round) + txt + t.slice(ins);
    kind = 'pattern';
  }
  return { text: t, kind, L, round, defs, strongBefore: strong.map(x => x.l) };
}

module.exports = { D, OWN_BEGIN, convert, defineCopy, defSuffix, fx };

#!/usr/bin/env node
// ============================================================================
// mantlettags.js - split one-string {tags "..."} blocks that mix a removal
//                  ("-tag") with other tags into one string per tag.
// ============================================================================
//
// Why
//   The engine reads a tags block with ONE string into a new, empty set
//   (eTags::Read, as2/src/gem/core/eTags.cpp:103-120): "-turret" inside that
//   string removes nothing, and only the other words are added to the volume.
//   A "-tag" is honoured only as its own string (eTags.cpp:121-131 -> Apply ->
//   Remove). So {tags "-turret mantlet_gun"} left the mantlet tagged turret.
//
// What it does
//   For every text file under <root>/resource with a listed extension:
//   - finds {tags "<words>"} (optionally {tags clear "<words>"}) with exactly
//     one string, where the string holds two or more words and at least one
//     word starts with "-";
//   - rewrites it to {tags "<w1>" "<w2>" ...}, same order; a plain word that is
//     removed again later in the same string is dropped (same net result);
//   - inserts ONE dated ";" comment line per file above the first changed line
//     (same indent, same line ending) when that line starts with "{" or "(";
//     otherwise no comment, and the file is listed as "no comment".
//   Lone one-word removals such as {tags "-body"} are only reported: they can
//   not be fixed by splitting (see README.md).
//
// Byte safety
//   Read and write latin1 (cp1251 bytes kept), each line keeps its own line
//   ending, the new comment line takes the ending of the line below it.
//   A file is written only when the result differs; a second run finds nothing.
//
// Usage
//   node mantlettags.js [--write] [--root <mod tree>] [--list <out.txt>]
//   default root: E:/RobZ Realism/robz realism mod 1.31.0 ; default is dry run.
// ============================================================================
'use strict';
const fs = require('fs');
const path = require('path');

const args = process.argv.slice(2);
const WRITE = args.includes('--write');
const argv = (k, d) => { const i = args.indexOf(k); return i >= 0 ? args[i + 1] : d; };
const ROOT = argv('--root', 'E:/RobZ Realism/robz realism mod 1.31.0');
const LIST = argv('--list', null);
const EXTS = new Set(['.def', '.inc', '.ext', '.set', '.mdl', '.mi', '.txt']);
const DATE = '2026-12-06';
const OWNER = 'move the mantlet to gun group , remove it from the spalling';

const BLOCK = /\{tags(\s+clear)?(\s+)"([^"\r\n]*)"(\s*)\}/g;
const MULTI_SPACE = /\{tags(?:\s+clear)?\s+"[^"\r\n]*"\s+"[^"\r\n]*"[^}\r\n]*\}/g;

function walk(dir, out) {
  for (const e of fs.readdirSync(dir, { withFileTypes: true })) {
    const p = path.join(dir, e.name);
    if (e.isDirectory()) walk(p, out);
    else if (EXTS.has(path.extname(e.name).toLowerCase())) out.push(p);
  }
  return out;
}

function splitWords(s) { return s.split(' ').filter((w) => w.length > 0); }

function rewrite(words) {
  const keep = words.filter((w, i) => w[0] === '-' || !words.slice(i + 1).includes('-' + w));
  return keep.map((w) => '"' + w + '"').join(' ');
}

const forms = new Map();      // old string -> count
const lone = [];              // one-word removals, report only
const multiSpace = [];        // multi-string blocks with a space inside a string, report only
const changed = [];           // { file, blocks, comment }
let alerts = 0;

const resRoot = path.join(ROOT, 'resource');
if (!fs.existsSync(resRoot)) { console.error('ALERT mantlettags: no resource folder under ' + ROOT); process.exit(2); }

for (const file of walk(resRoot, [])) {
  const text = fs.readFileSync(file, 'latin1');
  if (text.indexOf('{tags') < 0) continue;
  const rel = path.relative(ROOT, file).split(path.sep).join('/');
  // split into lines with their own endings
  const parts = text.split(/(\r\n|\n|\r)/);
  const lines = [];
  for (let i = 0; i < parts.length; i += 2) lines.push({ body: parts[i], eol: parts[i + 1] || '' });
  let blocks = 0;
  let firstLine = -1;
  lines.forEach((ln, idx) => {
    if (ln.body.indexOf('{tags') < 0) return;
    const ms = ln.body.match(MULTI_SPACE);
    if (ms) for (const m of ms) {
      const strs = m.match(/"[^"\r\n]*"/g) || [];
      if (strs.some((s) => s.indexOf(' ') >= 0)) multiSpace.push(rel + ':' + (idx + 1) + '  ' + m.trim());
    }
    if (/^\s*;/.test(ln.body)) return; // comment line: leave as is
    ln.body = ln.body.replace(BLOCK, (all, clear, sp, str, tail, off) => {
      // skip a match that sits inside a ; comment on this line
      const semi = ln.body.indexOf(';');
      if (semi >= 0 && semi < off) return all;
      const words = splitWords(str);
      const hasRemove = words.some((w) => w[0] === '-');
      if (!hasRemove) return all;
      if (words.length < 2) { lone.push(rel + ':' + (idx + 1) + '  ' + all); return all; }
      forms.set(str, (forms.get(str) || 0) + 1);
      blocks++;
      if (firstLine < 0) firstLine = idx;
      return '{tags' + (clear || '') + sp + rewrite(words) + tail + '}';
    });
  });
  if (!blocks) continue;
  let comment = false;
  const ln = lines[firstLine];
  if (/^\s*[{(]/.test(ln.body)) {
    const indent = ln.body.match(/^\s*/)[0];
    const eol = ln.eol || (lines.find((l) => l.eol) || { eol: '\r\n' }).eol;
    const c = indent + '; ' + DATE + ' (owner: "' + OWNER + '"): tags now one string per tag (' + blocks +
      ' block' + (blocks > 1 ? 's' : '') + ' in this file); was one string, whose "-" word the engine ignores' +
      ' (eTags.cpp:103-120), so the volume kept its turret tag';
    lines.splice(firstLine, 0, { body: c, eol });
    comment = true;
  }
  const out = lines.map((l) => l.body + l.eol).join('');
  if (out === text) continue;
  // sanity: only {tags lines and the one comment line may differ in count
  const before = text.split(/\r\n|\n|\r/).length;
  const after = out.split(/\r\n|\n|\r/).length;
  if (after !== before + (comment ? 1 : 0)) { console.error('ALERT mantlettags: line count drift in ' + rel); alerts++; continue; }
  changed.push({ file: rel, blocks, comment });
  if (WRITE) fs.writeFileSync(file, out, 'latin1');
}

console.log((WRITE ? 'WRITE' : 'DRY RUN') + ' root ' + ROOT);
console.log('forms (old one-string -> count):');
for (const [k, v] of [...forms].sort((a, b) => b[1] - a[1])) console.log('  ' + String(v).padStart(4) + '  "' + k + '"');
const nb = changed.reduce((a, c) => a + c.blocks, 0);
console.log('files ' + changed.length + ', blocks ' + nb + ', files without comment ' + changed.filter((c) => !c.comment).length);
console.log('lone one-word removals (not changed): ' + lone.length);
for (const l of lone) console.log('  ' + l);
console.log('multi-string blocks with a space inside a string (not changed): ' + multiSpace.length);
for (const l of multiSpace) console.log('  ' + l);
if (LIST) fs.writeFileSync(LIST, changed.map((c) => c.file + '\t' + c.blocks + '\t' + (c.comment ? 'comment' : 'no comment')).join('\n') + '\n');
if (alerts) process.exit(1);

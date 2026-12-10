#!/usr/bin/env node
// test.js: checks the review page data. Run: node "E:\RobZ Realism\armour-sheets\review-data\test.js"
// - every path in sheets.js exists next to review.html
// - every sheet has a kind with a checklist in checks.js, and the shape list exists
// - check ids are unique across checks.js; every check has q, help and src
// - review.html has no http(s) URL and no fetch( call (it must work offline from file://)
// - the inline script of review.html parses
// Exit code 0 = all pass, 1 = a failure (each failure is printed).
'use strict';
const fs = require('fs');
const path = require('path');
const vm = require('vm');

const HERE = __dirname;
const ROOT = path.resolve(HERE, '..');
let fails = 0, passes = 0;
function ok(cond, msg) { if (cond) passes++; else { fails++; console.log('FAIL ' + msg); } }

function loadWindowFile(file) {
  const ctx = { window: {} };
  vm.runInNewContext(fs.readFileSync(file, 'utf8'), ctx, { filename: file });
  return ctx.window;
}

const sheets = loadWindowFile(path.join(HERE, 'sheets.js')).REVIEW_SHEETS;
const checks = loadWindowFile(path.join(HERE, 'checks.js')).REVIEW_CHECKS;
ok(Array.isArray(sheets) && sheets.length > 0, 'sheets.js defines REVIEW_SHEETS');
ok(checks && checks.kinds, 'checks.js defines REVIEW_CHECKS.kinds');

// paths
let missing = 0;
const seen = new Set();
for (const s of sheets) {
  if (!fs.existsSync(path.join(ROOT, s.path))) { missing++; if (missing <= 10) console.log('FAIL missing picture ' + s.path); }
  ok(!seen.has(s.path), 'duplicate sheet path ' + s.path); seen.add(s.path);
  ok(s.path === 'current/' + s.folder + '/' + s.name + '.png', 'path matches folder and name: ' + s.path);
}
ok(missing === 0, missing + ' sheet pictures missing');

// kinds
const byKind = {};
for (const s of sheets) {
  byKind[s.kind] = (byKind[s.kind] || 0) + 1;
  ok(checks.kinds[s.kind] && checks.kinds[s.kind].checks.length > 0, 'no checklist for kind ' + s.kind + ' (' + s.path + ')');
}
ok(checks.kinds.shape && checks.kinds.shape.checks.length > 0, 'shape list present');
for (const k of checks.kindOrder || []) ok(checks.kinds[k], 'kindOrder names a missing kind ' + k);

// check ids and fields
const ids = new Set();
for (const [k, kind] of Object.entries(checks.kinds)) {
  for (const c of kind.checks) {
    ok(!ids.has(c.id), 'duplicate check id ' + c.id); ids.add(c.id);
    ok(/^[a-z0-9]+$/.test(c.id), 'check id is short lower-case: ' + c.id);
    ok(c.q && c.help && c.src, 'check ' + c.id + ' has q, help and src');
    ok(!/\n/.test(c.q), 'check ' + c.id + ' question is one line');
  }
}
ok(checks.glossary && Object.keys(checks.glossary).length > 0, 'glossary present');
ok(Array.isArray(checks.readSheet) && checks.readSheet.length === 10, 'readSheet has ten lines');

// review.html
const html = fs.readFileSync(path.join(ROOT, 'review.html'), 'utf8');
ok(!/https?:\/\//i.test(html), 'review.html has an http(s) URL');
ok(!/\bfetch\s*\(/.test(html), 'review.html calls fetch(');
ok(!/XMLHttpRequest|type\s*=\s*["']module["']|\bimport\s*\(/.test(html), 'review.html uses XHR or modules');
const scripts = [...html.matchAll(/<script>([\s\S]*?)<\/script>/g)].map(m => m[1]);
ok(scripts.length === 1, 'one inline script');
try { new vm.Script(scripts[0], { filename: 'review.html inline' }); passes++; } catch (e) { fails++; console.log('FAIL inline script does not parse: ' + e.message); }
const srcs = [...html.matchAll(/<script src="([^"]+)"/g)].map(m => m[1]);
for (const s of srcs) ok(fs.existsSync(path.join(ROOT, s)), 'script src exists: ' + s);

// report
console.log('sheets: ' + sheets.length + ' | by kind: ' + Object.keys(byKind).sort().map(k => k + ' ' + byKind[k]).join(', '));
console.log('checks per list: ' + Object.entries(checks.kinds).map(([k, v]) => k + ' ' + v.checks.length).join(', ') + ' | glossary ' + Object.keys(checks.glossary).length);
console.log((fails ? 'FAILED ' + fails : 'ALL PASS') + ' (' + passes + ' checks passed)');
process.exit(fails ? 1 : 0);

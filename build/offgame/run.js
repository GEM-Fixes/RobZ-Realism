// run.js: tests the vehicle damage scripts of RobZ Realism without the game. See README.md.
//
//   node build/offgame/run.js [group ...] [--mod <folder>] [--compare <older mod folder>] [--json <file>] [--selftest] [--all-modes] [--list]
//
// Exit code: 0 = all as expected, 1 = at least one FAIL, 2 = the test itself could not run.
'use strict';
const fs = require('fs'), path = require('path');
// keep the memory under 1.5 GB: node takes its memory limit only at the start, so this file starts itself once with it.
// One loaded set of scripts needs about 600 MB, so only one set is held at a time (compare and self test come after each other)
if (typeof gc !== 'function') { const r = require('child_process').spawnSync(process.execPath, ['--expose-gc', '--max-old-space-size=1000', '--max-semi-space-size=16', __filename, ...process.argv.slice(2)], { stdio: 'inherit' }); process.exit(r.status === null ? 2 : r.status); }
let peak = 0; const tidy = () => { peak = Math.max(peak, process.memoryUsage().rss); gc(); };
const L = require('./lib.js');
const ORDER = ['static', 'wear', 'pierce', 'modules', 'nearmiss', 'burst', 'stall', 'fire', 'bighe', 'crew', 'transmission', 'charges', 'mines', 'wheels', 'spall', 'repair', 'cards', 'ground', 'bots'];

function args(a) {
  const o = { groups: [] };
  for (let i = 0; i < a.length; i++) {
    if (a[i] === '--mod' || a[i] === '--compare' || a[i] === '--json') { o[a[i].slice(2)] = a[++i]; if (!a[i]) throw new Error(a[i - 1] + ' needs a value'); }
    else if (a[i] === '--selftest') o.selftest = true;
    else if (a[i] === '--all-modes') o.allModes = true;
    else if (a[i] === '--list') o.list = true;
    else if (a[i][0] === '-') throw new Error('unknown option ' + a[i]);
    else if (!ORDER.includes(a[i])) throw new Error('unknown group ' + a[i] + '. Groups: ' + ORDER.join(' '));
    else o.groups.push(a[i]);
  }
  if (!o.groups.length) o.groups = ORDER;
  if (o.mod) o.mod = path.resolve(o.mod).replace(/\\/g, '/');
  if (o.compare) o.compare = path.resolve(o.compare).replace(/\\/g, '/');
  return o;
}
const pad = (s, n) => String(s).padEnd(n), lpad = (s, n) => String(s).padStart(n);

// one group on one set of scripts. A group marked alone works without the scripts: it runs before they are loaded (memory)
const alone = g => !!require('./groups/' + g + '.js').alone;
function runAll(groups, open, o) {
  const done = new Map(groups.filter(alone).map(g => [g, runGroup(g, null, o)])), rest = groups.filter(g => !alone(g));
  const S = rest.length ? open() : null; for (const g of rest) done.set(g, runGroup(g, S, o));
  return { S, list: groups.map(g => done.get(g)) };
}
function runGroup(name, S, o) {
  const K = new L.Checks(name), t = Date.now();
  try { require('./groups/' + name + '.js').run(S, K, o || {}); }
  catch (e) { K.put('the group ran to its end', false, 'no error', e.message, (e.stack || '').split('\n')[1] || ''); }
  tidy();
  K.seconds = (Date.now() - t) / 1000;
  return K;
}
function table(list) {
  console.log(pad('group', 14) + lpad('checks', 7) + lpad('PASS', 7) + lpad('FAIL', 7) + lpad('seconds', 9));
  let bad = 0, all = 0;
  for (const K of list) { const f = K.rows.filter(r => !r.ok).length; bad += f; all += K.rows.length; console.log(pad(K.group, 14) + lpad(K.rows.length, 7) + lpad(K.rows.length - f, 7) + lpad(f, 7) + lpad(K.seconds.toFixed(1), 9)); }
  console.log(pad('all', 14) + lpad(all, 7) + lpad(all - bad, 7) + lpad(bad, 7) + lpad(list.reduce((a, k) => a + k.seconds, 0).toFixed(1), 9));
  return bad;
}
function fails(list) {
  for (const K of list) for (const r of K.rows.filter(x => !x.ok)) {
    console.log('\nFAIL ' + K.group + ': ' + r.name + '\n     expected ' + r.want + '\n     came out ' + r.got + (r.where ? '\n     where    ' + r.where : ''));
  }
}

// --selftest: each group must fail when one value of its scripts is changed in memory
function selftest(o) {
  let bad = 0;
  console.log(pad('group', 14) + pad('changed in memory', 72) + 'result');
  for (const g of o.groups) for (const b of require('./groups/' + g + '.js').breaks) {
    let n = 0, first = '', err = '';
    try {
      const base = new Set(runGroup.base[g]);
      const K = alone(g) ? runGroup(g, null, { mod: o.mod, edits: b.edits, only: b.only }) : runGroup(g, L.open({ mod: o.mod, edits: b.edits }));
      const f = K.rows.filter(r => !r.ok && !base.has(r.name)); n = f.length; first = n ? f[0].name + ': expected ' + f[0].want + ', came out ' + f[0].got : '';
    } catch (e) { err = e.message; }
    tidy(); if (!n) bad++;
    console.log(pad(g, 14) + pad(b.what, 72) + (n ? 'seen, ' + n + ' new FAIL. ' + first : 'NOT SEEN ' + err));
  }
  return bad;
}

function main() {
  const o = args(process.argv.slice(2)), t0 = Date.now();
  if (o.list) { for (const g of ORDER) console.log(pad(g, 14) + require('./groups/' + g + '.js').about); return 0; }
  console.log('scripts: ' + (o.mod || L.MOD) + '\n');
  let { S, list } = runAll(o.groups, () => L.open({ mod: o.mod }), { mod: o.mod, allModes: o.allModes }); const bad = table(list);
  fails(list);
  if (S && S.unknown.size) console.log('\nScript words that the tool does not know (read as no): ' + [...S.unknown.keys()].join(', '));
  S = null; tidy();
  const out = { mod: o.mod || L.MOD, groups: Object.fromEntries(list.map(K => [K.group, { rows: K.rows, values: K.values }])) };
  if (o.compare) {
    console.log('\ncompare with: ' + o.compare);
    let old_ = runAll(o.groups, () => L.open({ mod: o.compare, base: o.mod }), { mod: o.compare, base: o.mod || L.MOD, allModes: o.allModes }).list, n = 0; out.changed = [];
    for (const K of list) {
      const old = old_[list.indexOf(K)], keys = new Set([...Object.keys(old.values), ...Object.keys(K.values)]);
      const diff = [...keys].filter(k => old.values[k] !== K.values[k]); n += diff.length;
      console.log(pad(K.group, 14) + lpad(keys.size, 6) + ' values, ' + diff.length + ' changed');
      for (const k of diff) { const a = old.values[k], b = K.values[k]; out.changed.push({ group: K.group, name: k, was: a, now: b }); if (diff.indexOf(k) < 40) console.log('    ' + pad(k, 70) + ' was ' + (a === undefined ? 'not there' : a) + ', now ' + (b === undefined ? 'not there' : b)); }
      if (diff.length > 40) console.log('    and ' + (diff.length - 40) + ' more, all in the --json file');
    }
    old_ = null; tidy();
    console.log(n ? n + ' values changed' : 'no value changed');
  }
  let blind = 0;
  if (o.selftest) { runGroup.base = Object.fromEntries(list.map(K => [K.group, K.rows.filter(r => !r.ok).map(r => r.name)])); console.log('\nself test: every change must be seen'); blind = selftest(o); }
  if (o.json) fs.writeFileSync(o.json, JSON.stringify(out, null, 1));
  console.log('\n' + (bad ? bad + ' FAIL' : 'all as expected') + (blind ? ', ' + blind + ' changes NOT SEEN by the self test' : '') + ', ' + ((Date.now() - t0) / 1000).toFixed(0) + ' seconds, ' + Math.round(Math.max(peak, process.memoryUsage().rss) / 1048576) + ' MB at most');
  return bad || blind ? 1 : 0;
}
try { process.exitCode = main(); } catch (e) { console.error('the test could not run: ' + e.message); process.exitCode = 2; }

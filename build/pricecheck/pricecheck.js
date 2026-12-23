// pricecheck.js - RobZ Realism: keep the ;{price ...} comment line of every buy card in step with its live price
// =================================================================================================================
// Owner, 2026-12-04: "no you edited the wrong breed numbers. You are changing the commented line above which is
// the numbers soon to be implemented. In fact just implement them and then put the old price as a comment. Keep
// the old comment line but have a rule to keep it updated when actual prices change." (job priceimpl)
// The rule in plain words: notes/robz-price-rule.md
//
// What the comment line is
//   Above each priced buy card in resource/set/multiplayer/units/<side>/*.set sits one line written by the
//   price calculator (ARSENAL tools/pricecalc), e.g.
//     ;{price {rule squad} {members 163.71} {cost 164}}
//     ("squad_7" side(ger) name(grenadiers_42) ... cost(164) fore(1.0))
//   {members} = sum of the member soldiers MP from the price model, {mult} = single buy factor, {scale} =
//   card scaling (modifier or card_price line), {add} {add_price} = transport add-on, sequence cards also
//   {step} {of} {percent} {base} {avg}; {cost} = the price the card should have. The live price is the
//   cost(N) literal of the card line (or {cost N} of a brace card). Both must be equal.
//   {manual} on a comment line = the live price was set by hand: {cost} holds the live price and {calc N}
//   what the calculator says instead. Hero cards are paid in hero points: {cost} is their live point cost.
//   Soldier rows in soldiers.set (;{price {class ...}} and {rule special} / {rule sole}) are not checked here.
//
// Usage (node only, no packages; from any folder)
//   node pricecheck.js --check     exit 1 when a live price differs from the {cost} of its comment line, a
//                                  priced card has no comment line, or a comment line has no card under it.
//                                  Also lists (info, not failing) comments the calculator would write
//                                  differently now.
//   node pricecheck.js --sync      rewrites comment lines from the calculator, then writes the snapshot:
//                                  - card changed since the last sync (calculator answer differs from the
//                                    snapshot: members, loads, rules): comment line rewritten, {cost} = new
//                                    calculator price; --check then lists the card until its live price is
//                                    set to it (or set by hand: the next --sync marks it {manual})
//                                  - live price changed by hand since the last sync (differs from both the
//                                    comment {cost} and the snapshot): comment {cost} = live, {manual},
//                                    {calc N}; a live price equal to the calculator price is not manual
//                                  - priced card with no comment line: line added ({manual} when the live
//                                    price differs from the calculator)
//                                  - everything else: left as it is
//          --dry                   with --sync: print what it would write, write nothing
//   options: --mod <dir> (default: the main mod beside this folder), --tools <dir> (env PRICECHECK_TOOLS,
//            default C:\dev\as64\src\tools), --game <dir> (env AS2_GAME, default the AS2 install on F:),
//            --no-calc (with --check only: compare comment and live lines, skip the calculator)
//   Snapshot: pricecheck.state.json beside this script (calculator line and live price per card at the last
//   --sync). Commit it with the unit lists.
//
// When to run: after ANY change to a card price, a card member list, a soldier load (breed, item) or the price
//   model: --sync, then --check. Keep each file own line ends and bytes; it only rewrites ;{price} lines.
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path'), os = require('os'), cp = require('child_process');

const argv = process.argv.slice(2);
const has = f => argv.includes(f);
const opt = (f, d) => { const i = argv.indexOf(f); return i >= 0 && argv[i + 1] ? argv[i + 1] : d; };
const HERE = __dirname;
const MOD = path.resolve(opt('--mod', path.join(HERE, '..', '..', 'robz realism mod 1.31.0')));
const TOOLS = opt('--tools', process.env.PRICECHECK_TOOLS || 'C:/dev/as64/src/tools').replace(/\\/g, '/');
const GAME = opt('--game', process.env.AS2_GAME || 'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2');
const UNITS = path.join(MOD, 'resource', 'set', 'multiplayer', 'units');
const STATE = path.join(HERE, 'pricecheck.state.json');
const MODE = has('--sync') ? 'sync' : has('--check') ? 'check' : null;
if (!MODE) { process.stderr.write('usage: node pricecheck.js --check [--no-calc] | --sync [--dry]  (see the header)\n'); process.exit(2); }

// ---------------------------------------------------------------------------------------------------- reading
const SKIP = /^(soldiers|years_soldiers|soldier|squads|vehicles|vehicles_x|common|years_compat|units_[\d-]+)\.set$|\.inc$/;
function cardFiles() {
  const out = [];
  for (const side of fs.readdirSync(UNITS, { withFileTypes: true })) {
    if (!side.isDirectory()) continue;
    for (const f of fs.readdirSync(path.join(UNITS, side.name))) if (/\.set$/.test(f)) out.push(path.join(UNITS, side.name, f));
  }
  // top-level list files hold no ;{price {rule} lines today; read them too in case one is added
  for (const f of fs.readdirSync(UNITS)) if (/\.set$/.test(f) && !/^(soldiers|years_soldiers)\.set$/.test(f)) out.push(path.join(UNITS, f));
  return out.sort();
}
const rel = abs => path.relative(MOD, abs).replace(/\\/g, '/');
const CARD_RULE = /^\s*;\{price \{rule (squad|single|sequence|hero_squad|hero)\}/;
const liveCost = s => { const code = s.replace(/\)\s*;.*$/, ')'); const m = /\bcost\(\s*(-?[\d.]+)\s*\)/.exec(code) || /\{cost\s+(-?[\d.]+)\s*\}/.exec(code); return m ? Number(m[1]) : null; };
const commentCost = s => { const m = /\{cost (-?[\d.]+)\}/.exec(s); return m ? Number(m[1]) : null; };
const nameOf = s => { const n = /\bname\(([^)]*)\)/.exec(s), sd = /\bside\(([^)]*)\)/.exec(s); if (n) return n[1] + (sd ? '(' + sd[1] + ')' : ''); const b = /^\s*\{"([^"]+)"/.exec(s); return b ? b[1] : '?'; };

function readFile(abs) {
  const text = fs.readFileSync(abs, 'latin1');
  const lines = text.split('\n');
  const cr = lines.map(l => l.endsWith('\r'));
  const L = lines.map(l => l.replace(/\r$/, ''));
  const pairs = [], orphanComments = [];
  for (let i = 0; i < L.length; i++) {
    if (!CARD_RULE.test(L[i])) continue;
    let j = i + 1;
    while (j < L.length && /^\s*;/.test(L[j]) && !/^\s*;\{price /.test(L[j])) j++;
    const card = L[j] !== undefined ? L[j] : '';
    const lc = /^\s*[({]/.test(card) ? liveCost(card) : null;
    if (lc === null) { orphanComments.push({ line: i + 1, text: L[i] }); continue; }
    pairs.push({ cline: i + 1, comment: L[i], line: j + 1, card, live: lc, cost: commentCost(L[i]), name: nameOf(card), manual: /\{manual\}/.test(L[i]) });
  }
  return { abs, rel: rel(abs), text, L, cr, pairs, orphanComments };
}

// ---------------------------------------------------------------------------------------------------- calculator
function runCalc() {
  const pc = TOOLS + '/pricecalc/pricecalc.js';
  if (!fs.existsSync(pc)) throw new Error('pricecalc not found: ' + pc + ' (give --tools <dir>)');
  const out = path.join(os.tmpdir(), 'pricecheck-' + process.pid + '.json');
  const args = [pc, 'calc', MOD, '--rules', TOOLS + '/pricecalc/rules/robz.rules.inc', '--json', '-o', out, '-q'];
  if (fs.existsSync(GAME)) args.splice(3, 0, '--game', GAME);
  else console.error('WARNING: no game folder at ' + GAME + ': base-game items (the Japanese Type 3 AT grenade) count 0, so Japanese prices come out up to 2 MP low. Give --game <dir>; do not write these prices.');
  cp.execFileSync(process.execPath, args, { stdio: ['ignore', 'ignore', 'inherit'], maxBuffer: 1 << 26 });
  const j = JSON.parse(fs.readFileSync(out, 'utf8')); fs.unlinkSync(out);
  const { cardComment } = require(pc);
  const map = new Map();
  for (const c of j.cards) {
    const text = cardComment(c);
    if (typeof text !== 'string') continue;             // hand-priced or hero card without a line
    map.set(c.file.replace(/\\/g, '/') + ':' + c.line, { name: c.name, text, calc: c.calc, hero: c.unit !== 'mp' || !!c.hero });
  }
  return map;
}
// the calculator line with {cost} = live price, {manual} and {calc N}
function manualLine(fresh, live) {
  return fresh.text.replace(/\{cost (-?[\d.]+)\}/, (m, n) => '{cost ' + live + '} {manual} {calc ' + n + '}');
}
const strip = s => s.replace(/\s*\{manual\}|\s*\{calc -?[\d.]+\}/g, '').replace(/\{cost -?[\d.]+\}/, '{cost}').trim();

// ---------------------------------------------------------------------------------------------------- main
const files = cardFiles().map(readFile);
let calc = null;
if (!(MODE === 'check' && has('--no-calc'))) calc = runCalc();
const state = fs.existsSync(STATE) ? JSON.parse(fs.readFileSync(STATE, 'utf8')) : { cards: {} };
const key = (f, p) => f.rel + '|' + p.name;

if (MODE === 'check') {
  const bad = [], missing = [], lonely = [], drift = [];
  for (const f of files) {
    for (const p of f.pairs) {
      if (p.cost === null || p.cost !== p.live) bad.push(`${f.rel}:${p.line} ${p.name} live ${p.live} comment {cost ${p.cost}}`);
      if (calc) {
        const fr = calc.get(f.rel + ':' + p.line);
        if (fr && !fr.hero && strip(fr.text) !== strip(p.comment)) drift.push(`${f.rel}:${p.line} ${p.name} comment ${p.cost}${p.manual ? ' manual' : ''} calculator ${fr.calc}`);
      }
    }
    for (const o of f.orphanComments) lonely.push(`${f.rel}:${o.line} comment line with no card under it`);
    if (calc) {
      const have = new Set(f.pairs.map(p => p.line));
      for (const [k, fr] of calc) { const [fl, ln] = [k.slice(0, k.lastIndexOf(':')), +k.slice(k.lastIndexOf(':') + 1)]; if (fl === f.rel && !have.has(ln)) missing.push(`${f.rel}:${ln} ${fr.name} priced card without a ;{price} line`); }
    }
  }
  const n = files.reduce((a, f) => a + f.pairs.length, 0);
  console.log(`pricecheck --check: ${n} priced cards in ${files.length} files`);
  if (bad.length) { console.log(`\nLIVE PRICE DIFFERS FROM THE COMMENT {cost} (${bad.length}): set the live price, or run --sync to mark it manual`); bad.forEach(s => console.log('  ' + s)); }
  if (missing.length) { console.log(`\nNO COMMENT LINE (${missing.length}): run --sync`); missing.forEach(s => console.log('  ' + s)); }
  if (lonely.length) { console.log(`\nCOMMENT WITHOUT CARD (${lonely.length})`); lonely.forEach(s => console.log('  ' + s)); }
  if (drift.length) { console.log(`\ninfo, not failing: the calculator would write ${drift.length} comment lines differently now (loads, members or rules changed since they were written; --sync rewrites those changed since the last sync)`); if (has('--all')) drift.forEach(s => console.log('  ' + s)); else console.log('  (--all lists them)'); }
  if (!calc) console.log('\n(--no-calc: missing comment lines not looked for)');
  const fail = bad.length + missing.length + lonely.length;
  console.log(fail ? `\nFAIL: ${fail}` : '\nOK');
  process.exit(fail ? 1 : 0);
}

// sync
const dry = has('--dry'), log = [], next = { note: 'pricecheck snapshot: calculator line and live price per card at the last --sync', cards: {} };
for (const f of files) {
  const edits = new Map(), inserts = new Map();
  const have = new Set(f.pairs.map(p => p.line));
  for (const p of f.pairs) {
    const fr = calc.get(f.rel + ':' + p.line);
    const k = key(f, p), old = state.cards[k];
    if (!fr) { log.push(`${f.rel}:${p.line} ${p.name}: calculator has no line for it now (hand-priced?), left as it is`); continue; }
    let want = p.comment;
    const handChanged = p.live !== p.cost && !(old && old.live === p.live);
    if (fr.hero) { if (p.cost !== p.live || (old && old.text !== fr.text)) want = fr.text; }   // hero {cost} = live points
    else if (handChanged) want = p.live === fr.calc ? fr.text : manualLine(fr, p.live);
    else if (old && old.text !== fr.text) want = p.manual && p.live !== fr.calc ? manualLine(fr, p.live) : fr.text;
    if (want !== p.comment) { const ind = /^\s*/.exec(p.comment)[0]; edits.set(p.cline, ind + want.trim()); log.push(`${f.rel}:${p.cline} ${p.name}\n    - ${p.comment.trim()}\n    + ${want.trim()}`); }
    next.cards[k] = { text: fr.text, live: p.live };
  }
  for (const [k, fr] of calc) {
    const fl = k.slice(0, k.lastIndexOf(':')), ln = +k.slice(k.lastIndexOf(':') + 1);
    if (fl !== f.rel || have.has(ln)) continue;
    const card = f.L[ln - 1], live = liveCost(card);
    if (live === null) continue;
    const ind = /^\s*/.exec(card)[0];
    const line = fr.hero || live === fr.calc ? fr.text : manualLine(fr, live);
    inserts.set(ln, ind + line);
    log.push(`${f.rel}:${ln} ${fr.name}: comment line added\n    + ${line}`);
    next.cards[f.rel + '|' + nameOf(card)] = { text: fr.text, live };
  }
  if (!dry && (edits.size || inserts.size)) {
    const out = [];
    for (let i = 0; i < f.L.length; i++) {
      const n = i + 1, eol = f.cr[i] ? '\r' : '';
      if (inserts.has(n)) out.push(inserts.get(n) + (f.cr[i] ? '\r' : ''));
      out.push((edits.has(n) ? edits.get(n) : f.L[i]) + eol);
    }
    fs.writeFileSync(f.abs, Buffer.from(out.join('\n'), 'latin1'));
  }
}
console.log(log.length ? log.join('\n') : 'nothing to rewrite');
if (!dry) { fs.writeFileSync(STATE, JSON.stringify(next, null, 1) + '\n'); console.log(`snapshot written: ${Object.keys(next.cards).length} cards (${path.basename(STATE)})`); }
else console.log('(--dry: nothing written)');
console.log('now run: node pricecheck.js --check');

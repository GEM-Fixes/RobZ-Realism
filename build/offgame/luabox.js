// luabox.js: a small Lua reader in node, enough to run the bot scripts of the mod outside the game (group "bots").
//
//   const L = require('./luabox.js');
//   const box = L.box({ readFile, print, now, getenv, open, random });
//   box.run(text, name)          runs one script, returns its results
//   box.G                        the global table: box.G.get('Context')
//   L.table(object or array)     a Lua table made from a js value
//   L.js(table)                  a js copy of a Lua table
//
// How: the text is turned into js functions once. Lua numbers, strings and booleans are js ones, nil is undefined.
// Not covered: goto, coroutines, metatables other than __index. The scripts do not use them; the reader stops with an error if they do.
'use strict';

// ---------------------------------------------------------------- tables
class Table {
  constructor() { this.arr = []; this.map = new Map(); this.meta = null; }
  raw(k) { if (typeof k === 'number' && k >= 1 && k <= this.arr.length && k === (k | 0)) return this.arr[k - 1]; return this.map.get(k); }
  get(k) { const v = this.raw(k); if (v !== undefined || !this.meta) return v; const i = this.meta.raw('__index'); return i === undefined ? undefined : i instanceof Table ? i.get(k) : i(this, k)[0]; }
  set(k, v) {
    if (k === undefined || k !== k) throw new Error('table index is nil or NaN');
    if (typeof k === 'number' && k === (k | 0) && k >= 1) {
      const n = this.arr.length;
      if (k <= n) { this.arr[k - 1] = v; if (v === undefined && k === n) while (this.arr.length && this.arr[this.arr.length - 1] === undefined) this.arr.pop(); return; }
      if (k === n + 1) { if (v === undefined) { this.map.delete(k); return; } this.arr.push(v); this.map.delete(k); while (this.map.size && this.map.has(this.arr.length + 1)) { const j = this.arr.length + 1; this.arr.push(this.map.get(j)); this.map.delete(j); } return; }
    }
    if (v === undefined) this.map.delete(k); else this.map.set(k, v);
  }
  get length() { return this.arr.length; }
  keys() { const r = []; for (let i = 0; i < this.arr.length; i++) if (this.arr[i] !== undefined) r.push(i + 1); for (const k of this.map.keys()) r.push(k); return r; }
}
function table(o) { const t = new Table(); if (Array.isArray(o)) o.forEach((v, i) => t.set(i + 1, wrap(v))); else for (const k of Object.keys(o)) t.set(k, wrap(o[k])); return t; }
const wrap = v => v && typeof v === 'object' && !(v instanceof Table) ? table(v) : v === null ? undefined : v;
function js(t) { if (!(t instanceof Table)) return t; if (t.arr.length && !t.map.size) return t.arr.map(js); const o = {}; for (const k of t.keys()) o[k] = js(t.raw(k)); return o; }

// ---------------------------------------------------------------- words
const KEYWORDS = new Set('and break do else elseif end false for function goto if in local nil not or repeat return then true until while'.split(' '));
const OPS = ['...', '..', '==', '~=', '<=', '>=', '::', '+', '-', '*', '/', '%', '^', '#', '<', '>', '=', '(', ')', '{', '}', '[', ']', ';', ':', ',', '.'];
const ESC = { n: '\n', t: '\t', r: '\r', a: '\x07', b: '\b', f: '\f', v: '\v', '\\': '\\', '"': '"', "'": "'", '\n': '\n' };
function words(s, name) {
  const out = []; let i = 0, line = 1;
  const fail = m => { throw new Error(name + ':' + line + ': ' + m); };
  const long = () => { const m = /^\[(=*)\[/.exec(s.slice(i, i + 20)); if (!m) return null; const e = s.indexOf(']' + m[1] + ']', i); if (e < 0) fail('open long text'); let v = s.slice(i + m[0].length, e); line += v.split('\n').length - 1; i = e + m[0].length; return v.replace(/^\r?\n/, ''); };
  while (i < s.length) {
    const c = s[i];
    if (c === '\n') { line++; i++; continue; }
    if (c === ' ' || c === '\t' || c === '\r') { i++; continue; }
    if (c === '-' && s[i + 1] === '-') { i += 2; if (s[i] === '[' && long() !== null) continue; while (i < s.length && s[i] !== '\n') i++; continue; }
    if (c === '[' && (s[i + 1] === '[' || s[i + 1] === '=')) { const at = line, v = long(); if (v !== null) { out.push({ t: 'str', v, line: at }); continue; } }
    if (c === '"' || c === "'") { let v = ''; i++; while (s[i] !== c) { if (i >= s.length || s[i] === '\n') fail('open text'); if (s[i] === '\\') { i++; const d = /^\d{1,3}/.exec(s.slice(i, i + 3)); if (d) { v += String.fromCharCode(+d[0]); i += d[0].length; continue; } if (!(s[i] in ESC)) fail('unknown escape \\' + s[i]); v += ESC[s[i++]]; } else v += s[i++]; } i++; out.push({ t: 'str', v, line }); continue; }
    const rest = s.slice(i, i + 80); let m;
    if ((m = /^(0[xX][0-9a-fA-F]+|(\d+\.?\d*|\.\d+)([eE][+-]?\d+)?)/.exec(rest))) { out.push({ t: 'num', v: Number(m[0]), line }); i += m[0].length; continue; }
    if ((m = /^[A-Za-z_]\w*/.exec(rest))) { out.push({ t: KEYWORDS.has(m[0]) ? m[0] : 'name', v: m[0], line }); i += m[0].length; continue; }
    const o = OPS.find(x => rest.startsWith(x)); if (!o) fail('unknown sign ' + c);
    out.push({ t: o, v: o, line }); i += o.length;
  }
  out.push({ t: 'eof', line }); return out;
}

// ---------------------------------------------------------------- Lua text -> js text
// Every Lua function is a js function that returns an array of results.
const BIN = { or: 1, and: 2, '<': 3, '>': 3, '<=': 3, '>=': 3, '~=': 3, '==': 3, '..': 5, '+': 6, '-': 6, '*': 7, '/': 7, '%': 7, '^': 10 };
const RIGHT = new Set(['..', '^']), UNARY = 8;
function compile(src, name) {
  const w = words(src, name); let p = 0, uid = 0, scopes = [new Map()];
  const cur = () => w[p], is = t => w[p].t === t, fail = m => { throw new Error(name + ':' + w[p].line + ': ' + m + ' near ' + (w[p].v || w[p].t)); };
  const take = t => is(t) ? w[p++] : null, need = t => take(t) || fail(t + ' expected');
  const local = n => { const id = n.replace(/\W/g, '_') + '$' + (++uid); scopes[scopes.length - 1].set(n, id); return id; };
  const find = n => { for (let i = scopes.length - 1; i >= 0; i--) if (scopes[i].has(n)) return scopes[i].get(n); return null; };
  const inScope = f => { scopes.push(new Map()); const r = f(); scopes.pop(); return r; };
  const one = e => e.multi ? '(' + e.js + ')[0]' : e.js;
  const list = a => { if (!a.length) return '[]'; const l = a[a.length - 1]; const h = a.slice(0, -1).map(one); return l.multi ? (h.length ? '[' + h.join(',') + ',...' + l.js + ']' : l.js) : '[' + [...h, one(l)].join(',') + ']'; };
  const args = a => { if (!a.length) return ''; const l = a[a.length - 1]; return [...a.slice(0, -1).map(one), l.multi ? '...' + l.js : one(l)].join(','); };
  const at = () => JSON.stringify(name + ':' + cur().line);

  function body(self) {
    return inScope(() => { need('('); const ps = self ? [local('self')] : []; let va = false;
      while (!is(')')) { if (take('...')) { va = true; break; } ps.push(local(need('name').v)); if (!take(',')) break; }
      need(')'); scopes[scopes.length - 1].set('...', va ? 'va$' : null); if (va) ps.push('...va$');
      const b = block(); need('end'); return '((' + ps.join(',') + ')=>{' + b + 'return [];})'; });
  }
  function primary() {
    let e;
    if (is('name')) { const n = w[p++].v, l = find(n); e = l ? { js: l, assign: v => l + '=' + v + ';' } : { js: 'G.get(' + JSON.stringify(n) + ')', assign: v => 'G.set(' + JSON.stringify(n) + ',' + v + ');' }; }
    else if (take('(')) { const x = expr(0); need(')'); e = { js: '(' + one(x) + ')' }; }
    else fail('expression expected');
    for (;;) {
      const o = one(e);
      if (take('.')) { const k = JSON.stringify(need('name').v), a = at(); e = { js: 'ix(' + o + ',' + k + ',' + a + ')', assign: v => 'st(' + o + ',' + k + ',' + v + ',' + a + ');' }; }
      else if (take('[')) { const a = at(), k = one(expr(0)); need(']'); e = { js: 'ix(' + o + ',' + k + ',' + a + ')', assign: v => 'st(' + o + ',' + k + ',' + v + ',' + a + ');' }; }
      else if (take(':')) { const a = at(), k = JSON.stringify(need('name').v), r = callArgs(); e = { js: 'me(' + [o, k, a, ...(r ? [r] : [])].join(',') + ')', multi: true, call: true }; }
      else if (is('(') || is('str') || is('{')) { const a = at(), r = callArgs(); e = { js: 'fn(' + o + ',' + a + ')(' + r + ')', multi: true, call: true }; }
      else return e;
    }
  }
  function callArgs() {
    if (is('str')) return JSON.stringify(w[p++].v);
    if (is('{')) return one(tableOf());
    need('('); const a = is(')') ? [] : exprs(); need(')'); return args(a);
  }
  function tableOf() {
    need('{'); const out = []; let n = 0, tail = null;
    while (!is('}')) {
      tail = null;
      if (take('[')) { const k = one(expr(0)); need(']'); need('='); out.push('t.set(' + k + ',' + one(expr(0)) + ');'); }
      else if (is('name') && w[p + 1].t === '=') { const k = JSON.stringify(w[p].v); p += 2; out.push('t.set(' + k + ',' + one(expr(0)) + ');'); }
      else { const e = expr(0); n++; out.push('t.set(' + n + ',' + one(e) + ');'); if (e.multi) tail = [out.length - 1, n, e.js]; }
      if (!take(',') && !take(';')) break;
    }
    need('}'); if (tail) out[tail[0]] = tail[2] + '.forEach((v,i)=>t.set(' + tail[1] + '+i,v));';
    return { js: out.length ? '(()=>{const t=new T();' + out.join('') + 'return t;})()' : '(new T())' };
  }
  function simple() {
    const c = cur();
    if (c.t === 'num' || c.t === 'str') { p++; return { js: JSON.stringify(c.v) }; }
    if (take('nil')) return { js: 'undefined' }; if (take('true')) return { js: 'true' }; if (take('false')) return { js: 'false' };
    if (take('...')) { if (!find('...')) fail('... outside a function'); return { js: 'va$', multi: true }; }
    if (is('{')) return tableOf(); if (take('function')) return { js: body(false) };
    return primary();
  }
  function expr(min) {
    let l; const a = at();
    if (take('not')) l = { js: '(!tr(' + one(expr(UNARY)) + '))' }; else if (take('-')) l = { js: '(-nu(' + one(expr(UNARY)) + ',' + a + '))' };
    else if (take('#')) l = { js: 'len(' + one(expr(UNARY)) + ',' + a + ')' }; else l = simple();
    for (;;) {
      const o = cur().t, b = BIN[o]; if (!b || b <= min) return l; const at2 = at(); p++;
      const r = one(expr(RIGHT.has(o) ? b - 1 : b)), x = one(l);
      if (o === 'and') l = { js: '(tr(z=' + x + ')?' + r + ':z)' }; else if (o === 'or') l = { js: 'or(' + x + ',()=>' + r + ')' };
      else if (o === '==') l = { js: '(' + x + '===' + r + ')' }; else if (o === '~=') l = { js: '(' + x + '!==' + r + ')' };
      else if (o === '..') l = { js: 'cat(' + x + ',' + r + ',' + at2 + ')' };
      else if (b === 3) l = { js: 'cmp(' + x + ',' + r + ',' + at2 + ',' + JSON.stringify(o) + ')' };
      else if (o === '%') l = { js: 'mod(nu(' + x + ',' + at2 + '),nu(' + r + ',' + at2 + '))' }; else if (o === '^') l = { js: 'Math.pow(nu(' + x + ',' + at2 + '),nu(' + r + ',' + at2 + '))' };
      else l = { js: '(nu(' + x + ',' + at2 + ')' + o + 'nu(' + r + ',' + at2 + '))' };
      if (o === 'and') l.js = '((z)=>' + l.js + ')()';
    }
  }
  function exprs() { const a = [expr(0)]; while (take(',')) a.push(expr(0)); return a; }
  function block() { return inScope(() => { let s = ''; while (!['end', 'else', 'elseif', 'until', 'eof'].includes(cur().t)) { if (is('return')) { p++; const a = ['end', 'else', 'elseif', 'until', 'eof', ';'].includes(cur().t) ? [] : exprs(); take(';'); s += 'if(1)return ' + list(a) + ';'; break; } s += statement(); } return s; }); }
  function statement() {
    if (take(';')) return ''; if (take('break')) return 'break;'; if (is('goto') || is('::')) fail('goto is not covered');
    if (take('do')) { const b = block(); need('end'); return '{' + b + '}'; }
    if (take('while')) { const c = one(expr(0)); need('do'); const b = block(); need('end'); return 'while(tr(' + c + ')){' + b + '}'; }
    if (take('repeat')) return inScope(() => { let b = ''; while (!is('until')) b += statement(); need('until'); return 'for(;;){' + b + 'if(tr(' + one(expr(0)) + '))break;}'; });
    if (take('if')) { let s = 'if(tr(' + one(expr(0)) + ')){'; need('then'); s += block() + '}'; for (;;) { if (take('elseif')) { s += 'else if(tr(' + one(expr(0)) + ')){'; need('then'); s += block() + '}'; } else if (take('else')) { s += 'else{' + block() + '}'; need('end'); return s; } else { need('end'); return s; } } }
    if (take('for')) {
      const n = [need('name').v];
      if (take('=')) { const e = exprs(); need('do'); return inScope(() => { const v = local(n[0]), i = 'i$' + (++uid); const [a, b, c] = e.map(one); const s = `for(let ${i}=nu(${a}),e${i}=nu(${b}),s${i}=${c || 1};s${i}>0?${i}<=e${i}:${i}>=e${i};${i}+=s${i}){let ${v}=${i};` + block() + '}'; need('end'); return s; }); }
      while (take(',')) n.push(need('name').v); need('in'); const a = at(), e = list(exprs()); need('do');
      return inScope(() => { const v = n.map(local), k = ++uid; const s = `{const [f$${k},s$${k},c0$${k}]=${e};fn(f$${k},${a});let c$${k}=c0$${k};for(;;){let [${v.join(',')}]=f$${k}(s$${k},c$${k});if(${v[0]}===undefined)break;c$${k}=${v[0]};` + block() + '}}'; need('end'); return s; });
    }
    if (take('function')) { let e = need('name').v, self = false; const l = find(e); let o = l || 'G.get(' + JSON.stringify(e) + ')', set = l ? v => l + '=' + v + ';' : v => 'G.set(' + JSON.stringify(e) + ',' + v + ');'; while (is('.') || is(':')) { self = w[p++].t === ':'; const k = JSON.stringify(need('name').v), oo = o, a = at(); set = v => 'st(' + oo + ',' + k + ',' + v + ',' + a + ');'; o = 'ix(' + oo + ',' + k + ',' + a + ')'; } return set(body(self)); }
    if (take('local')) {
      if (take('function')) { const id = local(need('name').v); return 'let ' + id + ';' + id + '=' + body(false) + ';'; }
      const n = [need('name').v]; while (take(',')) n.push(need('name').v); const e = take('=') ? exprs() : []; if (n.length === 1 && e.length === 1) { const v = one(e[0]); return 'let ' + local(n[0]) + '=' + v + ';'; } const v = list(e); return 'let [' + n.map(local).join(',') + ']=' + v + ';';
    }
    const e = primary(); if (e.call && !is('=') && !is(',')) return e.js + ';';
    const l = [e]; while (take(',')) l.push(primary()); need('='); const r = exprs(); if (l.some(x => !x.assign)) fail('cannot assign');
    if (l.length === 1 && r.length === 1) return l[0].assign(one(r[0]));
    const k = 'r$' + (++uid); return '{const ' + k + '=' + list(r) + ';' + l.map((x, i) => x.assign(k + '[' + i + ']')).join('') + '}';
  }
  scopes[0].set('...', 'va$'); const b = block(); if (!is('eof')) fail('end of file expected');
  return b;
}

// ---------------------------------------------------------------- text patterns (lstrlib.c)
function match(s, si, pat, pi, cap) {
  const cls = (c, l) => { const k = l.toLowerCase(); let r; if (k === 'a') r = /[A-Za-z]/.test(c); else if (k === 'd') r = /\d/.test(c); else if (k === 's') r = /\s/.test(c); else if (k === 'w') r = /[A-Za-z0-9]/.test(c); else if (k === 'l') r = /[a-z]/.test(c); else if (k === 'u') r = /[A-Z]/.test(c); else if (k === 'p') r = /[!-\/:-@\[-`{-~]/.test(c); else if (k === 'x') r = /[0-9a-fA-F]/.test(c); else if (k === 'c') r = /[\x00-\x1f\x7f]/.test(c); else return l === c; return l !== k ? !r : r; };
  const end = i => { if (pat[i] === '%') return i + 2; if (pat[i] === '[') { let j = i + 1; if (pat[j] === '^') j++; do { if (j >= pat.length) throw new Error('bad pattern ' + pat); if (pat[j] === '%') j++; j++; } while (pat[j] !== ']'); return j + 1; } return i + 1; };
  const single = (c, i, e) => { if (c === undefined) return false; if (pat[i] === '.') return true; if (pat[i] === '%') return cls(c, pat[i + 1]); if (pat[i] === '[') { let j = i + 1, neg = false; if (pat[j] === '^') { neg = true; j++; } for (; j < e - 1; j++) { if (pat[j] === '%') { if (cls(c, pat[++j])) return !neg; } else if (pat[j + 1] === '-' && j + 2 < e - 1) { if (pat[j] <= c && c <= pat[j + 2]) return !neg; j += 2; } else if (pat[j] === c) return !neg; } return neg; } return pat[i] === c; };
  const go = (i, j) => {
    for (;;) {
      if (j >= pat.length) return i;
      if (pat[j] === '(') { const pos = pat[j + 1] === ')'; cap.push([i, pos ? -2 : -1]); const r = go(i, j + (pos ? 2 : 1)); if (r < 0) cap.pop(); return r; }
      if (pat[j] === ')') { let k = cap.length - 1; while (cap[k][1] !== -1) k--; cap[k][1] = i - cap[k][0]; const r = go(i, j + 1); if (r < 0) cap[k][1] = -1; return r; }
      if (pat[j] === '$' && j + 1 === pat.length) return i === s.length ? i : -1;
      const e = end(j), q = pat[e];
      if (q === '?') { if (single(s[i], j, e)) { const r = go(i + 1, e + 1); if (r >= 0) return r; } j = e + 1; continue; }
      if (q === '*' || q === '+') { let n = 0; while (single(s[i + n], j, e)) n++; for (; n >= (q === '+' ? 1 : 0); n--) { const r = go(i + n, e + 1); if (r >= 0) return r; } return -1; }
      if (q === '-') { for (;;) { const r = go(i, e + 1); if (r >= 0) return r; if (single(s[i], j, e)) i++; else return -1; } }
      if (!single(s[i], j, e)) return -1; i++; j = e;
    }
  };
  return go(si, pi);
}
const caps = (s, cap, a, b) => cap.length ? cap.map(c => c[1] === -2 ? c[0] + 1 : s.substr(c[0], c[1])) : [s.slice(a, b)];
function search(s, pat, init, wantPos) { const anchor = pat[0] === '^'; for (let i = init; i <= s.length; i++) { const cap = [], e = match(s, i, pat, anchor ? 1 : 0, cap); if (e >= 0) return wantPos ? [i + 1, e, ...(cap.length ? caps(s, cap) : [])] : caps(s, cap, i, e); if (anchor) break; } return [undefined]; }

// ---------------------------------------------------------------- one Lua world
const str = v => { if (v === undefined) return 'nil'; if (typeof v === 'number') return Number.isInteger(v) ? String(v) : v !== v ? 'nan' : v === Infinity ? 'inf' : v === -Infinity ? '-inf' : String(Number(v.toPrecision(14))); if (v instanceof Table) return 'table: 0x0'; if (typeof v === 'function') return 'function: 0x0'; return String(v); };
const type = v => v === undefined ? 'nil' : v instanceof Table ? 'table' : typeof v === 'object' ? 'userdata' : typeof v;
const cache = new Map();
function box(o) {
  const G = new Table(), modules = new Map(), rnd = o.random || Math.random;
  const err = (m, a) => { throw new Error((a || '?') + ': ' + m); };
  const tr = v => v !== undefined && v !== false, or = (a, f) => tr(a) ? a : f();
  const strings = new Table();
  const ix = (t, k, a) => { if (t instanceof Table) return t.get(k); if (typeof t === 'string') return strings.get(k); if (t && typeof t === 'object' && t.luaIndex) return t.luaIndex(k); return err('attempt to index a ' + type(t) + ' value with ' + str(k), a); };
  const st = (t, k, v, a) => { if (!(t instanceof Table)) err('attempt to index a ' + type(t) + ' value with ' + str(k), a); if (k === undefined) err('index is nil', a); t.set(k, v); };
  const fn = (f, a) => typeof f === 'function' ? f : err('attempt to call a ' + type(f) + ' value', a);
  const me = (t, k, a, ...r) => fn(ix(t, k, a), a + ' ' + k)(t, ...r);
  const nu = (v, a) => typeof v === 'number' ? v : typeof v === 'string' && v.trim() !== '' && !isNaN(v) ? Number(v) : err('arithmetic on a ' + type(v) + ' value', a);
  const len = (v, a) => typeof v === 'string' ? v.length : v instanceof Table ? v.length : err('length of a ' + type(v) + ' value', a);
  const cat = (x, y, a) => { if ((typeof x !== 'string' && typeof x !== 'number') || (typeof y !== 'string' && typeof y !== 'number')) err('attempt to join a ' + type(typeof x === 'string' || typeof x === 'number' ? y : x) + ' value', a); return str(x) + str(y); };
  const cmp = (x, y, a, op) => { if (typeof x !== typeof y || (typeof x !== 'number' && typeof x !== 'string')) err('attempt to compare ' + type(x) + ' with ' + type(y), a); return op === '<' ? x < y : op === '>' ? x > y : op === '<=' ? x <= y : x >= y; };
  const mod = (a, b) => a - Math.floor(a / b) * b;
  function run(text, name) {
    let f = cache.get(text);
    if (!f) { f = new Function('G', 'T', 'ix', 'st', 'fn', 'me', 'nu', 'len', 'cat', 'cmp', 'mod', 'tr', 'or', 'va$', '"use strict";' + compile(text, name) + 'return [];'); cache.set(text, f); }
    return f(G, Table, ix, st, fn, me, nu, len, cat, cmp, mod, tr, or, []);
  }
  const lib = (n, f) => { const t = new Table(); for (const k of Object.keys(f)) t.set(k, f[k]); G.set(n, t); return t; };
  const next = t => { const ks = t.keys(); let i = 0; return [() => { while (i < ks.length) { const k = ks[i++], v = t.raw(k); if (v !== undefined) return [k, v]; } return [undefined]; }, t, undefined]; };
  const globals = {
    print: (...a) => { o.print && o.print(a.map(str).join('\t')); return []; }, tostring: v => [str(v)], type: v => [type(v)],
    tonumber: (v, b) => { if (typeof v === 'number') return [v]; if (typeof v !== 'string' || v.trim() === '') return [undefined]; const n = b ? parseInt(v, b) : Number(v); return [isNaN(n) ? undefined : n]; },
    pairs: t => { if (!(t instanceof Table)) throw new Error('bad argument to pairs: ' + type(t)); return next(t); },
    ipairs: t => { if (!(t instanceof Table)) throw new Error('bad argument to ipairs: ' + type(t)); let i = 0; return [() => { const v = t.raw(++i); return v === undefined ? [undefined] : [i, v]; }, t, 0]; },
    next: t => { const k = t.keys()[0]; return k === undefined ? [undefined] : [k, t.raw(k)]; },
    pcall: (f, ...a) => { try { return [true, ...f(...a)]; } catch (e) { if (o.onCaught) o.onCaught(e); return [false, e.message]; } },
    error: m => { throw new Error(str(m)); }, assert: (v, m) => { if (!tr(v)) throw new Error(m === undefined ? 'assertion failed' : str(m)); return [v, m]; },
    setmetatable: (t, m) => { t.meta = m || null; return [t]; }, getmetatable: t => [t.meta || undefined], rawget: (t, k) => [t.raw(k)], unpack: t => t.arr.slice(), select: (n, ...a) => n === '#' ? [a.length] : a.slice(n - 1),
    require: n => { if (!modules.has(n)) { const r = run(o.readFile(n), n)[0]; modules.set(n, r === undefined ? true : r); } return [modules.get(n)]; },
  };
  for (const k of Object.keys(globals)) G.set(k, globals[k]); G.set('_G', G);
  lib('math', { floor: x => [Math.floor(x)], ceil: x => [Math.ceil(x)], abs: x => [Math.abs(x)], sqrt: x => [Math.sqrt(x)], max: (...a) => [Math.max(...a)], min: (...a) => [Math.min(...a)], huge: Infinity, pi: Math.PI, randomseed: () => [], random: (a, b) => { const r = rnd(); if (a === undefined) return [r]; if (b === undefined) { b = a; a = 1; } if (a > b) throw new Error('bad argument to random (interval is empty)'); return [a + Math.floor(r * (b - a + 1))]; } });
  lib('os', { time: () => [o.now ? o.now() : 0], clock: () => [o.now ? o.now() : 0], getenv: n => [o.getenv ? o.getenv(n) : undefined], date: () => ['01/01/40'] });
  lib('io', { open: (f, m) => { const t = o.open ? o.open(f, m) : undefined; if (t === undefined || t === null) return [undefined, f + ': No such file']; let at = 0; return [{ luaIndex: k => ({ seek: (s, w, d) => { at = (w === 'end' ? t.length : w === 'set' ? 0 : at) + (d || 0); return [at]; }, read: (s, q) => { if (q === '*l') { if (at >= t.length) return [undefined]; const e = t.indexOf('\n', at), r = t.slice(at, e < 0 ? t.length : e); at = e < 0 ? t.length : e + 1; return [r]; } const r = t.slice(at); at = t.length; return [r]; }, close: () => [true], lines: () => [() => { if (at >= t.length) return [undefined]; const e = t.indexOf('\n', at), r = t.slice(at, e < 0 ? t.length : e); at = e < 0 ? t.length : e + 1; return [r]; }] })[k] }]; } });
  lib('table', {
    insert: (t, a, v) => { if (v === undefined) t.set(t.length + 1, a); else { t.arr.splice(a - 1, 0, v); } return []; },
    remove: (t, i) => { if (!t.arr.length) return [undefined]; const v = t.arr.splice((i === undefined ? t.arr.length : i) - 1, 1)[0]; return [v]; },
    concat: (t, s, i, j) => [t.arr.slice((i || 1) - 1, j).map(str).join(s || '')],
    sort: (t, f) => { t.arr.sort((a, b) => f ? tr(f(a, b)[0]) ? -1 : tr(f(b, a)[0]) ? 1 : 0 : a < b ? -1 : a > b ? 1 : 0); return []; } });
  for (const [k, f] of Object.entries({
    len: s => [s.length], lower: s => [s.toLowerCase()], upper: s => [s.toUpperCase()], rep: (s, n) => [s.repeat(Math.max(0, n))], byte: (s, i) => [s.charCodeAt((i || 1) - 1)], char: (...a) => [String.fromCharCode(...a)],
    sub: (s, i, j) => { s = str(s); const n = s.length; i = i === undefined ? 1 : i; j = j === undefined ? -1 : j; if (i < 0) i = Math.max(n + i + 1, 1); if (i < 1) i = 1; if (j < 0) j = n + j + 1; return [i > j ? '' : s.slice(i - 1, j)]; },
    find: (s, pat, init, plain) => { s = str(s); init = init === undefined ? 0 : init < 0 ? Math.max(0, s.length + init) : init - 1; if (tr(plain)) { const i = s.indexOf(pat, init); return i < 0 ? [undefined] : [i + 1, i + pat.length]; } return search(s, pat, init, true); },
    match: (s, pat, init) => search(str(s), pat, (init || 1) - 1, false),
    gmatch: (s, pat) => { let i = 0; return [() => { for (; i <= s.length; i++) { const cap = [], e = match(s, i, pat, 0, cap); if (e >= 0) { const a = i; i = e === i ? i + 1 : e; return caps(s, cap, a, e); } } return [undefined]; }]; },
    gsub: (s, pat, r) => { let out = '', i = 0, n = 0; while (i <= s.length) { const cap = [], e = match(s, i, pat, 0, cap); if (e >= 0) { n++; const c = caps(s, cap, i, e); out += typeof r === 'function' ? str(r(...c)[0]) : str(r).replace(/%(\d|%)/g, (x, d) => d === '%' ? '%' : d === '0' ? s.slice(i, e) : c[d - 1]); if (e > i) { i = e; continue; } } out += s[i] || ''; i++; } return [out, n]; },
    format: (f, ...a) => { let i = 0; return [f.replace(/%([-+ 0#]*)(\d*)(?:\.(\d+))?([a-zA-Z%])/g, (x, fl, w, pr, c) => { if (c === '%') return '%'; const v = a[i++]; let r; if (c === 'd' || c === 'i') r = String(Math.trunc(Number(v))); else if (c === 'f') r = Number(v).toFixed(pr === undefined ? 6 : +pr); else if (c === 'g') r = str(Number(v)); else if (c === 'x') r = Number(v).toString(16); else if (c === 's') r = str(v).slice(0, pr === undefined ? undefined : +pr); else throw new Error('format ' + x); w = +w || 0; return fl.includes('-') ? r.padEnd(w) : r.padStart(w, fl.includes('0') ? '0' : ' '); })]; },
  })) strings.set(k, f);
  G.set('string', strings);
  return { G, run, call: (name, ...a) => fn(G.get(name), name)(...a) };
}
module.exports = { box, table, js, Table, compile };

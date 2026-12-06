// strip.js - RobZ Realism deploy: make a copy of the mod with whole comment LINES removed (job "deployscripts")
// =================================================================================================================
// Owner, 2026-12-05: "Write another script that strips all the comment lines fron all files and then does the same
// as above" (above = deploy to the mods folder of the game). This file is the stripping half; deploy-stripped.js
// calls it, then packs and deploys the stripped copy with lib.js. It can also run on its own (see Run).
//
// Safety
//   - The source tree is READ ONLY. Every output file goes to the destination folder, which must be a new or empty
//     folder outside the source. Files that are not stripped are hard links to the source (same bytes, no extra
//     disk space) or plain copies with --copy. A stripped file is always written as a NEW file, never through a link.
//   - Byte safe: files are read and written as latin1 buffers, so cp1251 / UTF-8 bytes, each line end (CRLF, LF)
//     and a UTF-8 BOM are kept exactly. Only whole lines are removed (with their own line end).
//
// What counts as a comment line
//   SDL text (engine lexer gem/io/eSDLParser.cpp, modweb sdl/lexer): a line that starts outside a string and whose
//     first byte that is not a space or TAB is ";" (the comment runs to CR/LF, so the whole line is comment).
//     ".lng" uses the same lexer (modweb localization/format: ";" comment, a string never spans lines).
//   Lua (.lua): a line that starts outside a long string or long comment and whose first non blank bytes are "--"
//     but NOT "--[[" / "--[==[" (a block comment start is always kept).
//   --trailing (SDL only, default off): also cut a ";" comment that follows data on a line, with the blanks before it.
//
// Checks on every stripped file (any failure = the file is copied UNSTRIPPED and listed in the report)
//   1. engine-rule lexer: the data stream with comments and blanks taken out is identical before and after
//      (strings compared byte for byte, "=" counts as blank as in the engine);
//   2. a second, independent tokenizer (ARSENAL tools/lib/sdl.js) gives the same tokens before and after (SDL only);
//   3. "{" and "}" outside strings and comments: same counts before and after;
//   4. the file still holds data (a file of nothing but comments is kept as it was);
//   5. a file with a string not closed on its line, a NUL byte or a UTF-16 BOM is not stripped at all.
//
// Run on its own   node strip.js <source mod folder> <new destination folder> [--trailing] [--copy]
// Used by          deploy-stripped.js (through lib.js)
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');

// ------------------------------------------------------------------------------------------------ file types
// Text types the engine reads with the SDL lexer (ARSENAL tools/lib/sdlset.js SDL_EXT, without the empty extension,
// plus .lng). Every other extension is copied untouched (binaries: .ply .anm .vol .dds .tga .wav .ogg .net .grs ...;
// text the engine does not parse as SDL: .txt .md .tsv .json .s .ini ...).
const SDL_TYPES = ['def', 'mdl', 'mtl', 'def1', 'inc', 'tex', 'ext', 'set', 'dl', 'reg', 'ammo', 'weapon', 'pattern', 'mine',
  'grenade', 'hand', 'fsm', 'fx', 'font', 'ps', 'mi', 'info', 'mod', 'ctm', 'etf', 'presets', 'accuracy', 'tpl', 'lng'];
const LUA_TYPES = ['lua'];
// paths never stripped (same exceptions as tools/lib/sdlset.js: shaders are HLSL, two map .info files are not SDL)
const NEVER = [/^resource\/shader\//i, /^resource\/map\/multi\/pattern\.info$/i, /^resource\/map\/multi\/ranked\.info$/i,
  /(^|\/)\.(git|svn)\//i];
// tool backup folders that are never part of the game copy (not copied into the staging tree at all)
const TOOL_BACKUP_DIRS = new Set(['.arsenal-undo', '.mapviz-backup']);

// kind of a file by its path below the mod folder (forward slashes): 'sdl' | 'lua' | null (copy untouched)
function kindOf(rel) {
  if (NEVER.some(r => r.test(rel))) return null;
  const base = rel.slice(rel.lastIndexOf('/') + 1), dot = base.lastIndexOf('.');
  const ext = dot < 0 ? '' : base.slice(dot + 1).toLowerCase();
  if (LUA_TYPES.includes(ext)) return 'lua';
  if (SDL_TYPES.includes(ext)) return 'sdl';
  // the engine loads any file under set/stuff as a stuff item (eStuffs.cpp LoadStuff): extension-less ones are SDL
  if (ext === '' && /^resource\/set\/stuff\//i.test(rel) && !/\/_settings\//i.test(rel)) return 'sdl';
  return null;
}
const extKey = rel => { const b = rel.slice(rel.lastIndexOf('/') + 1), d = b.lastIndexOf('.'); return d < 0 ? '(none)' : b.slice(d).toLowerCase(); };

// ------------------------------------------------------------------------------------------------ SDL lexer
// Engine rules: blanks = space TAB CR LF and "="; ";" comment to CR or LF; '"' string, backslash always takes the
// next byte (backslash + LF puts the LF in the string, so the next line starts inside the string); an unescaped CR or
// LF in a string, or the end of the file in one, is invalid. Returns the data stream (comments and blanks out, one
// space between pieces), the brace counts, which lines start outside a string, and whether the file is invalid.
function lexSdl(s) {
  const out = [], lineNormal = [true];
  let i = 0, sep = false, open = 0, close = 0, invalid = 0;
  const n = s.length;
  while (i < n) {
    const c = s.charCodeAt(i);
    if (c === 10) { lineNormal.push(true); sep = true; i++; continue; }
    if (c === 32 || c === 9 || c === 13 || c === 61) { sep = true; i++; continue; }
    if (c === 59) { while (i < n && s.charCodeAt(i) !== 10 && s.charCodeAt(i) !== 13) i++; sep = true; continue; }
    if (sep && out.length) out.push(' ');
    sep = false;
    if (c === 34) {
      let j = i + 1, closed = false;
      while (j < n) {
        const d = s.charCodeAt(j);
        if (d === 92) { if (s.charCodeAt(j + 1) === 10) lineNormal.push(false); j += 2; continue; }
        if (d === 34) { j++; closed = true; break; }
        if (d === 10 || d === 13) break;
        j++;
      }
      if (!closed) invalid++;
      out.push(s.slice(i, Math.min(j, n))); i = Math.min(j, n); continue;
    }
    if (c === 123) { open++; out.push('{'); i++; continue; }
    if (c === 125) { close++; out.push('}'); i++; continue; }
    let j = i + 1;
    while (j < n) {
      const d = s.charCodeAt(j);
      if (d === 10 || d === 32 || d === 9 || d === 13 || d === 61 || d === 59 || d === 34 || d === 123 || d === 125) break;
      j++;
    }
    out.push(s.slice(i, j)); i = j;
  }
  return { norm: out.join(''), open, close, lineNormal, invalid };
}

// ------------------------------------------------------------------------------------------------ Lua lexer
// Lua 5.x rules: blanks space TAB CR LF VT FF; "--" comment to the line end, or a long comment "--[=*[ ... ]=*]";
// strings '...' and "..." (backslash takes the next byte, an unescaped line end is invalid); long strings
// "[=*[ ... ]=*]". Returns the same shape as lexSdl (open / close count "{" "}" outside strings and comments).
function longOpen(s, i) {   // i at "[": level of a long bracket "[=*[" or -1
  let j = i + 1, lvl = 0;
  while (s.charCodeAt(j) === 61) { lvl++; j++; }
  return s.charCodeAt(j) === 91 ? lvl : -1;
}
function longEnd(s, from, lvl, lineNormal) {   // index after the matching "]=*]" (or the file end); marks lines inside
  const close = ']' + '='.repeat(lvl) + ']';
  let k = s.indexOf(close, from);
  const end = k < 0 ? s.length : k + close.length;
  for (let p = s.indexOf('\n', from); p >= 0 && p < end; p = s.indexOf('\n', p + 1)) lineNormal.push(false);
  return { end, closed: k >= 0 };
}
function lexLua(s) {
  const out = [], lineNormal = [true];
  let i = 0, sep = false, open = 0, close = 0, invalid = 0;
  const n = s.length;
  while (i < n) {
    const c = s.charCodeAt(i);
    if (c === 10) { lineNormal.push(true); sep = true; i++; continue; }
    if (c === 32 || c === 9 || c === 13 || c === 11 || c === 12) { sep = true; i++; continue; }
    if (c === 45 && s.charCodeAt(i + 1) === 45) {
      const lvl = s.charCodeAt(i + 2) === 91 ? longOpen(s, i + 2) : -1;
      if (lvl >= 0) { const r = longEnd(s, i + 4 + lvl, lvl, lineNormal); if (!r.closed) invalid++; i = r.end; }
      else while (i < n && s.charCodeAt(i) !== 10 && s.charCodeAt(i) !== 13) i++;
      sep = true; continue;
    }
    if (sep && out.length) out.push(' ');
    sep = false;
    if (c === 34 || c === 39) {
      let j = i + 1, closed = false;
      while (j < n) {
        const d = s.charCodeAt(j);
        if (d === 92) { if (s.charCodeAt(j + 1) === 10) lineNormal.push(false); j += 2; continue; }
        if (d === c) { j++; closed = true; break; }
        if (d === 10 || d === 13) break;
        j++;
      }
      if (!closed) invalid++;
      out.push(s.slice(i, Math.min(j, n))); i = Math.min(j, n); continue;
    }
    if (c === 91) {
      const lvl = longOpen(s, i);
      if (lvl >= 0) { const r = longEnd(s, i + 2 + lvl, lvl, lineNormal); if (!r.closed) invalid++; out.push(s.slice(i, r.end)); i = r.end; continue; }
    }
    if (c === 123) open++; else if (c === 125) close++;
    out.push(s[i]); i++;
  }
  return { norm: out.join(''), open, close, lineNormal, invalid };
}

// ------------------------------------------------------------------------------------------------ second check
// ARSENAL tools/lib/sdl.js tokenize (a separate implementation, line based): token kinds and values must match.
let sdlTok = null;
function setTools(toolsDir) { sdlTok = require(path.join(toolsDir, 'lib', 'sdl.js')).tokenize; }
function tokSig(s) {
  const toks = sdlTok(s.split('\n'), () => {});
  return toks.map(t => t.t + (t.v === undefined ? '' : '\u0001' + t.v)).join('\u0002');
}

// ------------------------------------------------------------------------------------------------ strip one file
// buf: file bytes. kind 'sdl' | 'lua'. opts.trailing (SDL only). Returns
//   { changed, out, lines, reason }  changed=false with a reason when the file is kept as it was.
function stripBuffer(buf, kind, opts = {}) {
  if (buf.includes(0)) return { changed: false, reason: 'NUL byte (binary)' };
  if ((buf[0] === 0xFF && buf[1] === 0xFE) || (buf[0] === 0xFE && buf[1] === 0xFF)) return { changed: false, reason: 'UTF-16 BOM' };
  const all = buf.toString('latin1');
  const bom = all.startsWith('\u00EF\u00BB\u00BF') ? all.slice(0, 3) : '';
  const s = all.slice(bom.length);
  const lex = kind === 'lua' ? lexLua : lexSdl;
  const before = lex(s);
  if (before.invalid) return { changed: false, reason: 'string or long bracket not closed' };
  if (!before.norm.length) return { changed: false, reason: 'no data, comments only' };
  // split into lines, each with its own line end (LF or CRLF; the last line may have none)
  const lines = [];
  for (let p = 0; p < s.length;) { const q = s.indexOf('\n', p); const e = q < 0 ? s.length : q + 1; lines.push(s.slice(p, e)); p = e; }
  // a licence or copyright notice in the comments: the whole file stays as it was (licence terms such as MIT ask for
  // the notice in every copy)
  if (lines.some((L, k) => before.lineNormal[k] === true && isCommentLine(L, kind) && NOTICE.test(L)))
    return { changed: false, reason: 'licence or copyright notice in its comments (kept whole)' };
  const keep = [];
  let removed = 0, trimmed = 0, credit = 0;
  for (let k = 0; k < lines.length; k++) {
    const L = lines[k], body = L.replace(/\r?\n$/, '');
    if (before.lineNormal[k] !== true || body.includes('\r')) { keep.push(L); continue; }
    if (isCommentLine(body, kind)) {
      // a ";SDL" marker on the first line stays (owner 2026-12-06: file starts must not change). The engine gives it no
      // meaning (eSDLReader.cpp PushDocument only looks for a byte order mark), but game tools write it; it costs 6 bytes.
      if (k === 0 && kind === 'sdl' && /^;\s*SDL\b/i.test(body)) { keep.push(L); continue; }
      if (CREDIT.test(body)) { keep.push(L); credit++; continue; }   // a line that credits a source stays
      removed++; continue;
    }
    if (opts.trailing && kind === 'sdl') {
      const cut = trailingCut(body);
      if (cut >= 0) { keep.push(body.slice(0, cut) + L.slice(body.length)); trimmed++; continue; }
    }
    keep.push(L);
  }
  if (!removed && !trimmed) return { changed: false, reason: 'no comment lines' };
  const s2 = keep.join('');
  const after = lex(s2);
  if (after.invalid || after.norm !== before.norm) return { changed: false, reason: 'CHECK FAILED: data stream differs', fail: true };
  if (after.open !== before.open || after.close !== before.close) return { changed: false, reason: 'CHECK FAILED: brace count differs', fail: true };
  if (kind === 'sdl' && sdlTok && tokSig(s2) !== tokSig(s)) return { changed: false, reason: 'CHECK FAILED: tools/lib/sdl tokens differ', fail: true };
  return { changed: true, out: Buffer.from(bom + s2, 'latin1'), lines: removed, trimmed, credit };
}
// whole-line comment (caller checks the line starts outside a string; a line with a lone CR is never one)
function isCommentLine(L, kind) {
  const body = L.replace(/\r?\n$/, '');
  if (body.includes('\r')) return false;
  const t = body.replace(/^[ \t]+/, '');
  return kind === 'lua' ? (t.startsWith('--') && !/^--\[=*\[/.test(t)) : t.startsWith(';');
}
// comment words that keep a notice: the whole file (licence / copyright) or the one line (credit / author / source)
const NOTICE = /licen[cs]e|copyright|\(c\)\s*\d{4}/i;
const CREDIT = /credit|author|courtesy|made by|thanks to/i;
// --trailing: index where a trailing ";" comment (after data on the line) starts, blanks before it included; -1 none.
// The line must start outside a string (checked by the caller) and every string on it must close on it.
function trailingCut(body) {
  let i = 0, data = -1;
  while (i < body.length) {
    const c = body.charCodeAt(i);
    if (c === 34) {
      let j = i + 1, closed = false;
      while (j < body.length) { const d = body.charCodeAt(j); if (d === 92) { j += 2; continue; } if (d === 34) { closed = true; j++; break; } j++; }
      if (!closed) return -1;
      data = j - 1; i = j; continue;
    }
    if (c === 59) { if (data < 0) return -1; let k = i; while (k > 0 && (body[k - 1] === ' ' || body[k - 1] === '\t')) k--; return k; }
    if (c !== 32 && c !== 9) data = i;
    i++;
  }
  return -1;
}

// ------------------------------------------------------------------------------------------------ whole tree
// stripTree(src, dst, { trailing, copy, toolsDir, log }) -> report
//   dst must not exist or be empty. Tool backup folders (.arsenal-undo, .mapviz-backup) are left out.
function stripTree(src, dst, o = {}) {
  setTools(o.toolsDir || 'C:/dev/as64/src/tools');
  src = path.resolve(src); dst = path.resolve(dst);
  const inside = (a, b) => { const r = path.relative(b, a); return !r.startsWith('..') && !path.isAbsolute(r); };
  if (inside(dst, src) || inside(src, dst)) throw new Error(`strip: destination ${dst} overlaps the source ${src}`);
  if (fs.existsSync(dst) && fs.readdirSync(dst).length) throw new Error(`strip: destination ${dst} is not empty`);
  fs.mkdirSync(dst, { recursive: true });
  const rep = { files: 0, linked: 0, copied: 0, stripped: 0, lines: 0, trimmed: 0, credit: 0, bytesBefore: 0, bytesAfter: 0,
    leftOut: 0, perExt: {}, kept: {}, failed: [], trailing: !!o.trailing };
  const ext = k => (rep.perExt[k] = rep.perExt[k] || { files: 0, touched: 0, lines: 0, before: 0, after: 0, kept: 0 });
  const place = (from, to) => {
    if (!o.copy) { try { fs.linkSync(from, to); rep.linked++; return; } catch { /* other volume: copy */ } }
    fs.copyFileSync(from, to); rep.copied++;
  };
  (function walk(dir, rel) {
    for (const e of fs.readdirSync(dir, { withFileTypes: true })) {
      const p = path.join(dir, e.name), r = rel ? rel + '/' + e.name : e.name;
      if (e.isDirectory()) {
        if (TOOL_BACKUP_DIRS.has(e.name.toLowerCase())) { rep.leftOut += countFiles(p); continue; }
        fs.mkdirSync(path.join(dst, r), { recursive: true }); walk(p, r); continue;
      }
      rep.files++;
      const to = path.join(dst, r), kind = kindOf(r);
      if (!kind) { place(p, to); continue; }
      const st = ext(extKey(r)), buf = fs.readFileSync(p);
      st.files++; st.before += buf.length; st.after += buf.length;
      const res = stripBuffer(buf, kind, o);
      if (!res.changed) {
        rep.kept[res.reason] = (rep.kept[res.reason] || 0) + 1;
        if (res.fail) { rep.failed.push(r + '  (' + res.reason + ')'); st.kept++; }
        place(p, to); continue;
      }
      fs.writeFileSync(to, res.out, { flag: 'wx' });   // wx: a new file only, never through an existing link
      rep.stripped++; rep.lines += res.lines; rep.trimmed += res.trimmed || 0; rep.credit += res.credit || 0;
      rep.bytesBefore += buf.length; rep.bytesAfter += res.out.length;
      st.touched++; st.lines += res.lines; st.after += res.out.length - buf.length;
    }
  })(src, '');
  return rep;
}
function countFiles(d) {
  let n = 0;
  for (const e of fs.readdirSync(d, { withFileTypes: true })) n += e.isDirectory() ? countFiles(path.join(d, e.name)) : 1;
  return n;
}

// report as text lines (also used by deploy-stripped.js)
function reportText(rep) {
  const L = [];
  L.push(`strip: ${rep.files} files, ${rep.stripped} stripped, ${rep.lines} comment lines removed` +
    (rep.trailing ? `, ${rep.trimmed} trailing comments cut` : '') +
    `, ${rep.bytesBefore - rep.bytesAfter} bytes saved, ${rep.credit} credit lines kept; ${rep.linked} hard links, ${rep.copied} copies; ` +
    `${rep.leftOut} tool backup files left out; ${rep.failed.length} check failures (kept unstripped)`);
  L.push('  ext            text files  stripped  lines removed   bytes before    bytes after   saved %  check fail');
  for (const [k, v] of Object.entries(rep.perExt).sort((a, b) => b[1].files - a[1].files)) {
    const pct = v.before ? ((v.before - v.after) * 100 / v.before).toFixed(1) : '0.0';
    L.push('  ' + k.padEnd(14) + String(v.files).padStart(11) + String(v.touched).padStart(10) + String(v.lines).padStart(15) +
      String(v.before).padStart(15) + String(v.after).padStart(15) + pct.padStart(10) + String(v.kept).padStart(12));
  }
  L.push('  files kept as they were, by reason:');
  for (const [k, v] of Object.entries(rep.kept).sort((a, b) => b[1] - a[1])) L.push('    ' + String(v).padStart(7) + '  ' + k);
  for (const f of rep.failed.slice(0, 50)) L.push('  CHECK FAILED, copied unstripped: ' + f);
  if (rep.failed.length > 50) L.push(`  ... ${rep.failed.length - 50} more (see the JSON report)`);
  return L;
}

module.exports = { stripTree, stripBuffer, kindOf, lexSdl, lexLua, reportText, setTools, TOOL_BACKUP_DIRS, SDL_TYPES, LUA_TYPES };

// ------------------------------------------------------------------------------------------------ command line
if (require.main === module) {
  const a = process.argv.slice(2), pos = a.filter((x, i) => !x.startsWith('--') && a[i - 1] !== '--tools');
  if (a.includes('--help') || pos.length !== 2) {
    console.log('usage: node strip.js <source mod folder> <new destination folder> [--trailing] [--copy] [--tools <dir>]');
    process.exit(a.includes('--help') ? 0 : 2);
  }
  const ti = a.indexOf('--tools'), toolsDir = ti >= 0 ? a[ti + 1] : (process.env.ROBZ_DEPLOY_TOOLS || 'C:/dev/as64/src/tools');
  const t0 = Date.now();
  const rep = stripTree(pos[0], pos[1], { trailing: a.includes('--trailing'), copy: a.includes('--copy'), toolsDir });
  for (const l of reportText(rep)) console.log(l);
  fs.writeFileSync(path.join(path.dirname(path.resolve(pos[1])), path.basename(pos[1]) + '.strip-report.json'), JSON.stringify(rep, null, 1));
  console.log(`strip: done in ${((Date.now() - t0) / 1000).toFixed(0)} s`);
  process.exit(rep.failed.length ? 1 : 0);
}

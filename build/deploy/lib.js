// lib.js - RobZ Realism deploy: shared pack + verify + swap path of deploy.js and deploy-stripped.js
// =================================================================================================================
// Owner, 2026-12-05: "Write a script that for the deployment to mods folder of the game from it current location.
// Write another script that strips all the comment lines fron all files and then does the same as above"
// (job "deployscripts", wave 23). Standing rule: deploy = the ARSENAL packer in --package mode from the loose tree,
// never loose files beside the paks.
//
// Steps of one run (both scripts; deploy-stripped.js first makes a stripped copy and packs that instead)
//   1. checks      paths do not overlap, the target is not locked (game running?), no half-done run left, disk space
//   2. pack        packer.js <mod> --package --out <staging>\pkg  (child process, ARSENAL tools, not changed here)
//   3. clean       tool backup folders the packer copies (.arsenal-undo, .mapviz-backup) are removed from the package
//   4. verify      7 role paks by name, mod.info present, every pak opens, every pak entry and every other file
//                  matches the source file list and sizes (minus what the packer leaves out by design), samples read
//   5. preview     prints what would be written (DEFAULT: stops here, the target is not touched)
//   6. write       (--write only) new files copied into the target under temporary names (*.deploy-new), then the
//                  old files renamed (*.deploy-old), the new ones renamed into place, the old ones moved to a dated
//                  backup folder OUTSIDE the game. Any failure before the end puts the old files back.
//
// Exit codes
//   0 done (preview or write)        1 pack or verify failed (target untouched)      2 bad arguments
//   3 target locked (game running?)   4 target not ready (missing, half-done run, unsafe path)
//   5 not enough disk space           6 swap failed, old copy put back and working
//   7 swap failed and the rollback did not finish: read the printed steps     8 deployed, backup move incomplete
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path'), cp = require('child_process');
const as64maps = require('./as64maps.js');

// ------------------------------------------------------------------------------------------------ defaults
const DEF = {
  src:     path.resolve(__dirname, '..', '..', 'robz realism mod 1.31.0'),       // the loose tree (read only)
  game:    'F:/SteamLibrary/steamapps/common/Men of War Assault Squad 2',
  tools:   process.env.ROBZ_DEPLOY_TOOLS || 'C:/dev/as64/src/tools',             // ARSENAL tools (packer, lib/pak)
  staging: 'E:/arsenal-tmp/robz-deploy',                                         // scratch, never the mod or game
  backup:  path.join(__dirname, 'backup'),                                       // dated backups, last 2 kept
};
const ROLES = ['entity', 'gamelogic', 'interface', 'map', 'music', 'sound', 'texture'];
const KEEP_BACKUPS = 2;
const MARGIN = 1024 ** 3;                                                        // 1 GB spare on every volume

// what the packer leaves out (mirrors tools/packer/packer.js: ROLE, JUNK_DIR, JUNK_FILE, TOOL_MARKER, PKG_SKIP).
// If the packer changes, the file-list check in verify() fails loudly instead of passing quietly.
const ROLE_OF = { set: 'gamelogic', properties: 'gamelogic', script: 'gamelogic', shader: 'gamelogic', entity: 'entity',
  map: 'map', interface: 'interface', texture: 'texture', sound: 'sound', music: 'music' };
const JUNK_DIR = new Set(['.git', '.svn', '.hg', '.vs', '.idea', '.vscode', '.claude']);
const JUNK_FILE = /^(\.gitignore|\.gitattributes|thumbs\.db|desktop\.ini|\.ds_store|.*\.(bak|swp|orig|rej)|.*~)$/i;
const TOOL_MARKER = /^\.(arsenal-made|as2-installed)$/i;
const PKG_SKIP = /^(upgrade\.md|goh-origin\.tsv\.bak|notes?([._ -].*)?|todo([._ -].*)?|.*\.(tmp|log))$/i;
const TOOL_BACKUP_DIRS = new Set(['.arsenal-undo', '.mapviz-backup']);      // copied by the packer; removed here
// Owner 2026-12-06: "leave out the root text files except .patch and 1.pat": author notes in the mod root that do
// not go into the deployed (public) copy. Names in lower case, mod root only. The packer copies them; clean() removes them.
const OWNER_LEAVE_OUT = new Set(['tings to do.txt', 'godny port notes.txt', 'random spall chances.txt',
  'ommited for git.txt', 'macros.md']);
const TEMP_NAME =/\.deploy-(new|old|lockcheck)$/i;

// ------------------------------------------------------------------------------------------------ small helpers
const say = (...a) => console.log(...a);
const gb = n => (n / 1024 ** 3).toFixed(2) + ' GB';
const mb = n => (n / 1024 ** 2).toFixed(1) + ' MB';
const secs = t => ((Date.now() - t) / 1000).toFixed(0) + ' s';
const fwd = p => p.split(path.sep).join('/');
const inside = (a, b) => { const r = path.relative(path.resolve(b), path.resolve(a)); return r === '' || (!r.startsWith('..') && !path.isAbsolute(r)); };
const freeOn = p => { let d = path.resolve(p); while (!fs.existsSync(d)) d = path.dirname(d); const s = fs.statfsSync(d); return s.bavail * s.bsize; };
const sameVolume = (a, b) => path.parse(path.resolve(a)).root.toLowerCase() === path.parse(path.resolve(b)).root.toLowerCase();
function stamp(d = new Date()) {
  const z = n => String(n).padStart(2, '0');
  return `${d.getFullYear()}-${z(d.getMonth() + 1)}-${z(d.getDate())}_${z(d.getHours())}${z(d.getMinutes())}${z(d.getSeconds())}`;
}
class Stop extends Error { constructor(code, msg) { super(msg); this.code = code; } }

// every file below dir: Map rel (forward slashes) -> size. skipDir(nameLower, rel) true = do not enter.
function listFiles(dir, skipDir = () => false) {
  const m = new Map();
  (function walk(d, rel) {
    for (const e of fs.readdirSync(d, { withFileTypes: true })) {
      const r = rel ? rel + '/' + e.name : e.name, p = path.join(d, e.name);
      if (e.isDirectory()) { if (!skipDir(e.name.toLowerCase(), r)) walk(p, r); continue; }
      m.set(r, fs.statSync(p).size);
    }
  })(dir, '');
  return m;
}

// ------------------------------------------------------------------------------------------------ arguments
function parseArgs(argv, stripped) {
  const o = { write: false, out: null, src: DEF.src, game: DEF.game, tools: DEF.tools, staging: DEF.staging,
    backup: DEF.backup, keepStaging: false, trailing: false, copy: false };
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i], val = () => { const v = argv[++i]; if (!v) throw new Stop(2, `${a} needs a value`); return v; };
    if (a === '--write') o.write = true;
    else if (a === '--out') o.out = val();
    else if (a === '--src') o.src = val();
    else if (a === '--game') o.game = val();
    else if (a === '--tools') o.tools = val();
    else if (a === '--staging') o.staging = val();
    else if (a === '--backup') o.backup = val();
    else if (a === '--keep-staging') o.keepStaging = true;
    else if (stripped && a === '--trailing') o.trailing = true;
    else if (stripped && a === '--copy') o.copy = true;
    else if (a === '--help' || a === '-h') o.help = true;
    else throw new Stop(2, `unknown argument ${a}`);
  }
  for (const k of ['src', 'game', 'tools', 'staging', 'backup']) o[k] = path.resolve(o[k]);
  if (o.out) o.out = path.resolve(o.out);
  return o;
}
function usage(name, stripped) {
  return [`usage: node ${name} [--write] [--out <mod folder>] [--backup <dir>] [--staging <dir>] [--keep-staging]` +
    (stripped ? ' [--trailing] [--copy]' : '') + ' [--src <loose mod folder>] [--game <AS2 folder>] [--tools <dir>]',
  '  default: preview = pack + verify in staging, print what would be written, the target is not touched',
  '  --write  replace the copy in the target (default target: <game>/mods/<source folder name>)',
  '  see README.md beside this script'].join('\n');
}

// ------------------------------------------------------------------------------------------------ 1. checks
function checkPaths(o) {
  const mods = path.join(o.game, 'mods');
  if (!fs.existsSync(path.join(o.src, 'mod.info'))) throw new Stop(4, `source has no mod.info: ${o.src}`);
  if (!fs.existsSync(path.join(o.tools, 'packer', 'packer.js'))) throw new Stop(4, `packer not found under ${o.tools}`);
  const target = o.out || path.join(mods, path.basename(o.src));
  if (!o.out && !fs.existsSync(path.join(target, 'mod.info')))
    throw new Stop(4, `game mod folder not found (no mod.info): ${target}; use --out for another folder`);
  for (const [a, b, what] of [[target, o.src, 'target is inside the source'], [o.src, target, 'source is inside the target'],
    [o.staging, o.src, 'staging is inside the source'], [o.staging, target, 'staging is inside the target'],
    [o.backup, target, 'backup is inside the target'], [o.backup, mods, 'backup is inside the game mods folder'],
    [o.staging, o.game, 'staging is inside the game folder']])
    if (inside(a, b)) throw new Stop(4, `unsafe paths: ${what} (${a})`);
  if (path.resolve(target) === path.resolve(mods) || path.resolve(target) === path.resolve(o.game))
    throw new Stop(4, `target must be a mod folder, not ${target}`);
  return target;
}
// half-done earlier run: temporary names left in the target
function checkLeftovers(target) {
  if (!fs.existsSync(target)) return;
  const left = [...listFiles(target).keys()].filter(r => TEMP_NAME.test(r));
  if (left.length) throw new Stop(4, `target holds ${left.length} file(s) of a half-done run (${left.slice(0, 3).join(', ')}); ` +
    'see README "If a run stopped half way" before deploying again');
}
// game running? harmless test only: preview opens each pak for writing and closes it at once; --write renames each pak
// to *.deploy-lockcheck and straight back. A file the game holds open fails both. Nothing is ever stopped.
function checkLock(target, write) {
  const res = path.join(target, 'resource');
  if (!fs.existsSync(res)) return 0;
  const paks = fs.readdirSync(res).filter(n => /\.pak$/i.test(n));
  for (const n of paks) {
    const p = path.join(res, n);
    try {
      if (write) { fs.renameSync(p, p + '.deploy-lockcheck'); fs.renameSync(p + '.deploy-lockcheck', p); }
      else fs.closeSync(fs.openSync(p, 'r+'));
    } catch (e) {
      if (write && fs.existsSync(p + '.deploy-lockcheck') && !fs.existsSync(p)) {
        try { fs.renameSync(p + '.deploy-lockcheck', p); } catch { /* reported below */ }
      }
      throw new Stop(3, `target pak is in use or locked (${n}: ${e.code || e.message}); is the game running? close it and run again`);
    }
  }
  return paks.length;
}
function needSpace(where, bytes, what) {
  const free = freeOn(where);
  if (free < bytes + MARGIN)
    throw new Stop(5, `not enough disk space for ${what} on ${path.parse(path.resolve(where)).root}: need ${gb(bytes + MARGIN)} ` +
      `(1 GB spare included), free ${gb(free)}`);
  return free;
}

// ------------------------------------------------------------------------------------------------ expected file set
// What the packer makes of a mod folder: pak entries by role and other (loose) package files, plus left out by reason.
function expected(modDir) {
  const packed = new Map(ROLES.map(r => [r, new Map()])), other = new Map(), loose = new Map(), maps = new Map(), out = {};
  let total = 0;
  const leave = (why, n = 1) => { out[why] = (out[why] || 0) + n; };
  (function walk(d, rel, inRes) {
    for (const e of fs.readdirSync(d, { withFileTypes: true }).sort((a, b) => (a.name < b.name ? -1 : 1))) {
      const r = rel ? rel + '/' + e.name : e.name, p = path.join(d, e.name), l = e.name.toLowerCase();
      if (e.isDirectory()) {
        if (TOOL_BACKUP_DIRS.has(l)) { const n = listFiles(p).size; total += n; leave('tool backup folder ' + e.name, n); continue; }
        if (JUNK_DIR.has(l)) { const n = listFiles(p).size; total += n; leave('editor / VCS folder ' + e.name, n); continue; }
        walk(p, r, inRes || (!rel && l === 'resource'));
        continue;
      }
      total++;
      const size = fs.statSync(p).size;
      if (TOOL_MARKER.test(e.name)) { leave('tool marker file'); continue; }
      if (JUNK_FILE.test(e.name)) { leave('editor junk file (.bak and the like)'); continue; }
      if (!rel && OWNER_LEAVE_OUT.has(l)) { leave('author notes in the mod root (owner 2026-12-06)'); continue; }
      if (!inRes) { if (PKG_SKIP.test(e.name)) { leave('author notes / logs (packer PKG_SKIP)'); continue; } (as64maps.isMap(r) ? maps : other).set(r, size); continue; }
      const under = r.slice('resource/'.length), parts = under.split('/');
      if (parts.length === 1 && /\.pak$/i.test(e.name)) { leave('own pak in resource/ (none expected)'); other.set(r, size); continue; }
      const role = parts.length > 1 ? ROLE_OF[parts[0].toLowerCase()] : null;
      if (!role) { loose.set(r, size); continue; }
      packed.get(role).set(under, size);
    }
  })(modDir, '', false);
  return { packed, other, loose, maps, leftOut: out, total };
}

// ------------------------------------------------------------------------------------------------ 2. pack
function pack(o, modDir, pkgOut, logFile) {
  const t = Date.now();
  const env = Object.assign({}, process.env, { TEMP: o.staging, TMP: o.staging, TMPDIR: o.staging });
  const r = cp.spawnSync(process.execPath, [path.join(o.tools, 'packer', 'packer.js'), modDir, '--package', '--out', pkgOut, '-q', '--summary'],
    { env, encoding: 'utf8', maxBuffer: 256 * 1024 * 1024 });
  fs.writeFileSync(logFile, (r.stdout || '') + (r.stderr || ''));
  if (r.error) throw new Stop(1, `packer did not start: ${r.error.message}`);
  const m = /by code: (\{.*\})/.exec(r.stdout || '');
  const codes = m ? JSON.parse(m[1]) : {};
  const bad = Object.keys(codes).filter(c => !/^WARN_/.test(c));
  if (r.status !== 0 || bad.length)
    throw new Stop(1, `packer failed (exit ${r.status}${bad.length ? ', ' + bad.join(' ') : ''}); log ${logFile}`);
  return { codes, time: secs(t) };
}

// ------------------------------------------------------------------------------------------------ 3. clean
function clean(pkgDir) {
  let n = 0;
  for (const d of TOOL_BACKUP_DIRS) {
    const p = path.join(pkgDir, d);
    if (fs.existsSync(p)) { n += listFiles(p).size; fs.rmSync(p, { recursive: true, force: true }); }
  }
  for (const e of fs.readdirSync(pkgDir, { withFileTypes: true }))
    if (e.isFile() && OWNER_LEAVE_OUT.has(e.name.toLowerCase())) { fs.rmSync(path.join(pkgDir, e.name)); n++; }
  return n;
}

// ------------------------------------------------------------------------------------------------ 4. verify
function verify(o, modDir, pkgDir) {
  const pak = require(path.join(o.tools, 'lib', 'pak.js'));
  const exp = expected(modDir), problems = [], paks = [];
  const got = listFiles(pkgDir);
  if (!got.has('mod.info')) problems.push('mod.info missing in the package');
  else if (fs.readFileSync(path.join(pkgDir, 'mod.info')).compare(fs.readFileSync(path.join(modDir, 'mod.info'))) !== 0)
    problems.push('mod.info in the package differs from the source');
  // resource/: exactly the 7 role paks, nothing loose
  const resFiles = [...got.keys()].filter(r => r.startsWith('resource/'));
  const pakNames = resFiles.filter(r => /^resource\/[^/]+\.pak$/i.test(r)).map(r => r.slice(9).toLowerCase()).sort();
  const want = ROLES.map(r => r + '.pak');
  if (pakNames.join() !== want.join()) problems.push(`paks are [${pakNames.join(' ')}], expected [${want.join(' ')}]`);
  // resource/video/ (menu video) has no pak role and is deployed loose on purpose (owner 2026-12-06)
  const LOOSE_OK = /^resource\/video\//i;
  const looseRes = resFiles.filter(r => !/^resource\/[^/]+\.pak$/i.test(r) && !LOOSE_OK.test(r));
  if (looseRes.length) problems.push(`${looseRes.length} loose file(s) under resource/ in the package, e.g. ${looseRes[0]}`);
  const expLoose = [...exp.loose.keys()].filter(r => !LOOSE_OK.test(r));
  if (expLoose.length) problems.push(`${expLoose.length} source file(s) under resource/ outside a role folder would stay loose, e.g. ${expLoose[0]}`);
  // every pak: opens, entry names and sizes equal the source files of its role, a few entries read and compared
  let entries = 0;
  for (const role of ROLES) {
    const file = path.join(pkgDir, 'resource', role + '.pak');
    if (!fs.existsSync(file)) continue;
    let ents, all;                             // pak.read needs the list as returned (it carries .file)
    try { all = pak.list(file); ents = all.filter(e => !e.name.endsWith('/')); }
    catch (e) { problems.push(`${role}.pak does not open: ${e.message}`); continue; }
    const want = exp.packed.get(role), seen = new Set();
    let miss = 0, size = 0;
    for (const e of ents) {
      const name = Buffer.from(e.name, 'latin1').toString('utf8');
      seen.add(name);
      if (!want.has(name)) { if (miss++ < 3) problems.push(`${role}.pak holds ${name}, not in the source`); continue; }
      if (want.get(name) !== e.size) problems.push(`${role}.pak ${name}: size ${e.size}, source ${want.get(name)}`);
    }
    for (const n of want.keys()) if (!seen.has(n)) { if (miss++ < 6) problems.push(`${role}.pak lacks ${n}`); }
    if (miss > 6) problems.push(`${role}.pak: ${miss} names differ in all`);
    for (const k of [0, ents.length >> 1, ents.length - 1]) {       // sample reads: first, middle, last entry
      const e = ents[k]; if (!e) continue;
      const name = Buffer.from(e.name, 'latin1').toString('utf8');
      if (!want.has(name)) continue;
      if (Buffer.compare(pak.read(all, e), fs.readFileSync(path.join(modDir, 'resource', name))) !== 0)
        problems.push(`${role}.pak ${name}: bytes differ from the source`);
    }
    size = fs.statSync(file).size;
    entries += ents.length;
    paks.push({ name: role + '.pak', entries: ents.length, size });
  }
  // other files (mod.info, root files, localization/): same list and sizes as the source
  const others = [...got.keys()].filter(r => !r.startsWith('resource/'));
  // the maps of AS64's High Command: as64maps.js has compared every file when it made the pak
  for (const r of others) if (!exp.other.has(r) && !(r === as64maps.PAK && exp.maps.size)) problems.push(`package holds ${r}, not expected`);
  if (exp.maps.size && !got.has(as64maps.PAK)) problems.push(`package ${as64maps.PAK}: missing`);
  for (const [r, s] of exp.other) if (got.get(r) !== s) problems.push(`package ${r}: ${got.has(r) ? 'size differs' : 'missing'}`);
  // counts add up
  const packedN = [...exp.packed.values()].reduce((s, m) => s + m.size, 0);
  const leftN = Object.values(exp.leftOut).reduce((s, n) => s + n, 0);
  if (packedN + exp.other.size + exp.loose.size + exp.maps.size + leftN !== exp.total) problems.push('internal: source count does not add up');
  if (entries !== packedN) problems.push(`pak entries ${entries}, expected ${packedN}`);
  return { problems, paks, entries, others: others.length, exp, packedN, leftN,
    pkgBytes: [...got.values()].reduce((s, n) => s + n, 0) };
}

// files below dir (tool backup and VCS folders aside) written or created at or after time t (ms)
function newerThan(dir, t) {
  const out = [];
  (function walk(d, rel) {
    for (const e of fs.readdirSync(d, { withFileTypes: true })) {
      const r = rel ? rel + '/' + e.name : e.name, p = path.join(d, e.name), l = e.name.toLowerCase();
      if (e.isDirectory()) { if (!TOOL_BACKUP_DIRS.has(l) && !JUNK_DIR.has(l)) walk(p, r); continue; }
      const st = fs.statSync(p);
      if (st.mtimeMs >= t || st.birthtimeMs >= t) out.push(r);
    }
  })(dir, '');
  return out;
}

// ------------------------------------------------------------------------------------------------ 5. plan
function planSwap(pkgDir, target) {
  const neu = listFiles(pkgDir), old = fs.existsSync(target) ? listFiles(target) : new Map();
  const replace = [...neu.keys()].filter(r => old.has(r)), add = [...neu.keys()].filter(r => !old.has(r));
  const stale = [...old.keys()].filter(r => !neu.has(r));
  return { neu, old, replace, add, stale, newBytes: [...neu.values()].reduce((s, n) => s + n, 0),
    oldBytes: [...old.values()].reduce((s, n) => s + n, 0) };
}
function printPlan(p, target, backupDir) {
  const top = list => { const m = {}; for (const r of list) { const k = r.includes('/') ? r.slice(0, r.indexOf('/')) + '/' : r; m[k] = (m[k] || 0) + 1; } return m; };
  say(`  target ${fwd(target)}: ${p.old.size} file(s) now (${gb(p.oldBytes)}), ${p.neu.size} file(s) after (${gb(p.newBytes)})`);
  for (const r of [...p.neu.keys()].filter(r => /^resource\/[^/]+\.pak$/i.test(r)))
    say(`    write  ${r.padEnd(26)} ${gb(p.neu.get(r)).padStart(10)}${p.old.has(r) ? '   (replaces ' + gb(p.old.get(r)) + ')' : '   (new)'}`);
  const rest = [...p.neu.keys()].filter(r => !r.startsWith('resource/'));
  say(`    write  ${rest.length} other file(s) by folder: ${JSON.stringify(top(rest))}`);
  say(`    ${p.replace.length} replaced, ${p.add.length} added, ${p.stale.length} not in the new copy (moved to the backup)`);
  for (const r of p.stale.slice(0, 15)) say(`      old only: ${r}`);
  if (p.stale.length > 15) say(`      ... ${p.stale.length - 15} more`);
  say(`    backup of the ${p.old.size} old file(s) -> ${fwd(backupDir)}`);
}

// ------------------------------------------------------------------------------------------------ 6. write
function moveFile(from, to) {
  fs.mkdirSync(path.dirname(to), { recursive: true });
  try { fs.renameSync(from, to); } catch (e) {
    if (e.code !== 'EXDEV') throw e;
    fs.copyFileSync(from, to);
    if (fs.statSync(to).size !== fs.statSync(from).size) throw new Error(`copy of ${from} is short`);
    fs.unlinkSync(from);
  }
}
function removeEmptyDirs(dir, keepRoot) {
  for (const e of fs.readdirSync(dir, { withFileTypes: true })) if (e.isDirectory()) removeEmptyDirs(path.join(dir, e.name), false);
  if (!keepRoot && !fs.readdirSync(dir).length) fs.rmdirSync(dir);
}
function swap(p, pkgDir, target, backupDir) {
  fs.mkdirSync(target, { recursive: true });
  // phase 1: new files beside the old ones under temporary names (old copy still complete and working)
  const placed = [];
  try {
    for (const r of p.neu.keys()) {
      const to = path.join(target, r + '.deploy-new');
      fs.mkdirSync(path.dirname(to), { recursive: true });
      fs.copyFileSync(path.join(pkgDir, r), to); placed.push(to);
      if (fs.statSync(to).size !== p.neu.get(r)) throw new Error(`copy of ${r} is short`);
    }
  } catch (e) {
    for (const f of placed) { try { fs.unlinkSync(f); } catch { /* listed below */ } }
    throw new Stop(6, `copy into the target failed (${e.message}); temporary files removed, old copy untouched`);
  }
  // phase 2: renames only (fast, same folder): old -> *.deploy-old, *.deploy-new -> name. Journal for rollback.
  const done = [];
  try {
    for (const r of p.old.keys()) { const f = path.join(target, r); fs.renameSync(f, f + '.deploy-old'); done.push(['old', f]); }
    for (const r of p.neu.keys()) { const f = path.join(target, r); fs.renameSync(f + '.deploy-new', f); done.push(['new', f]); }
  } catch (e) {
    const stuck = [];
    for (const [k, f] of done.reverse()) {
      try { if (k === 'new') fs.renameSync(f, f + '.deploy-new'); else fs.renameSync(f + '.deploy-old', f); } catch { stuck.push(f); }
    }
    for (const r of p.neu.keys()) { const f = path.join(target, r + '.deploy-new'); try { if (fs.existsSync(f)) fs.unlinkSync(f); } catch { stuck.push(f); } }
    if (stuck.length) throw new Stop(7, `swap failed (${e.message}) and ${stuck.length} file(s) could not be put back: ` +
      `${stuck.slice(0, 5).join(', ')}. By hand: in ${target} rename every *.deploy-old back to its name, delete every *.deploy-new`);
    throw new Stop(6, `swap failed (${e.message}); old copy put back and working`);
  }
  // phase 3: old files to the backup folder (outside the game), then empty folders removed
  let moved = 0;
  const left = [];
  if (p.old.size) {
    fs.mkdirSync(backupDir, { recursive: true });
    fs.writeFileSync(path.join(backupDir, 'DEPLOY-BACKUP.txt'), [
      'RobZ Realism deploy backup (build/deploy, job deployscripts)',
      `made      ${new Date().toISOString()}`,
      `target    ${fwd(target)}`,
      `files     ${p.old.size} (${gb(p.oldBytes)}), the whole mod folder as it was before this deploy`,
      'go back   close the game, move everything out of the target mod folder, copy every file of this folder',
      '          except DEPLOY-BACKUP.txt into it (keep the folder layout). See README.md "Going back".', ''].join('\r\n'));
    for (const r of p.old.keys()) {
      try { moveFile(path.join(target, r + '.deploy-old'), path.join(backupDir, r)); moved++; } catch (e) { left.push(r + '.deploy-old'); }
    }
  }
  try { removeEmptyDirs(target, true); } catch { /* an empty folder left is harmless */ }
  return { moved, left };
}
// keep only the newest KEEP_BACKUPS dated backup folders (only folders this script made: name pattern + marker file)
function rotateBackups(root) {
  if (!fs.existsSync(root)) return [];
  const mine = fs.readdirSync(root).filter(n => /^\d{4}-\d\d-\d\d_\d{6}$/.test(n) && fs.existsSync(path.join(root, n, 'DEPLOY-BACKUP.txt'))).sort();
  const drop = mine.slice(0, Math.max(0, mine.length - KEEP_BACKUPS));
  for (const n of drop) fs.rmSync(path.join(root, n), { recursive: true, force: true });
  return drop;
}

// ------------------------------------------------------------------------------------------------ main
// run({ name, stripped, prepare }) - prepare(o, stageDir) -> modDir to pack (deploy-stripped.js makes the copy there)
function run({ name, stripped = false, prepare = null }) {
  const t0 = Date.now(), runId = stamp();
  let o, stageDir = null, ok = false;
  const mode = () => (o && o.write ? 'DEPLOY' : 'PREVIEW') + (stripped ? ' (stripped)' : '');
  try {
    o = parseArgs(process.argv.slice(2), stripped);
    if (o.help) { say(usage(name, stripped)); return 0; }
    say(`${name}: ${o.write ? 'WRITE run' : 'preview run (nothing is written to the target; add --write to deploy)'}`);
    // 1. checks
    const target = checkPaths(o);
    say(`  source  ${fwd(o.src)}\n  target  ${fwd(target)}${o.out ? '  (--out)' : '  (game mod folder)'}`);
    // 2026-12-22 alert AS64TWIN: a root file was changed without its as64/ copy, or an AS64+ key is in a root file
    const tw = cp.spawnSync(process.execPath, [path.join(__dirname, '..', 'as64twin', 'as64twin.js'), '--check', '--full', '--src', o.src], { encoding: 'utf8' });
    if (tw.status !== 0) throw new Stop(1, 'AS64TWIN: root files and as64 copies do not agree; run node build/as64twin/as64twin.js --sync --write\n' + (tw.stdout || '') + (tw.stderr || ''));
    // 2027-01-01 alert AS64-LISTS: a (mod ...) or (include ...) in a list of set/as64; AS64 refuses the whole file (1.31.8 had no Dig in)
    const al = cp.spawnSync('python', [path.join(__dirname, '..', '..', 'tests', 'check_as64_lists.py'), o.src], { encoding: 'utf8' });
    if (al.error) say('  WARNING AS64-LISTS: not checked, python did not start');
    else if (al.status !== 0) throw new Stop(1, 'AS64-LISTS: take the control list out\n' + (al.stdout || '') + (al.stderr || ''));
    // 2026-12-24 alert SCRIPT-NUMBERS: script lines moved, running timers of older saves are lost once (N-932). A warning only: a repair may need it
    const sn = cp.spawnSync('python', [path.join(__dirname, '..', '..', 'tests', 'check_script_numbers.py'), o.src], { encoding: 'utf8' });
    if (sn.error || sn.status !== 0) say('  WARNING SCRIPT-NUMBERS: ' + (sn.error ? 'not checked, python did not start' : ((sn.stdout || '') + (sn.stderr || '')).trim().replace(/\n/g, '\n    ')));
    checkLeftovers(target);
    const locked = checkLock(target, o.write);
    say(`  lock check: ${locked} pak(s) in the target, none in use`);
    const srcBytes = [...listFiles(o.src, l => TOOL_BACKUP_DIRS.has(l)).values()].reduce((s, n) => s + n, 0);
    const free = needSpace(o.staging, srcBytes, 'the staging package');
    say(`  disk: staging needs about ${gb(srcBytes)}, ${gb(free)} free on ${path.parse(o.staging).root}`);
    stageDir = path.join(o.staging, runId + (stripped ? '-stripped' : '-plain'));
    fs.mkdirSync(stageDir, { recursive: true });
    // stripped copy (deploy-stripped.js)
    let modDir = o.src;
    if (prepare) modDir = prepare(o, stageDir);
    // 2. pack
    say('  pack: packer --package (several minutes for the whole mod) ...');
    const packStart = Date.now();
    const pk = pack(o, modDir, path.join(stageDir, 'pkg'), path.join(stageDir, 'packer.log'));
    say(`  pack: done in ${pk.time}; packer warnings ${JSON.stringify(pk.codes)}`);
    const pkgDir = path.join(stageDir, 'pkg', path.basename(modDir));
    // 3. clean
    const cleaned = clean(pkgDir);
    const maps = as64maps.packMaps(pkgDir);
    if (maps.files) say(`  as64 maps: ${maps.files} file(s), ${gb(maps.raw)} -> ${as64maps.PAK} ${gb(maps.size)}`);
    if (cleaned) say(`  clean: ${cleaned} tool backup file(s) the packer copied were removed from the package`);
    // 4. verify
    const tv = Date.now(), v = verify(o, modDir, pkgDir);
    say(`  verify (${secs(tv)}): ${v.paks.length} paks, ${v.entries} entries, ${v.others} other file(s); source ${v.exp.total} files = ` +
      `${v.packedN} packed + ${v.exp.other.size} other + ${v.leftN} left out by design`);
    for (const pk2 of v.paks) say(`    ${pk2.name.padEnd(16)} ${String(pk2.entries).padStart(7)} entries ${gb(pk2.size).padStart(10)}`);
    for (const [k, n] of Object.entries(v.exp.leftOut)) say(`    left out: ${String(n).padStart(6)}  ${k}`);
    if (v.problems.length) {
      for (const p of v.problems.slice(0, 40)) say('    PROBLEM ' + p);
      // the loose tree is live: another job or editor may have written to it while the packer ran
      const changed = newerThan(modDir, packStart);
      if (changed.length) say(`    NOTE ${changed.length} source file(s) changed after the pack started, e.g. ${changed.slice(0, 3).join(', ')}: ` +
        'the tree was being edited during the run; run again when nothing writes to it');
      throw new Stop(1, `verify failed: ${v.problems.length} problem(s); target untouched`);
    }
    // 5. preview
    const backupDir = path.join(o.backup, runId);
    const plan = planSwap(pkgDir, target);
    printPlan(plan, target, backupDir);
    let summary;
    if (!o.write) {
      summary = `${mode()} OK: ${v.paks.length} paks, ${v.entries} entries, ${v.others} other files, ${gb(v.pkgBytes)}; ` +
        `would replace ${plan.old.size} file(s) in ${fwd(target)}; ${secs(t0)}`;
    } else {
      // 6. write
      needSpace(target, plan.newBytes, 'the new copy beside the old one in the target');
      if (!sameVolume(target, o.backup)) needSpace(o.backup, plan.oldBytes, 'the backup');
      checkLock(target, true);
      const tw = Date.now(), sw = swap(plan, pkgDir, target, backupDir);
      const dropped = rotateBackups(o.backup);
      say(`  write: done in ${secs(tw)}; ${sw.moved} old file(s) in the backup${dropped.length ? ', older backups removed: ' + dropped.join(' ') : ''}`);
      if (sw.left.length) {
        say(`  WARNING ${sw.left.length} old file(s) could not be moved to the backup and are still in the target:`);
        for (const r of sw.left.slice(0, 20)) say('    ' + r);
        say(`  SUMMARY ${mode()} DONE WITH WARNINGS: new copy in place; move the *.deploy-old files out of ${fwd(target)} by hand`);
        ok = true; return 8;
      }
      summary = `${mode()} OK: ${v.paks.length} paks, ${v.entries} entries, ${v.others} other files, ${gb(v.pkgBytes)} in ` +
        `${fwd(target)}; backup ${p2(plan.old.size, backupDir)}; ${secs(t0)}`;
    }
    ok = true;
    say('  SUMMARY ' + summary);
    return 0;
  } catch (e) {
    const code = e instanceof Stop ? e.code : 1;
    say(`  SUMMARY ${o ? mode() : name} FAILED (exit ${code}): ${e instanceof Stop ? e.message : e.stack}`);
    if (code === 2) say(usage(name, stripped));
    return code;
  } finally {
    if (stageDir && fs.existsSync(stageDir)) {
      if (ok && !o.keepStaging) { fs.rmSync(stageDir, { recursive: true, force: true }); }
      else say(`  staging kept: ${fwd(stageDir)}${ok ? '' : ' (look at packer.log there)'}`);
    }
  }
}
const p2 = (n, dir) => (n ? fwd(dir) : 'none (target was empty)');

module.exports = { run, DEF, ROLES, expected, verify, listFiles, stamp, Stop, gb, mb, secs, fwd };

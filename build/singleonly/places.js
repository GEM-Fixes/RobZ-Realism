// places.js - crew place names of a def ({placer {place "x"}}, macros expanded by the entity index parser)
// (RobZ Realism, 2026-12-05, job spvehicles). Use: require('./places').places('resource/entity/...def') -> [names]
'use strict';
const L = require('./lib');
const ix = require(L.TOOLS + 'entityindex/index');
let src = null;
function places(key, depth = 0) {
  if (!src) src = ix.openSource({ gameDir: L.GAME, modDirs: [L.MOD], exe: 'as64' });
  const p = ix.parseKey(src, key); if (!p) return null;
  const out = new Set();
  (function w(b, inP) {
    for (const c of ix.kidsOf(b)) {
      if (c.disabled) continue;
      const n = (ix.nameOf(c) || '').toLowerCase();
      if (inP && n === 'place') { const s = ix.str0(c); if (s) out.add(s.toLowerCase()); }
      w(c, inP || n === 'placer');
    }
  })(p.tree, false);
  // crew places can sit in an {extension "crew.ext"} file (pg1, ju-52): read those too
  const t = String(L.read(key) || '').replace(/;.*$/gm, '');
  for (const x of t.matchAll(/\{\s*extension\s+"([^"]+\.ext)"/gi)) {
    const k = x[1][0] === '/' ? 'resource' + x[1].toLowerCase() : key.replace(/[^/]+$/, '') + x[1].toLowerCase();
    if (depth < 4 && k !== key) for (const s of places(k, depth + 1) || []) out.add(s);
  }
  return [...out];
}
module.exports = { places };
if (require.main === module) for (const k of process.argv.slice(2)) console.log(k, places(k));

// ============================================================================================================
// fbuild.js: write the F-long blast rework into the RobZ blast test range sub-mod (blast build 2026-11-30)
//   node fbuild.js            -> writes inside E:\RobZ Realism\robz blast test range\resource only:
//     properties/robz/weapon.inc            RobZ copy + the strong-only define copies (name_f...)
//     set/interaction_entity/human.inc      RobZ copy + W2 define + dispatcher change + blast_f handlers
//                                           (replaces the canister_test.js copy: the G1 bands are not in it)
//     set/stuff/...                         every converted round (fscope.js), RobZ copy + ladder first
//   and fbuild-out.tsv / fbuild-left.tsv beside this script. RobZ itself is only read.
//   Manifest (2026-11-30, RobZ ammo renames of plan 50): <sub-mod>/build/blast_f/fbuild-manifest.txt lists the ammo
//   files this script wrote. Each run first deletes the sub-mod copies named in the manifest whose RobZ source is
//   gone or is no longer converted (only files in the manifest, never anything else), then writes the current set
//   and a new manifest. First run without a manifest: the manifest is seeded from fbuild-out.tsv of the last run.
//   20-30 mm core: fcore.js (owner 2026-11-30: "Give 20mm itd own sure kill zone based on those around it").
//   Run fcheck.js after it. Not run in the game [T].
// ============================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const S = require('./fscope.js'), T = require('./ftrans.js'), H = require('./fhandler.js'), F = require('./flib.js');

const SUB = process.env.BLASTF_OUT || 'E:/RobZ Realism/robz blast test range/resource';
const rdLF = p => fs.readFileSync(p, 'latin1').replace(/\r\n/g, '\n');
function wr(rel, text) {
  const p = path.join(SUB, rel);
  fs.mkdirSync(path.dirname(p), { recursive: true });
  fs.writeFileSync(p, Buffer.from(text.replace(/\r\n/g, '\n').replace(/\n/g, '\r\n'), 'latin1'));
  return p;
}

const MANIFEST = path.join(SUB, '..', 'build', 'blast_f', 'fbuild-manifest.txt');
function readManifest() {
  if (fs.existsSync(MANIFEST)) return fs.readFileSync(MANIFEST, 'utf8').split(/\r?\n/).filter(l => l && !l.startsWith('#'));
  const tsv = path.join(__dirname, 'fbuild-out.tsv');
  if (!fs.existsSync(tsv)) return [];
  return fs.readFileSync(tsv, 'utf8').split(/\r?\n/).slice(1).map(l => l.split('\t')[0]).filter(Boolean);
}
// delete stale copies named in the manifest (and only those); returns the list removed
function prune(keep) {
  const gone = [];
  for (const rel of readManifest()) {
    if (!/^set\/stuff\//.test(rel) || rel.includes('..')) continue;
    const src = path.join(S.ROBZ, rel), dst = path.join(SUB, rel);
    const why = !fs.existsSync(src) ? 'RobZ source gone' : !keep.has(rel) ? 'no longer converted' : null;
    if (why && fs.existsSync(dst)) { fs.unlinkSync(dst); gone.push(rel + '  (' + why + ')'); }
  }
  return gone;
}

function build() {
  const s = S.scope(), rows = [], defs = new Map(), written = [];
  const removed = prune(new Set(s.conv.map(it => it.rel.replace(/^resource\//, ''))));
  for (const g of removed) console.log('removed stale copy: ' + g);
  for (const it of s.conv) {
    const r = T.convert(it);
    for (const d of r.defs) defs.set(d.cp.name, d.cp);
    const rel = it.rel.replace(/^resource\//, '');
    written.push(wr(rel, r.text));
    rows.push({ rel, kind: r.kind, fam: it.fam.row.id, famName: it.fam.row.name, note: it.note, R: it.R, L: r.L, c20: it.core20 });
  }
  fs.mkdirSync(path.dirname(MANIFEST), { recursive: true });
  fs.writeFileSync(MANIFEST, '# ammo files written by fbuild.js into the sub-mod (' + T.D + '); fbuild.js prunes only these\n' +
    rows.map(x => x.rel).sort().join('\n') + '\n');
  // weapon.inc: RobZ copy + define copies
  const wi = rdLF(S.ROBZ + '/properties/robz/weapon.inc');
  const add = `\n; ==== F-long blast rework (${T.D}), ${T.OWN_BEGIN} ====\n` +
    `; Strong-only copies of the blast presets for the rounds that carry the F ladder. The originals above and in the\n` +
    `; .presets files stay as they are (rounds not on the ladder still use them). Every folder whose .presets includes\n` +
    `; this file sees them: set/stuff/shell, reactive, reactive/mortar81, mortar107, mortar120, bazooka.\n\n` +
    [...defs.values()].sort((a, b) => a.name.localeCompare(b.name)).map(d => d.text).join('\n');
  written.push(wr('properties/robz/weapon.inc', '; TEST COPY of RobZ properties/robz/weapon.inc + the F-long define copies (blast test range, ' + T.D + ')\n' + wi + add));
  // human.inc
  const hi = rdLF(S.ROBZ + '/set/interaction_entity/human.inc');
  written.push(wr('set/interaction_entity/human.inc', '; TEST COPY of RobZ set/interaction_entity/human.inc + the F-long handler (blast test range, ' + T.D + ')\n' + H.patchHuman(hi)));
  // reports
  const tsv = ['rel\tkind\tfamily\tnote\tT\tR\tc\trz\tr1_law\tk\tkill_want\tkill_got\tmax_dP\tring50\tring10\tkill_today\tkill_real\tcore20']
    .concat(rows.map(x => [x.rel, x.kind, x.fam, x.note, x.L.T.toFixed(2), x.R.toFixed(2), x.L.c.toFixed(2), x.L.rz.toFixed(2),
      x.L.law.r1.toFixed(2), (x.L.law.k || 1).toFixed(2), x.L.want.toFixed(1), x.L.got.toFixed(1), x.L.dP.toFixed(3),
      x.L.ringP(0.5).toFixed(1), x.L.ringP(0.1).toFixed(1), x.L.today.toFixed(2), x.L.real.toFixed(2),
      x.c20 ? `${x.c20.by}, fit ${x.c20.raw.toFixed(2)}, cap ${x.c20.cap.toFixed(2)}, no-core rz ${x.L.rzNoCore.toFixed(2)}, no-core kill ${x.L.gotNoCore.toFixed(2)}` : ''].join('\t')));
  fs.writeFileSync(path.join(__dirname, 'fbuild-out.tsv'), tsv.join('\n') + '\n');
  const left = ['rel\treason\thas_flat_0.1'].concat(s.left.map(x => [x.rel, x.reason, x.hasFlat ? 'yes' : ''].join('\t')));
  fs.writeFileSync(path.join(__dirname, 'fbuild-left.tsv'), left.join('\n') + '\n');
  console.log(`converted ${rows.length} rounds (${rows.filter(x => x.kind === 'preset').length} preset, ` +
    `${rows.filter(x => x.kind === 'literal').length} literal, ${rows.filter(x => x.kind === 'pattern').length} pattern); ` +
    `${defs.size} define copies; left on today ${s.left.length}; files written ${written.length}; stale copies removed ${removed.length}`);
  return { rows, defs, left: s.left, written, removed };
}
if (require.main === module) build();
module.exports = { build };

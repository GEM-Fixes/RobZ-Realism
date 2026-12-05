// deploy-stripped.js - RobZ Realism: strip comment lines into a copy, then pack and deploy it (job "deployscripts")
// =================================================================================================================
// Owner, 2026-12-05: "Write another script that strips all the comment lines fron all files and then does the same
// as above" (above = deploy.js).
//
// What it does
//   1. strip    strip.js makes a stripped COPY of the loose tree in the staging folder (E:\arsenal-tmp\robz-deploy\
//               <date>-stripped\src\robz realism mod 1.31.0). The source tree is never changed. Unchanged files are
//               hard links (same volume, no extra space; --copy makes real copies). Every stripped file is checked
//               (data the same apart from comments); a file that fails a check goes in unstripped and is listed.
//   2. then the same path as deploy.js (lib.js): pack the stripped copy, verify, preview, and with --write swap it
//      into the game mod folder with a backup of the old files.
//
// WARNING  a stripped copy and an unstripped copy have different file contents: everyone in one multiplayer game
//          needs the same one.
//
// Run
//   node deploy-stripped.js                       preview (strip + pack + verify + plan; the game is not touched)
//   node deploy-stripped.js --write               deploy the stripped copy to the game mod folder
//   node deploy-stripped.js --write --out <dir>   deploy to another folder instead
//   --trailing   also cut ";" comments after data on a line (off by default; see README.md)
//   --copy       real copies instead of hard links for the unchanged files of the staging copy
// =================================================================================================================
'use strict';
const fs = require('fs'), path = require('path');
const lib = require('./lib.js'), strip = require('./strip.js');

// make the stripped copy; returns the folder lib.js packs (same folder name as the source, so the package is named alike)
function prepare(o, stageDir) {
  const t = Date.now(), dst = path.join(stageDir, 'src', path.basename(o.src));
  console.log(`  strip: copy with comment lines removed -> ${lib.fwd(dst)}${o.trailing ? ' (--trailing: trailing comments too)' : ''} ...`);
  const rep = strip.stripTree(o.src, dst, { trailing: o.trailing, copy: o.copy, toolsDir: o.tools });
  for (const l of strip.reportText(rep)) console.log('    ' + l);
  // the report is kept beside the staging folders (not deleted with the staging copy)
  const repFile = path.join(o.staging, path.basename(stageDir) + '.strip-report.json');
  fs.writeFileSync(repFile, JSON.stringify(rep, null, 1));
  console.log(`  strip: done in ${lib.secs(t)}; report ${lib.fwd(repFile)}`);
  // the copy must hold every file the strip walk met (counted against the walk, not a fresh listing of the source:
  // the live tree may gain files while the copy is made; the copy is what is packed and verified from here on)
  const got = lib.listFiles(dst).size;
  if (got !== rep.files) throw new lib.Stop(1, `stripped copy holds ${got} files, the strip walk placed ${rep.files}`);
  const now = lib.listFiles(o.src, l => strip.TOOL_BACKUP_DIRS.has(l)).size;
  if (now !== got) console.log(`  NOTE the source now holds ${now} files, the copy ${got}: the tree was edited during the ` +
    'strip; the copy is a snapshot of each file as it was read');
  return dst;
}

process.exitCode = lib.run({ name: 'deploy-stripped.js', stripped: true, prepare });

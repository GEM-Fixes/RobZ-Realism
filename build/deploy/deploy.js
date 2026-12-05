// deploy.js - RobZ Realism: pack the loose tree and put it into the mods folder of the game (job "deployscripts")
// =================================================================================================================
// Owner, 2026-12-05: "Write a script that for the deployment to mods folder of the game from it current location."
//
// What it does (all the work is in lib.js, shared with deploy-stripped.js)
//   1. checks   paths, game not running (harmless lock test on the paks), no half-done run left, disk space
//   2. pack     ARSENAL packer --package from  E:\RobZ Realism\robz realism mod 1.31.0  into a staging folder under
//               E:\arsenal-tmp\robz-deploy  (the source tree is only read)
//   3. verify   7 role paks, mod.info, every pak opens, file lists and sizes match the source
//   4. preview  prints what would be written. This is where a run WITHOUT --write stops.
//   5. write    (--write) new files in under temporary names, swap, old files to build\deploy\backup\<date>
//
// Run
//   node deploy.js                      preview: pack + verify, show the plan, the game folder is not touched
//   node deploy.js --write              deploy to the game mod folder
//   node deploy.js --write --out <dir>  deploy to another folder (a test copy) instead of the game
//   node deploy.js --help               all flags (README.md has the full list, exit codes and how to go back)
// =================================================================================================================
'use strict';
process.exitCode = require('./lib.js').run({ name: 'deploy.js', stripped: false });

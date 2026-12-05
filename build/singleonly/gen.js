// gen.js - writes the single-only breeds of roles.json (RobZ Realism, 2026-12-05)
//
// Rule (notes/robz-single-only-guidelines.md part 3): each single-only breed is the text of a working RobZ breed
// (the clone source in roles.json) with only the icon set to the base breed's icon and a header in front.
// Writes resource/set/breed/mp/<army>/single_only/<name>.set and single_only/veterancy_generic.inc (forwarder).
// Run: node gen.js [--check]     a second run changes nothing; --check writes nothing, exit 1 if a file differs
'use strict';
const fs = require('fs');
const L = require('./lib');

const roles = JSON.parse(fs.readFileSync(L.HERE + '/roles.json', 'utf8'));
const CRLF = s => s.replace(/\r?\n/g, '\r\n');
let bad = 0, wrote = 0, same = 0;
const plan = [];                                   // [file, text]

// ---- 1. one forwarder per army folder ----------------------------------------------------------------------
const armies = new Set(roles.rows.filter(r => r.act === 'single').map(r => r.army));
for (const a of armies) {
  plan.push([L.MOD + '/resource/set/breed/mp/' + a + '/single_only/veterancy_generic.inc', CRLF(
    '; single_only/veterancy_generic.inc - breeds in this folder include "veterancy_generic.inc" from their own\n' +
    ';   folder (breed_vet macro); this forwards to the ' + a + ' file, as mp/ger/42/ does. 2026-12-05 singleonly.\n' +
    '(include "/set/breed/mp/' + a + '/veterancy_generic.inc")\n')]);
}

// ---- 2. the breeds -----------------------------------------------------------------------------------------
for (const r of roles.rows.filter(x => x.act === 'single')) {
  const src = L.read('resource/set/breed/' + r.clone + '.set');
  if (!src) { console.log('FAIL clone missing', r.clone); bad++; continue; }
  if (/\(include\s+"[^/]/.test(src)) { console.log('FAIL clone has a relative include', r.clone); bad++; continue; }
  let body = src.replace(/^﻿/, '');
  const n1 = (body.match(/icon\([^)\s]+\)/g) || []).length, n2 = (body.match(/\{icon\s+"[^"]*"\}/g) || []).length;
  if (n1 + n2 !== 1) { console.log('FAIL icon anchor count', n1 + n2, r.clone); bad++; continue; }
  const oldIcon = (/icon\(([^)\s]+)\)/.exec(body) || /\{icon\s+"([^"]*)"\}/.exec(body))[1];
  body = n1 ? body.replace(/icon\([^)\s]+\)/, 'icon(' + r.icon + ')') : body.replace(/\{icon\s+"[^"]*"\}/, '{icon "' + r.icon + '"}');
  const head =
    '; ==============================================================================================================\n' +
    '; ' + r.target + '.set - SINGLE-PLAYER ONLY breed (no buy card, no multiplayer unit set, no bot list)\n' +
    '; 2026-12-05 owner: "bring the missing breeds and vehicles into their own folders for single only and update\n' +
    ';   them all to the robz standards. If there is a direct swap do it"\n' +
    '; Stands in for the base game breed ' + r.base + ' (' + r.role + ') that the mod missions use.\n' +
    '; Built by build/singleonly/gen.js: text of the RobZ breed ' + r.clone + ' [I], icon ' + oldIcon + ' -> ' + r.icon + '.\n' +
    '; Base kit was: ' + r.weapons.join(', ') + '. Kit kept from the clone: ' + r.cloneWeapons.join(', ') + '. [T]\n' +
    '; ==============================================================================================================\n';
  plan.push([L.MOD + '/resource/set/breed/' + r.target + '.set', CRLF(head) + CRLF(body)]);
}

// ---- 3. write / check --------------------------------------------------------------------------------------
for (const [f, text] of plan) {
  const now = fs.existsSync(f) ? L.readL1(f) : null;
  const b = L.braces(text); if (b.end !== 0 || b.min < 0) { console.log('FAIL braces', f); bad++; continue; }
  if (now === text) { same++; continue; }
  if (L.CHECK) { console.log('DIFF', f); bad++; continue; }
  L.writeL1(f, text); wrote++;
}
console.log('single-only files: ' + plan.length + ', written ' + wrote + ', unchanged ' + same + ', problems ' + bad);
process.exit(bad ? 1 : 0);

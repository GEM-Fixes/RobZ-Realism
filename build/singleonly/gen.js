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

// ---- KIT: weapons of the base kit -> RobZ kit lines (guidelines part 9, job spvehicles 2026-12-05) -----------
// Owner 2026-12-05: "Same with the old breeds and just updating their weapons", then "And inventory". Each row:
// [exact clone line (trimmed, comment cut), replacement lines, why, after] - old null = add after the line 'after'.
// Lines and counts follow a RobZ breed that carries the same weapon. Inventory besides weapons = the clone breed
// (the nearest RobZ breed of the same role and army, part 3), kept.
const KOWN = '; 2026-12-05 owner: "Same with the old breeds and just updating their weapons", then "And inventory"';
const BAZ = ['{item "weapon bazooka" filled}', '{item "ammo bazooka" 7}'];   // RobZ bazooka breeds carry 7 rockets
const KIT = {
  'mp/jap/single_only/medic':       [['("rifle_type2rifle_vet")', ['("rifle_type99rifle")'], 'base type99rifle = RobZ rifle_type99rifle']],
  'mp/jap/single_only/home_guard':  [['("rifle_type2rifle_vet")', ['("rifle_type99rifle")'], 'base type99rifle = RobZ rifle_type99rifle']],
  'mp/rus/single_only/sturmovik3':  [['("rifle_svt40")', ['("kit_rifle" gun(sks) ammo(sks_clip) rounds(60))', ...BAZ], 'base sks and bazooka; sks count as rifle_mosin 60 [E]']],
  'mp/jap/single_only/home_guard2': [['("smg_type100smg")', ['("kit_smg" gun(mp28) ammo(mp28_mag) rounds(180))'], 'base mp28, RobZ mp28 line']],
  'mp/rus/single_only/elite5':      [['("kit_rifle" gun(mauzer) ammo(mauser_clip) rounds(30))', ['("rifle_mosin")'], 'base mosin'],
                                     ['{item "panzerfaust_30 weapon" filled}', ['{item "ptrd" filled}', '{item "ammo ptr" 25}'], 'base ptrd, as RobZ rus_at_rifle']],
  'mp/usa/single_only/scout2':      [[null, BAZ, 'base bazooka (hdm has no RobZ item, colt kept)', '("pistol_colt_21")']],
  'mp/ger/single_only/home_guard2': [['("smg_mp40")', ['("kit_smg" gun(mp3008) ammo(mp40_mag) rounds(192))'], 'base mp3008, RobZ mp3008 line']],
  'mp/ger/single_only/sniper2':     [['("kit_loaded" gun(g43) ammo(ammo g43_mag) loaded(10) spare(20))', ['("rifle_g41")'], 'base g41 = RobZ rifle_g41']],
  'mp/usa/single_only/home_guard2': [['("smg_thompson")', ['("smg_m3a")'], 'base m3a = RobZ smg_m3a']],
  'mp/eng/single_only/scout':       [[null, ['("kit_smg" gun(sten_v_silencer) ammo(sten_mag) rounds(128))'], 'base sten_v_silencer, RobZ line (welrod has no RobZ item, webley kept)', '("pistol_webley")']],
  'mp/rus/single_only/scout':       [['("kit_rifle" gun(mosin_s) ammo(mosin_clip) rounds(120))', ['("smg_ppsh")', '("pistol_nagan")'], 'base ppsh and nagan_pb (RobZ nagan [I])']],
  'mp/rus/single_only/elite_at':    [[null, BAZ, 'base bazooka and ppsh (ppsh kept)', '("smg_ppsh")']],
  'mp/rus/single_only/sturmovik5':  [[null, BAZ, 'base bazooka and ppsh (ppsh kept)', '("smg_ppsh")']],
  'mp/jap/single_only/bazooker3':   [['{item "lunge_mine" filled}', ['("kit_rifle" gun(type99rifle_at) ammo(rifle_grenade_at) rounds(6))'], 'base type99rifle_at, as RobZ jap_rifle_grenadier']],
  'mp/usa/single_only/elite_at':    [[null, BAZ, 'base bazooka and thompson (thompson_50 kept)', '("kit_loaded" gun(thompson_50) ammo(thompson_drum) loaded(50) spare(150))']],
};
function applyKit(target, body) {
  const rows = KIT[target]; if (!rows) return body;
  const ls = body.split('\n');
  for (const [old, add, why, after] of rows) {
    const anchor = old || after;
    const at = ls.map((s, i) => s.replace(/\r$/, '').replace(/\s*;.*$/, '').trim() === anchor ? i : -1).filter(i => i >= 0);
    if (at.length !== 1) { console.log('ROBZ-ALERT robz_so_kit_anchor: ' + target + ' anchor ' + anchor + ' found ' + at.length + ' times'); bad++; continue; }
    const i = at[0], ind = /^\s*/.exec(ls[i])[0], cr = /\r$/.test(ls[i]) ? '\r' : '';
    const note = ind + KOWN + ' - ' + why + (old ? ', was ' + old : ', added') + cr;
    const neu = add.map(s => ind + s + cr);
    if (old) ls.splice(i, 1, note, ...neu); else ls.splice(i + 1, 0, note, ...neu);
  }
  return ls.join('\n');
}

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
    '; Base kit was: ' + r.weapons.join(', ') + '. Clone kit: ' + r.cloneWeapons.join(', ') + (KIT[r.target] ? '; weapons set to the base kit by the KIT table (lines marked)' : '; same real weapons, kept') + '. [T]\n' +
    '; ==============================================================================================================\n';
  body = applyKit(r.target, body);
  if (/'/.test(body.split('\n').filter(s => s.includes(KOWN)).join(''))) { console.log('ROBZ-ALERT robz_so_kit_apostrophe: ' + r.target); bad++; }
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
